return {
  "yuukiflow/Arduino-Nvim",
  ft = "arduino",
  opts = {
    use_default_keymaps = false,
    keymaps = {
      { mode = "n", key = "<Leader>mc", func = ":InoCheck<CR>" },
      { mode = "n", key = "<Leader>mu", func = ":InoUpload<CR>" },
      { mode = "n", key = "<Leader>ms", func = ":InoStatus<CR>" },
      { mode = "n", key = "<Leader>mg", func = ":InoGUI<CR>" },
      { mode = "n", key = "<Leader>mm", func = ":InoMonitor<CR>" },
      { mode = "n", key = "<Leader>ml", func = ":InoLib<CR>" },
      { mode = "n", key = "<Leader>mb", func = ":InoSelectBoard<CR>" },
      { mode = "n", key = "<Leader>mp", func = ":InoSelectPort<CR>" },
      { mode = "n", key = "<Leader>mr", func = ":InoUploadReset<CR>" },
    },
  },
  dependencies = {
    "nvim-telescope/telescope.nvim",
    -- optional: remove if you use Neovim's built-in LSP (>= 0.11)
    "neovim/nvim-lspconfig",
  },
  config = function(_, opts)
    -- Upstream `commands.upload_reset` calls `utils.append_to_buffer(...)`, which
    -- does not exist, with undefined `buf`/`win`/`opts` globals, so `:InoUploadReset`
    -- raises "attempt to call field 'append_to_buffer' (a nil value)". It also uses
    -- the BSD `stty -f` flag, which is `-F` on Linux. Override it until fixed upstream.
    -- The override must happen before `setup()`, which registers the user command with
    -- the function value it sees at that moment.
    local commands = require("Arduino-Nvim.commands")
    local gui = require("Arduino-Nvim.gui")

    commands.upload_reset = function()
      local port = _ArduinoConfigValues.port
      local sketch_dir = vim.fn.shellescape(vim.fn.expand("%:p:h"))
      local stty_flag = (vim.uv or vim.loop).os_uname().sysname == "Linux" and "-F" or "-f"

      gui.show_in_floating_window({
        "--- Attempting upload with manual reset ---",
        "Resetting board on " .. port .. " at 1200 baud...",
      })

      os.execute(string.format("stty %s %s 1200", stty_flag, vim.fn.shellescape(port)))

      vim.defer_fn(function()
        local upload_cmd = string.format(
          "arduino-cli upload -p %s --fqbn %s --verify %s",
          port,
          _ArduinoConfigValues.board,
          sketch_dir
        )
        gui.show_in_floating_window({ "Starting upload after reset..." })

        vim.fn.jobstart(upload_cmd, {
          stdout_buffered = false,
          on_stdout = function(_, data)
            if data then
              gui.show_in_floating_window(data)
            end
          end,
          on_stderr = function(_, data)
            if data and #data > 0 and data[1]:match("%S") then
              gui.show_in_floating_window(vim.tbl_map(function(line)
                return "Error: " .. line
              end, data))
            end
          end,
          on_exit = function(_, exit_code)
            if exit_code == 0 then
              gui.show_in_floating_window({ "--- Upload with reset Complete ---" })
            else
              gui.show_in_floating_window({ "--- Upload with reset Failed ---" })
            end
          end,
        })
      end, 2000)
    end

    require("Arduino-Nvim").setup(opts)
  end,
}