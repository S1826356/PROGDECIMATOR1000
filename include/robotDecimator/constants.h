#include "lemlib/api.hpp" // IWYU pragma: keep
//#include "main.h"

extern pros::MotorGroup left_motors;
extern pros::MotorGroup right_motors;
extern pros::Controller controller;
extern pros::Motor clawMotor;
extern pros::IMU imu;
extern pros::Motor rLiftMotor;
extern pros::Motor lLiftMotor;

extern double dt; //dt is in seconds, so this is 10ms
extern double targetPosition;
extern double targetRateDegreesPerSecond; //90 at first 
extern double maximumTargetDegrees;
extern double kP;
extern double kI;
extern double kD;
extern double maximumIntegral;
extern double maximumVoltage;
extern bool claw_engaged;