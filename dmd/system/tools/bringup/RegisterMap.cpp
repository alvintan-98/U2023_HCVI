// RegisterMap.cpp: implementation of the CSCRegisterMap class.
//
//////////////////////////////////////////////////////////////////////
#include "RegisterMap.h"

#include <assert.h>
#include <search.h>
#include <algorithm>
#include <iostream>
#include <fstream>
using namespace std;

#include "wx/wxprec.h"

#include "dmd_addr_impl.h"

#include "InstDpin96.h"

#define OFFSET_SHIFT 2

#define V_ASIC_OMNI    0
#define V_ASIC_ANC     1
#define V_ASIC_EMU     2
#define V_ASIC_BIF     3
#define V_ASIC_ALL     7

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

#ifdef __WXDEBUG__
#define BU_DEBUG
#endif //__WXDEBUG__

const unsigned int
    CSCRegisterMap::m_uiNUM_RtAddress = NUM_RtAddress;
int
CSCRegisterMap::m_DataMapLink[NUM_RtAddress] = { 0 };

const unsigned char
    CSCRegisterMap::m_nChipTypes = CHIP_TYPES;

RegisterDesc *
    CSCRegisterMap::m_pRegDscr = &datamap[0];
SRegisterDesc *
    CSCRegisterMap::m_pSRegDscr = (SRegisterDesc *) (&datamap[0]);
unsigned int
    CSCRegisterMap::m_uiAsicsMaxAddr = 0;

int
    CSCRegisterMap::m_iBiPage = 0;
int
    CSCRegisterMap::m_iBi = 0;


unsigned int
    CSCRegisterMap::m_uiRegMemSize = 0;
CSCRegisterMap
    CSCRegisterMap::m_mapReg;
const unsigned int
    CSCRegisterMap::m_uiRegMems = 9;

SChipTypeLink
    CSCRegisterMap::m_Dpin96ChipTypes[CHIP_TYPES] = {
    {OMNI, V_ASIC_OMNI},
// {EMU  ,  V_ASIC_MCFPGA  },
// {MCFPGA ,   V_ASIC_MCFPGA  },
    {MCFPGA, V_ASIC_EMU},
//    {ANC    ,   V_ASIC_IC      },
//    {IC     ,   V_ASIC_IC      },
    {IC, V_ASIC_ANC},
//    {BIF    ,   V_ASIC_BIF     },
    {BI, V_ASIC_BIF},
    {ASICS, V_ASIC_ALL}
};

const unsigned char
    CSCRegisterMap::m_nSectionNames = 11;

SSectionName
    CSCRegisterMap::m_pSectionNames[CSCRegisterMap::m_nSectionNames] = {
/*0*/ {0, OMNI, (char *) "OMNI0", V_ASIC_OMNI, IC_1, (V_ASIC_OMNI << 2) | IC_1, 0,
           OMNI_CHANNELS - 1},
                                                                                                        /*1*/ {0, OMNI, (char *) "OMNI1", V_ASIC_OMNI, IC_2, (V_ASIC_OMNI << 2) | IC_2, 0, OMNI_CHANNELS - 1},
                                                                                                        //OMNI_CHANNELS,   2 * OMNI_CHANNELS - 1},
                                                                                                                        /*2*/ {0, OMNI, (char *) "OMNI", V_ASIC_OMNI, IC_BROADCAST, (V_ASIC_OMNI << 2) | IC_BROADCAST, 0, OMNI_CHANNELS - 1},
                                                                                                                        //0,            0},
/*3*/ {1, MCFPGA, (char *) "MCFPGA0", V_ASIC_EMU, IC_1, (V_ASIC_EMU << 2) | IC_1,
           0, 0},
/*4*/ {1, MCFPGA, (char *) "MCFPGA1", V_ASIC_EMU, IC_2, (V_ASIC_EMU << 2) | IC_2,
           0, 0},
/*5*/ {1, MCFPGA, (char *) "MCFPGA", V_ASIC_EMU, IC_BROADCAST,
           (V_ASIC_EMU << 2) | IC_BROADCAST, 0, 0},
/*6*/ {2, IC, (char *) "IC0", V_ASIC_ANC, IC_1, (V_ASIC_ANC << 2) | IC_1, 0,
           IC_CHANNELS - 1},
                                                                                                                /*7*/ {2, IC, (char *) "IC", V_ASIC_ANC, IC_BROADCAST, (V_ASIC_ANC << 2) | IC_BROADCAST, 0, IC_CHANNELS - 1},
                                                                                                                //0,  0  },
// {3, BIF,    "BIF0",     V_ASIC_BIF,    IC_1,       (V_ASIC_BIF << 2) | IC_1},
///   {3, BIF,    "BIF",      V_ASIC_BIF,    IC_BROADCAST,  (V_ASIC_BIF << 2) | IC_BROADCAST},
/*8*/ {3, BI, (char *)  "BI0", V_ASIC_BIF, IC_1, (V_ASIC_BIF << 2) | IC_1, 0, 0},
/*9*/ {3, BI, (char *) "BI", V_ASIC_BIF, IC_BROADCAST,
           (V_ASIC_BIF << 2) | IC_BROADCAST, 0, 0},
/*10*/ {4, ASICS, (char *) "ASICS", V_ASIC_ALL, IC_BROADCAST,
            (V_ASIC_ALL << 2) | IC_BROADCAST, 0, 0}
};


