#include "lemlib/api.hpp" // IWYU pragma: keep
//#include "main.h"
#include "robotDecimator/constants.h"
#include "pros/imu.hpp"
#include "pros/motors.hpp"
#include "robotDecimator/functions.h"
#include "robotDecimator/setup.h"

pros::MotorGroup left_motors({-3, -5}, pros::MotorGearset::blue);
pros::MotorGroup right_motors({12, 13}, pros::MotorGearset::blue);
pros::Controller controller(pros::E_CONTROLLER_MASTER);
pros::Motor clawMotor(17, pros::MotorGearset::green);
pros::IMU imu(4);

bool claw_engaged = false;

