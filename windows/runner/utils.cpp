#include "utils.h"

#include <Windows.h>
#include <io.h>
#include <stdio.h>
#include <iostream>
#include <fstream>

#include <flutter_windows.h>

// Returns a vector of command-line arguments.
std::vector<std::string> GetCommandLineArguments() {
  std::vector<std::string> command_line_arguments;

  // Convert the UTF-16 command line arguments to UTF-8 for the engine to use.
  int argc;
  wchar_t** argv = ::CommandLineToArgvW(::GetCommandLineW(), &argc);
  if (argv == nullptr) {
    return command_line_arguments;
  }

  for (int i = 1; i < argc; i++) {
    // Convert the UTF-16 argument to UTF-8.
    char buffer[32768];
    ::WideCharToMultiByte(CP_UTF8, 0, argv[i], -1, buffer, sizeof(buffer),
                          nullptr, nullptr);
    command_line_arguments.push_back(buffer);
  }

  ::LocalFree(argv);
  return command_line_arguments;
}

// Creates and attaches a console if one doesn't already exist.
void CreateAndAttachConsole() {
  if (::AllocConsole()) {
    FILE* unused;
    if (freopen_s(&unused, "CONOUT$", "w", stdout)) {
      _dup2(_fileno(stdout), 1);
    }
    if (freopen_s(&unused, "CONOUT$", "w", stderr)) {
      _dup2(_fileno(stdout), 2);
    }
    std::ios::sync_with_stdio();
    std::cout.clear();
    std::clog.clear();
    std::cerr.clear();
    std::cin.clear();
  }
}

