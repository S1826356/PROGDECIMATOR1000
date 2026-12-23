#include "lemlib/api.hpp" // IWYU pragma: keep
#include "main.h"
#include "robotDecimator/constants.h"
#include "robotDecimator/autos.h"
#include "robotDecimator/functions.h"
#include "robotDecimator/setup.h"



void opcontrol() {
    pros::lcd::initialize();
    chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
    pros::delay(200);

    pros::Task clawTask(clawTest, nullptr, "Claw Task");
    pros::Task driveTask(driveTest, nullptr, "Drive Task");
    pros::Task dr4bTask(dr4bControl, nullptr, "DR4B Task");


}