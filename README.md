# Task List C Lab

This project grows a Hello World program into a small command-line task list. Each step is intended to demonstrate a practical VS Code workflow: editing, repeatable builds, diagnostics, debugging, testing, Git, and agent-assisted changes.

## Prerequisites

- VS Code with the Microsoft C/C++ extension
- MinGW-w64 with `gcc` and `gdb` available on `PATH`
- Git

Check the compiler setup in a VS Code terminal:

```powershell
gcc --version
gdb --version
```

If either command is not found, install MinGW-w64 and add its `bin` directory to `PATH`, then restart VS Code.

## Build and run

Use **Terminal > Run Build Task** or press `Ctrl+Shift+B`. The executable is written to `build/task_list.exe`.

To run it from a terminal:

```powershell
build\task_list.exe
```

The **Run Tests** task builds and runs the test executable. Compiler warnings are configured to appear in VS Code's Problems panel.

## Debug

Open **Run and Debug**, select **Debug task list**, and start debugging. Set a breakpoint in `src/task.c` to inspect task state while adding or completing a task.

## Project layout

- `src/main.c` contains the menu and input flow.
- `src/task.c` and `include/task.h` contain the task-list behavior.
- `tests/test_task.c` contains focused tests for that behavior.
- `.vscode/tasks.json` and `.vscode/launch.json` make build, test, and debug repeatable.

## Suggested agent exercises

1. Add persistence to save and load tasks from a plain-text file.
2. Ask the agent to add tests before implementing a new command.
3. Review the agent's diff for bounds checking, memory ownership, and file errors.
4. Create a feature branch, commit the change, and inspect it in Source Control.
