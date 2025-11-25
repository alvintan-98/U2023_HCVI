// cgem_cnx.cpp : Defines the initialization routines for the DLL.
//

#include "stdafx.h"
//#include <direct.h>
#include "cgem_cnx_class.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool mutex_cnx_OnUInfo(WPARAM wParam, LPARAM lParam);


cgemInterfaceInfo cgemInfo;

const std::string dll_noOp_str("");

////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

simpleMutex cnxMutex("_CGEM_CNX_SIMPLE_MUTEX_");


////////////////////////////////////////////////////////////////////////

bool defAttachFunc(const std::string & equipID, bool first, unsigned int devID, const std::string & equipName, void *pParam = NULL);


//CGEM_ATTACH_FUNC pAttachFunc = defAttachFunc;
//void *attach_pParam = NULL;

bool defAttachFunc(const std::string & equipID, bool first, unsigned int devID, const std::string & equipName, void *pParam) {return false; }
////////////////////////////////////////////////////////////////////////

bool cgem_cnx_init(const std::string & attachTo, CGEM_ATTACH_FUNC p_attach_func, void *pParam, const std::string & iniFile, const std::string & xmlFile)
{

	CGEM_ATTACH_FUNC pAttachFunc = defAttachFunc;
	if (p_attach_func) pAttachFunc = p_attach_func;

	std::string strConfigFileName;

	if (iniFile.length() < 1) {
		TCHAR cHome[_MAX_FNAME];
		DWORD dwLen = GetEnvironmentVariable(_T("CGEM_HOME"), cHome, _MAX_FNAME);
		if (dwLen == 0) strConfigFileName = "C:\\cgem";
		else strConfigFileName = cHome;

		strConfigFileName += "\\bin\\cgem_cnx.ini";
	}
	else strConfigFileName = iniFile;

	cnxMutex.access(); // Insure the scan and return is ready before the dispatch functions.

	int nEquip = cgemInfo.scanIniFile(strConfigFileName, attachTo, xmlFile, pAttachFunc, pParam, cnxMutex);

	cnxMutex.release();

	return true;
}

////////////////////////////////////////////////////////////////////////

void cgem_shutdown(void)
{

	cgemInfo.cleanupAll();

	return;
}

////////////////////////////////////////////////////////////////////////

bool cgem_declare_message_map(uIntPairVector &messageMap, const std::string & equipID)
{
	if (messageMap.size() < 1) return false;


	return cgemInfo.declare_message_map(messageMap, equipID);
}

////////////////////////////////////////////////////////////////////////

bool cgem_declare_dispatch_func(CGEM_DISPATCH_FUNC _f_, void *vP, const std::string & equipID)
{
	if (!_f_) return false;

	return cgemInfo.declare_dispatch_func(_f_, vP, equipID);

}

////////////////////////////////////////////////////////////////////////

bool cgem_request_process_state(const std::string & eqID)
{
	cgemInfo.requestProcState(eqID);
	return true;
}


////////////////////////////////////////////////////////////////////////
bool cgemDevInfo::cnx_OnUpdateEqList(cgemDevInfo *cell, CGEM_ATTACH_FUNC p_attach_func, void *pParam)
{
	static bool first = true;

	bool bRet = p_attach_func(cell->sectionName(), first, cell->deviceID(), cell->hostName(false), pParam);
	first = false;

	return bRet;
}

////////////////////////////////////////////////////////////////////////
bool cgem_connect(const std::string& eqID)  { return (eqID.length() < 1 ? false : cgemInfo.connect(eqID)); }
////////////////////////////////////////////////////////////////////////
bool cgem_disconnect(const std::string& eqID) { return (eqID.length() < 1 ? false : cgemInfo.disconnect(eqID)); }
////////////////////////////////////////////////////////////////////////
bool cgem_remote_control(const std::string & eqID, bool ctrl)  { return (eqID.length() < 1 ? false : cgemInfo.remote(eqID, ctrl)); }
////////////////////////////////////////////////////////////////////////
bool cgem_start_equip(const std::string & eqID)  { return (eqID.length() < 1 ? false : cgemInfo.start(eqID)); }
////////////////////////////////////////////////////////////////////////
bool cgem_pause_equip(const std::string & eqID)  { return (eqID.length() < 1 ? false : cgemInfo.pause(eqID)); }
////////////////////////////////////////////////////////////////////////
bool cgem_resume_equip(const std::string & eqID) { return (eqID.length() < 1 ? false : cgemInfo.resume(eqID)); }
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
bool cgem_stop_equip(const std::string & eqID) { return (eqID.length() < 1 ? false : cgemInfo.stop(eqID)); }
////////////////////////////////////////////////////////////////////////
bool cgem_startExec_equip(const std::string & eqID) { return (eqID.length() < 1 ? false : cgemInfo.startExec(eqID)); }
////////////////////////////////////////////////////////////////////////
bool cgem_stopExec_equip(const std::string & eqID) { return (eqID.length() < 1 ? false : cgemInfo.stopExec(eqID)); }
////////////////////////////////////////////////////////////////////////
bool cgem_selectHandler(const std::string & eqID, const std::string& handlerName, unsigned long numSites, bool equipSetsLot, const std::vector<unsigned long>& activeSites) {
		return (eqID.length() < 1 ? false : cgemInfo.selectHandler(eqID, handlerName, numSites, equipSetsLot, activeSites));
	}
////////////////////////////////////////////////////////////////////////
bool cgem_add_product(const std::string & eqID, const std::string & product, const std::string & loadOptions)
{
	return (eqID.length() < 1 ? false : cgemInfo.addProduct(eqID, product, loadOptions));
}
////////////////////////////////////////////////////////////////////////
bool cgem_load_product(const std::string & eqID, const std::string & product) { return (eqID.length() < 1 ? false : cgemInfo.loadProduct(eqID, product)); }
////////////////////////////////////////////////////////////////////////
bool cgem_set_equipment_constant(const std::string & eqID, const std::string & equipField, const std::string & equipValue)
{
	return (eqID.length() < 1 ? false : cgemInfo.setEquipmentConstant(eqID, equipField, equipValue));
}


////////////////////////////////////////////////////////////////////////
bool cgem_request_equipment_constants(const std::string & eqID, StrVector & equipConsts)
{
	return (eqID.length() < 1 ? false : cgemInfo.requestEquipConsts(eqID, equipConsts));
}

////////////////////////////////////////////////////////////////////////

bool cgem_request_product_list(const std::string & eqID, StrVector& productList)
{
	return (eqID.length() < 1 ? false : cgemInfo.requestProductList(eqID, productList));
}

////////////////////////////////////////////////////////////////////////
const std::string & cgem_get_eConst(const std::string & eqID, const std::string & eqConst)
{
	if (eqID.length() < 1) return dll_noOp_str;
	std::string equipValue;

	return cgemInfo.getEquipConst(eqID, eqConst);
}
////////////////////////////////////////////////////////////////////////
bool cgem_isLocalTester(const std::string & eqID) { return (eqID.length() < 1 ? false : cgemInfo.isLocalTester(eqID)); }

////////////////////////////////////////////////////////////////////////
bool cgem_check_lot_status(const std::string & eqID)
{
//	return (eqID.length() < 1 ? false : cgemInfo.checkLotStatus(eqID));
	return true;
}
////////////////////////////////////////////////////////////////////////
bool cgem_set_lot_info(const std::string & eqID, bool isWafer, const std::string & lotID, const std::string & waferID, unsigned int waferNum)
{
	return (eqID.length() < 1 ? false : cgemInfo.setLotInfo(eqID, lotID, (isWafer ? waferID : dll_noOp_str)));
}
