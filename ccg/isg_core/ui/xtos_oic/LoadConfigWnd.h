#pragma once
#include <production_manager.h>
#include <iostream>
#include <fstream>
#include "LotInform.h"
#include "SynchDataItem.h"

#include "StOperatnlWnd.h"
#include "TestResults.h"
#include "CummYieldPerSite.h"

#include "WaferTestResults.h"
#include "TestProgOutput.h"
#include "ToolsEng.h"
#include "MiscWnd.h"
#include "DataBlock.h"
#include "NewHDBinInfo.h"
#include "NewSOFTBinInfo.h"
#include "MapInfo.h"
#include "MiscDialogW.h"

#define NUM_SITES               16
#define TESTPROG_IO_WIDTH       200

#define CFG_MAX_LINE_SIZE		1024
#define CFG_FILENAME_SIZE		512

//  Datalog function DEFINITIONS
#define DLG_ON					1
#define DLG_OFF					0
#define DLG_ALL_TEST			0x10
#define DLG_PASS_TEST			0x01
#define DLG_FAIL_TEST			0x02
#define DLG_DIGITAL_TEST		0x04
#define DLG_ANALOG_TEST			0x08
#define	DLG_O_STDF				1
#define	DLG_O_XML				2
#define	DLG_O_TXT				3

//extern CProgramControlForOIC mainProgMngrIntf;

// CLoadConfigWnd frame
	// CLoadConfigWnd *pMngrIntf;