SChipType
    CSCRegisterMap::m_pChipTypes[CHIP_TYPES] = {
    {OMNI, (char *) "OMNI", 0, NUM_RtAddress, 0, -1, 0, 0, 0, 0},
// {EMU  ,"EMU"      ,  0, NUM_RtAddress, 0, -1,   0, 0, 0, 0},
    {MCFPGA, (char *) "MCFPGA", 0, NUM_RtAddress, 0, -1, 0, 0, 0, 0},
//    {IC     ,"IC"     ,  0, NUM_RtAddress, 0, -1,   0, 0, 0, 0},
    {ANC, (char *) "ANC", 0, NUM_RtAddress, 0, -1, 0, 0, 0, 0},
//    {BIF    ,"BIF"    ,  0, NUM_RtAddress, 0, -1,   0, 0, 0, 0},
    {BI, (char *) "BI", 0, NUM_RtAddress, 0, -1, 0, 0, 0, 0},
    {ASICS, (char *) "ASICS", 0, NUM_RtAddress, 0, -1, 0, 0, 0, 0}
};

/*
static CSCRegisterMap::tpCharPtrArr
   pTG_FS_RAM     = {"OMNI", "Omni Registers", "TG", "Tset_Fset", "TG_FS_RAM",   0},
   pTG_FS_RAM_A   = {"OMNI", "Omni Registers", "TG", "Tset_Fset", "TG_FS_RAM_A", 0},
   pTG_FS_RAM_B   = {"OMNI", "Omni Registers", "TG", "Tset_Fset", "TG_FS_RAM_B", 0},
   pTG_FS_RAM_C   = {"OMNI", "Omni Registers", "TG", "Tset_Fset", "TG_FS_RAM_C", 0},
   pTG_FS_RAM_D   = {"OMNI", "Omni Registers", "TG", "Tset_Fset", "TG_FS_RAM_D", 0},
   pTG_TS_RAM_A   = {"OMNI", "Omni Registers", "TG", "Tset_Fset", "TG_TS_RAM_A", 0},
   pTG_TS_RAM_B   = {"OMNI", "Omni Registers", "TG", "Tset_Fset", "TG_TS_RAM_B", 0},
   pTG_TS_RAM_C   = {"OMNI", "Omni Registers", "TG", "Tset_Fset", "TG_TS_RAM_C", 0},
   pTG_TS_RAM_D   = {"OMNI", "Omni Registers", "TG", "Tset_Fset", "TG_TS_RAM_D", 0} ;

const char** CSCRegisterMap::m_ppchRegMem[CSCRegisterMap::m_uiRegMems]=
{
   pTG_FS_RAM     ,
   pTG_FS_RAM_A   ,
   pTG_FS_RAM_B   ,
   pTG_FS_RAM_C   ,
   pTG_FS_RAM_D   ,
   pTG_TS_RAM_A   ,
   pTG_TS_RAM_B   ,
   pTG_TS_RAM_C   ,
   pTG_TS_RAM_D
};
*/

