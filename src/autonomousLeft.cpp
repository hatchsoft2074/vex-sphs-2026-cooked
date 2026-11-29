
#include "autonomous.hpp"
#include "lift.h"
#include "scoring.h"

// Left autonomous
// Disabled 
void AutonCompLeft() {
chassis.setPose(0, 0, 0);
chassis.turnToHeading(90, 9999, {.maxSpeed = 127, .minSpeed = 0}, false);
}
