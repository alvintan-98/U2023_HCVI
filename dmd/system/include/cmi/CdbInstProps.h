#ifndef _CDB_INST_PROPS_H_

#include <iostream>
#include <fstream>
#include "CdbInstCol.h"
#include "CdbCmi.h"

class cdbInstProps : public CSCCdbCmi
{
public:

	static cdbInstProps *getInstance() { 
		if (m_instance == 0) {
		  m_instance = new cdbInstProps();
		}
		return m_instance;
	}

	static void unload() { delete m_instance; }

	CSCCdbInstCol& getOptions(bool def = false) {
		return def == true ? m_instDepsDefaultOptions : m_instDepsOptions;
	}

	void save();

private:

	cdbInstProps();
	~cdbInstProps() { m_instance = 0; }
	cdbInstProps(const cdbInstProps& source);
	cdbInstProps& operator=(const cdbInstProps& source);

	static cdbInstProps *m_instance;
	std::string m_configFile;

	CSCCdbInstCol m_instDepsOptions;
	CSCCdbInstCol m_instDepsDefaultOptions;

};

#define  _CDB_INST_PROPS_H_
#endif //_CDB_INST_PROPS_H_
