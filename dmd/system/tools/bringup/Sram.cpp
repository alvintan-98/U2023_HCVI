// Sram.cpp: implementation of the CSCSram class.
//
//////////////////////////////////////////////////////////////////////

#include "Sram.h"
#include "InstDpin96.h"
using namespace std;

//===============================================================================
//      CSCSram          
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCSram::CSCSram(CSCInstDpin96 * pInstDpin96, const ChanRangeList * pChanRangeList, int iSectInd, int iSramInd, int iBegAddr, int iEndAddr, int iDataWidth):
CSCDram(pInstDpin96, pChanRangeList, iSectInd, iBegAddr, iEndAddr,
        iDataWidth), m_iSramInd(iSramInd)
{
}


CSCSram::~CSCSram()
{

}

//////////////////////////////////////////////////////////////////////

void
CSCSram::ReadMem(unsigned int *pRdData, unsigned int uiAddr)
{
    InstDpin96Prt()->ReadSram(m_iSectInd, uiAddr, pRdData,
                            m_iDataWidth, m_iSramInd);
}

void
CSCSram::WriteInst(unsigned int uiAddr)
{
    InstDpin96Prt()->WriteSram(m_iSectInd, uiAddr, m_pWrBuf,
                             m_iDataWidth, m_iSramInd);
}

//===============================================================================
//      CSCSramRaw          
//===============================================================================

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCSramRaw::CSCSramRaw(CSCInstDpin96 * pInstDpin96, int iSectInd,
                       int iSramInd, unsigned int uiRegAddrBeg,
                       unsigned int uiRegAddrEnd):
CSCDramRaw(pInstDpin96, iSectInd, uiRegAddrBeg, uiRegAddrEnd,
           SRAM_3BIT_DATA_WIDTH),
m_iSramInd(iSramInd)
{
}


CSCSramRaw::~CSCSramRaw()
{

}

//////////////////////////////////////////////////////////////////////


void
CSCSramRaw::ReadMem(unsigned int *pRdData, unsigned int uiAddr)
{
    InstDpin96Prt()->ReadSram(m_iSectInd, uiAddr, pRdData,
                            m_iDataWidth, m_iSramInd);
}

void
CSCSramRaw::WriteInst(unsigned int *pWrData, unsigned int uiAddr)
{
    InstDpin96Prt()->WriteSram(m_iSectInd, uiAddr, pWrData,
                             m_iDataWidth, m_iSramInd);
}
