/////////////////////////////////////////////////////////////////////////////
// curi_vate.cpp : Defines the entry point for the DLL application.
/*----------------------------------------------------------------------------------------------------
08/20/11  rmkrtchy  ERT 137319: Number of wafers per Lot should be the same in VATE and CURI.
08/20/11  rmkrtchy  ERT 137145: visualATE <-> CURI site handling incorrect.
12/07/11  rmkrtchy  ERT 138910: syncGroupStart/syncGroupEnd callbacks adding.
01/19/12  rmkrtchy  ERT 140500: VATE should work correct with different CURI versions.
-----------------------------------------------------------------------------------------------------*/

#include <cmos_curi_platform.h>
#include <cmos_PrecisionTimer.h>
#include <cmos_curi_interface.h>

#include "curi_vate_interface.h"
#include "curi_vate.h"

/////////////////////////////////////////////////////////////////////////////

tF1 aslEquipmentStatusChange = NULL;
tF2 aslLotStart = NULL;
tF2 aslSubLotStart = NULL;
tF3 aslWaferStart = NULL;
tF4 aslLotEnd = NULL;
tF4 aslSubLotEnd = NULL;
tF5 aslWaferEnd = NULL;
tF6 aslOnAlarm = NULL;
tF7 aslClearAlarm = NULL;
tF7 aslOnRobotCondition = NULL;
tF8 aslModifySitesReady = NULL;
tF9 aslSyncGroupStart = NULL;
tF9 aslSyncGroupEnd = NULL;

CVateRobots* g_pRobots = NULL;
std::string result_from_isg;
strArray equipmentList;

BYTE *m_active_sites = NULL;
int *pReadySites = NULL;
BOOL *pTestDut = NULL;
BOOL *pBinDut = NULL;
long g_NumSites;
int *pSyncSites = NULL;
long g_VATE_VERSION = 0;

extern "C" int *getSitesReady(int &nSites)
{
	int i = 0;

	if(pReadySites)
	{
		delete pReadySites;
		pReadySites = NULL;
	}

	if (g_pRobots)
	{
		const i2iMap& sa =  g_pRobots->getSitesReady();
		nSites = (int)sa.size();
		if(nSites)
		{
			pReadySites = new int[nSites];
			int * pCurr = pReadySites;
			i2iMap::const_iterator iter;
			for(i = 0; i < nSites; i++)
			{
				if ((iter = sa.find(i)) == sa.end())
					break;
				*pCurr++ = iter->second;
			}
			g_pRobots->testingSites(sa);
		}
	}
	return pReadySites;
}

// This function returns array of robots defined ready sites
// also it returns number of ready sites in nSites parameter
extern "C" int *getRobotsSitesReady(int &nSites)
{
	int i = 0;

	if(pReadySites)
	{
		delete [] pReadySites;
		pReadySites = NULL;
	}

	if (g_pRobots)
	{
		const i2iMap& sa =  g_pRobots->getSitesReady();
		nSites = (int)sa.size();
		if(nSites)
		{
			pReadySites = new int[nSites];
			int * pCurr = pReadySites;
			i2iMap::const_iterator iter;
			for(i = 0; i < nSites; i++)
			{
				if ((iter = sa.find(i)) == sa.end())
				{
					delete [] pReadySites;
					pReadySites = NULL;
					nSites = 0;
					break;
				}
				*pCurr++ = iter->second;
			}
		}
	}

	return pReadySites;
}

// This function set tested sites using  User's defined sites
// Test.exe will send RobotsSitesReady to VATE and user will choose needed sites in VATE GUI.
extern "C" BOOL setTestedSites(PVOID p_sites)
{
	char active[256];

	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;

	memcpy(active, p_sites, g_NumSites);

	int i = 0;
	int j = 0;
	i2iMap SitesForTesting;

	SitesForTesting.clear();

	for(i = 0, j = 0 ; i < g_NumSites; i++)
	{
		if(active[i])
		{
			SitesForTesting[j] = i;
			j++;
		}
	}

	if(j)
		return g_pRobots->testingSites(SitesForTesting);
	else
		return CURI_VATE_RET_ERROR;
}

