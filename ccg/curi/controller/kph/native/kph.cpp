// Copyright (c) 2000, Credence Systems Corporation, International Applications
// 
//  prober_hander.cpp :
//  Supports Kalos Device Interface Library.
//
// The function pre-definations of __declspec(dllexport) have been removed as
// this is taken care of by using the .def file to declare which functions are
// exported.
//


#include "stdafx.h"
#include <afxdlgs.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <process.h>
#include "site_control.h"
#include "kph_xml_parser.h"

#pragma warning (disable : 4786)
#include <vector>
#include <map>

typedef std::vector<CString> StrVector;
typedef std::map<unsigned int, unsigned int> ui2uiMap;

//#define _EXPERIMENTAL_K18x_

//#ifndef KPH_PRE18X


//#include "utility.h"  // Will define the N_CHNL & N_O_IO_PINS for K96 seperatly.
// Use the correct upto date header files from the Kalos Source Tree.
#ifdef KALOS96
#undef KALOS96
#endif

#ifdef KALOSXW
#undef KALOSXW
#endif

#ifndef KALOS48 // Make sure we are on K48, we will using dynamic sizing to get the
#define KALOS48 TRUE // Other machines identified correctly.
#endif


#include <tpe_dlog.h>
//#endif
//#endif

#define __KPH_DLL_MASTER__

#define _SWITCH_DEV_INFO_TO_INIT_

#define WAFERMAP_FIX_VERSION (11000 -1)

#define _ENABLE_DIRECT_GPIB_SUPPORT_ 1
#define _ENABLE_DIRECT_NIDAQ_SUPPORT_ 1

#include "kph.h"
#include <xy_Map.h> // For wafermap corrections.
#include <math.h>

#include "kalos_compat.h"


#define DEFAULT_ERROR_BIN  7     // Bin zero and Bin 1 can be good bins, so set it to
// the highest common hardbin as default.


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define KPH_WAFER_MASK_DIM 401

char dlWafMask[KPH_WAFER_MASK_DIM*KPH_WAFER_MASK_DIM];

#define KPH_WAFER_MASK_SIZE	(sizeof(dlWafMask))

int dlWrapSize = 201;

#define FIRST_WM_PAD    10
#define FIRST_WM_START  FIRST_WM_PAD
#define FIRST_WM_SIZE   40
#define FIRST_WM_END    (FIRST_WM_PAD + FIRST_WM_SIZE)
#define FIRST_WM_PADDED_END (FIRST_WM_END + FIRST_WM_PAD)

void kph_check_bins_sent(void);


bool i_ph_init(void);

int def_if_config(void);
int def_ChuckUp(void);
int def_ChuckDown(void);
int def_LoadWafer(void);
int def_SetXY(int x, int y);
int def_UnloadWafer(void);
int def_GetCurrentWafer(void);
char *def_GetCurrentWaferID(char *buf);
int def_SetAlarm(void);
int def_ClearAlarm(void);
int def_GetChuckStatus(void);


int i_init_gpib(void);
int i_init_rs232(void);
int i_init_ttl(void);
bool i_ph_send_origin(void);

void def_set_device(char *dev);

int scan_smf_file(const char *filename);
bool scan_waferMaskFile(const char *filename);

bool buildLockedWaferMap(StrVector& strMap, int xOffset, int yOffset);

//int kph_dlog_key_value(const char *key, const char *value);
 DEV_EVENT mutLock_DevReady (DUT_MASK *pDUT_mask);

kph_return def_init_ph(void);
kph_return def_start_ph(void);
kph_DevEvent def_DevReady (int numDuts, int *activeDuts);
kph_return def_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);

NO_PARAM_FUNC   pia_if_config         = def_if_config;
NO_PARAM_FUNC   pia_ChuckUp           = def_ChuckUp;
NO_PARAM_FUNC   pia_ChuckDown         = def_ChuckDown;
NO_PARAM_FUNC   pia_LoadWafer         = def_LoadWafer;
NO_PARAM_FUNC   pia_UnloadWafer       = def_UnloadWafer;
NO_PARAM_FUNC   pia_GetCurrentWafer   = def_GetCurrentWafer;

XY_PARAM_FUNC   pia_SetXY             = def_SetXY;

CHAR_PARAM_FUNC pia_GetCurrentWaferID = def_GetCurrentWaferID;

NO_PARAM_FUNC   pia_SetAlarm          = def_SetAlarm;
NO_PARAM_FUNC   pia_ClearAlarm        = def_ClearAlarm;
NO_PARAM_FUNC   pia_GetChuckStatus    = def_GetChuckStatus;


typedef void (*VCHAR_PARAM_FUNC)(char *);

VCHAR_PARAM_FUNC knet_SetDevice        = def_set_device;
//
// The following funtions need to be written by the user for the
// different handler/probers.
//


typedef int (CALLBACK * KPH_VOID_FUNC)      (void);
typedef int (CALLBACK * KPH_DEV_READY_FUNC) (int, int *);
typedef int (CALLBACK * KPH_SEND_BIN_FUNC)  (int, int *, int *, int *, int *);



KPH_VOID_FUNC initialize_ph = (KPH_VOID_FUNC) def_init_ph;
KPH_VOID_FUNC start_ph = (KPH_VOID_FUNC) def_start_ph;

KPH_DEV_READY_FUNC DevReady = (KPH_DEV_READY_FUNC) def_DevReady;

KPH_SEND_BIN_FUNC SendBinInfo = (KPH_SEND_BIN_FUNC) def_SendBinInfo;

enum MAP_DIE_TYPE {
	MD_NO_TEST = 0,
	MD_TEST,
	MD_SKIP,
	MD_RETEST
};

typedef struct {
	int dieType;
	int defaultBin;
} dieTypeData;



class waferMap : public xy_Map {
public:
    int xOffset;
    int yOffset;
    
    bool useWaferMap;
    bool useDieTypeData;
	bool waferMapLocked;
	bool onlyRetest;
	int  noRetestBin;
    
    waferMap();
    //    ~waferMap();
    
    bool onMapSizeChange(void);
    void updateOffset(void) { xOffset = (get_min_x()); yOffset = (get_min_y()); }

	bool createUserData(void **userData);
	bool deleteUserData(void **userData);
	bool clearUserData(void *userData);    
};

waferMap::waferMap(void)
{
    xOffset = 0;
    yOffset = 0;
    useWaferMap = false;
	waferMapLocked = false;
	useDieTypeData = false;
	onlyRetest = false;
	noRetestBin = ph_ErrorBin();
}


bool waferMap::onMapSizeChange(void)
{
    //  xOffset = -(get_min_x());
    //  yOffset = -(get_min_y());
    
    return true;
}

bool waferMap::createUserData(void **userData)
{
	dieTypeData *dType;

	if ((dType = new dieTypeData) == NULL) return false;

	dType->dieType = MD_NO_TEST;
	dType->defaultBin = ph_ErrorBin();
	*userData = (void *)dType;

	return true;
}

bool waferMap::deleteUserData(void **userData)
{
	dieTypeData *dType = (dieTypeData *)(*userData);

	if (dType) delete dType;
	else return false;

	*userData = NULL;

	return true;
}

bool waferMap::clearUserData(void *userData)
{
	dieTypeData *dType = (dieTypeData *)(userData);

	if (!dType) return false;

	dType->dieType = MD_NO_TEST;
	dType->defaultBin = ph_ErrorBin();

	return true;
}

class PROBER_HANDLER_DLL_STATS {
private:
    HANDLE          multiSiteMutex;
    HANDLE          h_GPIBMutex;
    HINSTANCE       phDLL;


public:

    int             devID;
    int             boardID;
    int             gpibPad;
	bool			bufferedAlarm;    
	bool			inYieldAlarm;

	knet_version	kVer;

    CString         kalos_home;
    CString         loadedDir;
    CString         userdataDir;
    CString         tpPath;
    
    DI_DEVICE_TYPE  type;
    DI_TEST_MODE    testMode;
    DI_INTERFACE_TYPE ifType;
    CString         model;
	
	CString			equip_settings;
	bool			have_equip_settings;

	int				dutZeroMemSize;
    
    int             nWafers;
    
    int             waferCount;

    bool			autoStart;
    bool            inWafer;
    bool            inLot;
    bool            eow;
    bool            sitesFailed;
    bool            serializeIt;
    bool            setSerDut;
    bool            useDevIFdir;
    CString         termStr;
    bool            OCRWfrID;
        
    CString         devName;
    
    int             errorBin;
        
    CString         machineNumber;
    int             x_ref, y_ref;
    
    CString         waferName;
    int             waferNum;
    DI_WAFER_SIZE   waferSize;
    double          _wafSize;
    int             wafSizeSet;
    DI_WAFER_FLAT   waferFlat;
    DI_WAFER_ORIGIN waferOrigin;
    int             dieSizeX;
    int             dieSizeY;
    int             dieSizeSet;
    int             overDrive;
    CString         edgeCorrection;
    CString         consecFailMode;
    int             consecFailCount;
    int             consecFailSkip;
    int             presetX;
    int             presetY;
    int             presetSet;
    int             firstX;
    int             firstY;
    int             firstDieSet;
    int             Xcenter;
    int             Ycenter;
    int             xy_centerSet;
    int             Xorigin;
    int             Yorigin;
    int             xy_originSet;
    int             x, y;
    
    DI_DIE_CONFIG   dieConfig;
    
    int             chuckTemp;
    
    int             haveMutex;
    int             haveGPIBmutex;
    
    bool            ignoreSetMask;
    bool			updateDevInfo;
public:
    
    CString         handler_id;
    CString         card_type;
    CString         card_id;
    CString         loadboard_type;
    CString         loadboard_id;
    CString         dib_type;
    CString         dib_id;
    CString         cable_id;
    CString         contactor_type;
    CString         contactor_id;
    CString         laser_type;
    CString         laser_id;
    CString         extra_type;
    CString         extra_id;
    
    CString         lotname;
    
    CString         smf_file;
    CString         smfDir;
    CString         prod_ini;
    CString         ifName;
    
	CString         kpjFile;
	CString         kpjConfig;
	CString         kpjSection;
	CString			tpWaferMaskFile;
    bool            forceSim;
    
    bool            devIF_initialized;

    siteControl     siteData;
    int             smfDutsPerMod;
    int             kDutsPerMod;
	int             kNumMods;
	unsigned char   kModMasks[KPH_MAX_MODS];
	ui2uiMap m_chkDuts;

    waferMap        wMap;

	_kph_dutMask	_serDUTready;
    
    
public:
    PROBER_HANDLER_DLL_STATS();
    ~PROBER_HANDLER_DLL_STATS();
    
    void access(void);
    void release(void);
    
    void accessGPIB(void);
    void releaseGPIB(void);

	bool skipDie(int site, int hBin, int sBin);
    
    friend bool i_ph_init(void);
    friend void kph_set_handle(HINSTANCE phDLL);

} stats;


// Internal functions

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/



PROBER_HANDLER_DLL_STATS::PROBER_HANDLER_DLL_STATS()
{
    kalos_home        = "c:\\kalos";
    loadedDir         = "c:\\kalos\\test\\deviceIF";
    userdataDir       = "c:\\kalos\\userdata";
    
    char fpBuf[_MAX_PATH];
    char *fpath;
    fpath               = _fullpath(fpBuf, ".", _MAX_PATH);
    if (fpath != NULL) {
        tpPath = fpath;
        //        free(fpath);
    }
    else tpPath = ".";
    
    useDevIFdir         = true;
    
    type                = DI_HANDLER;
    testMode            = DI_AUTO_TEST;
    ifType              = DI_IF_SIMULATION;
    
    model               = "Simulator";
        
    devID               = -1;
    boardID             = -1;
    gpibPad             = -1;
    waferCount          = 0;
    waferNum            = 0;
	dutZeroMemSize      = 2;
    
	autoStart			= false;
    inWafer             = false;
    eow                 = false;
    inLot               = false;
    sitesFailed         = false;
    serializeIt         = false;
	setSerDut           = false;
	updateDevInfo       = true;
    errorBin            = DEFAULT_ERROR_BIN;
    termStr             = "\r\n";
    OCRWfrID        = false;
    
    forceSim            = false;
    devIF_initialized   = false;
    
    ignoreSetMask       = true; // Ignore the first DLSetWaferMask call
    nWafers             = 25;

	
	have_equip_settings	= false;
	bufferedAlarm		= false;
	inYieldAlarm		= false;
    
    devName             = "dev1";

    
    machineNumber       = "MachineNumber";
    x_ref               = 0;
    y_ref               = 0;
    x                   = 0;
    y                   = 0;
    
    waferName           = "WaferName";
    waferSize           = WAFER_SIZE_UNDEFINED;
    _wafSize            = 8.0 * 2.54 * 1e4; // Inches to uM.
    wafSizeSet          = 0;
    waferFlat           = FLAT_TOP;
    waferOrigin         = ORIGIN_TOP_LEFT;
    dieSizeX            = 1;
    dieSizeY            = 1;
    dieSizeSet          = 0;
    overDrive           = 0;
    edgeCorrection      = "";
    consecFailMode      = "";
    consecFailCount     = 0;
    consecFailSkip      = 0;
    presetX             = 0;
    presetY             = 0;
    presetSet           = 0;
    firstX              = 0;
    firstY              = 0;
    firstDieSet         = 0;
    Xorigin             = 0;
    Yorigin             = 0;
    xy_originSet        = 0;
    Xcenter             = 0;
    Ycenter             = 0;
    xy_centerSet        = 0;
    
    memset(dlWafMask, 0, KPH_WAFER_MASK_SIZE);
    
    dieConfig           = DI_1_DIE;
    
    chuckTemp = 0;
    
    handler_id.Empty();
    card_type.Empty();
    card_id.Empty();
    loadboard_type.Empty();
    loadboard_id.Empty();
    dib_type.Empty();
    dib_id.Empty();
    cable_id.Empty();
    contactor_type.Empty();
    contactor_id.Empty();
    laser_type.Empty();
    laser_id.Empty();
    extra_type.Empty();
    extra_id.Empty();
    lotname.Empty();
    
    smf_file.Empty();
    prod_ini = "c:\\kalos\\test\\deviceIF\\kalos_production.ini";
    smfDir = "c:\\kalos\\test\\deviceIF";
    ifName.Empty();

	tpWaferMaskFile.Empty();

    _serDUTready.setSize(MAX_KPH_SUPPORTED_DUT_STRUCT);
	_serDUTready.zero();

	kDutsPerMod = 1;
	kNumMods = 0;
	int i;
    for (i = 0; i < KPH_MAX_MODS; i++) kModMasks[i] = 0;

	m_chkDuts.clear();
    
    
    phDLL = NULL;
    
    haveMutex = ((multiSiteMutex = CreateMutex(NULL, FALSE,"PROBER_MULTISITE_CALLS")) != NULL);
    haveGPIBmutex = ((h_GPIBMutex = CreateMutex(NULL, FALSE, "NI_GPIB_CALLS")) != NULL);

}



