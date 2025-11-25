//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// Instrument Configuration
// 
// The instrument configuration class is used to either validate the connected
// oem tester, or to simulate a potential OEM tester.
//---------------------------------------------------------------------------
// History: (new at the top)
// 2010-07-17 Lew Mullen
//   Changed number of slots for SYS_ASLX from 22 to 24.
//   LbSupport.cpp uses it as the maximum chicklet slot number.

#include "InstrumentConfig.h"
#include "StiException.h"
#include "Instruments.h"    // Boards and Boxes.
#include <ctype.h>
#include <assert.h>
#include <sys/stat.h>


#define INSTRUMENT_CONFIG_VERSION 0
// Revision history.
// 1 = original.
// 2 = added remove flag to retain calibration factors of removed boards.
// 0 = dirty hack

void StiTesterInstrumentSet::Init ()
{
    int i;
    SetSysType (SYS_ANYCX);
    for (i = 0 ; i < OEM_BOXES ; i++)
        SetBoxType (i, BOX_EMPTY);
    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
    {
        SetTHSlotType (i, TH_SLOT_EMPTY);
        m_THBoardRemoved[i] = FALSE;
    }
  if (!isPHX) { // no XSeries SBA nor SBB on PHX
    SetTHSlotType (0, TH_SLOT_SBB);
    SetTHSlotType (1, TH_SLOT_SBA);
  }
}

StiTesterInstrumentSet::StiTesterInstrumentSet (BOOL isPHX) :
  isPHX(isPHX)
{
    Init();
}

StiTesterInstrumentSet::StiTesterInstrumentSet (const StiTesterInstrumentSet& source)
{
    *this = source;
}

StiTesterInstrumentSet& StiTesterInstrumentSet::operator = (const StiTesterInstrumentSet& source)
{
    int i;
    SetSysType (source.GetSysType());
    for (i = 0 ; i < OEM_BOXES ; i++)
        SetBoxType (i, source.GetBoxType(i));
    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
        SetTHSlotType (i, source.GetTHSlotType(i, TRUE), source.m_THBoardRemoved[i]);
    return *this;
}