class CLoadConfigWnd :  public CMDIChildWnd,
	public production_manager_interface
{
	private:
	CTestResults		*pTestResultsWnd;
	CCummYieldPerSite	*pCummYieldResultsWnd; 
	CStOperatnlWnd		*pStOperatnlWnd;
#define UPDATE_TIME_VALUE 1000

	enum LoadConfigStates { initState=0,idleState,loadingState,loadedStated,runningState,pausingState,pausedState,deviceEndEvent,errorState};	
	LoadConfigStates m_currentState;
	CWaferTestResults	*pWaferTestResults;
	CTestProgOutput		*pTestProgOutput;
	CToolsEng			*pToolsEng;
	CMiscWnd			*pMiscWnd;	
	CMiscDialogW		*pMiscDialogR;
	CNewHDBinInfo		*pm_childW_HardBinInfo;
	CNewSOFTBinInfo		*pm_childW_SoftBinInfo;
	CMapInfo			*pm_childW_MapInfo;

	CMDIChildWnd*		pWindowArray[10];
	CRect				myWindowRect[10];
	CRect				myCurrentRect;

	bool m_unloadProgramOnExit;
	bool m_dlog_activate;
	bool m_auto_datalog_fname;
	bool first;

	using CMDIChildWnd::Create;

	short int m_PauseSet;

	bool m_programLoaded;

	std::string md_programPath;
	std::string md_programName;
	std::string m_testio_buffer;
	
	std::string m_XTOS_PATTERNPATH;
	std::string m_xtosProgDir;
	std::string m_xtosProgName;
	std::string m_testerName;
	std::string m_DlogFname;
	std::string m_timeStr;
	std::string m_lotid;
	std::string m_operatorname;
	std::string m_mode;
	std::string m_date;
	std::string m_time;
	std::string m_DATALOG_DESTINATION;
	std::string m_SAPPHIRE_DIRECTORY;
	std::string m_DATALOG_PATH;
	std::string m_XTOS_CLASSPATH;
	std::string m_FLOW_NAME;

	enum{max_opt_count=32};
//#define MAX_OPTIONS_COUNT 32
	char *m_datalogOptionsDestList[max_opt_count];
	int	m_datalogOptionsCount;

	void mlf_resetSomeInfoAtStartLot(void);
	bool mlf_initDatalogOptionDestList(std::string m_filename);

	void OnDatalogReset();
	void OnDatalogReload();
	void OnDatalogOptsModify();

	CComboBox *m_comboBox_DatalogNames;
	int m_DatalogSelected_index;

public:	
		bool IsFirstDeviceOfCycle;
		bool m_enablePauseBtn;
		bool m_enableEndLotBtn;

		bool m_handlerflag;
		std::string m_curiEquipment;

		DataBlockProgType testDataBlock;
public:
	void UpdateTestProgIO(std::string buffer);
	void UpdateTestProgIO_Bool(bool clear);
	void updateLoadConfigState(LoadConfigStates state);
	std::string get_program_name();

	CLotConfirm InfoDlg;
    CLotInform myStartLot;
	CLoadConfigWnd();           // protected constructor used by dynamic creation
	BOOL Create(LPCTSTR szTitle, LONG style = 0,
				const RECT& rect = rectDefault,
				CMDIFrameWnd* pParent = NULL);
	//inline CLoadConfigWnd* setFuncPtrMngrIntf(CProgramControlForOIC *ptrForMngrIntf) (pMngrIntf=ptrForMngrIntf; return pMngrIntf);
	inline const bool unloadProgramOnExit(void) const { return m_unloadProgramOnExit; }
	inline bool unloadProgramOnExit(bool b)  { m_unloadProgramOnExit = b; return m_unloadProgramOnExit; }
	inline unsigned long setLotSize(unsigned long lSize = 0) { testDataBlock.m_lotSize = lSize; return testDataBlock.m_lotSize; }

	virtual bool equipmentStatusChange(const std::string &equipmentID, bool loadStatus, bool mappingEquipment, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool lotStart(std::string &lotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool subLotStart(std::string &subLotID, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool mapStart(std::string &mapID, long &mapNumber, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool mapEnd(const std::string &mapID, const long mapNumber, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool subLotEnd(const std::string &subLotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool lotEnd(const std::string &lotID, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool deviceStart(long site, long &deviceNumber, bool isMap, long x, long y, long z, const _TIMEVAL_ &startTime, const _TIMEVAL_ &runTime);
	virtual bool deviceEnd(const sitesReady &siteInfo, long &status, long &softBin, long &hardBin, const std::string &softBinID, const std::string &hardBinID, bool isMap, const _TIMEVAL_ &endTime, const _TIMEVAL_ &runTime);
	virtual bool modifySitesReady(const std::vector<sitesReady> &siteReadyList);

	inline std::string set_m_XTOS_PATTERPATH(char str[]) { m_XTOS_PATTERNPATH = str; return m_XTOS_PATTERNPATH;}
	inline std::string set_m_xtosProgDir(char str[]) { m_xtosProgDir = str; return m_xtosProgDir;}
	inline std::string set_m_xtosProgName(char str[]) { m_xtosProgName = str; return m_xtosProgName;}
	inline std::string set_m_testerName(char str[]) { m_testerName = str; return m_testerName;}
	inline std::string set_m_DlogFname(char str[]) { m_DlogFname = str; return m_DlogFname;}
	inline std::string set_m_timeStr(char str[]) { m_timeStr = str; return m_timeStr;}
	inline std::string set_m_lotid(char str[]) { m_lotid = str; return m_lotid;}
	inline std::string set_m_operatorname(char str[]) { m_operatorname = str; return m_operatorname;}
	inline std::string set_m_mode(char str[]) { m_mode = str; return m_mode;}
	inline std::string set_m_date(char str[]) { m_date = str; return m_date;}
	inline std::string set_m_time(char str[]) { m_time = str; return m_time;}
	inline std::string set_m_DATALOG_DESTINATION(char str[]) { m_DATALOG_DESTINATION = str; return m_DATALOG_DESTINATION;}
	inline std::string set_m_SAPPHIRE_DIRECTORY(char str[]) { m_SAPPHIRE_DIRECTORY = str; return m_SAPPHIRE_DIRECTORY;}
	inline std::string set_m_DATALOG_PATH(char str[]) { m_DATALOG_PATH = str; return m_DATALOG_PATH;}
	inline std::string set_m_XTOS_CLASSPATH(char str[]) { m_XTOS_CLASSPATH = str; return m_XTOS_CLASSPATH;}
	inline std::string set_m_FLOW_NAME(char str[]) { m_FLOW_NAME = str; return m_FLOW_NAME;}

	inline std::string set_m_XTOS_PATTERPATH(std::string str) { m_XTOS_PATTERNPATH = str; return m_XTOS_PATTERNPATH;}
	inline std::string set_m_xtosProgDir(std::string str) { m_xtosProgDir = str; return m_xtosProgDir;}
	inline std::string set_m_xtosProgName(std::string str) { m_xtosProgName = str; return m_xtosProgName;}
	inline std::string set_m_testerName(std::string str) { m_testerName = str; return m_testerName;}
	inline std::string set_m_DlogFname(std::string str) { m_DlogFname = str; return m_DlogFname;}
	inline std::string set_m_timeStr(std::string str) { m_timeStr = str; return m_timeStr;}
	inline std::string set_m_lotid(std::string str) { m_lotid = str; return m_lotid;}
	inline std::string set_m_operatorname(std::string str) { m_operatorname = str; return m_operatorname;}
	inline std::string set_m_mode(std::string str) { m_mode = str; return m_mode;}
	inline std::string set_m_date(std::string str) { m_date = str; return m_date;}
	inline std::string set_m_time(std::string str) { m_time = str; return m_time;}
	inline std::string set_m_DATALOG_DESTINATION(std::string str) { m_DATALOG_DESTINATION = str; return m_DATALOG_DESTINATION;}
	inline std::string set_m_SAPPHIRE_DIRECTORY(std::string str) { m_SAPPHIRE_DIRECTORY = str; return m_SAPPHIRE_DIRECTORY;}
	inline std::string set_m_DATALOG_PATH(std::string str) { m_DATALOG_PATH = str; return m_DATALOG_PATH;}
	inline std::string set_m_XTOS_CLASSPATH(std::string str) { m_XTOS_CLASSPATH = str; return m_XTOS_CLASSPATH;}
	inline std::string set_m_FLOW_NAME(std::string str) { m_FLOW_NAME = str; return m_FLOW_NAME;}

	inline std::string get_m_XTOS_PATTERPATH(void) {  return m_XTOS_PATTERNPATH;}
	inline std::string get_m_xtosProgDir(void) {  return m_xtosProgDir;}
	inline std::string get_m_xtosProgName(void) {  return m_xtosProgName;}
	inline std::string get_m_testerName(void) {  return m_testerName;}
	inline std::string get_m_DlogFname(void) {  return m_DlogFname;}
	inline std::string get_m_timeStr(void) {  return m_timeStr;}
	inline std::string get_m_lotid(void) {  return m_lotid;}
	inline std::string get_m_operatorname(void) {  return m_operatorname;}
	inline std::string get_m_mode(void) {  return m_mode;}
	inline std::string get_m_date(void) {  return m_date;}
	inline std::string get_m_time(void) {  return m_time;}
	inline std::string get_m_DATALOG_DESTINATION(void) {  return m_DATALOG_DESTINATION;}
	inline std::string get_m_SAPPHIRE_DIRECTORY(void) {  return m_SAPPHIRE_DIRECTORY;}
	inline std::string get_m_DATALOG_PATH(void) {  return m_DATALOG_PATH;}
	inline std::string get_m_XTOS_CLASSPATH(void) {  return m_XTOS_CLASSPATH;}
	inline std::string get_m_FLOW_NAME(void) {  return m_FLOW_NAME;}

	inline std::string erase_m_xtosProgDir(int x, int y ) { return(m_xtosProgDir.erase(x,y)); }
	inline std::string erase_m_xtosProgName(int x, int y ) { return(m_xtosProgName.erase(x,y)); }
	inline std::string erase_m_testerName(int x, int y ) { return(m_testerName.erase(x,y)); }
	inline std::string erase_m_DlogFname(int x, int y ) { return(m_DlogFname.erase(x,y)); }
	inline std::string erase_m_timeStr(int x, int y ) { return(m_timeStr.erase(x,y)); }
	inline std::string erase_m_lotid(int x, int y ) { return(m_lotid.erase(x,y)); }
	inline std::string erase_m_operatorname(int x, int y ) { return(m_operatorname.erase(x,y)); }
	inline std::string erase_m_mode(int x, int y ) { return(m_mode.erase(x,y)); }
	inline std::string erase_m_date(int x, int y ) { return(m_date.erase(x,y)); }
	inline std::string erase_m_time(int x, int y ) { return(m_time.erase(x,y)); }
	inline std::string erase_m_DATALOG_DESTINATION(int x, int y ) { return(m_DATALOG_DESTINATION.erase(x,y)); }
	inline std::string erase_m_SAPPHIRE_DIRECTORY(int x, int y ) { return(m_SAPPHIRE_DIRECTORY.erase(x,y)); }
	inline std::string erase_m_DATALOG_PATH(int x, int y ) {return( m_DATALOG_PATH.erase(x,y)); }
	inline std::string erase_m_XTOS_CLASSPATH(int x, int y ) { return(m_XTOS_CLASSPATH.erase(x,y)); }
	inline std::string erase_m_FLOW_NAME(int x, int y ) { return(m_FLOW_NAME.erase(x,y)); }

	void SetXtosPatternPath(CString dirPath);
	CString GetXtosPatternPath(void);

	void SetXtosClassPath(CString dirPath);
	CString GetXtosClassPath(void); 

	void DisableSites();

	afx_msg int set_datalog(unsigned int DLG_STATE, unsigned int DLG_TEST=0, unsigned int DLG_SAMP_RATE=0, unsigned int DLG_SAMP_START=0, unsigned int DLG_SAMP_LIMIT=0, unsigned int DLG_OUTPUT=0, const char *DLG_FILE_NAME=NULL, const char *DLG_PATH=NULL);
	int set_datalog(unsigned int DLG_STATE, const char *dummy);

// Implementation
	CStatic *ptrHandlerTypeTxt;
protected:
	static CMenu NEAR menu;     // menu for all HELLO windows
	// Buttons
	CButton *ptrLoadBtn;
	CButton *handlerTypeBtn;
	CButton *unloadCurrentProgramBtn;
	CButton *bigStartResumeBtn;

	// Static Texts
	CStatic *ptrProgPathTxt;
	CStatic *ptrProgLoadStatus;

	UINT m_nIDColor;
	COLORREF m_clrText;
	CButton *btnTest_Mode;

	int lotID;
	int lotSize;
	CTime *currentTestTime;
//	int m_handlerflag;
	// message handlers
	void OnLoadProgramBtnPressed();
	void OnLoadHandlerTypeBtnPressed();
	void OnBnClickedUnloadBtn();
	void OnStartResumeBtnPressed();
	void OnBnClickedExit();

///////
	DECLARE_DYNCREATE(CLoadConfigWnd)
protected:
	virtual ~CLoadConfigWnd();
	// message handlers
	//{{AFX_MSG(CHelloWnd)
	afx_msg void OnPaint();
	afx_msg void OnColor();
	afx_msg void OnCustomColor();
	afx_msg void OnUpdateColor(CCmdUI* pCmdUI);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
public:
	// // This function is to called the main Dialog to save the positions and sizes of the windows in memory/file for a latter use
	void myOnSaveWindowsPositions(void);
	// // to relocate and to resize windows to saved positions
	void myOnLoadWindowsPositions(void);
};

