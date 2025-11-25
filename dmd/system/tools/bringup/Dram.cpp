// Dram.cpp: implementation of the CSCDram class.
//
//////////////////////////////////////////////////////////////////////

#include "Dram.h"
using namespace std;

#include "DramView.h"
#include "InstDpin96.h"
#include <wx/colour.h>


#if defined(DEVICE_DRIVER)

#include "CDPIN96RegDef.h"
#include "climits"

using namespace  dpin96;

#endif //DEVICE_DRIVER

const int
    CSCDram::m_iAddrDataBits = 192;
const int
    CSCDram::m_iCtrlBits = 48;
const int
    CSCDram::m_iCtrlBytes = 6;  // 6 = 1.5 * sizeof(int)  -> for 48 bit ctrls
const int
    CSCDram::m_iChnls = 48;
const int
    CSCDram::m_iChnlDataBits = 3;

//===============================================================================
//      CSCDram          
//===============================================================================
unsigned int
    CSCDram::sm_arrCtrlStartBit[] = {
    0,                          //  8 bits CLN_FSET     
    8,                          //  8 bits CLN_TSET     
    16,                         // 12 bits CLN_REPEAT   
    28,                         //  3 bits CLN_ICS      
    31,                         //  1 bits CLN_FC_START
    32,                         //  1 bits CLN_FC_END  
    33,                         // 15 bits CLN_STIL_TAG  
    48,                         //  
};


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDram::CSCDram(CSCInstDpin96 * pInstDpin96,
                 const ChanRangeList * pChanRangeList, int iSectInd,
                 int iBegAddr, int iEndAddr, int iDataWidth):
CSCChnlMem(pInstDpin96, iSectInd, pChanRangeList, iBegAddr, iEndAddr),
m_iDataWidth(iDataWidth)
{
    m_uiRows = m_iRegAddrEnd - m_iRegAddrBeg + 1;
    m_pRdBuf = new unsigned int[m_iDataWidth];
    m_pWrBuf = new unsigned int[m_iDataWidth];

    memset(m_pRdBuf, 0, m_iDataWidth * sizeof(int));
    memset(m_pWrBuf, 0, m_iDataWidth * sizeof(int));
}

CSCDram::~CSCDram()
{
    delete[]m_pRdBuf;
    delete[]m_pWrBuf;
}

/////////////////////////////////////////////////////////////////////////

void
CSCDram::InitMemGrid(wxGrid * pMemGrid)
{

    m_wxMemGrid = pMemGrid;
    GridTable()->SetDramI(this);

#if defined(__WXDEBUG__) && defined(DRAM_TEST)
    test();
    return;
#endif

#ifndef READ_DYNAMIC
    HwToTable();
#endif //READ_DYNAMIC
}

void
CSCDram::HwToTable()
{
    for (unsigned int uiRow = 0; uiRow < m_uiRows; uiRow++) {
        ReadRow(uiRow);
    }
}

void
CSCDram::ReadRow(unsigned int uiRow)
{
    unsigned int *pTableData = GridTable()->TableRowData(uiRow);

    ReadMem(m_pRdBuf, m_iRegAddrBeg + uiRow);

	if(CtrlBits()%8)
	{
		int iLastByte = CtrlBytes() - 1;
		char *pDest = (char*)pTableData;
		char *pSrc = (char*)m_pRdBuf;
		char mask = 0xFF >> (8 - CtrlBits() % 8);
		
		memcpy(pDest, pSrc, iLastByte);
		
		pDest[iLastByte] = (pDest[iLastByte] & ~mask) | (pSrc[iLastByte] & mask); 
	}
	else
	{
		memcpy(pTableData, m_pRdBuf, CtrlBytes());
	}

    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        SetGrpData(m_pRdBuf, uiRow, iGrp);
    }
}

void
CSCDram::ReadMem(unsigned int *pRdData, unsigned int uiAddr)
{
    InstDpin96Prt()->ReadDram(m_iSectInd, uiAddr, pRdData,
                            m_iDataWidth,
                            InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
                            InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
}

void
CSCDram::SetGrpData(unsigned int *pHwData, unsigned int uiRow,
                    unsigned int uiChnlGrp, int iWrBit)
{
    unsigned int uiChnlFrom, uiChnlTo;

    for (int bit = 0; bit < 3; bit++) {
        int iK, iNum;

        ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);

        unsigned int uiGrpData(0);
        int i;

        for (i = 0; i < iNum; i++) {
            unsigned int uiRdData =
                GetChnlDataBit(pHwData, uiChnlFrom, 2 - bit);
            if (i) {
                if (uiGrpData != uiRdData) {
                    SetChnlBitData(uiRow, uiChnlGrp, bit, uiGrpData,
                                   DATA_DIFFER);
                    break;
                }
            } else {
                uiGrpData = uiRdData;
            }
            uiChnlFrom += iK;
        }
        if (i == iNum) {
            SetChnlBitData(uiRow, uiChnlGrp, bit, uiGrpData, iWrBit != -1
                           && iWrBit == bit ? DATA_CHANGED : DATA_INIT);
        }
    }
}

unsigned int
CSCDram::GetChnlDataBit(unsigned int *pAddrData, int chnl, int bit)
{
    int iIntOff, iBitOff;

    BitPos(iIntOff, iBitOff, chnl, bit);

    return !!(*(pAddrData + iIntOff) & (1 << iBitOff));
}

