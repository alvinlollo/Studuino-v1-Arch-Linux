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

// 11-17-2026.bpd3 calibration, as emitted by the block environment.
// Index 4 is D9, so the 9 applies to D9 (unused here); D12 (index 7) is 0.
char SvCalibrationData[] = { 0, 0, 0, 0, 9, 0, 0, 0 }; // D2, D4, D7, D8, D9, D10, D11, D12.
// DCCalibrationData: DC motor rates in port order M1, M2 (0-100).
byte DCCalibrationData[] = { 100, 100 };
float BatteryDelay = 0;

Studuino board;

// Variable declarations for functions that are defined later in the file.
void artecRobotMain();
void _func_Package1();
void _func_ForwardBack(float arg_TravelDelay);
void _func_LongForward();

void artecRobotSetup() {
  board.SetServomotorCalibration(SvCalibrationData);
  board.SetDCMotorCalibration(DCCalibrationData);
  // Generator: InitServomotorsForScratch3Block(PORT_D12). Local equivalent.
  board.InitServomotorPort(PORT_D12);
  board.InitDCMotorPort(PORT_M1);
  board.InitDCMotorPort(PORT_M2);
}

void _func_Package1() { // Stright 1 packae
  board.DCMotorPower(PORT_M1, DCMPWR(92));
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  board.DCMotorControl(PORT_M1, NORMAL);
  board.DCMotorControl(PORT_M2, NORMAL);
  delay((4.4 + BatteryDelay) * 1000UL);
  board.DCMotorControl(PORT_M1, BRAKE);
  board.DCMotorControl(PORT_M2, BRAKE);
  board.DCMotorControl(PORT_M1, REVERSE);
  board.DCMotorControl(PORT_M2, REVERSE);
  delay((0.85 + BatteryDelay) * 1000UL);
  board.DCMotorControl(PORT_M1, BRAKE);
  board.DCMotorControl(PORT_M2, BRAKE);
  // Generator: Servomotor(PORT_D12, SVRANGE(129)). Local Servomotor() clamps 0-180.
  board.Servomotor(PORT_D12, 129);
  delay(0.85 * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(45.6));
  board.DCMotorPower(PORT_M2, DCMPWR(50));
  board.DCMotorControl(PORT_M1, NORMAL);
  board.DCMotorControl(PORT_M2, NORMAL);
  delay((1.35 + BatteryDelay) * 1000UL);
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  board.DCMotorPower(PORT_M1, DCMPWR(90));
  board.DCMotorControl(PORT_M1, BRAKE);
  board.DCMotorControl(PORT_M2, BRAKE); // Delivered
  board.DCMotorControl(PORT_M1, REVERSE);
  board.DCMotorControl(PORT_M2, REVERSE);
  delay((4 + BatteryDelay) * 1000UL);
  board.DCMotorControl(PORT_M1, BRAKE);
  board.DCMotorControl(PORT_M2, BRAKE);
  board.Servomotor(PORT_D12, 90); // BRuh forgot to reset

}

