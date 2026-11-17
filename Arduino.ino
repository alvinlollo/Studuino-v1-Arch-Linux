#include <Studuino.h>
#include <Clock.h> // Keep the complete smoke-test dependency set in clangd's database.

// DC Motor Calibration (0-100). 03-11-2026.bpd3 had M1 at 92 and M2 at 80.
#define M1_CALIB 96
#define M2_CALIB 99

// Block-environment motor power (0-100) to library pace (0-255).
#define DCMPWR(power) ((byte)((power) * 255 / 100))

Studuino board;

void setMotorPower(byte m1, byte m2) {
  board.DCMotorPower(PORT_M2, DCMPWR(m2));
  board.DCMotorPower(PORT_M1, DCMPWR(m1));
}

void setMotorRotation(byte rotation) {
  board.DCMotorControl(PORT_M1, rotation);
  board.DCMotorControl(PORT_M2, rotation);
}

// Servomotor 90 degrees stright
// Servomotor 135 is tight fit for the block to be pushed in the right direction.

// Main script of 03-11-2026.bpd3, block for block.
void runRoute() {
  board.Servomotor(PORT_D12, 90);
  board.Timer(4); // Setup at the starting line

  setMotorPower(100, 100);
  setMotorRotation(NORMAL);
  board.Timer(4.8);

  //
  // setMotorRotation(REVERSE);
  // board.Timer(0.7); // Plan perfect up to here
  // setMotorRotation(BRAKE);
  //
  // board.Servomotor(PORT_D12, 135); // 135 degrees for tight fit
  // board.Timer(1);
  //
  // setMotorPower(50, 45);
  // setMotorRotation(NORMAL);
  // board.Timer(2);
  // setMotorRotation(BRAKE);
  //
  // setMotorRotation(REVERSE);
  // board.Timer(0.5);
  // The block program ends here with no stop block: both motors keep reversing.
}

void setup() {
  board.InitSensorPort(PORT_A0, PIDLED);
  byte calib[] = { M1_CALIB, M2_CALIB };
  board.SetDCMotorCalibration(calib);
  board.InitDCMotorPort(PORT_M1);
  board.InitDCMotorPort(PORT_M2);
  board.InitServomotorPort(PORT_D12);
  runRoute();
}

void loop() {
  board.LED(PORT_A0, ON);
  board.Timer(1);
  board.LED(PORT_A0, OFF);
  board.Timer(1);
}
