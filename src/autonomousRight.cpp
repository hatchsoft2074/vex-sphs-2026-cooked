#include "main.h"
#include "autonomous.hpp"
#include "robotConfigs.h"
#include "lift.h"
#include "scoring.h"
#include "toggles.h"
#include "scoringMacro.h"

void AutonCompRight() {
    // start with the sharpie mark lined up
    chassis.setPose(-9.8, 0, 0);
    togglesSpin();
    pros::delay(350);
    togglesStop();

    // score the preload
    liftToPositionAsync(650, 4000);
    scoringClose();
    chassis.moveToPoint(0.00, 10.25, 1800,
                        {.maxSpeed = 110, .minSpeed = 25, .earlyExitRange = 0.75}, false);
    chassis.turnToPoint(8.75, 18.00, 1000,
                        {.maxSpeed = 90, .minSpeed = 20, .earlyExitRange = 5}, false);
    chassis.moveToPoint(8.75, 18.00, 1500, {.maxSpeed = 65}, false);
    scoringStop();
    liftToPosition(315, 4000, 80);
    scoringOpen();

    // back out and grab the first stack
    chassis.moveToPoint(4.26, 14.02, 1500,
                        {.forwards = false, .maxSpeed = 80}, false);
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.moveToPose(-8.25, 15.75, 44.50, 1600,
                       {.forwards = false, .maxSpeed = 90,
                        .minSpeed = 15, .earlyExitRange = 0.25}, false);
    scoringOpen();
    chassis.moveToPose(12.73, 40.24, 44.50, 4000,
                       {.maxSpeed = 60, .minSpeed = 15, .earlyExitRange = 0}, false);
    scoringClose();
    liftToPositionAsync(250, 4000);

    // score at goal 2
    chassis.moveToPoint(18.75, 36.25, 2000, {.maxSpeed = 85}, false);
    liftToPositionAsync(900, 4000);
    chassis.turnToPoint(19.00, 25.25, 1000,
                        {.maxSpeed = 80, .minSpeed = 15, .earlyExitRange = 3}, false);
    chassis.moveToPoint(19.00, 25.25, 4000, {.maxSpeed = 100}, false);
    scoringStop();
    liftToPosition(550, 4000, 80);
    scoringOpen();

    // back out and grab the second stack
    chassis.moveToPoint(18.75, 35.25, 3000,
                        {.forwards = false, .maxSpeed = 90,
                         .minSpeed = 25, .earlyExitRange = 1}, false);
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.moveToPose(17.00, 44.50, 132.50, 1450,
                       {.forwards = false, .maxSpeed = 90,
                        .minSpeed = 15, .earlyExitRange = 0.25}, false);
    scoringOpen();
    chassis.moveToPose(41.94, 21.48, 132.50, 4000,
                       {.maxSpeed = 60, .minSpeed = 15, .earlyExitRange = 0}, false);
    scoringClose();

    // score at goal 3
    liftToPositionAsync(1300, 4000);
    chassis.moveToPoint(36.75, 17.75, 1800, {.maxSpeed = 80}, false);
    chassis.turnToPoint(26.75, 17.00, 1000,
                        {.maxSpeed = 80, .minSpeed = 15, .earlyExitRange = 3}, false);
    chassis.moveToPoint(26.75, 17.00, 2500, {.maxSpeed = 85}, false);
    scoringStop();
    liftToPosition(1150, 4000, 80);
    scoringOpen();

    // first matchloader trip, let the lineup settle
    chassis.moveToPoint(34.75, 17.75, 2000,
                        {.forwards = false, .maxSpeed = 80,
                         .minSpeed = 30, .earlyExitRange = 0.5}, false);
    scoringStop();
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.moveToPoint(56.47, 20.50, 2200,
                        {.forwards = false, .maxSpeed = 115}, false);
    chassis.turnToHeading(178.25, 1000, {.maxSpeed = 95}, false);

    // intake and reset odom once were seated
    liftToPosition(getNormalLiftPosition(), 500);
    scoringClose();
    chassis.moveToPoint(57.00, 3.27, 2500, {.maxSpeed = 55}, false);
    chassis.setPose(57.00, 3.27, 178.25);

    // take the first load back to goal 3
    liftToPositionAsync(300, 4000);
    chassis.moveToPoint(56.83, 9.02, 1500,
                        {.forwards = false, .maxSpeed = 90,
                         .minSpeed = 30, .earlyExitRange = 0.75}, false);
    liftToPositionAsync(1600, 4000);
    chassis.moveToPoint(62.75, 19.75, 1800,
                        {.forwards = false, .maxSpeed = 115,
                         .minSpeed = 25, .earlyExitRange = 0.5}, false);
    chassis.turnToPoint(26.75, 17.00, 1000,
                        {.maxSpeed = 100, .minSpeed = 20, .earlyExitRange = 3}, false);
    chassis.moveToPoint(26.75, 17.00, 2500, {.maxSpeed = 105}, false);
    scoringStop();
    liftToPosition(1450, 4000, 80);
    scoringOpen();

    // back clear and head to the loader for the single pin
    chassis.moveToPoint(35.75, 17.75, 1800,
                        {.forwards = false, .maxSpeed = 95,
                         .minSpeed = 30, .earlyExitRange = 1}, false);
    scoringStop();
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.moveToPoint(56.56, 17.50, 2200,
                        {.forwards = false, .maxSpeed = 115,
                         .minSpeed = 25, .earlyExitRange = 0.5}, false);
    chassis.turnToHeading(178.25, 1000,
                          {.maxSpeed = 95, .minSpeed = 15, .earlyExitRange = 3},
                          false);

    // other goal score 1, the single pin
    liftToPosition(getNormalLiftPosition(), 500);
    scoringClose();
    chassis.moveToPoint(57.00, 3.27, 2500, {.maxSpeed = 55}, false);
    liftToPositionAsync(300, 4000);
    chassis.moveToPoint(56.83, 9.02, 1500,
                        {.forwards = false, .maxSpeed = 90,
                         .minSpeed = 30, .earlyExitRange = 0.75}, false);
    liftToPositionAsync(650, 4000);
    chassis.turnToPoint(45.00, 26.75, 1250,
                        {.maxSpeed = 85, .minSpeed = 20, .earlyExitRange = 4}, false);
    chassis.moveToPoint(45.00, 26.75, 2000,
                        {.maxSpeed = 90, .minSpeed = 20, .earlyExitRange = 0.5}, false);
    chassis.turnToPoint(44.25, 34.75, 900,
                        {.maxSpeed = 65, .minSpeed = 15, .earlyExitRange = 2}, false);
    chassis.moveToPoint(44.25, 34.75, 2000, {.maxSpeed = 65}, false);
    scoringStop();
    liftToPosition(315, 4000, 80);
    scoringOpen();

    // back clear and get the next load
    chassis.moveToPoint(44.95, 27.75, 1800,
                        {.forwards = false, .maxSpeed = 95,
                         .minSpeed = 25, .earlyExitRange = 1}, false);
    scoringStop();
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.turnToHeading(302.00, 1000,
                          {.maxSpeed = 100, .minSpeed = 20, .earlyExitRange = 4},
                          false);
    chassis.moveToPoint(56.56, 17.50, 2500,
                        {.forwards = false, .maxSpeed = 125}, false);
    chassis.turnToHeading(178.25, 1000, {.maxSpeed = 85}, false);

    // other goal score 2
    liftToPosition(getNormalLiftPosition(), 500);
    scoringClose();
    chassis.moveToPoint(57.00, 3.27, 2500, {.maxSpeed = 55}, false);
    liftToPositionAsync(300, 4000);
    chassis.moveToPoint(56.83, 9.02, 1500,
                        {.forwards = false, .maxSpeed = 90,
                         .minSpeed = 30, .earlyExitRange = 0.75}, false);
    liftToPositionAsync(900, 4000);
    chassis.turnToPoint(45.00, 26.75, 1250,
                        {.maxSpeed = 85, .minSpeed = 20, .earlyExitRange = 4}, false);
    chassis.moveToPoint(45.00, 26.75, 2000,
                        {.maxSpeed = 90, .minSpeed = 20, .earlyExitRange = 0.5}, false);
    chassis.turnToPoint(44.25, 34.75, 900,
                        {.maxSpeed = 65, .minSpeed = 15, .earlyExitRange = 2}, false);
    chassis.moveToPoint(44.25, 34.75, 2000, {.maxSpeed = 65}, false);
    scoringStop();
    liftToPosition(550, 4000, 80);
    scoringOpen();

    // back to the loader
    chassis.moveToPoint(44.95, 27.75, 1800,
                        {.forwards = false, .maxSpeed = 95,
                         .minSpeed = 25, .earlyExitRange = 1}, false);
    scoringStop();
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.turnToHeading(302.00, 1000,
                          {.maxSpeed = 100, .minSpeed = 20, .earlyExitRange = 4},
                          false);
    chassis.moveToPoint(56.56, 17.50, 2500,
                        {.forwards = false, .maxSpeed = 125}, false);
    chassis.turnToHeading(178.25, 1000, {.maxSpeed = 85}, false);

    // other goal score 3
    liftToPosition(getNormalLiftPosition(), 500);
    scoringClose();
    chassis.moveToPoint(57.00, 3.27, 2500, {.maxSpeed = 55}, false);
    liftToPositionAsync(300, 4000);
    chassis.moveToPoint(56.83, 9.02, 1500,
                        {.forwards = false, .maxSpeed = 90,
                         .minSpeed = 30, .earlyExitRange = 0.75}, false);
    liftToPositionAsync(1300, 4000);
    chassis.turnToPoint(45.00, 26.75, 1250,
                        {.maxSpeed = 85, .minSpeed = 20, .earlyExitRange = 4}, false);
    chassis.moveToPoint(45.00, 26.75, 2000,
                        {.maxSpeed = 90, .minSpeed = 20, .earlyExitRange = 0.5}, false);
    chassis.turnToPoint(44.25, 34.75, 900,
                        {.maxSpeed = 65, .minSpeed = 15, .earlyExitRange = 2}, false);
    chassis.moveToPoint(44.25, 34.75, 2000, {.maxSpeed = 65}, false);
    scoringStop();
    liftToPosition(1150, 4000, 80);
    scoringOpen();

    // back to the loader
    chassis.moveToPoint(44.95, 27.75, 1800,
                        {.forwards = false, .maxSpeed = 95,
                         .minSpeed = 25, .earlyExitRange = 1}, false);
    scoringStop();
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.turnToHeading(302.00, 1000,
                          {.maxSpeed = 100, .minSpeed = 20, .earlyExitRange = 4},
                          false);
    chassis.moveToPoint(56.56, 17.50, 2500,
                        {.forwards = false, .maxSpeed = 125}, false);
    chassis.turnToHeading(178.25, 1000, {.maxSpeed = 85}, false);

    // other goal score 4
    liftToPosition(getNormalLiftPosition(), 500);
    scoringClose();
    chassis.moveToPoint(57.00, 3.27, 2500, {.maxSpeed = 55}, false);
    liftToPositionAsync(300, 4000);
    chassis.moveToPoint(56.83, 9.02, 1500,
                        {.forwards = false, .maxSpeed = 90,
                         .minSpeed = 30, .earlyExitRange = 0.75}, false);
    liftToPositionAsync(1600, 4000);
    chassis.turnToPoint(45.00, 26.75, 1250,
                        {.maxSpeed = 85, .minSpeed = 20, .earlyExitRange = 4}, false);
    chassis.moveToPoint(45.00, 26.75, 2000,
                        {.maxSpeed = 90, .minSpeed = 20, .earlyExitRange = 0.5}, false);
    chassis.turnToPoint(44.25, 34.75, 900,
                        {.maxSpeed = 65, .minSpeed = 15, .earlyExitRange = 2}, false);
    chassis.moveToPoint(44.25, 34.75, 2000, {.maxSpeed = 65}, false);
    scoringStop();
    liftToPosition(1450, 4000, 80);
    scoringOpen();

    // one more trip back to the loader
    chassis.moveToPoint(44.95, 27.75, 1800,
                        {.forwards = false, .maxSpeed = 95,
                         .minSpeed = 25, .earlyExitRange = 1}, false);
    scoringStop();
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.turnToHeading(302.00, 1000,
                          {.maxSpeed = 100, .minSpeed = 20, .earlyExitRange = 4},
                          false);
    chassis.moveToPoint(56.56, 17.50, 2500,
                        {.forwards = false, .maxSpeed = 125}, false);
    chassis.turnToHeading(178.25, 1000, {.maxSpeed = 85}, false);

    // other goal score 5, both heights are 400 higher
    liftToPosition(getNormalLiftPosition(), 500);
    scoringClose();
    chassis.moveToPoint(57.00, 3.27, 2500, {.maxSpeed = 55}, false);
    liftToPositionAsync(300, 4000);
    chassis.moveToPoint(56.83, 9.02, 1500,
                        {.forwards = false, .maxSpeed = 90,
                         .minSpeed = 30, .earlyExitRange = 0.75}, false);
    liftToPositionAsync(2000, 4000);
    chassis.turnToPoint(45.00, 26.75, 1250,
                        {.maxSpeed = 85, .minSpeed = 20, .earlyExitRange = 4}, false);
    chassis.moveToPoint(45.00, 26.75, 2000,
                        {.maxSpeed = 90, .minSpeed = 20, .earlyExitRange = 0.5}, false);
    chassis.turnToPoint(44.25, 34.75, 900,
                        {.maxSpeed = 65, .minSpeed = 15, .earlyExitRange = 2}, false);
    chassis.moveToPoint(44.25, 34.75, 2000, {.maxSpeed = 65}, false);
    scoringStop();
    liftToPosition(1850, 4000, 80);
    scoringOpen();

    // finish at the loader lineup
    chassis.moveToPoint(44.95, 27.75, 1800,
                        {.forwards = false, .maxSpeed = 95,
                         .minSpeed = 25, .earlyExitRange = 1}, false);
    scoringStop();
    liftToPositionAsync(getNormalLiftPosition(), 4000);
    chassis.turnToHeading(302.00, 1000,
                          {.maxSpeed = 100, .minSpeed = 20, .earlyExitRange = 4},
                          false);
    chassis.moveToPoint(56.56, 17.50, 2500,
                        {.forwards = false, .maxSpeed = 125}, false);
    chassis.turnToHeading(178.25, 1000, {.maxSpeed = 85}, false);
}