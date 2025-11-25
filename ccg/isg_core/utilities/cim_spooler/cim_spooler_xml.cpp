// May make this a dll later.
//
#include "stdafx.h"
#include "cim_spooler_xml.h"
// For reading the config file
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/parserInternals.h>
#ifdef UNICODE
#include <libxml/xmlunicode.h>
#endif


cim_parse_xml::cim_parse_xml(void)
{
	return;
}

bool cim_parse_xml::scan(const char * docHeader, const char * cFile, const char * defDir)
{
	LIBXML_TEST_VERSION
	
	xmlDocPtr doc;
	xmlNodePtr cur;
/*	
	if (defDir) { // Setup the defaults first, these may be overridden later.
		_ftp.localBaseDir = defDir + CStdStringA("\\Test\\Test Program Spool");
	}
*/	
	xmlLineNumbersDefault(1);
	doc = xmlParseFile(cFile);
	if (doc == NULL ) 
	{
		// Will parse here.
		_Error = -1;
		return false;
	}
	
	xmlValidCtxt cvp;
	
	cvp.userData = (void *) NULL;
	cvp.error    = (xmlValidityErrorFunc) NULL;
	cvp.warning  = (xmlValidityWarningFunc) NULL;
	if (!xmlValidateDocument(&cvp, doc)) {
		_Error = -2;
		xmlFreeDoc(doc);
		return false;
	}

	if ((cur = xmlDocGetRootElement(doc)) == NULL) {
		_Error = -3;
		xmlFreeDoc(doc);
		return false;
	}

	if (xmlStrcmp(cur->name, (const xmlChar *) docHeader)) 	{
		_Error = -4;
		xmlFreeDoc(doc);
	}
	
//	GemVarStrData data;

	cur = cur->xmlChildrenNode;

	CStdString language, langRef, coding;
	CStdString cimReference, codeRef;
	CStdStringA local;

	while (cur != NULL) 
	{
		if ((!xmlStrcmp(cur->name, (const xmlChar *)"Config"))) {
			char *p;
			p = (char *)xmlGetProp(cur, (const xmlChar *) "CIM_TEST_PROGRAM_DIR");
			if (p) _ftp.localBaseDir = p;
			_curLang = (char *)xmlGetProp(cur, (const xmlChar *) "CIM_LANGUAGE");
			_curLang.ToUpper();

			cur = cur->xmlChildrenNode;
			xmlNodePtr cimLookup;
			cimLookup = cur;
			while (cimLookup != NULL)
			{
				if ((!xmlStrcmp(cimLookup->name, (const xmlChar *)"BlockComputer"))) 
				{
					//expecting attributes of Language lookup tables
					_ftp.ipAddr	 =	(char *)xmlGetProp(cimLookup, (const xmlChar *)"ipAddr");
					_ftp.remoteBaseDir =	(char *)xmlGetProp(cimLookup, (const xmlChar *)"FTP_DIR");
					_ftp.remoteDlogBaseDir =	(char *)xmlGetProp(cimLookup, (const xmlChar *)"FTP_DLOG_DIR");
					_ftp.user	 =	(char *)xmlGetProp(cimLookup, (const xmlChar *)"FTP_USER");
					_ftp.pw		 =	(char *)xmlGetProp(cimLookup, (const xmlChar *)"FTP_PW");
				}
				cimLookup = cimLookup->next;
			}
			cur = cur->parent;
		}
	
		cur = cur->next;
	}

	xmlFreeDoc(doc);

	return true;
}



CStdString cim_parse_xml::getLocalStr(const char *str)
{
	CStdString ts = str;

	ts.ToUpper();

	return (_languageTable[_curLang][ts]);
}


bool cim_parse_xml::languageIs(const char * lang)
{
	if (!lang) return false;

	if (_curLang.Equals(lang)) return true;

	return false;
}
