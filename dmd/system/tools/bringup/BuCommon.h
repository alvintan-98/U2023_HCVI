// BuCommon.h: interface for the CSCBuCommon class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BUCOMMON_H__79AC59F6_8E84_40F8_9181_33DCEA155169__INCLUDED_)
#define AFX_BUCOMMON_H__79AC59F6_8E84_40F8_9181_33DCEA155169__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

#include <wx/colour.h>
#include <list>

#if defined(_MSC_VER) && defined(PCI_API_DRIVER)
#error PCI_API_DRIVER can not be defined for Windows
#endif


#if defined(EMULATOR) && defined(PCI_API_DRIVER)
#error EMULATOR and PCI_API_DRIVER can not be defined simultaneously
#endif


#if !defined(_MSC_VER) && !defined(EMULATOR) && !defined(PCI_API_DRIVER)
#define DEVICE_DRIVER
#endif

#define MAX_DPIN96_FUNC_ARGS 5

#define COLOR_PREVIOUS_MODE

#if defined(_MSC_VER)
#define ULLONG unsigned __int64
#else
#define ULLONG unsigned long long
#endif

#if defined(_MSC_VER)
#define sscanfL(x,y,z) sscanf( (x), "%I64" #y, &(z) )
#else
#define sscanfL(x,y,z) sscanf( (x), "%L" #y, &(z) )
#endif

#if defined(_MSC_VER)
#define PrintfL(a, x, y, z) (a).Printf(#x "I64" #y , (z))
#else
#define PrintfL(a, x, y, z) (a).Printf(#x "L" #y , (z))
#endif

#if defined(_MSC_VER)
	#define ULL(x) x##UL
#else
	#define ULL(x) x##ULL
#endif

enum EArgTypes
{
    AT_VOID,
    AT_CHAR_PTR,
    AT_CHAR_PTR_REF,
    AT_CONST_CHAR_PTR,
    AT_CONST_CHAR_PTR_REF,
    AT_INT,
    AT_CONST_INT,
    AT_INT_PTR,
    AT_UINT,
    AT_UINT_PTR,
    AT_CONST_UINT,
    AT_LONG,
    AT_CONST_LONG,
    AT_ULONG,
    AT_CONST_ULONG,
    AT_DBL,
    AT_CONST_DBL
};

union UArgType
{
  public:
    char *tpCharPtr;
    int tpInt;
    unsigned int tpUint;
    long tpLong;
    unsigned int tpULong;
    double tpDbl;
};

typedef struct _SFuncType
{
    int iArgs;
    EArgTypes peArgs[MAX_DPIN96_FUNC_ARGS];
} SFuncType;


class CSCBuCommon
{
  public:
    CSCBuCommon();
    virtual ~ CSCBuCommon();

	enum EInstrumentType
	{
	IT_Unknown,
	IT_DPin96,
	IT_DPS16,
	IT_VIS16,
	IT_DIBU,
	IT_ODD,
	IT_NUMBERS
	};

    enum ETesterMode
    {
        TESTER_OFFLINE_MODE,
        TESTER_NO_INSTRUMENT_OFFLINE_MODE,
        TESTER_SIMULATION_MODE,
        TESTER_PALLADIUM_MODE,
        TESTER_ONLINE_MODE,
        TESTER_UNDEFINED_MODE
    };

    enum EEqualSign
    {
        SHOW_EQUAL,
        HIDE_EQUAL
    };

    enum EDataRadix
    {
        DATA_AUTO,
        DATA_BIN,
        DATA_OCT,
        DATA_DEC,
        DATA_HEX,
        DATA_NO_X_HEX,
        DATA_FLOAT
    };

    enum EExpect
    {
        MEET_EXPECT,
        NOT_MEET_EXPECT,
        DO_NOT_CARE
    };

    static const char* InstrumentTypeName[IT_NUMBERS];


    static char arrRadix[6][5];
    static ETesterMode m_eTesterMode;
    static void SetTesterMode();
    static bool IsNumberChar(char cSim, unsigned int base);
    static bool Str2Uint(unsigned int &uiNum, const char *strNum);
    static bool Str2Ullong(ULLONG & uiNum, const char *strNum);
    static wxString Uint2Str(unsigned int uiNumber,
                             CSCBuCommon::EDataRadix eRadix);
    static bool CheckMask(unsigned int uiMask);

    static unsigned int RealToTimeReg(double dValue);
    static double TimeRegToReal(unsigned int uiRegData);
    static bool StrToTime(const char *pchTime, double &dTime, double &dUnit,
                          char *&strUnit);
    static wxString IntToTime(unsigned int uiData);

    static wxString DoubleToStr(double dValue, int iPrecision = 6, bool bRemZ = false);
    static bool StrToDouble(const char *pchTime, double &dTime, double &dUnit,
										char *strUnit);   

    static unsigned int getUintArryBits(unsigned int *pUintArry,
                                        unsigned int uiMsb,
                                        unsigned int uiLsb);
    static void setUintArryBits(unsigned int uiVal, unsigned int *pUintArry,
                                unsigned int uiMsb, unsigned int uiLsb);

    static void usleep(unsigned int usec);      //SB
    static const double m_bTgTimeLsb;

    // 0 - Text Colour, 1 - Background Colour
    static wxColour m_clrData[3][2];

    static const int m_iFuncTypes;
    static SFuncType m_arrFuncTypes[];
    static const unsigned int sm_IntBits;

    class ReplaceData
    {
      public:
        ReplaceData(EDataRadix iRadix, EEqualSign eEqualSign, EExpect eExpect,
                    long lLine, long lFrom, long lTo, unsigned int uiRdData)
        : m_iRadix(iRadix), m_eEqualSign(eEqualSign), m_eExpect(eExpect),
            m_lPosLine(lLine), m_lPosFrom(lFrom), m_lPosTo(lTo),
            m_uiRegData(uiRdData)
        {
        };

        int operator <(const ReplaceData & rdSecond) const
        {
            return m_lPosFrom < rdSecond.m_lPosFrom;
        };

      public:
        EDataRadix m_iRadix;
        EEqualSign m_eEqualSign;
        EExpect m_eExpect;
        long m_lPosLine;
        long m_lPosFrom;
        long m_lPosTo;
        unsigned int m_uiRegData;
    };
    typedef std::list < ReplaceData > ReplaceDataList;

};

#endif // !defined(AFX_BUCOMMON_H__79AC59F6_8E84_40F8_9181_33DCEA155169__INCLUDED_)
