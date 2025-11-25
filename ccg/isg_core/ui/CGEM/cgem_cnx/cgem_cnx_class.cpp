// cgem_cnx.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
#include <direct.h>
#include "cgem_cnx_class.h"
#include "winsock2.h"
#include <sstream>
#include <algorithm>
#include <cctype>


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool _INI_SECT_SCAN_S_(const std::string & ini, const std::string &sect, const std::string &scan, std::string &val, bool termSC = true);
bool _INI_SECT_SCAN_I_(const std::string & ini, const std::string &sect, const std::string &scan, int &val);
int addAllSections(Int2Str &sectionStorage, char * sectionList, int maxLen);


////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////

bool _INI_SECT_SCAN_I_(const std::string & ini, const std::string &sect, const std::string &scan, int &val) 
{
	val = GetPrivateProfileInt(sect.c_str(), scan.c_str(), val, ini.c_str()); 
	return true;
} 

////////////////////////////////////////////////////////////////////////

bool _INI_SECT_SCAN_S_(const std::string & ini, const std::string &sect, const std::string &scan, std::string &val, bool termSC) 
{

		char str[1024]; 
		DWORD dLen = GetPrivateProfileString(sect.c_str(), scan.c_str(), "", str, 1024, ini.c_str());
		if (dLen < 1) {
			val = std::string("");
			return false;
		}

		if (termSC) {
			char *p = strchr(str, ';');
			if (p) *p = '\0';
		}

		// Do the white space trim now.

		int len = strlen(str);
		char *p = str;
		len--;
		p += len;
		while ((len > 0) && ((*p == ' ') || (*p == '\t'))) { p--; len--; }
		p++; *p = '\0'; // Re-terminate.
		// Now go the other direction
		p = str;
		while ((*p != '\0') && ((*p == ' ') || (*p == '\t'))) p++;

		val = std::string(p);
		return true;
} 


////////////////////////////////////////////////////////////////////////
cgemDevInfo::cgemDevInfo(simpleMutex& simMut, const std::string & iniFile, const std::string & section, const std::string & xmlFile, uInt2uInt &masterMap, dispatchFunction& masterDispatch) 
		: m_cnxMutex(simMut), m_masterMap(masterMap), m_masterDispatch(masterDispatch)
{
	m_usingMasterMap = true;
	m_usingMasterDispatch = true;
	m_emptyStr = std::string("");
	m_emptyStrPairVec.clear();
	m_localMap.clear();
	m_unknownProcStateStr = "Unknown Process State";
	m_procStateLookup.clear();


	sectionName(section);

	std::string scanData;
	std::string strConfigFileName;
	if (xmlFile.size() == 0) {
		_INI_SECT_SCAN_S_(iniFile, section, "xmlConfigFile", scanData);
		if (scanData.length() < 1) { // Rescan for tester
			_INI_SECT_SCAN_S_(iniFile, section, "CELL", scanData);
			std::string baseCgemDir = "c:\\cgem\\"; // hard coded for the moment, will correct later.
			if      (_strnicmp("ASL", scanData.c_str(), 3) == 0) strConfigFileName = baseCgemDir + std::string("config\\gemasl.xml");
			else if (_strnicmp("KAL", scanData.c_str(), 3) == 0) strConfigFileName = baseCgemDir + std::string("config\\gemkalos.xml");
			else if (_strnicmp("SAP", scanData.c_str(), 3) == 0) strConfigFileName = baseCgemDir + std::string("config\\gemsapphire.xml");
			else if (_strnicmp("DIA", scanData.c_str(), 3) == 0) strConfigFileName = baseCgemDir + std::string("config\\gemdiamond.xml");
			else strConfigFileName = baseCgemDir + std::string("config\\gemUnknown.xml");
		}
		else strConfigFileName = scanData;



//		DWORD dwLen = GetEnvironmentVariable(_T("CGEM_HOME"), cHome, _MAX_FNAME);
//		if (dwLen == 0) strConfigFileName = "C:\\cgem";
//		else strConfigFileName = cHome;
		//	strConfigFileName += "\\config\\dev000\\gemcfg.xml";
		// REAL QUICK HACK to get correct xml file. Fix this to better structure.
//		strConfigFileName += "\\bin\\ecfg\\kalos2\\gemkalos2.xml";
	}
	else strConfigFileName = xmlFile;

	scan(std::string("GEMCONF"), strConfigFileName);

	// Now that the basic xml file is scanned, update with overrides in the ini file.

	// First set the cell info.
	_INI_SECT_SCAN_S_(iniFile, section, "netaddr", scanData);

	setHost(section, scanData);

	int tempVal = netPort(); // Get default from xml first.
	_INI_SECT_SCAN_I_(iniFile, section, "Port", tempVal);
	netPort(tempVal);

	tempVal = T3();
	_INI_SECT_SCAN_I_(iniFile, section, "T3", tempVal);
	T3(tempVal);

	tempVal = T5();
	_INI_SECT_SCAN_I_(iniFile, section, "T5", tempVal);
	T5(tempVal);

	tempVal = T6();
	_INI_SECT_SCAN_I_(iniFile, section, "T6", tempVal);
	T6(tempVal);

	tempVal = T7();
	_INI_SECT_SCAN_I_(iniFile, section, "T7", tempVal);
	T7(tempVal);

	tempVal = CA();
	_INI_SECT_SCAN_I_(iniFile, section, "CA", tempVal);
	CA(tempVal);


	std::string reqVars;
	_INI_SECT_SCAN_S_(iniFile, section, "RequestedVarNames", reqVars);
	if (reqVars.length() > 0) {
		char *searchStr = new char [reqVars.length() + 2];
		char *ptr;
		char toks[] = ",:";
		strcpy(searchStr, reqVars.c_str());
		ptr = strtok(searchStr, toks);
		while (ptr) {
			addRequestVar(ptr);
			ptr = strtok(NULL, toks);
		};
		// Check the last part.
		delete searchStr;
	}

	// Build the process state table from "GemProcessStateDesc"

	unsigned int vid;
	if (svVid("GemProcessStateDesc", vid)) {
		std::string knownStates = svValue(vid);
		std::istringstream l_is(knownStates);
		char buffer[256];
		unsigned int val;
		while (!l_is.eof()) {
			l_is.getline(buffer, 256, ':');
			if (!l_is.eof()) {
				if (sscanf(buffer, "%d", &val) == 1) {
					buffer[0] = '\0';
					l_is.getline(buffer, 256, ',');
					if (strlen(buffer) > 0) {
						m_procStateLookup[val] = buffer;
					}
				}
			}
		}
	}


	// activate the equipment now, so call backs are available.


}

