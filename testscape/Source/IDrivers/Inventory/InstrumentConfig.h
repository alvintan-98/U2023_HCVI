//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Instrument Configuration
// 
// The instrument configuration class is used to either validate the connected
// oem tester, or to simulate a potential OEM tester.
//
// All of the hardware specific information is kept in the instrument configuration.
//      Box types.
//      Box emulation information.
//      Box calibration information
//      Test Head board types.
//      Test Head board emulation information.
//      Test Head calibration information
//---------------------------------------------------------------------------

#ifndef Instrument_Config_H
#define Instrument_Config_H

#include "Box.h"
#include "TestHeadBoard.h"

#ifdef __cplusplus // Required for Solaris compatibility

struct SDetectedSlotsInfo
{
	int  m_detected_slot_types [OEM_TOTAL_HSS_SLOTS];
	CCV_STATE m_detected_slot_check_states [OEM_TOTAL_HSS_SLOTS];
	CCV_STATE m_detected_slot_calibrate_states [OEM_TOTAL_HSS_SLOTS];
	CCV_STATE m_detected_slot_verify_states [OEM_TOTAL_HSS_SLOTS];
	BOOL m_detected_slot_restored_states [OEM_TOTAL_HSS_SLOTS];
	char m_detected_slot_serial_number[OEM_TOTAL_HSS_SLOTS][STRINGSIZE + 1];
};

class INVENTORY_API StiTesterInstrumentSet : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    SYS_TYPE GetSysType (void) const {return m_sysType;}
    void SetSysType (SYS_TYPE in) {m_sysType = in;}
    BOX_TYPE GetBoxType (int box) const {return m_boxTypes[box];}
    void SetBoxType (int box, BOX_TYPE in) {m_boxTypes[box] = in;}
    TESTHEAD_SLOT_TYPE GetTHSlotType (int slot, BOOL raw = FALSE) const;
    void SetTHSlotType (int slot, TESTHEAD_SLOT_TYPE slotType, BOOL isRemoved = FALSE);
    BOOL IsBoardRemoved (int slot) const {return m_THBoardRemoved[slot];}
    // GUI helper functions.
    UINT CountSlotType       (TESTHEAD_SLOT_TYPE type) const;
    // End GUI helper functions.
    void Init(void);
    BOOL BoardHasBeenRestored (UINT slot, TESTHEAD_SLOT_TYPE in);
    StiTesterInstrumentSet (BOOL isPHX = false);
    StiTesterInstrumentSet (const StiTesterInstrumentSet&);
    StiTesterInstrumentSet& operator = (const StiTesterInstrumentSet&);
    BOOL operator == (const StiTesterInstrumentSet&) const;
    BOOL operator != (const StiTesterInstrumentSet&) const;
    BOOL operator <  (const StiTesterInstrumentSet&) const;
    BOOL operator >  (const StiTesterInstrumentSet&) const;
    virtual ~StiTesterInstrumentSet ();

	// Serialization support items
//	DECLARE_SERIAL(StiTesterInstrumentSet)
	void Serialize(CArchive& ar);
private:
    void CombineTypes   (unsigned int* types);
    void SeparateTypes  (unsigned int* types);
    void CombineRemoved (unsigned int* removed);
    void SeparateRemoved(unsigned int* removed);

private:
    SYS_TYPE            m_sysType;
    BOX_TYPE            m_boxTypes      [OEM_BOXES];
    TESTHEAD_SLOT_TYPE  m_testHeadSlots [OEM_TOTAL_HSS_SLOTS];
    BOOL                m_THBoardRemoved[OEM_TOTAL_HSS_SLOTS];
  BOOL isPHX;
};

class INVENTORY_API StiInstrumentConfig : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const StiTesterInstrumentSet& GetInstrumentSet (void) const {return m_instrumentSet;}
          StiTesterInstrumentSet& ModInstrumentSet (void)       {return m_instrumentSet;}
    SYS_TYPE GetSysType (void) const {return m_instrumentSet.GetSysType();}
    void SetSysType (SYS_TYPE in) {m_instrumentSet.SetSysType(in);}
    BOX_TYPE GetBoxType (int box) const {return m_instrumentSet.GetBoxType(box);}
    void SetBoxType (int box, BOX_TYPE in) {m_instrumentSet.SetBoxType(box, in);}
    StiBox& GetBox (int box) const {return *m_boxes[box];}
    StiBox* GetBoxPtr (int box) const {return m_boxes[box];}
    void SetBox (int box, StiBox* in) {m_boxes[box] = in;}
    const StiFlashHeader& GetBoxFlash (int box) const {return m_boxes[box]->GetFlash();}
    void SetBoxFlash (int box, const StiFlashHeader& in) {m_boxes[box]->SetFlash(in);}

    TESTHEAD_SLOT_TYPE GetTHSlotType (int slot) const {return m_instrumentSet.GetTHSlotType (slot, FALSE);}
    StiTestHeadBoard& GetTHBoard (int slot) const {return *m_THBoards[slot];}
    StiTestHeadBoard* GetTHBoardPtr (int slot) const {return m_THBoards[slot];}
    void SetTHBoard (int slot, StiTestHeadBoard* in) {m_THBoards[slot] = in;}
    UINT GetTHBoardBoardId(int slot) const;
    void SetTHBoardBoardId(int slot, UINT in);
    void SetCreatedTimeStamp() { time (&m_createdTimeStamp); }
    time_t GetCreatedTimeStamp() const {return m_createdTimeStamp;}
    BOOL IsBoardRemoved (int slot) const {return m_instrumentSet.IsBoardRemoved(slot);}
	
    StiInstrumentConfig (BOOL isPHX = false);
    StiInstrumentConfig (const StiInstrumentConfig&);
    StiInstrumentConfig& operator = (const StiInstrumentConfig&);
    BOOL operator == (const StiInstrumentConfig&) const;
    BOOL operator != (const StiInstrumentConfig&) const;
    BOOL operator <  (const StiInstrumentConfig&) const;
    BOOL operator >  (const StiInstrumentConfig&) const;
    virtual ~StiInstrumentConfig ();

	// Serialization support items