CSCRegisterMap::CSCRegisterMap()
{
#ifdef BU_DEBUG
    int arrVpMapRam[CHIP_TYPES] = { 0 };
    //static int a=0;
    int size = 0;
    const char *p = 0;
#endif //BU_DEBUG

    //sort(m_pRegDscr, pRegDscrEnd);


    if (empty()) {
        mapStringInt mpOriginDatamap;
        RegisterDesc *pRegDscr = m_pRegDscr;
        RegisterDesc *pRegDscrEnd = m_pRegDscr + NUM_RtAddress;

        int i;

        for (i = 0; pRegDscr < pRegDscrEnd && pRegDscr->name; pRegDscr++)
            mpOriginDatamap.insert(value_type(pRegDscr->name, i++));

        SortRegDscr();

        for (i = 0, pRegDscr = m_pRegDscr; pRegDscr < pRegDscrEnd && pRegDscr->name; pRegDscr++) {
            iterator theIterator = mpOriginDatamap.find(pRegDscr->name);

            m_DataMapLink[i++] = (*theIterator).second;
        }

        for (int iCt = 0; iCt < CHIP_TYPES; iCt++) {
            if (CSCRegisterMap::m_pChipTypes[iCt].nRegs) {
                SRegisterDesc *pRegDscr =
                    CSCRegisterMap::m_pSRegDscr +
                    CSCRegisterMap::m_pChipTypes[iCt].startRegInd;
                SRegisterDesc *pRegDscrEnd =
                    pRegDscr + CSCRegisterMap::m_pChipTypes[iCt].nRegs;
                SRegisterDesc *pPrev = pRegDscr;
                unsigned int uiMainSize = pRegDscr->size;
                SRegisterDesc *pPrevReg = pRegDscr->chnl ? NULL : pRegDscr;
                SRegisterDesc *pPrevChnlReg =
                    pRegDscr->chnl ? pRegDscr : NULL;

                for (; pRegDscr < pRegDscrEnd; pRegDscr++) {
                    int i = pRegDscr - CSCRegisterMap::m_pSRegDscr;

                     /**/ if (pPrev->address != pRegDscr->address) {
                        if ((pRegDscr->address - pPrev->address) >> 2 >=
                            uiMainSize) {
                            if (pRegDscr->chnl) {
                                if (pPrevChnlReg)
                                    m_pChipTypes[iCt].chnlRegMem +=
                                        pPrevChnlReg->size;
                                pPrevChnlReg = pRegDscr;
                            } else {
                                if (pPrevReg)
                                    m_pChipTypes[iCt].regMem +=
                                        pPrevReg->size;
                                pPrevReg = pRegDscr;
                            }
                            pPrev = pRegDscr;
                            uiMainSize = pPrev->size;
                        }
                    }
                    /**/ insert(value_type(pRegDscr->name, i));

                    if (strcmp(pRegDscr->name, "OM_CH_REG") == 0) {
                        m_pChipTypes[FindChip(OMNI)].chnlRegInd = i;
                    } else if (strcmp(pRegDscr->name, "IC_CH_REG") == 0) {
                        m_pChipTypes[FindChip(IC)].chnlRegInd = i;
                    }
#ifdef BU_DEBUG
                    if (pRegDscr->address
                        && pPrev->address == pRegDscr->address
                        && !pPrev->bitfield && !pRegDscr->bitfield) {
                        if (pRegDscr->bitfield) {
                            //int b=1;
                        }
                        //int a =1;
                    }
                    if (pRegDscr->chnl) {
                        ++arrVpMapRam[FindChip(pRegDscr->section)];
                    }
                    int sl = strlen(pRegDscr->name);

                    if (size < sl) {
                        p = pRegDscr->name;
                        size = sl;
                    }
                    if (!pRegDscr->noburstread && pRegDscr->size > 1) {
                        //int a=1;
                    }
                    if (!pRegDscr->noburstread && pRegDscr->size == 1) {
                        //int a=1;
                    }
                    if (!pRegDscr->noburstwrite && pRegDscr->size > 1) {
                        //int a=1;
                    }
                    if (!pRegDscr->noburstwrite && pRegDscr->size == 1) {
                        //int a=1;
                    }
#endif //BU_DEBUG
                }
                (pPrev->chnl ? m_pChipTypes[iCt].
                 chnlRegMem : m_pChipTypes[iCt].regMem) += pPrevReg->size;
            }
        }

#ifdef BU_DEBUG
        for (i = 0; i < CHIP_TYPES; i++) {
            assert(arrVpMapRam[i] ? m_pChipTypes[i].chnlRegInd !=
                   -1 : m_pChipTypes[i].chnlRegInd == -1);
        }
#endif //BU_DEBUG


    }

    m_iBiPage = FindDpin96RegInd("BI_PAGE");
    m_iBi = FindSectNameInd("BI0");

    CSCInstDpin96::InitRegInd();
}

