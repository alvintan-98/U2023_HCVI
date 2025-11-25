//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "DsqBoard.h"

#define DSQ_BOARD_VERSION 1

StiDsqShadow::StiDsqShadow ()
{
    memset(&m_altHs,     0, sizeof(m_altHs));
    m_hs = NULL;
    m_altHs.m_key = DSQ_HS_KEY;
    m_altHs.masterClock.frequency = 100000000.0;
    m_altHs.masterClock.source = 0;
    m_altHs.masterClock.A0Divider = 4;
    m_altHs.masterClock.A1Divider = 4;
    for (int i = 0 ; i < MAX_TIMING_SETS ; i++)
    {
        m_altHs.masterClock.C0Divider[i] = 4;
        m_altHs.masterClock.T0Divider[i] = 1;
    }

	m_altHs.flags.breakTrapEnabled      = FALSE;
	m_altHs.flags.firstFailMode         = DDP_FIRST_FAIL_CONTINUE;
	m_altHs.flags.serialDUTMatchPattern = 0xFFFF;
	m_altHs.flags.serialDUTMatchMask    = 0x0000;
    m_altHs.flags.pendingBreak          = FALSE;
    m_altHs.flags.s1 = FALSE;
    m_altHs.flags.s2 = FALSE;
    m_altHs.flags.c1 = FALSE;
    m_altHs.flags.c2 = FALSE;

	m_altHs.hram.triggerSource = DDP_HRAM_TRIGGER_MRAM;
	m_altHs.hram.storageMode = DDP_HRAM_FIRST;
	m_altHs.hram.dataMode    = DDP_HRAM_STORE_VECTORS;
    m_altHs.hram.storageType = DDP_HRAM_STORE_ALL;
	m_altHs.hram.triggerValue= 0;
    m_altHs.hram.count       = 0;
    m_altHs.hram.rollOver    = FALSE;
    m_altHs.hram.isTriggered = FALSE;

    m_altHs.KA.tSet     = 0;
    m_altHs.KA.enabled  = FALSE;

    m_altHs.runTime.burstMode   = DDP_BURST_IDLE;
    m_altHs.runTime.anyFail     = FALSE;
    m_altHs.runTime.failCount   = 0;
    m_altHs.runTime.cycleCount  = 0;
	m_altHs.mode = DDP_DSQ_INDEPENDENT;
}

StiDsqShadow::StiDsqShadow (const StiDsqShadow& source)
{
    *this = source;
}

StiDsqShadow& StiDsqShadow::operator = (const StiDsqShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiDsqShadow::~StiDsqShadow ()
{
}

BOOL StiDsqShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == DSQ_HS_KEY)
            valid = TRUE;
    return valid;
}

DsqHardwareStatus* StiDsqShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}

void StiDsqShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (DsqHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

//---------------------------------------------------------------------------

void StiDsqShadow::SetTMUMode(DDP_TMU_MODE mode, DDP_TMU_PRESCALER prescaler)
{
    DsqTmuState& hs = GetHs()->tmuStatus;
    hs.mode = mode;
	hs.preScaler = prescaler;
}


void StiDsqShadow::SetTMURange (DDP_TMU_RANGES range)
{
    GetHs()->tmuStatus.range = range;
}


void StiDsqShadow::SetTMUFreqCount (const double count)
{
    GetHs()->tmuStatus.count = count;
}


void StiDsqShadow::SetTMUMUXSelect (unsigned short select)
{
    GetHs()->tmuStatus.mux = select;
}

void StiDsqShadow::SetTMUHOLDOFF (BOOL enable, double value)
{
    DsqTmuState& hs = GetHs()->tmuStatus;
    hs.holdOffEnable = enable;
	hs.holdoff = value;
}


void StiDsqShadow::SetTMUError (DDP_TMU_ERROR errorCode)
{
    DsqTmuState& hs = GetHs()->tmuStatus;
    hs.errorCode = errorCode;
}


void StiDsqShadow::SetC0Divider(int pin, UINT divider)
{
    DsqHardwareStatus* hs = GetHs();
    hs->masterClock.C0Divider[pin] = divider;
}

void StiDsqShadow::GetC0Divider(int pin, UINT *divider)
{
    DsqHardwareStatus* hs = GetHs();
    *divider = hs->masterClock.C0Divider[pin];
}

void StiDsqShadow::SetT0Divider(int pin, UINT divider)
{
    DsqHardwareStatus* hs = GetHs();
    hs->masterClock.T0Divider[pin] = divider;
}

void StiDsqShadow::GetT0Divider(int pin, UINT *divider)
{
    DsqHardwareStatus* hs = GetHs();
    *divider = hs->masterClock.T0Divider[pin];
}

void StiDsqShadow::SetMasterClock(int src, double frequency)
{
    DsqHardwareStatus* hs = GetHs();
    hs->masterClock.frequency = frequency;
    hs->masterClock.source  = src;
}

void StiDsqShadow::GetMasterClock(int* src, double* frequency)
{
    DsqHardwareStatus* hs = GetHs();
    *frequency = hs->masterClock.frequency;
    *src = hs->masterClock.source;
}

void StiDsqShadow::SetA0Clock(UINT divider)
{
    DsqHardwareStatus* hs = GetHs();
    hs->masterClock.A0Divider = divider;
}


void StiDsqShadow::SetA1Clock(UINT divider)
{
    DsqHardwareStatus* hs = GetHs();
    hs->masterClock.A1Divider = divider;
}


void StiDsqShadow::GetHRamSetup (DDP_HRAM_STORAGE_MODE *storageMode, DDP_HRAM_DATA_MODE *dataMode, DDP_HRAM_STORE_TYPE *storageType)
{
    DsqHRAM& hram = GetHs()->hram;
    *storageMode = hram.storageMode;
    *dataMode = hram.dataMode;
    *storageType = hram.storageType;
}


void StiDsqShadow::SetHRamStatus  (int count, BOOL rollOver, BOOL isTriggered)
{
    DsqHRAM& hram = GetHs()->hram;
    hram.count       = count;
    hram.rollOver    = rollOver;
    hram.isTriggered = isTriggered;
}

void StiDsqShadow::SetKA (int tSet, BOOL enabled)
{
    DsqKA& KA  = GetHs()->KA;
    KA.tSet    = tSet;
    KA.enabled = enabled;
}

void StiDsqShadow::SetRunTime (DDP_BURST_MODE burstMode, BOOL anyFail, int failCount, int cycleCount)
{
    DsqRunTime& runTime = GetHs()->runTime;
    runTime.burstMode  = burstMode;
    runTime.anyFail    = anyFail;
    runTime.failCount  = failCount;
    runTime.cycleCount = cycleCount;
}

void StiDsqShadow::SetSFlags (BOOL s1, BOOL s2)
{
    DsqFlags& flags  = GetHs()->flags;
    flags.s1 = s1;
    flags.s2 = s2;
}

void StiDsqShadow::SetCFlags (BOOL c1, BOOL c2)
{
    DsqFlags& flags  = GetHs()->flags;
    flags.c1 = c1;
    flags.c2 = c2;
}

void StiDsqShadow::SetFlags (DDP_FIRST_FAIL_MODE firstFailMode, BOOL breakTrapEnabled, UINT serialDUTMatchPattern, UINT serialDUTMatchMask, BOOL pendingBreak)
{
    DsqFlags& flags             = GetHs()->flags;
    flags.firstFailMode         = firstFailMode;
    flags.breakTrapEnabled      = breakTrapEnabled;
    flags.serialDUTMatchPattern = serialDUTMatchPattern;
    flags.serialDUTMatchMask    = serialDUTMatchMask;
    flags.pendingBreak          = pendingBreak;
}

void StiDsqShadow::SetReadCode (STEPREG readCode)
{
    DsqRunTime& runTime = GetHs()->runTime;
    runTime.readCode = readCode;
}

void StiDsqShadow::SetJsri (STEPREG jsri)
{
    DsqRunTime& runTime = GetHs()->runTime;
    runTime.jsri = jsri;
}

void StiDsqShadow::SetStack (BOOL pspOverFlow, BOOL pspUnderFlow, BOOL lspOverFlow, BOOL lspUnderFlow, BOOL pspNotEmpty, BOOL lspNotEmpty)
{
    DsqFlags& flags    = GetHs()->flags;
    flags.pspOverFlow  = pspOverFlow;
    flags.pspUnderFlow = pspUnderFlow;
    flags.lspOverFlow  = lspOverFlow;
    flags.lspUnderFlow = lspUnderFlow;
    flags.pspNotEmpty  = pspNotEmpty;
    flags.lspNotEmpty  = lspNotEmpty;
}


StiDsqCalibration::StiDsqCalibration ()
{
}

StiDsqCalibration::StiDsqCalibration (const StiDsqCalibration& source)
{
    *this = source;
}

StiDsqCalibration& StiDsqCalibration::operator = (const StiDsqCalibration& source)
{
    return *this;
}

StiDsqCalibration::~StiDsqCalibration ()
{
}

//IMPLEMENT_SERIAL (StiDsqCalibration, CObject, 0x0001)
void StiDsqCalibration::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + DSQ_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DSQ_BOARD_VERSION)
            MakeFileError ("Dsq Board Calibration", OEMTESTER_VERSION + DSQ_BOARD_VERSION, version); 
	}
}

