#include <Studuino.h>
#include <Clock.h> // Keep the complete smoke-test dependency set in clangd's database.

// Calibration data, as emitted by the block environment.
// Servo offsets are in D2, D4, D7, D8, D9, D10, D11, D12 order; the 9 is on D9 (unused).
char SvCalibrationData[] = { 0, 0, 0, 0, 9, 0, 0, 0 };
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
