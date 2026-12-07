/*
 * Copyright (c) 2023 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc.
 * and its licensors.
 */

// Includes *******************************************************************
#include <stdint.h>
#include <stdlib.h>
#include <semaphore.h>
#include <time.h>

#include "SES_port_api.h"

// End Includes ***************************************************************

// Macros, typedefs, enums ****************************************************

#define SES_PORT_ONE_MS     (1000)
#define SES_PORT_ONE_NS     (1000000000)
#define SES_PORT_NS_PER_MS  (1000000)

typedef struct {
  sem_t sem;
  int maxCount;
} semaphore_t;

// End Macros, typedefs, enums ************************************************

// Functions ******************************************************************
/**
 * Semaphore create
 */
int32_t* SES_PORT_CreateSemaphore(int initCount, int maxCount)
{
  long ret;

  if (maxCount < 0)
    return NULL;

  semaphore_t *mutex_p = (semaphore_t *)malloc(sizeof(semaphore_t));
  if (mutex_p == NULL)
    return NULL;

  mutex_p->maxCount = maxCount;
  ret = sem_init(&mutex_p->sem, 0, initCount);
  if (ret != 0) {
    free(mutex_p);
    return NULL;
  }

  return (int32_t*)mutex_p;
}

/**
 * Semaphore wait
 */
int32_t SES_PORT_WaitSemaphore(int* semaphore_p, uint32_t timeout)
{
  int32_t retVal = SES_PORT_OK;
  struct timespec ts;
  semaphore_t *sem_p = (semaphore_t *)semaphore_p;

  if (sem_p == NULL) {
    return SES_PORT_INVALID_PARAM;
  }

  if(timeout == 0xFFFFFFFF) {
    retVal = sem_wait(&sem_p->sem);
    return retVal;
  }

  // Init timespec
  if (clock_gettime(CLOCK_REALTIME, &ts) != 0) {
    return SES_PORT_TIMEOUT;
  }
  ts.tv_sec += timeout / SES_PORT_ONE_MS;
  ts.tv_nsec += (timeout % SES_PORT_ONE_MS) * SES_PORT_NS_PER_MS;

  if (ts.tv_nsec > SES_PORT_ONE_NS) {
    ts.tv_nsec -= SES_PORT_ONE_NS;
    ts.tv_sec++;
  }
  retVal = sem_timedwait(&sem_p->sem, &ts);
  if (retVal == 0) {
    // success.
    retVal = SES_PORT_OK;
  } else {
    // timeout/error
    retVal = SES_PORT_TIMEOUT;
  }
  return retVal;
}

/**
 * Semaphore Signal
 */
int32_t SES_PORT_SignalSemaphore(int* semaphore_p)
{
  int sVal;
  semaphore_t *sem_p = (semaphore_t *)semaphore_p;

  if (sem_p == NULL) {
    return SES_PORT_INVALID_PARAM;
  }

  // return 0 in successful release, otherwise unchanged
  sem_getvalue(&sem_p->sem, &sVal);
  if (sVal < sem_p->maxCount)
    return sem_post(&sem_p->sem) == 0;

  // returning SES_PORT_OK(0) here indicates the semaphore
  // is already at maxCount, and is ideally signaling an error
  return SES_PORT_OK;
}

/**
 * Semaphore Delete
 */
int32_t SES_PORT_DeleteSemaphore(int* semaphore_p)
{
  int32_t retVal = 0;
  semaphore_t *sem_p = (semaphore_t *)semaphore_p;

  if (sem_p == NULL) {
    return SES_PORT_INVALID_PARAM;
  }

  retVal = sem_destroy(&sem_p->sem);
  free(sem_p);

  return retVal;
}
// End Functions **************************************************************
