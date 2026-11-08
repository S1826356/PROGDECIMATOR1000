#include "main.h"
#include "lemlib/api.hpp"
#include "robotDecimator/constants.h"
#include "robotDecimator/setup.h"

#include <atomic>
#include <cmath>
#include <cstdint>

namespace {
std::atomic<int> autonomousLiftTarget{0};
std::atomic<bool> autonomousLiftEnabled{false};
std::atomic<bool> autonomousLiftControlling{false};

void autonomousLiftTask(void*) {
    double leftInt = 0.0;
    double rightInt = 0.0;
    double prevLeftPos = lLiftMotor.get_position();
    double prevRightPos = rLiftMotor.get_position();
    int previousTarget = autonomousLiftTarget.load();
    bool wasEnabled = false;
//summertime sadness more like OVERRRIDE SADNESS
    while (true) {
        if (!autonomousLiftEnabled.load()) {
            autonomousLiftControlling.store(false);
            wasEnabled = false;
            pros::delay(dt * 1000);
            continue;
        }

        autonomousLiftControlling.store(true);
        if (!autonomousLiftEnabled.load()) {
            autonomousLiftControlling.store(false);
            continue;
        }

        const int target = autonomousLiftTarget.load();
        const double leftPos = lLiftMotor.get_position();
        const double rightPos = rLiftMotor.get_position();
        if (!wasEnabled || target != previousTarget) {
            leftInt = 0.0;
            rightInt = 0.0;
            prevLeftPos = leftPos;
            prevRightPos = rightPos;
            previousTarget = target;
            wasEnabled = true;
        }

        const double leftError = target - leftPos;
        const double rightError = target - rightPos;
        const double leftVelocity = (leftPos - prevLeftPos) / dt;
        const double rightVelocity = (rightPos - prevRightPos) / dt;

        leftInt = std::fmax(-maximumIntegral,
                            std::fmin(maximumIntegral, leftInt + leftError * dt));
        rightInt = std::fmax(-maximumIntegral,
                             std::fmin(maximumIntegral, rightInt + rightError * dt));

        const double leftOutput = std::fmax(-maximumVoltage,
            std::fmin(maximumVoltage, kP * leftError + kI * leftInt - kD * leftVelocity));
        const double rightOutput = std::fmax(-maximumVoltage,
            std::fmin(maximumVoltage, kP * rightError + kI * rightInt - kD * rightVelocity));
        if (autonomousLiftEnabled.load()) {
            rLiftMotor.move_voltage(static_cast<std::int32_t>(rightOutput));
            lLiftMotor.move_voltage(static_cast<std::int32_t>(leftOutput));
        }

        prevLeftPos = leftPos;
        prevRightPos = rightPos;
        pros::delay(dt * 1000);
    }
}

pros::Task& getAutonomousLiftTask() {
    static pros::Task task(autonomousLiftTask, nullptr, "Autonomous Lift");
    return task;
}
}

void setAutoLiftTarget(int targetPosition) {
    getAutonomousLiftTask();
    autonomousLiftTarget.store(targetPosition);
    autonomousLiftEnabled.store(true);
}

void disableAutoLiftControl() {
    autonomousLiftEnabled.store(false);
    while (autonomousLiftControlling.load()) {
        pros::delay(1);
    }
}

void waitForAutoLift(std::uint32_t timeoutMs) {
    const std::uint32_t startTime = pros::millis();
    const int target = autonomousLiftTarget.load();

    while (pros::millis() - startTime < timeoutMs &&
           (std::abs(lLiftMotor.get_position() - target) > 20.0 ||
            std::abs(rLiftMotor.get_position() - target) > 20.0)) {
        pros::delay(static_cast<std::uint32_t>(dt * 1000));
    }
}

void autoLiftControl(int targetPosition) {
    setAutoLiftTarget(targetPosition);
    waitForAutoLift(1000);
}