/////////////////////////////////////////////////////////////////////////////

BOOL init()
{
	if (NULL != g_pRobots) return TRUE;

	g_pRobots = new CVateRobots;
	g_NumSites = 1;

	return TRUE;
}

void cleanup()
{
	if(m_active_sites) 	delete m_active_sites;
    if (g_pRobots) {
	    delete g_pRobots;
	    g_pRobots = NULL;
    }
}

/////////////////////////////////////////////////////////////////////////////

extern "C" BOOL setNumTesterSites(long numSites)
{
	if (!g_pRobots || numSites > 255)
		return CURI_VATE_RET_ERROR;

	g_NumSites = numSites;
	if(m_active_sites)
		delete m_active_sites;

	m_active_sites = new BYTE[g_NumSites];
	
	return g_pRobots->setNumTesterSites(numSites);
}

extern "C" BOOL getMapInfo(FCHAR& units, double& mapSize, double& dieHeight, double& dieWidth, char& Orient, long& centerX, long& centerY, BOOL& upPositive, BOOL& rightPositive)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;

	BOOL retcode = TRUE;
	units = 0x0;
	Orient = ' ';
	std::string s_units(""), s_Orientation("");
	bool l_upPos = true, l_rightPos = true;

	retcode = g_pRobots->getMapInfo(s_units, mapSize, dieHeight, dieWidth, s_Orientation, centerX, centerY, l_upPos, l_rightPos);

	// getMapInfo is not returning these values, even when they are collected,
	// take directly from runtime value if set.
	if (g_pRobots->get("Current Equipment:xCenter").length() > 0) {
		sscanf(g_pRobots->get("Current Equipment:xCenter").c_str(), "%ld", &centerX);
	}
	if (g_pRobots->get("Current Equipment:yCenter").length() > 0) {
		sscanf(g_pRobots->get("Current Equipment:yCenter").c_str(), "%ld", &centerY);
	}

	if(retcode)
	{
		if (s_units.compare("Inches") == 0) units = 0x01;
		else if (s_units.compare("Centimeters") == 0) units = 0x02;
		else if (s_units.compare("Millimeters") == 0) units = 0x03;
		else if (s_units.compare("Mils") == 0) units = 0x04;

		if (s_Orientation.compare("Up") == 0) Orient = 'U';
		else if (s_Orientation.compare("Down") == 0) Orient = 'D';
		else if (s_Orientation.compare("Left") == 0) Orient = 'L';
		else if (s_Orientation.compare("Right") == 0) Orient = 'R';

		upPositive = l_upPos;
		rightPositive = l_rightPos;
	}

	return retcode;
}

extern "C" BOOL setCBFunc1(tF1 pF)
{
	aslEquipmentStatusChange = pF;
	return TRUE;
}

extern "C" BOOL setCBFunc2(tF2 pF, int nfunc)
{
	BOOL ret = TRUE;
	switch(nfunc)
	{
		case 1:
			aslLotStart = pF;
			break;
		case 2:
			aslSubLotStart = pF;
			break;
		default:
			ret = FALSE;
	}
	return ret;
}

extern "C" BOOL setCBFunc3(tF3 pF)
{
	aslWaferStart = pF;
	return TRUE;
}

extern "C" BOOL setCBFunc4(tF4 pF, int nfunc)
{
	BOOL ret = TRUE;
	switch(nfunc)
	{
		case 1:
			aslLotEnd = pF;
			break;
		case 2:
			aslSubLotEnd = pF;
			break;
		default:
			ret = FALSE;
	}
	return ret;
}

extern "C" BOOL setCBFunc5(tF5 pF)
{
	aslWaferEnd = pF;
	return TRUE;
}

extern "C" BOOL setCBFunc6(tF6 pF)
{
	aslOnAlarm = pF;
	return TRUE;
}

