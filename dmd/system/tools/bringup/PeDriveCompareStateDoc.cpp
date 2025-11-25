// PeDriveCompareStateDoc.cpp: implementation of the CSCPeDriveCompareStateDoc class.
//
//////////////////////////////////////////////////////////////////////
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "PeDriveCompareStateDoc.h"
#include "PeDriveCompareStateView.h"
#include "Dpin96Pate.h"


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC_CLASS(CSCPeDriveCompareStateDoc, CSCInteractChnlDoc)


const int CSCPeDriveCompareStateDoc::sm_iBusCol[CSCPeDrvCmpStGridTable::DELAY_COLS][2] = {
	{ CSCPeDrvCmpStGridTable::COL_D_FFEA, CSCDpin96PinElectronics::CB_D_FFEA},
	{ CSCPeDrvCmpStGridTable::COL_D_CFEA, CSCDpin96PinElectronics::CB_D_CFEA},
	{ CSCPeDrvCmpStGridTable::COL_D_FD, CSCDpin96PinElectronics::CB_D_FD},
	{ CSCPeDrvCmpStGridTable::COL_D_CD, CSCDpin96PinElectronics::CB_D_CD},

	{ CSCPeDrvCmpStGridTable::COL_EN_FFEA, CSCDpin96PinElectronics::CB_EN_FFEA},
	{ CSCPeDrvCmpStGridTable::COL_EN_CFEA, CSCDpin96PinElectronics::CB_EN_CFEA},
	{ CSCPeDrvCmpStGridTable::COL_EN_FD, CSCDpin96PinElectronics::CB_EN_FD},
	{ CSCPeDrvCmpStGridTable::COL_EN_CD, CSCDpin96PinElectronics::CB_EN_CD},

	{ CSCPeDrvCmpStGridTable::COL_CB_FFEA, CSCDpin96PinElectronics::CB_CB_FFEA},
	{ CSCPeDrvCmpStGridTable::COL_CB_CD, CSCDpin96PinElectronics::CB_CB_CD},
	{ CSCPeDrvCmpStGridTable::COL_CB_FD, CSCDpin96PinElectronics::CB_CB_FD},

	{ CSCPeDrvCmpStGridTable::COL_CA_FFEA, CSCDpin96PinElectronics::CB_CA_FFEA},
	{ CSCPeDrvCmpStGridTable::COL_CA_CD, CSCDpin96PinElectronics::CB_CA_CD},
	{ CSCPeDrvCmpStGridTable::COL_CA_FD, CSCDpin96PinElectronics::CB_CA_FD },
};

int CSCPeDriveCompareStateDoc::sm_arrDriveRegs[] ={
	CSCDpin96PinElectronics::CR_SEL_D,
	CSCDpin96PinElectronics::CR_HOLD_D,
	CSCDpin96PinElectronics::CR_D_DIAG,
	CSCDpin96PinElectronics::CR_SEL_D_FFEA,
	CSCDpin96PinElectronics::CR_SEL_D_CFEA,
	CSCDpin96PinElectronics::CR_SEL_D_FD,
	CSCDpin96PinElectronics::CR_SEL_D_CD,
	CSCDpin96PinElectronics::CR_SEL_EN_OR,
	CSCDpin96PinElectronics::CR_SEL_D_OR,
	CSCDpin96PinElectronics::CR_SEL_D_BP,
	CSCDpin96PinElectronics::CR_SEL_RT_D,
	CSCDpin96PinElectronics::CR_CPU_D,
};

int CSCPeDriveCompareStateDoc::sm_arrHiZRegs[] ={
	CSCDpin96PinElectronics::CR_SEL_EN,
	CSCDpin96PinElectronics::CR_HOLD_EN,
	CSCDpin96PinElectronics::CR_EN_DIAG,
	CSCDpin96PinElectronics::CR_SEL_EN_FFEA,
	CSCDpin96PinElectronics::CR_SEL_EN_CFEA,
	CSCDpin96PinElectronics::CR_SEL_EN_FD,
	CSCDpin96PinElectronics::CR_SEL_EN_CD,
	CSCDpin96PinElectronics::CR_SEL_EN_BP,
	CSCDpin96PinElectronics::CR_SEL_RT_EN,
	CSCDpin96PinElectronics::CR_CPU_EN,
};