////////////////////////////////////////////////////////////////////////

cgemDevInfo::~cgemDevInfo(void)
{
	m_localMap.clear();
}
////////////////////////////////////////////////////////////////////////
bool cgemDevInfo::OnUpdateInfo(void)
{
	if (!isActive()) return false;

	updateCtrlState(); // This should be first to indicate Remote/Local changes.
	updateProcState();
	updateCurrentPP();

	return true;
}
////////////////////////////////////////////////////////////////////////


bool cgemDevInfo::requestEquipConsts(StrVector & eC)
{
  // Convert the string vals to vids.
#ifdef _DEBUG_THIS_IN_GEM_SESSION_
  VARID v;
  VECTOR_VID vVec;
  int nVec = 0;

  StrVector::iterator iter;
  std::string s;

  _equipConstNames.clear();

  for (iter = eC.begin(); iter != eC.end(); iter++) {
	  s = *iter;
	  if ((v = _configXml.ecVid((s.ToLower()))) > 0) {
		  _equipConstNames.push_back(*iter);
	      _equipConstVal[*iter] = *iter;
		  vVec.push_back(v);
		  nVec++;
	  }
	}

  return pHost->requestEquipConsts(nVec, vVec);
#else
  return true;
#endif
}



////////////////////////////////////////////////////////////////////////

bool cgem_release_cxn_wParam(cnx_wParam **wP)
{
	if (!wP) return false;
// Need function method check here.

	if (*wP) delete *wP;

	return true;
}

////////////////////////////////////////////////////////////////////////

bool cgemDevInfo::getDispatchValue(unsigned int lookup, unsigned int& dispatch)
{
	uInt2uInt::iterator uiIter;
	if (m_usingMasterMap) {
		if ((uiIter = m_masterMap.find(lookup)) == m_masterMap.end()) return false;
	}
	else {
		if ((uiIter = m_localMap.find(lookup)) == m_localMap.end()) return false;
	}

	dispatch = uiIter->second;

	return true;
}

////////////////////////////////////////////////////////////////////////

