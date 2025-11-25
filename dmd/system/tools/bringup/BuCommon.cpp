// BuCommon.cpp: implementation of the CSCBuCommon class.
//
//////////////////////////////////////////////////////////////////////
#include "BuCommon.h"
#include "wx/string.h"

#ifdef __WXGTK__
#include <unistd.h>
#endif

inline bool
is_pS(char *x)
{
    return (x[0] == 'p' || x[0] == 'P') && (x[1] == 's' || x[1] == 'S')
        && x[2] == 0;
};
inline bool
is_nS(char *x)
{
    return (x[0] == 'n' || x[0] == 'N') && (x[1] == 's' || x[1] == 'S')
        && x[2] == 0;
};
inline bool
is_uS(char *x)
{
    return (x[0] == 'u' || x[0] == 'U') && (x[1] == 's' || x[1] == 'S')
        && x[2] == 0;
};

inline double
fabsBu(double d)
{
	return d<0 ? -d : d;
}

inline bool
isdigitBu(char c)
{
	return ( c >= '0' && c <= '9');
}

const int
    CSCBuCommon::m_iFuncTypes = 9;
SFuncType
    CSCBuCommon::m_arrFuncTypes[m_iFuncTypes] = {
/*  0 */ {0, {AT_VOID}},
/*  1 */ {1, {AT_INT}},
/*  2 */ {1, {AT_LONG}},
/*  3 */ {2, {AT_INT, AT_INT}},
/*  4 */ {2, {AT_INT, AT_LONG}},
/*  5 */ {2, {AT_INT, AT_INT_PTR}},
/*  6 */ {3, {AT_CHAR_PTR_REF, AT_INT, AT_INT}},
/*  7 */ {3, {AT_INT, AT_DBL, AT_DBL}},
/*  8 */ {4, {AT_INT, AT_INT, AT_INT, AT_INT}}
};

const char* CSCBuCommon::InstrumentTypeName[CSCBuCommon::IT_NUMBERS]=
{
	"Unknown",
	"DPin96",
	"DPS16",
	"VIS16",
	"DIBU",
	"ODD"
};

char
CSCBuCommon::arrRadix[6][5] = { "auto", "bin", "oct", "dec", "hex", "" };

CSCBuCommon::ETesterMode CSCBuCommon::m_eTesterMode =
    CSCBuCommon::TESTER_UNDEFINED_MODE;
const double
    CSCBuCommon::m_bTgTimeLsb = 19.53125e-12;

wxColour
    CSCBuCommon::m_clrData[3][2] = {
// 0 - Text Colour,     1 - Background Colour
    {wxColour(0, 0, 0), wxColour(153, 175, 201)},       //default
    {wxColour(255, 255, 0), wxColour(153, 175, 201)},   // all changed 
    {wxColour(255, 255, 0), wxColour(210, 0, 0)}        // not all changed
};

const unsigned int
    CSCBuCommon::sm_IntBits = sizeof(int) * 8;


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCBuCommon::CSCBuCommon()
{

}

CSCBuCommon::~CSCBuCommon()
{

}

void
CSCBuCommon::SetTesterMode()
{
#ifdef EMULATOR
    m_eTesterMode = TESTER_OFFLINE_MODE;
#else
    char *pEnv = getenv("DMD_TESTER_MODE");

    if (pEnv && strcmp(pEnv, "offline") == 0) {
        m_eTesterMode = TESTER_OFFLINE_MODE;
    } else if (pEnv && strcmp(pEnv, "simulation") == 0) {
        m_eTesterMode = TESTER_SIMULATION_MODE;
    } else if (pEnv && strcmp(pEnv, "palladium") == 0) {
        m_eTesterMode = TESTER_PALLADIUM_MODE;
    } else if (pEnv && strcmp(pEnv, "online") == 0) {
        m_eTesterMode = TESTER_ONLINE_MODE;
    } else {
        m_eTesterMode = TESTER_UNDEFINED_MODE;
    }
#endif
}

