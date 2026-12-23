/******  CC_PORT_semaphore.c  *********************************************
 *  Copyright (c) 2026 Clearcom  All Rights Reserved.
 *
 *  This software is proprietary and confidential to Analog Devices,
 *  Inc. and its licensors.
 **************************************************************************/

#define _GNU_SOURCE                     /* expose usleep, clock_gettime, � */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <semaphore.h>
#include <time.h>
#include <unistd.h>                     /* usleep */
#include <subsys/timer/vxbTimerLib.h>

#include "../h/ccPortApi.h"

#include "../h_stock/ccDebug.h"

/* -------------------------------------------------------------------------
 *  Time-conversion constants � keep the original naming style.
 * ----------------------------------------------------------------------- */
#define CC_PORT_ONE_MS      (1000)          /* milliseconds per second      */
#define CC_PORT_ONE_NS      (1000000000L)   /* nanoseconds per second       */
#define CC_PORT_NS_PER_MS   (1000000L)      /* nanoseconds per millisecond  */

#define CC_DEBUG_ERR printf
/* -------------------------------------------------------------------------
 *  Private wrapper for a POSIX semaphore together with its maximum count.
 * ----------------------------------------------------------------------- */
typedef struct {
    sem_t  sem;          /* underlying POSIX semaphore               */
    int    maxCount;     /* ceiling for the semaphore count           */
} semaphore_t;

#if defined(_POSIX_TIMEOUTS) && (_POSIX_TIMEOUTS >= 0)
/* -------------------------------------------------------------------------
 *  Helper � convert a timeout expressed in milliseconds to an absolute
 *  `struct timespec`.  The function never fails; if `clock_gettime`
 *  is unavailable we fall back to a zero timeout, which makes the wait
 *  fail immediately (the caller will see a timeout error).
 * ----------------------------------------------------------------------- */
static void ms_to_abs_timespec(int32_t timeoutMs, struct timespec *absTs)
{
    struct timespec now;

    if (clock_gettime(CLOCK_REALTIME, &now) != 0) {
        absTs->tv_sec  = 0;
        absTs->tv_nsec = 0;
        return;
    }

    absTs->tv_sec  = now.tv_sec  + timeoutMs / CC_PORT_ONE_MS;
    absTs->tv_nsec = now.tv_nsec + (timeoutMs % CC_PORT_ONE_MS) * CC_PORT_NS_PER_MS;

    /* Normalise nanoseconds */
    if (absTs->tv_nsec >= CC_PORT_ONE_NS) {
        absTs->tv_sec  += absTs->tv_nsec / CC_PORT_ONE_NS;
        absTs->tv_nsec %= CC_PORT_ONE_NS;
    }
}
#endif

/* -------------------------------------------------------------------------
 *  Create a binary or counting semaphore.
 *
 *  Parameters
 *      initCount � initial count (0 � maxCount)
 *      maxCount  � maximum count the semaphore may ever reach
 *
 *  Returns
 *      Opaque handle on success, NULL on error.
 * ----------------------------------------------------------------------- */
void *CCPortCreateSemaphore(int initCount, int maxCount)
{
    semaphore_t *semObj = NULL;

    if (initCount < 0 || maxCount <= 0 || initCount > maxCount) {
        CC_DEBUG_ERR("CCPortCreateSemaphore: invalid parameters (init=%d, max=%d)\n",
                      initCount, maxCount);
        return NULL;
    }

    semObj = (semaphore_t *)malloc(sizeof(semaphore_t));
    if (semObj == NULL) {
        CC_DEBUG_ERR("CCPortCreateSemaphore: malloc failed\n");
        return NULL;
    }

    if (sem_init(&semObj->sem, 0, (unsigned int)initCount) != 0) {
        CC_DEBUG_ERR("CCPortCreateSemaphore: sem_init failed (%s)\n",
                      strerror(errno));
        free(semObj);
        return NULL;
    }

    semObj->maxCount = maxCount;
    return (void *)semObj;
}

/* -------------------------------------------------------------------------
 *  Delete a semaphore that was created with CCPortCreateSemaphore.
 *
 *  Signature matches the header (int* handle).
 * ----------------------------------------------------------------------- */
