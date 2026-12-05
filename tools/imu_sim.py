import numpy as np
from scipy.spatial.transform import Rotation

dt = 0.001 # 1kHz
t = np.arrange(0, 10, dt)
g = 9.81 #(m/s/s)

#Sinusoidal roll motion in rad
truth_roll = 0.2 * np.sin(2*np.pi * 0.5 * t)
truth_pitch = np.zeros_like(t)
truth_yaw = np.zeros_like(t)

truth_roll_rate = np.gradient(truth_roll, dt)
truth_pitch_rate = np.gradient(truth_pitch, dt)
truth_yaw_rate = np.gradient(truth_yaw, dt)

#ICM_42688P Noise characterisitics
GYRO_NOISE_DENSITY = 0.0028 #deg/s/sqrt(Hz) from datasheet
GYRO_BIAS = 0.5 # deg/s, (WAG, not from datasheet)
ACCEL_NOISE_DENSITY = 0.00014 # g/sqrt(Hz) from datasheet

gyro_noise_std = GYRO_NOISE_DENSITY * np.sqrt(1.0/dt) * (np.pi / 180.0)

#calculate the simulated gyro readings
#added in the gyro bias as a random variable since it will vary run to run a bit
sim_gyro_x = truth_roll_rate + np.random.normal(0, gyro_noise_std, len(t)) \
            + np.random.uniform(-GYRO_BIAS, GYRO_BIAS) * (np.pi/180.0)

sim_gyro_y = truth_pitch_rate + np.random.normal(0, gyro_noise_std, len(t)) \
            + np.random.uniform(-GYRO_BIAS, GYRO_BIAS) * (np.pi/180.0)

sim_gyro_z = truth_yaw_rate + np.random.normal(0, gyro_noise_std, len(t)) \
            + np.random.uniform(-GYRO_BIAS, GYRO_BIAS) * (np.pi/180.0)

#calculate the simulated imu readings
sim_imu_x = -g







