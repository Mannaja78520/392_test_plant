#ifndef ESP32_HARDWARE_H
#define ESP32_HARDWARE_H

    //define your robot' specs here
    #define MOTOR_RPM 400.0f                                            // motor's max RPM          
    #define MAX_RPM_RATIO 0.85f                                             // max RPM allowed for each MAX_RPM_ALLOWED = MOTOR_MAX_RPM * MAX_RPM_RATIO          
    #define MOTOR_MAX_RPM  MOTOR_RPM * MAX_RPM_RATIO
    #define MOTOR_OPERATING_VOLTAGE 12                                      // motor's operating voltage (used to calculate max RPM)
    #define MOTOR_POWER_MAX_VOLTAGE 12                                      // max voltage of the motor's power source (used to calculate max RPM)
    #define MOTOR_POWER_MEASURED_VOLTAGE 12                                 // current voltage reading of the power connected to the motor (used for calibration)
    #define ENCODER_PULSES_PER_REVOLUTION 16                                // encoder 1 pulse

    #define ENCODER_TICKS 4                                                 // encoder ticks
    #define ENCODER_COUNTS_PER_REV ENCODER_PULSES_PER_REVOLUTION * ENCODER_TICKS  // wheel1 encoder's no of ticks per rev
    #define WHEEL_DIAMETER 1.0f                                           // wheel's diameter in meters
    #define ODOM_TICKS_SIGN (-1.0f)                                          // flip odom if forward travel reports negative distance
    // #define LR_WHEELS_DISTANCE 0.335                                        // distance between left and right wheels
    #define PWM_BITS 10                                                     // PWM Resolution of the microcontroller
    #define PWM_FREQUENCY 20000                                             // PWM Frequency
    #define PWM_Max 1023
    #define PWM_Min PWM_Max * -1          
    #define PWM_SPIN_Max (int)(PWM_Max * 1.0f)                          // max PWM value used in spin control                             
    #define PWM_STEER_Max (int)(PWM_Max * 0.65)                          // max PWM value used in spin control                             


    // INVERT MOTOR DIRECTIONS
    #define MOTOR_INV false

    // INVERT ENCODER DIRECTIONS
    #define MOTOR_ENCODER_INV true

    //  Motor Brake
    #define MOTOR_BRAKE true

    // Motor 1 Parameters
    #define MOTOR_PWM  -1
    #define MOTOR_IN_A 38
    #define MOTOR_IN_B 37

    // Encoder 1 Parameter
    #define MOTOR_ENCODER_INCRIMENT -1
    #define MOTOR_ENCODER_PIN_A 36
    #define MOTOR_ENCODER_PIN_B 35
    #define MOTOR_ENCODER_GEAR 22.0f
    #define MOTOR_ENCODER_PULLEY 41.0f
    #define MOTOR_ENCODER_RATIO (MOTOR_ENCODER_PULLEY / MOTOR_ENCODER_GEAR)

    // Servo Parameters
    #define SERVO_PIN 39
    #define SERVO_MIN_PULSE_WIDTH 500
    #define SERVO_MAX_PULSE_WIDTH 2500

    // Lead screw Parameters
    #define LEAD_SCREW_PITCH_MM_PER_REV 2.0f  // Lead screw pitch in mm/rev
    #define LEAD_SCREW_MOTOR_GEAR 10.0f
    #define LEAD_SCREW_PULLEY_GEAR 15.0f
    #define LEAD_SCREW_GEAR_RATIO (LEAD_SCREW_PULLEY_GEAR / LEAD_SCREW_MOTOR_GEAR)

    // I2C communication
    #define SCL_PIN 22
    #define SDA_PIN 21

#endif
