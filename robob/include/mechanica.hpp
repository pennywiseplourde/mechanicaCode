#pragma once

#include "pros/apix.h"
#include "liblvgl/lvgl.h"

// 2 optical for toggles

// 1 rotation for wrist

// 1 rotation for cascade

// 1 ai for goals and pins

extern "C" void drawLobsterImage();
extern "C" void drawJudgeImage();
extern "C" void drawBibiImage();

inline pros::Controller master(pros::E_CONTROLLER_MASTER); // Makes the controller into an object called master, I think. This was automatically generated when I made the project.
inline pros::Controller partner(pros::E_CONTROLLER_PARTNER); // Make a controller object incase of a partner controller

inline signed char portFrontMotor = -19; // All of these need to be changed later to add the actual ports
inline signed char portBackMotor = 20; // Integer means port, polarity means forward(+)/reversed(-)
inline signed char starFrontMotor = -17;
inline signed char starBackMotor = 18;
inline signed char intakeMotor = 16;
inline signed char portCascadeMotor = 15;
inline signed char starCascadeMotor = -14;
inline signed char clawMotor = -2;
inline signed char clawIntakeMotor = -3;
inline uint8_t visionPort = 9;
inline signed char inertialPort = 10;

inline pros::MotorGroup portMG({portFrontMotor, portBackMotor}); // Creates the motor group for the port side
inline pros::MotorGroup starMG({starFrontMotor, starBackMotor}); // Creates the motor group for the star side
inline pros::Motor intake({intakeMotor});	// Creates the motor for the pin intake
inline pros::MotorGroup cascade({portCascadeMotor, starCascadeMotor}); // Creates the motor group for the cascade lift
inline pros::Motor claw({clawMotor}); // Creates the motor for the claw
inline pros::Motor clawIntake({clawIntakeMotor});

inline pros::Vision vision({visionPort});

inline int HALF_SPEED = 127 / 2;

enum autoside_ {
    clos,
    far
};

inline autoside_ autoside = autoside_::far;

void auto_close ();
void auto_far ();

// make 0 ignore the timer for all actions to allow multitasking

inline void halt() {

    portMG.move(0);
    starMG.move(0);

}

inline void haltAll() {

    portMG.move(0);
    starMG.move(0);
    intake.move(0);
    cascade.move(0);
    claw.move(0);
    clawIntake.move(0);

}

inline void pivot (int theta) {

    portMG.move(theta);
    starMG.move(theta * -1);

}

inline void left(int theta, int time = 0) {
    portMG.move(theta);
    starMG.move(theta * -1);
    pros::delay(time);
}

inline void right(int theta, int time = 0) {
    portMG.move(theta * -1);
    starMG.move(theta);
    pros::delay(time);
}

inline void drive (int hi, int time) {
    portMG.move(hi);
    starMG.move(hi);
    pros::delay(time);
}

inline void reverse (int hi, int time = 0) {
    portMG.move(-hi);
    starMG.move(-hi);
    pros::delay(time);
}

inline void hold () {
    portMG.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    starMG.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    portMG.brake();
    starMG.brake();
}

inline void coast () {
    portMG.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
    starMG.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
    portMG.brake();
    starMG.brake();
}

inline void brake () {
    portMG.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
    starMG.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
    portMG.brake();
    starMG.brake();
}

inline void open (int hi, int time) {
    claw.move(hi);
    pros::delay(time);
    claw.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    claw.brake();
}

inline void drop (int time) {
    clawIntake.move(-127);
    pros::delay(time);
    clawIntake.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    clawIntake.brake();
}

inline void close (int hi, int time) {
    claw.move(-hi);
    pros::delay(time);
    claw.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    claw.brake();
}

inline void rise (int hi, int time) {
    cascade.move(hi);
    pros::delay(time);
    if (time != 0) {
        cascade.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
        cascade.brake();
    }
}

inline void fall (int hi, int time) {
    cascade.move(-hi);
    pros::delay(time);
    cascade.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    cascade.brake();
}

inline void pickup (int time) {
    clawIntake.move(127);
    pros::delay(time);
    if (time != 0) {
        clawIntake.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
        clawIntake.brake();
    }
}

inline void induct (int hi, int time) {
    intake.move(hi);
    pros::delay(time);
    intake.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    intake.brake();
}

