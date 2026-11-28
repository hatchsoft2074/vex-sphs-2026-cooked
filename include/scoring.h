#pragma once

// Ratchet claw setup
void scoringSetup();

// Ratchet claw controls
void scoringClose();
void scoringOpen();
void scoringStop();

// Ratchet claw information
double getScoringTemperature();
double getScoringCurrent();