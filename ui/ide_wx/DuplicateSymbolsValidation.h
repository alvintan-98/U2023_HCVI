#pragma once

#include <iostream>
#include <string>
#include <vector>

// Check the passed in library for symbols with names that duplicate names in Unison libraries
// or in system libraries on which Unison depends.
bool DuplicateSymbolsValidation(const std::vector<std::string>& libraryNames); // The full path to the application library on which to run the test