/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

PROBER_HANDLER_DLL_STATS::~PROBER_HANDLER_DLL_STATS()
{
    
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/


void PROBER_HANDLER_DLL_STATS::access(void)
{
    WaitForSingleObject(multiSiteMutex, INFINITE);
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void PROBER_HANDLER_DLL_STATS::release(void)
{
    ReleaseMutex(multiSiteMutex);
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void PROBER_HANDLER_DLL_STATS::accessGPIB(void)
{
    WaitForSingleObject(h_GPIBMutex, INFINITE);
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void PROBER_HANDLER_DLL_STATS::releaseGPIB(void)
{
    ReleaseMutex(h_GPIBMutex);
}


void kph_set_handle(HINSTANCE phDLL)
{
    char myStr[2048], *ptr;
    int myStrSize = sizeof(myStr);
    
    stats.phDLL = phDLL;

    GetModuleFileName(stats.phDLL, myStr, myStrSize);
    
    ptr = strrchr(myStr, '.');
    
    if (ptr) *ptr = '\0';
    
    ptr = strrchr(myStr, '\\');
    if (ptr) ptr++;
    else ptr = myStr;
    
    stats.model = stats.ifName = ptr;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ia_set_if_config_func(NO_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_if_config = func;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ia_set_ChuckUp_func(NO_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_ChuckUp = func;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ia_set_ChuckDown_func(NO_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_ChuckDown = func;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ia_set_LoadWafer_func(NO_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_LoadWafer = func;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ia_set_UnloadWafer_func(NO_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_UnloadWafer = func;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ia_set_GetCurrentWafer_func(NO_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_GetCurrentWafer = func;
    return true;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ia_set_SetXY_func(XY_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_SetXY = func;
    return true;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ia_set_GetCurrentWaferID_func(CHAR_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_GetCurrentWaferID = func;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ia_set_SetAlarm_func(NO_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_SetAlarm = func;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ia_set_ClearAlarm_func(NO_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_ClearAlarm = func;
    return true;
}

bool ia_set_ChuckStatus_func(NO_PARAM_FUNC func)
{
    if (func == NULL) return false;
    
    pia_GetChuckStatus = func;
    return true;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
bool ph_autoStart(void)
{
	return stats.autoStart;
}
/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
bool ph_isProber(void)
{
	return (stats.type == DI_PROBER ? true : false);
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
void ph_set_origin(DI_WAFER_ORIGIN origin)
{
    stats.waferOrigin = origin;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void ph_set_waferSize(DI_WAFER_SIZE wafSize)
{
    stats.waferSize = wafSize;
    switch (wafSize) {
    case (WAFER_SIZE_4) : stats._wafSize = 4.0;
        break;
    case (WAFER_SIZE_4_5) : stats._wafSize = 4.5;
        break;
    case (WAFER_SIZE_5) : stats._wafSize = 5.0;
        break;
    case (WAFER_SIZE_6) : stats._wafSize = 6.0;
        break;
    case (WAFER_SIZE_8) : stats._wafSize = 8.0;
        break;
    case (WAFER_SIZE_9) : stats._wafSize = 9.0;
        break;
    case (WAFER_SIZE_10) : stats._wafSize = 10.0;
        break;
    case (WAFER_SIZE_11) : stats._wafSize = 11.0;
        break;
    case (WAFER_SIZE_12) : stats._wafSize = 12.0;
        break;
    case (WAFER_SIZE_UNDEFINED) : return;
        break;
    default: stats._wafSize = (double)wafSize;
    }
    
    stats._wafSize *= (2.54 * 1e4);
    stats.wafSizeSet = 1;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void ph_set_waferFlat(DI_WAFER_FLAT wafFlat)
{
    stats.waferFlat = wafFlat;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_get_kpi_string(char *key, char *str)
{
    char myStr[2048], *p;
    int myStrSize = sizeof(myStr);
    
    if ((key == NULL) || (str == NULL)) return false;
    
    int retSize = GetPrivateProfileString(stats.ifName, key, (LPCTSTR)"", myStr, myStrSize, stats.prod_ini);
    
    if (retSize < 1) return false;

	if (p = strchr(myStr, ';')) *p = '\0'; // Remove comments

	CString ts = myStr;
	ts.TrimLeft();
	ts.TrimRight();

    if (ts.GetLength() < 1) return false;
    
    strcpy(str, (LPCTSTR)ts);
    
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_get_kpj_string(char *key, char *str)
{
    char myStr[2048];
    int myStrSize = sizeof(myStr);
    
    if ((key == NULL) || (str == NULL)) return false;
    
    int retSize = GetPrivateProfileString(stats.kpjSection, key, "", myStr, myStrSize, stats.kpjFile);
    
    if (retSize < 1) return false;
    
    strcpy(str, myStr);
    
    return true;
}

/******************************************************************************\
*
*    FUNCTION: ph_get_kpd_string
*
*    PURPOSE: Gets the default kalos production string.
*    
*    INPUTS:
*
*    RETURNS: The first string found for key, checking the test program kpj file
*             first, then the local kalso_production.ini file.
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_get_kpd_string(char *key, char *str)
{
    
    if ((key == NULL) || (str == NULL)) return false;

    if (ph_get_kpj_string(key, str) == true) return true;
	return ph_get_kpi_string(key, str);
}



/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

const char *ph_get_KpjFile(void)
{
	if (stats.kpjFile.GetLength() > 3) return stats.kpjFile;
	return "";
}

const char *ph_get_KpjConfig(void)
{
	if (stats.kpjConfig.GetLength() > 3) return stats.kpjConfig;
	return "";
}

const char *ph_get_KpjSection(void)
{
	if (stats.kpjSection.GetLength() > 3) return stats.kpjSection;
	return "";
}
 

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_get_current_flow(char *flow)
{

	if (k_compat_GetCurrentFlow(flow) != K_OKAY) return false;
	else return true;
}

bool ph_set_current_flow(char *flow)
{

	if (k_compat_SetCurrentFlow(flow) != K_OKAY) return false;
	else return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_sync_autoDec(bool sync)
{
    if (sync) stats.siteData.setBinModSync();
    
    return sync;
}


int ph_get_num_test_modules(void)
{
	return stats.kNumMods;
//	return stats.siteData.getNumMods();
}

int ph_get_num_test_duts(void)
{
	return (stats.siteData.getNumDutsPerMods() * stats.siteData.DutRatio());
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool i_ph_init(void)
{
    // create/don't get the mutex object used to control binning
    if (!stats.haveMutex)
    {
        MessageBox ( GetFocus(),
            "Unable to create Multi-Site mutex",
            (LPCTSTR) stats.ifName,
            MB_OK | MB_SYSTEMMODAL);
        return false;
    }
    
    // create/don't get the mutex object used to control National Instruments GPIB calls
    if (!stats.haveGPIBmutex)
    {
        MessageBox ( GetFocus(),
            "Unable to create NI GPIB calls mutex", 
            (LPCTSTR) stats.ifName,
            MB_OK | MB_SYSTEMMODAL);
        return FALSE;
    }
    
    char filepath[_MAX_FNAME];
    DWORD dwLen = GetEnvironmentVariable("KALOS_HOME", filepath, _MAX_FNAME);
    
    
    if (dwLen != 0) // KALOS_HOME exits so set this variable, otherwise
        // "C:\Kalos" will be used.
    {
        stats.kalos_home = filepath;
        
        stats.loadedDir = filepath;
        stats.loadedDir += "\\test\\deviceIF";
        stats.userdataDir = filepath;
        stats.userdataDir += "\\userdata";
    }
    
    stats.prod_ini = stats.loadedDir + CString("\\") + CString("kalos_production.ini");
        
    CString msg; //  = stats.prod_ini + CString("\r\n") + stats.smf_file;
    
    // Find the dll's functions at this stage.
    
    KPH_VOID_FUNC i_ph       = (KPH_VOID_FUNC)      GetProcAddress(stats.phDLL, "kph_initialize");
    KPH_VOID_FUNC s_ph       = (KPH_VOID_FUNC)      GetProcAddress(stats.phDLL, "kph_start");
    KPH_DEV_READY_FUNC dr_ph = (KPH_DEV_READY_FUNC) GetProcAddress(stats.phDLL, "kph_DevReady");
    KPH_SEND_BIN_FUNC sbi_ph = (KPH_SEND_BIN_FUNC)  GetProcAddress(stats.phDLL, "kph_SendBinInfo");
    
    if ((dr_ph == NULL) || (sbi_ph == NULL)) {
        msg = "DEVICE IF FUNCTION MISSING!!!\r\n";
        if (dr_ph == NULL) msg += "\tkph_DevReady\r\n";
        if (sbi_ph == NULL) msg += "\tkph_SendBinInfo\r\n";
        
        msg += "\r\n DEVICE IF WILL BE RUN IN HANDLER SIMULATION MODE!!!!!\r\n";
        
        MessageBox( GetFocus(), msg, (LPCTSTR) stats.ifName, MB_OK | MB_SYSTEMMODAL);
        stats.type = DI_HANDLER;
        stats.testMode = DI_AUTO_TEST;
        stats.ifType = DI_IF_SIMULATION;
        stats.forceSim = true;
    }
    else {
        if (i_ph != NULL) initialize_ph = i_ph;
        if (s_ph != NULL) start_ph      = s_ph;
        DevReady      = dr_ph;
        SendBinInfo   = sbi_ph;
    }
    
    
    // Get kpi settings now.
    
    int val, hbinMod = 0;
    
    stats.gpibPad = GetPrivateProfileInt(stats.ifName, "GPIB_PAD", -1, stats.prod_ini);
    if ((val = GetPrivateProfileInt(stats.ifName, "ERROR_BIN", -999, stats.prod_ini)) != -999) stats.errorBin = val;
    if (GetPrivateProfileInt(stats.ifName, "AutoDecrement", 0, stats.prod_ini) > 0) stats.siteData.setBinModifier(-1);
    if (GetPrivateProfileInt(stats.ifName, "OCRWfrID", -1, stats.prod_ini) > 0) stats.OCRWfrID = 1;
    
    char myStr[2048];
    int myStrSize = sizeof(myStr);

    if (ph_get_kpd_string("EQUIPMENT_SETTINGS", myStr) == true)	{
		stats.equip_settings = myStr;
		stats.have_equip_settings = true;
	}

    if (stats.forceSim != true) {
        
        GetPrivateProfileString(stats.ifName, "DEVICE_IF", (LPCTSTR)"DI_PROBER", myStr, myStrSize, stats.prod_ini);
        
        if (_STRNICMP_("DI_SIMULATION", myStr) == 0) stats.type = DI_SIMULATION;
        else if (_STRNICMP_("DI_PROBER", myStr) == 0) stats.type = DI_PROBER;
        else if (_STRNICMP_("DI_HANDLER", myStr) == 0) stats.type = DI_HANDLER;
        
        GetPrivateProfileString(stats.ifName, "TEST_MODE", (LPCTSTR)"DI_AUTO_TEST", myStr, myStrSize, stats.prod_ini);
        
        if (_STRNICMP_("DI_AUTO_TEST", myStr) == 0) stats.testMode = DI_AUTO_TEST;
        else if (_STRNICMP_("DI_DIRECTED_TEST", myStr) == 0) stats.testMode = DI_DIRECTED_TEST;
        
        GetPrivateProfileString(stats.ifName, "IF_TYPE", (LPCTSTR)"DI_GPIB", myStr, myStrSize, stats.prod_ini);
        
        if (_STRNICMP_("DI_GPIB", myStr) == 0) stats.ifType = DI_GPIB;
        else if (_STRNICMP_("DI_RS_232", myStr) == 0) stats.ifType = DI_RS_232;
        else if (_STRNICMP_("DI_TTL", myStr) == 0) stats.ifType = DI_TTL;
        else if (_STRNICMP_("DI_IF_SIMULATION", myStr) == 0) stats.ifType = DI_IF_SIMULATION;
    }
    
    
    // Get the smf file info now.
    
    stats.smf_file = KGetSitemapFile();
    
    int useDevIFdir = GetPrivateProfileInt("SMF", "USE_TP_DIR", 0, stats.prod_ini);

    if (useDevIFdir > 0) stats.smfDir = stats.tpPath;
    else                 stats.smfDir = stats.loadedDir;
    

    if (stats.smf_file.GetLength() > 0) {
        int pos = stats.smf_file.Find('\\');
        if (pos < 0) { // Not a fully qualified directory name
            stats.smf_file = (stats.smfDir + CString("\\") + stats.smf_file);
        }
    }
    
    
    GetPrivateProfileString(stats.ifName, "AUTOLOAD_SMF", (LPCTSTR)"true", myStr, myStrSize, stats.prod_ini);
    bool autoLoadSmf = true;
    
    if (_STRNICMP_("true", myStr) != 0) autoLoadSmf = false;
    
    if (autoLoadSmf) scan_smf_file((LPCTSTR)stats.smf_file);
    else scan_smf_file("");


    GetPrivateProfileString(stats.ifName, "AUTOSTART", (LPCTSTR)"false", myStr, myStrSize, stats.prod_ini);
	if (_STRNICMP_("true", myStr) == 0) stats.autoStart = true;
	else if (_STRNICMP_("1", myStr) == 0) stats.autoStart = true;
    
    stats.inWafer = false;
    stats.inLot = false;

    if (ph_get_kpd_string("MAP_XY_OFFSET", myStr) == true)	{
	    char *t1 = myStr;
	    char *t2 = strchr(myStr, ',');
	    if (!t2) t2 = strchr(myStr, ';');
	    if (t2 && t1) {
		    *t2 = '\0';
		    t2++;
		    int xOff, yOff;
		    sscanf(t1, "%d", &xOff);
		    sscanf(t2, "%d", &yOff);
		    ph_set_XYorigin(xOff, yOff);
	    }
	}

	if (true == stats.have_equip_settings) 	stats.have_equip_settings = xml_verify(stats.equip_settings); // Reverify the file now
    
    GetPrivateProfileString(stats.kpjSection, "WAFERMASK_FILE", (LPCTSTR)"", myStr, myStrSize, stats.kpjFile);

	char *p = strchr(myStr, ';');
	if (p) *p = '\0'; // Terminate comments out.
	CString mapFile(myStr);
	mapFile.TrimLeft();
	mapFile.TrimRight();

	if (mapFile.GetLength() > 0) {
		CString FullMapName;
		if (mapFile.FindOneOf("\\/") == -1) { 
			CString kf = stats.kpjFile;
			int loc = kf.ReverseFind('\\');
			if (loc == -1) loc = kf.ReverseFind('/'); // Doh, was the other one
			FullMapName = kf.Left(loc) + CString("\\") + mapFile;
		}
		else FullMapName = mapFile;

		scan_waferMaskFile((LPCTSTR) FullMapName);
	}
    return true;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/
void ph_set_numSites(int numSites)
{
    stats.siteData.setNumEquipSites(numSites);
}

int  ph_GPIB_dev(void)
{
    return stats.devID;
}

int ph_GPIB_board(void)
{
    return stats.boardID;
}
/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int ph_ErrorBin(void) {
    
    return stats.errorBin;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_useCRLF(bool use) {
    
    
    return ph_gpibTerm(CRLF_TERM);
}

bool ph_gpibTerm(int term) {
    bool goodTerm = false;
    switch (term) {
    case NO_TERM : stats.termStr = "\0";
        goodTerm = true;
        break;
    case CR_TERM : stats.termStr = "\r";
        goodTerm = true;
        break;
    case LF_TERM : stats.termStr = "\n";
        goodTerm = true;
        break;
    case CRLF_TERM : 
        goodTerm = true;
    default :
        stats.termStr = "\r\n";
    }
    return goodTerm;
}

bool ph_gpibTerm(char *term) {
    if (term == NULL) return false;
    if (strlen(term) > 4) return false; // max 4 chars for termination.
    
    stats.termStr = term;
    
    return true;
    
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void ph_init_offset_table(int numSites)
{
    if (!numSites) return;
    
    stats.siteData.setNumEquipSites(numSites);
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void ph_set_xy_offset(int site, int x, int y)
{
    if (site > stats.siteData.getNumEquipSites()) return;
    
    stats.siteData.setXYtranslation(site, x, y);
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void ph_make_offset_table(int numSites, ...)
{
    if (numSites < 1) return;
    
    stats.siteData.setNumEquipSites(numSites);
    stats.siteData.setXYtranslation(0, 0, 0);
    
    if (numSites < 2) return;
    
    va_list ap;
    int i, x, y;
//	CString str;

    va_start(ap, numSites);
    
    for (i=1; i<numSites; i++) {
		x = va_arg(ap, int);
		y = va_arg(ap, int);
//		str.Format("S:%d X:%d Y:%d", i, x, y);
//        MessageBox(GetFocus(), str, (LPCTSTR) stats.ifName, MB_OK | MB_TOPMOST);

        stats.siteData.setXYtranslation(i, x, y);
    }
    
    va_end(ap);
    
}


void ph_set_xy_translation(int x_trans, int y_trans)
{
    int i, x, y;

//	CString str;


    for (i=0; i< stats.siteData.getNumEquipSites(); i++) {
        stats.siteData.getXYtranslation(i, &x, &y);

//		str.Format("Before %d x:%d y:%d\r\nAfter   x:%d y:%d", i, x, y, (x*x_trans), (y*y_trans));
//        MessageBox(GetFocus(), str, (LPCTSTR) stats.ifName, MB_OK | MB_TOPMOST);

        stats.siteData.setXYtranslation(i, (x*x_trans), (y*y_trans));
    }
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void ph_set_xy(int x, int y) {
    stats.x = x;
    stats.y = y;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void ph_set_device(char *pStr) {
    if (pStr) k_compat_SetDevice(pStr);
    
}

void def_set_device(char *dev) {
    return;
}


const char *ph_get_device(void) {
     return k_compat_GetDevice();
    
}

const char *ph_get_lotName(void)
{
	return KGetLotNum();
}

const char *ph_set_lotName(const char *lot)
{
	KSetLotNum(lot);
	return lot;
}

const char *ph_get_comment(void)
{
	return KGetComment();
}

const char *ph_get_user_comment(void)
{
	return KGetUserComment();
}

void ph_set_comment(const char *comment)
{
	KSetComment(comment);
}

void ph_set_user_comment(const char *comment)
{
	KSetUserComment(comment);
}

const char *ph_get_operator(void)
{
	return KGetOperator();
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_machineNumber(char *mn)
{
    if (mn == NULL) {
        return false;
    }
    
    stats.machineNumber = mn;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_refCoords(int x, int y)
{
    stats.x_ref = x;
    stats.y_ref = y;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_setDieSize(int xSize, int ySize)
{
    stats.dieSizeX = xSize;
    stats.dieSizeY = ySize;
    stats.dieSizeSet = 1;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_setOverDrive(int od)
{
    stats.overDrive = od;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_chuckTemp(int t)
{
    stats.chuckTemp = t;

	// A request for a runtime string has been added, so send this aswell.
	char buf[64];
	sprintf(buf, "%d", t);
	kph_dlog_key_value("TEST_TEMP", buf);
    return true;
}

bool ph_set_chuckTempF(float t)
{
    stats.chuckTemp = (int) t;

	// A request for a runtime string has been added, so send this aswell.
	char buf[64];
	sprintf(buf, "%f", t);
	return ((kph_dlog_key_value("TEST_TEMP", buf) == K_OKAY) ? true : false);
}


bool ph_set_cassette_slot(int cassette, int slot)
{

	char buf[64];
	sprintf(buf, "%02d", cassette);
	if (kph_dlog_key_value("WFR_CASS_NUMBER", buf) != K_OKAY) return false;

	sprintf(buf, "%02d", slot);
	return ((kph_dlog_key_value("WFR_CASS_SLOT", buf) == K_OKAY) ? true : false);
}



/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_waferName(char *name)
{
    if (name == NULL) {
        return false;
    }
    
    stats.waferName = name;
    
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_edgeCorrection(char *ec)
{
    if (ec == NULL) {
        return false;
    }
    
    stats.edgeCorrection = ec;
    
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_consecFailMode(char *fm)
{
    if (fm == NULL) {
        return false;
    }
    
    stats.consecFailMode = fm;
    
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_consecFailCount(int fc)
{
    stats.consecFailCount = fc;
    
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_consecFailSkip(int fs)
{
    stats.consecFailSkip = fs;
    
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_presetXY(int presetX, int presetY)
{
    stats.presetX = presetX;
    stats.presetY = presetY;
    stats.presetSet = 1;
    return true;
}

bool ph_set_XYorigin(int Xorigin, int Yorigin)
{
    stats.Xorigin = Xorigin;
    stats.Yorigin = Yorigin;
    stats.xy_originSet = 1;
    return true;
}

bool ph_set_XYcenter(int Xcenter, int Ycenter)
{
    stats.Xcenter = Xcenter;
    stats.Ycenter = Ycenter;
    stats.xy_centerSet = 1;
    return true;
}



bool ph_set_firstXYdie(int firstX, int firstY)
{
    stats.firstX = firstX;
    stats.firstY = firstY;
    stats.firstDieSet = 1;
    return true;
}


bool i_ph_send_origin(void) // Not sure if the preset values are correct.
{
    
    
    if (stats.xy_originSet) {
        char buf[32];
        sprintf(buf, "%d", stats.Xorigin);
        kph_dlog_key_value("PROBE_ORIGIN_X", buf);
        sprintf(buf, "%d", stats.Yorigin);
        kph_dlog_key_value("PROBE_ORIGIN_Y", buf);
    }
    else if (stats.presetSet) {
        char buf[32];
        sprintf(buf, "%d", stats.presetX);
        kph_dlog_key_value("PROBE_ORIGIN_X", buf);
        sprintf(buf, "%d", stats.presetY);
        kph_dlog_key_value("PROBE_ORIGIN_Y", buf);
    }
    else {// Check if we can calc it here from other data.
        kph_dlog_key_value("PROBE_ORIGIN_X", "");
        kph_dlog_key_value("PROBE_ORIGIN_Y", "");
    }
    if (stats.xy_centerSet) {
        char buf[32];
        sprintf(buf, "%d", stats.Xcenter);
        kph_dlog_key_value("PROBE_CENTER_X", buf);
        sprintf(buf, "%d", stats.Ycenter);
        kph_dlog_key_value("PROBE_CENTER_Y", buf);
    }
    
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_inTest(void) 
{
    return stats.siteData.isTesting();
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_inWafer(void) 
{
    return stats.inWafer;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_inLot(void) 
{
    return stats.inLot;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_sitesFailed(void) 
{
    return stats.sitesFailed;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_EOW(void)
{
    return stats.eow;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_dieConfig(DI_DIE_CONFIG dieConfig)
{
    stats.dieConfig = dieConfig;

    switch (dieConfig) {
    case DI_2_DIAG_TL:
        ph_make_offset_table(2, 1, -1);
        break;
    case DI_2_DIAG_TR: 
        ph_make_offset_table(2, -1, -1);
        break;
    case DI_2_DIAG_BR: 
        ph_make_offset_table(2, -1, 1);
        break;
    case DI_2_DIAG_BL: 
        ph_make_offset_table(2, 1, 1);
        break;
    case DI_2_VERT_T: 
        ph_make_offset_table(2, 0, -1);
        break;
    case DI_2_HORZ_R: 
        ph_make_offset_table(2, -1, 0);
        break;
    case DI_2_VERT_B: 
        ph_make_offset_table(2, 0, 1);
        break;
    case DI_2_HORZ_L: 
        ph_make_offset_table(2, 1, 0);
        break;
    case DI_4_HORZ_R: 
        ph_make_offset_table(4, -1, 0, -2, 0, -3, 0);
        break;
    case DI_4_VERT_B: 
        ph_make_offset_table(4, 0, 1, 0, 2, 0, 3);
        break;
    case DI_4_HORZ_L: 
//        MessageBox(GetFocus(), "ph_make_offset_table(4, 1, 0, 2, 0, 3, 0);", (LPCTSTR) stats.ifName, MB_OK | MB_TOPMOST);
        ph_make_offset_table(4, 1, 0, 2, 0, 3, 0);
        break;
    case DI_4_VERT_T: 
        ph_make_offset_table(4, 0, -1, 0, -2, 0, -3);
        break;
    case DI_8_VERT_T_T: 
        ph_make_offset_table(8, 0, -1, 0, -2, 0, -3, 1, 0, 1, -1, 1, -2, 1, -3);
        break;
    case DI_8_HORZ_L: 
        ph_make_offset_table(8, 1, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7, 0);
        break;
    case DI_8_HORZ_R: 
        ph_make_offset_table(8, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7, 0);
        break;
    case DI_8_VERT_B: 
        ph_make_offset_table(8, 0, 1, 0, 2, 0, 3, 0, 4, 0, 5, 0, 6, 0, 7);
        break;
    case DI_8_VERT_T: 
        ph_make_offset_table(8, 0, -1, 0, -2, 0, -3, 0, -4, 0, -5, 0, -6, 0, -7);
        break;
    default:
        stats.dieConfig = DI_1_DIE;
        ph_make_offset_table(1);
        break;
    }
    
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_set_model(char *model)
{
    if (model == NULL) return false;
    
    stats.model = model;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

bool ph_get_site_xy(int probeSite, int *x, int *y)
{
    int vX, vY;
    if (!stats.siteData.getXYtranslation(probeSite, &vX, &vY)) return false;
    *x = stats.x + vX;
    *y = stats.y + vY;
    return true;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

const char *ph_get_kalos_home_dir(void)
{
    return (LPCTSTR) stats.kalos_home;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

const char *ph_get_kalos_nDuts(void)
{
    return (LPCTSTR) stats.siteData.getNumTesterSites();
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

const char *ph_get_equip_nDuts(void)
{
    return (LPCTSTR) stats.siteData.getNumEquipSites();
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

const char *ph_set_handler_id(char *str)
{
    int termLoc = -1;
    
    if (!str) return NULL;
    
    stats.handler_id = str;
    
    if ((termLoc = stats.handler_id.FindOneOf("\r\n")) >=0) stats.handler_id.SetAt(termLoc, (TCHAR)'\0');
    
    return (LPCTSTR) stats.handler_id;
}

/******************************************************************************\
*
*    FUNCTION:    def_if_config
*
*    PURPOSE:    
*    
*    INPUTS:        None
*
*    RETURNS:    K_OKAY or knet error code
*
*    REMARKS:    
*
*    EXAMPLE:    
*
\******************************************************************************/

int def_if_config(void) { return K_OKAY; }


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

char ph_directRSP(void)
{
    stats.accessGPIB();
    
    char ret;
    if (ibrsp(ph_GPIB_dev(), &ret) < 0) ret = 0;
    
    stats.releaseGPIB();
    
    return ret;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int ph_serial_poll(void)
{
    stats.accessGPIB();
    
    int ret;
    
    if (!gpibReady(ph_GPIB_dev())) { // ibwait check
        stats.releaseGPIB();
        return 0;  // Device not ready
    }
    
    char srq;
    
    if (!(ret = ibrsp(ph_GPIB_dev(), &srq) < 0)) ret = ((unsigned int)srq) & 0x00ff;

    stats.releaseGPIB();
    
    return ret;
}

int ph_gpibConfig(int option, int val)
{
    stats.accessGPIB();
    
    int ret = gpibConfig(ph_GPIB_dev(), option, val);
    
    stats.releaseGPIB();
    
    return ret;
}

BOOL ph_gpibReady(void)
{
    stats.accessGPIB();
    
    BOOL ret = gpibReady(ph_GPIB_dev());
    
    stats.releaseGPIB();
    
    return ret;
}

int ph_gpibWait(unsigned int flags)
{
    stats.accessGPIB();
    
    int ret = gpibWait(ph_GPIB_dev(), flags);
    
    stats.releaseGPIB();
    
    return ret;
}


/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

void clearGPIB_buffer(void)
{
    static int spoll;
    static char buf[2048];
    
    spoll = ph_directRSP();
    
    if (((spoll & SRQ_VALID) == SRQ_VALID)) {
        stats.accessGPIB();
        while (ph_directRSP() & SRQ_VALID);
        stats.releaseGPIB();
    }

    int breakout = 0;
    stats.accessGPIB();
    while ((gpibRead(ph_GPIB_dev(), buf, 2048)) > 0);
    stats.releaseGPIB();

    spoll = ph_directRSP();
    if (((spoll & SRQ_VALID) == SRQ_VALID)) {
        stats.accessGPIB();
        while (ph_directRSP() & SRQ_VALID);
        stats.releaseGPIB();
    }

}

unsigned int quickClearGPIB(void)
{
    static int spoll;
    static char buf[2048];
    
    stats.accessGPIB();
    
    char ret;
    ibrsp(ph_GPIB_dev(), &ret);
    
    ibclr(ph_GPIB_dev());
    stats.releaseGPIB();
    
    
    return ret;
    
    
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int phWrite(char *cmd)
{
    static char buf[2048];
    int ret;
    
    sprintf(buf, "%s%s", cmd, (LPCTSTR) stats.termStr);
    
    ret = gpibWrite(ph_GPIB_dev(), buf);
    
    return ret;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int phQuery(char *cmd, char *reply, int len)
{
    int ret;
    
    
    ret = phWrite(cmd);
    
    if (ret >= 0) ret = phRead(reply, len);
    
    return ret;
}

/******************************************************************************\
*
*    FUNCTION:
*
*    PURPOSE:
*    
*    INPUTS:
*
*    RETURNS:
*
*    REMARKS:
*
*    EXAMPLE:
*
\******************************************************************************/

int phRead(char *buf, int bufLen)
{
    static char *p;
    static int len;
    
    if ((len  = gpibRead(ph_GPIB_dev(), buf, bufLen)) < 0) return len;
    
    buf[len] = '\0';
    
    if ((p = strchr(buf, '\r')) != NULL) {
        *p = '\0';
        len = strlen(buf);
    }
    
    if ((p = strchr(buf, '\n')) != NULL) {
        *p = '\0';
        len = strlen(buf);
    }
    
    return len;
}

// ****************************************************************
//                        REQUIRED Device Library Exported Routines
// ****************************************************************

int kph_dlog_key_value(const char *key, const char *value)
{
    return (kph_dlog_key_value((char *)key, (char *)value));
}

int kph_dlog_key_value(char *key, char *value)
{
    STATIC_LOOKUP_UMSG slm;
    int ret = K_OKAY;
    
    slm.size = sizeof(slm);
    slm.type = UMSG_STATIC_LOOKUP;
    
    strncpy(slm.key, key, 32);
    strncpy(slm.value, value, 256);
    
    if ((ret = KWriteDatalogEx(&slm, slm.size)) != K_OKAY) ret = K_DEVICE_LIB_ERR;
    Sleep(10); // MilliSeconds
        
    return ret;
}

int ph_set_numWafers(int numWafers)
{
	char buf[32];

	sprintf(buf, "%02d", numWafers);

	kph_dlog_key_value("PROBE_WAFERS_REMAINING", buf);

    return numWafers;
}
    
void ph_set_WafersInLot(int numWafers)
{
	char buf[32];

	stats.nWafers = numWafers;
	sprintf(buf, "%02d", numWafers);

	kph_dlog_key_value("PROBE_WAFERS_IN_LOT", buf);
}
    


/******************************************************************************\
*
*    FUNCTION:    DLInitDevice
*
*    PURPOSE:    init settings and make sure device is listening
*    
*    INPUTS:        deviceSettings
*             struct defines num DUTs in tester environment, name and gpib PAD
*
*    RETURNS:    K_OKAY or knet error
*
*    REMARKS:    
*
*    EXAMPLE:    
*
\******************************************************************************/

int DLInitDevice (DI_DEVICE_SETTINGS *deviceSettings)
{
    stats.access();
    
    static char msg[] = "DLInitDevice";
    static bool first = true;
    
    
    if (first) {
		if (!k_compat_learn_library(&(stats.kVer))) return K_DEVICE_LIB_ERR; // Very first thing to do.

		stats.kpjFile    = KGetKpjFile();
	    stats.kpjConfig  = k_compat_GetKpjConfig();
	    stats.kpjSection = k_compat_GetKpjSelection();


		stats.kDutsPerMod = deviceSettings->PAD;
		if (!stats.kDutsPerMod)  stats.kDutsPerMod++; // Need to know the kalos dut count in case a
														// generic smf needs to be created.
		char myStr[2048];
		unsigned int dutsRatio = 1;

		if (ph_get_kpj_string("DUT_RATIO", myStr) == true) {
			char *p = strchr(myStr, ';');
			if (p) *p = '\0';
			int dpm =0;

			sscanf(myStr, "%u", &dpm);
			if (dpm > 0) dutsRatio = dpm;
		}

		stats.siteData.setTesterDutsPerMod(stats.kDutsPerMod);
		if (stats.kVer.Tester_Version == 2) stats.siteData.setDutsRatio(dutsRatio);

        if (i_ph_init() == false) { // This will init from the kalos_production.ini file
                                    // and the smf file at the start.
            stats.release();
            return K_DEVICE_LIB_ERR;
        }
        

        if (stats.kVer.Tester_Version == 1) {
            unsigned long kMask = (unsigned long)(deviceSettings->numDUTs);
            unsigned long mask = 0x01;
            int d, m;

			stats.dutZeroMemSize = 8;

			stats.kNumMods = 0;
            for (m = 0, mask = 0x01; m < 32; m++, mask <<= 1) {
                if (kMask & mask) {
					stats.kNumMods++;
                    for (d = 0; d < stats.kDutsPerMod; d++)
                        stats.siteData.ActivateTesterSite(m, d);
                }
            }
        }
        else { 
			stats.dutZeroMemSize = 64; // 32 is the max that Kalos uses, however the mask is 64
									   // to allow for high bits to be used for apps communications.

			stats.kNumMods = 0;
			_kph_dutMask dm(64); // For 144 modules by 8 sites, internal to kph


			k_compat_GetFPDutMask(dm, (unsigned long )deviceSettings->numDUTs, stats.kDutsPerMod);

            int s = 0, m = 0, d = 0, i = 0;
			
			for (s = 0; s < (KPH_MAX_SITES-1); s++) {
				if (dm.isSet(s)) {
					m = (int)s/stats.kDutsPerMod;
					if (((m > -1) && (m < 18)) ||
						((m > 31) && (m < 50)) ||
						((m > 63) && (m < 82)) ||
						((m > 95) && (m < 114))) {
					    d = (int)s%stats.kDutsPerMod;
					    i++;
				        stats.siteData.ActivateTesterSite(m, d);
					}
				}
			}
			stats.kNumMods = i / stats.kDutsPerMod;

			if ((stats.kVer.OS_major_Version > 2)) {
				dlWrapSize = 401; // For wafermap of 401 after release 2.3.x
			}
        }

        
#ifndef _EXPERIMENTAL_K18x_
        if (stats.siteData.serializeDutTest() && (stats.kNumMods > 2)) { // Extend sites only allowed for 2 modules
            MessageBox( GetFocus(), "ERROR: Extended site (8 dut) test only allowed on a maximum of 2 modules",
                (LPCTSTR) stats.ifName, MB_OK | MB_SYSTEMMODAL);
            stats.release();
            return K_DEVICE_LIB_ERR;
        }
#endif

        if (!stats.siteData.testerSmfSites()) { // NO ACTICE MODULES! RETURN FAIL
            MessageBox( GetFocus(), "ERROR: NO ACTIVE KALOS MODULES FOUND",
                (LPCTSTR) stats.ifName, MB_OK | MB_SYSTEMMODAL);
            stats.release();
            return K_DEVICE_LIB_ERR;
        }

        
        int ret = K_OKAY;

        if (!initialize_ph()) ret = K_DEVICE_LIB_ERR; // Call the user dll initialize if it exists.
        first = false;
        stats.release();
        return ret;
    }
    
    
    if (stats.devIF_initialized == false) {
        int ret = 0;
        switch (stats.ifType) {
        case DI_IF_SIMULATION :
            ret = 1;
            break;
        case DI_GPIB :
            ret = i_init_gpib();
            break;
        case DI_RS_232 :
            ret = i_init_rs232();
            break;
        case DI_TTL :
            ret = i_init_ttl();
            break;
        default : ret = 1; // Need message box here to say skipped, do later.
        }
        if (ret > 0) stats.devIF_initialized = true;
        else {
            stats.release();
            return K_DEVICE_LIB_ERR;
        }
    }
    
    stats.eow = false;
    stats.serializeIt = false;
    stats.sitesFailed = false;
    
    start_ph(); // Start button has been pressed so call user start routine.

    // This resets all to a new lot condition. This includes reseting the site mapping
	// so call BEFORE sending the SITE_MAP_UMSG data.

    // if (stats.updateDevInfo) {
		if (!ph_set_new_device()) {
			int ret = K_DEVICE_LIB_ERR;
			stats.release();
			return ret;
		}
    // }

	// Send the smf info over the dlog stream.

	int nSites = stats.siteData.getMaxSites();
	int s, m, d;
    SITE_MAP_UMSG smm;
    
    smm.type = UMSG_SITE_MAP;
    smm.size = sizeof(SITE_MAP_UMSG);

	for (s = 0; s < nSites; s++) {
		if (stats.siteData.getModAndDut(s, &m, &d)) {
			smm.module = m;
			smm.dut = d;
			smm.site = s;
			
			if (KWriteDatalogEx(&smm, smm.size) != K_OKAY) {
				int ret = K_DEVICE_LIB_ERR;
				stats.release();
				return ret;
			}
			Sleep(20); // 20ms to slow down KWrite so no write clash happens.
		}
	}
       

	stats.setSerDut = false; // Reset serializer
	stats._serDUTready.zero();
    
    stats.release();
    return K_OKAY;
} // end DLInitDevice

  /******************************************************************************\
  *
  *    FUNCTION:    ph_set_new_device
  *
  *    PURPOSE:     Write the device library information to the datalogger.
  *    
  *    INPUTS:      
  *
  *    RETURNS:     true/false status of write
  *
  *    REMARKS:    
  *
  *    EXAMPLE:    
  *
  \******************************************************************************/

void ph_autoDevUpdate(bool autoDev)
{
	stats.updateDevInfo = autoDev;
}

bool ph_set_new_device(void)
{
	  LOAD_DEVICE_LIB_MSG ldlm;
	  
	  ldlm.type = MSG_LOAD_DEVICE_LIB;
	  ldlm.size = sizeof(LOAD_DEVICE_LIB_MSG);
	  
	  
	  ldlm.dev_info.type = stats.type;
	  strcpy(ldlm.dev_info.model, (LPCTSTR) stats.model);
	  ldlm.dev_info.testMode = stats.testMode;
	  ldlm.dev_info.ifType = stats.ifType;
	  
	  // Need to fill in the following information from the prober itself
	  
	  ldlm.dev_info.flat = stats.waferFlat;
	  ldlm.dev_info.origin = stats.waferOrigin;
	  ldlm.dev_info.waferSize = stats.waferSize;
	  ldlm.dev_info.indexX = stats.dieSizeX; // um, this is wrong, need to find the index value!
	  ldlm.dev_info.indexY = stats.dieSizeY; // um, this is wrong, need to find the index value!
	  ldlm.dev_info.dieConfig = stats.dieConfig;
	  ldlm.dev_info.hotChuckTemp = stats.chuckTemp; // deg C
	  ldlm.dev_info.nDuts = stats.siteData.getNumEquipSites();  // 0 indicates unknown
	  
	  //    pDevInfo->nWafers = MAX_WAFERS_TESTED;   // added for debugging purposes
	  ldlm.dev_info.nWafers = stats.nWafers;   // added for debugging purposes
	  
	  if (KWriteDatalogEx(&ldlm, ldlm.size) != K_OKAY) {
		  return false;
	  }
	  Sleep(20); // 20ms to slow down KWrite so no write clash happens.
	  
	  if (stats.type == DI_PROBER) {
		  if ((stats.kVer.Tester_Version == 1) || (stats.kVer.OS_major_Version > 9)) {
			  //					KSetProberXYOffset(stats.wMap.xOffset, stats.wMap.yOffset);
			  
			  HWND hWnd = FindWindow(NULL, "Wafermap Application");
			  
			  if (hWnd != NULL) { // On K1, restart the wafermap application.
				  SendMessage(hWnd, WM_CLOSE, 0, 0); // Send waits until completion.
				  stats.ignoreSetMask = true;
				  // Start a new wafermap application.
				  _spawnlp(_P_NOWAIT, "EzWmap", "EzWmap", NULL);
			  }
		  }
		  else if ((stats.kVer.Tester_Version == 2) || (stats.kVer.OS_major_Version > 2)) {
			  //					KSetProberXYOffset(stats.wMap.xOffset, stats.wMap.yOffset);
			  // Need new update wafermap function here.
			  // k_whatever_sets_the_wafermap()
			  k_compat_SendWaferMaskReady();
		  }
	  }

#ifdef _SWITCH_DEV_INFO_TO_INIT_

#ifndef KPH_PRE18X
      
      AUTO_DECREMENT_UMSG adm;
      
      adm.size = sizeof(adm);
      adm.type = UMSG_AUTO_DECREMENT;
      
      adm.autoDec = -stats.siteData.gethBinDec();
      
      if (KWriteDatalogEx(&adm, adm.size) != K_OKAY) {
                  return false;
      }
      
#endif KPH_PRE18X
      
      
      kph_dlog_key_value("handler_id", stats.handler_id);
#if 0
      kph_dlog_key_value("card_type", stats.card_type);
      kph_dlog_key_value("card_id", stats.card_id);
      kph_dlog_key_value("loadboard_type", stats.loadboard_type);
      kph_dlog_key_value("loadboard_id", stats.loadboard_id);
      kph_dlog_key_value("dib_type", stats.dib_type);
      kph_dlog_key_value("dib_id", stats.dib_id);
      kph_dlog_key_value("cable_id", stats.cable_id);
      kph_dlog_key_value("contactor_type", stats.contactor_type);
      kph_dlog_key_value("contactor_id", stats.contactor_id);
      kph_dlog_key_value("laser_type", stats.laser_type);
      kph_dlog_key_value("laser_id", stats.laser_id);
      kph_dlog_key_value("extra_type", stats.extra_type);
      kph_dlog_key_value("extra_id", stats.extra_id);
#endif
      
      
      if (stats.type != DI_PROBER) { // We need to send the lotname
          // as the wafer is only sending this at the mo
          stats.lotname = KGetLotNum();
          kph_dlog_key_value("lotname", stats.lotname);
      }
      
/*      
      CString settings_file = KGetKpjFile();
      int len;
      
      if ((len = settings_file.GetLength()) > 0) {
          SETTINGS_FILE_UMSG kpsm;
          
          kpsm.size = sizeof(kpsm);
          kpsm.type = UMSG_SETTINGS_FILE;
          
          if (len < MAX_TRANS_SIZE) { // Will implement larger sizes later
              strcpy(kpsm.settings_file, (LPCTSTR) settings_file);
              if (KWriteDatalogEx(&kpsm, kpsm.size) != K_OKAY) {
                  return false;
              }
          }
      }
*/

	  kph_dlog_key_value("kpj_file", stats.kpjFile);
	  kph_dlog_key_value("kpj_config", stats.kpjConfig);
	  kph_dlog_key_value("kpj_selection", stats.kpjSection);

#endif
	  
	  stats.updateDevInfo = false;
	  return true;
  }
  /******************************************************************************\
  *
  *    FUNCTION:    DLGetDeviceInfo
  *
  *    PURPOSE:    Fill in device info struct for use in knet
  *    
  *    INPUTS:        devInfo : pointer to DI_DEVICE_INFO struct
  *
  *    RETURNS:    K_OKAY
  *
  *    REMARKS:    
  *
  *    EXAMPLE:    
  *
  \******************************************************************************/
  
int DLGetDeviceInfo(DI_DEVICE_INFO *pDevInfo)
  {
      
      stats.access();
      
      int ret = K_OKAY;
      static char msg[] = "DLGetDeviceInfo";
      
      pDevInfo->type = stats.type;
      strcpy(pDevInfo->model, (LPCTSTR) stats.model);
      pDevInfo->testMode = stats.testMode;
      pDevInfo->ifType = stats.ifType;
      
      // Need to fill in the following information from the prober itself
      
      pDevInfo->flat = stats.waferFlat;
      pDevInfo->origin = stats.waferOrigin;
      pDevInfo->waferSize = stats.waferSize;
      pDevInfo->indexX = stats.dieSizeX; // um, this is wrong, need to find the index value!
      pDevInfo->indexY = stats.dieSizeY; // um, this is wrong, need to find the index value!
      pDevInfo->dieConfig = stats.dieConfig;
      pDevInfo->hotChuckTemp = stats.chuckTemp; // deg C
      pDevInfo->nDuts = stats.siteData.getNumEquipSites();  // 0 indicates unknown
      
      
      //    pDevInfo->nWafers = MAX_WAFERS_TESTED;   // added for debugging purposes
      pDevInfo->nWafers = stats.nWafers;   // added for debugging purposes

#ifndef _SWITCH_DEV_INFO_TO_INIT_      

#ifndef KPH_PRE18X
      
      AUTO_DECREMENT_UMSG adm;
      
      adm.size = sizeof(adm);
      adm.type = UMSG_AUTO_DECREMENT;
      
      adm.autoDec = -stats.siteData.gethBinDec();
      
      if (KWriteDatalogEx(&adm, adm.size) != K_OKAY) {
          ret = K_DEVICE_LIB_ERR;
          stats.release();
          return ret;
      }
      
#endif KPH_PRE18X
      
      
      kph_dlog_key_value("handler_id", stats.handler_id);
#if 0
      kph_dlog_key_value("card_type", stats.card_type);
      kph_dlog_key_value("card_id", stats.card_id);
      kph_dlog_key_value("loadboard_type", stats.loadboard_type);
      kph_dlog_key_value("loadboard_id", stats.loadboard_id);
      kph_dlog_key_value("dib_type", stats.dib_type);
      kph_dlog_key_value("dib_id", stats.dib_id);
      kph_dlog_key_value("cable_id", stats.cable_id);
      kph_dlog_key_value("contactor_type", stats.contactor_type);
      kph_dlog_key_value("contactor_id", stats.contactor_id);
      kph_dlog_key_value("laser_type", stats.laser_type);
      kph_dlog_key_value("laser_id", stats.laser_id);
      kph_dlog_key_value("extra_type", stats.extra_type);
      kph_dlog_key_value("extra_id", stats.extra_id);
#endif
      
      
      if (stats.type != DI_PROBER) { // We need to send the lotname
          // as the wafer is only sending this at the mo
          stats.lotname = KGetLotNum();
          kph_dlog_key_value("lotname", stats.lotname);
      }
      
      
      CString settings_file = KGetKpjFile();
      int len;
      
      if ((len = settings_file.GetLength()) > 0) {
          SETTINGS_FILE_UMSG kpsm;
          
          kpsm.size = sizeof(kpsm);
          kpsm.type = UMSG_SETTINGS_FILE;
          
          if (len < MAX_TRANS_SIZE) { // Will implement larger sizes later
              strcpy(kpsm.settings_file, (LPCTSTR) settings_file);
              if (KWriteDatalogEx(&kpsm, kpsm.size) != K_OKAY) {
                  ret = K_DEVICE_LIB_ERR;
                  stats.release();
                  return ret;
              }
          }
      }

	  kph_dlog_key_value("kpj_file", stats.kpjFile);
	  kph_dlog_key_value("kpj_config", stats.kpjConfig);
	  kph_dlog_key_value("kpj_selection", stats.kpjSection);

      
#endif

      stats.release();
      return ret;
      
  }
  
  
  /******************************************************************************\
  *
  *    FUNCTION:    DLDevReady
  *
  *    PURPOSE:    wait up to one second for device to be ready for testing
  *    
  *    INPUTS:        pDUT_mask
  *             pointer to DUT_MASK struct which is set to indicate which devices to test
  *
  *    RETURNS:    pDUT_mask, DUTs available for testing, and return code of K_OKAY or knet error
  *
  *    REMARKS:    the returned DUT mask indicates which devices are ready to test
  *           in most cases, DUT mask will be 0 to indicate no devices ready to test
  *           the prober will indicate all DUT sites ready to test after DLSendBinInfo
  *           has been sent results for all DUT sites and indexed to next die location
  *
  *    EXAMPLE:    
  *
  \******************************************************************************/
  
  DEV_EVENT DLDevReady (DUT_MASK *pDUT_mask)
  {
      
      stats.access(); // get exclusive access to Multisite mutex
      static char msg[] = "DLDevReady";

	  DEV_EVENT devEvt = mutLock_DevReady (pDUT_mask);

	  stats.release();

	  return devEvt;
  }

      
DEV_EVENT mutLock_DevReady (DUT_MASK *pDUT_mask)
{
      
      static char msg[] = "DLDevReady";
      
      static DEV_EVENT serLoc = DEV_START_OF_LOT;
      DEV_EVENT ret = DEV_NOT_READY;
      int i;
      static int equipActiveSites[KPH_MAX_SITES];
      static bool activeSites = false;


      // Do this before return DEV_NOT_READY inTest check
      // as otherwise we get phantom starts.

	  _kph_dutMask pDUT(pDUT_mask->dut_bits, stats.dutZeroMemSize);
      //DUT_ZERO(pDUT_mask);  // init return value to "0 devices ready to test"
	  pDUT.zero();
      
      if (stats.siteData.isTesting() == true) {
		  if (stats.siteData.serializeDutTest()) { // Then need to check if 
			  // need to bin for next site on module
			  // pDUT_mask contains the last modules set to test.
			  if (stats.setSerDut) {
				  pDUT = stats._serDUTready;
				  ret = DEV_READY;
		          stats._serDUTready.zero();
				  stats.setSerDut = false; // Only allow one test start per dut.
			  }
			  else ret = DEV_NOT_READY;
			  return ret;
		  }
		  else if (stats.m_chkDuts.size() > 0) {
			  // Must check for multiDut ratio settings now.
			  // GIL EDIT HERE
			  int d, s, ts;
			  unsigned int cMod, mMod;
			  ui2uiMap::iterator iter;
			  for (iter = stats.m_chkDuts.begin(); iter != stats.m_chkDuts.end(); iter++) {
				  mMod = iter->first;
				  cMod = iter->second;

				  stats.siteData.setRatioModIsTesting(cMod);

				  for (d = 0; d < stats.kDutsPerMod; d++) {
					  if (stats.siteData.isActive(cMod, d)) {
						  s = stats.siteData.getSite(mMod, d); // Translate module down
						  if (stats.siteData.equipSite2testerSite(s, &ts)) {
							  pDUT.set(ts);
						  }
					  }
				  }


			  }
			  stats.m_chkDuts.clear();

			  return ret;
		  }
		  else {
              Sleep(1);
              return DEV_NOT_READY;
		  }
      }

	  if (stats.inYieldAlarm) return DEV_NOT_READY;
      
      if (stats.serializeIt == false) {
          int i;
          activeSites = false;
          for (i = 0; i < KPH_MAX_SITES; i++) equipActiveSites[i] = 0;
    	  stats.siteData.clearActiveTestSites();
	      ret = (DEV_EVENT) DevReady(stats.siteData.getNumEquipSites(), equipActiveSites);
          for (i = 0; i < stats.siteData.getNumEquipSites(); i++) {
              if (equipActiveSites[i] > 0) {
                  activeSites = true;
                  break;
              }
          }
      }
      else ret = serLoc;
      
      if (ret == DEV_NOT_READY) {
          stats.serializeIt = false;
          return ret;
      }
      
      stats.eow = false;
      
      if ((ret == DEV_WAFER_ALIGNMENT_ERROR) ||
          (ret == DEV_COMM_ERROR)) {
          stats.serializeIt = false;
          for (i = 0; i < stats.siteData.getNumEquipSites(); i++) equipActiveSites[i] = -1;
          activeSites = false;
          return ret;
      }
      
      
      if (ret == DEV_START_OF_LOT) {
          stats.inLot = true;
          stats.inWafer = false;
          if (activeSites == true) {
              stats.serializeIt = true;
              serLoc = DEV_READY;
              return ret;
          }
      }
      
      
      else if ((ret == DEV_READY) || (ret == DEV_START_OF_WAFER)) {
          if (stats.type == DI_PROBER) {
              if (stats.inLot == false) {
                  serLoc = DEV_START_OF_WAFER;
                  stats.serializeIt = true;
                  stats.inLot = true;
                  i_ph_send_origin();
                  return DEV_START_OF_LOT;
              }
              else if (stats.inWafer == false) {
                  if (activeSites == true) {
                      serLoc = DEV_READY;
                      stats.serializeIt = true;
                  }
                  stats.inWafer = true;
                  i_ph_send_origin();
				  Sleep(1000); // 1 Second wait to slow down start of lot, start of wafer combo
                  return DEV_START_OF_WAFER;
              }
          }
          else if (stats.inLot == false) {
              stats.inLot = true;
              if (activeSites == true) {
                  serLoc = DEV_READY;
                  stats.serializeIt = true;
              }
              return DEV_START_OF_LOT;
          }
      }
      
      else if (ret == DEV_END_OF_WAFER) {
          if (stats.inWafer == false) {
              stats.serializeIt = false;
              return DEV_NOT_READY;
          }
          else {
              stats.inWafer = false;
              stats.serializeIt = false;
              stats.eow = true;
              stats.wMap.useWaferMap = true; // Use the learned wafermap on next wafer.
              
              return DEV_END_OF_WAFER;
          }
      }
      
      else if (ret == DEV_END_OF_LOT) {
          if (stats.inLot == false) {
              stats.serializeIt = false;
              return DEV_NOT_READY;
          }
          else if (stats.inWafer == true) {
              stats.inWafer = false;
              stats.serializeIt = true;
              serLoc = DEV_END_OF_LOT;
              stats.wMap.useWaferMap = true; // Use the learned wafermap on next wafer in new lot.
              return DEV_END_OF_WAFER;
          }
          else {
              stats.inLot = false;
              stats.serializeIt = false;
			  Sleep(1000); // 1 Second wait to slow down end of wafer, end of lot combo
              return DEV_END_OF_LOT;
          }
      }
      //
      //
      // Once we get to this point, all the serialization of the order of events
      // should be completed, therefore turn off serialization for the next time
      // DLDevReady is called.
      //
      stats.serializeIt = false;
      
      if (activeSites == false) {
          return DEV_NOT_READY;
      }
      

      int ts, d;

	  if (stats.siteData.serializeDutTest()) {
		  memset(stats.kModMasks, 0, (sizeof(unsigned char)*KPH_MAX_MODS));
	  }


	  if ((stats.type == DI_PROBER) &&  stats.wMap.useDieTypeData) {
		// Then mod the onWafer codes depending on the switches.
		// remove the skip sites before checking the active tester sites.
		  int x, y;

          for (i = 0; i < stats.siteData.getNumEquipSites(); i++) {
              if (equipActiveSites[i] > 0) {
			    if (stats.siteData.getXYtranslation(i, &x, &y)) {
					x += stats.x;
					y += stats.y;
					// Now we have the x/y, let's check the skip/retest status.
					dieTypeData *dType;
					dType = (dieTypeData *) stats.wMap.getXYdata(x, y);

					if (dType) {
						if (stats.wMap.onlyRetest && (dType->dieType != MD_RETEST)) {
							stats.skipDie(i, stats.wMap.noRetestBin, stats.wMap.noRetestBin);
							equipActiveSites[i] = 0; // Skipped
						}
						else if ((dType->dieType == MD_SKIP) || (dType->dieType == MD_NO_TEST)) {
							stats.skipDie(i, dType->defaultBin, dType->defaultBin);
							equipActiveSites[i] = 0; // Skipped
						}
					}
					else if (stats.wMap.waferMapLocked) { // Locked wafermap and out of bound die, so skip.
						stats.skipDie(i, ph_ErrorBin(), ph_ErrorBin());
						equipActiveSites[i] = 0; // Skipped
					}
				}
              }
          }
	  }


      for (i = 0; i < stats.siteData.getNumEquipSites(); i++) {
          if (equipActiveSites[i] > 0) {
              if (stats.siteData.activateEquipSite(i)) {
                  if (stats.siteData.equipSite2testerSite(i, &ts)) {
					  pDUT.set(ts);
    				  if (stats.siteData.serializeDutTest()) {
						  if ((d = stats.siteData.getDut(i)) > -1) {
							  stats.kModMasks[ts] |= (1<<d);
						  }
					  }
				  }
              }
          }
      }

	  // Need to check ratio and verify low high module over laps.

	  if (stats.siteData.DutRatio() == 2) 
	  {
		  int numDuts = stats.siteData.getNumDutsPerMods();

		  int scanBits = 128 * numDuts;

		  int lowBitIdx = 0, highBitIdx = scanBits, hiLoIdx = (scanBits*2);

		  int j, k;
		  bool lowCheck = false, highCheck = false;
		  bool PBCheck = false;//JR
		  for (i = 0, j = 0; i < 128; i++, j+= numDuts)
		  {

			  for (k = 0; k < numDuts; k++) 
			  {
			  PBCheck |= pDUT.isSet(j+k) && pDUT.isSet(j+k+scanBits);
			  }
			  if(!PBCheck)//if only nonshared low and high duts, then 1 pass binning
			  {
				  stats.siteData.setRatioModIsTesting(i+128);
			  }

/* change AG code
			  lowCheck = pDUT.isSet(j);
			  highCheck = pDUT.isSet(j+scanBits);
			  for (k = 1; k < numDuts; k++) 
			  {
				  lowCheck = (pDUT.isSet(j+k) || lowCheck);
				  highCheck = (pDUT.isSet(j+k+scanBits) || highCheck);
			  }

			  if (!lowCheck && highCheck) {
				  // If none of the low duts are set, and the upper duts are set, then it is one pass testing
				  stats.siteData.setRatioModIsTesting(i+128);
			  }
*/
		  }
//set start mask  //JR		  
		  for (i = 0; i < scanBits; i++) {//check  all low duts//JR
			  if (!pDUT.isSet(i) && pDUT.isSet(i+scanBits))  //if no lowdut, but hidut //JR
			  {
				  pDUT.set(i);//mux hidut into low dut for send start of test!!//JR
				  pDUT.set(i+hiLoIdx);//768//JR
			  }
		  }
	  }



      stats.sitesFailed = false;

	  if ((stats.kVer.Tester_Version == 1) && stats.siteData.isTesting() && stats.siteData.serializeDutTest()) {
		  k_compat_update_wafer_info();
	  }

	  // We must check that we did not skip all die before this test, otherwise
	  // we would double bin a location.
      if (!stats.siteData.isTesting()) { // No on-site devices
//          DUT_ZERO(pDUT_mask);
		  pDUT.zero();
          // All the info in the arrays are currently marked invalid, this send bin
          // is called to index the parts as none of the active sites on the prober/handler
          // reference an active module, although this should not happen under normal operation,
          // this can happen if a module goes down.
          //
          if (ret == DEV_READY) { 
              SendBinInfo(stats.siteData.getNumEquipSites(), 
                stats.siteData.getActiveTestSites(),
                stats.siteData.getPassFail(),
                stats.siteData.getHardBins(),
                stats.siteData.getSoftBins());
          }
          
          activeSites = false;
          stats.serializeIt = false;
          
          ret = DEV_NOT_READY;
      }

      
      return ret;
}

bool PROBER_HANDLER_DLL_STATS::skipDie(int site, int hBin, int sBin)
{
	// Must activate the site first.
	siteData.activateEquipSite(site);
	int mod, dut;

	siteData.getModAndDut(site, &mod, &dut);

	siteData.endTest(mod, dut, false, hBin, sBin);

	return true;
}


/******************************************************************************\
*
*    FUNCTION:    DLSendBinInfo
*
*    PURPOSE:    Indicate Marking of die:  M p/f CR LF
*               p/f is the bit pattern 0100xxxx FAIL=1, PASS=0
*                bit positions 4 3 2 1 correspond to DUT locations 4 3 2 1 
*    
*    INPUTS:        pResult
*             result struct passed from target
*
*    RETURNS:    K_OKAY or knet error
*
*    REMARKS:    
*
*    EXAMPLE:    
*
\******************************************************************************/


/******************************************************************************\
*
\******************************************************************************/

void kph_terminate(void)
{
    
    if (stats.siteData.isTesting()) { // Need to send the bin info so as to release the handler/prober
        
        stats.siteData.forceEndAllTests(ph_ErrorBin(), ph_ErrorBin());

        SendBinInfo(stats.siteData.getNumEquipSites(), 
                stats.siteData.getActiveTestSites(),
                stats.siteData.getPassFail(),
                stats.siteData.getHardBins(),
                stats.siteData.getSoftBins());
    }
}

/******************************************************************************\
*
\******************************************************************************/


int DLSendBinInfo (RESULT_PKT *pResult)
{   
    stats.access(); // get exclusive access to Multisite mutex
    static b = false;

    static char msg[] = "DLSendBinInfo";
    
    
    if (stats.siteData.isTesting() == false) {
        stats.release();  // must release mutex when done
        return K_OKAY;   // don't send bin info until all DUTs received
    }
    
    if (pResult->result != PASS) stats.sitesFailed = true;

    b = stats.siteData.endTest(pResult->moduleId, 
                           pResult->dutNum, 
                           (pResult->result == PASS),
                           pResult->hardbin,
                           pResult->softbin);

	unsigned int nextMod = 0;
	if (stats.siteData.checkRatioSwitch(pResult->moduleId, nextMod)) {
		stats.m_chkDuts[pResult->moduleId] = nextMod;
	}

	if (stats.siteData.serializeDutTest()) { 
		  // Need to check the serializer mask now.
//		DUT_ZERO(stats.serDUTready);
		if (!stats.siteData.modFinishedTest()) {
//			DUT_SET(pResult->moduleId, stats.serDUTready);
			stats._serDUTready.set(pResult->moduleId);
			stats.setSerDut = true;
		}
//		else stats.setSerDut = false;
	}


	if (!b) {
        stats.release();  // must release mutex when done
        return K_OKAY;   // don't send bin info until all DUTs received
    }
    
    //
    // bin out devices
    //

    SendBinInfo(stats.siteData.getNumEquipSites(), 
                stats.siteData.getActiveTestSites(),
                stats.siteData.getPassFail(),
                stats.siteData.getHardBins(),
                stats.siteData.getSoftBins());
    
    
    stats.sitesFailed = false;
    stats.serializeIt = false;


	int ret = K_OKAY;
	
	if (stats.bufferedAlarm) {
	    ret = pia_SetAlarm();
	  	stats.inYieldAlarm = true;
		stats.bufferedAlarm = false;
	}
    
    stats.release();
    
    return ret;
    
} // SendBinInfo


// ****************************************************************
//                        OTHER Device Library Exported Routines
// ****************************************************************



/******************************************************************************\
*
*    FUNCTION:    DLGetXY
*
*    PURPOSE:    Get the X-Y coordinates of current die
*    
*    INPUTS:        dut is which site
*
*    RETURNS:    x and y coordinates of current die
*
*    REMARKS:    
*
*    EXAMPLE:    
*
\******************************************************************************/

int DLGetXY(int dut, int *x, int *y)
{
    stats.access();
    
    static char msg[] = "DLGetXY";
    int xt, yt;
    static int first = 1;
    static int mTable[KPH_MAX_SITES];
    static int dTable[KPH_MAX_SITES];

    *x = 0;
    *y = 0;
    

    // first need to calculate the real site.
    if (first) {
        if (stats.kVer.Tester_Version == 1) {
			int kSite;

			for (kSite = 0; kSite < KPH_MAX_SITES; kSite++) {
				mTable[kSite] = (int)(kSite/stats.kDutsPerMod);
				dTable[kSite] = kSite%stats.kDutsPerMod;
			}
		}
        else { // Dont know how k2 plans to do this
			int kSite;

			for (kSite = 0; kSite < KPH_MAX_SITES; kSite++) {
				mTable[kSite] = (int)(kSite/stats.kDutsPerMod);
				dTable[kSite] = kSite%stats.kDutsPerMod;
			}
        }
        first = 0;
    }

    if (stats.type != DI_PROBER) {
		*x = mTable[dut]; *y = dTable[dut];
		stats.release();
		return K_OKAY;
	}

	int site = stats.siteData.getSite(mTable[dut], dTable[dut]);

    if (!stats.siteData.getXYtranslation(site, &xt, &yt)) {
        stats.release();
        return K_DEV_ARG_ERROR;
    }
    
    
    *x = (stats.x + xt);
    
    *y = (stats.y + yt);
    

    stats.wMap.setXY(*x, *y, site);
    
    
    stats.release();
    return K_OKAY;
    
} // end DLGetXY

  /******************************************************************************\
  *
  *    FUNCTION:    DLChuckUp
  *
  *    PURPOSE:    Move the chuck to the up position
  *    
  *    INPUTS:        None
  *
  *    RETURNS:    K_OKAY or knet error code
  *
  *    REMARKS:    
  *
  *    EXAMPLE:    
  *
\******************************************************************************/

int DLChuckUp(void)
{
    stats.access();
    static char msg[] = "DLChuckUp";
    int ret;
    
    ret = pia_ChuckUp();
    
    stats.release();
    return ret;
    
} // end DLChuckUp

/************************ Default pointer function ****************************/

int def_ChuckUp(void) { return K_OKAY; }

/******************************************************************************\
*
*    FUNCTION:    DLChuckDown
*
*    PURPOSE:    Move the chuck to the down position
*    
*    INPUTS:        None
*
*    RETURNS:    K_OKAY or knet error code
*
*    REMARKS:    
*
*    EXAMPLE:    
*
\******************************************************************************/
int DLChuckDown(void)
{
    stats.access();
    static char msg[] = "DLChuckDown";
    int ret;
    
    ret = pia_ChuckDown();
    
    stats.release();
    return ret;
    
} // end DLChuckDown

/************************ Default pointer function ****************************/

int def_ChuckDown(void) { return K_OKAY; }

/******************************************************************************\
*
*    FUNCTION:    DLLoadWafer
*
*    PURPOSE:    Load and align wafer
*    
*    INPUTS:        None
*
*    RETURNS:    K_OKAY or knet error code
*
*    REMARKS:    
*
*    EXAMPLE:    
*
\******************************************************************************/
int DLLoadWafer(void)
{
    stats.access();
    static char msg[] = "DLLoadWafer";
    int ret;
    
    ret = pia_LoadWafer();
    
    stats.release();
    return ret;
    
} // end DLLoadWafer

/************************ Default pointer function ****************************/

int def_LoadWafer(void) { return K_OKAY; }

/******************************************************************************\
*
*    FUNCTION:    DLSetXY
*
*    PURPOSE:    Move to X-Y position
*    
*    INPUTS:        None
*
*    RETURNS:    K_OKAY or knet error code
*
*    REMARKS:    
*
*    EXAMPLE:    
*
\******************************************************************************/
int DLSetXY(int x, int y)
{
    stats.access();
    static char msg[] = "DLSetXY";
    int ret;
	int xx = x, yy = y;
    
    if (stats.xy_originSet) {
		xx += stats.Xorigin;
		yy += stats.Yorigin;
    }
    else if (stats.presetSet) {
		xx += stats.presetX;
		yy += stats.presetY;
    }



    ret = pia_SetXY(xx, yy);
    
    stats.release();
    return ret;
    
} // end DLSetXY

/************************ Default pointer function ****************************/

int def_SetXY(int x, int y) { return K_OKAY; }

/******************************************************************************\
*
*    FUNCTION:    DLUnloadWafer
*
*    PURPOSE:    Unload wafer from chuck
*    
*    INPUTS:        None
*
*    RETURNS:    K_OKAY or knet error code
*
*    REMARKS:    
*
*    EXAMPLE:    
*
\******************************************************************************/
int DLUnloadWafer(void)
{
    stats.access();
    
    static char msg[] = "DLUnloadWafer";
    int ret;
    
    ret = pia_UnloadWafer();
    
    stats.release();
    
    return ret;
    
} // end DLUnloadWafer

/************************ Default pointer function ****************************/

int def_UnloadWafer(void) { return K_OKAY; }

/******************************************************************************\
*
*    FUNCTION:    DLGetWaferMask
*
*    PURPOSE:    return a pointer to a wafer mask in Kalos text format
*    
*    INPUTS:        None
*
*    RETURNS:    K_OKAY or knet error code
*
*    REMARKS:    
*
*    EXAMPLE:    
*
\******************************************************************************/
WAFER_MASK *DLGetWaferMask(void)
{
    stats.access();
    bool returnMask = false;
	int offsetXYloc = 0;

	static bool setProberXYOffset = (((stats.kVer.Tester_Version == 2) || ((stats.kVer.Tester_Version == 1) && (stats.kVer.OS_major_Version > 9))) ? true : false);
    
    static char msg[] = "DLGetWaferMask - setting to dlWafMask";
        
    
    if (stats.wMap.useWaferMap == true) { // Copy the new waferMap first.
        int start_x, end_x, start_y, end_y, trans_x, trans_y, i, j, site;
        
        start_x = stats.wMap.get_min_x();
        start_y = stats.wMap.get_min_y();
        end_x = stats.wMap.get_max_x() + 1; // To allow < comp in for loop
        end_y = stats.wMap.get_max_y() + 1; // To allow < comp in for loop
        
        if (((end_x - start_x) > dlWrapSize) ||
            ((end_y - start_y) > dlWrapSize)) {
            stats.release();
            return (WAFER_MASK *) NULL;
        }
        
        // zero the current map to be on the safe side.
        
        memset(dlWafMask, 0, KPH_WAFER_MASK_SIZE);
        
        
		dieTypeData *dType;
		char dieCh = '.';
        for (i = start_y, trans_y = 0; i < end_y; i++, trans_y++) {
            for (j = start_x, trans_x = 0; j < end_x; j++, trans_x++) {
				offsetXYloc = (trans_y * dlWrapSize) + trans_x;
				if (stats.wMap.useDieTypeData) {
					dType = (dieTypeData *) stats.wMap.getXYdata(j, i);
					if (dType) {
						switch (dType->dieType) {
						case MD_TEST: dieCh = '1'; break;
						case MD_SKIP: dieCh = 'S'; break;
						default: dieCh = '.';
						}
					}
					else dieCh = '.';
					dlWafMask[offsetXYloc] = dieCh;
				}
				else {
					if (stats.wMap.get_xy_site(j, i, &site) == true) dlWafMask[offsetXYloc] = '1';
					else dlWafMask[offsetXYloc] = '.';
				}
            }
        }
        stats.wMap.updateOffset();
        
        if (setProberXYOffset) KSetProberXYOffset(stats.wMap.xOffset, stats.wMap.yOffset);

        returnMask = true;
    }
    else if ((stats.dieSizeSet) && (stats.wafSizeSet)) {
        memset(dlWafMask, 0, KPH_WAFER_MASK_SIZE);
        int xSpan = ((int)(stats._wafSize/stats.dieSizeX))+1;
        int ySpan = ((int)(stats._wafSize/stats.dieSizeY))+1;
        int i, j;
        
        double rad = stats._wafSize/2;
        double a = -(rad-(stats.dieSizeY/2)), b = -(rad-(stats.dieSizeX/2)), c = 0.0;
        for (i=0; i<ySpan; i++, a += stats.dieSizeY) {
            b = -(rad-(stats.dieSizeX/2));
            for (j=0; j<xSpan; j++, b+= stats.dieSizeX) {
                
                c = sqrt((a*a) + (b*b));
                
//                if (c < rad) dlWafMask[i][j] = '1';
//                else dlWafMask[i][j] = '.';
				offsetXYloc = (i * dlWrapSize) + j;
                if (c < rad) dlWafMask[offsetXYloc] = '1';
                else dlWafMask[offsetXYloc] = '.';
            }
        }
        
        
        if (setProberXYOffset) {
            if (stats.xy_originSet) {
                KSetProberXYOffset(stats.Xorigin, stats.Yorigin);
            }
            else if (stats.presetSet) {
                KSetProberXYOffset(stats.presetX, stats.presetY);
            }
            else if (stats.xy_centerSet) { // Need to calculate the offset based off the center.
				// Set xC & yC based on origin direction
				int xC, yC;
				switch (stats.waferOrigin) {
				case ORIGIN_TOP_LEFT :		xC = -1;	yC = -1;	break;
				case ORIGIN_TOP_RIGHT :		xC = 1;		yC = -1;	break;
				case ORIGIN_BOTTOM_LEFT :	xC = -1;	yC = 1;		break;
				case ORIGIN_BOTTOM_RIGHT :	xC = 1;		yC = 1;		break;
				default:					xC = -1;	yC = -1;
				}

				stats.Xorigin = stats.Xcenter + (xC * ((int)xSpan/2));
				stats.Yorigin = stats.Ycenter + (yC * ((int)ySpan/2));
				stats.xy_originSet = 1; // If called again, take the easy way out.

                KSetProberXYOffset(stats.Xorigin, stats.Yorigin);
            }
        }
        
        returnMask = true;
    }
    
    stats.release();
    
    
    if (returnMask) return (WAFER_MASK *)dlWafMask;
    else return (WAFER_MASK *)NULL;
} // end DLGetWaferMask


  /******************************************************************************\
  *
  *    FUNCTION:    DLSetWaferMask
  *
  *    PURPOSE:    set the local wafer mask from input Kalos text wafer map
  *    
  *    INPUTS:        None
  *
  *    RETURNS:    K_OKAY or knet error code
  *
  *    REMARKS:    
  *
  *    EXAMPLE:    
  *
  \******************************************************************************/
  int DLSetWaferMask(WAFER_MASK *pWaferMask)
  {
      stats.access();
      
      if ((stats.kVer.Tester_Version == 1) && (stats.ignoreSetMask == true)) { // The very first call is from the wafermap trying to set the
          // 20x20 grid so ignore.
          stats.ignoreSetMask = false;
          stats.release();
          return K_OKAY;
      }
      char *cwMask = (char *) dlWafMask;
      
      memcpy(dlWafMask, pWaferMask, KPH_WAFER_MASK_SIZE); // Use a local copy
      
      static char msg[] = "DLSetWaferMask";
      
	  StrVector fpMap;
	  fpMap.clear();

      int xOff = stats.wMap.xOffset;
      int yOff = stats.wMap.yOffset;
	  int y = 0;

      while ((y < dlWrapSize) && (cwMask[(y*dlWrapSize)] != '\0')) {
		  fpMap.push_back(CString(&(cwMask[(y*dlWrapSize)])));
          y++;
	  }
      
	  buildLockedWaferMap(fpMap, xOff, yOff);
      
      stats.release();
      
      return K_OKAY;
  } // end DLSetWaferMask
  
  
    /******************************************************************************\
    *
    *    FUNCTION:    DLGetCurrentWafer
    *
    *    PURPOSE:    get the next wafer number for sorting
    *    
    *    INPUTS:        None
    *
    *    RETURNS:    K_OKAY or knet error code
    *
    *    REMARKS:    
    *
    *    EXAMPLE:    
    *
  \******************************************************************************/
  int DLGetCurrentWafer(void)
  {
      stats.access();
      
      static char msg[] = "DLGetCurrentWafer";
      
      int ret;
      
      ret = pia_GetCurrentWafer();
      
      stats.release();
      
      return ret;
      
  } // end DLGetCurrentWafer
  
  /************************ Default pointer function ****************************/
  
  int def_GetCurrentWafer(void) { 
      static int waf = 0;
      
      waf++;
      
      return waf;
  }
  
  /******************************************************************************\
  *
  *    FUNCTION:    DLGetCurrentWaferID
  *
  *    PURPOSE:    get the next wafer ID for sorting
  *    
  *    INPUTS:        None
  *
  *    RETURNS:    pointer to wafer ID string
  *
  *    REMARKS:    
  *
  *    EXAMPLE:    
  *
  \******************************************************************************/
  char *DLGetCurrentWaferID(void)
  {
      stats.access();
      
      static char msg[] = "DLGetCurrentWaferID";
      char *ret, *p;
      static char wafFailed[] = "UnknownWafer";
      static char buf[128];
      
      if ((ret = pia_GetCurrentWaferID(buf)) == NULL) ret = wafFailed;
      
      if ((p = strchr(ret, '\r')) != NULL) *p = '\0';
      if ((p = strchr(ret, '\n')) != NULL) *p = '\0';

	  if (stats.siteData.serializeDutTest() && ret) {
		  ret[WAFER_ID_SIZE-1] = '\0';
		  ret[WAFER_ID_SIZE-2] = '\0';
		  ret[WAFER_ID_SIZE-3] = '\0';
		  ret[WAFER_ID_SIZE-4] = '\0';

		  ret[WAFER_ID_SIZE-3] |= stats.kModMasks[0];
		  ret[WAFER_ID_SIZE-2] |= stats.kModMasks[1];
	  
	  }
      
      stats.release();
      
      return ret;
  } // end DLGetCurrentWaferID
  
  /************************ Default pointer function ****************************/
  
  char *def_GetCurrentWaferID(char *buf) { return NULL; }
  
  /******************************************************************************\
  *
  *    FUNCTION:    DLGetPhysDUT
  *
  *    PURPOSE:    return physical DUT for input module and module relative DUT
  *    
  *    INPUTS:        int module
  *             Kalos module
  *           int DUT
  *             module relative DUT number (0 to 3)
  *
  *    RETURNS:    K_OKAY or knet error
  *
  *    REMARKS:    
  *
  *    EXAMPLE:    
  *
  \******************************************************************************/
  int DLGetPhysDUT(int module, int kdut)
  {
      stats.access();
      
      static char msg[] = "DLGetPhysDUT";
      int site;
      
      site = stats.siteData.getSite(module, kdut);
      
      if ((site < 0) || (site >= KPH_MAX_SITES)) {
          stats.release();
          return KPH_MAX_SITES;
      }
      
      stats.release();
      return site;
      
  } // end DLGetPhysDUT
  
    /******************************************************************************\
    *
    *    FUNCTION:
    *
    *    PURPOSE:
    *    
    *    INPUTS:
    *
    *    RETURNS:
    *
    *    REMARKS:
    *
    *    EXAMPLE:
    *
  \******************************************************************************/
  
  bool ph_ocrWfrID(void) 
  {
      return stats.OCRWfrID;
  }
  
  
  /******************************************************************************\
  *
  *    FUNCTION:    DLSetAlarm
  *
  *    PURPOSE:    Set the alarm on the prober or handler if yield monitor activates.
  *    
  *    INPUTS:        None
  *
  *    RETURNS:    K_OKAY or K_DEV_COMM_ERR
  *
  *    REMARKS:    
  *
  *    EXAMPLE:    
  *
  \******************************************************************************/
  int DLSetAlarm(void)
  {
      stats.access();
      static char msg[] = "DLSetAlarm";
      
      int ret = K_DEV_COMM_ERR;

      if (stats.inYieldAlarm) return K_OKAY;

      if (stats.siteData.isTesting()) { stats.bufferedAlarm = true; return K_OKAY; }
      
      
      ret = pia_SetAlarm();
      stats.inYieldAlarm = true;
      
      
      stats.release();
      
      return ret;
  } // end DLGetCurrentWaferID
  
  /************************ Default pointer function ****************************/
  
  int def_SetAlarm(void) { return K_OKAY; }
  
  /******************************************************************************\
  *
  *    FUNCTION:    DLClearAlarm
  *
  *    PURPOSE:    Set the alarm on the prober or handler if yield monitor activates.
  *    
  *    INPUTS:        None
  *
  *    RETURNS:    K_OKAY or K_DEV_COMM_ERR
  *
  *    REMARKS:    
  *
  *    EXAMPLE:    
  *
  \******************************************************************************/
  int DLClearAlarm(void)
  {
      stats.access();
      
      int ret = K_DEV_COMM_ERR;
      
      static char msg[] = "DLClearAlarm";
      
      ret = pia_ClearAlarm();
      stats.inYieldAlarm = false;
      
      
      stats.release();
      
      return ret;
  } // end DLGetCurrentWaferID
  
  /************************ Default pointer function ****************************/
  
  int def_ClearAlarm(void) { return K_OKAY; }
  
  /******************************************************************************\
  *
  *    FUNCTION:    DLGetChuckStatus
  *
  *    PURPOSE:    Get the status of the chuck.
  *    
  *    INPUTS:        None
  *
  *    RETURNS:    -1 : Function not defined
  *                 0 : chuck down
  *                 1 : chuck up
  *
  *    REMARKS:    
  *
  *    EXAMPLE:    
  *
  \******************************************************************************/
  int DLGetChuckStatus(void)
  {
      stats.access();
      
      int ret = K_DEV_COMM_ERR;
      
      static char msg[] = "DLClearAlarm";
  
	  
	  if (stats.siteData.isTesting()) ret = 1;
      else ret = pia_GetChuckStatus(); // Only called if not currently in test.
      
      stats.release();
      
      return ret;
  } // end DLGetCurrentWaferID
  

  /************************ Default pointer function ****************************/
  
  int def_GetChuckStatus(void) { return -1; }
  
  /******************************************************************************\
  *
  *    FUNCTION:    
  *
  *    PURPOSE:    
  *
  *    INPUTS:        
  *
  *    RETURNS:   
  *
  *    REMARKS:    
  *
  *    EXAMPLE:    
  *
  \******************************************************************************/
  
  int i_init_gpib(void)
  {
      stats.accessGPIB();
      
      // get the board ID first.
      if ((stats.boardID = ibfind("GPIB0")) < 0) {
          stats.releaseGPIB();
          MessageBox ( GetFocus(),
              "Call to ibfind(\"GPIB0\") failed: Check name of BOARD ID in GPIB settings.",
              (LPCTSTR) stats.ifName,
              MB_OK | MB_SYSTEMMODAL);
          return -1;
      }
      else { // default board settings:
          ibsic(ph_GPIB_board());
          gpibConfig(ph_GPIB_board(), IbcTIMING,     1);    /**/  // 1: Normal, 2: High speed, 3: very high speed.
          gpibConfig(ph_GPIB_board(), IbcEOSrd,      1);      // EOS detection
          gpibConfig(ph_GPIB_board(), IbcEOSwrt,     1);      // EOI with EOS
          gpibConfig(ph_GPIB_board(), IbcEOScmp,     1);      // 0 = 7bit, 1 = 8bit Compair for EOS char
          gpibConfig(ph_GPIB_board(), IbcEOSchar,    0xA);    // EOS char = LF
          gpibConfig(ph_GPIB_board(), IbcReadAdjust, 0);      // gpibRead byte swapping disabled      
          gpibConfig(ph_GPIB_board(), IbcWriteAdjust, 0);     // ibwrt byte swapping disabled
          gpibConfig(ph_GPIB_board(), IbcEndBitIsNormal,  1); // Set END in ibsta when read EOS occours.
          gpibConfig(ph_GPIB_board(), IbcAUTOPOLL,  0);       // Disable auto serial poll for ibwait.
          
      }
      
      if ((stats.devID = ibdev(0, stats.gpibPad, 0, T1s, 1, 0)) < 0) {
          stats.releaseGPIB();
          //        MessageBox ( GetFocus(),
          //            "Call to ibdev() failed: Check gpib address.",
          //            "GPIB Prober/Handler",
          //            MB_OK | MB_SYSTEMMODAL);
          return -2;
      }
      else {
          // Default device settings:
          ibonl(ph_GPIB_dev(), 1);
          gpibConfig(ph_GPIB_dev(), IbcTMO,        T1s);  /**/ // timeout
          gpibConfig(ph_GPIB_dev(), IbcEOT,        1);     /**/ // EOT on writes
          gpibConfig(ph_GPIB_dev(), IbcREADDR,     0);     /*a*/ // No unnecessary readdressing between read/write
          gpibConfig(ph_GPIB_dev(), IbcEOSrd,      1);      // EOS detection
          gpibConfig(ph_GPIB_dev(), IbcEOSwrt,     1);      // EOI with EOS
          gpibConfig(ph_GPIB_dev(), IbcEOScmp,     1);      // 0 = 7bit, 1 = 8bit Compair for EOS char
          gpibConfig(ph_GPIB_dev(), IbcEOSchar,    0xA);    // EOS char = LF
          gpibConfig(ph_GPIB_dev(), IbcReadAdjust, 0);      // gpibRead byte swapping disabled      
          gpibConfig(ph_GPIB_dev(), IbcWriteAdjust, 0);     // ibwrt byte swapping disabled
          //        gpibConfig(ph_GPIB_dev(), IbcSPollTime,  T300us); // Serial Poll timeout
          gpibConfig(ph_GPIB_dev(), IbcSPollTime,  T1s);    // Serial Poll timeout, in case the dev is slow
          //            gpibConfig(ph_GPIB_dev(), IbcUnAddr,  0);         // 
          ibclr(ph_GPIB_dev());
      }
      
      
      pia_if_config();
      
      stats.releaseGPIB();
      
      return 1;
  }
  
  int i_init_rs232(void)
  {
      pia_if_config();
      
      return 1;
  }
  
  int i_init_ttl(void)
  {
      pia_if_config();
      
      return 1;
  }
  
  //////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////
  
  kph_return def_init_ph(void)
  {
      static bool first = true;
      
      ph_set_numSites(128); // Insures all kalos sites are available
      
      
      return true;
  }
  
  kph_return def_start_ph(void)
  {
      
      return true;
  }
  
  
  kph_DevEvent def_DevReady (int numDuts, int *activeDuts)
  {
      int i;
      for (i=0; i<numDuts; i++)
      {
          // for each bit set in onsite, set activeDuts[current dut].
          activeDuts[i] = 1;
      }
      
      return DEV_READY;
  } // end DLDevReady
  
  
  
  kph_return def_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin)
  {
      return K_OKAY;
  } // SendBinInfo


/******************************************************************************\
  //////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////
\******************************************************************************/

int scan_smf_file(const char *filename)
{
    char myStr[2048];
    int myStrSize = sizeof(myStr);
    FILE *fp = NULL; 


    bool ask_smf = false;

    if (strlen(filename) < 3) {
		ask_smf = true;
	}
	else {
        if ((fp = fopen(stats.smf_file, "r")) == NULL) ask_smf = true;
		else stats.smf_file = filename;
	}

 
    if (ask_smf) {
        static char BASED_CODE szFilter[] = "Site Mapping Files (*.smp)|*.smf||";
        CFileDialog cfile(TRUE, "*.smf", NULL, NULL, szFilter);
        
        cfile.m_ofn.lpstrInitialDir = stats.smfDir;
        
        if (cfile.DoModal() != IDCANCEL)  stats.smf_file = cfile.GetPathName();
        else return 0;
        if ((fp = fopen(stats.smf_file, "r")) == NULL) {
            // smf failed, do a basic mapping of site<n> to mod<x> dut <y> based on the kalos setup
            int s, d, m;
            for (s = 0, m = 0; m < stats.siteData.getMaxMods(); m++) {
                for (d = 0; d < stats.kDutsPerMod; d++, s++) {
                    stats.siteData.smfAddSite(s, m, d);
                }
            }
            return -stats.siteData.getSiteCount();
        }
    }
         

    // Parse the whole file here:
    // Extended SMF formatting allows for the following methods and keys:
    // DutsPerModule = nDuts : Needs to be set for special case of 8 dut testing on k1
    // [module ]<x>[ ,:;][dut ]<y> = [site ]<n> : module x, dut y = site n
    // [site ]<n> = [module ]<x>[ ,:;][dut ]<y> : Similar to old system with dut broken out
    // site<n> = x : Old smf formatting.

    char *p;
    int breakout = 0;

    // Find the [Site Mapping] section first

    do {
        p = fgets(myStr, myStrSize, fp);
        if (!p) breakout = -1;
        else {
			p = strchr(myStr, ';');
			if (p) *p = '\0';
            p = strchr(myStr, '[');
            if (p) {
                p++;
                if ( _STRNICMP_("site mapping", p) == 0) breakout = 1;
            }
        }
    } while (!breakout);


    if (breakout < 1) return -1; // No sitemapping found!

    // Start scanning the file

    breakout = 0;

    char *a, *b, *s1, *s1b, *s2, *s2b, toks[] = " \t,;:\n";

    int c = 0;
	bool extendedDut = false;
    do {
        p = fgets(myStr, myStrSize, fp);
        if (!p) breakout = 1; // End of file
        else {
            p = strchr(myStr, ';'); // Remove comments;
            if (p) *p = '\0'; 
            p = strchr(myStr, '\r'); // Should really use toks, too lazy.
            if (p) *p = '\0'; 
            p = strchr(myStr, '\n');
            if (p) *p = '\0';
            p = myStr;

            while (((*p == ' ') || (*p == '\t')) && (*p != '\0')) p++;

            if (*p != '\0') { // We have something to look at.
                if (*p == '[') breakout = 2; // Another section in the file, therefore breakout
                else {
                    // Time to see what the smf says.
                    a = p;
                    b = strchr(p, '=');
                    if (b) { // Have a valid a = b equation
                        *b = '\0';
                        b++;
                        s1 = strtok(a, toks);
                        s1b = strtok(NULL, toks);
                        s2 = strtok(b, toks);
                        s2b = strtok(NULL, toks);
                        if (s1 && s2) { // both strings are valid, so analyze.
                            if (_STRNICMP_("DutsPerModule", s1) == 0) { // get the duts per module
                                int dpm = 0;
                                sscanf(s2, "%d", &dpm);
                                if (!((dpm < 1) || (dpm > stats.siteData.getMaxDutsPerMod()))) stats.smfDutsPerMod = dpm;
//                                if (stats.isK1 && (stats.smfDutsPerMod > 4)) {
                                if ((stats.kVer.Tester_Version == 1) && (dpm > 4)) {  // Quick test
//                                    stats.isK1_ExtendedDut = true;
									extendedDut = true;
                                    stats.siteData.serializeDutTest(true, stats.smfDutsPerMod);
                                }
//                                else if (stats.isK1_ExtendedDut) { // Got set by serializeDutTest
                                else if (extendedDut) { // Got set by serializeDutTest
                                    stats.siteData.serializeDutTest(true, stats.smfDutsPerMod);
                                }
                            }
                            else if (_STRNICMP_("SerializeDutTest", s1) == 0) {
                                if ((s2[0] == '1') || (_STRNICMP_("true", s2) == 0)) {
//                                    stats.isK1_ExtendedDut = true;
                                    extendedDut = true;
                                    stats.siteData.serializeDutTest(true, stats.smfDutsPerMod);
                                }
                            }
                            else { // Need to scan site info
                                while ((*s1 < '0') || (*s1 > '9')) s1++;
                                while ((*s2 < '0') || (*s2 > '9')) s2++;
                                if (s1b) { // format : [module ]<x>[ ,:;][dut ]<y> = [site ]<n>
                                    // Get to the numbers, dirty way
                                    while ((*s1b < '0') || (*s1b > '9')) s1b++;
                                    int site = atoi(s2);
                                    int mod = atoi(s1);
                                    int dut = atoi(s1b);

                                    stats.siteData.smfAddSite(site, mod, dut);

                                }
                                else if (s2b) {// format : [site ]<n> = [module ]<x>[ ,:;][dut ]<y>
                                    // Get to the numbers, dirty way
                                    while ((*s2b < '0') || (*s2b > '9')) s2b++;
                                    int site = atoi(s1);
                                    int mod = atoi(s2);
                                    int dut = atoi(s2b);

                                    stats.siteData.smfAddSite(site, mod, dut);

                                }
                                else { // format : site<n> = x : Old smf formatting
                                       // ; Kalos DUT site = module * (DUTs per module) + (DUT site this module)
                                       // ;	modules range from 0 to (number boards in system - 1)
                                       // ;	DUT sites range from 0 to (number DUTs per board - 1)
                                       // ; NOTE IF DutsPerModule, this number will be used for the above calculation
                                       // ; otherwise the dutsPerModule as set from the kalos will be used.
                                       // ; it is recomended to use DutsPerModule = x in the smf file.
                                    int site = atoi(s1);
                                    int dutMod = atoi(s2);

                                    if ((!stats.smfDutsPerMod) && (stats.kDutsPerMod == 1)) { // Straight translation
                                        stats.siteData.smfAddSite(site, dutMod);
                                    }
                                    else { // Calculate out the dut info from dutMod
                                       // ; Kalos DUT site = module * (DUTs per module) + (DUT site this module)
                                        int dpm = 1;
                                        if (stats.smfDutsPerMod) dpm = stats.smfDutsPerMod;
                                        else dpm = stats.kDutsPerMod;
                                        int mod = (int)(dutMod/dpm);
                                        int dut = (dutMod%dpm);
                                        stats.siteData.smfAddSite(site, mod, dut);
                                    }

                                c++;
                                }
                            }
                        }
                    }
                }
            }
        }

    } while (!breakout);

    fclose(fp); // Finished with file.

    return stats.siteData.getSiteCount();
}


bool ph_set_retest_loc(int x, int y, int SkipBin)
{
	bool ret = false;
	// Set the location to create the map.
    if (stats.type != DI_PROBER) return false;

	dieTypeData *dType;
	stats.wMap.setXY(x, y);
	dType = (dieTypeData *) stats.wMap.getXYdata(x, y);
	if (dType) {
		stats.wMap.useDieTypeData = true;
		if (SkipBin > -1) { // Then skip
			dType->defaultBin = SkipBin;
			dType->dieType = MD_SKIP;
		}
		else { // Retest
			dType->defaultBin = ph_ErrorBin();
			dType->dieType = MD_RETEST;
		}
		ret = true;
	}
	return ret;
}


bool ph_set_retest_map(bool isRetest)
{
    if (stats.type != DI_PROBER) return false;
	stats.wMap.useDieTypeData = true;
	stats.wMap.onlyRetest = isRetest;
	return true;
}

bool ph_clear_retest_map(void)
{
    if (stats.type != DI_PROBER) return false;
	if (!stats.wMap.useDieTypeData) return true;

	stats.wMap.onlyRetest = false;

    int start_x, end_x, start_y, end_y, x, y;
       
    start_x = stats.wMap.get_min_x();
    start_y = stats.wMap.get_min_y();
    end_x = stats.wMap.get_max_x() + 1; // To allow < comp in for loop
    end_y = stats.wMap.get_max_y() + 1; // To allow < comp in for loop


	dieTypeData *dType;
    for (y = start_y; y < end_y; y++) {
        for (x = start_x; x < end_x; x++) {
			dType = (dieTypeData *) stats.wMap.getXYdata(x, y);
			if (dType) {
				if (dType->dieType == MD_RETEST) {
					dType->dieType = MD_TEST;
					dType->defaultBin = ph_ErrorBin();
				}
			}
		}
	}

 	return true;
}


bool ph_set_prober_code(char *pCode)
{
	if (!stats.have_equip_settings) return false;

	return xml_lookupProberCode(pCode);
}


bool scan_waferMaskFile(const char *filename)
{
	StrVector vCS;
	FILE *fp = NULL;
	char buffer[1024];

	memset(buffer, 0, 1024);

	vCS.clear();

	if ((fp = fopen(filename, "r")) == NULL) return false;

	int idx = 0;
	char *p;
	while (!feof(fp)) { 
		if (fgets(buffer, 1024, fp) != NULL) {
			p = strchr(buffer, '\r'); if (p) *p = '\0';
			p = strchr(buffer, '\n'); if (p) *p = '\0';
			vCS.push_back(CString(buffer));
			idx++;
		}
	}
	fclose(fp);

	bool mapData = false;
	int xOff = 0, yOff = 0;

	while (!mapData && (vCS.size() > 0)) {
		if (_STRNICMP_(".", (LPCTSTR) vCS[0]) == 0) { // Map data
			mapData = true;
		}
		else if (_STRNICMP_("Kalos2_Editor_Mask", (LPCTSTR) vCS[0]) == 0) vCS.erase(vCS.begin());
		else if (_STRNICMP_("Mask_Setups", (LPCTSTR) vCS[0]) == 0) vCS.erase(vCS.begin());
		else if (_STRNICMP_("Flat", (LPCTSTR) vCS[0]) == 0) {
			// Read the flat before erasing.
			if (_STRNICMP_("Flat=Top", (LPCTSTR) vCS[0]) == 0) stats.waferFlat = FLAT_TOP;
			if (_STRNICMP_("Flat=Bottom", (LPCTSTR) vCS[0]) == 0) stats.waferFlat = FLAT_BOTTOM;
			if (_STRNICMP_("Flat=Left", (LPCTSTR) vCS[0]) == 0) stats.waferFlat = FLAT_LEFT;
			if (_STRNICMP_("Flat=Rigth", (LPCTSTR) vCS[0]) == 0) stats.waferFlat = FLAT_RIGHT;
			vCS.erase(vCS.begin());
		}
		else if (_STRNICMP_("Notch", (LPCTSTR) vCS[0]) == 0) vCS.erase(vCS.begin());
		else if (_STRNICMP_("Row", (LPCTSTR) vCS[0]) == 0) vCS.erase(vCS.begin());
		else if (_STRNICMP_("Prober_Offset", (LPCTSTR) vCS[0]) == 0) {
			// need this, so scan it into temp variables.
			strcpy(buffer, (LPCTSTR) vCS[0]);
			p = strchr(buffer, '=');
			if (p) {
				p++;
				char *pc = strchr(p, ',');
				if (pc) {
					*pc = ' ';
					sscanf(p, "%d %d", &yOff, &xOff);
				}
			}
			vCS.erase(vCS.begin());
		}
		else if (_STRNICMP_("TotalDie", (LPCTSTR) vCS[0]) == 0) vCS.erase(vCS.begin());
		else vCS.erase(vCS.begin()); // Just keep going I guess.
	}

	if (!mapData) return false;


	return buildLockedWaferMap(vCS, xOff, yOff);
}


bool buildLockedWaferMap(StrVector& strMap, int xOffset, int yOffset)
{
	stats.wMap.destroy_xy_Map();

    stats.wMap.useWaferMap = true;
	stats.wMap.useDieTypeData = true; // We will be generating a complete known map
	stats.wMap.waferMapLocked = true; // Dont learn from prober, FrontPanel can override.
	dieTypeData *dType;

	MAP_DIE_TYPE mdt = MD_NO_TEST;
	int rows, cols;
	char chDie = '.';
	for (rows = 0; rows < strMap.size(); rows++) {
		for (cols = 0; cols < strMap[rows].GetLength(); cols++) {
			chDie = strMap[rows].GetAt(cols);
			if ((chDie == '1') || (chDie == 'X') || (chDie == 'x')) mdt = MD_TEST;
			else if ((chDie == 'S') || (chDie == 's')) mdt = MD_SKIP;
			else mdt = MD_NO_TEST;

			stats.wMap.setXY(xOffset+cols, yOffset+rows); // Add to wafermap.

			dType = (dieTypeData *) stats.wMap.getXYdata(xOffset+cols, yOffset+rows);
			if (dType) {
				dType->dieType = mdt;
				dType->defaultBin = stats.errorBin;
			}
		}
	}

    stats.wMap.updateOffset();

	return true;
}