int CSCPeDriveCompareStateDoc::sm_arrCompBRegs[] ={
	CSCDpin96PinElectronics::CR_Sel_CB_FFEA,
	CSCDpin96PinElectronics::CR_Sel_CB_CD,
	CSCDpin96PinElectronics::CR_Sel_CB_FD,
	CSCDpin96PinElectronics::CR_Sel_MU_B,
	CSCDpin96PinElectronics::CR_CPU_CB,
	CSCDpin96PinElectronics::CR_Sel_CPU_C,
	CSCDpin96PinElectronics::CR_Sel_C_BP
};

int CSCPeDriveCompareStateDoc::sm_arrCompARegs[] ={
	CSCDpin96PinElectronics::CR_Sel_CA_FFEA,
	CSCDpin96PinElectronics::CR_Sel_CA_CD,
	CSCDpin96PinElectronics::CR_Sel_CA_FD,
	CSCDpin96PinElectronics::CR_Sel_MU_A,
	CSCDpin96PinElectronics::CR_CPU_CA,
	CSCDpin96PinElectronics::CR_Sel_CPU_C,
	CSCDpin96PinElectronics::CR_Sel_C_BP
};


CSCPeDriveCompareStateDoc::CSCPeDriveCompareStateDoc()
{

}


CSCPeDriveCompareStateDoc::CSCPeDriveCompareStateDoc(CSCInstDpin96 * pInstDpin96,	const ChanRangeList * pChanRangeList):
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

CSCPeDriveCompareStateDoc::~CSCPeDriveCompareStateDoc()
{
	CSCDpin96PEArr::iterator it;
	for (it = m_Dpin96PEArr.begin(); it != m_Dpin96PEArr.end() ; ++it)
		(*it)->RemoveDoc(this);
}

CSCDpin96PinElectronics* CSCPeDriveCompareStateDoc::GetDpin96PinElct(unsigned int iPin)
{
	CSCDpin96PEArr::iterator it;
	for (it = m_Dpin96PEArr.begin(); it != m_Dpin96PEArr.end() && (*it)->GetPinNum() != iPin; ++it); 
	
	wxASSERT(it != m_Dpin96PEArr.end());

	return *it;
}


void
CSCPeDriveCompareStateDoc::Init()
{
	HwToTable();
}

void 
CSCPeDriveCompareStateDoc::HwToTable()
{
	CSCPeDriveCompareStateView* pView = (CSCPeDriveCompareStateView*) GetFirstView();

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
				unsigned int uiValue = 0;

				for (int d = 0; d < CSCPeDrvCmpStGridTable::DELAY_COLS; d++) 
				{
					uiValue = (*it)->ReadCpuRegister(this, (CSCDpin96PinElectronics::ECpuRegister)sm_iBusCol[d][1]);

					((CSCPeDriveCompareStateView*) GetFirstView())->SetCellData(iGrp, sm_iBusCol[d][0], uiValue, CSCPeDriveCompareStateView::DATA_INIT);
				}

				pView->SetCellData(iGrp, CSCPeDrvCmpStGridTable::COL_DRIVE_STATE, GetDriveState(*it), 
								   CSCPeDriveCompareStateView::DATA_INIT);

				pView->SetCellData(iGrp, CSCPeDrvCmpStGridTable::COL_HI_Z_STATE, GetHiZState(*it), 
								   CSCPeDriveCompareStateView::DATA_INIT);

				pView->SetCellData(iGrp, CSCPeDrvCmpStGridTable::COL_COMP_B_STATE, GetCompBState(*it), 
								   CSCPeDriveCompareStateView::DATA_INIT);

				pView->SetCellData(iGrp, CSCPeDrvCmpStGridTable::COL_COMP_A_STATE, GetCompAState(*it), 
								   CSCPeDriveCompareStateView::DATA_INIT);
			}

			uiChnlFrom += iK;
		}
	}
    GetMainFrame()->EnableDebug(true);

	((CSCPeDriveCompareStateView*) GetFirstView())->GetGrid()->ForceRefresh();
}

