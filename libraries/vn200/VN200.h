/**
 * NOTE TO USER:
 *  VN-200 asynchronously streams data updates through UART. The constructor
 *  will enable this behavior, and upon interrupt the appropriate function call
 *  will be made to handle the UART stream. 
 */

/**
 * NOTE TO SELF:
 *  You can configure the device to output this register at a
 *  fixed rate using the Async Data Output Type register (Register 6). Once
 *  configured the data in this register will be sent out with the $VNIMU
 *  header.
 */


#ifndef VN200_H_
#define VN200_H_

#include "mbed.h"
#include <cmath>

struct VN200_COMMON_OUTPUT {
    //      Time
    uint64_t timeStartup    //      Time since startup.
    uint64_t timeGps        //      GPS time.
    uint64_t timeSyncIn     //      Time since last SyncIn trigger.

    //      Estimated attitude as yaw pitch and roll angles. 
    float yaw;              //      deg
    float pitch;            //      deg
    float roll;             //      deg

    //      Estimated attitude as a quaternion.
    float qtn_w;            //      unitless
    float qtn_x;            //      unitless
    float qtn_y;            //      unitless
    float qtn_z;            //      unitless

    //      Compensated angular rate.
    //      COMPENSATED
    float dYaw;             //      rad / s
    float dPitch;           //      rad / s
    float dRoll;            //      rad / s

    //      Estimated position. (LLA)
    double latitude;        //      deg
    double longitude;       //      deg
    double altitude;        //      m

    //      Estimated velocity. (NED)
    float vel_north;        //      m/s
    float vel_east;         //      m/s
    float vel_down;         //      m/s

    //      Estimated acceleration (compensated). (Body)
    //      COMPENSATED
    float accel_north;      //      m/s^2
    float accel_east;       //      m/s^2
    float accel_down;       //      m/s^2

    //      Calibrated uncompensated gyro and accelerometer measurements 
    //      UNCOMPENSATED
    float imu_rate_yaw;
    float imu_rate_pitch;
    float imu_rate_roll;
    float imu_accel_x;
    float imu_accel_y;
    float imu_accel_z;

    magPres         //      Calibrated magnetic (compensated), temperature, and measurements.
    deltaTheta      //      Delta time, theta, and velocity.
    insStatus       //      INS status.
    syncInCnt       //      SyncIn count.
    timeGpsPps      //      Time since last GPS PPS trigger.
    resv            //      Reserved for future use. Should be set to zero
};

class VN200 {
public:
    UARTSerial _uart;
    /**
     * Class constructor
     *
     * @param tx            transmit pin
     * @param rx            receive pin
     * @param baud_rate     baud_rate (must match that of VN200)
     *                      defaults to 115200 Hz
     */
    VN200(PinName tx, PinName rx, int baud_rate);

    /**
     * Begin stream of binary data
     *
     * @param group_rate    which binary stream group is selected (see vn200
     *                      user manual)
     * @param rate_divisor  send rate will be (800.0 / rate_divisor) [Hz]
     */
    void enable_stream(uint16_t rate_divisor);

    /**
     * Writes a uint16 value to the specified register
     *
     */
    void write_reg_uint16(uint16_t reg_num, uint16_t val);

private:
    size_t _active_bits_uint16(uint16_t num) {
        size_t acc = 0;
        for (int i = 0; i < 16; i++) {
            acc += (0b0001 & (num >> i));
        }
        return acc;
    }
};

#endif //   VN200_H_
