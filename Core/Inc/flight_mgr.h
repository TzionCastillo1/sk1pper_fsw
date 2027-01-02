/**
 * @file flight_mgr.h
 * @author Tzion Castillo (tzionmcastillo@gmail.com)
 * @brief This module handles the high level behavior of the flight controller:
 * initializing underlying estimator, controller, and state machine modules, 
 * periodically triggering sensor, estimator, & controller updates, dispatching
 * messages to the flight mgr state machine.
 * @version 0.1
 * @date 2026-12-20
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef FLIGHT_MGR_H
#define FLIGHT_MGR_H

#include "errors.h"
#include "stdint.h"
#include "i_msgs.h"

#define PERIOD_TICK_1HZ 1000
#define PERIOD_TICK_2HZ 500
#define PERIOD_TICK_200HZ 5

/**
 * @brief Initializes the underlying estimator and control modules 
 * 
 * @return error_t 
 */
error_t flight_mgr_init();

/**
 * @brief Is called periodically by the RTOS at a constant interval.
 * Handles calling periodic sub-routines based on their specified frequencies  
 * 
 * @return error_t 
 */
error_t flight_mgr_tick_handler();

/**
 * @brief Is called upon an event landing in the flight_mgr queue.
 * The event is handled directly by this module, or adjudicated 
 * to the state machine as necessary.
 * 
 * @return error_t 
 */
error_t flight_mgr_evt_handler(i_msgs_fm_t *i_msg);

#endif //FLIGHT_MGR_H