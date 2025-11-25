
#pragma once

#include <string>

// find diagnostic pattern file in the standard locations. Returns an empty string if the file is not found.

std::string GetPatternFilePath(const std::string &instrument, const std::string &name = "");