bool
CSCBuCommon::Str2Ullong(ULLONG & uiNum, const char *strNum)
{
    uiNum = 0;
    const char *pSim = strNum;
    int base = 0;

    if (*pSim == '0') {
        if (*(pSim + 1) == 'B' || *(pSim + 1) == 'b') {
            pSim += 2;

            if ((*pSim && *pSim != '_')) {
                for (; *pSim; pSim++) {
                    if (*pSim != '_') {
                        if (*pSim != '0' && *pSim != '1') {
                            return false;
                        }
                        uiNum = (uiNum << 1) | *pSim - '0';
                    }
                }
                return true;
            }
            return false;
        } else if (*(pSim + 1) == 'X' || *(pSim + 1) == 'x') {
            base = 16;
            pSim += 2;
        } else {
            base = 8;
        }
    } else {
        base = 10;
    }

    const char *pTmp = pSim;

    for (; *pTmp; pTmp++) {
        if (!IsNumberChar(*pTmp, base)) {
            return false;
        }
    }


    if (*pSim) {
        switch (base) {
         case 8:
             return sscanfL(strNum, o, uiNum) == 1;
         case 10:
             return sscanfL(strNum, u, uiNum) == 1;
         case 16:
             return sscanfL(strNum, x, uiNum) == 1;
        }
    }
    return false;
}


bool
CSCBuCommon::Str2Uint(unsigned int &uiNum, const char *strNum)
{
    uiNum = 0;
    const char *pSim = strNum;
    int base = 0;

    if (*pSim == '0') {
        if (*(pSim + 1) == 'B' || *(pSim + 1) == 'b') {
            pSim += 2;

            if ((*pSim && *pSim != '_')) {
                for (; *pSim; pSim++) {
                    if (*pSim != '_') {
                        if (*pSim != '0' && *pSim != '1') {
                            return false;
                        }
                        uiNum = (uiNum << 1) | *pSim - '0';
                    }
                }
                return true;
            }
            return false;
        } else if (*(pSim + 1) == 'X' || *(pSim + 1) == 'x') {
            base = 16;
            pSim += 2;
        } else {
            base = 8;
        }
    } else {
        base = 10;
    }

    if (*pSim) {
        char *endptr = (char *) strNum;

        switch (base) {
         case 8:
             uiNum = strtoul(strNum, &endptr, 8);
             break;
         case 10:
             uiNum = strtoul(strNum, &endptr, 10);
             break;
         case 16:
             uiNum = strtoul(strNum, &endptr, 16);
             break;
        }
        if (!*endptr)
            return true;
    }
    return false;
}

bool
CSCBuCommon::IsNumberChar(char cSim, unsigned int base)
{
    return cSim == '0' || cSim == '1'
        || (base >= 8 && ((cSim >= '2' && cSim <= '7')
                          || (base >= 10 && ((cSim == '8' || cSim == '9')
                                             || (base == 16 &&
                                                 ((cSim >= 'a' && cSim <= 'f')
                                                  || (cSim >= 'A'
                                                      && cSim <= 'F')))))));
}

wxString
CSCBuCommon::Uint2Str(unsigned int uiNumber, CSCBuCommon::EDataRadix eRadix)
{
    wxString strNumber;

    switch (eRadix) {
     case DATA_BIN:
         {
             int iBitSize;
             int iCharSize;
             char chBin[40] = { 0 };
             unsigned int uiData = uiNumber;
             unsigned int i;

             for (i = 0; i < sm_IntBits; i++) {
                 if (uiData & 0x80000000)
                     break;
                 uiData <<= 1;
             }
             iBitSize = sm_IntBits - i;

             if (iBitSize) {
                 iCharSize =
                     iBitSize + (iBitSize / 4) + (!!(iBitSize % 4)) - 1;

                 uiData = uiNumber;

                 int i = 0;

                 for (int iCh = iCharSize - 1; iCh >= 0; i++, iCh--) {
                     chBin[iCh] = '0' + (uiData & 1);
                     uiData >>= 1;
                     if (i == 3) {
                         chBin[--iCh] = '_';
                         i = -1;
                     }
                 }
                 strNumber.Printf("0b%s", chBin);
             } else {
                 strNumber = "0b0";
             }
         }
         break;
     case DATA_OCT:
         {
             if (uiNumber) {
                 strNumber.Printf("0%o", uiNumber);
             } else {
                 strNumber = "0";
             }
         }
         break;
     case DATA_DEC:
         strNumber.Printf("%d", uiNumber);
         break;
     case DATA_HEX:
         strNumber.Printf("0x%X", uiNumber);
         break;
     case DATA_NO_X_HEX:
         strNumber.Printf("%X", uiNumber);
         break;
     default:
         break;
    }
    return strNumber;
}