void
CSCDram::SetAddrChnlBitValue(unsigned int *pAddrData, int Chnl, int iBit,
                             long value)
{
    int iIntOff, iBitOff;

    BitPos(iIntOff, iBitOff, Chnl, iBit);

    *(pAddrData + iIntOff) =
        (*(pAddrData + iIntOff) & ~(1 << iBitOff)) | (value << iBitOff);
}

void
CSCDram::TableToHw()
{
	unsigned int *puiDram = new unsigned int [m_uiRows * NUM_WORDS_PER_VECT];

	InstDpin96Prt()->ReadDram(	m_iSectInd, 
								m_iRegAddrBeg, 
								puiDram,
								m_uiRows * NUM_WORDS_PER_VECT,
								InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
								InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);


    for (unsigned int uiRow = 0; uiRow < m_uiRows; uiRow++) {
        unsigned int *pTableData = GridTable()->TableRowData(uiRow);

		if(CtrlBits()%8)
		{
			int iLastByte = CtrlBytes() - 1;
			char *pDest = (char*)(puiDram + uiRow * NUM_WORDS_PER_VECT);
			char *pSrc = (char*)pTableData;
			char mask = 0xFF >> (8 - CtrlBits() % 8);
			
			memcpy(pDest, pSrc, iLastByte);
			
			pDest[iLastByte] = (pDest[iLastByte] & ~mask) | (pSrc[iLastByte] & mask); 

		}
		else
		{
			memcpy(puiDram + uiRow * NUM_WORDS_PER_VECT, pTableData, CtrlBytes());
		}

        for (int col = 0; col < m_iChnlGrps; col++) {
            WriteChnlsGrp(	puiDram + uiRow * NUM_WORDS_PER_VECT, 
							GridTable()->GetValueAsLong(uiRow, col), 
							uiRow, col, true);
        }
    }

	InstDpin96Prt()->WriteDram(	m_iSectInd, 
								m_iRegAddrBeg, 
								puiDram, 
								m_uiRows * NUM_WORDS_PER_VECT,
								InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
								m_iDataWidth == DRAM_3BIT_DATA_WIDTH ? 
								InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT : 
								InstDpin96Prt()->m_MC_VEC_WIDTH_4BIT );
	delete [] puiDram;

}

void
CSCDram::WriteMem(int iRow, int iCol, bool bCellData)
{
    unsigned int uiWrData = GridTable()->GetValueAsLong(iRow, iCol);
    unsigned int uiAddr = iRow + m_iRegAddrBeg;


    ReadMem(m_pWrBuf, uiAddr);

    int iCtrl = GridTable()->GetNumberCols() - iCol - 1;

    if (iCtrl < CtrlCols()) {
        unsigned int uiMsb, uiLsb;

        CtrlMsbLsb(iCtrl, uiMsb, uiLsb);
        CSCBuCommon::setUintArryBits(uiWrData, m_pWrBuf, uiMsb, uiLsb);
        SetCellData(iRow, iCol, DATA_CHANGED);
    } else {
        WriteChnlsGrp(m_pWrBuf, uiWrData, iRow, iCol);
    }

    WriteInst(uiAddr);
}

void
CSCDram::WriteInst(unsigned int uiAddr)
{
    InstDpin96Prt()->WriteDram(m_iSectInd, uiAddr, m_pWrBuf,
                             m_iDataWidth,
                             InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
                             InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
}

void
CSCDram::WriteChnlsGrp(unsigned int *pWrData, unsigned int uiWrData, int iRow,
                       int iCol, bool bTblToHw)
{
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    unsigned int uiChnlGrp = iCol / m_iChnlDataBits;
    int iBit = iCol % m_iChnlDataBits;

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);

    for (int i = 0; i < iNum; i++) {
        SetAddrChnlBitValue(pWrData, uiChnlFrom, 2 - iBit, uiWrData);
        uiChnlFrom += iK;
    }

    if (!bTblToHw) {
        SetCellData(iRow, iCol, DATA_CHANGED);
        UpdateMem(pWrData, iRow, uiChnlGrp, iBit);
    }
}

void
CSCDram::UpdateMem(unsigned int *pNewData, unsigned int uiRow,
                   unsigned int uiChnlGrp, int iBit)
{
    unsigned int uiSrcFrom = m_arrChnlGrps[uiChnlGrp][0];
    unsigned int uiSrcTo = m_arrChnlGrps[uiChnlGrp][1];

    if (uiSrcFrom > uiSrcTo) {
        unsigned int tmp = uiSrcFrom;

        uiSrcFrom = uiSrcTo;
        uiSrcTo = tmp;
    }

    for (int n = 0; n < m_iChnlGrps; n++) {
        if (n == (int) uiChnlGrp)       //bs
        {
            continue;
        }

        unsigned int uiChnlFrom = m_arrChnlGrps[n][0];
        unsigned int uiChnlTo = m_arrChnlGrps[n][1];

        if (uiChnlFrom <= uiChnlTo ?
            (uiSrcTo < uiChnlFrom || uiSrcFrom > uiChnlTo) :
            (uiSrcFrom > uiChnlFrom || uiSrcTo < uiChnlTo)) {
            continue;
        }
        SetGrpData(pNewData, uiRow, n, iBit);
    }
}