extern "C" BOOL setCBFunc7(tF7 pF, int nfunc)
{
	BOOL ret = TRUE;
	switch(nfunc)
	{
		case 1:
			aslClearAlarm = pF;
			break;
		case 2:
			aslOnRobotCondition = pF;
			break;
		default:
			ret = FALSE;
	}
	return ret;
}

//
extern "C" BOOL setCBFunc8(tF8 pF)
{
	aslModifySitesReady = pF;
	return TRUE;
}


extern "C" BOOL setCBFunc9(tF9 pF, int nfunc)
{
	BOOL ret = TRUE;
	switch(nfunc)
	{
		case 1:
			aslSyncGroupStart = pF;
			break;
		case 2:
			aslSyncGroupEnd = pF;
			break;
		default:
			ret = FALSE;
	}
	return ret;
}

extern "C" BOOL isWafer()
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR; 
	return g_pRobots->m_bIsWafer;
}

extern "C" BOOL isIntelligent()
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->m_bIsIntelligent;
}

extern "C" BOOL setLotID(PCSTR LotID)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;

	strcpy(g_pRobots->zsLOT, LotID);
	return CURI_VATE_RET_SUCCESS;
}

extern "C" BOOL setWaferID(PCSTR WaferID)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;

	strcpy(g_pRobots->zsWafer, WaferID);
	return CURI_VATE_RET_SUCCESS;
}

extern "C" PCSTR getLotID(void)
{
	if (!g_pRobots)
		return (PCSTR)CURI_VATE_RET_ERROR;

	return g_pRobots->zsLOT;
}

extern "C" PCSTR getWaferID(void)
{
	if (!g_pRobots)
		return (PCSTR)CURI_VATE_RET_ERROR;

	return g_pRobots->zsWaferID;
}

///////////////////////////////////////////////////////////////////////////////
extern "C" BOOL invoke(PCSTR token)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->invoke(token);
}

extern "C" BOOL invoke_site(PCSTR token, long site)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->invoke_site(token, site, false);
}

extern "C" BOOL invoke_param(PCSTR token, PCSTR param)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->invoke_param(token, param, false);
}

extern "C" BOOL invoke_param_site(PCSTR token, PCSTR param, long site)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->invoke_param_site(token, param, site, false);
}

////////////////////////////////////////////////////////////////////////////////
extern "C" BOOL set_val(PCSTR token, long value)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	if(!strcmp(token,"VATE_VERSION"))
	{
		g_VATE_VERSION = value;
		return TRUE;
	}
	return g_pRobots->set(token, value, false);
}

extern "C" BOOL set_val_site(PCSTR token, long value, long site)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->set(token, value, site);
}

extern "C" BOOL set_param(PCSTR token, PCSTR value)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->set(token, value);
}

extern "C" BOOL set_param_site(PCSTR token, PCSTR value, long site)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->set(token, value, site);
}

////////////////////////////////////////////////////////////////////////////////
extern "C" PCSTR get(PCSTR token)
{
	if (!g_pRobots)
		return (PCSTR)CURI_VATE_RET_ERROR;
	result_from_isg =  g_pRobots->get(token);
	return result_from_isg.c_str();
}

extern "C" PCSTR get_site(PCSTR token, long site)
{
	if (!g_pRobots)
		return (PCSTR)CURI_VATE_RET_ERROR;
	result_from_isg =  g_pRobots->get(token, site);
	return result_from_isg.c_str();
}

///////////////////////////////////////////////////////////////////////////////
extern "C" BOOL setCuriEquipment(PCSTR name)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->invoke_param("setEquipment", name, FALSE);
}

extern "C" BOOL setCuriAlarm(PCSTR name)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->invoke_param("ALARM ON", name, FALSE);
}

extern "C" BOOL setCuriWarning(PCSTR name)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->invoke_param("WARNING ON", name, FALSE);
}

extern "C" BOOL clearCuriAlarm(PCSTR name)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->invoke_param("ALARM OFF", name, FALSE);
}

extern "C" BOOL clearCuriWarning(PCSTR name)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->invoke_param("WARNING OFF", name, FALSE);
}

extern "C" int getInterfaceVersion()
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return CURI_INTERFACE_VERSION;
}

