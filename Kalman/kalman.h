/**
 * @file kalman.h
 * @author Tzion Castillo (tzionmcastillo@gmail.com)
 * @brief This is a 3dof linear Kalman Filter developed for initial use on Sk1pper.
 * @version 0.1
 * @date 2026-11-07
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#ifndef KALMAN_H
#define KALMAN_H

#include "errors.h"

#define KALMAN_INIT_ANGLE_THRESHOLD (3.14/4.0)
#define KALMAN_MS_TO_S(MS) ((MS) / (1000.0f))

/**
 * @brief Contains all of the persistant data needed for the kalman filter 
 * 
 */
typedef struct kalman_state_1D_t
{
    /* State vector [theta, theta_dot_bias] */
    float X[2];

    /* State covariance matrix */
    float P[2][2];

    /* Process (Gyro) covariance matrix */
    float Q[2][2];

    /* (Acc) Measurement covariance matrix */
    float R;

}kalman_state_1D_t;

//Q - Do I need some way to set the initial noise estimates/weights for each of the sensors?
//A - I need to set the initial covariance matrix, which should be based on sensor noise specifications
//Q - How can I have this configured at run time so that havign a new sensor doesn't require modification
// to this module?
//A - Could be a simple 2 dimensional array?

/**
 * @brief Initialize the kalman filter 
 * 
 * @param kalman_state structure containing the state vector and covariance matrix
 * @param angle_init initial angle. Should be less than pi/4 radians.
 * @param R Measurement covariance
 * @param P initial estimate covariance matrix - typically diagonals only
 * @param Q Process covariance matrix - typically diagonals only
 * @return error_t 
 */
error_t kalman_init(kalman_state_1D_t *kalman_state, float init_angle, float R, float P[2][2], float Q[2][2]);

/**
 * @brief 
 * 
 * @param kf pointer to the kalman filter handle 
 * @param theta_rates angular velocity values in the body frame [x, y, z] (rad/s)
 * @param dt difference in time since last predict step (ms)
 * @return error_t 
 */
error_t kalman_predict(kalman_state_1D_t *kalman_state, float theta_rate, float dt);

/**
 * @brief 
 * 
 * @param kf pointer to the kalman filter handle 
 * @param theta_meas measured orientation values in the world frame [roll, pitch, yaw] (rad)
 * @param dt difference in time since last update step (ms)
 * @return error_t 
 */
error_t kalman_update(kalman_state_1D_t *kalman_state, float theta_meas, float dt);

float kalman_get_angle(kalman_state_1D_t *kalman_state);

error_t kalman_reset(kalman_state_1D_t *kalman_state);

#endif //KALMAN_H