CSCRegisterMap::~CSCRegisterMap()
{
}

bool
CSCRegisterMap::FindDPIN96RegAddr(const char *pchName, int &riRegInd,
                                  unsigned int &rulAddr)
{
    iterator theIterator = m_mapReg.find(pchName);

    if (theIterator != m_mapReg.end()) {
        riRegInd = (*theIterator).second;
        RegisterDesc *pRegisterDesc = m_pRegDscr + riRegInd;

        rulAddr = pRegisterDesc->address;
        return true;
    }
    return false;
}

int
CSCRegisterMap::FindDpin96RegInd(const char *pchName)
{
    iterator theIterator = m_mapReg.find(pchName);

    if (theIterator != m_mapReg.end()) {
        return (*theIterator).second;
    }
    return -1;
}


const char *
CSCRegisterMap::RegName(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->name;
}

unsigned int
CSCRegisterMap::RegAddress(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->address;
}

unsigned int
CSCRegisterMap::RegMask(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->mask;
}

unsigned int
CSCRegisterMap::RegSize(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->size;
}

unsigned char
CSCRegisterMap::RegMsb(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->msb;
}

unsigned char
CSCRegisterMap::RegLsb(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->lsb;
}


unsigned char
CSCRegisterMap::RegSection(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->section;
}

bool
CSCRegisterMap::RegChannel(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->chnl;
}

bool
CSCRegisterMap::RegBitfield(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->bitfield;
}

bool
CSCRegisterMap::RegRdOnly(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->r_only;
}

bool
CSCRegisterMap::RegWrOnly(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->w_only;
}

unsigned int
CSCRegisterMap::DPIN96RegSize(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return (m_pRegDscr + iRegInd)->size;
}

void
CSCRegisterMap::Dpin96RegAddrMask(int iRegInd, unsigned int &rulAddr,
                                  unsigned int &mask, unsigned char &lsb,
                                  unsigned char &bitfield)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);

    RegisterDesc *pRegisterDesc = m_pRegDscr + iRegInd;

    rulAddr = pRegisterDesc->address;
    mask = pRegisterDesc->mask;
    lsb = pRegisterDesc->lsb;
    bitfield = pRegisterDesc->bitfield;
}


unsigned int
CSCRegisterMap::ChnlRegInd(int iRegInd)
{
    assert(iRegInd >= 0 && iRegInd < NUM_RtAddress);
    return m_pChipTypes[FindChip(RegSection(iRegInd))].chnlRegInd;
}


bool
CSCRegisterMap::AddrRegInd(int &riRegInd, int iSectInd, unsigned int uiAddr,
                           unsigned int &uiOffset)
{
    if (iSectInd == -1)
        return false;

    RegisterDesc *pRegDscr = m_pRegDscr;
    int iChiptype = m_pSectionNames[iSectInd].iIndex;

    pRegDscr += m_pChipTypes[iChiptype].startRegInd;

    int i;

    for (i = 0;
         i < m_pChipTypes[iChiptype].nRegs && pRegDscr->address <= uiAddr;
         i++, pRegDscr++);
    if (i) {
        --i;
    }

    i += m_pChipTypes[iChiptype].startRegInd;
    if (uiAddr >= m_pRegDscr[i].address
        && uiAddr <
        m_pRegDscr[i].address + (m_pRegDscr[i].size << OFFSET_SHIFT)) {
        riRegInd = i;
        uiOffset = uiAddr - m_pRegDscr[i].address;
        return true;
    }
    return false;
}


int
CSCRegisterMap::FindSectInd(unsigned int uiChipAdrr)
{
    int i;

    for (i = 0;
         i < m_nSectionNames && m_pSectionNames[i].chipAddr != uiChipAdrr;
         i++);
    assert(i < m_nSectionNames);
    return i;
}