extern "C" BOOL setActiveSites(PVOID p_sites)
{
	BOOL ret = TRUE;

	if (!g_pRobots || m_active_sites == NULL)
		return CURI_VATE_RET_ERROR;

	memcpy(m_active_sites, p_sites, g_NumSites);

	return ret;
}

//	bool setEndTest(long site, long status, long softBin, long hardBin, bool retest = false, const std::string &softBinID = "", const std::string &hardBinID = "");
extern "C" BOOL setEndTest(long site, endTestStatus status, long softBin, long hardBin)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->setEndTest(site, status, softBin, hardBin);
}

extern "C" int getRobotsParam(PVOID &robots_p)
{
	int i = 0, j = 0, num_equip = 0;

	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;

	equipmentList.clear();

	if (g_pRobots)
	{
		equipmentList = g_pRobots->getSarray("EquipmentList");
		num_equip = (int)equipmentList.size();
		g_pRobots->m_pCuri_Robots = new robots_param[num_equip];
		if(!g_pRobots->m_pCuri_Robots)
			return 0;

		robots_p = (PVOID)g_pRobots->m_pCuri_Robots;

		std::string whichEquipment;
		std::string value;
		std::string cmd;

		for (i = 0, j = 0; i < num_equip; i++)
		{
			if (getVecElement(equipmentList, i, whichEquipment))
			{
				if(whichEquipment.length() > MAX_HANDLER_NAME_SIZE - 1)
				{
					MessageBox(NULL,"Length of equipment name is greate then 32 - equipment ignored","WARNING",MB_OK|MB_TOPMOST);
					continue;
				}
                                memset(g_pRobots->m_pCuri_Robots[j].robot_name, 0, MAX_HANDLER_NAME_SIZE);
				strncpy(g_pRobots->m_pCuri_Robots[j].robot_name, whichEquipment.c_str(), MAX_HANDLER_NAME_SIZE -1);
				// strcat(&g_pRobots->m_pCuri_Robots[j].robot_name[ MAX_HANDLER_NAME_SIZE -1],"");

				cmd = whichEquipment + std::string(":Equipment Sets Lot ID");
				value = g_pRobots->get(cmd.c_str());
				g_pRobots->m_pCuri_Robots[j].bRobotSetLotId = (value.compare("true") == 0) ? TRUE : FALSE;

				cmd = whichEquipment + std::string(":MappingEquipment");
				value = g_pRobots->get(cmd.c_str());
				g_pRobots->m_pCuri_Robots[j].bMapping = (value.compare("true") == 0) ? TRUE : FALSE;

				//ERT 137319 && ERT 140500
				if(g_VATE_VERSION && g_pRobots->m_pCuri_Robots[j].bMapping)
				{
					cmd = whichEquipment + std::string(":Wafers Per Lot");
					value = g_pRobots->get(cmd.c_str());
					int nWafers = 25;//default value for preset wafer number in VATE
					if (sscanf(value.c_str(), "%d", &nWafers) != 1)
						nWafers = 25;
					g_pRobots->m_pCuri_Robots[j].bMapping = nWafers;
				}

				cmd = whichEquipment + std::string(":PinFile");
				value = g_pRobots->get(cmd.c_str());

				// ERT 137145  use ":Sites Supported" instead of ":Maximum Sites Supported"
				cmd = whichEquipment + std::string(":Sites Supported");
				value = g_pRobots->get(cmd.c_str());
				int nSites = 128;	//default value for preset site count in VATE
				if (sscanf(value.c_str(), "%d", &nSites) != 1)
					nSites = 128;
				g_pRobots->m_pCuri_Robots[j].iMaxSites = nSites;

				cmd = whichEquipment + std::string(":Simulate Index Time");
				value = g_pRobots->get(cmd.c_str());
				double valueIndexfFlt = 0.0;
				if(value != "FAIL")
				{
					sscanf(value.c_str(), "%lf", &valueIndexfFlt);
					g_pRobots->m_pCuri_Robots[j++].iIndexTimeMS = (int)(valueIndexfFlt*1000);
				}
				else
					g_pRobots->m_pCuri_Robots[j++].iIndexTimeMS = -1;
			}
		}
	}

	return j;
}

