// PElevelsDoc.cpp: implementation of the CSCPElevelsDoc class.
//
//////////////////////////////////////////////////////////////////////

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "PElevelsDoc.h"
#include "PElevelsView.h"
#include "Dpin96Pate.h"

/////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC_CLASS(CSCPElevelsDoc, CSCInteractChnlDoc)

int CSCPElevelsDoc::sm_iDacCol[GRID_COLS] = {
	CSCDpin96PinElectronics::DAC_NULL,
	CSCDpin96PinElectronics::DAC_DVH,
    CSCDpin96PinElectronics::DAC_DVL,
	CSCDpin96PinElectronics::DAC_VTT,
	
	CSCDpin96PinElectronics::DAC_NULL,
    CSCDpin96PinElectronics::DAC_CVA,
	CSCDpin96PinElectronics::DAC_CVB,

	CSCDpin96PinElectronics::DAC_NULL,
    CSCDpin96PinElectronics::DAC_CVA_PPMU,
	CSCDpin96PinElectronics::DAC_CVB_PPMU,

	CSCDpin96PinElectronics::DAC_NULL,
    CSCDpin96PinElectronics::DAC_V_CL_HI,
    CSCDpin96PinElectronics::DAC_V_CL_LO,
    CSCDpin96PinElectronics::DAC_V_FV,


	CSCDpin96PinElectronics::DAC_NULL,
    CSCDpin96PinElectronics::DAC_V_FI,
};


int CSCPElevelsDoc::sm_Dac2Col[] = {
	CSCPElevelsGridTable::COL_DVH,
	CSCPElevelsGridTable::COL_DVL, 
	CSCPElevelsGridTable::COL_VTT,

	CSCPElevelsGridTable::COL_CVA, 
	CSCPElevelsGridTable::COL_CVB,

	CSCPElevelsGridTable::COL_CVA_PPMU, 
	CSCPElevelsGridTable::COL_CVB_PPMU,

	CSCPElevelsGridTable::COL_V_Cl_Hi, 
	CSCPElevelsGridTable::COL_V_Cl_Lo, 
	CSCPElevelsGridTable::COL_V_FV,

	CSCPElevelsGridTable::COL_V_FI
};


int CSCPElevelsDoc::sm_VRange2Col[] = {
	CSCPElevelsGridTable::COL_VR_DRIVE,
	CSCPElevelsGridTable::COL_VR_COMP, 
	CSCPElevelsGridTable::COL_VR_PPMU,
	CSCPElevelsGridTable::COL_VR_FV, 
	CSCPElevelsGridTable::COL_VR_FI,
};


CSCPElevelsDoc::CSCPElevelsDoc()
{

}

CSCPElevelsDoc::CSCPElevelsDoc(CSCInstDpin96 * pInstDpin96,	const ChanRangeList * pChanRangeList):
CSCInteractChnlDoc(pInstDpin96, pChanRangeList)
{
	ChnlRngLst2ChnlGrps(pChanRangeList);

	for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) 
	{
		unsigned int uiChnlFrom, uiChnlTo;
		int iK, iNum;
		
		ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iGrp);
		
		int i;
		
		for (i = 0; i < iNum; i++) 
		{
			CSCDpin96PEArr::iterator it;
			for (it = m_Dpin96PEArr.begin(); it != m_Dpin96PEArr.end() && (*it)->GetPinNum() != uiChnlFrom; ++it); 
			
			if(it == m_Dpin96PEArr.end())
				m_Dpin96PEArr.push_back(pInstDpin96->getDpin96Pins()->GetPinElectronics(uiChnlFrom, this));

			uiChnlFrom += iK;
		}
	}
}

CSCPElevelsDoc::~CSCPElevelsDoc()
{
	CSCDpin96PEArr::iterator it;
	for (it = m_Dpin96PEArr.begin(); it != m_Dpin96PEArr.end() ; ++it)
		(*it)->RemoveDoc(this);
}

void
CSCPElevelsDoc::Init()
{
	HwToTable();
}

void 
CSCPElevelsDoc::HwToTable()
{
    GetMainFrame()->EnableDebug(false);

	for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) 
	{
		unsigned int uiChnlFrom, uiChnlTo;
		int iK, iNum;
		
		ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iGrp);
		
		int i;
		
		for (i = 0; i < iNum; i++) 
		{
			CSCDpin96PEArr::iterator it;
			for (it = m_Dpin96PEArr.begin(); it != m_Dpin96PEArr.end() && (*it)->GetPinNum() != uiChnlFrom; ++it); 
			
			if(it != m_Dpin96PEArr.end())
			{
				for (int d = 0; d < GRID_COLS; d++) 
				{
					unsigned int uiValue = 0;

					if(sm_iDacCol[d] != CSCDpin96PinElectronics::DAC_NULL)
						uiValue = (*it)->ReadDacIntValue(this, sm_iDacCol[d]);
					else
						uiValue = (*it)->ReadDacLvlGrpRangeIndex(this, Col2VRangeGroup(d));


					((CSCPElevelsView*) GetFirstView())->SetCellData(iGrp, d, uiValue, CSCPElevelsView::DATA_INIT);
				}
			}

			uiChnlFrom += iK;
		}
	}
    GetMainFrame()->EnableDebug(true);

	((CSCPElevelsView*) GetFirstView())->GetGrid()->ForceRefresh();

}

