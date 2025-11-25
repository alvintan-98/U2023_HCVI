#ifndef H_XW_CONTROLLER
#define H_XW_CONTROLLER

#include <iostream>
#include <sys/types.h>
#include <unistd.h>
#include "xercesc/util/XercesDefs.hpp"
#include "xercesc/dom/DOM.hpp"
#include "xercesc/dom/DOMImplementationRegistry.hpp"
#include "xercesc/dom/DOMImplementation.hpp"
#include "xercesc/util/XMLChar.hpp"
#include "xercesc/framework/LocalFileFormatTarget.hpp"
#include "xercesc/framework/XMLFormatter.hpp"

XERCES_CPP_NAMESPACE_USE

#define charToUC( a ) XMLString::transcode( a )
#define STORAGE_SIZE 1000
#define CONFIG_FILE "config.txt"
#define DATA_FILE "data.txt"


class XW_Controller
{
 public:                    
	 XW_Controller( char *text1, char *text2, char * hostapplication );
	 ~XW_Controller();

	 void BenchmarkValue( const char *value );
	 DOMElement *  DataSetName( const char *name );
	 void DataSetComments( const char *comments , DOMElement * hDataset = NULL);
	 void DataSetValue( const char *value , DOMElement *  hDataset = NULL);
	 void ExitCondition( const char *condition );
	 void Write( const char *name );
	 void SetAppName( const char *name );
     

 private:
	 DOMImplementation *m_impl;
	 DOMDocument *m_doc;
	 DOMElement *m_docElem;
	 DOMElement *m_exeElem;
	 DOMElement *m_configElem;
	 DOMElement *m_connsElem;
	 DOMElement *m_dataElem;
	 DOMElement *m_curSet;
	 DOMElement *m_nameElem;
	 DOMWriter *m_writer;
	 char	*m_appName;
	 char	*m_hostapplication;

	 XW_Controller();	// no default constructor

	 void appBlock( char * hostapplication );
	 void userBlock();
	 void configBlock();
	 void connsBlock();
	 void connBlock();
	 
	 bool createConfigFile();
     bool RunCommand(const char * command,const char* fileName);

	 bool getTesterMode( char *storage );
	 bool getDate( char *storage );
	 bool getAppName( char *storage );
	 bool getAppRev( char *storage );
	 bool getSWRev( char *storage );
	 bool getUserName( char *storage );
	 bool getEMail( char *storage );
	 bool getHost( char *storage );
	 bool getBench( char *storage );
};



#endif