bool cgemDevInfo::dispatchToController(unsigned int msg, WPARAM wParam, LPARAM lp)
{
	m_cnxMutex.access();
	bool bRet = false;
	try {
		if (m_usingMasterDispatch) bRet = m_masterDispatch._f_(msg, wParam, lp, m_masterDispatch.vParam);
		else                       bRet = m_localDispatch._f_(msg, wParam, lp, m_localDispatch.vParam);
	} catch (...) {}

	m_cnxMutex.release();
	return bRet;
}
////////////////////////////////////////////////////////////////////////
const std::string& cgemDevInfo::getProcString(unsigned int lookup)
{
	std::map<unsigned int, std::string>::iterator iter = m_procStateLookup.find(lookup);

	if (iter == m_procStateLookup.end()) return m_unknownProcStateStr;
	return iter->second;
}

bool cgemDevInfo::updateProcState(void)
{

	if (!processProcStateUpdate()) return false;

	unsigned int dispatch = 0;

	if (!getDispatchValue(CGEM_UPDATE_PROC_STATE, dispatch)) return false;

	unsigned int pState = procState();

	// Get the string to identify the process state.
	std::string pStateStr;

	ceStr((pState + 15), pStateStr);
	pStateStr = getProcString(pState);
	std::string logData = std::string("                             Updating ProcState to (");
	char buffer[256];
	logData += std::string(_itoa(pState, buffer, 10));
	logData += std::string(") ") + pStateStr;

	AddToLog(logData);

	cnx_wParam *_wP;
	if (!(_wP = new cnx_wParam(sectionName(), pStateStr, false, m_emptyStrPairVec) )) return false;

	_wP->gemVal(pState);
	bool bRet = dispatchToController(dispatch, (WPARAM)(&_wP), (LPARAM)(CGEM_UPDATE_PROC_STATE));

	delete _wP; // Function competed, if it did not then it is upto the user to release the cnx_wParam.

	return bRet;
}
///////////////////////////////////////////////////////////////////////////////////////

bool cgemDevInfo::requestProcState(void)
{
	unsigned int dispatch = 0;
	if (!getDispatchValue(CGEM_UPDATE_PROC_STATE, dispatch)) return false;

	unsigned int pState = procState();

	// Get the string to identify the process state.
	std::string pStateStr;

	pStateStr = getProcString(pState);


	cnx_wParam *_wP;
	if (!(_wP = new cnx_wParam(sectionName(), pStateStr, false, m_emptyStrPairVec) )) return false;
	_wP->gemVal(pState);

	bool bRet = dispatchToController(dispatch, (WPARAM)(&_wP), (LPARAM)(CGEM_UPDATE_PROC_STATE));

	delete _wP; // Function competed, if it did not then it is upto the user to release the cnx_wParam.

	return bRet;
}

///////////////////////////////////////////////////////////////////////////////////////

bool cgemDevInfo::updateCtrlState(void)
{

	if (!processCtrlStateUpdate()) return false;

	unsigned int dispatch = 0;
	if (!getDispatchValue(CGEM_UPDATE_CTRL_STATE, dispatch)) return false;

	unsigned int cState = ctrlState();

	// Get the string to identify the control state.
	std::string cStateStr;

	if (!ceStr((cState-1), cStateStr)) return false;

	bool b = (_stricmp("GemControlStateRemote", cStateStr.c_str()) == 0); 

	std::string logData = std::string("Updating CtrlState to (");
	char buffer[256];
	logData += std::string(_itoa(cState, buffer, 10));
	logData += std::string(") ") + cStateStr;

	
	AddToLog(logData);

	// Send message if it exists.
	cnx_wParam *_wP;
	if (!(_wP = new cnx_wParam(sectionName(), cStateStr, b, m_emptyStrPairVec) )) return false;
	_wP->gemVal(cState);
	bool bRet = dispatchToController(dispatch, (WPARAM)(&_wP), (LPARAM)(CGEM_UPDATE_CTRL_STATE));

	delete _wP; // Function competed, if it did not then it is upto the user to release the cnx_wParam.
	return bRet;
}

////////////////////////////////////////////////////////////////////////

bool cgemDevInfo::updateCurrentPP(void)
{
	if (!processCurPPUpdate()) return false;

	unsigned int dispatch = 0;
	if (!getDispatchValue(CGEM_UPDATE_CUR_PP_DATA, dispatch)) return false;


	// Send message if it exists.
	cnx_wParam *_wP;
	if (!(_wP = new cnx_wParam(sectionName(), curPP(), false, m_emptyStrPairVec) )) return false;

	bool bRet = dispatchToController(dispatch, (WPARAM)(&_wP), (LPARAM)(CGEM_UPDATE_CUR_PP_DATA));

	delete _wP; // Function competed, if it did not then it is upto the user to release the cnx_wParam.
	return true;
}

