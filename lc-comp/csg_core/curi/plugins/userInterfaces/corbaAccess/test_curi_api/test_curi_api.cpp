// test_curi_api.cpp : Defines the entry point for the console application.
//
#if (defined(WIN32) || defined(_WINDOWS))
#include <windows.h>
#endif

#include <cmos_curi_external_API.h>
#include <iostream>

int main(int argc, char* argv[])
{

	std::string readBack;

	cmos::curi::communicationConnection theMeter("GPIB Link", "Meter");
	cmos::curi::communicationConnection theScope("GPIB Link", "Scope");

	if (theMeter.query(std::string("*IDN?"), readBack)) {
		std::cout << readBack << std::endl;
	}

	if (theScope.query(std::string("*IDN?"), readBack)) {
		std::cout << readBack << std::endl;
	}

	if (theMeter.write(std::string("*IDN?"))) {
		if (theMeter.read(readBack)) {
		    std::cout << readBack << std::endl;
	    }
	}
	return 0;
}

