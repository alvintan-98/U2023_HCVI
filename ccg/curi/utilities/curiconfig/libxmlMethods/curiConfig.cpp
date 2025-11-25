#if (defined(QT_DEBUG) || defined (QT_NO_DEBUG))
#ifdef QT_GIL_LIB
#include <Qt/qapplication.h>
#endif
// #include "curiconfig_qt.h"
// #include <qfileinfo.h>
#else
#include <string>
#endif

#include "curiConfigClass.h"
#include "argSwitches.h"
#include <iostream>
#include <QFileInfo>
#include <unistd.h>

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
#ifdef _DMD_TESTER_
		addArg("d", "dmd", "Modify tables for specific tester release, if omitied, the value that \"current\" points to will be used.", true, "release");
#endif
#ifdef _ENVISION_TESTER_
		addArg("t", "tester", "Modify tables for specific tester release, if omitied, the value that \"ltx_os\" points to will be used.", true, "release");
#endif

		desc = "Set the base directory to search for Tester releases, if not set, use ";
		desc += DEFAULT_TESTER_DIR;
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

#ifdef _DMD_TESTER_
		addExample("-r", "Set the CURI release based on the \"current\" version of diamond used");
		addExample("--link --dmd v2.1.0 --curi CURI_1.8_1.49", "Set the CURI release based on the specified version of diamond used, if the elements are not in the configuration file but exist on the system then add the reference to the configuration file");
		addExample("--setrel -d v1.5.2", "Set the CURI release based on the specified version of diamond used");
		addExample("--dmd v1.5.2 --curi CURI_1.7_1.39", "Set the CURI release for the specified version of diamond and do not change the link");
		addExample("-c CURI_1.7_1.39", "Set the CURI release for the \"current\" version of diamond and change the link");
#endif
#ifdef _ENVISION_TESTER_
		addExample("-r", "Set the CURI release based on the \"ltx_os\" version of enVision used");
		addExample("--link --tester R15.4.0 --curi CURI_1.8_1.49", "Set the CURI release based on the specified version of enVision used, if the elements are not in the configuration file but exist on the system then add the reference to the configuration file");
		addExample("--setrel -t R15.4.0", "Set the CURI release based on the specified version of enVision used");
		addExample("--tester R15.4.0 --curi CURI_1.7_1.39", "Set the CURI release for the specified version of enVision and do not change the link");
		addExample("-c CURI_1.7_1.39", "Set the CURI release for the \"ltx_os\" version of enVision and change the link");
#endif



		// Setup some defaults, the scanArgs will override any if them.
		std::string l_buffer(CURI_INSTALL_PREFIX);
		setArg("curibase", l_buffer);
		l_buffer += "/releaseConfig.xml";
		setArg("outfile", l_buffer);
		setArg("testerbase", DEFAULT_TESTER_DIR);

		return true;
	}

	std::string v;
	const std::string& configFile(void)  { return getArg("outfile"); }
	const std::string& testerBaseDir(void)  { return getArg("testerbase"); }
	const std::string& curiBaseDir(void) { return getArg("curibase"); }
#ifdef _DMD_TESTER_
	const std::string& testerVer(void)      { return getArg("dmd"); }
	bool               testerVerSet(void)   { return isSet("dmd"); }
#else
	const std::string& testerVer(void)      { return getArg("tester"); }
	bool               testerVerSet(void)   { return isSet("tester"); }
#endif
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

#include <fstream>

std::ofstream g_debugFile;

std::ostream& getOutputStream(void);


std::ostream& getOutputStream(void)
{
        if (!g_debugFile.is_open()) {
                g_debugFile.open("/tmp/curiConfig.log", std::ios_base::out | std::ios_base::app);
                if (!g_debugFile.is_open()) return std::cerr;
        }
        return g_debugFile;
}

bool doPostRpmTrigger(localSwitches& cArgs);

