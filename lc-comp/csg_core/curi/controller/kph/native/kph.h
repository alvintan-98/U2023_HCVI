#ifndef _KALOS_PROBER_HANDLER_H_INCLUDED

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components

#include <deviceif.h>
#include <errcodes.h>

#ifdef _ENABLE_DIRECT_GPIB_SUPPORT_
#include <gpib/ni488.h>
#include <gpib/gpibfunc.h>
#else
// This define is needed in some dll's when gpib is being buffered through
// kph.dll
#define SRQ_MASK 0x7f
#endif

#ifdef _ENABLE_DIRECT_NIDAQ_SUPPORT_
#include <ni-daq/nidaq.h>		//NI DIO-24 interface function headers
#endif

#include <ktypes.h>
#include <ktypes_nt.h>
#include <osid.h>

#include <stdio.h>
#include <stdarg.h>

#define _EXTENDED_OPTIONS_BUILD_

#ifdef _EXTENDED_OPTIONS_BUILD_

#define KPH_MAX_MODS             144  // For K2 & Extended smf's
#define KPH_MAX_SITES_PER_MOD    8

#else  // !_EXTENDED_OPTIONS_BUILD_

#define KPH_MAX_MODS             32  // For XW
#define KPH_MAX_SITES_PER_MOD    4

#endif // _EXTENDED_OPTIONS_BUILD_

#define KPH_MAX_SITES            ((KPH_MAX_MODS * KPH_MAX_SITES_PER_MOD)+1)

#define MAX_HARD_BINS        32

#define UNKNOWN_DIE_CONFIG       DI_8_HORZ_R+1

#define SRQ_VALID   0x40

#define NO_TERM              0
#define LF_TERM              1
#define CR_TERM              2
#define CRLF_TERM            3

typedef int (*NO_PARAM_FUNC)(void);
typedef int (*XY_PARAM_FUNC)(int, int);
typedef char * (*CHAR_PARAM_FUNC)(char *);

#ifndef _STRNICMP_
#define _STRNICMP_(s1, s2) _strnicmp(s1, s2, strlen(s1)) // sizeof must remove null terminator count
#endif

#ifndef _SLEEP_MSEC_
#define _SLEEP_MSEC_(a) Sleep(a)
#endif

#ifndef __KPH_DLL_MASTER__
#define _kph_dll_method_ __declspec(dllimport)
//#define kdx_return int __declspec(dllexport) CALLBACK
#else
#define _kph_dll_method_ __declspec(dllexport) 
#endif

#define kph_bool     bool      CALLBACK
#define kph_int      int       CALLBACK
#define kph_return   int       CALLBACK
#define kph_DevEvent DEV_EVENT CALLBACK

//
// The following funtions need to be written by the user for the
// different handler/probers.
//

//ph_func bool ia_init_ph(int *numDuts);

//ph_func DEV_EVENT ia_DevReady(int numDuts, int *activeDuts);
//ph_func int ia_SendBinInfo(int nDuts, int *activeDuts, int *isPass, int *hardBin, int *softBin);

_kph_dll_method_ void kph_set_handle(HINSTANCE phDLL);
_kph_dll_method_ void kph_terminate(void);

_kph_dll_method_ bool ia_set_if_config_func         (NO_PARAM_FUNC   func);
_kph_dll_method_ bool ia_set_ChuckUp_func           (NO_PARAM_FUNC   func);
_kph_dll_method_ bool ia_set_ChuckDown_func         (NO_PARAM_FUNC   func);
_kph_dll_method_ bool ia_set_LoadWafer_func         (NO_PARAM_FUNC   func);
_kph_dll_method_ bool ia_set_UnloadWafer_func       (NO_PARAM_FUNC   func);
_kph_dll_method_ bool ia_set_GetCurrentWafer_func   (NO_PARAM_FUNC   func);

_kph_dll_method_ bool ia_set_SetXY_func             (XY_PARAM_FUNC   func);

_kph_dll_method_ bool ia_set_GetCurrentWaferID_func (CHAR_PARAM_FUNC func);
_kph_dll_method_ bool ia_set_SetAlarm_func(NO_PARAM_FUNC func);
_kph_dll_method_ bool ia_set_ClearAlarm_func(NO_PARAM_FUNC func);
_kph_dll_method_ bool ia_set_ChuckStatus_func(NO_PARAM_FUNC func);


//
// The following functions are provided for in the prober_handler.cpp
// file to ease the interfacing to the Kalos device lib
//
//dll_kph bool ph_init(char *ifName = NULL, DI_DEVICE_TYPE ifType = DI_SIMULATION);
//dll_kph bool ph_scan_production_settings(char *phName, DI_DEVICE_TYPE devType, char *smf = NULL);
_kph_dll_method_ int kph_dlog_key_value(char *key, char *value);

_kph_dll_method_ void ph_set_numSites(int numSites);