void
CSCDram::SetCellData(unsigned int uiRow, unsigned int uiCol,
                     EDataState eDataState)
{
    m_wxMemGrid->SetCellTextColour(uiRow, uiCol,
                                   eDataState ==
                                   DATA_INIT ? CSCDramView::
                                   m_TextInitClr : CSCDramView::
                                   m_TextChngClr);
    m_wxMemGrid->SetCellBackgroundColour(uiRow, uiCol,
                                         CSCDramView::m_BackClr);
}

void
CSCDram::SetChnlBitData(int row, int iChnlGrp, int bit, int iBitData,
                        EDataState eDataState)
{
    int col = iChnlGrp * 3 + bit;

    GridTable()->SetValueAsLong(row, col, iBitData);

    if (eDataState == DATA_DIFFER) {
        m_wxMemGrid->SetCellTextColour(row, col, CSCDramView::m_DiffTextClr);
        m_wxMemGrid->SetCellBackgroundColour(row, col,
                                             CSCDramView::m_DiffBackClr);
    } else if (eDataState == DATA_CHANGED) {
        m_wxMemGrid->SetCellTextColour(row, col, CSCDramView::m_TextChngClr);
        m_wxMemGrid->SetCellBackgroundColour(row, col,
                                             CSCDramView::m_BackClr);
    }
}

void
CSCDram::BitPos(int &iIntOff, int &iBitOff, int iChln, int iDataABC)
{
    iBitOff = ChnlDataStartBit() + m_iChnls * iDataABC + iChln;

    iIntOff = iBitOff / 32;
    iBitOff %= 32;
}

#if defined(__WXDEBUG__) && defined(DRAM_TEST)

