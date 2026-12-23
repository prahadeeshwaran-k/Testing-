/*
 * Copyright (c) 2026 Clearcom All Rights Reserved.
 *
 * This software is proprietary and confidential to Clearcom and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef CC_SWITCH_TIME_H_
#define CC_SWITCH_TIME_H_

#include "ccInterfaceManagement.h"
#include "ccSwitch.h"

// Functions ******************************************************************

/**
 *
 * @brief Set clock tuning parameters
 *
 * @note Call this function once during system initialization to set how
 * strongly or weakly the clock tuning algorithm adjusts the system clock
 * when CCTimeTune() is called.
 *
 * @param [in] errorWindow: maximum allowed time error in ns
 * @param [in] errorCount: number of times (in a row) that supplied errorWindow
 *                         can be exceeded before the system takes action
 * @param [in] timer: syntonized timer A or B
 *
 * @return
 *   - #CC_OK            success
 *   - #CC_PARAM_ERROR   invalid parameter passed in
 *   - #CC_ERROR         failure
 *
 */
int32_t CCTimeSetTuning(uint32_t errorWindow,
                          uint32_t errorCount,
                          CC_timer_t timer);

/**
 *
 * @brief Get time synchronization state
 *
 * @param [in] timer: timer for which the state is being requested
 *
 * @param [out] state_p: time synchronization state.
 *                       false = not synchronized,
 *                       true = synchronized.
 *
 * @return
 *   - #CC_OK            success
 *   - #CC_PARAM_ERROR   invalid parameter passed in
 *   - #CC_ERROR         failure
 *
 */
int32_t CCTimeGetState(CC_timer_t timer, bool* state_p);

/**
 *
 * @brief Tune the local clock to bring it in sync with the reference
 *
 * @param [in] localTime_p: Current local time at which synchronization event
 *                         occurred (e.g., reception of Follow_Up)
 * @param [in] referenceTime_p: Reference time at which synchronization event
 *                             occurred (already adjusted to account for line
 *                             delay, etc.)
 * @param [in] timer: syntonized timer A or B
 *
 * This function expects localTime_p to refer to the actual local time when a
 * sync event occurred and referenceTime_p to refer to the time it should have
 * been when the event occurred. It will use those two times to compute the
 * error and then how much to adjust the local clock's frequency to adjust for
 * the error. This function is expected to be called repeatedly in order to
 * completely tune the local clock into synchronization.
 *
 * @return
 *   - #CC_OK            success
 *   - #CC_PARAM_ERROR   invalid parameter passed in
 *   - #CC_ERROR         failure
 *
 */
int32_t CCTimeTune(const CC_timeSpec_t* localTime_p,
                     const CC_timeSpec_t* referenceTime_p,
                     CC_timer_t timer);

/**
 *
 * @brief  Enable the periodic time synchronization diagnostic pulse
 *
 * This periodic signal is useful for examining the time offset between this
 * system and another similarly configured system that are utilizing a time
 * synchronization protocol to synchronize their clocks.
 *
 *
 * @return
 *   - #CC_OK            success
 *   - #CC_ERROR         failure
 *
 */
int32_t CCTimeEnableDiagPulse(void);

/**
 *
 * @brief Disable the periodic time synchronization diagnostic pulse
 *
 *
 * @return
 *   - #CC_OK            success
 *   - #CC_ERROR         failure
 *
 */
int32_t CCTimeDisableDiagPulse(void);

/**
 *
 * @brief Set clock tuning parameters
 *
 * @note Call this function once during system initialization to set how
 * strongly or weakly the clock tuning algorithm adjusts the system clock
 * when CCTimeTune() is called.
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] errorWindow: maximum allowed time error in ns
 * @param [in] errorCount: number of times (in a row) that supplied errorWindow
 *                         can be exceeded before the system takes action
 *
 * @return
 *   - #CC_OK            success
 *   - #CC_PARAM_ERROR   invalid parameter passed in
 *   - #CC_ERROR         failure
 *
 */
int32_t CCMxTimeSetTuning(ccID_t ccId,
                             uint32_t errorWindow,
                             uint32_t errorCount,
                             CC_timer_t timer);

/**
 *
 * @brief Get time synchronization state
 *
 * @param [in]  ccId: ID of target SES device
 * @param [in]  timer: timer for which the state is being requested
 * @param [out] state_p: time synchronization state.
 *                       false = not synchronized,
 *                       true = synchronized.
 *
 * @return
 *   - #CC_OK            success
 *   - #CC_PARAM_ERROR   invalid parameter passed in
 *   - #CC_ERROR         failure
 *
 */
int32_t CCMxTimeGetState(ccID_t ccId, CC_timer_t timer, bool* state_p);

/**
 *
 * @brief Tune the local clock to bring it in sync with the reference
 *
 * @param [in] ccId: ID of target SES device
 * @param [in] localTime_p: Current local time at which synchronization event
 *                         occurred (e.g., reception of Follow_Up)
 * @param [in] referenceTime_p: Reference time at which synchronization event
 *                             occurred (already adjusted to account for line
 *                             delay, etc.)
 *
 * This function expects localTime_p to refer to the actual local time when a
 * sync event occurred and referenceTime_p to refer to the time it should have
 * been when the event occurred. It will use those two times to compute the
 * error and then how much to adjust the local clock's frequency to adjust for
 * the error. This function is expected to be called repeatedly in order to
 * completely tune the local clock into synchronization.
 *
 * @return
 *   - #CC_OK            success
 *   - #CC_PARAM_ERROR   invalid parameter passed in
 *   - #CC_ERROR         failure
 *
 */
int32_t CCMxTimeTune(ccID_t ccId,
                        const CC_timeSpec_t* localTime_p,
                        const CC_timeSpec_t* referenceTime_p,
                        CC_timer_t syntTimer);

/**
 *
 * @brief  Enable the periodic time synchronization diagnostic pulse
 *
 * This periodic signal is useful for examining the time offset between this
 * system and another similarly configured system that are utilizing a time
 * synchronization protocol to synchronize their clocks.
 *
 * @param [in] ccId: ID of target SES device
 *
 * @return
 *   - #CC_OK            success
 *   - #CC_ERROR         failure
 *
 */
int32_t CCMxTimeEnableDiagPulse(ccID_t ccId);

/**
 *
 * @brief Disable the periodic time synchronization diagnostic pulse
 *
 * @param [in] ccId: ID of target SES device
 *
 * @return
 *   - #CC_OK            success
 *   - #CC_ERROR         failure
 *
 */
int32_t CCMxTimeDisableDiagPulse(ccID_t ccId);

// End Functions **************************************************************

#endif /* CC_SWITCH_TIME_H_ */