void 
CSCPeDriveCompareStateDoc::TableToHw()
{
	const CSCDpin96PinElectronics::ECpuRegister arrCpuRegs[] ={
		CSCDpin96PinElectronics::CR_SEL_D,
		CSCDpin96PinElectronics::CR_HOLD_D,
		CSCDpin96PinElectronics::CR_D_DIAG,
		CSCDpin96PinElectronics::CR_SEL_D_FFEA,
		CSCDpin96PinElectronics::CR_SEL_D_CFEA,
		CSCDpin96PinElectronics::CR_SEL_D_FD,
		CSCDpin96PinElectronics::CR_SEL_D_CD,
		CSCDpin96PinElectronics::CR_SEL_EN_OR,
		CSCDpin96PinElectronics::CR_SEL_D_OR,
		CSCDpin96PinElectronics::CR_SEL_D_BP,
		CSCDpin96PinElectronics::CR_SEL_RT_D,
		CSCDpin96PinElectronics::CR_CPU_D,
			
		CSCDpin96PinElectronics::CR_SEL_EN,
		CSCDpin96PinElectronics::CR_HOLD_EN,
		CSCDpin96PinElectronics::CR_EN_DIAG,
		CSCDpin96PinElectronics::CR_SEL_EN_FFEA,
		CSCDpin96PinElectronics::CR_SEL_EN_CFEA,
		CSCDpin96PinElectronics::CR_SEL_EN_FD,
		CSCDpin96PinElectronics::CR_SEL_EN_CD,
		CSCDpin96PinElectronics::CR_SEL_EN_BP,
		CSCDpin96PinElectronics::CR_SEL_RT_EN,
		CSCDpin96PinElectronics::CR_CPU_EN,
			
		CSCDpin96PinElectronics::CR_Sel_CB_FFEA,
		CSCDpin96PinElectronics::CR_Sel_CB_CD,
		CSCDpin96PinElectronics::CR_Sel_CB_FD,
		CSCDpin96PinElectronics::CR_Sel_MU_B,
		CSCDpin96PinElectronics::CR_CPU_CB,
			
		CSCDpin96PinElectronics::CR_Sel_CA_FFEA,
		CSCDpin96PinElectronics::CR_Sel_CA_CD,
		CSCDpin96PinElectronics::CR_Sel_CA_FD,
		CSCDpin96PinElectronics::CR_Sel_MU_A,
		CSCDpin96PinElectronics::CR_CPU_CA,
			
		CSCDpin96PinElectronics::CR_Sel_CPU_C,
		CSCDpin96PinElectronics::CR_Sel_C_BP,
	};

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
			
			wxASSERT(it != m_Dpin96PEArr.end());
			
			if(it != m_Dpin96PEArr.end())
			{
				for (int d = 0; d < CSCPeDrvCmpStGridTable::DELAY_COLS; d++) 
				{
					(*it)->FlashCpuReg(sm_iBusCol[d][1]);
				}

				int iRegs = sizeof(arrCpuRegs)/sizeof(int);

				for (int r = 0; r < iRegs; r++) 
				{
					(*it)->FlashCpuReg(arrCpuRegs[r]);
				}
			}
			uiChnlFrom += iK;
		}
	}
    GetMainFrame()->EnableDebug(true);
}

unsigned int 
CSCPeDriveCompareStateDoc::GetDriveState(CSCDpin96PinElectronics* pPe)
{
	int iRegs = sizeof(sm_arrDriveRegs)/sizeof(int);

	for (int r = 0; r < iRegs; r++) 
	{
		pPe->ReadCpuRegister(this, (CSCDpin96PinElectronics::ECpuRegister)sm_arrDriveRegs[r]);
	}
	return CalcDriveState(pPe);
}

unsigned int 
CSCPeDriveCompareStateDoc::CalcDriveState(CSCDpin96PinElectronics* pPe)
{
	unsigned int uiValue=0;

	if (pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_RT_D))
	{
		if(pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_D_BP))
			uiValue = CSCPeDrvCmpStGridTable::STATE_DIRECT;
		else if(!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_D) && 
				!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_HOLD_D) && 
				!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_D_DIAG) && 
				 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_D_FFEA) && 
				 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_D_CFEA) && 
				 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_D_FD) && 
				 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_D_CD) && 
				!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_EN_OR) && 
				!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_D_OR) 
				)
			uiValue = CSCPeDrvCmpStGridTable::STATE_DELAYED;
		else
			uiValue = CSCPeDrvCmpStGridTable::STATE_UNKNOWN;
	}
	else 
	{
		uiValue = pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_CPU_D) ? CSCPeDrvCmpStGridTable::STATE_FORCE_1 :
											 CSCPeDrvCmpStGridTable::STATE_FORCE_0;
	}

	return uiValue; 

}

