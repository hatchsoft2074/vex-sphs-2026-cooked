
#include "main.h"
#include "robotConfigs.h"

// motor ports relative to the brain
// left front 20, left back 18
// right front 9, right back 2

pros::MotorGroup left_motor_group({-20, -18}, pros::MotorGears::blue);
pros::MotorGroup right_motor_group({9, 2}, pros::MotorGears::blue);

// drivetrain settings
lemlib::Drivetrain drivetrain(
    &left_motor_group,
    &right_motor_group,
    10.75,
    lemlib::Omniwheel::NEW_275,
    454.5,
    2
);

// sensors
pros::Imu imu(1);
pros::Rotation horizontal_encoder(10);
pros::Rotation vertical_encoder(-16);

// tracking wheels
lemlib::TrackingWheel horizontal_tracking_wheel(
    &horizontal_encoder,
    lemlib::Omniwheel::NEW_2,
    0.5
);

lemlib::TrackingWheel vertical_tracking_wheel(
    &vertical_encoder,
    lemlib::Omniwheel::NEW_2,
    1.5
);

// odom
lemlib::OdomSensors sensors(
    &vertical_tracking_wheel,
    nullptr,
    &horizontal_tracking_wheel,
    nullptr,
    &imu
);

// pid for driving
lemlib::ControllerSettings lateral_controller(
  13.5,  // proportional gain (kP)
  0,   // integral gain (kI)
37,   // derivative gain (kD)
  3,         // anti windup
  1,          // small error range, in inches
  100, // small error range timeout, in milliseconds
  3,          // large error range, in inches
  500, // large error range timeout, in milliseconds
  0                 // maximum acceleration (slew)
);

lemlib::ControllerSettings angular_controller(
  4,   // proportional gain (kP)
  0.0,   // integral gain (kI)
  16.5,  // derivative gain (kD)
  3,         // anti windup
  1,          // small error range, in inches
  100, // small error range timeout, in milliseconds
  3,          // large error range, in inches
  500, // large error range timeout, in milliseconds
  0                // maximum acceleration (slew)
);

lemlib::Chassis chassis(
    drivetrain,
    lateral_controller,
    angular_controller,
    sensors,
    &throttle_curve,
    &steer_curve
);
