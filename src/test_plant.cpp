#include <Arduino.h>
#include <config.h>

#include <esp32_Encoder.h>
#include <ESP32Servo.h>

#include <PIDF.h>
#include <motor.h>
#include <config.h>

float max_val = 1023.0;
float min_val = -max_val;
float Kp = 5.5;
float Ki = 0.3;
float i_min = -max_val;
float i_max = max_val;
float Kd = 0.5;
float Kf = 0.0;
float error_tolerance = 1; // 0.75 degrees

int target_position = 0;


PIDF motor_PIDF(min_val, max_val, Kp, Ki, i_min, i_max , Kd, Kf, error_tolerance);
Controller motor(Controller::Drive2pin, PWM_FREQUENCY, PWM_BITS, MOTOR_INV, MOTOR_BRAKE, MOTOR_PWM, MOTOR_IN_A, MOTOR_IN_B);
esp32_Encoder encoder(MOTOR_ENCODER_PIN_A, MOTOR_ENCODER_PIN_B,
					  ENCODER_PULSES_PER_REVOLUTION, MOTOR_ENCODER_INV, MOTOR_ENCODER_RATIO, WHEEL_DIAMETER);
Servo servo;

bool moveLeadToPositionMM(float target_mm, int speed = 1023) {

    // --- Conversion factor ---
    const float counts_per_mm =
        (ENCODER_COUNTS_PER_REV * MOTOR_ENCODER_RATIO * LEAD_SCREW_GEAR_RATIO) / LEAD_SCREW_PITCH_MM_PER_REV;

    // --- Clamp target to safe range (optional) ---
    // const float MIN_MM = 0.0;
    // const float MAX_MM = 300.0;
    // target_mm = constrain(target_mm, MIN_MM, MAX_MM);

    // --- Convert target mm → encoder counts ---
    long target_counts = target_mm * counts_per_mm;

    // --- Read current position ---
    long current_counts = encoder.read();

    // --- Error ---
    long error_counts = target_counts - current_counts;
    float error_mm = error_counts / counts_per_mm;
    Serial.println("Target mm: " + String(target_mm) + ", Current mm: " + String(current_counts / counts_per_mm) + ", Error mm: " + String(error_mm));

    // --- Stop condition ---
    const float error_tolerance_mm = 0.10;   // ตั้ง tolerance
    if (abs(error_mm) <= error_tolerance_mm) {
        motor.spin(0);
        return true;
    }

    if (error_mm > 0) {
        // move forward
        motor.spin(speed);
    } else {
        // move backward
        motor.spin(-speed);
    }
    delay(10);

    // // --- PID output ---
    // int output = motor_PIDF.compute(target_counts, current_counts);

    // // --- Limit output (protect motor) ---
    // const int MAX_OUTPUT = 255;  // ปรับตาม driver / PWM
    // output = constrain(output, -MAX_OUTPUT, MAX_OUTPUT);

    // // --- Deadband (prevent jitter around small outputs) ---
    // const int DEAD_BAND = 5;
    // if (abs(output) < DEAD_BAND) output = 0;

    // // --- Drive motor ---
    // motor.spin(output);

    return false;
}



void setup(){
	Serial.begin(115200);
    servo.attach(SERVO_PIN, SERVO_MIN_PULSE_WIDTH, SERVO_MAX_PULSE_WIDTH);

	// set starting count value after attaching
    servo.writeMicroseconds(1225);
	encoder.reset();
    // while(!moveLeadToPositionMM(-20.0f, 700));
    while(!moveLeadToPositionMM(-200.0f));
	encoder.reset();
    // while(!moveLeadToPositionMM(5.0f));
    while(!moveLeadToPositionMM(12.5f));
    while(!moveLeadToPositionMM(47.0f)){
        servo.writeMicroseconds(800);
    }
    delay(750);
    servo.writeMicroseconds(1225);
    delay(500);
    while(!moveLeadToPositionMM(0.0f, 1023));
    

    for(int i=0; i<2; i++){
        while(!moveLeadToPositionMM(5.0f));
        while(!moveLeadToPositionMM(25.0f, 650)){
            servo.writeMicroseconds(800);
        }
        servo.writeMicroseconds(1150);
        delay(500);
        while(!moveLeadToPositionMM(0.0f, 1023));
        // servo.writeMicroseconds(1225);
        delay(500);
    }


    while(!moveLeadToPositionMM(5.0f));
    while(!moveLeadToPositionMM(25.0f, 650)){
        servo.writeMicroseconds(800);
    }
    while(!moveLeadToPositionMM(0.0f));
    servo.writeMicroseconds(1050);
    delay(500);
    servo.writeMicroseconds(800);
    delay(500);
    servo.writeMicroseconds(1050);
    delay(500);
    servo.writeMicroseconds(800);
    delay(500);
    // while(!moveLeadToPositionMM(5.0f));
    while(!moveLeadToPositionMM(60.0f, 1023));
    // while(!moveLeadToPositionMM(170.0f));
    servo.writeMicroseconds(1225);
    while(!moveLeadToPositionMM(200.0f));

	// Serial.println("Encoder Start = " + String((int32_t)encoder.read()));
}

void loop(){
	// Loop and read the count
    // if (Serial.available()) {
    //     String input = Serial.readStringUntil('\n');
    //     target_position = input.toFloat();
    // }
    
    // motor.spin(motor_PIDF.compute(target_position, encoder.read()));
	// Serial.print("Encoder count = " + String((int32_t)encoder.read()));
	// Serial.println(", Motor RPM = " + String((int32_t)encoder.getRPM()));
	// motor.spin(-1023);
}