////////////////////////////////////////////////////////////////////////

bool cgemDevInfo::OnNotifyProductUpdate(bool success)
{
	if (!isActive()) return false;

	unsigned int dispatch = 0;
	if (!getDispatchValue(CGEM_PRODUCT_DOWNLOAD_STATUS, dispatch)) return false;

	cnx_wParam *_wP;
	if (!(_wP = new cnx_wParam(sectionName(), m_emptyStr, success, m_emptyStrPairVec) )) return false;

	bool bRet = dispatchToController(dispatch, (WPARAM)(&_wP), (LPARAM)(CGEM_PRODUCT_DOWNLOAD_STATUS));
	delete _wP; // Function competed, if it did not then it is upto the user to release the cnx_wParam.

	return bRet;
}

////////////////////////////////////////////////////////////////////////

bool cgemDevInfo::EventReportUpdate(const std::string& evt, const StrPairVector& reportData)
{
	unsigned int dispatch = 0;
	if (!getDispatchValue(CGEM_REPORT_UPDATE, dispatch)) return false;

	cnx_wParam *_wP;
	if (!(_wP = new cnx_wParam(sectionName(), evt, false, reportData) )) return false;

	bool bRet = dispatchToController(dispatch, (WPARAM)(&_wP), (LPARAM)(CGEM_REPORT_UPDATE));

	delete _wP; // Function competed, if it did not then it is upto the user to release the cnx_wParam.
	return bRet;
}

////////////////////////////////////////////////////////////////////////

bool cgemDevInfo::NotifyEquipConstantInfo(void)
{
	unsigned int dispatch = 0;
	if (!getDispatchValue(CGEM_EQUIPMENT_CONSTANT_UPDATE, dispatch)) return false;

	StrPairVector equipConsts;
	equipConsts.clear();

	std::string evt("GemECChanged");

	const Str2EcParam & ecp = getRequestVarNames();
	Str2EcParam::const_iterator ecIter;

	for (ecIter = ecp.begin(); ecIter != ecp.end(); ecIter++) {
		equipConsts.push_back(StrPair(ecIter->first, ecIter->second->value()));
	}

	if (equipConsts.size() < 1) return false;

	cnx_wParam *_wP;
	if (!(_wP = new cnx_wParam(sectionName(), evt, false, equipConsts) )) return false;

	bool bRet = dispatchToController(dispatch, (WPARAM)(&_wP), (LPARAM)(CGEM_EQUIPMENT_CONSTANT_UPDATE));

	delete _wP; // Function competed, if it did not then it is upto the user to release the cnx_wParam.
	return bRet;
}


////////////////////////////////////////////////////////////////////////


bool cgemDevInfo::declare_message_map(uInt2uInt &newMap)
{
	m_usingMasterMap = false;

	m_localMap.clear();
	m_localMap = newMap;

	return true;
}

////////////////////////////////////////////////////////////////////////

bool cgemDevInfo::activate(bool a)
{
	bool returnStatus = false;
	if (a) {
		returnStatus = makeConnection(this);
	}
	else returnStatus = breakConnection();

	return returnStatus;
}

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////


////////////////////////////////////////////////////////////////////////

cgemInterfaceInfo::cgemInterfaceInfo(void) : m_noOpStr("")
{
    m_masterMap.clear();
	ggs.clear();

	char Buf[4096];
	if (_getcwd(Buf, 4095)) {
		char *p = strrchr(Buf, '\\');
		*p = '\0';
	}
	else strcpy(Buf, "C:\\CGem");
	m_cgem_cnx_home = Buf;
}

////////////////////////////////////////////////////////////////////////

cgemInterfaceInfo::~cgemInterfaceInfo(void)
{
	cleanupAll();
}

////////////////////////////////////////////////////////////////////////

bool cgemInterfaceInfo::cleanupAll(void)
{
	Str2cgemDevInfo::iterator iter;
	for (iter = ggs.begin(); iter != ggs.end(); iter++) {
		cgemDevInfo *ptr = iter->second;
		try { // We put this in a try loop in case the node was previously deleted 
			  // due to <hostname> and <hostname>:<deviceID> pointing to the same node.
			delete ptr;
		}
		catch (...) {} // Was already deleted, so ignore.
		iter->second = NULL;
	}

	ggs.clear();

	return true;
}

////////////////////////////////////////////////////////////////////////

