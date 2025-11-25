#ifndef _CMI_LOAD_SOFTWARE_H_

#include <iostream>
#include <fstream>
//#include "CdbInstProps.h"
//#include "CdbTesterProps.h"
//#include "CdbReleaseProps.h"
//#include "CdbDefaultProps.h"

#include "XmlReleaseConfigReader.h"

class cmiLoadSW
{
public:

	static cmiLoadSW *getInstance() { 
		if (m_instance == 0) {
		  m_instance = new cmiLoadSW();
		}
		return m_instance;
	}

	static void unload() { delete m_instance; }

	bool setSwRelease(const std::string swRelease);
	std::vector<std::string> getSwReleases () const { return m_swReleases; }
	XmlReleaseConfigReader::ReleaseCFG* getReleaseConfig() { return m_releaseConfig; }
	std::string getSwBuild() const { return m_swBuild; }
	std::string getSwRelease() const { return m_swRelease; } 
	std::string getSwReleaseNoX() const { return m_swReleaseNoX; } 
	std::string getSwDir() const { return m_swDir; } 

	bool setSW();
	bool setCURI();
	bool setPCI();
	bool restart_dmd_nice();

private:

	cmiLoadSW();
	~cmiLoadSW() { m_swReleases.clear(); m_instance = 0; }

	static cmiLoadSW *m_instance;

	std::vector<std::string> m_swReleases;
	std::string m_swRelease;
	std::string m_swReleaseNoX;
	std::string m_swBuild;
	std::string m_swDir;
    XmlReleaseConfigReader::ReleaseCFG* m_releaseConfig;
	//CSCCdbReleaseConfigs* m_releaseConfig;
	// m_releaseConfig Release Configs for swRelease;
	// m_testerConfig Tester Deps
	// m_instDeps Inst Deps
	// m_defaultConfig Default Config
};

#define  _CMI_LOAD_SOFTWARE_H_
#endif //_CMI_LOAD_SOFTWARE_H_