BOOL StiTesterInstrumentSet::operator < (const StiTesterInstrumentSet& rightSide) const
{
    BOOL invalid = FALSE;
    int i;
    for (i = 2 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
        if (rightSide.GetTHSlotType(i) != TH_SLOT_EMPTY && rightSide.GetTHSlotType(i) != TH_SLOT_SBB)
            if (rightSide.GetTHSlotType(i) != GetTHSlotType(i))
                invalid = TRUE;
    for (i = 0 ; i < TESTHEAD_BOX ; i++)
        if (rightSide.GetBoxType(i) != BOX_EMPTY)
            if (rightSide.GetBoxType(i) != GetBoxType(i))
                invalid = TRUE;
    return invalid;
}

BOOL StiTesterInstrumentSet::operator == (const StiTesterInstrumentSet& rightSide) const
{
    BOOL equal = TRUE;
    int i;

    for (i = 0 ; i < OEM_BOXES ; i++)
    {
        if (GetBoxType (i) != rightSide.GetBoxType(i))
            equal = FALSE;
    }
    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
    {
        if (GetTHSlotType (i) != rightSide.GetTHSlotType(i))
            equal = FALSE;
    }
    return equal;
}

BOOL StiTesterInstrumentSet::operator != (const StiTesterInstrumentSet& rightSide) const
{
    return ! (*this == rightSide);
}

BOOL StiTesterInstrumentSet::operator >  (const StiTesterInstrumentSet& rightSide) const
{
    return (! (*this == rightSide) && ! (*this < rightSide));
}

TESTHEAD_SLOT_TYPE StiTesterInstrumentSet::GetTHSlotType (int slot, BOOL raw) const 
{
    TESTHEAD_SLOT_TYPE slotType = m_testHeadSlots[slot];
    if (! raw && m_THBoardRemoved[slot] == TRUE)
        slotType = TH_SLOT_EMPTY;
    return slotType;
}

UINT StiTesterInstrumentSet::CountSlotType (TESTHEAD_SLOT_TYPE type) const
{
    UINT count = 0;
    int i;
    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
        if (GetTHSlotType(i) == type)
            count++;
    return count;
}

void StiTesterInstrumentSet::SetTHSlotType (int slot, TESTHEAD_SLOT_TYPE slotType, BOOL isRemoved)
{
    m_testHeadSlots [slot] = slotType;
    m_THBoardRemoved[slot] = isRemoved;
}
BOOL StiTesterInstrumentSet::BoardHasBeenRestored(UINT slot, TESTHEAD_SLOT_TYPE slotType)
{
//------------------------------------------------------------------------------
// Determine if the board type in the particular alot has been returned to the system.
//------------------------------------------------------------------------------
    BOOL restored = FALSE;
    if (slotType == m_testHeadSlots[slot] && m_THBoardRemoved[slot] == TRUE)
    {
         m_THBoardRemoved[slot] = FALSE;
         restored = TRUE;
    }
    return restored;
}

StiTesterInstrumentSet::~StiTesterInstrumentSet ()
{
}

void StiTesterInstrumentSet::CombineTypes(unsigned int* combined)
{
    int i;
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if ((i % OEM_TESTHEAD_SLOTS) < ACTUAL_TESTHEAD_SLOTS)
            combined[i] = m_testHeadSlots[i];
        else
            combined[i] = 0;

    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        combined[i] += (m_testHeadSlots[i + OEM_TOTAL_SLOTS] << 16);
}

void StiTesterInstrumentSet::CombineRemoved(unsigned int* combined)
{
    int i;
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        combined[i] = m_THBoardRemoved[i];
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        combined[i] += (m_THBoardRemoved[i + OEM_TOTAL_SLOTS] << 16);
}

void StiTesterInstrumentSet::SeparateTypes(unsigned int* combined)
{
    int i;
    for (i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
		if ((TESTHEAD_SLOT_TYPE) (combined[i] & 0x0000FFFF) < TH_SLOT_MAX) 
	        m_testHeadSlots[i] = (TESTHEAD_SLOT_TYPE) (combined[i] & 0x0000FFFF);
		else 
			m_testHeadSlots[i] = TH_SLOT_EMPTY;
    for (i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
		if ((TESTHEAD_SLOT_TYPE) ((combined[i] & 0xFFFF0000) >> 16) < TH_SLOT_MAX) 
			m_testHeadSlots[i + OEM_TOTAL_SLOTS] = (TESTHEAD_SLOT_TYPE) ((combined[i] & 0xFFFF0000) >> 16);
		else
			m_testHeadSlots[i + OEM_TOTAL_SLOTS] = TH_SLOT_EMPTY;
}

void StiTesterInstrumentSet::SeparateRemoved(unsigned int* combined)
{
    int i;
    for (i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
		if ((TESTHEAD_SLOT_TYPE) (combined[i] & 0x0000FFFF) < TH_SLOT_MAX) 
			m_THBoardRemoved[i] = (TESTHEAD_SLOT_TYPE) combined[i];
		else
			m_THBoardRemoved[i] = TH_SLOT_EMPTY;
	for (i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
		if ((TESTHEAD_SLOT_TYPE) ((combined[i] & 0xFFFF0000) >> 16) < TH_SLOT_MAX) 
			m_THBoardRemoved[i + OEM_TOTAL_SLOTS] = (TESTHEAD_SLOT_TYPE) ((combined[i] & 0xFFFF0000) >> 16);
		else
			m_THBoardRemoved[i + OEM_TOTAL_SLOTS] = TH_SLOT_EMPTY;
}

//IMPLEMENT_SERIAL (StiTesterInstrumentSet, CObject, 0x0001)
void StiTesterInstrumentSet::Serialize(CArchive& ar)
{
//------------------------------------------------------------------------------
// Read or Write Instrument config file with board/box layout and calibration factors.
//------------------------------------------------------------------------------
    int i;
    unsigned int combined[OEM_TOTAL_SLOTS];

    CObject::Serialize(ar);
    if (ar.IsStoring())
    {   // Store
        ar << OEMTESTER_VERSION + INSTRUMENT_CONFIG_VERSION;
        for (i = 0 ; i < OEM_BOXES ; i++)
            ar << GetBoxType(i);
        CombineTypes(combined);
        for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
            ar << combined[i];
        CombineRemoved(combined);
        ar << m_sysType;
        for (i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
            ar << combined[i];
    }
    else
    {   // loading
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > OEMTESTER_VERSION || (version & 0x0000FFFF) > INSTRUMENT_CONFIG_VERSION+1)
            MakeFileError ("Instrument Configuration", OEMTESTER_VERSION + INSTRUMENT_CONFIG_VERSION, version); 
        for (i = 0 ; i < OEM_BOXES ; i++)
            ar >> (int&) m_boxTypes[i];
        for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
            ar >> combined[i];
        SeparateTypes(combined);
        if ((version & 0x0000FFFF) == 0 || (version & 0x0000FFFF) > 1 )
        {
            ar >> (int&) m_sysType;
            for (i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
                ar >> combined[i];
            SeparateRemoved(combined);
        }
    }
}

StiInstrumentConfig::StiInstrumentConfig (BOOL isPHXl) :
  m_instrumentSet(isPHXl), isPHX(isPHXl)
{
    int i;

    m_createdTimeStamp = 0;
    for (i = 0 ; i < OEM_BOXES ; i++)
        m_boxes[i] = NULL;
    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
        m_THBoards[i] = NULL;
  if (!isPHX) { // no XSeries SBA SBB nor SEQ on PHX
    MakeTHBoard(SBBSLOT, TH_SLOT_SBB);
    MakeTHBoard(SBASLOT, TH_SLOT_SBA);
    MakeHiddenSequencerBoard ();
  }
}

StiInstrumentConfig::StiInstrumentConfig (const StiInstrumentConfig& source)
{
    *this = source;
}

StiInstrumentConfig& StiInstrumentConfig::operator = (const StiInstrumentConfig& source)
{
    int i;
//    EmptyAndInit();
    m_createdTimeStamp = source.m_createdTimeStamp;
    m_instrumentSet = source.GetInstrumentSet();
    CreateBoxesAndBoardsFromSet();

    for (i = 0 ; i < OEM_BOXES ; i++)
    {
        if (source.m_boxes[i])
            *m_boxes[i] = *source.m_boxes[i];
    }

    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
    {
        if (source.m_THBoards[i])
            *m_THBoards[i] = *source.m_THBoards[i];
    }

    return *this;
}

BOOL StiInstrumentConfig::operator <  (const StiInstrumentConfig& rightSide) const
{
    return GetInstrumentSet() < rightSide.GetInstrumentSet();
}

BOOL StiInstrumentConfig::operator == (const StiInstrumentConfig& rightSide) const
{
    return GetInstrumentSet() == rightSide.GetInstrumentSet();
}

BOOL StiInstrumentConfig::operator != (const StiInstrumentConfig& rightSide) const
{
    return GetInstrumentSet() != rightSide.GetInstrumentSet();
}

BOOL StiInstrumentConfig::operator >  (const StiInstrumentConfig& rightSide) const
{
    return GetInstrumentSet() > rightSide.GetInstrumentSet();
}

void StiInstrumentConfig::MakeHiddenSequencerBoard()
{
  if (!isPHX) // no XSeries SBA SBB nor SEQ on PHX
//    if (m_THBoards[SEQSLOT] == NULL)
    {
		delete m_THBoards[SEQSLOT];
        m_THBoards[SEQSLOT] = new StiSequencerBoard();
        m_instrumentSet.SetTHSlotType (SEQSLOT, TH_SLOT_SBB, FALSE);
    }
}

StiInstrumentConfig::~StiInstrumentConfig ()
{
    int i;

    for (i = 0 ; i < OEM_BOXES ; i++)
        delete m_boxes[i];

    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
        delete m_THBoards[i];
}

//IMPLEMENT_SERIAL (StiInstrumentConfig, CObject, 0x0001)
void StiInstrumentConfig::Serialize(CArchive& ar)
{
//------------------------------------------------------------------------------
// Read or Write Instrument config file with board/box layout and calibration factors.
//------------------------------------------------------------------------------
    int i;

    CObject::Serialize(ar);
    m_instrumentSet.Serialize(ar);
    if (ar.IsStoring())
    {   // Store
        ar << m_createdTimeStamp;
    }
    else
    {   // loading
        ar >> m_createdTimeStamp;
        CreateBoxesAndBoardsFromSet();
    }

    for (i = 0 ; i < OEM_BOXES ; i++)
        if (m_boxes[i])
            m_boxes[i]->Serialize(ar);
    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
        if (m_THBoards[i])
//          m_THBoards[i]->Serialize(ar);
            // boards information saved to different files in UNIX for compatibility
            SerializeTHBoard(i, ar);
}

#ifdef WIN32
void StiInstrumentConfig::SerializeTHBoard(int slot, CArchive& ar)
{
    m_THBoards[slot]->Serialize(ar);
}
#else

//#include "TraceMessage.h"

extern "C" void EnvisionGetInventoryDir(char * dir);


static BOOL LoadBoard(StiTestHeadBoard& board, char * filename)
{
		CArchive ar;
        ar.SetStoring(FALSE);
        ar.open(filename, std::ios::in | std::ios::binary );
        if (!ar.good())
        {
            return FALSE;
        }
        board.Serialize(ar);
        ar.close();

		return TRUE;
}

static void SaveBoard(StiTestHeadBoard& board, char * filename)
{
    StiTestHeadBoard savedBoard;

    try
    {
    	if (board.GetCalibrated () == CCV_NOT_RUN) 
		return; // don't save empty file
		
        if (LoadBoard(savedBoard,filename)==TRUE
	    && board.ModEEProm()==savedBoard.GetEEProm() 
            && board.GetLastCalTime()==savedBoard.GetLastCalTime()
            && board.GetCalibrated ()==savedBoard.GetCalibrated ())
            return;
    }
    catch (StiFileVersionException &f)
    {

    }

    CArchive ar;
    ar.SetStoring(TRUE);
    ar.open(filename, std::ios::out | std::ios::binary);
    chmod(filename, 438);
    board.Serialize(ar);
    ar.close();
}

void StiInstrumentConfig::SerializeTHBoard(int slot,CArchive& ar)
{
    // Debug
    bool pwrUpDebug = (getenv("DCTM_DEBUG_TRMD")!=NULL);
    FILE *fp = NULL;
    if( pwrUpDebug )
    {
        fp = fopen("/tmp/Dctm_debug.txt", "a");
        fprintf(fp, "StiInstrumentConfig::SerializeTHBoard: slot %i ENTERING\n", slot);
        fflush(fp);
    }

    char filename[512];
    char calDir[512];
    char boardName[20];

    strcpy(boardName,GetBoardTypeString(m_instrumentSet.GetTHSlotType(slot, TRUE)));
    for (size_t i=0; i<strlen(boardName); i++) {
        boardName[i] = tolower(boardName[i]);
    }

    EnvisionGetInventoryDir(calDir);
    if( pwrUpDebug ) fprintf(fp, "StiInstrumentConfig::SerializeTHBoard:  calDir=%s\n", calDir);
    if( pwrUpDebug ) fflush(fp);

    if (!m_THBoards[slot])
        return;

    if (ar.IsStoring())
    {
        sprintf(filename,"%s%s-%d",calDir,boardName,slot);
        SaveBoard(*(m_THBoards[slot]),filename);
    }
    else
    {
        sprintf(filename,"%s%s-%d",calDir,boardName,slot);
        try
        {
            LoadBoard(*(m_THBoards[slot]),filename);
        }
        catch (StiFileVersionException &f)
        {
            if (!isPHX) // no XSeries SBA SBB nor SEQ on PHX
                MakeTHBoard(slot, m_instrumentSet.GetTHSlotType(slot, TRUE));
        }
    }

    if( pwrUpDebug )
    {
        fprintf(fp, "StiInstrumentConfig::SerializeTHBoard:  EXITING\n");
        fclose(fp);
        fflush(fp);
    }
}
#endif

void StiInstrumentConfig::CreateBoxesAndBoardsFromSet()
{
  if (!isPHX) { // no XSeries SBA SBB nor SEQ on PHX
//------------------------------------------------------------------------------
// Replace all the existing board classes with new ones created using the instrument set.
// This functions wipes out any existing calibration or shadow.
//------------------------------------------------------------------------------
    int i;
    StiTestHeadBoard* newBoard;
    TESTHEAD_SLOT_TYPE type;
    for (i = 0 ; i < OEM_BOXES ; i++)
        MakeBox(i, GetBoxType(i));
    for (i = 0 ; i < OEM_TOTAL_HSS_SLOTS ; i++)
    {
        type = m_instrumentSet.GetTHSlotType(i, TRUE);
        newBoard = MakeBoard(i, type);
        delete m_THBoards[i];
        m_THBoards[i] = newBoard;
        m_instrumentSet.SetTHSlotType (i, type, m_instrumentSet.IsBoardRemoved(i));
    }
    MakeHiddenSequencerBoard ();
  }
}

UINT StiInstrumentConfig::GetTHBoardBoardId(int slot) const 
{
    UINT boardId = 0xFFFF;
    if (m_THBoards[slot])
        boardId = m_THBoards[slot]->GetBoardId();
    if (IsBoardRemoved(slot))
        boardId = 0xFFFF;
    return boardId;
}

void StiInstrumentConfig::SetTHBoardBoardId(int slot, UINT in)
{
    if (m_THBoards[slot])
        if (! IsBoardRemoved(slot))
            m_THBoards[slot]->SetBoardId(in);
}

void StiInstrumentConfig::SetDetectedSlotMaintInfo(int slot, CCV_STATE slotCheckState, CCV_STATE slotCalibrateState, CCV_STATE slotVerifyState)
{
	m_detected_slots_info.m_detected_slot_check_states[slot] = slotCheckState;
	m_detected_slots_info.m_detected_slot_calibrate_states[slot] = slotCalibrateState;
	m_detected_slots_info.m_detected_slot_verify_states[slot] = slotVerifyState;
}

void StiInstrumentConfig::SetSlotSerialNumber (int slot, const char* slotSerialNumber)
{
	strncpy(m_detected_slots_info.m_detected_slot_serial_number[slot], slotSerialNumber, 8);
	m_detected_slots_info.m_detected_slot_serial_number[slot][STRINGSIZE] = '\0';//04/05/2010 - sboyajya: SPR 128763
}

struct BrdRef      
{   // Translate Board Id Registers, strings, etc.
    UINT boardId;
    TESTHEAD_SLOT_TYPE slotType;
    INSTRUMENT_TYPE instrumentType;
    UINT  instrumentCount;
    UINT  slotMap;
    UINT  properties;
    const char* shortName;
   const  char* longName;
    const char* partNumber;
};

// BoardHas()
#define IPROP_DTT           0x00000001
#define IPROP_CALIBRATION   0x00000002
#define IPROP_ALTERNATE     0x00000004
#define IPROP_DTT_DEV2      0x00000010  // extra digital thermometer at device address 2
#define IPROP_DTT_DEV3      0x00000020  // extra digital thermometer at device address 3

//NOTE:  IMPORTANT!!!!!
// These files must have data for every SLOT_TYPE:
//   /vobs/testscape/Source/IDrivers/Inventory/GOemTester.h
//   /vobs/testscape/Source/IDrivers/Inventory/InstrumentConfig.cpp
//   /vobs/cx_test_programs/Maintenance/SysInventory/SysInventory.cpp (this file)

static BrdRef brdReference[] =
{
  // This array contains data for every SLOT_TYPE.  It is not order-dependent,
  // (except the terminator must be at the end).
  // No harm will occur if the other entries are not in order.
  // Please try to keep all entries in the same order as the enum, for editing convenience.

//                              instrument  instrument
// boardId  slotType              Type        Count   slotMap   properties  shortName   longName         partNumber
// -------  --------              ----        -----   -------   ----------  ---------   --------         ----------
    0x0000, TH_SLOT_EMPTY,      ITYPE_NONE,     0,  0xFFFFFFFF, 0x00000000, "Empty",    "Empty",        "SLOTEMPT", 
    0x007A, TH_SLOT_SBB,        ITYPE_NONE,     0,  0x00000001, 0x00000000, "Sbb",      "Sbb",          "956-0164", 
    0x0079, TH_SLOT_SBA,        ITYPE_NONE,     0,  0x00000002, 0x00000001, "Sba",      "Sba",          "974-0162", 
    0x00FF, TH_SLOT_SSBA,       ITYPE_NONE,     0,  0x00000002, 0x00000001, "Ssba",     "Ssba",         "974-0021",
    0x0089, TH_SLOT_OVI,        ITYPE_CHANNEL,  8,  0x00FFFFFC, 0x00000003, "Ovi",      "OVI",          "974-0122", 
    0x009E, TH_SLOT_DSP,        ITYPE_NONE,     0,  0x00FFFFFC, 0x00000002, "Dsp",      "Dsp",          "956-0158", 
    0x009E, TH_SLOT_DIG,        ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000003, "Dig",      "Digitizer",    "974-0120", // Dsp Rider
    0x009E, TH_SLOT_AWG,        ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000003, "Awg",      "AWG",          "974-0121", // Dsp Rider
    0x0125, TH_SLOT_DPC2,       ITYPE_PIN,     16,  0x00FFFFFC, 0x00000003, "Dpc2",     "Dpc2",         "974-0293",
    0x00C1, TH_SLOT_DPC,        ITYPE_PIN,     16,  0x00FFFFFC, 0x00000003, "Dpc",      "Dpc",          "974-0217", 
    0x00C2, TH_SLOT_DSQ,        ITYPE_NONE,     0,  0x00FFFFFC, 0x00000003, "Dsq",      "Dsq",          "974-0218", 
    0xFF00, TH_SLOT_DDP,        ITYPE_NONE,     0,  0x00FFFFFC, 0x00000000, "Ddp",      "Ddp",          "974-DDP ", // Subsystem
    0x009A, TH_SLOT_RFTRAY,     ITYPE_NONE,     0,  0x00FFFFFC, 0x00000003, "Rft",      "Rft",          "974-RFRI", 
    0x00C2, TH_SLOT_TMU_RIDER,  ITYPE_NONE,     0,  0x00FFFFFC, 0x00000003, "Tmu",      "Tmu",          "974-TMU ", 
    0x00D7, TH_SLOT_VI16,       ITYPE_CHANNEL, 16,  0x00FFFFFC, 0x00000003, "Vi16",     "VI16",         "974-0230", 
    0x03E9, TH_SLOT_FCS,        ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000033, "Fcs",      "FCS",          "974-1001",
    0x00E5, TH_SLOT_HVDP,       ITYPE_PIN,     16,  0x00FFFFFC, 0x00000001, "Hvdp",     "Hvdp",         "974-0242", 
    0x009E, TH_SLOT_DIGHR,      ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000007, "DigHR",    "HR Digitizer", "974-0240", // Dsp Rider
    0x009E, TH_SLOT_AWGHR,      ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000007, "AwgHR",    "HR AWG",       "974-0239", // Dsp Rider
    0x00E2, TH_SLOT_DIGHS,      ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000003, "DigHS",    "HS Digitizer", "974-0241", 
    0x00E3, TH_SLOT_SBC,        ITYPE_NONE,     0,  0x00000002, 0x00000001, "SBC",      "SBC",          "956-0227", 
    0x009E, TH_SLOT_DSPHR,      ITYPE_NONE,     0,  0x00FFFFFC, 0x00000001, "DspHR",    "DspHR",        "956-0158", // ???
    0x00F6, TH_SLOT_HVVI,       ITYPE_CHANNEL,  8,  0x00FFFFFC, 0x00000033, "HvVi",     "HV VI",        "974-0259", 
    0x00EF, TH_SLOT_AWGHS,      ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000003, "AwgHS",    "HS AWG",       "974-0250", 
    0x0111, TH_SLOT_PPVI,       ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000033, "PpVi",     "PP VI",        "974-0273", 
    0x03F0, TH_SLOT_PECFX,      ITYPE_PIN,     16,  0x00FFFFFC, 0x00000001, "PecFx",    "PecFx",        "974-1008", 
    0x03F2, TH_SLOT_TMBDFX,     ITYPE_NONE,     0,  0x00FFFFFC, 0x00000001, "TmbdFx",   "TmbdFx",       "974-1010", 
    0x03F1, TH_SLOT_FACFX,      ITYPE_NONE,     0,  0x00FFFFFC, 0x00000000, "FacFx",    "FacFx",        "974-1009", // FX Rider
    0x03F1, TH_SLOT_FACFX,      ITYPE_NONE,     0,  0x00FFFFFC, 0x00000000, "FacFx",    "FacFx",        "974-1630", // FX Rider
    0x03F4, TH_SLOT_REFCLKFX,   ITYPE_NONE,     0,  0x00FFFFFC, 0x00000000, "RefClkFx", "RefClkFx",     "956-1012", // FX Rider
    0x03F3, TH_SLOT_TMUFX,      ITYPE_NONE,     0,  0x00FFFFFC, 0x00000000, "TmuFx",    "TmuFx",        "956-1011", // FX Rider
    0xFF00, TH_SLOT_LTXFX,      ITYPE_NONE,     0,  0x00FFFFFC, 0x00000000, "Fx",       "LtxFx",        "974-1009", // Subsystem
    0x03F6, TH_SLOT_HCOVI,      ITYPE_CHANNEL,  8,  0x00FFFFFC, 0x00000003, "HcOvi",    "HC OVI",       "974-1014", 
    0x03EC, TH_SLOT_DIGHSB,     ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000003, "DigHsb",   "DigHsb",       "974-1004", 
    0x0401, TH_SLOT_VI16B,      ITYPE_CHANNEL, 16,  0x00FFFFFC, 0x00000003, "Vi16B",    "VI16B",        "974-1025", 
    0x03ED, TH_SLOT_AWGHSB,     ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000003, "AwgHsb",   "AwgHsb",       "974-1005", 
    0x0408, TH_SLOT_FEMCON,     ITYPE_NONE,     0,  0x00FFFFFC, 0x00000000, "FEMCON",   "FEMCON",       "974-1032", 
    0x0415, TH_SLOT_QTMU,       ITYPE_CHANNEL,  4,  0x00FFFFFC, 0x00000003, "Qtmu",     "Qtmu",         "974-1045", 
    0x00DC, TH_SLOT_RFEXP,      ITYPE_NONE,    40,  0x000000E6, 0x00000000, "RFSE",     "RFSE",         "974-1068", //  slot 230
    0x0431, TH_SLOT_QFVI,       ITYPE_CHANNEL,  4,  0x00FFFFFC, 0x00000003, "Qfvi",     "Qfvi",         "974-1073", 
    0x0426, TH_SLOT_PECHV,      ITYPE_PIN,     16,  0x00FFFFFC, 0x00000001, "PecHv",    "PecHv",        "974-1062", 
    0x0424, TH_SLOT_PECHS,      ITYPE_PIN,     16,  0x00FFFFFC, 0x00000001, "PecHs",    "PecHs",        "974-1060",
    0x0425, TH_SLOT_PECHD,      ITYPE_PIN,     32,  0x00FFFFFC, 0x00000001, "PecHd",    "PecHd",        "974-1061",
    0x0463, TH_SLOT_DCTM,       ITYPE_CHANNEL,  4,  0x00FFFFFC, 0x00000003, "Dctm",     "Dctm",         "974-1123",
  { 0x04F8, TH_SLOT_AXIA,       ITYPE_NONE,     0,  0x003FFFFC, 0x00000000, "AXIA",     "ASL Adapter",  "974-1272"},
  { 0x0500, TH_SLOT_PMUX,       ITYPE_NONE,     0,  0x000000C4, 0x00000001, "PMUX",     "Pocket Mux",   "974-1280"},
  { 0x0516, TH_SLOT_DVM_CHCD,   ITYPE_CHANNEL,  2,  0x00FFFFFC, 0x00000000, "Dvm_CHCD", "Dvm_CHCD",     "974-1302"},
    0x051D, TH_SLOT_VS1K,       ITYPE_CHANNEL, 	8,  0x00FFFFFC, 0x00000000, "VS1K",     "VS1K",         "974-1309", 
    0x04E5, TH_SLOT_HSIO,       ITYPE_PIN,     32,  0x00FFFFFC, 0x00000001, "Hsio",     "Hsio",         "974-1253", 
    0x066F, TH_SLOT_PADPS1,     ITYPE_PIN,      4,  0x00FFFFFC, 0x00000001, "PaDps1",   "PADPS1",       "974-1647", 
    0x0431, TH_SLOT_QFVI,       ITYPE_CHANNEL,  4,  0x00FFFFFC, 0x00000003, "Qfvi",     "Qfvi",         "974-2034", 
    // ---- Insert new boards above this line ----
    //The 0xFFFF in the first field of the TH_SLOT_UNKNOWN entry is the terminator.
    0xFFFF, TH_SLOT_UNKNOWN,    ITYPE_NONE,     0,  0x00000000, 0x00000000, "UNKNOWN",  "UNKNOWN",      "974-0000", // Insert new board in front of this one.
    0xFFFF, TH_SLOT_MAX,        ITYPE_NONE,     0,  0x00000000, 0x00000000, "MAX",      "MAX",          "974-MAX "      
};

struct AltRef      
{   // Translate extra part numbers to slot type enums.
    TESTHEAD_SLOT_TYPE slotType;
    const char* altPartNumber;
};

static AltRef altBoardReference[] =
{   // This table allows multiple part numbers for one instrument.
    TH_SLOT_SSBA,       "974-0026",
    TH_SLOT_SSBA,       "974-1046",
    TH_SLOT_SSBA,       "974-1674",
    TH_SLOT_DIGHR,      "865-2288",
    TH_SLOT_AWGHR,      "865-2287",
    TH_SLOT_SBB,        "956-0249",
    TH_SLOT_SBB,        "956-0192",
    TH_SLOT_SBB,        "956-0260",
    TH_SLOT_SBB,        "956-1030",
    TH_SLOT_TMBDFX,     "974-1012", /* Base TMBDFX programmed as TH_TMBDFX_REFCLK */
    TH_SLOT_TMBDFX,     "974-1011", /* Base TMBDFX programmed as TH_TMBDFX_TMU */
    TH_SLOT_TMBDFX,     "974-0500", /* Base TMBDFX programmed as TH_TMBDFX_TMU_REFCLK */
    TH_SLOT_TMBDFX,     "974-1107", /* Base TMBDFX programmed as TH_TMBDFX_DIR */
    TH_SLOT_TMBDFX,     "974-1108", /* Base TMBDFX programmed as TH_TMBDFX_DIR_TMP */
    TH_SLOT_TMBDFX,     "974-1109", /* Base TMBDFX programmed as TH_TMBDFX_DIR_REFCLK */
    TH_SLOT_TMBDFX,     "974-1110", /* Base TMBDFX programmed as TH_TMBDFX_DIR_TMP_REFCLK */
    TH_SLOT_QTMU,       "974-1111",    
    TH_SLOT_QTMU,       "982-1111",    
    TH_SLOT_QTMU,       "982-1045",    
    TH_SLOT_DCTM,       "982-1123",    
    TH_SLOT_HVVI,       "982-0259",    
    TH_SLOT_QFVI,       "982-1073",    
	TH_SLOT_QFVI,       "974-1165",   
	TH_SLOT_QFVI,       "974-1603",   
    TH_SLOT_AWGHSB,     "974-1157",
    // Osprey (PHX) ported instrument partnumbers.
    TH_SLOT_QFVI,       "979-1562", // QFVI - Top-level FRU
    TH_SLOT_QFVI,       "974-1562", //      - BaseBoard
    TH_SLOT_QFVI,       "979-2034", // FPVI - Top-level FRU
                                    // FPVI is considered FPVIx from testscape point of view (DCV only)
    TH_SLOT_HVVI,       "979-1565", // HVVI - Top-level FRU
    TH_SLOT_HVVI,       "974-1565", //      - BaseBoard
    TH_SLOT_QTMU,       "979-1568", // QTMP - Top-level FRU
    TH_SLOT_QTMU,       "974-1568", //      - BaseBoard
    TH_SLOT_DCTM,       "979-1571", // DCTM - Top-level FRU
    TH_SLOT_DCTM,       "974-1571", //      - BaseBoard
    TH_SLOT_EMPTY,      "000-0000"
};

struct BoxRef        // Translate Board Id Registers, strings. 
{
    UINT boardId;
    BOX_TYPE boxType;
    const char* shortName;
    const char* partNumber;
};

static BoxRef boxReference[] =
{   // Order dependent based on BOX_TYPE enum value.
    0x0000, BOX_EMPTY,          "Empty",        "974-NONE",
    0x0000, BOX_TESTHEAD,       "TestHead",     "956-0164",
    0x0000, BOX_UNKNOWN,        "Unknown",      "974-UNKN",
    0x0000, BOX_UNUSED1,        "StingRay",     "974-0200",
    0x0000, BOX_UNUSED2,        "AWG",          "974-0103",
    0x0000, BOX_UNUSED3,        "IQ Modulator", "974-0082",
    0x0000, BOX_SME,            "Sme",          "974-0158",
    0x0000, BOX_METERMAN,       "MeterMan",     "974-GPIB",
    0x0000, BOX_GPIB,           "Gpib",         "610-0026",
    0xFFFF, BOX_MAX,            "MAX",          "974-MAX "
};

struct SysRef        // Translate back plance EEProms to system types, strings. 
{
    UINT unusedField;
    SYS_TYPE sysType;
    UINT  cages;
    UINT  slotsPerCage;
    UINT  dsqSlot;
    BOOL  useVarient;
    const char* shortName;
    const char* longName;
    const char* partNumber;
    const char* varient;
};

static SysRef sysReference[] =
{   // This table is not order dependent; all lookup is by searching the table.
  { 0x007A, SYS_CX  ,       1,  22,  11, FALSE,  "CX" ,     "Fusion CX",          "956-0164", "00" },
  { 0x007A, SYS_POKY,       1,  20,  10, FALSE,  "POKY",    "POKY",               "956-0192", "00" },
  { 0x007A, SYS_AMX,        1,  22,  17,  TRUE,  "RX",      "Fusion RX",          "956-0249", "00" },
  { 0x007A, SYS_COBRA,      4,  22,  17,  TRUE,  "EX",      "Fusion EX",          "956-0249", "01" },
  { 0x007A, SYS_DMX,        1,   9,   6, FALSE,  "DX",      "Fusion DX",          "956-0260", "00" },
  { 0xFFFF, SYS_ANYCX,      4,  22,  11, FALSE,  "Any CX",  "Any Fusion CX",      "956-ANY ", "00" },
  { 0x007A, SYS_MX,         2,  22,  17,  TRUE,  "MX",      "Fusion MX",          "956-1030", "00" },
  { 0x007A, SYS_MX20C,      1,  22,  17,  TRUE,  "MX20C",   "Fusion MX20C",       "956-1030", "20" },
  { 0x007A, SYS_ASLX,       1,  24,  17, FALSE,  "ASLx",    "ASLx",               "956-1273", "00" },
    //Some ASLx Backplane EEPROM's are conforming to the "956-1273" number, so ASLX Backplane P/N
    //should be checked using "974-1273" or "956-1273" since all ASLx Backplane EEPROM's are not corrected.
  { 0x007A, SYS_ASLX,       1,  24,  17, FALSE,  "ASLx",    "ASLx",               "974-1273", "00" },
    // SYS_UNKNOWN must be the last entry in this table
  { 0xFFFF, SYS_UNKNOWN,    1,  22,   0, FALSE,  "Unknown", "Unknown Back Plane", "956-UNKN", "00" }
};

TESTHEAD_SLOT_TYPE StiInstrumentConfig::BoardIdToType (STEPREG boardId)
{
    BrdRef* part = brdReference;
    while (part->boardId != 0xFFFF)
    {
        if (part->boardId == boardId)
            return part->slotType;
        part++;
    }
    return TH_SLOT_EMPTY;
}

STEPREG StiInstrumentConfig::ValidateBoardId (STEPREG boardId)
{
    BrdRef* part = brdReference;
    part++; // Skip over empty slot type.
    while (part->boardId != 0xFFFF)
    {
        if (part->boardId == boardId)
            return boardId;
        part++;
    }
    return 0xFFFF;
}

TESTHEAD_SLOT_TYPE StiInstrumentConfig::BoardStringToType        (const char * boardName)
{
    BrdRef* part = brdReference;
    part++; // Skip over empty slot type.
    while (part->boardId != 0xFFFF)
    {
#ifndef WIN32
        if (strcasecmp(part->shortName,boardName)==0)
#else
        if (_stricmp(part->shortName,boardName)==0)
#endif
            return part->slotType;
        part++;
    }
    return TH_SLOT_EMPTY;
}

// Returns a pointer to the table entry for the specified board type.
// If there is no entry, returns the entry for TH_SLOT_UNKNOWN
// The caller does not need to check for NULL.
static BrdRef* GetBoardReference(TESTHEAD_SLOT_TYPE boardType)
{
    BrdRef* part = brdReference;
    while (part->boardId != 0xFFFF)
    {
        if (part->slotType == boardType)
            return part; // Found it
        part++;
    }
    return part;
}

INSTRUMENT_TYPE StiInstrumentConfig::GetBoardIType (TESTHEAD_SLOT_TYPE boardType)
{
    BrdRef* part = GetBoardReference(boardType);
    return part->instrumentType;
}

const char* StiInstrumentConfig::GetBoardTypeString (TESTHEAD_SLOT_TYPE boardType)
{
    BrdRef* part = GetBoardReference(boardType);
    return part->shortName;
}

//return the board name in the altBoardReference table
//this is because sometimes different name is used for different part number 
//with the same slot type
const char* StiInstrumentConfig::GetBoardPartString (TESTHEAD_SLOT_TYPE boardType)
{
    BrdRef* part = GetBoardReference(boardType);
    return part->partNumber;
}

const char* StiInstrumentConfig::GetBoardAltPartString (TESTHEAD_SLOT_TYPE boardType, unsigned int altNum)
{
    AltRef* part = altBoardReference;
    while (part->slotType != TH_SLOT_EMPTY)
    {
        if (part->slotType == boardType)
            if (--altNum==0)
                return part->altPartNumber;
        part++;
    }
    return part->altPartNumber;
}


BOOL StiInstrumentConfig::BoardHasDtt (TESTHEAD_SLOT_TYPE boardType, unsigned int deviceNum)
{
    BOOL   retVal=FALSE;
    BrdRef* part = GetBoardReference(boardType);
    switch (deviceNum)
    {
    case 1:
        retVal = part->properties & IPROP_DTT;
        break;
    case 2:
        retVal = part->properties & IPROP_DTT_DEV2;
        break;
    case 3:
        retVal = part->properties & IPROP_DTT_DEV3;
        break;
    }
    return retVal;
}

const char* StiInstrumentConfig::GetBoxTypeString (BOX_TYPE boxType)
{
    return boxReference[boxType].shortName;
}

// Returns a pointer to the table entry for the specified system type.
// If there is no entry, returns the entry for TH_SLOT_UNKNOWN
// The caller does not need to check for NULL.
static SysRef* GetSysReference(SYS_TYPE sysType)
{
    SysRef* sys = sysReference;
    while (sys->sysType != SYS_UNKNOWN)
    {
        if (sys->sysType == sysType)
            return sys; // Found it
        sys++;
    }
    return sys;
}

const char* StiInstrumentConfig::GetSysTypeString (SYS_TYPE sysType)
{
    SysRef* sys = GetSysReference(sysType);
    return sys->shortName;
}

const char* StiInstrumentConfig::GetSysLongName (SYS_TYPE sysType)
{
    SysRef* sys = GetSysReference(sysType);
    return sys->longName;
}

UINT StiInstrumentConfig::GetSysSlotCount (SYS_TYPE sysType)
{
    SysRef* sys = GetSysReference(sysType);
    return sys->slotsPerCage;
}

UINT StiInstrumentConfig::GetSysDsqSlot (SYS_TYPE sysType)
{
    SysRef* sys = GetSysReference(sysType);
    return sys->dsqSlot;
}

#ifdef WIN32

const char* ccvTypes[] = 
{
    "Checker",
    "Calibration",
    "Verify"
};

INVENTORY_API CString GenerateCheckCalVerifyName (TESTHEAD_SLOT_TYPE boardType, VERIFY_TYPE verifyType)
{
    BrdRef* part = GetBoardReference(boardType);
    CString nameString = part->shortName;
    nameString += ccvTypes[verifyType];
    return nameString;
}

INVENTORY_API CString GenerateCheckCalVerifyName (BOX_TYPE boxType, VERIFY_TYPE verifyType)
{
    CString nameString = boxReference[boxType].shortName;    // Must add in string table.
    nameString += ccvTypes[verifyType];
    return nameString;
}
#endif

BOX_TYPE StiInstrumentConfig::BoxTypeFromFlash (const StiFlashHeader& flash)
{
//------------------------------------------------------------------------------
// Boxes are identified by the contents of the flash's part number.
//------------------------------------------------------------------------------
    return BoxTypeFromPartNumber(flash.GetPartNumber());
}

BOX_TYPE StiInstrumentConfig::BoxTypeFromPartNumber (const char * partNumber)
{
    BoxRef* part = boxReference;
    while (part->boardId != 0xFFFF)
    {
        if (strcmp(part->partNumber, partNumber) == 0)
            return part->boxType;
        part++;
    }
    return BOX_UNKNOWN;
}

TESTHEAD_SLOT_TYPE StiInstrumentConfig::SlotTypeFromPartNumber (const char * partNumber)
{
    BrdRef* part = brdReference;
    while (part->boardId != 0xFFFF)
    {
        if (strcmp(part->partNumber, partNumber) == 0)
            return part->slotType;
        part++;
    }
    return SlotTypeFromAltPartNumber (partNumber);
}

TESTHEAD_SLOT_TYPE StiInstrumentConfig::SlotTypeFromAltPartNumber (const char * partNumber)
{
    AltRef* part = altBoardReference;
    while (part->slotType != TH_SLOT_EMPTY)
    {
        if (strcmp(part->altPartNumber, partNumber) == 0)
            return part->slotType;
        part++;
    }
    return TH_SLOT_EMPTY;
}

SYS_TYPE StiInstrumentConfig::DetermineSysType ()
{
    if (isPHX) // no XSeries SBA SBB nor SEQ on PHX
        return SYS_EX; // TODO for now hardcode to EX for PHX

    StiTestHeadBoard* testHeadBoard = GetTHBoardPtr(SBBSLOT);
    if (testHeadBoard)
    {
        SysRef* part = sysReference;
        const char* partNumber = testHeadBoard->GetEEProm().GetPartNumber();
        const char* varient    = testHeadBoard->GetEEProm().GetBoardVersion();
        while (part->sysType != SYS_UNKNOWN) /* SYS_UNKNOWN is last */
        {
            if ((strcmp(part->partNumber, partNumber) == 0) && (part->useVarient == FALSE))
                return part->sysType;
            else if ((strcmp(part->partNumber, partNumber) == 0) && (part->useVarient == TRUE) &&
                     (strcmp(part->varient, varient) == 0))
                return part->sysType;
            part++;
        }
    }
    return SYS_UNKNOWN;
}


void StiInstrumentConfig::MakeBox(int box, BOX_TYPE type, StiBox *pBox)
{
    if (box>=OEM_BOXES)
        return;

    SetBoxType (box, type);
    StiBox* newBox = NULL;

    switch (type)
    {
    case BOX_EMPTY:
          newBox = NULL;
          break;
    case BOX_TESTHEAD:
          newBox = new StiTestHead();
          break;
//    BOX_UNKNOWN:
//    BOX_STINGRAY:
//    BOX_AWG:
//    BOX_IQ_MODULATOR:
    case BOX_RFGEN:
        newBox = pBox ? pBox : new StiBox();
        break;
    case BOX_SME:
          newBox = new StiSmeBox();
          break;
//    BOX_METERMAN:
//    BOX_MAX:
    default:
          newBox = new StiBox();
          break;
    }

    if (m_boxes[box])
        delete m_boxes[box];

    m_boxes[box] = newBox;
}

StiTestHeadBoard* StiInstrumentConfig::MakeBoard (UINT slot, TESTHEAD_SLOT_TYPE type)
{
    StiTestHeadBoard* newBoard = NULL;

    switch (type)
    {
    case TH_SLOT_EMPTY:
          newBoard = NULL;
          break;
    case TH_SLOT_SBB:
          newBoard = new StiTesterBoard();
          break;
    case TH_SLOT_SBA:
          newBoard = new StiSbaBoard();
          break;
    case TH_SLOT_SSBA:
          newBoard = new StiSsbaBoard();
          break;
    case TH_SLOT_HVVI:
          newBoard = new StiHvviBoard();
          break;
    case TH_SLOT_HCOVI:
          newBoard = new StiHcoviBoard();
          break;
    case TH_SLOT_OVI:
          newBoard = new StiViBoard(8);
          break;
    case TH_SLOT_VI16:
          newBoard = new StiViBoard(16);
          break;
    case TH_SLOT_VI16B:
          newBoard = new StiViBoard(16, TRUE);
          break;
    case TH_SLOT_HVDP:
          newBoard = new StiHvdpBoard();
          break;
    case TH_SLOT_DPC:
          newBoard = new StiDpcBoard();
          break;
    case TH_SLOT_DPC2:
          newBoard = new StiDpcBoard();
          break;
    case TH_SLOT_DSQ:
          newBoard = new StiDsqBoard();
          break;
    case TH_SLOT_DIGHR:
          newBoard = new StiDigHRBoard();
          break;
    case TH_SLOT_AWGHR:
          newBoard = new StiAwgHRBoard();
          break;
    case TH_SLOT_PECFX:
          newBoard = new StiPecfxBoard();
          break;
#ifdef     WIN32
	// Testscape does not support DCTM/Pechd/hs/hv
    case TH_SLOT_DCTM:
    case TH_SLOT_PECHV:
    case TH_SLOT_PECHS:
    case TH_SLOT_PECHD:
    case TH_SLOT_HSIO:
    case TH_SLOT_PADPS1:
          newBoard = NULL;
          break;
#else  /* !WIN32 */
	case TH_SLOT_DCTM:
		newBoard = new DctmBoard();
		break;
    case TH_SLOT_PECHV:
          newBoard = new StiPechvBoard();
          break;
    case TH_SLOT_PECHS:
          newBoard = new StiPechsBoard();
          break;
    case TH_SLOT_PECHD:
          newBoard = new StiPechdBoard();
          break;
   case TH_SLOT_PECUNKNOWN:
          newBoard = new StiPecUnknownBoard();
          break;
    case TH_SLOT_HSIO:
       newBoard = new StiHsioBoard();
          break;
#endif /* !WIN32 */
    case TH_SLOT_TMBDFX:
          newBoard = new StiTmbdfxBoard();
          break;
    case TH_SLOT_DIGHSB:
          newBoard = new StiDigHsbBoard();
          break;
    case TH_SLOT_AWGHSB:
          newBoard = new StiAwgHsbBoard(slot);
          break;
    case TH_SLOT_QTMU:
          newBoard = new QtmuBoard();
          break;
	case TH_SLOT_QFVI:
		  newBoard = new StiQfviBoard();
          break;
#ifdef     WIN32
	case TH_SLOT_PMUX:
		newBoard = new StiPmuxBoard();
		break;
#endif
	default:
          newBoard = new StiTestHeadBoard();
          break;
    }
    return newBoard;
}

void StiInstrumentConfig::MakeTHBoard (int slot, TESTHEAD_SLOT_TYPE type)
{
    if (slot>=OEM_TOTAL_HSS_SLOTS)
        return;

    StiTestHeadBoard* newBoard = MakeBoard(slot, type);
    if (newBoard == NULL && m_THBoards[slot])   // Slot has become empty.
        m_instrumentSet.SetTHSlotType (slot, m_instrumentSet.GetTHSlotType(slot, TRUE), TRUE);
    else
    {
        if (m_THBoards[slot])
            delete m_THBoards[slot];
        m_THBoards[slot] = newBoard;
        m_instrumentSet.SetTHSlotType (slot, type, FALSE);
    }
}

void StiInstrumentConfig::SetupHardwareStatusData(void* statusData, BOOL initialize)
{
    int slot;
    char* boardData = (char*) statusData;

    for (slot = 0 ; slot < OEM_TOTAL_HSS_SLOTS ; slot++)
    {
        if (m_THBoards[slot])
            m_THBoards[slot]->SetHardwareStatusAddress(boardData, initialize);
        boardData += SLOT_SHADOW_SIZE;
    }
}

void StiInstrumentConfig::SetupRegisterShadow(void* regData, BOOL initialize)
{
    int slot;
    char* boardData = (char*) regData;

    for (slot = 0 ; slot < OEM_TOTAL_HSS_SLOTS ; slot++)
    {
        if (m_THBoards[slot])
            m_THBoards[slot]->SetRegisterShadowAddress(boardData, initialize);
        boardData += REGISTER_SHADOW_SIZE;
    }
}

BOOL StiInstrumentConfig::SetupSequenceRegisterShadow()
{
//---------------------------------------------------------------------------
// use local space as a temporary shadow for sequencer recording.
//---------------------------------------------------------------------------
    int slot;
    BOOL setupDone = TRUE;

    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (m_THBoards[slot])
            if (! IsBoardRemoved(slot))
                setupDone &= m_THBoards[slot]->SetupSequenceRegisterShadow();
    return setupDone;
} 

void StiInstrumentConfig::RemoveSequenceRegisterShadow()
{
//---------------------------------------------------------------------------
// use local space as a temporary shadow for sequencer recording.
//---------------------------------------------------------------------------
    int slot;

    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (m_THBoards[slot])
            m_THBoards[slot]->RemoveSequenceRegisterShadow();
} 

BOOL StiInstrumentConfig::BoardHasCalibration (TESTHEAD_SLOT_TYPE boardType)
{
    BrdRef* part = GetBoardReference(boardType);
    return part->properties & IPROP_CALIBRATION;
}

int StiInstrumentConfig::BoardHasAltPartNumber (TESTHEAD_SLOT_TYPE boardType)
{
    int count=0;
        AltRef* part = altBoardReference;
        while (part->slotType != TH_SLOT_EMPTY)
        {
            if (part->slotType == boardType)
                count++;
            part++;
        }
        return count;
}
