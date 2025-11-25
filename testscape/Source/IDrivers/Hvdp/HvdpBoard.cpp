//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Hvdp board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "HvdpBoard.h"

#define HVDP_BOARD_VERSION 1

StiHvdpShadow::StiHvdpShadow ()
{
    memset(&m_altHs, 0, sizeof(m_altHs));
    m_hs = NULL;
    m_altHs.m_key = HVDP_HS_KEY;
}

StiHvdpShadow::StiHvdpShadow (const StiHvdpShadow& source)
{
    *this = source;
}

StiHvdpShadow& StiHvdpShadow::operator = (const StiHvdpShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiHvdpShadow::~StiHvdpShadow ()
{
}

HvdpHardwareStatus* StiHvdpShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}


void StiHvdpShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (HvdpHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

void StiHvdpShadow::SetPinRelay(UINT pin, HVDP_PIN_RELAY relay, HVDP_RELAY_COMMAND rlycmd)
{
    GetHs()->pinRelayState[pin][relay] = rlycmd;
}

void StiHvdpShadow::SetBusRelay (HVDP_BUS_RELAY relay, HVDP_RELAY_COMMAND rlycmd)
{
    GetHs()->busRelayState[relay] = rlycmd;
}

void StiHvdpShadow::SetDpcSlot (UINT slotDPC)
{
    GetHs()->DPCSlot = slotDPC;
}

//---------------------------------------------------------------------------

StiHvdpCalibration::StiHvdpCalibration ()
{
    SetForceGain     (1.0);
    SetForceOffset   (0.0);
}

StiHvdpCalibration::StiHvdpCalibration (const StiHvdpCalibration& source)
{
    *this = source;
}

StiHvdpCalibration& StiHvdpCalibration::operator = (const StiHvdpCalibration& source)
{
    SetForceGain     (source.GetForceGain    ());
    SetForceOffset   (source.GetForceOffset  ());
    return *this;
}

StiHvdpCalibration::~StiHvdpCalibration ()
{
}

//IMPLEMENT_SERIAL (StiHvdpCalibration, CObject, 0x0001)
void StiHvdpCalibration::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + HVDP_BOARD_VERSION;
        ar << GetForceGain    ();
        ar << GetForceOffset  ();
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > HVDP_BOARD_VERSION)
            MakeFileError ("Hvdp Board Calibration", OEMTESTER_VERSION + HVDP_BOARD_VERSION, version); 
        ar >> m_forceGain  ;
        ar >> m_forceOffset;
	}
}

void StiHvdpCalibration::SerializeTextOut(CStdioFile& outFile)
{
}

int StiHvdpCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

return 0;
}

//---------------------------------------------------------------------------

StiHvdpBoard::StiHvdpBoard ()
{
//---------------------------------------------------------------------------
// Categorize registers for shadowing.
//---------------------------------------------------------------------------
	// Registers to be Shadowed
	// End Registers to be Shadowed
}

StiHvdpBoard::StiHvdpBoard (const StiHvdpBoard& source)
{
    *this = source;
}

StiHvdpBoard& StiHvdpBoard::operator = (const StiHvdpBoard& source)
{
    m_shadow = source.m_shadow;
    m_calibration = source.m_calibration;
    return *this;
}

StiHvdpBoard::~StiHvdpBoard ()
{
}

void StiHvdpBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiHvdpBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiHvdpBoard, CObject, 0x0001)
void StiHvdpBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + HVDP_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > HVDP_BOARD_VERSION)
            MakeFileError ("Hvdp Board", OEMTESTER_VERSION + HVDP_BOARD_VERSION, version); 
	}
    m_calibration.Serialize (ar);
}

void StiHvdpBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiHvdpBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiHvdpBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

void StiHvdpBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

