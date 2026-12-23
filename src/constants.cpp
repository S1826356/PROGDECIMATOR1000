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
pros::Motor rLiftMotor(20, pros::MotorGearset::red);
pros::Motor lLiftMotor(-10, pros::MotorGearset::red);
pros::IMU imu(4);

double dt = 0.01; //dt is in seconds, so this is 10ms
double targetPosition = 0.0;
double targetRateDegreesPerSecond = 1300.0; //90 at first
double maximumTargetDegrees = 2400.0;
double kP = 40.0; //18 at first
double kI = 0.08;
double kD = 1.5;
double maximumIntegral = 500.0;
double maximumVoltage = 12000.0;
bool claw_engaged = false;

