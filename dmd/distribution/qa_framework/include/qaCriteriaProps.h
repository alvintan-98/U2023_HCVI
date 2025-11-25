#ifndef _QA_CRITERIA_PARSER_PROPS_H_

#include <iostream>
#include <fstream>
#include "QaCriteriaOptions.h"

class qaCriteriaProps
{
public:

	static qaCriteriaProps *getInstance(std::string fileName) { 
		if (m_instance == 0) {
		  m_instance = new qaCriteriaProps(fileName);
		}
		return m_instance;
	}

	static qaCriteriaProps*getInstance() { 
		if (m_instance == 0) {
		  return NULL;
		}
		return m_instance;
	}

	static void unload() { delete m_instance; }

	CSCQaCriteriaOptions& getOptions(bool def = false) {
		return def == true ? m_defaultOptions : m_options;
	}

	void save();

	std::string getCriteriaFilename() const { return m_fileName; }
	std::string getJobFilename();
	std::string getMakeFilename();
	std::string getSTILFilename();
	std::string getAPGFilename();
	std::string getOutputFilename();
	std::string getGoldenFilename();
	std::string getSummaryFilename();
	std::string getResultFilename();
	std::string getLogFilename();
	std::string getScriptFilename();
	std::string getUnitTestFilename();

private:

	qaCriteriaProps(std::string fileName);
	~qaCriteriaProps() { m_instance = 0; }
	qaCriteriaProps(const qaCriteriaProps& source);
	qaCriteriaProps& operator=(const qaCriteriaProps& source);

	static qaCriteriaProps *m_instance;

	CSCQaCriteriaOptions m_options;
	CSCQaCriteriaOptions m_defaultOptions;

	std::string m_fileName;
};

#define  _QA_CRITERIA_PARSER_PROPS_H_
#endif //_QA_CRITERIA_PARSER_PROPS_H_