bool
CSCBuCommon::CheckMask(unsigned int uiMask)
{
    unsigned int i = 0;

    unsigned int uiTmp = uiMask;

    for (; i < sm_IntBits && !(uiTmp & 1); i++) {
        uiTmp >>= 1;
    }
    for (; i < sm_IntBits && (uiTmp & 1); i++) {
        uiTmp >>= 1;
    }
    for (; i < sm_IntBits && !(uiTmp & 1); i++) {
        uiTmp >>= 1;
    }
    if (i == sm_IntBits) {
        return true;
    }
    return false;
}

bool
CSCBuCommon::StrToTime(const char *pchTime, double &dTime, double &dUnit,
                       char *&strUnit)
{
    if (*pchTime == 0)
        return false;

    dTime = strtod(pchTime, &strUnit);
    dUnit = 0;

    if (*strUnit == 0 || is_nS(strUnit)) {
        dUnit = 1e-9;
    } else if (is_uS(strUnit)) {
        dUnit = 1e-6;
    } else if (is_pS(strUnit)) {
        dUnit = 1e-12;
    }

    return dTime >= 0 && dUnit;
}

wxString
CSCBuCommon::IntToTime(unsigned int uiData)
{
    const char *strUnit;

    if (!uiData) {
        strUnit = "nS";
        return "0.0nS";
    }

    double dTime = TimeRegToReal(uiData);

    if (uiData >= 0x10000) {
        dTime *= 1e+6;
        strUnit =  "uS";
    } else if (uiData >= 0x40) {
        dTime *= 1e+9;
//    if(*strUnit!=0 && !is_nS(strUnit))
        strUnit =  "nS";
    } else {
        dTime *= 1e+12;
        strUnit =  "pS";
    }
    wxString strTime;

    strTime.Printf("%.6f%s", dTime, strUnit);
    return strTime;
}

double
CSCBuCommon::TimeRegToReal(unsigned int uiRegData)
{
    return uiRegData * m_bTgTimeLsb;
}

unsigned int
CSCBuCommon::RealToTimeReg(double dValue)
{
    assert(dValue >= 0);
    if (dValue > m_bTgTimeLsb * 0xFFFFFF)
        return 0xFFFFFF;
    else
        return (unsigned int) (dValue / m_bTgTimeLsb + 0.5);
}


unsigned int
CSCBuCommon::getUintArryBits(unsigned int *pUintArry, unsigned int uiMsb,
                             unsigned int uiLsb)
{
    assert((uiMsb - uiLsb + 1) > 0 && uiMsb - uiLsb + 1 <= sm_IntBits); //bs

    unsigned int uiStartIntOff = uiLsb / sm_IntBits;
    unsigned int uiLastIntOff = uiMsb / sm_IntBits;
    unsigned int uiLsbShift = uiLsb % sm_IntBits;
    unsigned int uiMsbShift = sm_IntBits - 1 - uiMsb % sm_IntBits;

    if (uiStartIntOff == uiLastIntOff)
        return (*(pUintArry + uiStartIntOff) << uiMsbShift) >> (uiMsbShift +
                                                                uiLsbShift);
    else
        return ((*(pUintArry + uiLastIntOff) << uiMsbShift) >>
                (uiMsbShift - (sm_IntBits - uiLsbShift))) | *(pUintArry +
                                                              uiStartIntOff)
            >> uiLsbShift;
}

void
CSCBuCommon::setUintArryBits(unsigned int uiVal, unsigned int *pUintArry,
                             unsigned int uiMsb, unsigned int uiLsb)
{
    assert((uiMsb - uiLsb + 1) > 0 && uiMsb - uiLsb + 1 <= sm_IntBits); //bs
    assert(!((uiVal >> (uiMsb - uiLsb)) >> 1));

    unsigned int uiMask = ~0U;

    unsigned int uiStartIntOff = uiLsb / sm_IntBits;
    unsigned int uiLastIntOff = uiMsb / sm_IntBits;

    unsigned int uiLsbShift = uiLsb % sm_IntBits;
    unsigned int uiMsbShift = sm_IntBits - 1 - uiMsb % sm_IntBits;

    if (uiStartIntOff == uiLastIntOff) {
        uiMask =
            ((uiMask << uiMsbShift) >> (uiMsbShift + uiLsbShift)) <<
            uiLsbShift;
        *(pUintArry + uiStartIntOff) =
            (*(pUintArry + uiStartIntOff) & ~uiMask) | (uiVal << uiLsbShift);
    } else {
        uiMask = (uiMask >> uiLsbShift) << uiLsbShift;
        *(pUintArry + uiStartIntOff) =
            (*(pUintArry + uiStartIntOff) & ~uiMask) | (uiVal << uiLsbShift);

        uiMask = (~0U << uiMsbShift) >> uiMsbShift;
        *(pUintArry + uiLastIntOff) =
            (*(pUintArry + uiLastIntOff) & ~uiMask) | (uiVal >>
                                                       (sm_IntBits -
                                                        uiLsbShift));
    }
}

