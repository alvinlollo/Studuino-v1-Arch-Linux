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
    local uv = vim.uv or vim.loop

    -- Every output window (`:InoCheck`, `:InoUpload`, `:InoUploadReset`, `:InoStatus`,
    -- `:InoList`, ...) goes through `gui.show_in_floating_window`. Close it once the
    -- command has finished and printed nothing for DISMISS_MS. <CR> still closes it
    -- immediately.
    local DISMISS_MS = 10000
    local show_in_floating_window = gui.show_in_floating_window
    local dismiss_timer = assert(uv.new_timer())
    local output_win

    -- A job keeps the window open through one silent stretch only: once more output
    -- follows, it is ignored. `avrdude` spins forever when its port disappears
    -- mid-upload, and such a leftover would otherwise pin every later window.
    local holding, stale = {}, {}

    -- `jobstart("arduino-cli ...")` runs through the shell, so the command line is the
    -- last argv entry. The serial monitor is long-lived and has its own window.
    local function running_jobs()
      local jobs = {}
      for _, chan in ipairs(vim.api.nvim_list_chans()) do
        local cmd = chan.stream == "job" and chan.argv and chan.argv[#chan.argv] or ""
        if
          not stale[chan.id]
          and cmd:match("^arduino%-cli ")
          and not cmd:match("^arduino%-cli monitor ")
        then
          jobs[#jobs + 1] = chan.id
        end
      end
      return jobs
    end

    local dismiss
    dismiss = vim.schedule_wrap(function()
      local open = output_win and vim.api.nvim_win_is_valid(output_win)
      holding = running_jobs()
      if open and #holding > 0 then
        dismiss_timer:start(DISMISS_MS, 0, dismiss)
        return
      end
      if open then
        vim.api.nvim_win_close(output_win, true)
      end
      output_win = nil
    end)

    gui.show_in_floating_window = function(data, win_opts)
      for _, id in ipairs(holding) do
        stale[id] = true
      end
      holding = {}

      local had_window = output_win and vim.api.nvim_win_is_valid(output_win)
      show_in_floating_window(data, win_opts)
      if not had_window then
        -- The plugin enters the window it has just created.
        output_win = vim.api.nvim_get_current_win()
      end
      dismiss_timer:start(DISMISS_MS, 0, dismiss)
    end

    commands.upload_reset = function()
      local port = _ArduinoConfigValues.port
      local sketch_dir = vim.fn.shellescape(vim.fn.expand("%:p:h"))
      local stty_flag = uv.os_uname().sysname == "Linux" and "-F" or "-f"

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