unsigned int 
CSCPeDriveCompareStateDoc::GetHiZState(CSCDpin96PinElectronics* pPe)
{
	int iRegs = sizeof(sm_arrHiZRegs)/sizeof(int);

	for (int r = 0; r < iRegs; r++) 
	{
		pPe->ReadCpuRegister(this, (CSCDpin96PinElectronics::ECpuRegister)sm_arrHiZRegs[r]);
	}

	return CalcHiZState(pPe);
}

unsigned int 
CSCPeDriveCompareStateDoc::CalcHiZState(CSCDpin96PinElectronics* pPe)
{
	unsigned int uiValue=0;

	if (pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_RT_EN))
	{
		if(pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_EN_BP))
			uiValue = CSCPeDrvCmpStGridTable::STATE_DIRECT;
		else if(!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_EN) && 
				!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_HOLD_EN) && 
				!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_EN_DIAG) && 
				 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_EN_FFEA) && 
				 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_EN_CFEA) && 
				 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_EN_FD) && 
				 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_SEL_EN_CD)
				)
			uiValue = CSCPeDrvCmpStGridTable::STATE_DELAYED;
		else
			uiValue = CSCPeDrvCmpStGridTable::STATE_UNKNOWN;
	}
	else 
	{
		uiValue = pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_CPU_EN) ? CSCPeDrvCmpStGridTable::STATE_FORCE_1 :
											 CSCPeDrvCmpStGridTable::STATE_FORCE_0;
	}
	return uiValue; 
}

unsigned int 
CSCPeDriveCompareStateDoc::GetCompBState(CSCDpin96PinElectronics* pPe)
{
	int iRegs = sizeof(sm_arrCompBRegs)/sizeof(int);

	for (int r = 0; r < iRegs; r++) 
	{
		pPe->ReadCpuRegister(this, (CSCDpin96PinElectronics::ECpuRegister)sm_arrCompBRegs[r]);
	}

	return CalcCompBState(pPe);
}

unsigned int 
CSCPeDriveCompareStateDoc::CalcCompBState(CSCDpin96PinElectronics* pPe)
{
	unsigned int uiValue=0;

	if (pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_C_BP))
	{
		uiValue = CSCPeDrvCmpStGridTable::STATE_DIRECT;
	}
	else
	{
		if( !pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CB_FFEA) && 
			!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CB_CD) && 
			!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CB_FD) && 
			 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_MU_B) &&
			 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CPU_C))
			uiValue = pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_CPU_CB) ? CSCPeDrvCmpStGridTable::STATE_FORCE_1 :
												  CSCPeDrvCmpStGridTable::STATE_FORCE_0;
		else if(	pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CB_FFEA) && 
					pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CB_CD) && 
					pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CB_FD) && 
					!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_MU_B) )

			uiValue = CSCPeDrvCmpStGridTable::STATE_DELAYED;
		else
			uiValue = CSCPeDrvCmpStGridTable::STATE_UNKNOWN;
	}
	return uiValue; 

}

unsigned int 
CSCPeDriveCompareStateDoc::GetCompAState(CSCDpin96PinElectronics* pPe)
{
	int iRegs = sizeof(sm_arrCompARegs)/sizeof(int);

	for (int r = 0; r < iRegs; r++) 
	{
		pPe->ReadCpuRegister(this, (CSCDpin96PinElectronics::ECpuRegister)sm_arrCompARegs[r]);
	}
	return CalcCompAState(pPe);
}

unsigned int 
CSCPeDriveCompareStateDoc::CalcCompAState(CSCDpin96PinElectronics* pPe)
{
	unsigned int uiValue=0;

	if (pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_C_BP))
	{
		uiValue = CSCPeDrvCmpStGridTable::STATE_DIRECT;
	}
	else
	{
		if( !pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CA_FFEA) && 
			!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CA_CD) && 
			!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CA_FD) && 
			 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_MU_A)  &&
			 pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CPU_C))
			uiValue = pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_CPU_CA) ? CSCPeDrvCmpStGridTable::STATE_FORCE_1 :
												  CSCPeDrvCmpStGridTable::STATE_FORCE_0;
		else if(	pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CA_FFEA) && 
					pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CA_CD) && 
					pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_CA_FD) && 
					!pPe->GetCpuRegValue(CSCDpin96PinElectronics::CR_Sel_MU_A) )

			uiValue = CSCPeDrvCmpStGridTable::STATE_DELAYED;
		else
			uiValue = CSCPeDrvCmpStGridTable::STATE_UNKNOWN;
	}
	return uiValue; 

}

