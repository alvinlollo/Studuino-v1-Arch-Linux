# Arduino Neovim Configuration

This directory contains the Neovim configuration for Arduino development, using [Arduino-Nvim](https://github.com/yuukiflow/Arduino-Nvim) with **LazyVim**.

## Installation

1. Copy `lua/plugins/arduino.lua` to your LazyVim plugins directory (e.g. `~/.config/nvim/lua/plugins/`)
2. Copy `.arduino_config.lua` to your Arduino project root

## Custom Keybinds

| Keybind | Command | Description |
|---------|---------|-------------|
| `<Leader>mc` | `:InoCheck` | Compile and verify sketch |
| `<Leader>mu` | `:InoUpload` | Upload sketch to board |
| `<Leader>ms` | `:InoStatus` | Display board, port & FQBN status |
| `<Leader>mg` | `:InoGUI` | Open GUI for board/port selection |
| `<Leader>mm` | `:InoMonitor` | Open serial monitor |
| `<Leader>ml` | `:InoLib` | Open library manager |
| `<Leader>mb` | `:InoSelectBoard` | Select Arduino board |
| `<Leader>mp` | `:InoSelectPort` | Select Arduino port |
| `<Leader>mr` | `:InoUploadReset` | Upload with manual reset (UNO R4 WiFi) |

The plugin specification overrides `:InoUploadReset`. Upstream `commands.upload_reset`
calls the non-existent `utils.append_to_buffer` with undefined `buf`/`win`/`opts`
globals, which raises `attempt to call field 'append_to_buffer' (a nil value)`, and it
resets the port with the BSD `stty -f` flag instead of the Linux `-F`. The override is
applied before `setup()`, because `setup()` registers the user command with the function
value it sees at that moment. Remove it once upstream is fixed.

The specification also closes the plugin's output window (`:InoCheck`, `:InoUpload`,
`:InoUploadReset`, `:InoStatus`, `:InoList`, ...) by itself once the command has finished
and 5 seconds have passed without new output. Press `<CR>` in the window to close it
sooner, or change `DISMISS_MS` in `arduino.lua` to adjust the delay. The serial monitor
(`:InoMonitor`) is not affected.

A command that is still running keeps its own window open, so a stuck upload stays
visible until you press `<CR>`. It does not hold later windows: `avrdude` never exits
when the board is unplugged mid-upload, and that leftover job is ignored as soon as any
other output is shown. Leftovers keep their `/dev/ttyUSB*` name reserved, so the board
reappears under the next number; `pkill -x avrdude` frees them.

`:InoCheck`, `:InoUpload`, `:InoUploadSlow`, `:InoUploadReset` and `:InoDebugUpload`
write the modified buffers of the sketch directory first, since `arduino-cli` reads the
sketch from disk, and open with `--- Wrote sketch to disk ---` or `--- Sketch already
saved ---`. Buffers of other directories are never written. The commands take the sketch
directory from the current window, so one started while the output window has focus now
falls back to a window showing a file instead of compiling the working directory.

`arduino-cli` only compiles a sketch whose main file matches its folder name, so a clone
of this repository named `Studuino/` cannot compile `Arduino.ino` directly. When the
sketch directory contains `arduino-cli.sh`, `:InoCheck`, `:InoUpload`, `:InoUploadSlow`
and `:InoUploadReset` compile and upload the folder printed by `arduino-cli.sh --stage`:
the checkout itself when it is named `Arduino/`, otherwise a staged `Arduino/` folder of
symlinks under `~/.cache/arduino/studuino-sketch/`. Compiler messages then name the
staged path. `:InoDebugUpload` builds its command later and still uses the checkout.

## Board Configuration

Edit `.arduino_config.lua` to set your board, port, and baudrate:

```lua
return {
  board = "studuino:avr:studuino",
  port = "/dev/ttyUSB0",
  baudrate = "115200",
}
```

## Requirements

The repository setup script can install the command-line prerequisites with:

```bash
./setup.sh --with-editor
```

This installs `arduino-cli`, the `clang` package that provides `clangd`, `neovim`, and `arduino-language-server` on Arch Linux. The Neovim plugin dependencies are:

- [Telescope.nvim](https://github.com/nvim-telescope/telescope.nvim)
- [nvim-lspconfig](https://github.com/neovim/nvim-lspconfig) for Neovim versions older than 0.11