int cgemInterfaceInfo::scanIniFile(const std::string & iniFile, const std::string &  attachTo, const std::string & xmlFile, CGEM_ATTACH_FUNC p_attach_func, void *pParam, simpleMutex& simMut)
{
	int sizek = 16*1024;
	char* sections = new char[sizek];

	int l = GetPrivateProfileSectionNames(sections, sizek - 1, iniFile.c_str());
	
	Int2Str sectionList;

	int nSec = addAllSections(sectionList, sections, l);

	delete sections; // Finished with that char * so return to stack.

	ggs.clear();
	unsigned int i = 0;
	for (i = 0; i < sectionList.size(); i++) {
//		size_t n_pos = sectionList[i].find_first_of(".");
//		std::string curSection = sectionList[i].substr(0, n_pos);
//		curSection.ToLower();
		cgemDevInfo *sectionDevInfo = new cgemDevInfo(simMut, iniFile, sectionList[i].c_str(), xmlFile, m_masterMap, m_masterDispatch);
		if (sectionDevInfo != NULL) {

			// Add support for multiple devices:
			std::string devID = sectionDevInfo->sectionName();
			// First check if this is the first id in the tester list:
			if (ggs.find(devID) == ggs.end()) ggs[devID] = sectionDevInfo; // Default section
			// Now add :<deviceID> to the mix to allow for multiple equipments on the same controller.

			char buffer[256];
			std::string ID_str = std::string(_itoa(sectionDevInfo->deviceID(), buffer, 10));
			devID += ID_str;
			ggs[devID] = sectionDevInfo;

			if (cgemDevInfo::cnx_OnUpdateEqList(sectionDevInfo, p_attach_func, pParam) == true) {
				// Attach if the callback says to.
				sectionDevInfo->activate(true);
			}
		}
	}


	if (attachTo.size() > 0) {
		std::string findSection = attachTo;
//		std::string attachStr = attachTo;
//		size_t n_pos = attachStr.find_first_of(".");
//		std::string findSection = attachStr.substr(0, n_pos);

//		findSection.ToLower();
		Str2cgemDevInfo::iterator findIter;
		if ((findIter = ggs.find(findSection)) != ggs.end()) {
			// We do not reactive here as it may have been activated due to the callback above.
			if (!findIter->second->isActive()) findIter->second->activate(true);
		}
	}

	return (int)(ggs.size());
}

////////////////////////////////////////////////////////////////////////

int addAllSections(Int2Str &sectionStorage, char *sectionList, int maxLen)
{
	sectionStorage.clear();
	char *psect = sectionList;
	int l = strlen(psect);
	int ml = l;

	int nSections = 0;

	while (l) {
		std::string lStr(psect);
		std::transform(lStr.begin(), lStr.end(), lStr.begin(), toupper);
		sectionStorage[nSections] = lStr;
		nSections++;

		psect += (l+1);

		if ((maxLen) &&	(ml >= maxLen)) l = 0;
		else { l = strlen(psect) ; ml += l; }
	}

	return nSections;
}

////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////

bool cgemInterfaceInfo::declare_message_map(uIntPairVector &messageMap, const std::string & equipID)
{
	Str2cgemDevInfo::iterator findEquip;

	uInt2uInt tmpMap;
	tmpMap.clear();
	
	uIntPairVector::iterator vIter;

	unsigned int myVal, theirVal;
	for (vIter = messageMap.begin(); vIter != messageMap.end(); vIter++ ) {
		myVal = vIter->first;
		theirVal = vIter->second;
		tmpMap[myVal] = theirVal;
	}

	if (equipID.size() < 1) { // Set the master map
		m_masterMap.clear();
		m_masterMap = tmpMap;
	}
	else { // set the specific equipment map.
		if ((findEquip = ggs.find(equipID)) == ggs.end()) return false; 
		return findEquip->second->declare_message_map(tmpMap);
	}

	return true;
}

////////////////////////////////////////////////////////////////////////

bool cgemInterfaceInfo::declare_dispatch_func(CGEM_DISPATCH_FUNC _func_, void * vParam, const std::string & equipID)
{

	if (equipID.size() < 1) { // Set the master function
		if (NULL == _func_) {
			m_masterDispatch._f_ = dispatchFunction::noDispatchFunc; // disable function callbacks.
		}
		else {
			m_masterDispatch._f_ = _func_;
			m_masterDispatch.vParam = vParam;
		}
	}
	else {
	Str2cgemDevInfo::iterator findEquip;
		if ((findEquip = ggs.find(equipID)) == ggs.end()) return false; 
		findEquip->second->declare_dispatch_func(_func_, vParam);
	}

	return true;
}
