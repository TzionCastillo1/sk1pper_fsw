#include "kalman.h"
#include "stdio.h"

error_t kalman_init(kalman_state_1D_t *kalman_state, float init_angle, float R, float P[2][2], float Q[2][2])
{
    if (init_angle < KALMAN_INIT_ANGLE_THRESHOLD)
    {
        kalman_state->X[0] = init_angle;
        kalman_state->X[1] = 0;
        kalman_state->R = R;
        //Copy over contents from initial covariance array
        for(int x = 0; x < 2; x++)
        {
            for(int y = 0; y < 2; y++)
            {
                kalman_state->P[y][x] = P[y][x];
                kalman_state->Q[y][x] = Q[y][x];
            }
        }
    }
    else
    {
        return ERROR_KLMN_INVALID_INIT;
    }
}

error_t kalman_predict(kalman_state_1D_t *kalman_state, float theta_rate, float dt)
{
    float dt_s = KALMAN_MS_TO_S(dt);

    //Capture temp values for computation
    float P_00 = kalman_state->P[0][0];
    float P_01 = kalman_state->P[0][1];
    float P_10 = kalman_state->P[1][0];
    float P_11 = kalman_state->P[1][1];

    float X_0 = kalman_state->X[0];
    float X_1 = kalman_state->X[1];

    //kalman_state->Predict the state vector
    kalman_state->X[0] = X_0 - ( dt_s * X_1) + (dt_s * theta_rate); 

    //kalman_state->Predict the covariance matrix
    /** NOTE: kalman_state->P[1][1] remains unchanged through this computation*/ 
    kalman_state->P[0][0] =  P_00 - (P_10 * dt_s) - ( dt_s * ( P_01 - (P_11 * dt_s) ) ) + (kalman_state->Q[0][0] * dt_s);
    kalman_state->P[0][1] = P_01 - (P_11 * dt_s) + (kalman_state->Q[0][1] * dt_s);
    kalman_state->P[1][0] = P_10 - (P_11 * dt_s) + (kalman_state->Q[1][0] * dt_s);
    kalman_state->P[1][1] = P_11 + (kalman_state->Q[1][1] * dt_s);
}

error_t kalman_update(kalman_state_1D_t *kalman_state, float theta_meas, float dt)
{
    float dt_s = KALMAN_MS_TO_S(dt);

    //Capture temp values for computation
    float R = kalman_state->R;

    float P_00 = kalman_state->P[0][0];
    float P_01 = kalman_state->P[0][1];
    float P_10 = kalman_state->P[1][0];
    float P_11 = kalman_state->P[1][1];

    float X_0 = kalman_state->X[0];
    float X_1 = kalman_state->X[1];

    //Update the State Vector
    kalman_state->X[0] = X_0 - (P_00 * (X_0 - theta_meas)) / (P_00 + R);
    kalman_state->X[1] = X_1 - (P_10 * (X_0 - theta_meas)) / (P_00 + R);

    //Update the covariance matrix
    kalman_state->P[0][0] = -P_00*( P_00 / (P_00 + R) - 1 );
    kalman_state->P[0][1] = -P_01*( P_00 / (P_00 + R) - 1 );
    kalman_state->P[1][0] = P_10 - P_00*P_10 / (P_00 + R);
    kalman_state->P[1][1] = P_11 - P_01*P_10/ (P_00 + R);

    //Re-symmetrize the covariance matrix
    float P_non_diag = (kalman_state->P[0][1] + kalman_state->P[1][0]) / 2; 
    kalman_state->P[0][1] = P_non_diag;
    kalman_state->P[1][0] = P_non_diag;
}

float kalman_get_angle(kalman_state_1D_t *kalman_state)
{
    return kalman_state->X[0];
}

error_t kalman_reset(kalman_state_1D_t *kalman_state)
{
    return ERROR_OK;
}