void 
CSCPElevelsDoc::TableToHw()
{
    GetMainFrame()->EnableDebug(false);

	for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) 
	{
		unsigned int uiChnlFrom, uiChnlTo;
		int iK, iNum;
		
		ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iGrp);
		
		int i;
		
		for (i = 0; i < iNum; i++) 
		{
			CSCDpin96PEArr::iterator it;
			for (it = m_Dpin96PEArr.begin(); it != m_Dpin96PEArr.end() && (*it)->GetPinNum() != uiChnlFrom; ++it); 
			
			if(it != m_Dpin96PEArr.end())
			{
				for (int d = 0; d < GRID_COLS; d++) 
				{
					if(sm_iDacCol[d] != CSCDpin96PinElectronics::DAC_NULL)
					{
						(*it)->FlashDacLvl(sm_iDacCol[d]);
					}
				}
			}
			else
				wxASSERT(0);

			uiChnlFrom += iK;
		}
	}
    GetMainFrame()->EnableDebug(true);

}

CSCDpin96PinElectronics* CSCPElevelsDoc::GetDpin96PinElct(unsigned int iPin)
{
	CSCDpin96PEArr::iterator it;
	for (it = m_Dpin96PEArr.begin(); it != m_Dpin96PEArr.end() && (*it)->GetPinNum() != iPin; ++it); 
	
	wxASSERT(it != m_Dpin96PEArr.end());

	return *it;
}

void 
CSCPElevelsDoc::UpdateDacIntValue(unsigned int iPin, int eDac, unsigned int uiVal)
{
	for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) 
	{
		unsigned int uiChnlFrom, uiChnlTo;
		int iK, iNum;
		
		ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iGrp);
		
		int i;
		
		for (i = 0; i < iNum; i++) 
		{
			if(uiChnlFrom == iPin)
			{
				((CSCPElevelsView*) GetFirstView())->SetCellData(iGrp, sm_Dac2Col[eDac], uiVal, CSCPElevelsView::DATA_CHANGED);
			}
			uiChnlFrom += iK;
		}
	}
}


int 
CSCPElevelsDoc::Col2VRangeGroup(int iCol)
{
	switch(iCol) {
	case CSCPElevelsGridTable::COL_VR_DRIVE:
		return CSCDpin96PinElectronics::LG_Drive;
	case CSCPElevelsGridTable::COL_VR_COMP:
		return CSCDpin96PinElectronics::LG_Comp;
	case CSCPElevelsGridTable::COL_VR_PPMU:
		return CSCDpin96PinElectronics::LG_PPMU;
	case CSCPElevelsGridTable::COL_VR_FV:
		return CSCDpin96PinElectronics::LG_FV;
	case CSCPElevelsGridTable::COL_VR_FI:
		return CSCDpin96PinElectronics::LG_FI;
	default:
		wxASSERT(0);
		break;
	}
	return -1;
}

void 
CSCPElevelsDoc::UpdateDacLvlGrpRangeIndex(unsigned int iPin, int eDacLvlGrp, int iRangeIndex)
{
	for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) 
	{
		unsigned int uiChnlFrom, uiChnlTo;
		int iK, iNum;
		
		ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iGrp);
		
		int i;
		
		for (i = 0; i < iNum; i++) 
		{
			if(uiChnlFrom == iPin)
			{
				((CSCPElevelsView*) GetFirstView())->SetCellData(iGrp, sm_VRange2Col[eDacLvlGrp], iRangeIndex, CSCPElevelsView::DATA_CHANGED);
			}
			uiChnlFrom += iK;
		}
	}
}

void
CSCPElevelsDoc::UpdateChnlsGrp(unsigned int uiChnlGrp, int iCol, unsigned int uiValue)
{
    unsigned int uiSrcFrom = m_arrChnlGrps[uiChnlGrp][0];
    unsigned int uiSrcTo = m_arrChnlGrps[uiChnlGrp][1];

    if (uiSrcFrom > uiSrcTo) {
        unsigned int tmp = uiSrcFrom;

        uiSrcFrom = uiSrcTo;
        uiSrcTo = tmp;
    }

    for (int n = 0; n < m_iChnlGrps; n++) {
        if (n == (int) uiChnlGrp)       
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

		((CSCPElevelsView*) GetFirstView())->SetCellData(n, iCol, uiValue, CSCPElevelsView::DATA_CHANGED);
    }
}