extern "C" BOOL setEndAutoTest(BOOL status)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->endAutoTest(status);
}

extern "C" BOOL getEndAutoTest()
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->endAutoTest();
}

extern "C" BOOL getMapCoOrdinates(long site, long &x, long &y, long &z)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->getMapCoOrdinates(site, x, y, z);
}

extern "C" BOOL setMapCoOrdinates(long x, long y, long z, long site_zero_based)
{
	if (!g_pRobots)
		return CURI_VATE_RET_ERROR;
	return g_pRobots->indexToZ(x, y, z, site_zero_based);
}

/////////////////////////////////////////////////////////////////////////////
//HINSTANCE hInstance
extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD ul_reason, LPVOID lpReserved)
{
	switch (ul_reason)
	{
		case DLL_PROCESS_ATTACH:
			init();
			break;
		case DLL_THREAD_ATTACH :
			break;
		case DLL_THREAD_DETACH :
			break;
		case DLL_PROCESS_DETACH:
			cleanup();
			break;
	}
	return 1;
}

/////////////////////////////////////////////////////////////////////////////

CVateRobots::CVateRobots()
{
	m_bEndAutoTest = FALSE;
	m_bIsIntelligent = FALSE;
	m_bIsWafer = FALSE;
	m_bIsAlarm = FALSE;
	m_bIsSystemGenerated = FALSE;

	m_bNeedLotEnd = FALSE;
	strcpy(zsLOT,"");
	strcpy(zsWafer,"");
	strcpy(zsWaferID,"");
	m_pCuri_Robots = NULL;
}

CVateRobots::~CVateRobots()
{

	if(m_pCuri_Robots) {
		delete m_pCuri_Robots;
		m_pCuri_Robots = NULL;
	}
}

///////////////////////////////////////////////////////////////////////////////
BOOL CVateRobots::invoke(PCSTR token, bool background)
{
	return isg_interface::invoke(token, background);
}

BOOL CVateRobots::invoke_site(PCSTR token, long site, bool background)
{
	return isg_interface::invoke(token, site, background);
}

BOOL CVateRobots::invoke_param(PCSTR token, PCSTR param, bool background)
{
	return isg_interface::invoke(token, param, background);
}

BOOL CVateRobots::invoke_param_site(PCSTR token, PCSTR param, long site, bool background)
{
	return isg_interface::invoke(token, param, site, background);
}

///////////////////////////////////////////////////////////////////////////////
BOOL CVateRobots::set_param(PCSTR token, PCSTR value)
{
	return isg_interface::set(token, value);
}

BOOL CVateRobots::set_param_site(PCSTR token, PCSTR value, long site)
{
	return isg_interface::set(token, value, site);
}

BOOL CVateRobots::set_val(PCSTR token, long value)
{
	return isg_interface::set(token, value);
}

BOOL CVateRobots::set_val_site(PCSTR token, long value, long site)
{
	return isg_interface::set(token, value, site);
}

///////////////////////////////////////////////////////////////////////////////
const std::string &CVateRobots::get_param(PCSTR token)
{
	return isg_interface::get(token);
}

const std::string &CVateRobots::get_param_site(PCSTR token, long site)
{
	return isg_interface::get(token, site);
}

/////////////////////////////////////////////////////////////////////////////
 //  set this to have callbacks for the following events.
bool CVateRobots::equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	char tBuf[256];
	BOOL isLoading = loadStatus ? TRUE : FALSE;
	BOOL isTTL = FALSE;   //but not used

	if (loadStatus)
	{
		strcpy(tBuf,equipmentID.c_str());
		m_bIsWafer = mappingEquipment ? TRUE : FALSE;
		const std::string& lotSetting = get("Equipment Sets Lot ID");
		if (lotSetting.length() > 0)
		{
			if (lotSetting == "true")
				m_bIsIntelligent = TRUE;
			else
				m_bIsIntelligent = FALSE;
		}
		
		const std::string& PinFileName = get("PinFile");
		if (PinFileName.length() > 0)
			isTTL = TRUE;

	}
	return aslEquipmentStatusChange(tBuf, isLoading, m_bIsWafer, m_bIsIntelligent, startTime, runTime) ? true : false;
}


