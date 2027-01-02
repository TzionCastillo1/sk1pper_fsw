#include "flight_mgr.h"
//#include "FlightMgrSm.h"
#include "stm32f405_SpeedyBee.h"


/** Global Variables */
bool is_armed = false;


/** End Global Variables */

error_t flight_mgr_init()
{
    return ERROR_OK;
}

error_t flight_mgr_tick_handler(uint32_t time_delta_ticks)
{
    error_t status = ERROR_OK;

    if( (time_delta_ticks % PERIOD_TICK_1HZ) == 0)
    {
        /**
         * TODO:
         * health check 
         * heartbeat watchdog check
         */


    }

    if( (time_delta_ticks % PERIOD_TICK_2HZ) == 0)
    {
        /**
         * TODO:
         * send relevant state to link manager 
         * 
         */

        if (is_armed)
        {
            BSP_LED_Toggle(LED_GREEN);
        }
        else
        {
            BSP_LED_On(LED_GREEN);
        }
    }

    if( (time_delta_ticks % PERIOD_TICK_200HZ) == 0)
    {
        /**
         * TODO: 
         * update estimator
         * update controller 
         * 
         */

    }
}

//What am I going to pass into here? a message struct? 
error_t flight_mgr_evt_handler(i_msgs_fm_t *i_msg)
{
    switch(i_msg->type)
    {
        case (ARM_DISARM):
            is_armed = i_msg->data.flag;
            break;
    }

}