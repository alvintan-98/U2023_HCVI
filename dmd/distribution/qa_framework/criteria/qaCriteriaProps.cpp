#include "qaCriteriaProps.h"
#include "qaParserUtils.h"

qaCriteriaProps *qaCriteriaProps::m_instance = 0;

static const std::string fileName("ITE.properties");

void qaCriteriaProps::save()
{
	try {
		m_options.toXMLFile(m_fileName.c_str());
	} catch(...) {
	}
}

qaCriteriaProps::qaCriteriaProps(std::string fileName)
{
	m_instance = this;
	m_fileName = fileName;

	CSCQaCriteriaOptions *options = new CSCQaCriteriaOptions;
	try {
		options->parseXMLFile(m_fileName.c_str());
	} catch(...) {
		delete options;
		options = 0;
	}
	if (options != 0) {
		m_options = *options;
		delete options;
	}
}

std::string qaCriteriaProps::getJobFilename() 
{
	return (replaceExt(m_fileName, ".job"));
}
std::string qaCriteriaProps::getMakeFilename()
{
	return (replaceExt(m_fileName, ".make"));
}
std::string qaCriteriaProps::getSTILFilename()
{
	return (replaceExt(m_fileName, ".stil"));
}
std::string qaCriteriaProps::getAPGFilename()
{
	return (replaceExt(m_fileName, ".apg"));
}
std::string qaCriteriaProps::getOutputFilename()
{
	return (replaceExt(m_fileName, ".out"));
}
std::string qaCriteriaProps::getGoldenFilename()
{
	return (replaceExt(m_fileName, ".golden"));
}
std::string qaCriteriaProps::getSummaryFilename()
{
	return (replaceExt(m_fileName, ".sum"));
}
std::string qaCriteriaProps::getResultFilename()
{
	return (replaceExt(m_fileName, ".result"));
}
std::string qaCriteriaProps::getLogFilename()
{
	return (replaceExt(m_fileName, ".log"));
}
std::string qaCriteriaProps::getScriptFilename()
{
	return (replaceExt(m_fileName, ".scr"));
}
std::string qaCriteriaProps::getUnitTestFilename()
{
	return (replaceExt(m_fileName, ".ut"));
}



