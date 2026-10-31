#include "main.h"
#include <cmath>
#include "mechanica.hpp"

/**
 * A callback function for LLEMU's center button.
 *
 * When this callback is fired, it will toggle line 2 of the LCD text between
 * "I was pressed!" and nothing.
 */
void on_center_button() {
	static bool pressed = false;
	pressed = !pressed;
	if (pressed) {
		pros::lcd::set_text(2, "I was pressed!");
	} else {
		pros::lcd::clear_line(2);
	}
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	pros::lcd::initialize();
	pros::lcd::set_text(1, "Let it ride");

	pros::lcd::register_btn1_cb(on_center_button);
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {

	/* for (int i = 0; i < 2; i++) { // Repeat twice

		portMG.move(80); // Move the robot forward a couple of inches
		starMG.move(80);

		pros::delay(600); 

		portMG.move(-50); // Move the robot backward a couple of inches
		starMG.move(-50);

		pros::delay(600);

	}

	portMG.move(0); // Stop moving
	starMG.move(0);

	int k = 60;
	int j = 350;
	int h = -80;
	int g = 800;
	int f = 127;
	int l = 300;

	// positive pivot for right, negative for left

	drive(h);

	pros::delay(100);

	pivot(k);

	pros::delay(j);

	halt();

	claw.move(f);

	pros::delay(l);

	claw.move(0);

	portMG.move(h);
	starMG.move(h);


	pros::delay(g);

	portMG.move(-10);
	starMG.move(-10);

	pros::delay(100);

	halt();

	claw.move(f / 2);

	pros::delay(l / 1.5);

	claw.move(0);
	claw.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
	claw.brake();

	clawIntake.move(-80);

	pros::delay(1000);

	clawIntake.move(0);

	claw.move(f / 2);

	pros::delay(l / 2);

	claw.move(0);
	claw.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
	claw.brake();

	portMG.move(-h);
	starMG.move(-h);


	pros::delay(g / 4);

	haltAll();

	// New stuff undernearth here

	drive(-80);

	halt();

	claw.move(100);

	pivot(-65);

	pros::delay(230);

	haltAll();

	drive(-60);

	pros::delay(650);

	haltAll();

	claw.move(-100);

	pros::delay(700);

	haltAll();

	clawIntake.move(127);

	pros::delay(1000);

	haltAll(); */ 

	drive(63, 400);

	brake();

	reverse(63, 200);

	coast();

	pros::delay(200);

	brake();

	drive(63, 400);

	hold();

	reverse(63, 600);

	coast();

	pros::delay(200);

	brake();

	right(63, 490);

	hold();

	pros::delay(100);

	open(127, 280);

	reverse(63, 620);

	brake();

	reverse(20, 100);

	brake();

	pros::delay(200);

	drop(700);

	// first pin drop

	drive(63, 200);

	brake();

	left(63, 380);

	hold();

	open(127, 300);

	clawIntake.move(127);

	reverse(63, 690);

	brake();

	close(127, 310);

	pros::delay(400);

	open(127, 200);

	/* rise(80, 830);

	right(63, 560); */

	right(63, 0);

	rise(80, 560);

	brake();

	rise(80, 270);

	brake();

	reverse(63, 770);

	brake();

	reverse(20, 100);

	brake();

	fall(80, 350);

	drop(300);

	// second pin drop

	hold();

	clawIntake.move(-127);

	cascade.move(80);

	pros::delay(500);

	clawIntake.brake();

	cascade.brake();

	drive(63, 300);

	brake();

	left(63, 240);

	brake();

	reverse(63, 810);

	brake();

	clawIntake.move(127);

	pros::delay(100);

	fall(80, 500);

	close(63, 220);

	pros::delay(200);

	clawIntake.brake();

	hold();

	open(63, 300);

	right(63, 0);

	int j = 500;

	rise(80, j);

	brake();

	reverse(63, 0);

	rise(80, 1700 - j);

	brake();

	close(80, 150);

	clawIntake.move(-127);

	pros::delay(5000);
	

	return;
}

double srCurveMotor(auto x) {

	x = x / 127;
	x = sqrt(x);
	x = x * 127;

	return x;

}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {

	int port; // Init the variables used during the while loop
	int star;
	bool done = false;
	int dir;
	int pivot;
	int L1; // Controller input variables
	int L2;
	int R1;
	int R2;
	int UP;
	int DOWN;
	int X;
	int B;


	// Settings 
	int intakeVelocity = 127;
	int intakeReverseVelocity = -127;
	int clawUpVelocity = 127;
	int clawDownVelocity = -80;
	int cascadeUpVelocity = 127;
	int cascadeDownVelocity = -127;
	int clawIntakeVelocity = 127;
	int clawIntakeReverseVelocity = -127;
	


	while (!done) { // Running loop, the code in these brackets will loop until the game ends
		dir = master.get_analog(ANALOG_LEFT_Y); // Gets the forward/back from the left joystick
		pivot = master.get_analog(ANALOG_RIGHT_X); //gets the left/right from the right joystick
		L1 = master.get_digital(DIGITAL_L1);
		L2 = master.get_digital(DIGITAL_L2);
		R1 = master.get_digital(DIGITAL_R1);
		R2 = master.get_digital(DIGITAL_R2);
		UP = master.get_digital(DIGITAL_UP);
		DOWN = master.get_digital(DIGITAL_DOWN);
		X = master.get_digital(DIGITAL_X);
		B = master.get_digital(DIGITAL_B);


		// if L1, Intake out, if L2, Intake out
		
		if (L1) {
			intake.move(intakeVelocity);
		} else if (L2) {
			intake.move(intakeReverseVelocity);
		} else {
			intake.move(0);
		}

		// If X, Claw up, if B, Claw down

		if (X) {
			claw.move(clawUpVelocity);
		} else if (B) {
			claw.move(clawDownVelocity);
		} else {
			claw.move(0);
			claw.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
			claw.brake();
		}

		// If Down, cascade down, if up, cascade up

		if (DOWN) {
			cascade.move(cascadeDownVelocity);
		} else if (UP) {
			cascade.move(cascadeUpVelocity);
		} else {
			cascade.move(0);
			cascade.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
			cascade.brake();
		}

		// R1, Claw clamp, if R2, Claw release

		if (R1) {
			clawIntake.move(clawIntakeVelocity);
		} else if (R2) {
			clawIntake.move(clawIntakeReverseVelocity);
		} else {
			clawIntake.move(0);
			clawIntake.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
			clawIntake.brake();
		}


		// pivot = std::round(srCurveMotor(pivot));


		port = dir + pivot; // the math for driving/turning the drive train.
		star = dir - pivot;


		/* I use port and starboard (or star for short) when refering to the sides,
		because left and right can be ambiguous and confusing*/

		portMG.move(port); // Powers the port motors, minus any amount of turning
		starMG.move(star); // Powers the starboard motors, sum any amount of turning

		pros::delay(20); // This marks the polling rate, this programs polls user input every 20ms

	}
}