void _func_ForwardBack(float arg_TravelDelay) {
  delay(3 * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(92));
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  board.DCMotorControl(PORT_M1, NORMAL);
  board.DCMotorControl(PORT_M2, NORMAL);
  delay((1.35 + BatteryDelay) * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(56));
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  delay((2 + BatteryDelay) * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(92));
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  delay((0.5 + BatteryDelay) * 1000UL);
  board.DCMotorControl(PORT_M1, BRAKE);
  board.DCMotorControl(PORT_M2, BRAKE); // Delivered
  
  delay((0.7 + BatteryDelay) * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(56));
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  board.DCMotorControl(PORT_M1, REVERSE);
  board.DCMotorControl(PORT_M2, REVERSE);
  delay((1.7 + BatteryDelay) * 1000UL);
  delay((0.7 + BatteryDelay) * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(92));
  board.DCMotorPower(PORT_M2, DCMPWR(56));
  delay((1.5 + BatteryDelay) * 1000UL); // Aimed
  
  board.DCMotorPower(PORT_M1, DCMPWR(92));
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  board.DCMotorControl(PORT_M1, NORMAL);
  board.DCMotorControl(PORT_M2, NORMAL);
  delay((2 + BatteryDelay) * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(100));
  board.DCMotorPower(PORT_M2, DCMPWR(53));
  // delay((2 + BatteryDelay) * 1000UL);
  delay((1.4 + BatteryDelay) * 1000UL);
  board.DCMotorControl(PORT_M1, BRAKE);
  board.DCMotorControl(PORT_M2, BRAKE); // Delivered
  
  board.DCMotorControl(PORT_M1, REVERSE);
  board.DCMotorControl(PORT_M2, REVERSE);
  board.DCMotorPower(PORT_M1, DCMPWR(92));
  board.DCMotorPower(PORT_M2, DCMPWR(56));
  delay((1.4 + BatteryDelay) * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(92));
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  delay((1.8 + BatteryDelay) * 1000UL);
  board.DCMotorControl(PORT_M1, BRAKE);
  board.DCMotorControl(PORT_M2, BRAKE);
}

// void _func_ForwardBack(float arg_TravelDelay) { // Package 2 old only 1 Delivered
//   board.DCMotorPower(PORT_M1, DCMPWR(92));
//   board.DCMotorPower(PORT_M2, DCMPWR(100));
//   board.DCMotorControl(PORT_M1, NORMAL);
//   board.DCMotorControl(PORT_M2, NORMAL);
//   delay((arg_TravelDelay + BatteryDelay) * 1000UL);
//   board.DCMotorControl(PORT_M1, BRAKE);
//   board.DCMotorControl(PORT_M2, BRAKE); // Delivered
//   delay(1 * 1000UL);
//   board.DCMotorControl(PORT_M1, REVERSE);
//   board.DCMotorControl(PORT_M2, REVERSE);
//   delay((arg_TravelDelay - 0.5 + BatteryDelay) * 1000UL);
//   board.DCMotorControl(PORT_M1, BRAKE);
//   board.DCMotorControl(PORT_M2, BRAKE);
// }

void _func_LongForward() { // Offset to the left slightly irl
  board.DCMotorPower(PORT_M1, DCMPWR(92));
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  board.DCMotorControl(PORT_M1, NORMAL);
  board.DCMotorControl(PORT_M2, NORMAL);
  delay((5 + BatteryDelay) * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(83)); // Reduce to go left 
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  delay((1.66 + BatteryDelay) * 1000UL); // Delivered
  board.DCMotorControl(PORT_M1, BRAKE);
  board.DCMotorControl(PORT_M2, BRAKE);
  delay(1 * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(89));
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  board.DCMotorControl(PORT_M1, REVERSE);
  board.DCMotorControl(PORT_M2, REVERSE);
  delay((6.4 + BatteryDelay) * 1000UL);
  board.DCMotorControl(PORT_M1, BRAKE);
  board.DCMotorControl(PORT_M2, BRAKE);
}

void artecRobotMain() {
  board.DCMotorPower(PORT_M1, DCMPWR(92));
  delay(6 * 1000UL);
  _func_Package1();
  delay(6 * 1000UL);
  _func_ForwardBack;
  delay(6 * 1000UL);
  _func_LongForward();
}

void test() {
  delay(3 * 1000UL);
  board.DCMotorPower(PORT_M1, DCMPWR(92));
  board.DCMotorPower(PORT_M2, DCMPWR(100));
  board.DCMotorControl(PORT_M1, NORMAL);
  board.DCMotorControl(PORT_M2, NORMAL);
}

void setup() {
  artecRobotSetup();
  artecRobotMain();
  // test();
}

void loop() {
  // The route is one-shot; the robot idles after artecRobotMain() returns.
}