int32_t CCPortDeleteSemaphore(int *semaphore_p)
{
    semaphore_t *semObj = (semaphore_t *)semaphore_p;

    if (semObj == NULL)
        return CC_PORT_INVALID_PARAM;

    if (sem_destroy(&semObj->sem) != 0) {
        CC_DEBUG_ERR("CCPortDeleteSemaphore: sem_destroy failed (%s)\n",
                      strerror(errno));
        return CC_PORT_ERROR;
    }

    free(semObj);
    return CC_PORT_OK;
}

/* -------------------------------------------------------------------------
 *  Signal (post) a semaphore.
 *
 *  The function never lets the count exceed the configured maxCount.
 * ----------------------------------------------------------------------- */
int32_t CCPortSignalSemaphore(int *semaphore_p)
{
    semaphore_t *semObj = (semaphore_t *)semaphore_p;
    int curVal = 0;

    if (semObj == NULL)
        return CC_PORT_INVALID_PARAM;

    if (sem_getvalue(&semObj->sem, &curVal) != 0) {
        CC_DEBUG_ERR("CCPortSignalSemaphore: sem_getvalue failed (%s)\n",
                      strerror(errno));
        return CC_PORT_ERROR;
    }

    if (curVal >= semObj->maxCount) {
        /* Already at the configured ceiling � nothing to do. */
        return CC_PORT_OK;
    }

    if (sem_post(&semObj->sem) != 0) {
        CC_DEBUG_ERR("CCPortSignalSemaphore: sem_post failed (%s)\n",
                      strerror(errno));
        return CC_PORT_ERROR;
    }

    return CC_PORT_OK;
}

/* -------------------------------------------------------------------------
 *  Wait (take) a semaphore with optional timeout.
 *
 *  timeoutMs:
 *      < 0  -> wait forever (CC_PORT_INFINITE_TIMEOUT)
 *      0   -> non-blocking try-lock, return immediately
 *      > 0 -> wait up to timeoutMs milliseconds
 *
 *  Return values:
 *      CC_PORT_OK          � semaphore obtained
 *      CC_PORT_TIMEOUT    � timed out
 *      CC_PORT_ERROR      � other failure
 * ----------------------------------------------------------------------- */
int32_t CCPortWaitSemaphore(int *semaphore_p, int32_t timeoutMs)
{
    semaphore_t *semObj = (semaphore_t *)semaphore_p;
    int rc = 0;

    if (semObj == NULL)
        return CC_PORT_INVALID_PARAM;

    /* -------------------------------------------------
     *  Infinite wait
     * ------------------------------------------------- */
    if (timeoutMs == CC_PORT_INFINITE_TIMEOUT) {
        while ((rc = sem_wait(&semObj->sem)) != 0 && errno == EINTR)
            ;   /* restart if a signal interrupted the wait */
        return (rc == 0) ? CC_PORT_OK : CC_PORT_ERROR;
    }

    /* -------------------------------------------------
     *  Non-blocking try-lock
     * ------------------------------------------------- */
    if (timeoutMs == 0) {
        rc = sem_trywait(&semObj->sem);
        return (rc == 0) ? CC_PORT_OK : CC_PORT_TIMEOUT;
    }

    /* -------------------------------------------------
     *  Timed wait � use sem_timedwait when available.
     * ------------------------------------------------- */
#if defined(_POSIX_TIMEOUTS) && (_POSIX_TIMEOUTS >= 0)
    struct timespec absTs;
    ms_to_abs_timespec(timeoutMs, &absTs);

    while ((rc = sem_timedwait(&semObj->sem, &absTs)) != 0 && errno == EINTR)
        ;   /* restart if interrupted */

    if (rc == 0)
        return CC_PORT_OK;

    return (errno == ETIMEDOUT) ? CC_PORT_TIMEOUT : CC_PORT_ERROR;
#else
    /* Emulate timeout if the platform lacks sem_timedwait */
    const int pollIntervalMs = 10;
    int32_t elapsed = 0;

    while (elapsed < timeoutMs) {
        rc = sem_trywait(&semObj->sem);
        if (rc == 0)
            return CC_PORT_OK;
        /*usleep(pollIntervalMs * 1000);*/
        vxbUsDelay(pollIntervalMs * 1000);
        elapsed += pollIntervalMs;
    }
    return CC_PORT_TIMEOUT;
#endif
}

/* -------------------------------------------------------------------------
 *  End of file
 * ----------------------------------------------------------------------- */
