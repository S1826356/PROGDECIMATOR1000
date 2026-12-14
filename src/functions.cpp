#include "lemlib/api.hpp" // IWYU pragma: keep
//#include "main.h"
#include "robotDecimator/constants.h"
#include "robotDecimator/setup.h"

//#include <cstdint>

void driveTest(void * param) {
    while (true) {
        double forward = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        double turn = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
        // feed directly to chassis arcade (LEMlib handles scaling)
        chassis.arcade(forward, turn);
        pros::delay(20);
    }
    //stop chassis on exit
    left_motors.move(0);
    right_motors.move(0);
}

void clawTest(void * param) {
    while (true) {
        if (controller.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_A)){
            claw_engaged = !claw_engaged;
            if (claw_engaged) {
                clawMotor.move(-50);
            } else {
                clawMotor.move(50);
            }

        }
    }
}