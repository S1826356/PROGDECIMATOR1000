#include "main.h"
#include "lemlib/api.hpp"
#include "robotDecimator/constants.h"
#include "robotDecimator/setup.h"

#include <cstdint>

double leftInt = 0.0;
double rightInt = 0.0;
double prevLeftPos = 0.0;
double prevRightPos = 0.0;
double leftPos = 0;
double rightPos = 0;

void autoLiftControl(int targetPosition){
    while(((leftPos< targetPosition-20)||(leftPos > targetPosition+20))&&((rightPos < targetPosition -20)||(rightPos > targetPosition + 20))){
        leftPos = lLiftMotor.get_position();
        rightPos = rLiftMotor.get_position();
        double leftError = targetPosition - leftPos;
        double rightError = targetPosition - rightPos;
        double leftVelocity = (leftPos - prevLeftPos) / dt;
        double rightVelocity = (rightPos - prevRightPos) / dt;

        double leftInt = leftInt + leftError * dt;
        double rightInt = rightInt + rightError * dt;

        double leftOutput =  kP * leftError + kI * leftInt - kD * leftVelocity;
        double rightOutput = kP * rightError + kI * rightInt - kD * rightVelocity;
        rLiftMotor.move_voltage(static_cast<std::int32_t>(rightOutput));
        lLiftMotor.move_voltage(static_cast<std::int32_t>(leftOutput));
        prevLeftPos = leftPos;
        prevRightPos = rightPos;
        pros::delay(dt*1000); //delay for 10 ms
    }
}

void matchAuton(void* param){
//LIFT GOTTA BE AT THE BOTTOM OR ELSE WE"RE RUINED!!!!
//also this zeroes the position
    int a = 1;
    int b = -1;
    rLiftMotor.tare_position();
    lLiftMotor.tare_position();
    //chassis.setPose(0,0,-90);
    //starting is -52.6, -35 in abs coord
    
    //chassis.moveToPoint(-12, 0, 1000);
    /*
    autoLiftControl(500);
    chassis.turnToPoint(9,23,700);
    chassis.moveToPoint(9, 23, 2000, {.maxSpeed = 80});
    pros::delay(600);
    autoLiftControl(0);
    //claw_engaged = true; //open claw
    claw.set_value(true);
    */

    //motto ganbare lillian

}

void scuffedSkills(void* param){
    rLiftMotor.tare_position();
    lLiftMotor.tare_position();
    chassis.setPose(0, 0, 90);
    autoLiftControl(500);
    //starting is -56. -59 in abs coord
    chassis.moveToPoint(10.5, 4.5, 1000);
    chassis.turnToHeading(25, 1000);
    autoLiftControl(0);
    claw_engaged = true; //open claw
    claw.set_value(true);
    pros::delay(500);
    claw_engaged = false; //close claw
    claw.set_value(false);
    autoLiftControl(500);
    //first
    chassis.moveToPoint(4, -21, 1000);
    chassis.turnToHeading(90, 1000);
    pros::delay(1000);
    chassis.moveToPoint(10.5, 4.5, 1000);
    chassis.turnToHeading(25, 1000);
    autoLiftControl(0);
    claw_engaged = true; //open claw
    claw.set_value(true);
    pros::delay(500);
    claw_engaged = false; //close claw
    claw.set_value(false);
    autoLiftControl(500);
    //second
    chassis.moveToPoint(4, -21, 1000);
    chassis.turnToHeading(90, 1000);
    pros::delay(1000);
    chassis.moveToPoint(10.5, 4.5, 1000);
    chassis.turnToHeading(25, 1000);
    autoLiftControl(0);
    claw_engaged = true; //open claw
    claw.set_value(true);
    pros::delay(500);
    claw_engaged = false; //close claw
    claw.set_value(false);
    autoLiftControl(500);
    //third
    chassis.moveToPoint(4, -21, 1000);
    chassis.turnToHeading(90, 1000);
    pros::delay(1000);
    chassis.moveToPoint(10.5, 4.5, 1000);
    chassis.turnToHeading(25, 1000);
    autoLiftControl(0);
    claw_engaged = true; //open claw
    claw.set_value(true);
    pros::delay(500);
    claw_engaged = false; //close claw
    claw.set_value(false);
    autoLiftControl(500);
    chassis.moveToPoint(4, -21, 1000);
}