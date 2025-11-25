// May make this a dll later.
//
#include "stdafx.h"
#include "cgem_cell_config.h"
#include "winsock2.h"


bool nextValidXml(xmlNodePtr& ptr);

bool nextValidXml(xmlNodePtr& ptr)
{
	bool returnStatus = false;
	while (
		(ptr != NULL) && 
		(
			(!xmlStrcmp(ptr->name, (const xmlChar *)"text")) ||
			(!xmlStrcmp(ptr->name, (const xmlChar *)"comment"))
			)
		)
	{ ptr = ptr->next; }

	if (ptr != NULL) returnStatus = true;

	return returnStatus;
}

c_prm_data::c_prm_data(void)
{
		m_deviceID = 0;
		m_netPort = 5011;
		m_msgBufferSize = 120000;
		m_maxSpooledCount = 50;
		m_msgBuffersCount = 10;
		m_T3 = 30;
		m_T5 = 10;
		m_T6 = 10;
		m_T7 = 20;
		m_CA = 30;
		m_devCfg = "";
		m_hostName = "localhost";
		m_hostNameFqn = "localhost";
		m_hostIP = "127.0.0.1";
		m_isLocalHost = true;
}


bool c_prm_data::setHostInfo(const std::string & hostName, const std::string & backupIP, bool &isLocalHost)
{
	bool returnStatus = false;
	WORD wVersionRequested;
	WSADATA wsaData;
	int err;

	wVersionRequested = MAKEWORD(2, 2);
	err = WSAStartup(wVersionRequested, &wsaData);

	LPHOSTENT c_Host = gethostbyname(hostName.c_str());

	if (c_Host) {
		m_hostNameFqn = c_Host->h_name;
		size_t n_pos = m_hostNameFqn.find_first_of(".");
		m_hostName = m_hostNameFqn.substr(0, n_pos);

		in_addr ia;
		memcpy( &ia, c_Host->h_addr_list[0], c_Host->h_length);
		std::string rIP  = inet_ntoa(ia);
		c_Host = gethostbyname("localhost");

		if (m_hostNameFqn == c_Host->h_name) { // Remote and local are the same.
			m_isLocalHost = true;
			m_hostIP = "127.0.0.1";
		}
		else { // Valid remote name, do a netIP lookup
			m_isLocalHost = false;
			m_hostIP = rIP;
		}

		returnStatus = true;
	}
	else { // Get host from IP address.
		unsigned long nAddr = inet_addr(backupIP.c_str());
		c_Host = gethostbyaddr((char*)&nAddr, sizeof(nAddr), AF_INET);
		if (c_Host) {
			if (strcmp("localhost", c_Host->h_name) == 0) { // Get the address again to get full name.
				m_isLocalHost = true;
				m_hostIP = "127.0.0.1";
				c_Host = gethostbyname("localhost");
			}
			else {
				m_isLocalHost = false;
				m_hostIP = backupIP;
			}

			m_hostNameFqn = c_Host->h_name;
			size_t n_pos = m_hostNameFqn.find_first_of(".");
			m_hostName = m_hostNameFqn.substr(0, n_pos);
		}
	}

	WSACleanup();


	isLocalHost = m_isLocalHost;
	return returnStatus;
}