bool CVateRobots::lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	BOOL retcode = TRUE;

	size_t pos = 0;
	size_t last_pos = 0;
	std::string	sane_id("");

	while ((pos = lotID.find_first_of("<>:\"#$|?* \t", pos))!= std::string::npos)
	{
		char hexIt[64];
		if      (lotID[pos] == ' ') sprintf(hexIt, "_");
		else if (lotID[pos] == '\t') sprintf(hexIt, "-");
		else                     sprintf(hexIt, "0x%04X", lotID[pos]);
		sane_id += lotID.substr(last_pos, (pos-last_pos));
		sane_id += hexIt;
		pos++;
		last_pos = pos;
	};
	if (last_pos != std::string::npos)
		sane_id += lotID.substr(last_pos);

	strcpy(zsLOT, sane_id.c_str());
	retcode = aslLotStart(zsLOT, startTime, runTime);

	lotID = zsLOT;

	return retcode ? true : false;
}

bool CVateRobots::subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	char tBuf[256];
	strcpy(tBuf, subLotID.c_str());
	return  aslSubLotStart(tBuf, startTime, runTime) ? true : false;
}

bool CVateRobots::subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	char tBuf[256];
	strcpy(tBuf, subLotID.c_str());
	return  aslSubLotEnd(tBuf, endTime, runTime) ? true : false;
}

bool CVateRobots::mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime)
{
	char tBuf[256];
	strcpy(zsWafer, mapID.c_str());

	BOOL retcode = aslWaferStart(zsWafer,(int &)mapNumber, startTime, runTime);
	mapID = zsWafer;

	strcpy(zsWaferID,zsWafer);
	sprintf(tBuf,"_%d",mapNumber);
	strcat(zsWaferID,tBuf);

	return  retcode ? true : false ;
}

bool CVateRobots::mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	char tBuf[256];
	strcpy(tBuf, mapID.c_str());
	return aslWaferEnd(tBuf, mapNumber, endTime, runTime) ? true : false ;
}

bool CVateRobots::lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime)
{
	m_bEndAutoTest = true;
	char tBuf[256];
	strcpy(tBuf, lotID.c_str());
	return aslLotEnd(tBuf, endTime, runTime) ? true : false ;
}

bool CVateRobots::onAlarm(bool system_alarm, bool critical_alarm, const std::string alarmReference, const std::string& alarmStr, long alarmID,
							std::string& alarmReply, const _TIMEVAL_ &alarmTime)
{
	BOOL retcode = true;
	char tBuf[256];
	char zAlarmRef[256];
	char zAlarmStr[256];
	char zAlarmReply[256];

	memset(zAlarmReply, 0, 256);

	strcpy(zAlarmRef, alarmReference.c_str());
	strcpy(zAlarmStr, alarmStr.c_str());
	strcpy(zAlarmReply, alarmReply.c_str());
	m_bIsSystemGenerated = system_alarm ? TRUE : FALSE;
	m_bIsAlarm = critical_alarm ? TRUE : FALSE;

	retcode = aslOnAlarm(m_bIsSystemGenerated, m_bIsAlarm, zAlarmRef, zAlarmStr, alarmID, zAlarmReply, alarmTime);
	if(!zAlarmReply)
	{
		strftime(tBuf, 256, "%d/%b/%Y %H:%M:%S", localtime((const time_t *)&alarmTime.tv_sec));
		alarmReply = std::string(tBuf) + std::string(" [") + alarmStr + std::string("]");
	}
	else
		alarmReply = zAlarmReply;

	return retcode ? true : false;
}

