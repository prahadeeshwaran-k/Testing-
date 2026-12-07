/*
 * Copyright (c) 2020 - 2024 Analog Devices, Inc. All Rights Reserved.
 *
 * This software is proprietary and confidential to Analog Devices, Inc. and
 * its licensors.
 */

/* Exclusionary ifdef */
#ifndef SES_SWITCH_TIME_H_
#define SES_SWITCH_TIME_H_

#include "SES_interface_management.h"
#include "SES_switch.h"

// Functions ******************************************************************

/**
 *
 * @brief Set clock tuning parameters
 *
 * @note Call this function once during system initialization to set how
 * strongly or weakly the clock tuning algorithm adjusts the system clock
 * when SES_TimeTune() is called.
 *
 * @param [in] errorWindow: maximum allowed time error in ns
 * @param [in] errorCount: number of times (in a row) that supplied errorWindow
 *                         can be exceeded before the system takes action
 * @param [in] timer: syntonized timer A or B
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_PARAM_ERROR   invalid parameter passed in
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_TimeSetTuning(uint32_t errorWindow,
                          uint32_t errorCount,
                          SES_timer_t timer);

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
 *   - #SES_OK            success
 *   - #SES_PARAM_ERROR   invalid parameter passed in
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_TimeGetState(SES_timer_t timer, bool* state_p);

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
 *   - #SES_OK            success
 *   - #SES_PARAM_ERROR   invalid parameter passed in
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_TimeTune(const SES_timeSpec_t* localTime_p,
                     const SES_timeSpec_t* referenceTime_p,
                     SES_timer_t timer);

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
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_TimeEnableDiagPulse(void);

/**
 *
 * @brief Disable the periodic time synchronization diagnostic pulse
 *
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_TimeDisableDiagPulse(void);

/**
 *
 * @brief Set clock tuning parameters
 *
 * @note Call this function once during system initialization to set how
 * strongly or weakly the clock tuning algorithm adjusts the system clock
 * when SES_TimeTune() is called.
 *
 * @param [in] sesId: ID of target SES device
 * @param [in] errorWindow: maximum allowed time error in ns
 * @param [in] errorCount: number of times (in a row) that supplied errorWindow
 *                         can be exceeded before the system takes action
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_PARAM_ERROR   invalid parameter passed in
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_MX_TimeSetTuning(sesID_t sesId,
                             uint32_t errorWindow,
                             uint32_t errorCount,
                             SES_timer_t timer);

/**
 *
 * @brief Get time synchronization state
 *
 * @param [in]  sesId: ID of target SES device
 * @param [in]  timer: timer for which the state is being requested
 * @param [out] state_p: time synchronization state.
 *                       false = not synchronized,
 *                       true = synchronized.
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_PARAM_ERROR   invalid parameter passed in
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_MX_TimeGetState(sesID_t sesId, SES_timer_t timer, bool* state_p);

/**
 *
 * @brief Tune the local clock to bring it in sync with the reference
 *
 * @param [in] sesId: ID of target SES device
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
 *   - #SES_OK            success
 *   - #SES_PARAM_ERROR   invalid parameter passed in
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_MX_TimeTune(sesID_t sesId,
                        const SES_timeSpec_t* localTime_p,
                        const SES_timeSpec_t* referenceTime_p,
                        SES_timer_t syntTimer);

/**
 *
 * @brief  Enable the periodic time synchronization diagnostic pulse
 *
 * This periodic signal is useful for examining the time offset between this
 * system and another similarly configured system that are utilizing a time
 * synchronization protocol to synchronize their clocks.
 *
 * @param [in] sesId: ID of target SES device
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_MX_TimeEnableDiagPulse(sesID_t sesId);

/**
 *
 * @brief Disable the periodic time synchronization diagnostic pulse
 *
 * @param [in] sesId: ID of target SES device
 *
 * @return
 *   - #SES_OK            success
 *   - #SES_ERROR         failure
 *
 */
int32_t SES_MX_TimeDisableDiagPulse(sesID_t sesId);

// End Functions **************************************************************

#endif /* SES_SWITCH_TIME_H_ */
