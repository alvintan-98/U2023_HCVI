#include <sys/stat.h>
#include <sys/unistd.h>
#include "qafFilterProps.h"
#include "qaParserUtils.h"

qafFilterProps *qafFilterProps::m_instance = 0;

static const std::string filterFileName("QafFilters.xml");

void qafFilterProps::save()
{
	try {
		m_options.toXMLFile(m_fileName.c_str());
	} catch(...) {
	}
}


// Read the XML filters file using the local directory or the DMD_QA_FRAMEWORK env. var.
qafFilterProps::qafFilterProps()
{
	struct stat fileStat; // For file existance test
	m_instance = this;
	m_fileName = filterFileName;
	CSCQafFilterOptions *options = new CSCQafFilterOptions;
	try {
	  // Try the current directory first
	  if (stat(m_fileName.c_str(), &fileStat) != 0) {	
	    // try the environment variable
	    std::string xmlFileName;
	    char *qa_framework = getenv("DMD_QA_FRAMEWORK");
	    if (qa_framework != NULL) {

	      xmlFileName = qa_framework;
	      xmlFileName += "/lib/" + filterFileName;
	      if (stat(xmlFileName.c_str(), &fileStat) == 0) {	
		m_fileName = xmlFileName;
	      } else {
		// Try the home directory
		m_fileName = "/" + filterFileName;
	      }
	    } else {
	      // Try the home directory
	      m_fileName = "/" + filterFileName;
	    }
	  }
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




