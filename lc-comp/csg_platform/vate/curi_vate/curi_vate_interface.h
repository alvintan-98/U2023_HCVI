#if !defined(CURI_VATE_INTERFACE_H_INCLUDED)
#pragma once

/////////////////////////////////////////////////////////////////////////////
// curi_vate_interface.h
#define CURI_INTERFACE_VERSION 1
#define CURI_VATE_RET int

#define CURI_VATE_RET_ERROR   0
#define CURI_VATE_RET_SUCCESS 1

/////////////////////////////////////////////////////////////////////////////
#ifdef CURI_WRAPPER
#pragma pack ( push, vateHeaderPacks, 1 )
#define MAX_HANDLER_NAME_SIZE	32 // defined in System\Include2\sharedef.h for VATE2
#endif

#ifdef USER_CODE
#define MAX_HANDLER_NAME_SIZE	32 // defined in System\Include2\sharedef.h for VATE2
#endif

#ifdef FLOWHOOKS_EXPORTS
#define MAX_HANDLER_NAME_SIZE	32 // defined in System\Include2\sharedef.h for VATE2
#endif

struct robots_param
{
	BOOL	bMapping;
	BOOL	bRobotSetLotId;
	int 	iMaxSites;
	int		iIndexTimeMS;
	char	robot_name[MAX_HANDLER_NAME_SIZE];
};

#ifndef CURI_WRAPPER
extern int		g_iSelectActiveSitesOnEachRun;
extern HINSTANCE g_hRobotsDLL;
enum endTestStatus {		//used in CURI_setEndTest function in TEST.EXE
 		TEST_ERROR,
		TEST_PASS,
		TEST_FAIL,
		TEST_OVER,
		TEST_SKIP
};
#ifdef TEST_EXE
extern BOOL		g_bIsWafer;
extern BOOL		g_bRobotSetLotId;
#endif
#ifndef TEST_EXE
#ifndef FLOWHOOKS_EXPORTS
extern CStringArray	g_sHandlerNamesArray;
extern robots_param* g_pCuriHandler;
#endif
#endif
#endif

// equipmentName, IsEquimpentLoaded, IsWafer, IsIntelligentRobot, _TIMEVAL_, _TIMEVAL_
typedef BOOL (*tF1)(const char*, BOOL, BOOL, BOOL, const _TIMEVAL_ &, const _TIMEVAL_ &);
typedef BOOL (*tF2)(char*, const _TIMEVAL_ &, const _TIMEVAL_ &);
typedef BOOL (*tF3)(char*, int&, const _TIMEVAL_ &, const _TIMEVAL_ &);
typedef BOOL (*tF4)(const char*, const _TIMEVAL_ &, const _TIMEVAL_ &);
typedef BOOL (*tF5)(const char*, const long, const _TIMEVAL_ &, const _TIMEVAL_ &);
typedef BOOL (*tF6)(BOOL, BOOL, const char*, const char*, long, char *, const _TIMEVAL_ &);
typedef BOOL (*tF7)(const char*);
typedef BOOL (*tF8)(const int, const int*, BOOL*, BOOL*);
typedef BOOL (*tF9)(const int, const int*, const _TIMEVAL_ &, const _TIMEVAL_ &);

typedef BOOL  (* LPCURIVATEF1)(long);			//setNumTesterSites
typedef BOOL  (* LPCURIVATEF2)(void);			//isMapping, isIntelligent, getEndAutoTest
typedef BOOL  (* LPCURIVATEF3)(PVOID);			//setTestedSites(p_sites), setActiveSites
												//invoke(PCSTR token, bool background = FALSE)
												//setCuriEquipment - invoke("setEquipment", name , bool)
												//setLotID, setWaferID
typedef BOOL  (* LPCURIVATEF4)(PCSTR);
typedef PCSTR (* LPCURIVATEF5)(void);			//getLotID, getWaferID
typedef BOOL  (* LPCURIVATEF6)(PCSTR, PCSTR);	//	set(token, str)   invoke(token, str)
typedef BOOL  (* LPCURIVATEF7)(PCSTR, long);	//	set_val(PCSTR token, long value)
typedef PCSTR (* LPCURIVATEF8)(PCSTR);			//	get(token)
typedef int*  (* LPCURIVATEF9)(int &);			//	getSitesReady(void), getRobotsSitesReady(void)
typedef BOOL  (* LPCURIVATEF10)(long, long, long, long);		//  setEndTest(long site, long status, long softBin, long hardBin)
typedef int   (* LPCURIVATEF11) (PVOID &);		// int  getRobotsParam (PVOID robots_param)	 return value = num_equipment
typedef BOOL  (* LPCURIVATEF12)(BOOL);			// setEndAutoTest(BOOL)

typedef BOOL  (* LPCURIVATEF13)(tF1);			// callback equipmentStatusChange
typedef BOOL  (* LPCURIVATEF14)(tF2, int);		// int for following callbacks - LotStart = 1, SubLotStart = 2
typedef BOOL  (* LPCURIVATEF15)(tF3);			// MapStart
typedef BOOL  (* LPCURIVATETF4)(tF4, int);		// int for following callbacks - aslLotEnd = 1, aslSubLotEnd = 2
typedef BOOL  (* LPCURIVATETF5)(tF5);			// aslMapEnd
typedef BOOL  (* LPCURIVATETF6)(tF6);			// calback aslOnAlarm
												// setCuriAlarm(PCSRT)     -- invoke("ALARM ON",str,bool)
												// setCuriWarning(PCSRT)   -- invoke("WARNING ON",str,bool)