static int
CompareSection(const void *elem1, const void *elem2)
{
    if (((RegisterDesc *) elem1)->section < ((RegisterDesc *) elem2)->section) {
        return -1;
    }
    return ((RegisterDesc *) elem1)->section >
        ((RegisterDesc *) elem2)->section;
}
static int
CompareAddress(const void *elem1, const void *elem2)
{
    if (((RegisterDesc *) elem1)->address < ((RegisterDesc *) elem2)->address) {
        return -1;
    }
    return ((RegisterDesc *) elem1)->address >
        ((RegisterDesc *) elem2)->address;
}
static int
CompareBitfield(const void *elem1, const void *elem2)
{
    if (((RegisterDesc *) elem1)->bitfield <
        ((RegisterDesc *) elem2)->bitfield) {
        return -1;
    }
    return ((RegisterDesc *) elem1)->bitfield >
        ((RegisterDesc *) elem2)->bitfield;
}

static int
CompareLsb(const void *elem1, const void *elem2)
{
    if (((RegisterDesc *) elem1)->lsb < ((RegisterDesc *) elem2)->lsb) {
        return -1;
    }
    return ((RegisterDesc *) elem1)->lsb > ((RegisterDesc *) elem2)->lsb;
}
static int
CompareSize(const void *elem1, const void *elem2)
{
    if (((RegisterDesc *) elem1)->size > ((RegisterDesc *) elem2)->size) {
        return -1;
    }
    return ((RegisterDesc *) elem1)->size < ((RegisterDesc *) elem2)->size;
}



void
CSCRegisterMap::SortRegDscr()
{
    RegisterDesc *pRegDscr = m_pRegDscr;
    RegisterDesc *pRegDscrEnd = m_pRegDscr + NUM_RtAddress;
    RegisterDesc *pBeg = m_pRegDscr;
    int i;
    int iSec = 0;
    int iChipIndex = 0;

    qsort((void *) m_pRegDscr, (size_t) NUM_RtAddress, sizeof(RegisterDesc),
          CompareSection);

    for (; pRegDscr < pRegDscrEnd && !pRegDscr->section; pRegDscr++);

    for (; pRegDscr < pRegDscrEnd; pRegDscr++) {
        iSec = FindChip(pRegDscr->section);
        if (iChipIndex != pRegDscr->section) {
            iChipIndex = pRegDscr->section;
            m_pChipTypes[iSec].startRegInd = pRegDscr - m_pRegDscr;
            if (pRegDscr != m_pRegDscr) {
                qsort((void *) (pBeg), (size_t) (pRegDscr - pBeg),
                      sizeof(RegisterDesc), CompareAddress);
            }
            pBeg = pRegDscr;
        }
        m_pChipTypes[iSec].nRegs++;

        if (pRegDscr->chnl) {
            m_pChipTypes[iSec].chnlRegs++;
        }
//    if(!pRegDscr->bitfield)
//    {
//       (pRegDscr->chnl ?  m_pChipTypes[iSec].chnlRegMem  : m_pChipTypes[iSec].regMem ) += pRegDscr->size;
//    }
    }
    qsort((void *) (pBeg), (size_t) (pRegDscr - pBeg), sizeof(RegisterDesc),
          CompareAddress);



    for (i = 0; i < CHIP_TYPES; i++) {
        if (m_pChipTypes[i].nRegs) {
            pBeg = m_pRegDscr + m_pChipTypes[i].startRegInd;
            pRegDscrEnd = pBeg + m_pChipTypes[i].nRegs;

            for (pRegDscr = pBeg; pRegDscr < pRegDscrEnd; pRegDscr++) {
                if (pRegDscr->r_only) {
                    m_pChipTypes[i].ro_regs++;
                }
                if (pRegDscr->w_only) {
                    m_pChipTypes[i].wo_regs++;
                }

                if (pBeg->address != pRegDscr->address) {
                    if (pBeg->bitfield || (pRegDscr - 1)->bitfield) {
                        qsort((void *) pBeg, (size_t) (pRegDscr - pBeg),
                              sizeof(RegisterDesc), CompareBitfield);
                    } else {
                        qsort((void *) pBeg, (size_t) (pRegDscr - pBeg),
                              sizeof(RegisterDesc), CompareSize);
                    }
                    if (pRegDscr - pBeg > 1) {
                        qsort((void *) (pBeg + 1),
                              (size_t) (pRegDscr - pBeg - 1),
                              sizeof(RegisterDesc), CompareLsb);
                    }
                    pBeg = pRegDscr;
                }
            }
            if (pBeg->bitfield || (pRegDscr - 1)->bitfield) {
                qsort((void *) pBeg, (size_t) (pRegDscr - pBeg),
                      sizeof(RegisterDesc), CompareBitfield);
            } else {
                qsort((void *) pBeg, (size_t) (pRegDscr - pBeg),
                      sizeof(RegisterDesc), CompareSize);
            }
            if (pRegDscr - pBeg > 1) {
                qsort((void *) (pBeg + 1), (size_t) (pRegDscr - pBeg - 1),
                      sizeof(RegisterDesc), CompareLsb);
            }
        }

    }
    for (i = 0; i < CHIP_TYPES; i++) {
        m_uiRegMemSize += m_pChipTypes[i].nRegs - m_pChipTypes[i].chnlRegs;
    }

    assert((m_pRegDscr + NUM_RtAddress - 1)->section == ASICS);
    m_uiAsicsMaxAddr = (m_pRegDscr + NUM_RtAddress - 1)->address;

// ChnlReg();
// Debug();
}

