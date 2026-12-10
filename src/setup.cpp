/**
 * This file fixes a multi-definition error somehow some ima just roll with it
 */

#include "main.h"

pros::MotorGroup Hardware::left_motors({10, 17});
pros::MotorGroup Hardware::right_motors({1, 18});

pros::MotorGroup Hardware::cascade({15, -19});
pros::Rotation Hardware::cascadeRotation(-2);
pros::adi::Button Hardware::cascadeZero('E');
void task() {
    Hardware::cascadeState.store(Hardware::_CascadeState::ZEROING);

    if (!cascadeZero.get_value()) {
        cascade.move(127);
        while (!cascadeZero.get_value()) pros::delay(10);
        cascade.move(0);
    }

    cascade.move(-65);
    while (cascadeZero.get_value()) pros::delay(5);
    cascade.move(0);

    cascadeRotation.reset_position();

    Hardware::cascadeState.store(Hardware::_CascadeState::ZEROED);
}
pros::task_t zeroCascadeTask = pros::Task::create(&task, "Cascade Zeroing");
pros::Task zeroCascade() {
    return pros::Task(zeroCascadeTask);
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