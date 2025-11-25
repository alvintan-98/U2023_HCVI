#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include <wx/string.h>
#include <wx/dynarray.h>
#include <wx/hashmap.h>
#include <wx/arrstr.h>

#include "instrument_generic/generic/IdEeprom.h"
#include "cap/area/CapArea.h"

using namespace LTXC;
using namespace Cosmos;
using namespace Core;

class EVO_PinGroupExpr;

WX_DECLARE_STRING_HASH_MAP( char*, SmcPinStatusMap );

//#define DEBUG_LOADBOARD 

struct BucketLoadboard{
	int iBucket;
	wxString strLoadboard;
};

struct SelectedBucketTasks{
	wxArrayInt m_arrBucket;
	wxArrayInt m_arrSlots;
	wxArrayInt m_arrTasks;
};


//---------------------------------------------------------------------------------
//		SmcBoard
//---------------------------------------------------------------------------------

class SmcBoard
{
	friend class SmcTesterConfig;
public:
	SmcBoard(unsigned int cage, unsigned int slot, const char* instr, const char* partNo, const char* serialNo);

	~SmcBoard();

	void setPinGroupAll(const wxString& strSlotPinGrp, EVO_PinGroupExpr *m_pinGrpExp);
	bool getSlotPins(wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins);
	bool getSlotAssocHwPins(wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins);
	void setSlotPinSel(const wxString& strSelPins);
	void setSlotAssociatedHwPins(const wxString& strSelPins);
	wxString getSlotPinSel() {return m_strSelPins;};
	wxString getSlotAssocHwPins() {return m_strSelAssocHwPins;};

    bool hasDefaultAssocHwPins() {  return (0 == m_strSelAssocHwPins.Cmp(m_strSlotPinGrp)); }

	void clearPerPinTestStatus();

	bool isTheSame(int iSlot, const char* instr, const char* partNo, const char* serialNo);

	void setLoadboard(SmcBoard* pLoadBoard) {m_pLoadBoard = pLoadBoard;};
	bool getLoadboard(){return m_pLoadBoard;};

	bool isInstrTask(const char* taskHwType) const;

	bool IsPinGroupExist(){return m_pinGroupExpAll!=NULL;};

	bool IsAllPinsSelected() {return m_bAllPinsSelected;}

    void resetPinSelections();

private:

	bool getSlotAllPins(wxArrayString& arrSlotPins);

private:
	unsigned int m_slot;
	unsigned int m_cage;
	wxString m_instr;
	//wxString hwRev;
	wxString m_partNo;
	//wxString ver;
	//wxString rev;
	wxString m_serialNo;
	bool m_bSelected;

	SmcBoard* m_pLoadBoard;

private:
	EVO_PinGroupExpr *m_pinGroupExpAll;
	wxString m_strSlotPinGrp;
	wxString m_strSelPins;
	wxString m_strSelAssocHwPins;
	bool m_bAllPinsSelected;

	//pin status(SMC_NOT_RUN, SMC_PASS, SMC_FAIL) per loop
	// key -  pin_name, 
	// value - char[loop_count] of <status> for each loop
	// 		   <status> - SMC_NOT_RUN, SMC_PASS, SMC_FAIL
	SmcPinStatusMap m_PinStatus;
};
//----------------------------------------------------------------------------------

WX_DEFINE_ARRAY_PTR(SelectedBucketTasks*, ArraySelectedBucketTasks);

WX_DEFINE_ARRAY_INT(unsigned int,ArrayOfUInts);

// the key is slot number, value is SmcBoard structure
WX_DECLARE_HASH_MAP( int, SmcBoard*, wxIntegerHash, wxIntegerEqual, SmcSlotMap );

// key is cage number, value is map of slot SmcBoard structurs
WX_DECLARE_HASH_MAP( int, SmcSlotMap*, wxIntegerHash, wxIntegerEqual, SmcMapCageSlots );

// key is Cage number, value is pointer to slot's number array
WX_DECLARE_HASH_MAP( int, ArrayOfUInts*, wxIntegerHash, wxIntegerEqual, SmcMapSlotNums );

// key is Instrument name, value is map of cage slot numbers
WX_DECLARE_STRING_HASH_MAP( SmcMapSlotNums*, SmcMapInstr );

//---------------------------------------------------------------------------------
//		SmcTesterConfig
//---------------------------------------------------------------------------------

/**
 * TODO: Add class description
 * 
 * @author   vsargsya
 */
class SmcTesterConfig 
{
public:
	static SmcTesterConfig& getInstance();

	//static bool testerLoadboard(wxString& strLbName, wxString& strLbPartNo, wxString& strLbSerialNo, int iLbInd=0);

	void bucketLoadboard(BucketLoadboard* pBucketLoadboar);

	int bucketLbNumber(){return m_iBucketLoadboard;};

	bool updateTesterLoadboards();

	bool testerInventory();

	bool getSelSlotPins(unsigned int uiCage, unsigned int iSlot, wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins); 
    bool getSelAssociatedPins(unsigned int uiCage, unsigned int iSlot, wxString& strSlotPinGrp, wxArrayString& arrSlotPins, wxString& strSelPins); 

    wxString getSelSlotPins(unsigned int uiCage, unsigned int iSlot); 
    wxString getSelAssociatedPins(unsigned int uiCage, unsigned int iSlot); 

    bool setSelSlotPinSel(unsigned int uiCage, unsigned int uiSlot, wxString& strSelPins);
    bool setSelAssocHwPins(unsigned int uiCage, unsigned int uiSlot, wxString& strSelPins);

	wxString getSlotsNotAllSelPins(const wxArrayInt& arrSlots);

	// Get all selected pinds for all selected slots
	wxString getSelPins();