bool c_prm_data::scan_xml(xmlNodePtr prmData)
{
	if (prmData == NULL) return false;
    xmlNodePtr prm = prmData->xmlChildrenNode;

	// Skip comment and text fields in the xml file.
	if (!nextValidXml(prm)) return false;

	std::string scanData;
	if ((!xmlStrcmp(prm->name, (const xmlChar *)"prm"))) {
	//expecting attributes of prm
		scanData =(char *)xmlGetProp(prm, (const xmlChar *)"DeviceID");
		m_deviceID = atoi(scanData.c_str());

		scanData =(char *)xmlGetProp(prm, (const xmlChar *)"NetPort");
		m_netPort = atoi(scanData.c_str());

		scanData =(char *)xmlGetProp(prm, (const xmlChar *)"MsgBufferSize");
		m_msgBufferSize = atoi(scanData.c_str());

		scanData =(char *)xmlGetProp(prm, (const xmlChar *)"MaxSpooledCount");
		m_maxSpooledCount = atoi(scanData.c_str());

		scanData =(char *)xmlGetProp(prm, (const xmlChar *)"MsgBuffersCount");
		m_msgBuffersCount = atoi(scanData.c_str());

		scanData =(char *)xmlGetProp(prm, (const xmlChar *)"T3");
		m_T3 = atoi(scanData.c_str());

		scanData =(char *)xmlGetProp(prm, (const xmlChar *)"T7");
		m_T7 = atoi(scanData.c_str());

		m_devCfg =(char *)xmlGetProp(prm, (const xmlChar *)"DevCFG");
	}
	else return false;

	return true;
}
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////