_kph_dll_method_ void ph_make_offset_table(int numSites, ...);
_kph_dll_method_ void ph_init_offset_table(int numSites);
//_kph_dll_method_ void ph_make_offset_table(int numSites, ...);
_kph_dll_method_ void ph_set_xy_offset(int site, int x, int y);
_kph_dll_method_ void ph_set_xy(int x, int y);
_kph_dll_method_ void ph_set_xy_translation(int x_trans, int y_trans);
_kph_dll_method_ int  ph_GPIB_dev(void);
_kph_dll_method_ int ph_GPIB_board(void);
_kph_dll_method_ bool ph_useCRLF(bool use = true);
_kph_dll_method_ bool ph_gpibTerm(int term = CRLF_TERM);
_kph_dll_method_ bool ph_gpibTerm(char *term = NULL);
_kph_dll_method_ char ph_directRSP(void);
_kph_dll_method_ int ph_serial_poll(void);
_kph_dll_method_ void clearGPIB_buffer(void);
_kph_dll_method_ int ph_gpibConfig(int option, int val);
_kph_dll_method_ BOOL ph_gpibReady(void);
_kph_dll_method_ int ph_gpibWait(unsigned int flags);
_kph_dll_method_ int phWrite(char *cmd);
_kph_dll_method_ int phQuery(char *cmd, char *reply, int len);
_kph_dll_method_ int phRead(char *buf, int bufLen);

_kph_dll_method_ unsigned int quickClearGPIB(void);

_kph_dll_method_ int  ph_ErrorBin(void);

_kph_dll_method_ bool ph_inTest(void);
_kph_dll_method_ bool ph_inWafer(void);
_kph_dll_method_ bool ph_inLot(void);
_kph_dll_method_ bool ph_sitesFailed(void);
_kph_dll_method_ bool ph_EOW(void);

_kph_dll_method_ void ph_set_origin(DI_WAFER_ORIGIN origin);

_kph_dll_method_ void ph_set_waferSize(DI_WAFER_SIZE wafSize);
_kph_dll_method_ void ph_set_waferFlat(DI_WAFER_FLAT wafFlat);
_kph_dll_method_ char ph_directRSP(void);
_kph_dll_method_ bool ph_set_machineNumber(char *mn);
_kph_dll_method_ bool ph_set_refCoords(int x, int y);
_kph_dll_method_ bool ph_set_chuckTemp(int t);
_kph_dll_method_ bool ph_set_chuckTempF(float t);

_kph_dll_method_ bool ph_set_waferName(char *name);
_kph_dll_method_ bool ph_setDieSize(int xSize, int ySize);
_kph_dll_method_ bool ph_setOverDrive(int od);
_kph_dll_method_ bool ph_set_edgeCorrection(char *ec);
_kph_dll_method_ bool ph_set_consecFailMode(char *fm);
_kph_dll_method_ bool ph_set_consecFailCount(int fc);
_kph_dll_method_ bool ph_set_consecFailSkip(int fs);
_kph_dll_method_ bool ph_set_presetXY(int presetX, int presetY);
_kph_dll_method_ bool ph_set_firstXYdie(int firstX, int firstY);
_kph_dll_method_ bool ph_set_XYorigin(int Xorigin, int Yorigin);
_kph_dll_method_ bool ph_set_XYcenter(int Xcenter, int Ycenter);
_kph_dll_method_ bool ph_set_dieConfig(DI_DIE_CONFIG dieConfig);
_kph_dll_method_ bool ph_set_model(char *model = NULL);
_kph_dll_method_ bool ph_get_site_xy(int probeSite, int *x, int *y);
_kph_dll_method_ const char *ph_get_kalos_home_dir(void);
_kph_dll_method_ const char *ph_set_handler_id(char *str);
_kph_dll_method_ bool ph_ocrWfrID(void);

_kph_dll_method_ bool ph_get_kpi_string(char *key, char *str);
_kph_dll_method_ bool ph_get_kpj_string(char *key, char *str);
_kph_dll_method_ bool ph_get_kpd_string(char *key, char *str); // Get the default, search kpj first, then kpi

_kph_dll_method_ bool ph_get_current_flow(char *flow);
_kph_dll_method_ bool ph_sync_autoDec(bool sync);

_kph_dll_method_ int ph_get_num_test_modules(void);
_kph_dll_method_ int ph_get_num_test_duts(void);
_kph_dll_method_ void ph_set_device(char *pStr);
_kph_dll_method_ int ph_set_numWafers(int numWafers);
_kph_dll_method_ void ph_set_WafersInLot(int numWafers);
_kph_dll_method_ bool ph_set_new_device(void);
_kph_dll_method_ bool ph_autoStart(void);
_kph_dll_method_ bool ph_isProber(void);

_kph_dll_method_ bool ph_set_cassette_slot(int cassette, int slot);
_kph_dll_method_ const char *ph_get_device(void);
_kph_dll_method_ const char *ph_get_KpjFile(void);
_kph_dll_method_ const char *ph_get_KpjConfig(void);
_kph_dll_method_ const char *ph_get_KpjSection(void);
_kph_dll_method_ bool ph_set_current_flow(char *flow);
_kph_dll_method_ const char *ph_get_lotName(void);
_kph_dll_method_ const char *ph_set_lotName(const char *lot);
_kph_dll_method_ const char *ph_get_comment(void);
_kph_dll_method_ const char *ph_get_user_comment(void);
_kph_dll_method_ void ph_set_comment(const char *comment);
_kph_dll_method_ void ph_set_user_comment(const char *comment);

_kph_dll_method_ const char *ph_get_operator(void);
_kph_dll_method_ void ph_autoDevUpdate(bool autoDev);

_kph_dll_method_ bool ph_set_retest_loc(int x, int y, int SkipBin);
_kph_dll_method_ bool ph_clear_retest_map(void);
_kph_dll_method_ bool ph_set_retest_map(bool isRetest);

_kph_dll_method_ bool ph_set_prober_code(char *pCode);

#define _KALOS_PROBER_HANDLER_H_INCLUDED
#endif  // _KALOS_PROBER_HANDLER_H_INCLUDED
