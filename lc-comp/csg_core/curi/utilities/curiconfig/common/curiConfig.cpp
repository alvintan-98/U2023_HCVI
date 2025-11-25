#if (defined(QT_DEBUG) || defined (QT_NO_DEBUG))
#ifdef QT_GIL_LIB
#include <Qt/qapplication.h>
#endif
// #include "curiconfig_qt.h"
// #include <qfileinfo.h>
#else
#include <string>
#endif
#include <cmos_curi_platform.h>
#include "curiConfig.h"
#include "curiConfigClass.h"
#include <iostream>
#include <QFileInfo>
#include <unistd.h>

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

        if (configArgs.isSet("dmd") && !configArgs.testerVerSet()) {
		configArgs.setArg("tester", "DMD");
		configArgs.setArg("release", configArgs.getArg("dmd"));
		if (!configArgs.isSet("testerbase")) configArgs.setArg("testerbase", "/usr/dmd");
	}
        else if (configArgs.isSet("enVision") && !configArgs.testerVerSet()) {
		configArgs.setArg("tester", "enVision");
		configArgs.setArg("release", configArgs.getArg("enVision"));
		if (!configArgs.isSet("testerbase")) configArgs.setArg("testerbase", "/opt/ltx");
        }
        else if (configArgs.isSet("unison") && !configArgs.testerVerSet()) {
		configArgs.setArg("tester", "unison");
		configArgs.setArg("release", configArgs.getArg("unison"));
		if (!configArgs.isSet("testerbase")) configArgs.setArg("testerbase", "/opt/ltx");
        }
	// To fix for RPM install
	if (configArgs.getArg("tester").compare("Diamond") == 0) configArgs.setArg("tester", "DMD");
	// Long way of doing this, need a better way.
        if (!configArgs.isSet("testerbase")) {
		if (configArgs.getArg("tester", "DMD").compare("DMD") == 0) configArgs.setArg("testerbase", "/usr/dmd");
		else configArgs.setArg("testerbase", "/opt/ltx");
	}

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
	cmos::utilities::configCuri cc(configArgs);
	// cc.setDefaultVersions(configArgs.testerBaseDir(), configArgs.curiBaseDir());
	cc.createIfMissing();


	// Lets get the switchs for curi & tester, replace if not set.
	std::string l_curiVersion(configArgs.curiVer());
	std::string l_testerVersion(configArgs.testerVer());

	if (!configArgs.curiVerSet()) l_curiVersion = cc.getDefaultCuriVersion();
	if (!configArgs.testerVerSet()) l_testerVersion = cc.getDefaultTesterVersion();

	// If either of the above are empty, then we have an error in that the software is not installed or specified.

	bool l_curiSet = (l_curiVersion.length() > 0);
	bool l_testerSet = (l_testerVersion.length() > 0);
	if (l_curiSet && !l_testerSet) {
             std::string linkTo("CURI");
            if (configArgs.getArg("tester").compare("unison") == 0) linkTo = "unison";
            if (configArgs.setLink() || configArgs.setRel()) cc.makeCuriLinkIfMissing(configArgs.curiVer(), linkTo);
        }
	if (!l_curiSet || !l_testerSet) {
                if (!configArgs.isSet("silent")) {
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
                }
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
					// the 3rd element is used to distinguish between CURI & unison, take it out of the freshen check.
					if ((2 != idx) && (freshenVersion[idx] > currentVersion[idx])) freshenIsNewer = true;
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
