#ifndef __CGEM_XMP_PARSER_H_INCLUDED__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#pragma warning (disable : 4786)

#include <map>
#include <vector>
#include <list>

// For reading the config file
#include <libxml/xmlmemory.h>
#include <libxml/parser.h>
#include <libxml/parserInternals.h>



//typedef std::map<CStdString, int>	StrIntMap;
typedef std::map<CString, int>	StrIntMap;
typedef std::map<CString, CString>	StrStrMap;

//typedef std::map<int, CStdString>	IntStrMap;
typedef std::map<int, CString>	IntStrMap;


class parse_xml {
private:
	xmlDocPtr doc;
	xmlNodePtr docRoot;


	StrStrMap _settings;
	bool _haveFile;
	bool _XmlIsOpen;
	int _Error;
	


	bool openXml(const char *xmlFile);
	inline void closeXml(void) { if (_XmlIsOpen) xmlFreeDoc(doc); _XmlIsOpen = false; }

	xmlNodePtr scanForSection(const char *section, const char *sub, const char *subIs);

public:

	parse_xml(void);
	~parse_xml(void) { closeXml(); }
	bool scan(const char * cFile);

	bool verify(const char * f) {if (openXml(f) == false) return false; closeXml(); return true; }

	inline CString get(CString whichSetting) { return _settings[whichSetting]; }
	inline CString set(CString whichSetting, CString value) { _settings[whichSetting] = value; return _settings[whichSetting]; }

	bool lookupProberCode(const char *pCode);
};




#define __CGEM_XMP_PARSER_H_INCLUDED__
#endif // __CGEM_XMP_PARSER_H_INCLUDED__
