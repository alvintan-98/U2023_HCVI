#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_interface.h>
#include <iostream>


class curi_interface : public isg_interface {
public:
	curi_interface () {}
	~curi_interface () {}
};



int main (int argc, char *argv[])
{
	bool l_showCuriSettings = false;
	bool l_doExit = false;
	bool l_clientExit = false;
	std::string l_tcpipAccess("TCPIP Link:HEAD1");
	int32_t l_runCount = 2;

	std::string l_Equipment("");

	int arg_idx = 1;
	while (arg_idx < argc) {
		if (_STRNICMP_("-showCuriSettings", argv[arg_idx]) == 0) l_showCuriSettings = true;
		else if (_STRNICMP_("-doExit", argv[arg_idx]) == 0) l_doExit = true;
		else if (_STRNICMP_("-clientExit", argv[arg_idx]) == 0) l_clientExit = true;
		else if (_STRNICMP_("-i", argv[arg_idx]) == 0) {
			arg_idx++;
			if (argv[arg_idx] != NULL) {
				if (1 != sscanf(argv[arg_idx], "%ld", &l_runCount)) l_runCount = 2;
			}
		}
		else if (_STRNICMP_("-tcpip", argv[arg_idx]) == 0) {
			arg_idx++;
			if (argv[arg_idx] != NULL) l_tcpipAccess = std::string(argv[arg_idx]);
		}
		arg_idx++;
	}

	curi_interface robots;

	if (l_showCuriSettings) {
		// Lets see what CURI thinks it has, it will be dumped to standard out
		robots.invoke("Show Configurations");
		// Lets look at all the variables that CURI is keeping track of.
		robots.invoke("Show All SetS/GetS Settings");
		std::cout << "Current Equipment is : " << robots.get("Current Equipment") << std::endl;
	}




	if (l_doExit) exit(0); // Force non-destructor exit.


	std::cout << "Lets try accessing the TCPIP port..." << std::endl;

	std::string t = l_tcpipAccess + ":Query";
	std::string v("");
	
	if (l_clientExit) {
		// Sync first.

		do {
			robots.invoke(t, v = "Hello");
			std::cout << t << ": " << v << " = " << robots.get(t) << std::endl;
		} while (robots.get(t).compare("FAIL") == 0);

		robots.invoke(t, v = "doExit");
		std::cout << t << ": " << v << " = " << robots.get(t) << std::endl;
		
	}

	for (int32_t i = 0; i < l_runCount; i++, _SLEEP_SEC_(2)) {
		robots.invoke(t, v = "Hello");
		std::cout << t << ": " << v << " = " << robots.get(t) << std::endl;
	}

	return(0);
}
