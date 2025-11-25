// test_VATE_handler.cpp : Defines the entry point for the console application.
//

#define CURI_PLATFORM_USE_WINDOWS_H
#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_types.h>
#include "vate_user_production_interface.h"
#include <iostream>

int main(int argc, char* argv[])
{
	std::cout << "Error String: " << getProduction().errorStr() << std::endl;
	getProduction().laser().power("", false);
	return 0;
}