//  Register code N
static UINT t_notLegalMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0xFFFCFDFC, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFF0000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiHvdpBoard::IsRegisterIllegal (UINT regAddress)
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
    0xFFFCFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFF0000, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiHvdpBoard::IsRegisterNoShadow (UINT regAddress)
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
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiHvdpBoard::IsRegisterMustShadow (UINT regAddress)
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
    0x00E5,     //   0 0X0000   S   BOARD_ID
    0x0183,     //   1 0X0001   S   INVENTORY_EEPROM
    0x0000,     //   2 0X0002   N   RESERVED0
    0x0000,     //   3 0X0003   N   RESERVED1
    0x0000,     //   4 0X0004   N   RESERVED2
    0x0000,     //   5 0X0005   N   RESERVED3
    0x0000,     //   6 0X0006   N   RESERVED4
    0x0000,     //   7 0X0007   N   RESERVED5
    0x0000,     //   8 0X0008   N
    0x0001,     //   9 0X0009   S
    0x0000,     //  10 0X000A   N
    0x0000,     //  11 0X000B   N
    0x0000,     //  12 0X000C   N
    0x0000,     //  13 0X000D   N
    0x0000,     //  14 0X000E   N
    0x0000,     //  15 0X000F   N
    0x0001,     //  16 0X0010   R/W Output Enable
    0x00FF,     //  17 0X0011   R/W Common Relay Control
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
    0x0000,     //  64 0X0040   N
    0x0000,     //  65 0X0041   N
    0x0000,     //  66 0X0042   N
    0x0000,     //  67 0X0043   N
    0x0000,     //  68 0X0044   N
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
    0x0000,     // 128 0X0080   N
    0x0000,     // 129 0X0081   N
    0x0000,     // 130 0X0082   N
    0x0000,     // 131 0X0083   N
    0x0000,     // 132 0X0084   N
    0x0000,     // 133 0X0085   N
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
    0x0000,     // 192 0X00C0   N
    0x0000,     // 193 0X00C1   N
    0x0000,     // 194 0X00C2   N
    0x0000,     // 195 0X00C3   N
    0x0000,     // 196 0X00C4   N
    0x0000,     // 197 0X00C5   N
    0x0000,     // 198 0X00C6   N
    0x0000,     // 199 0X00C7   N
    0x0000,     // 200 0X00C8   N
    0x0000,     // 201 0X00C9   N
    0x0000,     // 202 0X00CA   N
    0x0000,     // 203 0X00CB   N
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
    0x00FF,     // 256 0X0100   R/W Relay Control
    0x00FF,     // 257 0X0101   R/W
    0x00FF,     // 258 0X0102   R/W
    0x00FF,     // 259 0X0103   R/W
    0x00FF,     // 260 0X0104   R/W
    0x00FF,     // 261 0X0105   R/W
    0x00FF,     // 262 0X0106   R/W
    0x00FF,     // 263 0X0107   R/W
    0x00FF,     // 264 0X0108   R/W
    0x00FF,     // 265 0X0109   R/W
    0x00FF,     // 266 0X010A   R/W
    0x00FF,     // 267 0X010B   R/W
    0x00FF,     // 268 0X010C   R/W
    0x00FF,     // 269 0X010D   R/W
    0x00FF,     // 270 0X010E   R/W
    0x00FF,     // 271 0X010F   R/W
    0x0000,     // 272 0X0110   N
    0x0000,     // 273 0X0111   N
    0x0000,     // 274 0X0112   N
    0x0000,     // 275 0X0113   N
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
    0x0000,     // 288 0X0120   N
    0x0000,     // 289 0X0121   N
    0x0000,     // 290 0X0122   N
    0x0000,     // 291 0X0123   N
    0x0000,     // 292 0X0124   N
    0x0000,     // 293 0X0125   N
    0x0000,     // 294 0X0126   N
    0x0000,     // 295 0X0127   N
    0x0000,     // 296 0X0128   N
    0x0000,     // 297 0X0129   N
    0x0000,     // 298 0X012A   N
    0x0000,     // 299 0X012B   N
    0x0000,     // 300 0X012C   N
    0x0000,     // 301 0X012D   N
    0x0000,     // 302 0X012E   N
    0x0000,     // 303 0X012F   N
    0x0000,     // 304 0X0130   N
    0x0000,     // 305 0X0131   N
    0x0000,     // 306 0X0132   N
    0x0000,     // 307 0X0133   N
    0x0000,     // 308 0X0134   N
    0x0000,     // 309 0X0135   N
    0x0000,     // 310 0X0136   N
    0x0000,     // 311 0X0137   N
    0x0000,     // 312 0X0138   N
    0x0000,     // 313 0X0139   N
    0x0000,     // 314 0X013A   N
    0x0000,     // 315 0X013B   N
    0x0000,     // 316 0X013C   N
    0x0000,     // 317 0X013D   N
    0x0000,     // 318 0X013E   N
    0x0000,     // 319 0X013F   N
    0x0000,     // 320 0X0140   N
    0x0000,     // 321 0X0141   N
    0x0000,     // 322 0X0142   N
    0x0000,     // 323 0X0143   N
    0x0000,     // 324 0X0144   N
    0x0000,     // 325 0X0145   N
    0x0000,     // 326 0X0146   N
    0x0000,     // 327 0X0147   N
    0x0000,     // 328 0X0148   N
    0x0000,     // 329 0X0149   N
    0x0000,     // 330 0X014A   N
    0x0000,     // 331 0X014B   N
    0x0000,     // 332 0X014C   N
    0x0000,     // 333 0X014D   N
    0x0000,     // 334 0X014E   N
    0x0000,     // 335 0X014F   N
    0x0000,     // 336 0X0150   N
    0x0000,     // 337 0X0151   N
    0x0000,     // 338 0X0152   N
    0x0000,     // 339 0X0153   N
    0x0000,     // 340 0X0154   N
    0x0000,     // 341 0X0155   N
    0x0000,     // 342 0X0156   N
    0x0000,     // 343 0X0157   N
    0x0000,     // 344 0X0158   N
    0x0000,     // 345 0X0159   N
    0x0000,     // 346 0X015A   N
    0x0000,     // 347 0X015B   N
    0x0000,     // 348 0X015C   N
    0x0000,     // 349 0X015D   N
    0x0000,     // 350 0X015E   N
    0x0000,     // 351 0X015F   N
    0x0000,     // 352 0X0160   N
    0x0000,     // 353 0X0161   N
    0x0000,     // 354 0X0162   N
    0x0000,     // 355 0X0163   N
    0x0000,     // 356 0X0164   N
    0x0000,     // 357 0X0165   N
    0x0000,     // 358 0X0166   N
    0x0000,     // 359 0X0167   N
    0x0000,     // 360 0X0168   N
    0x0000,     // 361 0X0169   N
    0x0000,     // 362 0X016A   N
    0x0000,     // 363 0X016B   N
    0x0000,     // 364 0X016C   N
    0x0000,     // 365 0X016D   N
    0x0000,     // 366 0X016E   N
    0x0000,     // 367 0X016F   N
    0x0000,     // 368 0X0170   N
    0x0000,     // 369 0X0171   N
    0x0000,     // 370 0X0172   N
    0x0000,     // 371 0X0173   N
    0x0000,     // 372 0X0174   N
    0x0000,     // 373 0X0175   N
    0x0000,     // 374 0X0176   N
    0x0000,     // 375 0X0177   N
    0x0000,     // 376 0X0178   N
    0x0000,     // 377 0X0179   N
    0x0000,     // 378 0X017A   N
    0x0000,     // 379 0X017B   N
    0x0000,     // 380 0X017C   N
    0x0000,     // 381 0X017D   N
    0x0000,     // 382 0X017E   N
    0x0000,     // 383 0X017F   N
    0x0000,     // 384 0X0180   N
    0x0000,     // 385 0X0181   N
    0x0000,     // 386 0X0182   N
    0x0000,     // 387 0X0183   N
    0x0000,     // 388 0X0184   N
    0x0000,     // 389 0X0185   N
    0x0000,     // 390 0X0186   N
    0x0000,     // 391 0X0187   N
    0x0000,     // 392 0X0188   N
    0x0000,     // 393 0X0189   N
    0x0000,     // 394 0X018A   N
    0x0000,     // 395 0X018B   N
    0x0000,     // 396 0X018C   N
    0x0000,     // 397 0X018D   N
    0x0000,     // 398 0X018E   N
    0x0000,     // 399 0X018F   N
    0x0000,     // 400 0X0190   N
    0x0000,     // 401 0X0191   N
    0x0000,     // 402 0X0192   N
    0x0000,     // 403 0X0193   N
    0x0000,     // 404 0X0194   N
    0x0000,     // 405 0X0195   N
    0x0000,     // 406 0X0196   N
    0x0000,     // 407 0X0197   N
    0x0000,     // 408 0X0198   N
    0x0000,     // 409 0X0199   N
    0x0000,     // 410 0X019A   N
    0x0000,     // 411 0X019B   N
    0x0000,     // 412 0X019C   N
    0x0000,     // 413 0X019D   N
    0x0000,     // 414 0X019E   N
    0x0000,     // 415 0X019F   N
    0x0000,     // 416 0X01A0   N
    0x0000,     // 417 0X01A1   N
    0x0000,     // 418 0X01A2   N
    0x0000,     // 419 0X01A3   N
    0x0000,     // 420 0X01A4   N
    0x0000,     // 421 0X01A5   N
    0x0000,     // 422 0X01A6   N
    0x0000,     // 423 0X01A7   N
    0x0000,     // 424 0X01A8   N
    0x0000,     // 425 0X01A9   N
    0x0000,     // 426 0X01AA   N
    0x0000,     // 427 0X01AB   N
    0x0000,     // 428 0X01AC   N
    0x0000,     // 429 0X01AD   N
    0x0000,     // 430 0X01AE   N
    0x0000,     // 431 0X01AF   N
    0x0000,     // 432 0X01B0   N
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
    0x0000,     // 448 0X01C0   N
    0x0000,     // 449 0X01C1   N
    0x0000,     // 450 0X01C2   N
    0x0000,     // 451 0X01C3   N
    0x0000,     // 452 0X01C4   N
    0x0000,     // 453 0X01C5   N
    0x0000,     // 454 0X01C6   N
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

void StiHvdpBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
}