void StiDsqCalibration::SerializeTextOut(CStdioFile& outFile)
{
	outFile.WriteString("AC calibration factors are saved in DPC boards.\n");
}

int StiDsqCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

return 0;
}

//---------------------------------------------------------------------------

StiDsqBoard::StiDsqBoard ()
{
    m_tmuPresent = FALSE;
    ResetRegisterShadow ();
}

StiDsqBoard::StiDsqBoard (const StiDsqBoard& source)
{
    *this = source;
}

StiDsqBoard& StiDsqBoard::operator = (const StiDsqBoard& source)
{
    m_shadow = source.m_shadow;
    m_calibration = source.m_calibration;
    SetTmuPresent(source.IsTmuPresent());
    SetTmuEEProm(source.GetTmuEEProm());
    return *this;
}

StiDsqBoard::~StiDsqBoard ()
{
}

void StiDsqBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiDsqBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiDsqBoard, CObject, 0x0001)
void StiDsqBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + DSQ_BOARD_VERSION;
        ar << IsTmuPresent();
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DSQ_BOARD_VERSION)
            MakeFileError ("Dsq Board", OEMTESTER_VERSION + DSQ_BOARD_VERSION, version); 
        ar >> m_tmuPresent;
	}
    m_tmuEEProm.Serialize(ar);
    m_calibration.Serialize (ar);
}

void StiDsqBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiDsqBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiDsqBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

void StiDsqBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

//  Register code N
static UINT t_notLegalMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0xFFFE00F0, 0xFFFFFFFF, 0xFFFFFFE0, 0xFFFFFFFF, 0xFFFFFFC0, 0xFFFFFFFF, 0xFFFFF000, 0xFFFFFFFF,
    0xFFF00000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF, 0x8000F000, 0xFFFFFFFF, 0xFFFFFF80, 0xFFFFFFFF
};

BOOL StiDsqBoard::IsRegisterIllegal (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
        return t_notLegalMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register codes S, M, or N
static UINT t_noShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0xFFFE21FB, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFC, 0xFFFFFFFF, 0xFFFFF9FE, 0xFFFFFFFF,
    0xFFFC4BFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x97E5FFFF, 0xFFFFFFFF, 0xFFFFFFDF, 0xFFFFFFFF
};

BOOL StiDsqBoard::IsRegisterNoShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_noShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register code W
static UINT t_mustShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000020, 0x00000000
};

BOOL StiDsqBoard::IsRegisterMustShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_mustShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  S   = STATUS       = NO SHADOW
//  R/W = READ & WRITE = SHADOW
//  M   = MEMORY       = NO SHADOW (NOT RESETABLE)
//  W   = WRITE ONLY   = MUST SHADOW
//  N   = NOT USED     = ERROR IF ACCESSED