#ifdef __WXDEBUG__
#include <wx/string.h>
void
CSCRegisterMap::Debug()
{

    RegisterDesc *pRegDscr = m_pRegDscr;
    RegisterDesc *pRegDscrEnd = m_pRegDscr + NUM_RtAddress;

    ofstream debug("sort.txt");

    for (; pRegDscr < pRegDscrEnd; pRegDscr++) {
        wxString trace;

        trace.
            Printf
            ("sect = %2x, addr = %8lx, chnl = %1x, bit = %1x, size = %5li,  ro = %1d, wo = %1d, name = %s, \n",
             pRegDscr->section, pRegDscr->address, pRegDscr->chnl,
             pRegDscr->bitfield, pRegDscr->size, pRegDscr->r_only,
             pRegDscr->w_only, pRegDscr->name);
        //.csv
        //trace.Printf("%2x, %#8x, %1x, %1x, %6d, %1d, %1d, %s \n", pRegDscr->section, pRegDscr->address, pRegDscr->chnl, pRegDscr->bitfield, pRegDscr->size, pRegDscr->r_only, pRegDscr->w_only, pRegDscr->name);
        debug << trace.c_str();
    }
    debug.close();
}

void
CSCRegisterMap::ChnlReg()
{

    RegisterDesc *pRegDscr = m_pRegDscr;
    RegisterDesc *pRegDscrEnd = m_pRegDscr + NUM_RtAddress;

    ofstream debug("ChannelRegs.txt");

    for (; pRegDscr < pRegDscrEnd; pRegDscr++) {
        if (pRegDscr->chnl) {
            wxString trace;

            trace.Printf("section = %2x   size = %7li   \"%s\"  \n",
                         pRegDscr->section, pRegDscr->size, pRegDscr->name);
            debug << trace.c_str();
        }
    }
    debug.close();
}
#endif


unsigned char
CSCRegisterMap::FindChip(unsigned char ucChipInd)
{
    unsigned char i;

    for (i = 0; i < CHIP_TYPES && m_Dpin96ChipTypes[i].chipIndex != ucChipInd;
         i++);

    if (i < CHIP_TYPES) {
        return i;
    }
#ifdef _MSC_VER
    assert(0);
#else
    cout << "In rt_addr_impl.h the section value [ " << (unsigned int)
        ucChipInd << " ] is undefined for Bringup tool\n";
    cout <<
        "The Bringup tool should be synchronized with \nnew versions of rt_addr_impl.h and other dmd sources.\n";
#endif
    exit(0);
    return 0xFF;
}

int
CSCRegisterMap::FindSectNameInd(const char *chSectionName)
{
    int i;

    for (i = 0;
         i < m_nSectionNames
         && strcmp(m_pSectionNames[i].sectionName, chSectionName); i++);
    return i < m_nSectionNames ? i : -1;
}
