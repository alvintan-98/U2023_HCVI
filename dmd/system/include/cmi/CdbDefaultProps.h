#ifndef _CDB_DEFAULT_PROPS_H_

#include <iostream>
#include <fstream>
#include <string>
#include "CdbDefaultCol.h"
#include "CdbCmi.h"

class cdbDefaultProps : public CSCCdbCmi
{
public:

	static cdbDefaultProps *getInstance() { 
		if (m_instance == 0) {
		  m_instance = new cdbDefaultProps();
		}
		return m_instance;
	}

	static cdbDefaultProps *getInstance(std::string filename) { 
		if (m_instance == 0) {
		  m_instance = new cdbDefaultProps(filename);
		}
		return m_instance;
	}

	static void unload() { delete m_instance; }

	CSCCdbDefaultCol& getOptions(bool def = false) {
		return def == true ? m_defaultConfigsDefaultOptions : m_defaultConfigsOptions;
	}

	void save();

private:

	cdbDefaultProps();
	cdbDefaultProps(std::string filename);
	~cdbDefaultProps() { m_instance = 0; }
	cdbDefaultProps(const cdbDefaultProps& source);
	cdbDefaultProps& operator=(const cdbDefaultProps& source);

	static cdbDefaultProps *m_instance;
	std::string m_configFile;

	CSCCdbDefaultCol m_defaultConfigsOptions;
	CSCCdbDefaultCol m_defaultConfigsDefaultOptions;

};

#define  _CDB_DEFAULT_PROPS_H_
#endif //_CDB_DEFAULT_PROPS_H_
