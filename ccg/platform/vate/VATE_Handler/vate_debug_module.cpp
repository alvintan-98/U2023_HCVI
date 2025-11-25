/*-----------------------------------------------------------------------------
FILE: vate_debug_module.cpp
HISTORY:
07/22/09 agilliga
				-- Added common debug functions to output data to a file or std::out

-----------------------------------------------------------------------------*/

#define CURI_PLATFORM_USE_WINDOWS_H
#include <cmos_curi_platform.h>
#include <iostream>
#include <fstream>
#include "vate_debug_module.h"
#ifdef _INCLUDE_DEBUG_FUNCTIONS_

#ifdef _DEBUG
// #define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// Will make this a class later.
bool g_debugStreamActive = false;
std::ofstream g_debugFile;

bool debugStreamActive(void) { return g_debugStreamActive; }
bool debugStreamActive(bool active) 
{
	if (g_debugStreamActive == active) return active;
	if (g_debugStreamActive && g_debugFile.is_open()) g_debugFile.close();
	g_debugStreamActive = active;

	return g_debugStreamActive;
}

bool debugStreamActive(bool active, const std::string& debugFile)
{
	if (g_debugFile.is_open()) g_debugFile.close();
	if (active) g_debugFile.open(debugFile.c_str(), std::ios_base::out | std::ios_base::trunc);

	g_debugStreamActive = active;

	return g_debugStreamActive;
}

std::ostream& getDebugStream(void)
{
	if (!g_debugStreamActive) return std::cerr;
	if (g_debugFile.is_open()) return g_debugFile;

	return std::cout;
}
bool sendToDebugStream(const std::string& data, unsigned long debugLevel)
{
	if (!g_debugStreamActive) return false;
	getDebugStream() << data << std::endl;
	return true;
}

#endif