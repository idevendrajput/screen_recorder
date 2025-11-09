#ifndef UTILS_H_
#define UTILS_H_

#include <string>
#include <vector>

// Returns a vector of command-line arguments.
std::vector<std::string> GetCommandLineArguments();

// Creates and attaches a console if one doesn't already exist.
void CreateAndAttachConsole();

#endif  // UTILS_H_