void
CSCDram::test()
{
    unsigned int *pTableData = GridTable()->GetTableData();
    unsigned int uiAddr = 0x0;

    unsigned int WrData0[DRAM_3BIT_DATA_WIDTH] =
        { 0xAAAAAAAA, 0x0000AAAA, 0x0, 0x0, 0xFFFF0000, 0xFFFFFFFF };
    unsigned int RdWrData0[DRAM_3BIT_DATA_WIDTH];
    unsigned int WrData1[DRAM_3BIT_DATA_WIDTH] = { 4, 5, 6, 7, 8, 9 };
// unsigned int RdWrData1[DRAM_3BIT_DATA_WIDTH];


    InstDpin96Prt()->ReadDram(m_iSectInd, uiAddr + 0, &RdWrData0[0],
                            DRAM_3BIT_DATA_WIDTH,
                            InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
                            InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
/*
   InstDpin96Prt()->ReadDram(m_iSectInd, uiAddr + 1 , &RdWrData1[0], 
     DRAM_3BIT_DATA_WIDTH, 
     InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
      InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
*/
    InstDpin96Prt()->WriteDram(m_iSectInd, uiAddr + 0, &WrData0[0],
                             DRAM_3BIT_DATA_WIDTH,
                             InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
                             InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
/*
   InstDpin96Prt()->WriteDram(m_iSectInd, uiAddr + 1, &WrData1[0], 
     DRAM_3BIT_DATA_WIDTH, 
     InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
      InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
*/
    InstDpin96Prt()->ReadDram(m_iSectInd, uiAddr + 0, &RdWrData0[0],
                            DRAM_3BIT_DATA_WIDTH,
                            InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
                            InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
/*
   InstDpin96Prt()->ReadDram(m_iSectInd, uiAddr + 1 , &RdWrData1[0], 
     DRAM_3BIT_DATA_WIDTH, 
     InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
      InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
*/
}
#endif

//===============================================================================
//      CSCDramRaw
//===============================================================================

CSCDramRaw::CSCDramRaw(CSCInstDpin96 * pInstDpin96, int iSectInd,
                       unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd,
                       int iDataWidth):
CSCMemory(pInstDpin96, iSectInd, uiRegAddrBeg, uiRegAddrEnd),
m_iDataWidth(iDataWidth)
{
    m_uiRows = m_iRegAddrEnd - m_iRegAddrBeg + 1;
    m_pBuf = new unsigned int[m_iDataWidth];

    memset(m_pBuf, 0, m_iDataWidth * sizeof(int));
}

CSCDramRaw::~CSCDramRaw()
{
    delete[]m_pBuf;
}

void
CSCDramRaw::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;

    for (unsigned int uiRow = 0; uiRow < m_uiRows; uiRow++)
        ReadRow(uiRow);

    m_wxMemGrid->SetDefaultColSize(100, true);
}

void
CSCDramRaw::HwToTable()
{
    for (unsigned int uiRow = 0; uiRow < m_uiRows; uiRow++) {
        ReadRow(uiRow);
        SetRowClr(uiRow);
    }
}

void
CSCDramRaw::ReadRow(unsigned int uiRow)
{
    ReadMem(m_pBuf, m_iRegAddrBeg + uiRow);
    memcpy(GridTable()->TableRowData(uiRow), m_pBuf,
           m_iDataWidth * sizeof(int));
}

void
CSCDramRaw::ReadMem(unsigned int *pRdData, unsigned int uiAddr)
{
    InstDpin96Prt()->ReadDram(m_iSectInd, uiAddr, pRdData,
                            m_iDataWidth,
                            InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
                            m_iDataWidth ==
                            DRAM_3BIT_DATA_WIDTH ? InstDpin96Prt()->
                            m_MC_VEC_WIDTH_3BIT : InstDpin96Prt()->
                            m_MC_VEC_WIDTH_4BIT);
}


void
CSCDramRaw::TableToHw()
{
#if 1
	InstDpin96Prt()->WriteDram(	m_iSectInd, 
								m_iRegAddrBeg, 
								GridTable()->TableRowData(0), 
								m_uiRows * NUM_WORDS_PER_VECT,
								InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
								m_iDataWidth == DRAM_3BIT_DATA_WIDTH ? 
								InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT : 
								InstDpin96Prt()->m_MC_VEC_WIDTH_4BIT );
#else
	unsigned int *buf = new unsigned int [m_uiRows * NUM_WORDS_PER_VECT];
	memset (buf, 0, m_uiRows * NUM_WORDS_PER_VECT* sizeof(int));

	InstDpin96Prt()->WriteDram(	m_iSectInd, 
								m_iRegAddrBeg, 
								buf,
								m_uiRows * NUM_WORDS_PER_VECT,
								InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
								m_iDataWidth == DRAM_3BIT_DATA_WIDTH ? 
								InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT : 
								InstDpin96Prt()->m_MC_VEC_WIDTH_4BIT );
	delete [] buf; 
#endif
}

void
CSCDramRaw::WriteInst(unsigned int *pWrData, unsigned int uiAddr)
{
    InstDpin96Prt()->WriteDram(m_iSectInd, uiAddr, pWrData,
                             m_iDataWidth,
                             InstDpin96Prt()->m_MC_DRAM_MACRO_SABC,
                             m_iDataWidth == DRAM_3BIT_DATA_WIDTH ? 
							 InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT : 
							 InstDpin96Prt()->m_MC_VEC_WIDTH_4BIT);
}

void
CSCDramRaw::WriteMem(int iRow, int iCol, bool bCellData)
{
    unsigned int uiWrData = GridTable()->GetValueAsLong(iRow, iCol);
    unsigned int uiAddr = iRow + m_iRegAddrBeg;

    ReadMem(m_pBuf, uiAddr);

    m_pBuf[m_iDataWidth - iCol - 1] = uiWrData;

    WriteInst(m_pBuf, iRow + m_iRegAddrBeg);
    SetCellClr(iRow, iCol, DATA_CHANGED);
}

void
CSCDramRaw::SetCellClr(int iRow, int iCol, EDataState eDataState)
{
    m_wxMemGrid->SetCellTextColour(iRow, iCol,
                                   CSCBuCommon::m_clrData[eDataState][0]);
}

void
CSCDramRaw::SetRowClr(int iRow)
{
    for (int iCol = 0; iCol < m_wxMemGrid->GetNumberCols(); iCol++) {
        if (m_wxMemGrid->GetCellTextColour(iRow, iCol) !=
            CSCBuCommon::m_clrData[DATA_INIT][0])
            SetCellClr(iRow, iCol, DATA_INIT);
    }
}

//===============================================================================
//      CSCDramRawFailCap
//===============================================================================

CSCDramRawFailCap::CSCDramRawFailCap(CSCInstDpin96 * pInstDpin96,
                                     int iSectInd, unsigned int uiRegAddrBeg,
                                     unsigned int uiRegAddrEnd,
                                     int iDataWidth):
CSCDramRaw(pInstDpin96, iSectInd, uiRegAddrBeg, uiRegAddrEnd, iDataWidth)
{
}

CSCDramRawFailCap::~CSCDramRawFailCap()
{
}

void
CSCDramRawFailCap::ReadMem(unsigned int *pRdData, unsigned int uiAddr)
{
  if(InstDpin96Prt()->getFirmwareLevel() != CSCInstDpin96::keDpin96_VMC)
  {  
    InstDpin96Prt()->ReadDram(m_iSectInd, uiAddr, pRdData,
      m_iDataWidth,
      InstDpin96Prt()->m_MC_DRAM_MACRO_D,
      InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
  }
  else
  {  
    InstDpin96Prt()->VmcCaptureRd(m_iSectInd, uiAddr, pRdData, m_iDataWidth);
  }
  
}

void
CSCDramRawFailCap::WriteInst(unsigned int *pWrData, unsigned int uiAddr)
{
  if(InstDpin96Prt()->getFirmwareLevel() != CSCInstDpin96::keDpin96_VMC)
  {
    InstDpin96Prt()->WriteDram(m_iSectInd, uiAddr, pWrData,
      m_iDataWidth,
      InstDpin96Prt()->m_MC_DRAM_MACRO_D,
      InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
  }
  else
  {
    InstDpin96Prt()->VmcCaptureWr(m_iSectInd, uiAddr, pWrData, m_iDataWidth);
  }
  
}

//===============================================================================
//      CSCDramFailCap          
//===============================================================================
#define CHANNEL_DATA_BYTES 6

const int
    CSCDramFailCap::sm_iCtrlBits = 15;
const int
    CSCDramFailCap::sm_iCtrlBytes = 2;
const int
    CSCDramFailCap::sm_iChnlDataBits = 48;

unsigned int
    CSCDramFailCap::sm_arrCtrlStartBit[] = {
    48,                         //   15 bits CLN_STIL
    63                          //   
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDramFailCap::CSCDramFailCap(CSCInstDpin96 * pInstDpin96,
                               const ChanRangeList * pChanRangeList,
                               int iSectInd, int iBegAddr, int iEndAddr,
                               int iDataWidth):
CSCChnlMem(pInstDpin96, iSectInd, pChanRangeList, iBegAddr, iEndAddr),
m_iDataWidth(iDataWidth)
{
    m_uiRows = m_iRegAddrEnd - m_iRegAddrBeg + 1;
    m_pRdBuf = new unsigned int[m_iDataWidth];
    m_pWrBuf = new unsigned int[m_iDataWidth];

    memset(m_pRdBuf, 0, m_iDataWidth * sizeof(int));
    memset(m_pWrBuf, 0, m_iDataWidth * sizeof(int));
}

CSCDramFailCap::~CSCDramFailCap()
{
    delete[]m_pRdBuf;
    delete[]m_pWrBuf;
}

/////////////////////////////////////////////////////////////////////////

void
CSCDramFailCap::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    HwToTable();
}

void
CSCDramFailCap::HwToTable()
{
    for (unsigned int uiRow = 0; uiRow < m_uiRows; uiRow++) {
        ReadRow(uiRow);
    }
}

void
CSCDramFailCap::ReadRow(unsigned int uiRow)
{
    unsigned int *pTableData = GridTable()->TableRowData(uiRow);

    ReadMem(m_pRdBuf, m_iRegAddrBeg + uiRow);

    memcpy(pTableData, ((char *) m_pRdBuf) + CHANNEL_DATA_BYTES, CtrlBytes());

    for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) {
        SetGrpData(m_pRdBuf, uiRow, iGrp);
    }
}

void
CSCDramFailCap::ReadMem(unsigned int *pRdData, unsigned int uiAddr)
{
  if(InstDpin96Prt()->getFirmwareLevel() != CSCInstDpin96::keDpin96_VMC)
  {
    InstDpin96Prt()->ReadDram(m_iSectInd, uiAddr, pRdData,
      m_iDataWidth,
      InstDpin96Prt()->m_MC_DRAM_MACRO_D,
      InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
  }
  else
  {
    InstDpin96Prt()->VmcCaptureRd(m_iSectInd, uiAddr, pRdData, m_iDataWidth);
  }
}

void
CSCDramFailCap::SetGrpData(unsigned int *pHwData, unsigned int uiRow,
                           unsigned int uiChnlGrp, int iWrBit)
{
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);

    unsigned int uiGrpData(0);
    int i;

    for (i = 0; i < iNum; i++) {
        unsigned int uiRdData = GetChnlDataBit(pHwData, uiChnlFrom);

        if (i) {
            if (uiGrpData != uiRdData) {
                SetChnlBitData(uiRow, uiChnlGrp, uiGrpData, DATA_DIFFER);
                break;
            }
        } else {
            uiGrpData = uiRdData;
        }

        uiChnlFrom += iK;
    }

    if (i == iNum) {
        SetChnlBitData(uiRow, uiChnlGrp, uiGrpData,
                       iWrBit != -1 ? DATA_CHANGED : DATA_INIT);
        //SetCellData(iRow, uiChnlGrp, uiGrpData, bInit ? DATA_INIT : DATA_CHANGED);
    }

}

unsigned int
CSCDramFailCap::GetChnlDataBit(unsigned int *pAddrData, int chnl)
{
    int iIntOff = 0, iBitOff = 0;

    BitPos(iIntOff, iBitOff, chnl);

    return !!(*(pAddrData + iIntOff) & (1 << iBitOff));
}

void
CSCDramFailCap::SetChnlBitData(int row, int iChnlGrp, int iBitData,
                               EDataState eDataState)
{
    int col = iChnlGrp + CtrlCols();    //m_iChnlGrps - iChnlGrp;

    GridTable()->SetValueAsLong(row, col, iBitData);

    if (eDataState == DATA_DIFFER) {
        m_wxMemGrid->SetCellTextColour(row, col, CSCDramView::m_DiffTextClr);
        m_wxMemGrid->SetCellBackgroundColour(row, col,
                                             CSCDramView::m_DiffBackClr);
    } else if (eDataState == DATA_CHANGED) {
        m_wxMemGrid->SetCellTextColour(row, col, CSCDramView::m_TextChngClr);
        m_wxMemGrid->SetCellBackgroundColour(row, col,
                                             CSCDramView::m_BackClr);
    }
}

void
CSCDramFailCap::TableToHw()
{
    for (unsigned int uiRow = 0; uiRow < m_uiRows; uiRow++) {
        unsigned int *pTableData = GridTable()->TableRowData(uiRow);
        unsigned int uiAddr = uiRow + m_iRegAddrBeg;

        ReadMem(m_pWrBuf, uiAddr);

        memcpy(((char *) m_pWrBuf) + CHANNEL_DATA_BYTES, pTableData,
               CtrlBytes());

        for (int col = 1; col <= m_iChnlGrps; col++) {
            unsigned int uiWrData = GridTable()->GetValueAsLong(uiRow, col);

            WriteChnlsGrp(m_pWrBuf, uiWrData, uiRow, col, true);
        }

        WriteInst(m_iRegAddrBeg + uiRow);
    }
}

void
CSCDramFailCap::WriteChnlsGrp(unsigned int *pWrData, unsigned int uiWrData,
                              int iRow, int iCol, bool bTblToHw)
{
    unsigned int uiChnlFrom, uiChnlTo;
    int iK, iNum;

    unsigned int uiChnlGrp = iCol - CtrlCols();

    ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);

    for (int i = 0; i < iNum; i++) {
        SetAddrChnlBitValue(pWrData, uiChnlFrom, uiWrData);
        uiChnlFrom += iK;
    }

    if (!bTblToHw) {
        SetCellData(iRow, iCol, DATA_CHANGED);
        UpdateMem(pWrData, iRow, uiChnlGrp);
    }
}

void
CSCDramFailCap::SetAddrChnlBitValue(unsigned int *pAddrData, int Chnl,
                                    long value)
{
    int iIntOff, iBitOff;

    BitPos(iIntOff, iBitOff, Chnl);

    *(pAddrData + iIntOff) =
        (*(pAddrData + iIntOff) & ~(1 << iBitOff)) | (value << iBitOff);
}

void
CSCDramFailCap::SetCellData(unsigned int uiRow, unsigned int uiCol,
                            EDataState eDataState)
{
    m_wxMemGrid->SetCellTextColour(uiRow, uiCol,
                                   eDataState ==
                                   DATA_INIT ? CSCDramView::
                                   m_TextInitClr : CSCDramView::
                                   m_TextChngClr);
    m_wxMemGrid->SetCellBackgroundColour(uiRow, uiCol,
                                         CSCDramView::m_BackClr);
}

void
CSCDramFailCap::UpdateMem(unsigned int *pNewData, unsigned int uiRow,
                          unsigned int uiChnlGrp)
{
    unsigned int uiSrcFrom = m_arrChnlGrps[uiChnlGrp][0];
    unsigned int uiSrcTo = m_arrChnlGrps[uiChnlGrp][1];

    if (uiSrcFrom > uiSrcTo) {
        unsigned int tmp = uiSrcFrom;

        uiSrcFrom = uiSrcTo;
        uiSrcTo = tmp;
    }

    for (int n = 0; n < m_iChnlGrps; n++) {
        if (n == (int) uiChnlGrp)       //bs
        {
            continue;
        }

        unsigned int uiChnlFrom = m_arrChnlGrps[n][0];
        unsigned int uiChnlTo = m_arrChnlGrps[n][1];

        if (uiChnlFrom <= uiChnlTo ?
            (uiSrcTo < uiChnlFrom || uiSrcFrom > uiChnlTo) :
            (uiSrcFrom > uiChnlFrom || uiSrcTo < uiChnlTo)) {
            continue;
        }
        SetGrpData(pNewData, uiRow, n);
    }
}

void
CSCDramFailCap::WriteInst(unsigned int uiAddr)
{
  if(InstDpin96Prt()->getFirmwareLevel() != CSCInstDpin96::keDpin96_VMC)
  {
    InstDpin96Prt()->WriteDram(m_iSectInd, uiAddr, m_pWrBuf,
      m_iDataWidth,
      InstDpin96Prt()->m_MC_DRAM_MACRO_D,
      InstDpin96Prt()->m_MC_VEC_WIDTH_3BIT);
  }
  else
  {
    InstDpin96Prt()->VmcCaptureWr(m_iSectInd, uiAddr, m_pWrBuf, m_iDataWidth);
  }
  
}

void
CSCDramFailCap::WriteMem(int iRow, int iCol, bool bCellData)
{
    unsigned int uiWrData = GridTable()->GetValueAsLong(iRow, iCol);
    unsigned int uiAddr = iRow + m_iRegAddrBeg;

    ReadMem(m_pWrBuf, uiAddr);

    if (iCol < CtrlCols()) {
        unsigned int uiMsb, uiLsb;

        CtrlMsbLsb(CtrlCols() - iCol - 1, uiMsb, uiLsb);
        CSCBuCommon::setUintArryBits(uiWrData, m_pWrBuf, uiMsb, uiLsb);
        SetCellData(iRow, iCol, DATA_CHANGED);
    } else {
        WriteChnlsGrp(m_pWrBuf, uiWrData, iRow, iCol);
    }

    WriteInst(uiAddr);
}

void
CSCDramFailCap::BitPos(int &iIntOff, int &iBitOff, int iChln)
{
    iBitOff = iChln;

    if (iBitOff < 32) {
        iIntOff = 0;
    } else {
        iIntOff = 1;
        iBitOff -= 32;
    }
}

//===============================================================================
//      CSCDramC          
//===============================================================================


unsigned int
    CSCDramC::sm_arrCtrlStartBit_[] = {
    0,                          //  8 bits CLN_FSET     
    8,                          //  8 bits CLN_TSET     
    16,                         // 16 bits CLN_STIL
    32,                         // 32 bits CLN_OPERAND  
    64,                         //  1 bits CLN_STORE_VECTOR
    65,                         //  1 bits CLN_SCOPE
    66,                         //  1 bits CLN_IGNORE_FAIL
    67,                         //  1 bits CLN_CYCLE_TYPE_ERROR
    68,                         //  1 bits CLN_CYCLE_TYPE_DATA
    69,                         //  1 bits CLN_FC_START
    70,                         //  1 bits CLN_FC_END  
    71,                         //  1 bits CLN_ASSERT_SCAN_DATA
    72,                         //  4 bits CLN_OP_CODE
    76

};
unsigned int
    CSCDramC::sm_arrCtrlStartBit_v[] = {
    0,                          //  8 bits CLN_FSET     
    8,                          //  8 bits CLN_TSET     
    16,                         // 16 bits CLN_STIL
    32,                         // 32 bits CLN_OPERAND  
    64,                         //  1 bits CLN_STORE_VECTOR
    65,                         //  1 bits CLN_SCOPE
    66,                         //  1 bits CLN_IGNORE_FAIL
    67,                         //  1 bits CLN_CYCLE_TYPE_ERROR
    68,                         //  1 bits CLN_CYCLE_TYPE_DATA
    69,                         //  1 bits CLN_FC_START
    70,                         //  1 bits CLN_FC_END  
    //71,                         //  SPARE
    72,                         //  5 bits CLN_OP_CODE
    77
};

unsigned int
    CSCDramC::sm_arrCtrlBits_[] = {
    8,                          //  8 bits CLN_FSET     
    8,                          //  8 bits CLN_TSET     
    16,                         // 16 bits CLN_STIL
    32,                         // 32 bits CLN_OPERAND  
    1,                         //  1 bits CLN_STORE_VECTOR
    1,                         //  1 bits CLN_SCOPE
    1,                         //  1 bits CLN_IGNORE_FAIL
    1,                         //  1 bits CLN_CYCLE_TYPE_ERROR
    1,                         //  1 bits CLN_CYCLE_TYPE_DATA
    1,                         //  1 bits CLN_FC_START
    1,                         //  1 bits CLN_FC_END  
    1,                        //  1 bits CLN_ASSERT_SCAN_DATA
    4                         //  4 bits CLN_OP_CODE
};

unsigned int
    CSCDramC::sm_arrCtrlBits_v[] = {
    8,                          //  8 bits CLN_FSET     
    8,                          //  8 bits CLN_TSET     
    16,                         // 16 bits CLN_STIL
    32,                         // 32 bits CLN_OPERAND  
    1,                         //  1 bits CLN_STORE_VECTOR
    1,                         //  1 bits CLN_SCOPE
    1,                         //  1 bits CLN_IGNORE_FAIL
    1,                         //  1 bits CLN_CYCLE_TYPE_ERROR
    1,                         //  1 bits CLN_CYCLE_TYPE_DATA
    1,                         //  1 bits CLN_FC_START
    1,                         //  1 bits CLN_FC_END  
    5                         //  5 bits CLN_OP_CODE
};

const int
    CSCDramC::sm_iCtrlBytes = 10;       // 76 bit ctrls

const int
    CSCDramC::sm_iCtrlBits_ = 76;
const int
    CSCDramC::sm_iCtrlBits_v = 77;


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDramC::CSCDramC(CSCInstDpin96 * pInstDpin96,
                   const ChanRangeList * pChanRangeList, int iSectInd,
                   int iBegAddr, int iEndAddr):
CSCDram(pInstDpin96, pChanRangeList, iSectInd, iBegAddr, iEndAddr, 7)
{
  m_firmwareLevel=pInstDpin96->getFirmwareLevel();
}

CSCDramC::~CSCDramC()
{
}

void
CSCDramC::HwToTable()
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDram::HwToTable();
}

void
CSCDramC::TableToHw()
{
	InstDpin96Prt()->EnableDramAccess(m_iSectInd);
	CSCDram::TableToHw();
}

void
CSCDramC::WriteMem(int iRow, int iCol, bool bCellData)
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDram::WriteMem(iRow, iCol, bCellData);
}