void matchAuton(void* param){
//LIFT GOTTA BE AT THE BOTTOM OR ELSE WE"RE RUINED!!!!
//also this zeroes the position
    int a = 1;
    int b = -1;
    //0,0 is -60, 0, 270
    chassis.setPose(0, 0, 270);         
    autoLiftControl(1000);
    chassis.moveToPoint(10, 0, 1000, {.forwards = false, .maxSpeed = 60});
    pros::delay(1000);
    chassis.moveToPoint(-14, 0, 1000);
    pros::delay(1000);
    chassis.moveToPoint(10, 0, 1000, {.forwards = false, .maxSpeed = 80});
    pros::delay(1000);
    chassis.moveToPoint(-20, 0, 1000);
    chassis.resetLocalPosition();
    chassis.moveToPoint(-10, 0, 1000, {.forwards = false, .maxSpeed = 80});
    pros::delay(1000);
    chassis.turnToHeading(150, 1000);
    pros::delay(1000);
    chassis.moveToPoint(7, -19.25, 1000, {.maxSpeed = 80});
    chassis.resetLocalPosition();
    pros::delay(1000);
    autoLiftControl(0);
    pros::delay(1000);
    claw_engaged = true; //open claw
    claw.set_value(claw_engaged);
    pros::delay(1000);
    chassis.moveToPoint(-2.25, 11, 1000, {.forwards = false, .maxSpeed = 80});
    chassis.turnToHeading(90, 1000);
    pros::delay(1000);
    chassis.moveToPoint(36.25, 11, 1000, {.maxSpeed = 80});
    
    //chassis.setPose(0,0,-90);
    //starting is -52.6, -35 in abs coord
    
    //chassis.moveToPoint(-12, 0, 1000);
    /*
    autoLiftControl(500);
    chassis.turnToPoint(a+9, b+23, 700);
    chassis.moveToPoint(9, 23, 2000, {.maxSpeed = 80});
    pros::delay(600);
    autoLiftControl(0);
    //claw_engaged = true; //open claw
    claw.set_value(true);
    */


    /*
    double x = 0;
    double y = 0;
    rLiftMotor.tare_position();
    lLiftMotor.tare_position();
    //0,0 is -60.5, 7.4, 160
    chassis.setPose(x, y, 160);
    setAutoLiftTarget(500);
    chassis.moveToPoint(x+10, y-26,1000, {.maxSpeed = 80});
    pros::delay(1200);
    setAutoLiftTarget(0);
    pros::delay(1000);
    claw_engaged = true; //open claw
    claw.set_value(claw_engaged);
    pros::delay(1000);
    claw_engaged = false; //closes claw
    claw.set_value(claw_engaged);
    pros::delay(1000);
    setAutoLiftTarget(500);
    chassis.turnToPoint(x+30, y-7.5, 1000);
    chassis.moveToPoint(x+30, y-7.5, 1000, {.maxSpeed = 80});
    pros::delay(1200);
    chassis.turnToPoint(x+37, y-7.5, 1000);
    pros::delay(1000);
    setAutoLiftTarget(0);
    pros::delay(1000);
    claw_engaged = true; //open claw
    claw.set_value(claw_engaged);
    pros::delay(1000);
    claw_engaged = false; //closes claw
    claw.set_value(claw_engaged);
    pros::delay(1000);
    setAutoLiftTarget(500);
    chassis.turnToPoint(x+13, y-31, 1000);
    chassis.moveToPoint(x+17.5, y-25.5, 1000, {.maxSpeed = 80});
    pros::delay(1000);
    setAutoLiftTarget(0);
    pros::delay(1000);
    claw_engaged = true; //open claw
    claw.set_value(claw_engaged);
    pros::delay(1000);
    claw_engaged = false; //closes claw
    claw.set_value(claw_engaged);
    pros::delay(1000);
    setAutoLiftTarget(500);*/

    //motto ganbare lillian

}

void scuffedSkills(void* param){ //practice
    //trial
    //double x = 0;
    //double y = 0;
    chassis.setPose(0, 0, 270);         
    autoLiftControl(1000);
    chassis.moveToPoint(10, 0, 1000, {.forwards = false, .maxSpeed = 60});
    pros::delay(1000);
    chassis.moveToPoint(-14, 0, 1000);
    pros::delay(1000);
    chassis.moveToPoint(10, 0, 1000, {.forwards = false, .maxSpeed = 80});
    pros::delay(1000);
    chassis.moveToPoint(-20, 0, 1000);
    chassis.resetLocalPosition();
    chassis.moveToPoint(-10, 0, 1000, {.forwards = false, .maxSpeed = 80});
    pros::delay(1000);
    chassis.turnToHeading(150, 1000);
    pros::delay(1000);
    chassis.moveToPoint(4.5, -19.5, 1000, {.maxSpeed = 80});
    chassis.resetLocalPosition();
    pros::delay(1000);
    autoLiftControl(0);
    pros::delay(1000);
    claw_engaged = true; //open claw
    claw.set_value(claw_engaged);
    pros::delay(1000);
    chassis.moveToPoint(-5.25, 13, 1000, {.forwards = false, .maxSpeed = 80});
    chassis.turnToHeading(90, 1000);
    pros::delay(1000);
    chassis.moveToPoint(35.25, 13, 1000, {.maxSpeed = 80});
}