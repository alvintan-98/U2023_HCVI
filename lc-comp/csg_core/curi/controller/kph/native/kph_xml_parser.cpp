// May make this a dll later.
//
#include "stdafx.h"
#include "xml_parser_class.h"
#include "kph_xml_parser.h"

// Just declare the functions that this module will callback, should do this a little better.
void ph_init_offset_table(int numSites);
void ph_set_xy_offset(int site, int x, int y);


parse_xml scanData; // Global for this file.

////////////////////////////////////////
////////////////////////////////////////
//
// The external user functions.
//
////////////////////////////////////////
////////////////////////////////////////

bool xml_verify(const char * cFile) 
{
	return scanData.verify(cFile);

}
bool xml_lookupProberCode(const char *pCode) {
	return scanData.lookupProberCode(pCode);
}


////////////////////////////////////////
////////////////////////////////////////
//
// The internal parser class functions.
//
////////////////////////////////////////
////////////////////////////////////////




parse_xml::parse_xml(void)
{
	_haveFile = false;
	_XmlIsOpen = false;
	return;
}


bool parse_xml::openXml(const char * cFile)
{

	if (cFile == NULL) return false;

	if (_XmlIsOpen) {
		if (strcmp(cFile, get("XML_FILE")) == 0) return true;
		closeXml(); // Not the same file, so close previous.
	}

	LIBXML_TEST_VERSION
	
	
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

	if ((docRoot = xmlDocGetRootElement(doc)) == NULL) {
		_Error = -3;
		xmlFreeDoc(doc);
		return false;
	}

	if (xmlStrcmp(docRoot->name, (const xmlChar *) "SITECONF")) 	{
		_Error = -4;
		xmlFreeDoc(doc);
	}
	
	// If we get to here, then it is a valid xml settings file.
	set("XML_FILE", cFile);
	_XmlIsOpen = true;
	_haveFile = true;

	return true;
}


bool parse_xml::scan(const char * cFile)
{
	if (!openXml(cFile)) return false;

	xmlNodePtr cur = docRoot->xmlChildrenNode;

	CString nameStr;

	while (cur != NULL) {
		if ((!xmlStrcmp(cur->name, (const xmlChar *)"Config"))) {

			nameStr = (char *)xmlGetProp(cur, (const xmlChar *)"equipID");
			nameStr = (char *)xmlGetProp(cur, (const xmlChar *)"DefaultEquipment");

			// Get the EquipmentInfo now.
			xmlNodePtr eqInfo = cur->xmlChildrenNode;

			while (eqInfo != NULL) {
				if ((!xmlStrcmp(eqInfo->name, (const xmlChar *)"EquipmentInfo"))) 
				nameStr = (char *)xmlGetProp(eqInfo, (const xmlChar *)"EquipmentName");
				eqInfo = eqInfo->next;
			}
		}
		else if ((!xmlStrcmp(cur->name, (const xmlChar *)"Map"))) {
			//expecting Name attribute
			nameStr = (char *)xmlGetProp(cur, (const xmlChar *)"MapReference");
			nameStr = (char *)xmlGetProp(cur, (const xmlChar *)"EquipRef");
			nameStr = (char *)xmlGetProp(cur, (const xmlChar *)"NumSites");
			nameStr = (char *)xmlGetProp(cur, (const xmlChar *)"FirstSite");
			nameStr = (char *)xmlGetProp(cur, (const xmlChar *)"BoxWidth");
			nameStr = (char *)xmlGetProp(cur, (const xmlChar *)"BoxDepth");
		
			xmlNodePtr boxParam = cur->xmlChildrenNode;
			while (boxParam != NULL)
			{
				if ((!xmlStrcmp(boxParam->name, (const xmlChar *)"BoxParam"))) 
				{
					nameStr = (char *)xmlGetProp(boxParam, (const xmlChar *)"Site");
					nameStr = (char *)xmlGetProp(boxParam, (const xmlChar *)"Xoffset");
					nameStr = (char *)xmlGetProp(boxParam, (const xmlChar *)"Yoffset");

				}
				boxParam = boxParam->next;
			}
		}
	
		cur = cur->next;
	}

	closeXml();

	
	return true;
}

bool parse_xml::lookupProberCode(const char *pCode)
{
	if (!_haveFile) return false;

	openXml((get("XML_FILE")));

	xmlNodePtr cur = scanForSection("Map", "MapReference", pCode);

	if (cur == NULL) { closeXml(); return false; }


	char *cptr;
	cptr = (char *)xmlGetProp(cur, (const xmlChar *)"NumSites");
	if (cptr == NULL) {
		closeXml();
		return false;
	}
	int nSites = atoi(cptr);
	int fSite = 0;


	cptr = (char *)xmlGetProp(cur, (const xmlChar *)"FirstSite");
	if (cptr != NULL) fSite = atoi(cptr);

	ph_init_offset_table(nSites);

	int s, x, y;
	char *sp, *xp, *yp;

	xmlNodePtr boxParam = cur->xmlChildrenNode;
	while (boxParam != NULL) {
		if ((!xmlStrcmp(boxParam->name, (const xmlChar *)"BoxParam"))) 
			{
				sp = (char *)xmlGetProp(boxParam, (const xmlChar *)"Site");
				if (sp) s = atoi(sp);
				else { closeXml(); return false; }
				xp = (char *)xmlGetProp(boxParam, (const xmlChar *)"Xoffset");
				if (xp) x = atoi(xp);
				else { closeXml(); return false; }
				yp = (char *)xmlGetProp(boxParam, (const xmlChar *)"Yoffset");
				if (yp) y = atoi(yp);
				else { closeXml(); return false; }

				ph_set_xy_offset(s-fSite, x, y);
			}
		boxParam = boxParam->next;
	}

	closeXml();

	return true;
}


xmlNodePtr parse_xml::scanForSection(const char *section, const char *sub, const char *subIs)
{
	if (!_XmlIsOpen) return NULL;
	if (!section || !sub || !subIs) return NULL;

	xmlNodePtr cur = docRoot->xmlChildrenNode;


	while (cur != NULL) {
		if ((!xmlStrcmp(cur->name, (const xmlChar *)section))) {
			if(strcmp(subIs, (const char *)xmlGetProp(cur, (const xmlChar *)sub)) == 0) {
				return cur;
			}
		}
		cur = cur->next;
	}
	return NULL;
}