int 
CSCDramC::CtrlCols()
{
  if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)  
    return CTRLS-1;
  else
    return CTRLS;
};

int 
CSCDramC::CtrlBits()
{
  if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)
    return sm_iCtrlBits_v;
  else
    return sm_iCtrlBits_;
};

void 
CSCDramC::CtrlMsbLsb(unsigned int uiCtrl, unsigned int &uiMsb,
                     unsigned int &uiLsb)
{        
  if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)
  {
    uiLsb = sm_arrCtrlStartBit_v[uiCtrl];
    uiMsb = uiLsb + sm_arrCtrlBits_v[uiCtrl] - 1;        
  }
  else
  {
    uiLsb = sm_arrCtrlStartBit_[uiCtrl];
    uiMsb = uiLsb + sm_arrCtrlBits_[uiCtrl] - 1;        
  }
};


//===============================================================================
//      CSCDramRawC
//===============================================================================

CSCDramRawC::CSCDramRawC(CSCInstDpin96 * pInstDpin96, int iSectInd,
                         unsigned int uiRegAddrBeg, unsigned int uiRegAddrEnd,
                         int iDataWidth):
CSCDramRaw(pInstDpin96, iSectInd, uiRegAddrBeg, uiRegAddrEnd, /*7 */
           iDataWidth)
{
  m_firmwareLevel=pInstDpin96->getFirmwareLevel();
}