int main( int argc, char ** argv )
{
#if (defined(QT_VERSION) && defined(QT_GIL_LIB)) // We just want to know if this is a QT build, so grab a gereral define.
	QApplication a( argc, argv, false);

	localSwitches configArgs(a.argc(), a.argv());
#else
	localSwitches configArgs(argc, argv);
#endif

	if (configArgs.showHelp()) return 0; // Was just displaying options, so exit cleanly.

	if (configArgs.isSet("rpmTrigger")) {
#if 0
		getOutputStream() << "rpmTrigger          : " << configArgs.getArg("rpmTrigger") << std::endl;
		getOutputStream() << "rpmInstallDir       : " << configArgs.getArg("rpmInstallDir") << std::endl;
		getOutputStream() << "rpmInstallCuri      : " << configArgs.getArg("rpmInstallCuri") << std::endl;
		getOutputStream() << "rpmTesterType       : " << configArgs.getArg("rpmTesterType") << std::endl;
		getOutputStream() << "rpmCuriMajor        : " << configArgs.getArg("rpmCuriMajor") << std::endl;
		getOutputStream() << "rpmCuriMinor        : " << configArgs.getArg("rpmCuriMinor") << std::endl;
		getOutputStream() << "rpmMajor            : " << configArgs.getArg("rpmMajor") << std::endl;
		getOutputStream() << "rpmMinor            : " << configArgs.getArg("rpmMinor") << std::endl;
		getOutputStream() << "rpmTargetOS         : " << configArgs.getArg("rpmTargetOS") << std::endl;
		getOutputStream() << "rpmLegacyInstallDir : " << configArgs.getArg("rpmLegacyInstallDir") << std::endl;
		g_debugFile.close();
		return 0;
#endif
	//	if (configArgs.getArg("rpmTrigger").compare("post") == 0) doPostRpmTrigger(configArgs);
		return 0;

        }

	// Lets create an XML file.
	cmos::utilities::configCuri cc(configArgs.configFile());
	cc.setDefaultVersions(configArgs.testerBaseDir(), configArgs.curiBaseDir());
	cc.createIfMissing();


	// Lets get the switchs for curi & tester, replace if not set.
	std::string l_curiVersion(configArgs.curiVer());
	std::string l_testerVersion(configArgs.testerVer());

	if (!configArgs.curiVerSet()) l_curiVersion = cc.getDefaultCuriVersion();
	if (!configArgs.testerVerSet()) l_testerVersion = cc.getDefaultTesterVersion();

	// If either of the above are empty, then we have an error in that the software is not installed or specified.

	bool l_curiSet = (l_curiVersion.length() > 0);
	bool l_testerSet = (l_testerVersion.length() > 0);
	if (!l_curiSet || !l_testerSet) {
		configArgs.displayHelp(std::cerr);
		std::cerr << std::endl << std::endl;
		std::cerr << "ERROR: " << configArgs.getCommand() << " is unable to determine the following setting" << ((l_curiSet || l_testerSet) ? "" : "s") << std::endl << std::endl;
		if (!l_curiSet) {
			std::cerr << "    " << "No CURI version was set as a command line option and no default version could be determined from the direcory " << configArgs.curiBaseDir() << std::endl;
		}
		if (!l_testerSet) {
			std::cerr << "    " << "No Tester version was set as a command line option and no default version could be determined from the direcory " << configArgs.testerBaseDir() << std::endl;
		}
		std::cerr << std::endl << "  Exiting " << configArgs.getCommand() << std::endl;
		return 0;
	}

	if (configArgs.setLink()) {
		// The set link option is used, this says add the reference if it does not exist.
		const std::string& l_curiRef = cc.getCuriReferenceEntry(l_testerVersion);
		// For links, we add the reference if it does not exist.
		// As the link test is the first check, we test the saveRequired flag also, this will indicate
		// that the file was created based on the cc.createIfMissing(); check above.
		if ((l_curiRef.length() < 1) || cc.saveRequired()) {
			if (!cc.addReferenceEntry(l_testerVersion, l_curiVersion)) {
				// try with the default curi version
				cc.addReferenceEntry(l_testerVersion, cc.getDefaultCuriVersion());
			}
		}
		else l_curiVersion = l_curiRef; // Otherwise use the value already set.
	}
	else if (configArgs.freshen()) {
		// The freshen refernce option is used, this says, if the current version specified
		// is newer than the existing version reference, update the existing reference.
		const std::string& l_curiRef = cc.getCuriReferenceEntry(l_testerVersion);
		if (l_curiRef.length() < 1) cc.addReferenceEntry(l_testerVersion, l_curiVersion);
		else { // test if newer.
			int currentVersion[4] = {0, 0, 0, 0};
			int freshenVersion[4] = {0, 0, 0, 0};
			int nScanCurrent = sscanf(l_curiRef.c_str(), "CURI_%d.%d_%d.%d%*s", &currentVersion[0], &currentVersion[1], &currentVersion[2], &currentVersion[3]);
			int nScanFreshen = sscanf(l_curiVersion.c_str(), "CURI_%d.%d_%d.%d%*s", &freshenVersion[0], &freshenVersion[1], &freshenVersion[2], &freshenVersion[3]);
			if ((nScanCurrent == 4) && (nScanFreshen == 4)) {
				bool freshenIsNewer = false;
				int idx = 0;
				for (idx = 0; ((idx < 4) && !freshenIsNewer); idx++) {
					if (freshenVersion[idx] > currentVersion[idx]) freshenIsNewer = true;
				}
				if (freshenIsNewer) cc.addReferenceEntry(l_testerVersion, l_curiVersion);
			}
		}
	}
	else { // Did we want to modify the table?
		if ((configArgs.curiVerSet()) && (configArgs.testerVerSet())) {
			cc.addReferenceEntry(configArgs.testerVer(), configArgs.curiVer());
		}
		else if (configArgs.testerVerSet()) cc.addReferenceEntry(configArgs.testerVer());
		else if (configArgs.curiVerSet()) cc.setTesterReference(configArgs.curiVer());
	}

	cc.writeToXml();

	if (configArgs.setLink() || configArgs.setRel()) cc.vaidateCuriLink(configArgs.testerVer());

	return 0;
}