bool CVateRobots::clearAlarm(const std::string& alarmReference)
{
	char tBuf[256];
	strcpy(tBuf, alarmReference.c_str());
	return aslClearAlarm(tBuf) ? true :false;
}

bool CVateRobots::onRobotCondition(const std::string& condition)
{
	char tBuf[256];
	strcpy(tBuf, condition.c_str());
	return aslOnRobotCondition(tBuf) ? true :false;
}

bool CVateRobots::modifySitesReady(const std::vector<long> &siteReadyList, std::vector<bool> &testDut, std::vector<bool> &binDut)
{
	BOOL retcode = true;
	int i = 0;

	int nSites = (int)siteReadyList.size();

	pReadySites = new int[nSites];
	pTestDut = new BOOL[nSites];
	pBinDut = new BOOL[nSites];

	for (int i = 0; i < nSites; i++)
	{
		pReadySites[i] = siteReadyList[i];
		pTestDut[i] = (BOOL)testDut[i];
		pBinDut[i] = (BOOL)binDut[i];
	}

	retcode = aslModifySitesReady(nSites, pReadySites, pTestDut, pBinDut);

	for (i = 0; i < nSites; i++)
	{
		testDut[i] = pTestDut[i] ? true : false;
		binDut[i]  = pBinDut[i] ? true : false;
	}

	delete [] pReadySites;
	pReadySites = NULL;
	delete [] pTestDut;
	pTestDut = NULL;
	delete [] pBinDut;
	pTestDut = NULL;

	return retcode ? true : false;
}

//	virtual bool deviceStart(long site, long &deviceNumber, bool isMap, const mapInfo &currentMapInfo, bool &isRetest, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
//	virtual bool deviceEnd(long deviceNumber, binInfo &currentBinInfo, bool isMap, const mapInfo &currentMapInfo, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);

bool CVateRobots::syncGroupStart(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	BOOL retcode = true;
	if(aslSyncGroupStart)
	{
		int i = 0;
		int nSites = (int)syncSites.size();
		pSyncSites = new int[nSites];

		for (int i = 0; i < nSites; i++)
			pSyncSites[i] = syncSites[i];

		retcode = aslSyncGroupStart(nSites, pSyncSites, markTime, runTime);
		delete [] pSyncSites;
	}
	return retcode ? true : false;
}

bool CVateRobots::syncGroupEnd(const std::vector<long> &syncSites, const _TIMEVAL_ &markTime, const _TIMEVAL_ &runTime)
{
	BOOL retcode = true;
	if(aslSyncGroupEnd)
	{
		int i = 0;
		int nSites = (int)syncSites.size();
		pSyncSites = new int[nSites];

		for (int i = 0; i < nSites; i++)
			pSyncSites[i] = syncSites[i];

		retcode = aslSyncGroupEnd(nSites, pSyncSites, markTime, runTime);
		delete [] pSyncSites;
	}
	return retcode ? true : false;
}

void CVateRobots::showRuntime( const _TIMEVAL_& runTime)
{
	int hrs = runTime.tv_sec / 3600;
	int mins = ((runTime.tv_sec % 3600) / 60);
	int secs = runTime.tv_sec %60;

	int msec = runTime.tv_usec / 1000;

	int usec = runTime.tv_usec % 1000;
/*
	cout << "\t\tRan For : ";
	if (hrs) cout << hrs << " hours ";
	if (mins) cout << mins << " minutes ";
	if (secs) cout << secs << " seconds ";
	if (msec) cout << msec << " ms ";
	if (usec) cout << usec << " us ";
	cout << endl;
*/
}

bool CVateRobots::datalogUpdate(const long site, const std::string &token, const std::string &value, bool newToken)
{
	//RM When this callback is generated and what isa meaning of parameters 
/*
	if (site < 0) cout << "Global data : ";
	else          cout << "Site " << site << " data : ";
	cout << endl;

	cout << "\t\tToken : " << token << endl;
	cout << "\t\tValue : " << value;

	if (newToken) cout << " : New Token";

	cout << endl;

	SetEvent(m_hDatalogUpdate);  //RM ??????????????   
*/
	return true;
}