CSCDramRawC::~CSCDramRawC()
{
}

void
CSCDramRawC::InitMemGrid(wxGrid * pMemGrid)
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDramRaw::InitMemGrid(pMemGrid);
}

void
CSCDramRawC::HwToTable()
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDramRaw::HwToTable();
}

void
CSCDramRawC::TableToHw()
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
	CSCDramRaw::TableToHw();
}

void
CSCDramRawC::WriteMem(int iRow, int iCol, bool bCellData)
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDramRaw::WriteMem(iRow, iCol, bCellData);
}

//===============================================================================
//      CSCDramFailCapC          
//===============================================================================
const int
    CSCDramFailCapC::sm_iCtrlBits = 46;
const int    CSCDramFailCapC::sm_iLastCtrlBit = 48;
const int
    CSCDramFailCapC::sm_iCtrlBytes = 6;

unsigned int
    CSCDramFailCapC::sm_arrCtrlStartBit_0[] = {
    48,                         //   16 bits CLN_STIL
    64,                         //    1 bits CLN_DUT_P_F
    65,                         //    1 bits CLN_DUT_DATA
    66,                         //   28 bits CLN_CYCLE
    94
};
unsigned int
    CSCDramFailCapC::sm_arrCtrlStartBit_1[] = {
    48,                         //   8 bits fset
    56,                         //   8 bits tset
    64,                         //    1 bits F-tag
    65,                         //    1 bits D-tag
    66,                         //   28 bits vector_addr
    94
};