bool doPostRpmTrigger(localSwitches& cArgs)
{
	if (!cArgs.isSet("rpmLegacyInstallDir")) return true;
	if (cArgs.getArg("rpmLegacyInstallDir").compare("none") == 0) return true;

// Create the links from new to old

	// First link this new release back to the old directoy.
	std::string linkFrom = cArgs.getArg("rpmLegacyInstallDir") + std::string("/") + cArgs.getArg("rpmInstallCuri");
	std::string linkTo = cArgs.getArg("rpmInstallDir") + std::string("/") + cArgs.getArg("rpmInstallCuri");
	if (!QFileInfo(linkFrom.c_str()).exists()) {
std::cout << "LinkFrom: " << linkFrom << std::endl;
std::cout << "LinkTo  : " << linkTo << std::endl;
		symlink(linkTo.c_str(), linkFrom.c_str());
	}

// Just using this function to link and copy config files. Will get smarter in the future.
	bool l_isLink = false;
	if (cmos::utilities::fileExists(cArgs.configFile(), l_isLink)) return true;

	std::string l_legacyConfigFile = cArgs.getArg("rpmLegacyInstallDir") + std::string("/releaseConfig.xml");
	if (!cmos::utilities::fileExists(l_legacyConfigFile, l_isLink)) return true;
	if (l_isLink) return true;

	// Ok, now we have a file in the legacy dir, but not the new dir.

	cmos::utilities::configCuri cc;
	if (cc.readFromXml(l_legacyConfigFile)) {
		cc.writeToXml(cArgs.configFile());
		
		symlink(cArgs.configFile().c_str(), l_legacyConfigFile.c_str());
	}


	return true;
}