bool c_ec_param::scan_xml(xmlNodePtr& ecParamData)
{
	if (ecParamData == NULL) return false;
    xmlNodePtr ec = ecParamData;
	name(std::string((char *)xmlGetProp(ec, (const xmlChar *)"Name")));

	ec = ec->xmlChildrenNode;

	if (!nextValidXml(ec)) return false;

	std::string scanData;
	if ((!xmlStrcmp(ec->name, (const xmlChar *)"ECParam"))) {
		//expecting attributes of EC
		scanData =(char *)xmlGetProp(ec, (const xmlChar *)"Id");
		ID(atoi(scanData.c_str()));

		refName(std::string((char *)xmlGetProp(ec, (const xmlChar *)"RefName")));

		scanData =(char *)xmlGetProp(ec, (const xmlChar *)"AccessType");
		if (_stricmp("public", scanData.c_str()) == 0) isPublicAccess(true);
		else isPublicAccess(false);

		scanData =(char *)xmlGetProp(ec, (const xmlChar *)"BuiltType");
		if (_stricmp("built-in", scanData.c_str()) == 0) isBuiltIn(true);
		else isBuiltIn(false);

		dataType(std::string((char *)xmlGetProp(ec, (const xmlChar *)"DataType")));

		value(std::string((char *)xmlGetProp(ec, (const xmlChar *)"Value")));

		count(std::string((char *)xmlGetProp(ec, (const xmlChar *)"Count")));

  		defValue(std::string((char *)xmlGetProp(ec, (const xmlChar *)"DefValue")));

  		units(std::string((char *)xmlGetProp(ec, (const xmlChar *)"Units")));

  		minValue(std::string((char *)xmlGetProp(ec, (const xmlChar *)"MinValue")));

  		maxValue(std::string((char *)xmlGetProp(ec, (const xmlChar *)"MaxValue")));

  		scanData = (char *)xmlGetProp(ec, (const xmlChar *)"EquipNotify");
		if (_stricmp("yes", scanData.c_str()) == 0) equipNotify(true);
		else equipNotify(false);
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
bool c_sv_param::scan_xml(xmlNodePtr& svParamData)
{

	if (svParamData == NULL) return false;
    xmlNodePtr sv = svParamData;
	name(std::string((char *)xmlGetProp(sv, (const xmlChar *)"Name")));

	sv = sv->xmlChildrenNode;

	if (!nextValidXml(sv)) return false;

	std::string scanData;
	if ((!xmlStrcmp(sv->name, (const xmlChar *)"SVParam"))) {
		//expecting attributes of EC
		scanData =(char *)xmlGetProp(sv, (const xmlChar *)"Id");
		ID(atoi(scanData.c_str()));

		refName(std::string((char *)xmlGetProp(sv, (const xmlChar *)"RefName")));

		scanData =(char *)xmlGetProp(sv, (const xmlChar *)"AccessType");
		if (_stricmp("public", scanData.c_str()) == 0) isPublicAccess(true);
		else isPublicAccess(false);

		scanData =(char *)xmlGetProp(sv, (const xmlChar *)"BuiltType");
		if (_stricmp("built-in", scanData.c_str()) == 0) isBuiltIn(true);
		else isBuiltIn(false);

		dataType(std::string((char *)xmlGetProp(sv, (const xmlChar *)"DataType")));

		value(std::string((char *)xmlGetProp(sv, (const xmlChar *)"Value")));

		count(std::string((char *)xmlGetProp(sv, (const xmlChar *)"Count")));

  		units(std::string((char *)xmlGetProp(sv, (const xmlChar *)"Units")));

  		minValue(std::string((char *)xmlGetProp(sv, (const xmlChar *)"LimitsMin")));

  		maxValue(std::string((char *)xmlGetProp(sv, (const xmlChar *)"LimitsMax")));

		ceLimits(std::string((char *)xmlGetProp(sv, (const xmlChar *)"CELimits")));

	}

	return true;
}

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
bool c_dv_param::scan_xml(xmlNodePtr& dvParamData)
{
	if (dvParamData == NULL) return false;
    xmlNodePtr dv = dvParamData;
	name(std::string((char *)xmlGetProp(dv, (const xmlChar *)"Name")));

	dv = dv->xmlChildrenNode;

	if (!nextValidXml(dv)) return false;

	std::string scanData;
	if ((!xmlStrcmp(dv->name, (const xmlChar *)"DVParam"))) {
		//expecting attributes of EC
		scanData =(char *)xmlGetProp(dv, (const xmlChar *)"Id");
		ID(atoi(scanData.c_str()));

		refName(std::string((char *)xmlGetProp(dv, (const xmlChar *)"RefName")));

		scanData =(char *)xmlGetProp(dv, (const xmlChar *)"AccessType");
		if (_stricmp("public", scanData.c_str()) == 0) isPublicAccess(true);
		else isPublicAccess(false);

		scanData =(char *)xmlGetProp(dv, (const xmlChar *)"BuiltType");
		if (_stricmp("built-in", scanData.c_str()) == 0) isBuiltIn(true);
		else isBuiltIn(false);

		dataType(std::string((char *)xmlGetProp(dv, (const xmlChar *)"DataType")));

		value(std::string((char *)xmlGetProp(dv, (const xmlChar *)"Value")));

		count(std::string((char *)xmlGetProp(dv, (const xmlChar *)"Count")));

  		units(std::string((char *)xmlGetProp(dv, (const xmlChar *)"Units")));
	}

	return true;
}

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
bool c_ce_param::scan_xml(xmlNodePtr& ceParamData)
{

	if (ceParamData == NULL) return false;
    xmlNodePtr ce = ceParamData;
	name(std::string((char *)xmlGetProp(ce, (const xmlChar *)"Name")));

	ce = ce->xmlChildrenNode;

	if (!nextValidXml(ce)) return false;

	std::string scanData;
	if ((!xmlStrcmp(ce->name, (const xmlChar *)"CEParam"))) {
		//expecting attributes of EC
		scanData =(char *)xmlGetProp(ce, (const xmlChar *)"Id");
		ID(atoi(scanData.c_str()));

		scanData =(char *)xmlGetProp(ce, (const xmlChar *)"BuiltType");
		if (_stricmp("built-in", scanData.c_str()) == 0) isBuiltIn(true);
		else isBuiltIn(false);

	}

	return true;
}

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
bool c_al_param::scan_xml(xmlNodePtr& alParamData)
{
	if (alParamData == NULL) return false;
    xmlNodePtr al = alParamData;
	name(std::string((char *)xmlGetProp(al, (const xmlChar *)"Name")));

	al = al->xmlChildrenNode;

	if (!nextValidXml(al)) return false;

	std::string scanData;
	if ((!xmlStrcmp(al->name, (const xmlChar *)"ALParam"))) {
		//expecting attributes of EC
		scanData =(char *)xmlGetProp(al, (const xmlChar *)"Id");
		ID(atoi(scanData.c_str()));

		scanData =(char *)xmlGetProp(al, (const xmlChar *)"BuiltType");
		if (_stricmp("built-in", scanData.c_str()) == 0) isBuiltIn(true);
		else isBuiltIn(false);

  		alcd(std::string((char *)xmlGetProp(al, (const xmlChar *)"ALCD")));

  		altx(std::string((char *)xmlGetProp(al, (const xmlChar *)"ALTX")));

  		ceon(std::string((char *)xmlGetProp(al, (const xmlChar *)"CEON")));

  		ceoff(std::string((char *)xmlGetProp(al, (const xmlChar *)"CEOFF")));

	}

	return true;
}

//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////


c_cell_config::c_cell_config(void)
{
	m_ec_nameAccess.clear();
	m_ec_idAccess.clear();

	m_sv_nameAccess.clear();
	m_sv_idAccess.clear();

	m_dv_nameAccess.clear();
	m_dv_idAccess.clear();

	m_ce_nameAccess.clear();
	m_ce_idAccess.clear();

	m_al_nameAccess.clear();
	m_al_idAccess.clear();

	m_dv_dutTest_nameAccess.clear();
	m_dv_dutTest_idAccess.clear();

	m_vid2type.clear();



	m_procState = (unsigned int) -1;
	m_ps_update = false;
	m_ctrlState = (unsigned int) -1;
	m_cs_update = false;
	m_curPP = "";
	m_cpp_update = false;
	m_unknownVidRef = std::string("Unknown VID reference");
	m_noEquipFound = std::string("");



	return;
}

c_cell_config::~c_cell_config(void)
{
	if (m_ec_nameAccess.size() > 0) {
		Str2EcParam::iterator iter;
		for (iter = m_ec_nameAccess.begin(); iter != m_ec_nameAccess.end(); iter++) {
			delete (iter->second);
			iter->second = NULL;
		}
		Int2EcParam::iterator iterID;
		for (iterID = m_ec_idAccess.begin(); iterID != m_ec_idAccess.end(); iterID++) {
			iter->second = NULL;
		}
		m_ec_nameAccess.clear();
		m_ec_idAccess.clear();
	}

	if (m_sv_nameAccess.size() > 0) {
		Str2SvParam::iterator iter;
		for (iter = m_sv_nameAccess.begin(); iter != m_sv_nameAccess.end(); iter++) {
			delete (iter->second);
			iter->second = NULL;
		}
		Int2SvParam::iterator iterID;
		for (iterID = m_sv_idAccess.begin(); iterID != m_sv_idAccess.end(); iterID++) {
			iter->second = NULL;
		}
		m_sv_nameAccess.clear();
		m_sv_idAccess.clear();
	}

	if (m_dv_nameAccess.size() > 0) {
		Str2DvParam::iterator iter;
		for (iter = m_dv_nameAccess.begin(); iter != m_dv_nameAccess.end(); iter++) {
			delete (iter->second);
			iter->second = NULL;
		}
		Int2DvParam::iterator iterID;
		for (iterID = m_dv_idAccess.begin(); iterID != m_dv_idAccess.end(); iterID++) {
			iter->second = NULL;
		}
		m_dv_nameAccess.clear();
		m_dv_idAccess.clear();
	}

	if (m_ce_nameAccess.size() > 0) {
		Str2CeParam::iterator iter;
		for (iter = m_ce_nameAccess.begin(); iter != m_ce_nameAccess.end(); iter++) {
			delete (iter->second);
			iter->second = NULL;
		}
		Int2CeParam::iterator iterID;
		for (iterID = m_ce_idAccess.begin(); iterID != m_ce_idAccess.end(); iterID++) {
			iter->second = NULL;
		}
		m_ce_nameAccess.clear();
		m_ce_idAccess.clear();
	}

	if (m_al_nameAccess.size() > 0) {
		Str2AlParam::iterator iter;
		for (iter = m_al_nameAccess.begin(); iter != m_al_nameAccess.end(); iter++) {
			delete (iter->second);
			iter->second = NULL;
		}
		Int2AlParam::iterator iterID;
		for (iterID = m_al_idAccess.begin(); iterID != m_al_idAccess.end(); iterID++) {
			iter->second = NULL;
		}
		m_al_nameAccess.clear();
		m_al_idAccess.clear();
	}

	if (m_al_nameAccess.size() > 0) {
		Str2EcParam::iterator iter;
		for (iter = m_ec_requestVars_nameAccess.begin(); iter != m_ec_requestVars_nameAccess.end(); iter++) {
			iter->second = NULL;
		}
		Int2EcParam::iterator iterID;
		for (iterID = m_ec_requestVars_idAccess.begin(); iterID != m_ec_requestVars_idAccess.end(); iterID++) {
			iter->second = NULL;
	}

	    m_ec_requestVars_nameAccess.clear();
	    m_ec_requestVars_idAccess.clear();
	}


}

bool c_cell_config::scan(const std::string & docHeader, const std::string & cFile)
{
	LIBXML_TEST_VERSION
	
	xmlDocPtr doc;
	xmlNodePtr cur;
	
	
	xmlLineNumbersDefault(1);
	doc = xmlParseFile(cFile.c_str());
	if (doc == NULL ) 
	{
		// Will parse here.
		m_Error = -1;
		return false;
	}
	
	xmlValidCtxt cvp;
	
	cvp.userData = (void *) NULL;
	cvp.error    = (xmlValidityErrorFunc) NULL;
	cvp.warning  = (xmlValidityWarningFunc) NULL;
	if (!xmlValidateDocument(&cvp, doc)) {
		m_Error = -2;
		xmlFreeDoc(doc);
		return false;
	}

	if ((cur = xmlDocGetRootElement(doc)) == NULL) {
		m_Error = -3;
		xmlFreeDoc(doc);
		return false;
	}

	if (xmlStrcmp(cur->name, (const xmlChar *) docHeader.c_str())) 	{
		m_Error = -4;
		xmlFreeDoc(doc);
	}
	
//	GemVarStrData data;

	cur = cur->xmlChildrenNode;

	std::string nameStr, idValStr;

	while (nextValidXml(cur)) 
	{
		if ((!xmlStrcmp(cur->name, (const xmlChar *)"DEVICE"))) {
			scan_xml(cur);
		}
		else if ((!xmlStrcmp(cur->name, (const xmlChar *)"EC"))) {
			c_ec_param *ec = new c_ec_param();
			if (ec->scan_xml(cur)) {
				m_ec_nameAccess[(ec->name())] = ec;
				m_ec_idAccess[(ec->ID())] = ec;
				m_vid2type[(ec->ID())] = EC_VID_TYPE;
			}
			else delete ec;
		}
		else if ((!xmlStrcmp(cur->name, (const xmlChar *)"SV"))) {
			c_sv_param *sv = new c_sv_param();
			if (sv->scan_xml(cur)) {
				m_sv_nameAccess[(sv->name())] = sv;
				m_sv_idAccess[(sv->ID())] = sv;
				m_vid2type[(sv->ID())] = SV_VID_TYPE;
			}
			else delete sv;
		}
		else if ((!xmlStrcmp(cur->name, (const xmlChar *)"DV"))) {
			c_dv_param *dv = new c_dv_param();
			if (dv->scan_xml(cur)) {
				m_dv_nameAccess[(dv->name())] = dv;
				m_dv_idAccess[(dv->ID())] = dv;
				m_vid2type[(dv->ID())] = DV_VID_TYPE;
			}
			else delete dv;
		}
		else if ((!xmlStrcmp(cur->name, (const xmlChar *)"CE"))) {
			c_ce_param *ce = new c_ce_param();
			if (ce->scan_xml(cur)) {
				m_ce_nameAccess[(ce->name())] = ce;
				m_ce_idAccess[(ce->ID())] = ce;
			}
			else delete ce;
		}
		else if ((!xmlStrcmp(cur->name, (const xmlChar *)"AL"))) {
			c_al_param *al = new c_al_param();
			if (al->scan_xml(cur)) {
				m_al_nameAccess[(al->name())] = al;
				m_al_idAccess[(al->ID())] = al;
			}
			else delete al;
		}
		cur = cur->next;
	}

	xmlFreeDoc(doc);

	// Now that we have all the data, rework the SV and AL lists to point any classes to the CE data.

	Str2SvParam::iterator SV_iter;
	Str2AlParam::iterator AL_iter;
	Str2CeParam::iterator CE_find;

	for (SV_iter = m_sv_nameAccess.begin(); SV_iter != m_sv_nameAccess.end(); SV_iter++) {
		std::string ceL = SV_iter->second->ceLimits();
		if (ceL.length() > 0) {
			if ((CE_find = m_ce_nameAccess.find(ceL)) != m_ce_nameAccess.end()) {
				SV_iter->second->ceLimits(CE_find->second);
			}
		}
	}

	for (AL_iter = m_al_nameAccess.begin(); AL_iter != m_al_nameAccess.end(); AL_iter++) {
		std::string ceL = AL_iter->second->ceon();
		if (ceL.length() > 0) {
			if ((CE_find = m_ce_nameAccess.find(ceL)) != m_ce_nameAccess.end()) {
				AL_iter->second->ceon(CE_find->second);
			}
		}
		ceL = AL_iter->second->ceoff();
		if (ceL.length() > 0) {
			if ((CE_find = m_ce_nameAccess.find(ceL)) != m_ce_nameAccess.end()) {
				AL_iter->second->ceoff(CE_find->second);
			}
		}
	}

	return true;
}


bool c_cell_config::addRequestVar(const std::string & reqVar)
{
	Str2EcParam::iterator iter;

	if ((iter = m_ec_nameAccess.find(reqVar)) == m_ec_nameAccess.end()) return false;


	m_ec_requestVars_nameAccess[reqVar] = iter->second;
	m_ec_requestVars_idAccess[(iter->second->ID())] = iter->second;

	return true;
}

bool c_cell_config::get_equipConst(const std::string & sStr, std::string & fStr)
{
	Str2EcParam::iterator iter = m_ec_requestVars_nameAccess.find(sStr);

	if (iter == m_ec_requestVars_nameAccess.end()) return false;

	fStr = iter->second->value();

	return true;
}


bool c_cell_config::setRequestVarID(unsigned int vid, const std::string & value)
{

	Int2EcParam::iterator iter;

	if ((iter = m_ec_requestVars_idAccess.find(vid)) == m_ec_requestVars_idAccess.end()) return false;

	iter->second->value(value);
	
	return true;
}


const std::string & c_cell_config::getRequestVarIDName(unsigned int vid)
{
	Int2EcParam::iterator iter;

	if ((iter = m_ec_requestVars_idAccess.find(vid)) == m_ec_requestVars_idAccess.end()) return m_unknownVidRef;

	return iter->second->value();
}


const std::string & c_cell_config::get_equipConst(const std::string & sStr)
{
	Str2EcParam::iterator iter = m_ec_requestVars_nameAccess.find(sStr);

	if (iter == m_ec_requestVars_nameAccess.end()) return m_noEquipFound;

	return iter->second->value();
}


unsigned int c_cell_config::getVarType(unsigned int Vid)
{
//	unsigned int vType;

	uInt2uInt::iterator iter;
	if ((iter = m_vid2type.find(Vid)) == m_vid2type.end()) {
		return UNKNOWN_VID_TYPE; // did not find element.
	}
	else return iter->second;


//	if (getMapElement(m_vid2type, Vid, vType)) return vType;
//	return UNKNOWN_VID_TYPE;
}
