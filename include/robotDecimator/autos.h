#include "main.h"
#include "lemlib/api.hpp"

#include <cstdint>

void setAutoLiftTarget(int targetPosition);
void disableAutoLiftControl();
void waitForAutoLift(std::uint32_t timeoutMs);
void autoLiftControl(int targetPosition);
void matchAuton(void* param);
void scuffedSkills(void* param);