void
CSCPeDriveCompareStateDoc::UpdateChnlsGrp(unsigned int uiChnlGrp, int iCol, unsigned int uiValue)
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

		((CSCPeDriveCompareStateView*) GetFirstView())->SetCellData(n, iCol, uiValue, CSCPeDriveCompareStateView::DATA_CHANGED);
    }
}

void 
CSCPeDriveCompareStateDoc::UpdateCpuRegValue(CSCDpin96PinElectronics *pPe, int eCpuReg, unsigned int uiVal)
{
	CSCPeDriveCompareStateView* pView = (CSCPeDriveCompareStateView*) GetFirstView();

	for (int iGrp = 0; iGrp < m_iChnlGrps; iGrp++) 
	{
		unsigned int uiChnlFrom, uiChnlTo;
		int iK, iNum;
		
		ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, iGrp);
		
		int i;
		
		for (i = 0; i < iNum; i++) 
		{
			if(uiChnlFrom == pPe->GetPinNum())
			{
				int d;
				for (d = 0; d < CSCPeDrvCmpStGridTable::DELAY_COLS && eCpuReg != sm_iBusCol[d][1]; d++);

				if(d < CSCPeDrvCmpStGridTable::DELAY_COLS && eCpuReg == sm_iBusCol[d][1])
				{
					pView->SetCellData(iGrp, sm_iBusCol[d][0], uiVal, CSCPeDriveCompareStateView::DATA_CHANGED);
					continue;
				}

				int iRegs = sizeof(sm_arrDriveRegs)/sizeof(int);

				int r; 
				for (r = 0; r < iRegs && eCpuReg != sm_arrDriveRegs[r]; r++);

				if(r < iRegs && eCpuReg == sm_arrDriveRegs[r])
				{
					pView->SetCellData(iGrp, CSCPeDrvCmpStGridTable::COL_DRIVE_STATE, CalcDriveState(pPe), CSCPeDriveCompareStateView::DATA_CHANGED);
					continue;
				}

				iRegs = sizeof(sm_arrHiZRegs)/sizeof(int);

				for (r= 0; r < iRegs && eCpuReg != sm_arrHiZRegs[r]; r++);

				if(r < iRegs && eCpuReg == sm_arrHiZRegs[r])
				{
					pView->SetCellData(iGrp, CSCPeDrvCmpStGridTable::COL_HI_Z_STATE, CalcHiZState(pPe), CSCPeDriveCompareStateView::DATA_CHANGED);
					continue;
				}

				iRegs = sizeof(sm_arrCompBRegs)/sizeof(int);

				for (r= 0; r < iRegs && eCpuReg != sm_arrCompBRegs[r]; r++);

				if(r < iRegs && eCpuReg == sm_arrCompBRegs[r])
				{
					pView->SetCellData(iGrp, CSCPeDrvCmpStGridTable::COL_COMP_B_STATE, CalcCompBState(pPe), 
									   CSCPeDriveCompareStateView::DATA_CHANGED);

					if(eCpuReg != CSCDpin96PinElectronics::CR_Sel_C_BP && 
					   eCpuReg != CSCDpin96PinElectronics::CR_Sel_CPU_C ) 
						continue;
				}

				iRegs = sizeof(sm_arrCompARegs)/sizeof(int);

				for (r= 0; r < iRegs && eCpuReg != sm_arrCompARegs[r]; r++);

				if(r < iRegs && eCpuReg == sm_arrCompARegs[r])
				{
					pView->SetCellData(iGrp, CSCPeDrvCmpStGridTable::COL_COMP_A_STATE, CalcCompAState(pPe), 
									   CSCPeDriveCompareStateView::DATA_CHANGED);
				}
			}
			uiChnlFrom += iK;
		}
	}
}




