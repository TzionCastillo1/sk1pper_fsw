/**
 * @file i_msgs.h
 * @author Tzion Castillo (tzionmcastillo@gmail.com)
 * @brief Contains definitions for internal messages that will be passed between queues
 * @version 0.1
 * @date 2026-12-31
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef I_MSGS_H
#define I_MSGS_H

#include "stdint.h"
#include "stdbool.h"

/**
 * TODO:
 * Include the following messages:
 * Param -> float
 * Heartbeat -> None
 * Arm/Disarm -> None
 * Man Ctrl -> Struct
 */

typedef enum i_msgs_fm_type_t
{
    HEARTBEAT = 0,
    ARM_DISARM,
    PARAM,
    MAN_CTRL
} i_msgs_fm_type_t;

typedef struct i_msgs_fm_mctrl_t
{
    /**
     * TODO: 
     * 
     */
    int foo;
} i_msgs_fm_mctrl_t;

typedef union i_msgs_fm_data_t
{
    float value;
    bool flag;
    i_msgs_fm_mctrl_t mctrl;
}i_msgs_fm_data_t;

typedef struct i_msgs_fm_t
{
    i_msgs_fm_type_t type;
    i_msgs_fm_data_t data;
} i_msgs_fm_t;

#endif // I_MSGS_H