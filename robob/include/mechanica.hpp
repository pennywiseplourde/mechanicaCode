#pragma once

#include "pros/apix.h"
#include "liblvgl/lvgl.h"

// 2 optical for toggles

// 1 rotation for wrist

// 1 rotation for cascade

// 1 ai for goals and pins

extern "C" void drawLobsterImage();
extern "C" void drawJudgeImage();

pros::Controller master(pros::E_CONTROLLER_MASTER); // Makes the controller into an object called master, I think. This was automatically generated when I made the project.
pros::Controller partner(pros::E_CONTROLLER_PARTNER); // Make a controller object incase of a partner controller

signed char portFrontMotor = -19; // All of these need to be changed later to add the actual ports
signed char portBackMotor = 20; // Integer means port, polarity means forward(+)/reversed(-)
signed char starFrontMotor = -17;
signed char starBackMotor = 18;
signed char intakeMotor = 16;
signed char portCascadeMotor = 15;
signed char starCascadeMotor = -14;
signed char clawMotor = -2;
signed char clawIntakeMotor = -3;
signed char visionPort = 9;
signed char inertialPort = 10;

pros::MotorGroup portMG({portFrontMotor, portBackMotor}); // Creates the motor group for the port side
pros::MotorGroup starMG({starFrontMotor, starBackMotor}); // Creates the motor group for the star side
pros::Motor intake({intakeMotor});	// Creates the motor for the pin intake
pros::MotorGroup cascade({portCascadeMotor, starCascadeMotor}); // Creates the motor group for the cascade lift
pros::Motor claw({clawMotor}); // Creates the motor for the claw
pros::Motor clawIntake({clawIntakeMotor});

pros::Vision vision({visionPort});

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

inline void left(int theta, int time) {
    portMG.move(theta * -1);
    starMG.move(theta);
    pros::delay(time);
}

inline void right(int theta, int time) {
    portMG.move(theta);
    starMG.move(theta * -1);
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
    portMG.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    starMG.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    portMG.brake();
    starMG.brake();
}

inline void coast () {
    portMG.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    starMG.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    portMG.brake();
    starMG.brake();
}

inline void brake () {
    portMG.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    starMG.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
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
    cascade.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    cascade.brake();
}

inline void fall (int hi, int time) {
    cascade.move(-hi);
    pros::delay(time);
    cascade.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    cascade.brake();
}

inline void pickup (int time) {
    clawIntake.move(127);
    pros::delay(time);
    clawIntake.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    clawIntake.brake();
}

inline void induct (int hi, int time) {
    intake.move(hi);
    pros::delay(time);
    intake.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    intake.brake();
}