typedef BOOL  (* LPCURIVATETF7)(tF7, int);		// int for following callbacks - aslClearAlarm = 1, aslOnRobotCondition = 2
												// clearCuriAlarm(PCSRT)   -- invoke("ALARM OFF",str,bool)
												// clearCuriWarning(PCSRT) -- invoke("WARNING OFF",str,bool)
typedef BOOL  (* LPCURIVATETF24)(tF8);			//for aslModifySitesReady callback function
typedef BOOL  (* LPCURIVATETF25)(tF9, int);		//for syncGroupStart/SyncGroupEnd callback functions

typedef BOOL  (* LPCURIVATEF16)(long, long &, long &, long&);	// bool getMapCoOrdinates(long site, long &X, long &Y, long &Z);
typedef BOOL  (* LPCURIVATEF18)(PCSTR);
typedef int   (* LPCURIVATEF19)(void);					//getInterfaceVersion
typedef BOOL  (* LPCURIVATEF20)(PCSTR, long, long);		//set_val_site(token, value, site)
typedef BOOL  (* LPCURIVATEF21)(PCSTR, PCSTR, long);	//invoke_param_site(token, param, site) && set_param_site
typedef PCSTR (* LPCURIVATEF22)(PCSTR, long);			//get_site(token, site)
typedef BOOL  (* LPCURIVATEF23)(FCHAR&, double&, double&, double&, char&, long&, long&, BOOL&, BOOL&);  //getMapInfo(units, mapSize, dieHeight, dieWidth, Orient, centerX, centerY, upPositive, rightPositive)

////////////////////////////////////////////////////////////////////////////////////

extern LPCURIVATEF1		CURI_setNumTesterSites;
extern LPCURIVATEF2		CURI_isWafer;
extern LPCURIVATEF2		CURI_isIntelligent;
extern LPCURIVATEF2		CURI_getEndAutoTest;
extern LPCURIVATEF3		CURI_setActiveSites;		//	setActiveSites(PVOID)
extern LPCURIVATEF3		CURI_setTestedSites;
extern LPCURIVATEF4		CURI_setLotID;
extern LPCURIVATEF4		CURI_setWaferID;	
extern LPCURIVATEF4		CURI_setCuriEquipment;
extern LPCURIVATEF5		CURI_getLotID;
extern LPCURIVATEF5		CURI_getWaferID;
extern LPCURIVATEF9		CURI_getSitesReady;			//	int* getSitesReady(int& nSires) -> returns array of active sites numbers and nSites
extern LPCURIVATEF9		CURI_getRobotsSitesReady;
extern LPCURIVATEF10	CURI_setEndTest;			//  setEndTest(long site, long status, long softBin, long hardBin)
extern LPCURIVATEF10	CURI_setMapCoOrdinates;		// IndexToZ(long x, long y, long z, long site_zero_based)
extern LPCURIVATEF11	CURI_getRobotsParam;
extern LPCURIVATEF12	CURI_setEndAutoTest;

extern LPCURIVATEF13	CURI_setCBFunc1;
extern LPCURIVATEF14	CURI_setCBFunc2;
extern LPCURIVATEF15	CURI_setCBFunc3;
extern LPCURIVATETF4	CURI_setCBFunc4;
extern LPCURIVATETF5	CURI_setCBFunc5;
extern LPCURIVATETF6	CURI_setCBFunc6;
extern LPCURIVATETF7	CURI_setCBFunc7;
extern LPCURIVATETF24	CURI_setCBFunc8;
extern LPCURIVATETF25	CURI_setCBFunc9;

extern LPCURIVATEF16	CURI_getMapCoOrdinates;
extern LPCURIVATEF18	CURI_setCuriAlarm;			// system generated alarm
extern LPCURIVATEF18	CURI_clearCuriAlarm;
extern LPCURIVATEF18	CURI_setCuriWarning;		// system generated warning
extern LPCURIVATEF18	CURI_clearCuriWarning;
extern LPCURIVATEF19	CURI_getInterfaceVersion;

extern LPCURIVATEF4		CURI_invoke;			//	invoke(str)
extern LPCURIVATEF6		CURI_invoke_param;		//	invoke(str, str)
extern LPCURIVATEF7		CURI_invoke_site;		//	invoke(str, long site)
extern LPCURIVATEF21	CURI_invoke_param_site;	//	invoke(str, str, long site)

extern LPCURIVATEF7		CURI_set_val;			//	set(str, long val)
extern LPCURIVATEF6		CURI_set_param;			//	set(str, str)
extern LPCURIVATEF20	CURI_set_val_site;		//	set(str, long val, long site)
extern LPCURIVATEF21	CURI_set_param_site;	//	set(str, str, long site)

extern LPCURIVATEF8		CURI_get;				//	str& get(str)
extern LPCURIVATEF22	CURI_get_site;			//	str& get(str, long site)
extern LPCURIVATEF23	CURI_getMapInfo;

////////////////////////////////////////////////////////////////////////////////////
#ifdef CURI_WRAPPER
#pragma pack ( pop, vateHeaderPacks )
#endif
////////////////////////////////////////////////////////////////////////////
#define CURI_VATE_INTERFACE_H_INCLUDED
#endif // !defined(CURI_VATE_INTERFACE_H_INCLUDED)
