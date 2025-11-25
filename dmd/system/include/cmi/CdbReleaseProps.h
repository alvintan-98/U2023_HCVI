#ifndef _CDB_RELEASE_PROPS_H_

#include <iostream>
#include <fstream>
#include "CdbReleaseCol.h"
#include "CdbCmi.h"

class cdbReleaseProps : public CSCCdbCmi
{
public:

	static cdbReleaseProps *getInstance() { 
		if (m_instance == 0) {
		  m_instance = new cdbReleaseProps();
		}
		return m_instance;
	}

	static void unload() { delete m_instance; }

	CSCCdbReleaseCol& getOptions(bool def = false) {
		return def == true ? m_releaseConfigsDefaultOptions : m_releaseConfigsOptions;
	}

	void save();

private:

	cdbReleaseProps();
	~cdbReleaseProps() { m_instance = 0; }
	cdbReleaseProps(const cdbReleaseProps& source);
	cdbReleaseProps& operator=(const cdbReleaseProps& source);

	static cdbReleaseProps *m_instance;
	std::string m_configFile;

	CSCCdbReleaseCol m_releaseConfigsOptions;
	CSCCdbReleaseCol m_releaseConfigsDefaultOptions;

};

#define _CDB_RELEASE_PROPS_H_
#endif //_CDB_RELEASE_PROPS_H_
