#include "mechanica.hpp"

void auto_close () {

    induct(127, 600);

    left(100);

    int o = 300;
    int l = 230;

    open(127, l);

    hold();

    open(127, o - l);

    reverse(HALF_SPEED, 600);

    hold();

    drop(150);

    //

    pros::delay(200);

    open(127, 100);

    drive(HALF_SPEED, 200);

    hold();

    pros::delay(50);

    left(150, 200);

    hold();

    int r = 700;
    int ri = 400;
    int cl = 100;

    reverse(HALF_SPEED, 0);

    rise(127, 0);

    close(127, cl);

    rise(127, ri - cl);

    reverse(HALF_SPEED, r - ri);

    hold();

    pros::delay(50);

    right(HALF_SPEED, 335);

    hold();

    pros::delay(30);

    reverse(HALF_SPEED, 485);

    hold();

    pros::delay(20);

    pickup(0);

    fall(127, 170);

    pickup(100);

    haltAll();

    return;

}

void auto_far () {

    induct(127, 600);

    right(185);

    int o = 280;
    int l = 230;

    open(127, l);

    hold();

    open(127, o - l);

    reverse(HALF_SPEED, 670);

    hold();

    pros::delay(100);

    drop(150);

    //

    pros::delay(50);

    open(127, 100);

    drive(HALF_SPEED, 200);

    hold();

    pros::delay(50);

    left(100, 200);

    haltAll();
}