	// Get all selected pinds for given slots
	wxString getSlotPins(const wxArrayInt& arrSlots);
    wxString getAssocHwPins(const wxArrayString& sarrHwTypes);
    wxString getAssocHwPins(const wxArrayInt& arrSlots);

	void getTesterCages(ArrayOfUInts& arrCages);

	void getTesterCageSlots(unsigned int uiCage, ArrayOfUInts& arrSlots);

	void getTesterTophatSlots(ArrayOfUInts& arrTophatSlots);

	wxString getSlotInstrName(unsigned int uiCage, unsigned int uiSlot);

	void getSlotInstrInfo(unsigned int uiCage, unsigned int uiSlot, wxString& name, wxString& partNo, wxString& serialNo);

#ifdef UNUSED_SMC_CODE
	void getInstrCages(wxString& strInstr, ArrayOfUInts& arrCages);
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
	void getInstrCageSlots(wxString& strInstr, unsigned int uiCage, ArrayOfUInts& arrSlots);
#endif // UNUSED_SMC_CODE

	void slotSelect(unsigned int uiCage, unsigned int uiSlot, bool bSelect);

	bool isSlotSelected(unsigned int uiCage, unsigned int uiSlot);

	void getSlots(wxArrayInt& arrSlots);

	SmcBoard* getSlot(unsigned int slot) { return m_mapSlot.find(slot) == m_mapSlot.end() ? NULL : m_mapSlot[slot];};

	void getPinGroupNames(); 

    void ResetAllPins();

#ifdef UNUSED_SMC_CODE
    void dumpTesterSlots();
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
	void dumpTesterBoards();
#endif // UNUSED_SMC_CODE

	void dumpSlotPins();

	bool getTaskInstrTypes(std::vector<std::string>& instrumentTypes, const char* taskHwType) const;

	void SelectedBucketsOfHwType(ArraySelectedBucketTasks& arrSelBucketTasks,  int iTaskInd, const char* strHardwareType);

	void LoadboardCages(wxArrayInt& arrCages, int iTaskInd, const char* strHardwareType);

#ifdef DEBUG_LOADBOARD
	void changeLoadboard(int iLb, const char* partName);
#endif //DEBUG_LOADBOARD

#define GLOBAL_TASK_LIST
#ifdef GLOBAL_TASK_LIST
#ifdef UNUSED_SMC_CODE
	void dumpGlobalTaskList();
#endif // UNUSED_SMC_CODE
#endif // GLOBAL_TASK_LIST

#ifdef UNUSED_SMC_CODE
	void dumpCustomActions();
#endif // UNUSED_SMC_CODE

	enum ESystemConfigurator
	{
		SC_UNKOWN = -1,
		SC_XSERIES = 0,
		SC_DMD,
		SC_PHX,
		SC_GENERIC,
		SC_ALL
	};

	ESystemConfigurator systemConfigurator();

	const char* sysConfiguratorName() const {return m_SystemInfos[m_eSysConfigurator]._configuratorName;};

	const char* systemTypeName() const {return m_systemTypeName.c_str();};

	bool IsTesterExists(const char* strTesterTypes);

	bool isSimulation() {return m_simMode;};   // true = simulation, false = tester hardware

	void lbOptMandTaskCages(wxArrayInt& arrCages, int iTaskInd, const char* strHardwareType);

	void lbOptMandTaskSlots(ArraySelectedBucketTasks& arrSelBucketTasks,  int iTaskInd, const char* strHardwareType);

	static bool isUtilityTask(int iTaskInd); 

	bool BoardOfTpyeExists(const char* strInstrType);

	bool IsSlotPinGroupExist(unsigned int slot);

	bool IsSlotAllPinsSelected(unsigned int uiSlot);

private:
#ifdef UNUSED_SMC_CODE
	void getInstrLtxcNames(wxArrayString&  arrInstr);
#endif // UNUSED_SMC_CODE

	unsigned int getSlotCage(unsigned int slot) { return slot / TestHeadMaxBoards(); };

	// filter out intentories 
	bool isTestableBoard(const char* pchInstrName);

//#define GLOBAL_OPTIONS
#ifdef GLOBAL_OPTIONS
	void GlobalOptions();
#endif // GLOBAL_OPTIONS

	void removeBoard(SmcBoard *pBboard);

	void insertBoard(int slot, const char* name, const char* partNo, const char* serialNo);

	void installLoadboard(SmcBoard* pLbHandler, int iLbSlot, const char* lbNamr, const char* lbPartNo, const char* lbSerialNo);

	unsigned int TestHeadMaxBoards() const {return m_SystemInfos[m_eSysConfigurator]._testHeadMaxBoards;};

	void testarLbBuckets();

private:
	struct SystemInfo
	{
		const char* 		_configuratorName;
		const unsigned int 	_testHeadMaxBoards;
	};

	static const SystemInfo m_SystemInfos[SC_ALL];

	SmcMapCageSlots m_mapTesterCageSlots;

	Cosmos::CapArea::Pointer testerBus;

	// for Phoenix tester slots
	SmcSlotMap m_mapSlot;

	SmcMapInstr m_mapInstr;

	ArrayOfUInts m_tophatSlots;
	ESystemConfigurator m_eSysConfigurator;

	std::string m_systemTypeName;

	bool        m_simMode;   // true = simulation, false = tester hardware

	// array of loadboard hendlers (one for each bucket) 
	SmcBoard** m_pLbBuckets;

	// number of buckets 
	int m_iLbBuckets;

	// number of buckets having loadboard hendlers
	int m_iBucketLoadboard;

private:

	// Constructor
	SmcTesterConfig();

	// Destructor
	~SmcTesterConfig();

	SmcTesterConfig(const SmcTesterConfig& src);
	SmcTesterConfig& operator=(const SmcTesterConfig& src);
};
