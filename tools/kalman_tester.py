import ctypes
import math
import numpy as np
import argparse
import matplotlib.pyplot as plt


class kalman_state_1D_t(ctypes.Structure):
    _fields_=[
        ('X', np.ctypeslib.ndpointer(dtype=np.float32, ndim=1, flags="C_CONTIGUOUS")),
        ('P', np.ctypeslib.ndpointer(dtype=np.float32, ndim=2, flags="C_CONTIGUOUS")),
        ('Q', np.ctypeslib.ndpointer(dtype=np.float32, ndim=2, flags="C_CONTIGUOUS")),
        ('R', ctypes.c_float)
    ]

kf_state = kalman_state_1D_t()


class kalman_filter:
    def __init__(self):
        self.lib = ctypes.CDLL('./Kalman/kalman.so')

        # init params & return types
        self.lib.kalman_init.argtypes = (ctypes.POINTER(kalman_state_1D_t), ctypes.c_float, ctypes.c_float, 
                                         np.ctypeslib.ndpointer(dtype=np.float32, ndim=2, flags="C_CONTIGUOUS"),
                                         np.ctypeslib.ndpointer(dtype=np.float32, ndim=2, flags="C_CONTIGUOUS"))
        self.lib.kalman_init.restype = ctypes.c_int

        # predict params & return types
        self.lib.kalman_predict.argtypes = (ctypes.POINTER(kalman_state_1D_t), ctypes.c_float, ctypes.c_float)
        self.lib.kalman_predict.restype = ctypes.c_int

        #update params & return types
        self.lib.kalman_update.argtypes = (ctypes.POINTER(kalman_state_1D_t), ctypes.c_float, ctypes.c_float)
        self.lib.kalman_update.restype = ctypes.c_int

        #get angle params & return types
        self.lib.kalman_get_angle.argtypes = (ctypes.POINTER(kalman_state_1D_t),)
        self.lib.kalman_get_angle.restype = ctypes.c_float

        # reset params & return types
        self.lib.kalman_reset.argtypes = (ctypes.POINTER(kalman_state_1D_t),)
        self.lib.kalman_reset.restype = ctypes.c_int

        #create c module state variable
        self.kalman_state = kalman_state_1D_t()

    # init angle (rad), R (measurement error variance)
    def init(self, init_angle: float, R: float, P:np.array, Q:np.array):
        self.lib.kalman_init(ctypes.byref(self.kalman_state), init_angle, R, P, Q)

    # theta_rate (rad/s), dt (ms)
    def predict(self, theta_rate: float, dt: float):
        self.lib.kalman_predict(ctypes.byref(self.kalman_state), theta_rate, dt)

    # theta_meas (rad), dt (ms)
    def update(self, theta_meas: float, dt: float):
        self.lib.kalman_update(ctypes.byref(self.kalman_state), theta_meas, dt)

    def get_angle(self) -> float:
        angle = self.lib.kalman_get_angle(ctypes.byref(self.kalman_state));
        #print(f"Angle: {angle}")
        return angle

def imu_to_pitch(imu_vec: np.array) -> float:
    return math.atan2(-imu_vec[0], math.sqrt( (imu_vec[1]**2) + (imu_vec[2]**2) ) )

def imu_to_roll(imu_vec: np.array) -> float:
    return math.atan2(imu_vec[1], imu_vec[2])


if __name__ == "__main__":
    #parse program arguments
    parser = argparse.ArgumentParser(description="Program for testing the C kalman implementation against simulated IMU data")
    parser.add_argument("-c", "--case", type=int, default=0, help="Specify the simulation case to test against")
    args = parser.parse_args()

    print(f"Testing against case: {args.case}")
    
    #Load data from csvs
    filename = "tools/sims/case_" + str(args.case) + "_imu_sim.csv"
    print(f"opening file: {filename}")

    data = np.genfromtxt(filename, delimiter=',')
    print(data)

    #intialize the kalman filter module
    P_init = np.array([[10.0, 0.0], [0.0, 100.0]], dtype=np.float32)
    Q_init = np.array([[0.000089, 0.0],[0.0, 1.0e-5]], dtype=np.float32)
    roll_kf = kalman_filter()
    roll_kf.init(0, 3.658e-01, P_init, Q_init)

    #test_kf = kalman_filter()
    #test_kf.init(0, 3.658e-08, P_init, Q_init)

    pitch_kf = kalman_filter()
    #pitch_kf.init(0, 3.658e-08, P_init, Q_init)

    kf_output = np.empty((0,4), dtype=float)

    #iterate through data & run filter against each sample
    for sample in data[1:]:
        # throw away the first 'sample' because it was the header row
        #if sample[0]:
            #get IMU angle estimates
            #[Accel X, Accel Y, Accel Z]
            roll_imu = imu_to_roll(sample[7:10])
            pitch_imu = imu_to_pitch(sample[7:10])

            #Predict using gyro angular rates
            roll_kf.predict(sample[10], 1.0)
            #pitch_kf.predict(sample[11], 0.001)

            #Update estimate using IMU angles
            roll_kf.update(roll_imu, 1.0)
            #pitch_kf.update(pitch_imu, 0.001)

            #Fetch estimates from kalmans
            roll_est = roll_kf.get_angle()
            pitch_est = pitch_kf.get_angle()

            #Update output array
            kf_output = np.append(kf_output, [[roll_imu, pitch_imu, roll_est, pitch_est]], axis=0)

    print(f"\nkf output: {kf_output}")
    #TODO: Graph kf_output vs ground truth
    t = data[1:,0]

    roll_truth = data[1:,6]
    pitch_truth = data[0:,5]

    fig, (ax_roll, ax_pitch)  = plt.subplots(1,2)
    ax_roll.plot(t, roll_truth, label='Ground Truth')
    ax_roll.plot(t, kf_output[:,0], label='IMU Only')
    ax_roll.plot(t, kf_output[:,2], label='Estimate')
    ax_roll.legend()

    ax_roll.set(xlabel='time (s)', ylabel='angle (rad)',
           title='Roll')
    ax_roll.grid()

    #ax_pitch.plot(t, pitch_truth, label='Ground Truth')
    #ax_pitch.plot(t, kf_output[:,1], label='IMU Only')
    #ax_pitch.plot(t, kf_output[:,3], label='Estimate')
    #ax_roll.legend()

    #ax_pitch.set(xlabel='time (s)', ylabel='angle (rad)',
    #       title='Pitch')
    #ax_pitch.grid()
    plt.legend()
    plt.show()

