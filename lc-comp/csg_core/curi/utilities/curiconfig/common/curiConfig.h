#ifndef _CURI_CONFIG_H_INCLUDED_
#include <iostream>
#include "argSwitches.h"

class localSwitches : public utilities::args::argSwitches {	// May move into configClass later.
private:

public:
	localSwitches() {}
	localSwitches(int argc, char **argv) { scanArgs(argc, argv); }
        virtual ~localSwitches() {}

	bool initArgList(void) {
		std::string desc;
		addArg("r", "setrel", "Change the CURI release to tester release relationship based on the <tester os> and curi switches");

		addArg("l", "link", "Change the CURI link based on the <tester os> switch. If the entry does not exist, add to current list. If the <tester os> entry exists, use the current CURI reference");

		addArg("f", "freshen", "Change the CURI reference for a specified <tester os> if the current CURI release specified is newer than the existing refernce");

		addArg("c", "curi", "Modify tables for specific curi release, if omitied, the value that \"CURI\" points to will be used.", true, "release");
		addArg("d", "dmd", "Modify tables for specific tester release, if omitied, the value that \"current\" points to will be used.", true, "release");
		addArg("e", "enVision", "Modify tables for specific tester release, if omitied, the value that \"ltx_os\" points to will be used.", true, "release");
		addArg("u", "unison", "Modify tables for specific tester release, if omitied, the value that \"ltx_os\" points to will be used.", true, "release");
		addArg("t", "tester", "Modify tables for specific tester OS", true, "release");
		addArg("tr", "release", "Modify tables for specific tester release, if omitied, the value that \"ltx_os\" points to will be used.", true, "release");

		addArg("s", "silent", "Run silent, do not display help errors occur, just exit");
		desc = "Set the base directory to search for Tester releases, if not set, use ";
		desc += "the Default tester directory"; // DEFAULT_TESTER_DIR;
		addArg("db", "testerbase", desc, true, "directory");

		desc = "Set the base directory to search for CURI releases, if not set, use ";
		desc += CURI_INSTALL_PREFIX;
		addArg("cb", "curibase", desc, true, "directory");

		desc = "Target filename to store version lookup tables, if not specified, use ";
		desc += CURI_INSTALL_PREFIX;
		addArg("o", "outfile", desc, true, "filename");

		addArg("g", "gui", "Launch the GUI interface, not yet implemented");
		addArg("h", "help", "Print these message");

		// The following are hidden args and will not be displayed in the help output
		addArg("-", "rpmTrigger", "Set during rpm installs, what trigger", true, "notset");
		addArg("-", "rpmInstallDir", "Set during rpm installs, what directory to install to", true, "notset");
		addArg("-", "rpmInstallCuri", "Set during rpm installs, what version of CURI to install", true, "notset");
		addArg("-", "rpmTesterType", "Set during rpm installs, what tester platform", true, "notset");
		addArg("-", "rpmCuriMajor", "Set during rpm installs, what CURI Major Number", true, "notset");
		addArg("-", "rpmCuriMinor", "Set during rpm installs, what CURI Minor Number", true, "notset");
		addArg("-", "rpmMajor", "Set during rpm installs, what CURI RPM Major Number", true, "notset");
		addArg("-", "rpmMinor", "Set during rpm installs, what CURI RPM Minor Number", true, "notset");
		addArg("-", "rpmTargetOS", "Set during rpm installs, Host OS (cnt4.6, rhel3 etc.)", true, "notset");
		addArg("-", "rpmLegacyInstallDir", "Set during rpm installs, has CURI moved", true, "notset");

		addExample("-r", "Set the CURI release based on the \"current\" version of diamond used");
		addExample("--link --dmd v2.1.0 --curi CURI_1.8_1.49", "Set the CURI release based on the specified version of diamond used, if the elements are not in the configuration file but exist on the system then add the reference to the configuration file");
		addExample("--setrel -d v1.5.2", "Set the CURI release based on the specified version of diamond used");
		addExample("--dmd v1.5.2 --curi CURI_1.7_1.39", "Set the CURI release for the specified version of diamond and do not change the link");
		addExample("-c CURI_1.7_1.39", "Set the CURI release for the \"current\" version of diamond and change the link");
		addExample("-r", "Set the CURI release based on the \"ltx_os\" version of enVision used");
		addExample("--link --tester R15.4.0 --curi CURI_1.8_1.49", "Set the CURI release based on the specified version of enVision used, if the elements are not in the configuration file but exist on the system then add the reference to the configuration file");
		addExample("--setrel -t R15.4.0", "Set the CURI release based on the specified version of enVision used");
		addExample("--tester R15.4.0 --curi CURI_1.7_1.39", "Set the CURI release for the specified version of enVision and do not change the link");
		addExample("-c CURI_1.7_1.39", "Set the CURI release for the \"ltx_os\" version of enVision and change the link");



		// Setup some defaults, the scanArgs will override any if them.
		std::string l_buffer(CURI_INSTALL_PREFIX);
		setArg("curibase", l_buffer);
		l_buffer += "/releaseConfig.xml";
		setArg("outfile", l_buffer);
		// setArg("testerbase", DEFAULT_TESTER_DIR);

		return true;
	}

	std::string v;
	const std::string& configFile(void)  { return getArg("outfile"); }
	const std::string& testerBaseDir(void)  { return getArg("testerbase"); }
	const std::string& curiBaseDir(void) { return getArg("curibase"); }

	const std::string& tester(void)      { return getArg("tester"); }

	const std::string& testerVer(void)      { return getArg("release"); }
	bool               testerVerSet(void)   { return isSet("release"); }

	const std::string& curiVer(void)     { return getArg("curi"); }
	bool               curiVerSet(void)  { return isSet("curi"); }
	bool               setRel(void)     { return isSet("setrel"); }
	bool               setLink(void)     { return isSet("link"); }
	bool               freshen(void)     { return isSet("freshen"); }

	bool showHelp(void) {
		if ((scannedOptions() == 0) || (isSet("help"))) {
			displayHelp(std::cout, 75);
			return true;
		}
		return false;
	}

};

#define _CURI_CONFIG_H_INCLUDED_
#endif
