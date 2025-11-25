#include "HCVI_SafetyManager.h"

// Definition of static members
std::unique_ptr<SafetyManager> SafetyManager::instance = nullptr;
std::mutex SafetyManager::instanceMutex;