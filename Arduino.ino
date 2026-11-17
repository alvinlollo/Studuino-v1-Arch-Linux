#include <Studuino.h>
#include <Clock.h> // Keep the complete smoke-test dependency set in clangd's database.

// ------------------- Notes -------------------
// The * 1000UL converts seconds to milliseconds, because Arduino's delay() takes milliseconds.
// 1000UL is an unsigned long constant, so the product stays in integer range.
// Block durations are in seconds;
// delay(4.8 * 1000UL) waits 4800 ms.
// ------------------- Notes -------------------

// Block-environment motor power (0-100) to library pace (0-255). The generator
// emits DCMPWR(...), which is not defined in this repo's Studuino.h.
#define DCMPWR(power) ((byte)((power) * 255 / 100))

// Calibration data, as emitted by the block environment.
// Index 4 is D9, so the 9 applies to D9 (unused here); D12 (index 7) is 0.
char SvCalibrationData[] = { 0, 0, 0, 0, 9, 0, 0, 0 }; // D2, D4, D7, D8, D9, D10, D11, D12.
// DCCalibrationData: DC motor rates in port order M1, M2 (0-100).
byte DCCalibrationData[] = { 100, 100 };

Studuino board;

void artecRobotSetup() {
  board.SetServomotorCalibration(SvCalibrationData);
  board.SetDCMotorCalibration(DCCalibrationData);
  // Generator calls InitServomotorsForScratch3Block(PORT_D12), which is not in this repo;
  // InitServomotorPort is the closest library call.
  board.InitServomotorPort(PORT_D12);
  board.InitDCMotorPort(PORT_M1);
  board.InitDCMotorPort(PORT_M2);
}

void artecRobotMain() {
  // No block route ported yet.
}

void setup() {
  artecRobotSetup();
  artecRobotMain();
}

void loop() {
  // artecRobotMain() is empty, so the robot idles after setup().
}
