// RegisterMap.h: interface for the CSCRegisterMap class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_REGISTERMAP_H__181785D4_1848_4C9E_A707_B92E3B009D2E__INCLUDED_)
#define AFX_REGISTERMAP_H__181785D4_1848_4C9E_A707_B92E3B009D2E__INCLUDED_

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif
//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000

#include <string>
#include <map>
using
    std::string;
using
    std::map;

#define CHIP_TYPES 5

class
    wxListBox;
class
    wxComboBox;
struct RegisterDesc;

struct SChipTypeLink
{
    unsigned char
        chipIndex;
    unsigned char
        chiptype;
};


struct SRegisterDesc
{
    const char *
        name;
    unsigned int
        address;
    unsigned int
        mask;
    unsigned int
        size;
    unsigned char
        msb;
    unsigned char
        lsb;
    unsigned char
        nBits;
    unsigned char
        memoffset;
    unsigned char
        section;
    unsigned char
        bitfield:
        1;
    unsigned char
        chnl:
        1;
    unsigned char
        r_only:
        1;
    unsigned char
        w_only:
        1;
    unsigned char
        noburstread:
        1;
    unsigned char
        noburstwrite:
        1;
};

struct SChipType
{
    int
        chipIndex;
    char *
        chipName;
    int
        nRegs;
    int
        startRegInd;
    int
        regMem;
    int
        chnlRegInd;
    int
        chnlRegs;
    int
        chnlRegMem;
    int
        ro_regs;
    int
        wo_regs;
};

typedef struct
{
    int
        iIndex;
    int
        chipIndex;
    char *
        sectionName;
    unsigned char
        chiptype;
    unsigned char
        chipId;
    unsigned int
        chipAddr;
    int
        cnhlFrom;
    int
        cnhlTo;
} SSectionName;

#define mapStringInt map<string, int>

class
    CSCRegisterMap:
    public
    mapStringInt
{
  public:
    enum EChipId
    {
        IC_1,
        IC_2,
        IC_3,
        IC_BROADCAST
    };

    typedef const char *
        tpCharPtrArr[];

    CSCRegisterMap();
    virtual ~
    CSCRegisterMap();
    static bool
    FindDPIN96RegAddr(const char *pchName, int &riRegInd,
                      unsigned int &rulAddr);
    static int
    FindDpin96RegInd(const char *pchName);

    static const char *
    RegName(int iRegInd);
    static unsigned int
    RegAddress(int iRegInd);
    static unsigned int
    RegMask(int iRegInd);
    static unsigned int
    RegSize(int iRegInd);
    static unsigned char
    RegMsb(int iRegInd);
    static unsigned char
    RegLsb(int iRegInd);
    static unsigned char
    RegSection(int iRegInd);
    static bool
    RegRdOnly(int iRegInd);
    static bool
    RegWrOnly(int iRegInd);
    static bool
    RegChannel(int iRegInd);

    static bool
    IsOmniChnlReg(int iRegInd)
    {
        return iRegInd == CSCRegisterMap::m_pChipTypes[0].chnlRegInd;
    };


    static unsigned int
    ChnlRegInd(int iRegInd);

    static bool
    RegBitfield(int iRegInd);

    static unsigned int
    DPIN96RegSize(int iRegInd);
    static void
    Dpin96RegAddrMask(int iRegInd, unsigned int &rulAddr, unsigned int &mask,
                      unsigned char &lsb, unsigned char &bitfield);

    static bool
    AddrRegInd(int &riRegInd, int iSectInd, unsigned int uiAddr,
               unsigned int &uiOffset);

    static unsigned char
    FindChip(unsigned char ucChipInd);

    static int
    FindSectNameInd(const char *chSectionName);
    static int
    FindSectInd(unsigned int uiChipAdrr);
    static unsigned char
    SectionChipIndex(int iInd)
    {
        return m_pSectionNames[iInd].chipIndex;
    };
    static int
    SectionChnlRegInd(int iSectInd)
    {
        return m_pChipTypes[m_pSectionNames[iSectInd].iIndex].chnlRegInd;
    };
    static int
    RegK2Ind(int iRegInd)
    {
        return m_DataMapLink[iRegInd];
    };

  private:
    static void
    SortRegDscr();

#ifdef __WXDEBUG__
    static void
    Debug();
    static void
    ChnlReg();

#endif

  private:
    static RegisterDesc *
        m_pRegDscr;
    static int
        m_DataMapLink[];

  public:
    static int
        m_iBiPage;
    static int
        m_iBi;

    static SChipTypeLink
        m_Dpin96ChipTypes[CHIP_TYPES];

    static SRegisterDesc *
        m_pSRegDscr;

    static CSCRegisterMap
        m_mapReg;

    static SChipType
        m_pChipTypes[];

    static const unsigned int
        m_uiRegMems;

// static const  char** m_ppchRegMem[];
    static unsigned int
        m_uiRegMemSize;

    static int
        m_iChnlRegSizes[];

    static const unsigned int
        m_uiNUM_RtAddress;
    static const unsigned char
        m_nChipTypes;
    static const unsigned char
        m_nSectionNames;
    static SSectionName
        m_pSectionNames[];
    static unsigned int
        m_uiAsicsMaxAddr;

};

#endif // !defined(AFX_REGISTERMAP_H__181785D4_1848_4C9E_A707_B92E3B009D2E__INCLUDED_)
