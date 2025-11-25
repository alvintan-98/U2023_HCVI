#ifndef _QAF_FILTER_PARSER_PROPS_H_

#include <iostream>
#include <fstream>
#include "QafFilterOptions.h"

class qafFilterProps
{
public:

	static qafFilterProps *getInstance() { 
		if (m_instance == 0) {
		  m_instance = new qafFilterProps();
		}
		return m_instance;
	}

	static void unload() { delete m_instance; }

	CSCQafFilterOptions& getOptions(bool def = false) {
		return def == true ? m_defaultOptions : m_options;
	}

	void save();

	std::string getCriteriaFilename() const { return m_fileName; }

private:

	qafFilterProps();
	~qafFilterProps() { m_instance = 0; }
	qafFilterProps(const qafFilterProps& source);
	qafFilterProps& operator=(const qafFilterProps& source);

	static qafFilterProps *m_instance;

	CSCQafFilterOptions m_options;
	CSCQafFilterOptions m_defaultOptions;

	std::string m_fileName;
};

#define  _QAF_FILTER_PARSER_PROPS_H_
#endif //_QAF_FILTER_PARSER_PROPS_H_
