/**
 * This file fixes a multi-definition error somehow some ima just roll with it
 */

#include "main.h"

pros::MotorGroup Hardware::left_motors({10, 17});
pros::MotorGroup Hardware::right_motors({1, 18});

pros::MotorGroup Hardware::cascade({-15, 19});
pros::Rotation Hardware::cascadeRotation(2);
pros::adi::Button Hardware::cascadeZero('E');
void task() {
    Hardware::cascadeState.store(Hardware::_CascadeState::ZEROING);

    if (Hardware::cascadeZero.get_value()) {
        Hardware::cascade.move(127);
        while (Hardware::cascadeZero.get_value()) pros::delay(10);
        Hardware::cascade.move(0);
    }

    Hardware::cascade.move(-65);
    bool a = true;
    while (!Hardware::cascadeZero.get_value()) {
        if (pros::Task::notify_take(true, 0) > 0) {
            a = false;
            break;
        }
        pros::delay(5);
    }
    Hardware::cascade.move(0);

    while (Hardware::cascade.get_actual_velocity()) pros::delay(100);

    Hardware::cascadeRotation.reset_position();

    if (a) Hardware::cascadeState.store(Hardware::_CascadeState::ZEROED);
    else Hardware::cascadeState.store(Hardware::_CascadeState::NOTZEROED);
}
pros::Task Hardware::zeroCascade() {
    return pros::Task(task, "Cascade Zeroing");
}

pros::Motor Hardware::claw(-4);
bool Hardware::clawClosed = 0;
int Hardware::clawPositions[] = {-1,-1};

#ifdef IMU
pros::Imu Hardware::imu(9);
#else
pros::Rotation Hardware::chassisL(10);
pros::Rotation Hardware::chassisR(10);
#endif