//	DECLARE_SERIAL(StiInstrumentConfig)
	void Serialize(CArchive& ar);

    void CreateBoxesAndBoardsFromSet();
    void MakeBox     (int box, BOX_TYPE in, StiBox *pBox = 0);
    void MakeTHBoard (int slot, TESTHEAD_SLOT_TYPE in);
    void MakeHiddenSequencerBoard (void);
    BOOL BoardHasBeenRestored (UINT slot, TESTHEAD_SLOT_TYPE in) 
		{return m_instrumentSet.BoardHasBeenRestored(slot, in);}

    static StiTestHeadBoard* MakeBoard (UINT slot, TESTHEAD_SLOT_TYPE type);
    static TESTHEAD_SLOT_TYPE BoardIdToType (STEPREG boardId);
    static STEPREG ValidateBoardId (STEPREG boardId);
    static INSTRUMENT_TYPE GetBoardIType    (TESTHEAD_SLOT_TYPE boardType);
    static const char* GetBoardTypeString   (TESTHEAD_SLOT_TYPE boardType);
    static const char* GetBoardPartString   (TESTHEAD_SLOT_TYPE boardType);
    static const char* GetBoardAltPartString(TESTHEAD_SLOT_TYPE boardType, unsigned int altNum=1);
    static BOOL        BoardHasDtt          (TESTHEAD_SLOT_TYPE boardType, unsigned int deviceNum=1);
    static BOOL        BoardHasCalibration  (TESTHEAD_SLOT_TYPE boardType);
    static int         BoardHasAltPartNumber(TESTHEAD_SLOT_TYPE boardType); //will return count of alternate part numbers
    static const char* GetBoxTypeString     (BOX_TYPE boxType);
    static const char* GetSysTypeString     (SYS_TYPE sysType);
    static const char* GetSysLongName       (SYS_TYPE sysType);
    static UINT        GetSysSlotCount      (SYS_TYPE sysType);
    static UINT        GetSysDsqSlot        (SYS_TYPE sysType);
    static BOX_TYPE           BoxTypeFromFlash          (const StiFlashHeader& flash);
    static TESTHEAD_SLOT_TYPE SlotTypeFromPartNumber    (const char * partNumber);
    static TESTHEAD_SLOT_TYPE SlotTypeFromAltPartNumber (const char * partNumber);
    static BOX_TYPE           BoxTypeFromPartNumber     (const char * partNumber);
    static TESTHEAD_SLOT_TYPE BoardStringToType		    (const char * boardName);
           SYS_TYPE           DetermineSysType          (void);

    void SetupHardwareStatusData(void*, BOOL initialize);
    void SetupRegisterShadow    (void*, BOOL initialize);
    BOOL SetupSequenceRegisterShadow (void);
    void RemoveSequenceRegisterShadow(void);
    void SerializeTHBoard(int slot,CArchive& ar);
    
    void SetDetectedSlotType(int slot, int slotType){m_detected_slots_info.m_detected_slot_types[slot] = slotType;}
	void SetDetectedSlotMaintInfo(int slot, CCV_STATE slotCheckState, CCV_STATE slotCalibrateState, CCV_STATE slotVerifyState);
	void SetDetectedSlotRestoredState(int slot, BOOL slotRestoredState){m_detected_slots_info.m_detected_slot_restored_states[slot] = slotRestoredState;}
	void SetSlotSerialNumber (int slot, const char* slotSerialNumber);
private:

    time_t m_createdTimeStamp;
    StiTesterInstrumentSet m_instrumentSet;
    StiBox* m_boxes [OEM_BOXES];
    StiTestHeadBoard* m_THBoards [OEM_TOTAL_HSS_SLOTS];
    
    SDetectedSlotsInfo m_detected_slots_info;
    //int  m_detected_slot_types [OEM_TOTAL_HSS_SLOTS];
  BOOL isPHX;
};
 
#ifdef _AFXDLL
extern INVENTORY_API CString GenerateCheckCalVerifyName (TESTHEAD_SLOT_TYPE boardType, VERIFY_TYPE verifyType);
extern INVENTORY_API CString GenerateCheckCalVerifyName (BOX_TYPE boxType,             VERIFY_TYPE verifyType);
#endif

#endif // __cplusplus
 
#endif