unsigned int
    CSCDramFailCapC::sm_arrCtrlStartBit_2[] = {
    48,                         //   32 bits cycle_count or xyz_addresss
    80,                         //   10 bits zero
    90,                         //    1 bits F-tag
    91,                         //    1 bits D-tag
    92
};


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDramFailCapC::CSCDramFailCapC(CSCInstDpin96 * pInstDpin96,
                                 const ChanRangeList * pChanRangeList,
                                 int iSectInd, int iBegAddr, int iEndAddr):
CSCDramFailCap(pInstDpin96, pChanRangeList, iSectInd, iBegAddr, iEndAddr, 3)
{
  m_ContextMode = FixContextMode();
}

CSCDramFailCapC::~CSCDramFailCapC()
{
}

/////////////////////////////////////////////////////////////////////////

void
CSCDramFailCapC::HwToTable()
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDramFailCap::HwToTable();
}

void
CSCDramFailCapC::TableToHw()
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDramFailCap::TableToHw();
}

void
CSCDramFailCapC::WriteMem(int iRow, int iCol, bool bCellData)
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDramFailCap::WriteMem(iRow, iCol, bCellData);
}

void 
CSCDramFailCapC::CtrlMsbLsb(unsigned int uiCtrl, unsigned int &uiMsb,
                            unsigned int &uiLsb)
{
  if(m_ContextMode == 1)
  { 
    uiLsb = sm_arrCtrlStartBit_1[uiCtrl];
    uiMsb = sm_arrCtrlStartBit_1[uiCtrl + 1] - 1;
  }
  else
    if(m_ContextMode == 2 || m_ContextMode == 3 )
    { 
      uiLsb = sm_arrCtrlStartBit_2[uiCtrl];
      uiMsb = sm_arrCtrlStartBit_2[uiCtrl + 1] - 1;
    }
    else
    { 
      uiLsb = sm_arrCtrlStartBit_0[uiCtrl];
      uiMsb = sm_arrCtrlStartBit_0[uiCtrl + 1] - 1;
    }    
}  

