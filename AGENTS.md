# Studuino Development Instructions

## Environment Setup
- Run `./setup.sh --with-editor` to install `arduino-cli` and `clangd`.
- **Mandatory Configuration**: Create `.arduino_config.lua` in the root with `board` and `port` settings for `Arduino-Nvim` to function.
- **Host USB serial (Linux)**: Arduino UNO-class boards (USB `26ba:0003`) enumerate as CDC/ACM and need `cdc_acm` loaded to get `/dev/ttyACM*`. Verify with `lsmod | grep cdc_acm` and `ls -l /dev/ttyACM*`. Do not blacklist `cdc_acm` in `/etc/modprobe.d/`; `blacklist-qcserial.conf` used to contain that line (removed 2026-11-10).
- **UNO-class board (verified)**: `:InoCheck` and `:InoMonitor` work with an Arduino UNO-compatible board on `/dev/ttyACM0` (`arduino:avr:uno`, 115200). `:InoUpload` from Neovim is not yet verified.

## Development Workflow
- **Boilerplate**: Use the `studuino_boilerplate` snippet to insert required headers and the `Studuino board` instance.
- **Snippets**: Project-specific snippets are located in `.vscode/studuino.code-snippets`.
- **Build & Upload**: Use the following Neovim leader keybindings:
  - `<Leader>mc`: Compile (`:InoCheck`)
  - `<Leader>mu`: Upload (`:InoUpload`)
  - `<Leader>mm`: Serial Monitor (`:InoMonitor`)

## Repo Structure
- **Libraries**: Custom or adapted libraries are under `/libraries/`. Key libraries used in Studuino projects include:
  - `ColorSensor`, `MPU6050`, `BusIOForStuduino`, `Clock`, `Servo`, `Adafruit_CircuitPlayground`, and `IRremoteForStuduino`.
  - When adding new functionality, ensure the corresponding header files are included in your sketches as shown in the boilerplate.