void
CSCBuCommon::usleep(unsigned int usec)  //SB
{
#ifdef __WXGTK__
    ::usleep(usec);
#endif // __WXGTK__
}


inline bool
is_p(char *x)
{
    return (x[0] == 'p' || x[0] == 'P');        
};

inline bool
is_n(char *x)
{
    return (x[0] == 'n' || x[0] == 'N');
        
};

inline bool
is_u(char *x)
{    
    return (x[0] == 'u' || x[0] == 'U');
};

inline bool
is_m(char *x)
{  
    return (x[0] == 'm' || x[0] == 'M'); 
};


inline bool
is_Unit(char *x)
{
    return true;//return (x[0] == 's' || x[0] == 'S') && x[1] == 0;
};

inline bool
is_k(char *x)
{  
    return (x[0] == 'k' || x[0] == 'K'); 
};

bool
CSCBuCommon::StrToDouble(const char *pchValue, double &dValue, double &dUnit,
									char *strUnit)
{
    if (*pchValue == 0)
        return false;

	 char* pUnit;

    dValue = strtod(pchValue, &pUnit);
    
    if(pchValue == pUnit)
      return false;

    while(*pUnit==' ') 
		 pUnit++;

    dUnit = 1.0;

    if( is_k(pUnit) ) 
    {
      dUnit = 1e+3;
      pUnit++;
    }else if (is_m(pUnit)){
      dUnit = 1e-3;    
      pUnit++;
    } else if (is_u(pUnit)) {
      dUnit = 1e-6;
      pUnit++;
    }else if (is_n(pUnit)){
      dUnit = 1e-9;
      pUnit++;
    } else if (is_p(pUnit)) {
      dUnit = 1e-12;
      pUnit++;
    }    

	 char* pTempStr = pUnit + strlen(pUnit);	 
	 //spr:161388 - Klocwork (ABV.UNKNOWN_SIZE)	 
	 while((strlen(pTempStr)>=0) && (*(--pTempStr)==' '));
	 *(pTempStr + 1) = 0;

	 int t, k;

    do {
        t = *strUnit++;
        t = isupper(t) ? tolower(t) : t;
        k = *pUnit++;
		  k = isupper(k) ? tolower(k) : k;
    }
    while (t && k && (t == k));

	 return t == k;
}

wxString
CSCBuCommon::DoubleToStr(double dValue, int iPrecision, bool bRemZ)
{
    const char *strUnit = "";
    double dUnit = 1.0;
	 double dOriginVal = dValue;
	 dValue = fabsBu(dValue);

    if (dValue >= 1e+3 && dValue< 1e+6) {
      dUnit = 1e-3;
      strUnit =  "k";//kHz
    } else if (dValue >= 1 && dValue< 1e+3) {
      dUnit = 1;
      strUnit =  "";//V, Hz
    } else if (dValue >= 1e-3 && dValue< 1) {
      dUnit = 1e+3;
      strUnit =  "m";//mV
    } else if (dValue >= 1e-6 && dValue< 1e-3) {
      dUnit = 1e+6;
      strUnit =  "u";//uV, uS
    } else if (dValue >= 1e-9 && dValue< 1e-6) {
      dUnit = 1e+9;
      strUnit =  "n";//nS, nV
    }else if (dValue >= 1e-12 && dValue< 1e-9) {
      dUnit = 1e+12;
      strUnit =  "p";//pS
    }

	 wxString strValue, strTemp;
	 strTemp.Printf("%%.%if", iPrecision);
	 strValue.Printf(strTemp.c_str(), dOriginVal*dUnit);

	 if(bRemZ&&iPrecision)
	 {
		 for(size_t i = strValue.Length() - 1; i > 0; i--)
			 if(strValue[i] == '0')
				 strValue.Remove(i, 1);
			 else
				 break;

		 if(strValue[strValue.Length() - 1] == '.')
			 strValue.Remove(strValue.Length() - 1, 1);
	 }

    return (strValue + " " + strUnit);
}