int 
CSCDramFailCapC::FixContextMode()
{
#ifndef EMULATOR
    csc::UINT32 uiMajor = 0;
    csc::UINT32 uiMinor = 0;
    csc::UINT32 uiBuild = 0;

    if (!InstDpin96Prt()->getFirmwareRev( m_iSectInd, uiMajor, uiMinor, uiBuild))
        return 0;


    if (uiMajor < 4 || (uiMajor == 4 && uiMinor < 5) || (uiMajor == 4 && uiMinor == 5 && uiBuild < 2)) 
        return 0;
   
#endif

    unsigned int uiRdData = 0;
    unsigned int uiPrevData;
	
    unsigned int uiOffset = 0;  
    InstDpin96Prt()->ReadReg( uiRdData, m_iSectInd, RegInd::sm_VMC_CGEN_INPUT_FILTER_CSR,
                 uiOffset, uiPrevData );

	return ( uiRdData & 0x70000 )>>16;  
}

//===============================================================================
//      CSCDramRawFailCapC
//===============================================================================

CSCDramRawFailCapC::CSCDramRawFailCapC(CSCInstDpin96 * pInstDpin96,
                                       int iSectInd,
                                       unsigned int uiRegAddrBeg,
                                       unsigned int uiRegAddrEnd,
                                       int iDataWidth):
CSCDramRawFailCap(pInstDpin96, iSectInd, uiRegAddrBeg, uiRegAddrEnd,
                  iDataWidth)
{
}

CSCDramRawFailCapC::~CSCDramRawFailCapC()
{
}

void
CSCDramRawFailCapC::InitMemGrid(wxGrid * pMemGrid)
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDramRawFailCap::InitMemGrid(pMemGrid);
}

void
CSCDramRawFailCapC::HwToTable()
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDramRawFailCap::HwToTable();
}

void
CSCDramRawFailCapC::TableToHw()
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDramRawFailCap::TableToHw();
}

void
CSCDramRawFailCapC::WriteMem(int iRow, int iCol, bool bCellData)
{
    InstDpin96Prt()->EnableDramAccess(m_iSectInd);
    CSCDramRawFailCap::WriteMem(iRow, iCol, bCellData);
}