static STEPREG t_resetRegisters[REGISTER_SIZE] = 
{
    0x00C2,     //   0 0X0000   S   BOARD_ID
    0x0483,     //   1 0X0001   S   INVENTORY_EEPROM
    0x0000,     //   2 0X0002   R/W
    0x0000,     //   3 0X0003   S
    0x0000,     //   4 0X0004   N
    0x0000,     //   5 0X0005   N
    0x0000,     //   6 0X0006   N
    0x0000,     //   7 0X0007   N
    0x0000,     //   8 0X0008   S 
    0x0000,     //   9 0X0009   R/W   
    0x0000,     //  10 0X000A   R/W   
    0x0000,     //  11 0X000B   R/W 
    0x0000,     //  12 0X000C   R/W 
    0x0040,     //  13 0X000D   S   Not Reset   
    0x0000,     //  14 0X000E   R/W Conflict (W) Global
    0x0002,     //  15 0X000F   R/W   
    0x0000,     //  16 0X0010   R/W 
    0x0000,     //  17 0X0011   N
    0x0000,     //  18 0X0012   N
    0x0000,     //  19 0X0013   N
    0x0000,     //  20 0X0014   N
    0x0000,     //  21 0X0015   N
    0x0000,     //  22 0X0016   N
    0x0000,     //  23 0X0017   N
    0x0000,     //  24 0X0018   N 
    0x0000,     //  25 0X0019   N
    0x0000,     //  26 0X001A   N
    0x0000,     //  27 0X001B   N
    0x0000,     //  28 0X001C   N
    0x0000,     //  29 0X001D   N
    0x0000,     //  30 0X001E   N
    0x0000,     //  31 0X001F   N
    0x0000,     //  32 0X0020   N   
    0x0000,     //  33 0X0021   N
    0x0000,     //  34 0X0022   N
    0x0000,     //  35 0X0023   N
    0x0000,     //  36 0X0024   N
    0x0000,     //  37 0X0025   N
    0x0000,     //  38 0X0026   N
    0x0000,     //  39 0X0027   N
    0x0000,     //  40 0X0028   N
    0x0000,     //  41 0X0029   N
    0x0000,     //  42 0X002A   N
    0x0000,     //  43 0X002B   N
    0x0000,     //  44 0X002C   N
    0x0000,     //  45 0X002D   N
    0x0000,     //  46 0X002E   N
    0x0000,     //  47 0X002F   N
    0x0000,     //  48 0X0030   N 
    0x0000,     //  49 0X0031   N
    0x0000,     //  50 0X0032   N
    0x0000,     //  51 0X0033   N
    0x0000,     //  52 0X0034   N
    0x0000,     //  53 0X0035   N
    0x0000,     //  54 0X0036   N
    0x0000,     //  55 0X0037   N
    0x0000,     //  56 0X0038   N 
    0x0000,     //  57 0X0039   N
    0x0000,     //  58 0X003A   N 
    0x0000,     //  59 0X003B   N
    0x0000,     //  60 0X003C   N   
    0x0000,     //  61 0X003D   N   
    0x0000,     //  62 0X003E   N
    0x0000,     //  63 0X003F   N
    0x0000,     //  64 0X0040   R/W   
    0x0000,     //  65 0X0041   M
    0x0000,     //  66 0X0042   M
    0xADF6,     //  67 0X0043   M
    0x0007,     //  68 0X0044   M
    0x0000,     //  69 0X0045   N
    0x0000,     //  70 0X0046   N
    0x0000,     //  71 0X0047   N
    0x0000,     //  72 0X0048   N   
    0x0000,     //  73 0X0049   N
    0x0000,     //  74 0X004A   N
    0x0000,     //  75 0X004B   N
    0x0000,     //  76 0X004C   N
    0x0000,     //  77 0X004D   N
    0x0000,     //  78 0X004E   N
    0x0000,     //  79 0X004F   N
    0x0000,     //  80 0X0050   N     
    0x0000,     //  81 0X0051   N   
    0x0000,     //  82 0X0052   N
    0x0000,     //  83 0X0053   N
    0x0000,     //  84 0X0054   N
    0x0000,     //  85 0X0055   N
    0x0000,     //  86 0X0056   N
    0x0000,     //  87 0X0057   N
    0x0000,     //  88 0X0058   N
    0x0000,     //  89 0X0059   N
    0x0000,     //  90 0X005A   N
    0x0000,     //  91 0X005B   N
    0x0000,     //  92 0X005C   N
    0x0000,     //  93 0X005D   N
    0x0000,     //  94 0X005E   N
    0x0000,     //  95 0X005F   N
    0x0000,     //  96 0X0060   N 
    0x0000,     //  97 0X0061   N 
    0x0000,     //  98 0X0062   N
    0x0000,     //  99 0X0063   N
    0x0000,     // 100 0X0064   N
    0x0000,     // 101 0X0065   N
    0x0000,     // 102 0X0066   N
    0x0000,     // 103 0X0067   N
    0x0000,     // 104 0X0068   N
    0x0000,     // 105 0X0069   N
    0x0000,     // 106 0X006A   N
    0x0000,     // 107 0X006B   N
    0x0000,     // 108 0X006C   N
    0x0000,     // 109 0X006D   N
    0x0000,     // 110 0X006E   N
    0x0000,     // 111 0X006F   N
    0x0000,     // 112 0X0070   N
    0x0000,     // 113 0X0071   N
    0x0000,     // 114 0X0072   N
    0x0000,     // 115 0X0073   N
    0x0000,     // 116 0X0074   N
    0x0000,     // 117 0X0075   N
    0x0000,     // 118 0X0076   N
    0x0000,     // 119 0X0077   N
    0x0000,     // 120 0X0078   N
    0x0000,     // 121 0X0079   N
    0x0000,     // 122 0X007A   N
    0x0000,     // 123 0X007B   N
    0x0000,     // 124 0X007C   N
    0x0000,     // 125 0X007D   N
    0x0000,     // 126 0X007E   N
    0x0000,     // 127 0X007F   N
    0x0000,     // 128 0X0080   R/W 
    0x0000,     // 129 0X0081   R/W 
    0x0000,     // 130 0X0082   M
    0x0000,     // 131 0X0083   M
    0x0000,     // 132 0X0084   S
    0x0000,     // 133 0X0085   S
    0x0000,     // 134 0X0086   N
    0x0000,     // 135 0X0087   N
    0x0000,     // 136 0X0088   N
    0x0000,     // 137 0X0089   N
    0x0000,     // 138 0X008A   N
    0x0000,     // 139 0X008B   N
    0x0000,     // 140 0X008C   N
    0x0000,     // 141 0X008D   N
    0x0000,     // 142 0X008E   N
    0x0000,     // 143 0X008F   N
    0x0000,     // 144 0X0090   N   
    0x0000,     // 145 0X0091   N
    0x0000,     // 146 0X0092   N
    0x0000,     // 147 0X0093   N
    0x0000,     // 148 0X0094   N
    0x0000,     // 149 0X0095   N
    0x0000,     // 150 0X0096   N
    0x0000,     // 151 0X0097   N
    0x0000,     // 152 0X0098   N   
    0x0000,     // 153 0X0099   N   
    0x0000,     // 154 0X009A   N
    0x0000,     // 155 0X009B   N
    0x0000,     // 156 0X009C   N
    0x0000,     // 157 0X009D   N
    0x0000,     // 158 0X009E   N
    0x0000,     // 159 0X009F   N
    0x0000,     // 160 0X00A0   N
    0x0000,     // 161 0X00A1   N
    0x0000,     // 162 0X00A2   N
    0x0000,     // 163 0X00A3   N
    0x0000,     // 164 0X00A4   N
    0x0000,     // 165 0X00A5   N
    0x0000,     // 166 0X00A6   N
    0x0000,     // 167 0X00A7   N
    0x0000,     // 168 0X00A8   N
    0x0000,     // 169 0X00A9   N
    0x0000,     // 170 0X00AA   N
    0x0000,     // 171 0X00AB   N
    0x0000,     // 172 0X00AC   N
    0x0000,     // 173 0X00AD   N
    0x0000,     // 174 0X00AE   N
    0x0000,     // 175 0X00AF   N
    0x0000,     // 176 0X00B0   N
    0x0000,     // 177 0X00B1   N
    0x0000,     // 178 0X00B2   N
    0x0000,     // 179 0X00B3   N
    0x0000,     // 180 0X00B4   N
    0x0000,     // 181 0X00B5   N
    0x0000,     // 182 0X00B6   N
    0x0000,     // 183 0X00B7   N
    0x0000,     // 184 0X00B8   N
    0x0000,     // 185 0X00B9   N
    0x0000,     // 186 0X00BA   N
    0x0000,     // 187 0X00BB   N
    0x0000,     // 188 0X00BC   N
    0x0000,     // 189 0X00BD   N
    0x0000,     // 190 0X00BE   N
    0x0000,     // 191 0X00BF   N
    0x0000,     // 192 0X00C0   R/W
    0x0000,     // 193 0X00C1   M
    0x0000,     // 194 0X00C2   M
    0x0000,     // 195 0X00C3   M
    0x0000,     // 196 0X00C4   M
    0x0000,     // 197 0X00C5   M
    0x0000,     // 198 0X00C6   M
    0x0000,     // 199 0X00C7   M
    0x0000,     // 200 0X00C8   M
    0x0000,     // 201 0X00C9   R/W
    0x0000,     // 202 0X00CA   R/W
    0x0000,     // 203 0X00CB   S
    0x0000,     // 204 0X00CC   N
    0x0000,     // 205 0X00CD   N
    0x0000,     // 206 0X00CE   N
    0x0000,     // 207 0X00CF   N
    0x0000,     // 208 0X00D0   N
    0x0000,     // 209 0X00D1   N
    0x0000,     // 210 0X00D2   N
    0x0000,     // 211 0X00D3   N
    0x0000,     // 212 0X00D4   N
    0x0000,     // 213 0X00D5   N
    0x0000,     // 214 0X00D6   N
    0x0000,     // 215 0X00D7   N
    0x0000,     // 216 0X00D8   N
    0x0000,     // 217 0X00D9   N
    0x0000,     // 218 0X00DA   N
    0x0000,     // 219 0X00DB   N
    0x0000,     // 220 0X00DC   N
    0x0000,     // 221 0X00DD   N
    0x0000,     // 222 0X00DE   N
    0x0000,     // 223 0X00DF   N
    0x0000,     // 224 0X00E0   N
    0x0000,     // 225 0X00E1   N
    0x0000,     // 226 0X00E2   N
    0x0000,     // 227 0X00E3   N
    0x0000,     // 228 0X00E4   N
    0x0000,     // 229 0X00E5   N
    0x0000,     // 230 0X00E6   N
    0x0000,     // 231 0X00E7   N
    0x0000,     // 232 0X00E8   N
    0x0000,     // 233 0X00E9   N
    0x0000,     // 234 0X00EA   N
    0x0000,     // 235 0X00EB   N
    0x0000,     // 236 0X00EC   N
    0x0000,     // 237 0X00ED   N
    0x0000,     // 238 0X00EE   N
    0x0000,     // 239 0X00EF   N
    0x0000,     // 240 0X00F0   N
    0x0000,     // 241 0X00F1   N
    0x0000,     // 242 0X00F2   N
    0x0000,     // 243 0X00F3   N
    0x0000,     // 244 0X00F4   N
    0x0000,     // 245 0X00F5   N
    0x0000,     // 246 0X00F6   N
    0x0000,     // 247 0X00F7   N
    0x0000,     // 248 0X00F8   N
    0x0000,     // 249 0X00F9   N
    0x0000,     // 250 0X00FA   N
    0x0000,     // 251 0X00FB   N
    0x0000,     // 252 0X00FC   N
    0x0000,     // 253 0X00FD   N
    0x0000,     // 254 0X00FE   N
    0x0000,     // 255 0X00FF   N
    0x0300,     // 256 0X0100   S
    0x0000,     // 257 0X0101   S
    0x0024,     // 258 0X0102   S
    0x0000,     // 259 0X0103   S
    0x0000,     // 260 0X0104   S
    0x0000,     // 261 0X0105   S
    0x0000,     // 262 0X0106   S
    0x0000,     // 263 0X0107   S
    0x0000,     // 264 0X0108   S
    0x0000,     // 265 0X0109   S
    0x0000,     // 266 0X010A   R/W
    0x0000,     // 267 0X010B   S
    0xFFFF,     // 268 0X010C   R/W
    0x0000,     // 269 0X010D   R/W
    0x0002,     // 270 0X010E   S
    0x0000,     // 271 0X010F   R/W
    0x0003,     // 272 0X0110   R/W
    0x0003,     // 273 0X0111   R/W
    0x0003,     // 274 0X0112   M
    0x0000,     // 275 0X0113   M
    0x0000,     // 276 0X0114   N
    0x0000,     // 277 0X0115   N
    0x0000,     // 278 0X0116   N
    0x0000,     // 279 0X0117   N
    0x0000,     // 280 0X0118   N
    0x0000,     // 281 0X0119   N
    0x0000,     // 282 0X011A   N
    0x0000,     // 283 0X011B   N
    0x0000,     // 284 0X011C   N
    0x0000,     // 285 0X011D   N
    0x0000,     // 286 0X011E   N
    0x0000,     // 287 0X011F   N
    0x0000,     // 288 0X0120   S
    0x0000,     // 289 0X0121   S
    0x0000,     // 290 0X0122   S
    0x0000,     // 291 0X0123   S
    0x0000,     // 292 0X0124   S
    0x0000,     // 293 0X0125   S
    0x0000,     // 294 0X0126   S
    0x0000,     // 295 0X0127   S
    0x0000,     // 296 0X0128   S
    0x0000,     // 297 0X0129   S
    0x0000,     // 298 0X012A   S
    0x0000,     // 299 0X012B   S
    0x0000,     // 300 0X012C   S
    0x0000,     // 301 0X012D   S
    0x0000,     // 302 0X012E   S
    0x0000,     // 303 0X012F   S
    0x0000,     // 304 0X0130   S
    0x0000,     // 305 0X0131   S
    0x0000,     // 306 0X0132   S
    0x0000,     // 307 0X0133   S
    0x0000,     // 308 0X0134   S
    0x0000,     // 309 0X0135   S
    0x0000,     // 310 0X0136   S
    0x0000,     // 311 0X0137   S
    0x0000,     // 312 0X0138   S
    0x0000,     // 313 0X0139   S
    0x0000,     // 314 0X013A   S
    0x0000,     // 315 0X013B   S
    0x0000,     // 316 0X013C   S
    0x0000,     // 317 0X013D   S
    0x0000,     // 318 0X013E   S
    0x0000,     // 319 0X013F   S
    0xFFFA,     // 320 0X0140   N
    0xFB88,     // 321 0X0141   N
    0x7F88,     // 322 0X0142   N
    0x5FCA,     // 323 0X0143   N
    0xFFDA,     // 324 0X0144   N
    0xFB88,     // 325 0X0145   N
    0xFD88,     // 326 0X0146   N
    0xF7C8,     // 327 0X0147   N
    0xFFC8,     // 328 0X0148   N
    0xFF48,     // 329 0X0149   N
    0xD748,     // 330 0X014A   N
    0xFF58,     // 331 0X014B   N
    0xFFDA,     // 332 0X014C   N
    0xFF98,     // 333 0X014D   N
    0xFF88,     // 334 0X014E   N
    0xFFC8,     // 335 0X014F   N
    0xD788,     // 336 0X0150   N
    0xFFD8,     // 337 0X0151   N
    0xF7C8,     // 338 0X0152   N
    0xD788,     // 339 0X0153   N
    0x57C8,     // 340 0X0154   N
    0xFF98,     // 341 0X0155   N
    0xD708,     // 342 0X0156   N
    0xDF48,     // 343 0X0157   N
    0xFFDF,     // 344 0X0158   N
    0xF7E3,     // 345 0X0159   N
    0xFDA1,     // 346 0X015A   N
    0x5FE1,     // 347 0X015B   N
    0xDFA1,     // 348 0X015C   N
    0xFFE3,     // 349 0X015D   N
    0x57E1,     // 350 0X015E   N
    0xFFE1,     // 351 0X015F   N
    0x57E1,     // 352 0X0160   N
    0xFFE1,     // 353 0X0161   N
    0xFFE1,     // 354 0X0162   N
    0xD761,     // 355 0X0163   N
    0xFF63,     // 356 0X0164   N
    0xF743,     // 357 0X0165   N
    0xFF41,     // 358 0X0166   N
    0xF743,     // 359 0X0167   N
    0xF763,     // 360 0X0168   N
    0xFF61,     // 361 0X0169   N
    0xFF61,     // 362 0X016A   N
    0xFD33,     // 363 0X016B   N
    0x7F61,     // 364 0X016C   N
    0x7F63,     // 365 0X016D   N
    0xFF63,     // 366 0X016E   N
    0xF741,     // 367 0X016F   N
    0xFF43,     // 368 0X0170   N
    0xFF43,     // 369 0X0171   N
    0xBF41,     // 370 0X0172   N
    0xFF41,     // 371 0X0173   N
    0xFF43,     // 372 0X0174   N
    0xF743,     // 373 0X0175   N
    0xFFC3,     // 374 0X0176   N
    0xD7C1,     // 375 0X0177   N
    0xD3C1,     // 376 0X0178   N
    0xFEC1,     // 377 0X0179   N
    0xD741,     // 378 0X017A   N
    0xDF43,     // 379 0X017B   N
    0xFF41,     // 380 0X017C   N
    0xD743,     // 381 0X017D   N
    0x5741,     // 382 0X017E   N
    0xFF41,     // 383 0X017F   N
    0x0000,     // 384 0X0180   S
    0x0000,     // 385 0X0181   S
    0x0000,     // 386 0X0182   S
    0x0000,     // 387 0X0183   S
    0x0000,     // 388 0X0184   S
    0x0000,     // 389 0X0185   S
    0x0000,     // 390 0X0186   S
    0x0000,     // 391 0X0187   S
    0x0049,     // 392 0X0188   S
    0x0040,     // 393 0X0189   S
    0x0000,     // 394 0X018A   S
    0x00E0,     // 395 0X018B   S
    0x0000,     // 396 0X018C   N
    0x0000,     // 397 0X018D   N
    0x0000,     // 398 0X018E   N
    0x0000,     // 399 0X018F   N
    0x0036,     // 400 0X0190   S
    0x0000,     // 401 0X0191   R/W
    0x0000,     // 402 0X0192   S
    0x0000,     // 403 0X0193   R/W
    0x0000,     // 404 0X0194   R/W
    0x0000,     // 405 0X0195   S
    0x0000,     // 406 0X0196   S
    0x0000,     // 407 0X0197   S
    0x0000,     // 408 0X0198   S
    0x0000,     // 409 0X0199   S
    0x0000,     // 410 0X019A   S
    0x0000,     // 411 0X019B   R/W
    0x0000,     // 412 0X019C   S
    0x0000,     // 413 0X019D   R/W
    0x0000,     // 414 0X019E   R/W
    0x0000,     // 415 0X019F   N
    0x0000,     // 416 0X01A0   N
    0x0000,     // 417 0X01A1   N
    0x0000,     // 418 0X01A2   N
    0x0000,     // 419 0X01A3   N
    0x0000,     // 420 0X01A4   N
    0x0000,     // 421 0X01A5   N
    0x0000,     // 422 0X01A6   N
    0x0000,     // 423 0X01A7   N
    0x0049,     // 424 0X01A8   N
    0x0040,     // 425 0X01A9   N
    0x0000,     // 426 0X01AA   N
    0x00E0,     // 427 0X01AB   N
    0x0000,     // 428 0X01AC   N
    0x0000,     // 429 0X01AD   N
    0x0000,     // 430 0X01AE   N
    0x0000,     // 431 0X01AF   N
    0x0036,     // 432 0X01B0   N
    0x0000,     // 433 0X01B1   N
    0x0000,     // 434 0X01B2   N
    0x0000,     // 435 0X01B3   N
    0x0000,     // 436 0X01B4   N
    0x0000,     // 437 0X01B5   N
    0x0000,     // 438 0X01B6   N
    0x0000,     // 439 0X01B7   N
    0x0000,     // 440 0X01B8   N
    0x0000,     // 441 0X01B9   N
    0x0000,     // 442 0X01BA   N
    0x0000,     // 443 0X01BB   N
    0x0000,     // 444 0X01BC   N
    0x0000,     // 445 0X01BD   N
    0x0000,     // 446 0X01BE   N
    0x0000,     // 447 0X01BF   N
    0x0000,     // 448 0X01C0   S   Not Reset
    0x0000,     // 449 0X01C1   S   Not Reset
    0x0000,     // 450 0X01C2   S   Not Reset
    0x0020,     // 451 0X01C3   S
    0x0000,     // 452 0X01C4   M Conflict (W)
    0x0000,     // 453 0X01C5   W
    0x0000,     // 454 0X01C6   S Conflict (W)
    0x0000,     // 455 0X01C7   N
    0x0000,     // 456 0X01C8   N
    0x0000,     // 457 0X01C9   N
    0x0000,     // 458 0X01CA   N
    0x0000,     // 459 0X01CB   N
    0x0000,     // 460 0X01CC   N
    0x0000,     // 461 0X01CD   N
    0x0000,     // 462 0X01CE   N
    0x0000,     // 463 0X01CF   N
    0x0000,     // 464 0X01D0   N
    0x0000,     // 465 0X01D1   N
    0x0000,     // 466 0X01D2   N
    0x0000,     // 467 0X01D3   N
    0x0000,     // 468 0X01D4   N
    0x0000,     // 469 0X01D5   N
    0x0000,     // 470 0X01D6   N
    0x0000,     // 471 0X01D7   N
    0x0000,     // 472 0X01D8   N
    0x0000,     // 473 0X01D9   N
    0x0000,     // 474 0X01DA   N
    0x0000,     // 475 0X01DB   N
    0x0000,     // 476 0X01DC   N
    0x0000,     // 477 0X01DD   N
    0x0000,     // 478 0X01DE   N
    0x0000,     // 479 0X01DF   N
    0x0000,     // 480 0X01E0   N
    0x0000,     // 481 0X01E1   N
    0x0000,     // 482 0X01E2   N
    0x0000,     // 483 0X01E3   N
    0x0000,     // 484 0X01E4   N
    0x0000,     // 485 0X01E5   N
    0x0000,     // 486 0X01E6   N
    0x0000,     // 487 0X01E7   N
    0x0000,     // 488 0X01E8   N
    0x0000,     // 489 0X01E9   N
    0x0000,     // 490 0X01EA   N
    0x0000,     // 491 0X01EB   N
    0x0000,     // 492 0X01EC   N
    0x0000,     // 493 0X01ED   N
    0x0000,     // 494 0X01EE   N
    0x0000,     // 495 0X01EF   N
    0x0000,     // 496 0X01F0   N
    0x0000,     // 497 0X01F1   N
    0x0000,     // 498 0X01F2   N
    0x0000,     // 499 0X01F3   N
    0x0000,     // 500 0X01F4   N
    0x0000,     // 501 0X01F5   N
    0x0000,     // 502 0X01F6   N
    0x0000,     // 503 0X01F7   N
    0x0000,     // 504 0X01F8   N
    0x0000,     // 505 0X01F9   N
    0x0000,     // 506 0X01FA   N
    0x0000,     // 507 0X01FB   N
    0x0000,     // 508 0X01FC   N
    0x0000,     // 509 0X01FD   N
    0x0000,     // 510 0X01FE   N
    0x0000,     // 511 0X01FF   N
};

void StiDsqBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
}
