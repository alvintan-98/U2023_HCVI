#ifndef _CDB_TESTER_PROPS_H_

#include <iostream>
#include <fstream>
#include "CdbTesterCol.h"
#include "CdbCmi.h"

class cdbTesterProps : public CSCCdbCmi
{
public:

	static cdbTesterProps *getInstance() { 
		if (m_instance == 0) {
		  m_instance = new cdbTesterProps();
		}
		return m_instance;
	}

	static void unload() { delete m_instance; }

	CSCCdbTesterCol& getOptions(bool def = false) {
		return def == true ? m_testerConfigsDefaultOptions : m_testerConfigsOptions;
	}

	void save();

private:

	cdbTesterProps();
	~cdbTesterProps() { m_instance = 0; }
	cdbTesterProps(const cdbTesterProps& source);
	cdbTesterProps& operator=(const cdbTesterProps& source);

	static cdbTesterProps *m_instance;
	std::string m_configFile;

	CSCCdbTesterCol m_testerConfigsOptions;
	CSCCdbTesterCol m_testerConfigsDefaultOptions;

};

#define  _CDB_TESTER_PROPS_H_
#endif //_CDB_TESTER_PROPS_H_
