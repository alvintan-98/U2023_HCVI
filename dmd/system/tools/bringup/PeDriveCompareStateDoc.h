// PeDriveCompareStateDoc.h: interface for the CSCPeDriveCompareStateDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PEDRIVECOMPARESTATEDOC_H__8C988D85_9C45_4B60_A957_1B22B03AA2FD__INCLUDED_)
#define AFX_PEDRIVECOMPARESTATEDOC_H__8C988D85_9C45_4B60_A957_1B22B03AA2FD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <vector>
#include "wx/docview.h"
#include "InteractDoc.h"

class CSCInstDpin96;
class CSCDpin96PinElectronics;


class CSCPeDriveCompareStateDoc : public CSCInteractChnlDoc  
{
    DECLARE_DYNAMIC_CLASS(CSCPeDriveCompareStateDoc)

public:
	enum ECpuReg
	{
		ST_SEL_D,			
		ST_HOLD_D,			
		ST_D_DIAG,			
		ST_SEL_D_FFEA,		
		ST_SEL_D_CFEA,		
		ST_SEL_D_FD,			
		ST_SEL_D_CD,			
		ST_SEL_EN_OR,		
		ST_SEL_D_OR,			
		ST_SEL_D_BP,			
		ST_SEL_RT_D,			
		ST_CPU_D,			

		ST_SEL_EN,
		ST_HOLD_EN,
		ST_EN_DIAG,
		ST_SEL_EN_FFEA,
		ST_SEL_EN_CFEA,
		ST_SEL_EN_FD,
		ST_SEL_EN_CD,
		ST_SEL_EN_BP,
		ST_SEL_RT_EN,
		ST_CPU_EN,

		ST_Sel_CB_FFEA,
		ST_Sel_CB_CD,
		ST_Sel_CB_FD,
		ST_Sel_MU_B,
		ST_CPU_CB,

		ST_Sel_CA_FFEA,
		ST_Sel_CA_CD,
		ST_Sel_CA_FD,
		ST_Sel_MU_A,
		ST_CPU_CA,

		ST_Sel_C_BP
	};

	CSCPeDriveCompareStateDoc();
	CSCPeDriveCompareStateDoc(CSCInstDpin96 * pInstDpin96,	const ChanRangeList * pChanRangeList);
	
	virtual ~CSCPeDriveCompareStateDoc();


    virtual void HwToTable();

    virtual void TableToHw();

	void Init();

	unsigned int GetDriveState(CSCDpin96PinElectronics* pPe);

	unsigned int CalcDriveState(CSCDpin96PinElectronics* pPe);

	unsigned int GetHiZState(CSCDpin96PinElectronics* pPe);

	unsigned int CalcHiZState(CSCDpin96PinElectronics* pPe);

	unsigned int GetCompBState(CSCDpin96PinElectronics* pPe);

	unsigned int CalcCompBState(CSCDpin96PinElectronics* pPe);

	unsigned int GetCompAState(CSCDpin96PinElectronics* pPe);

	unsigned int CalcCompAState(CSCDpin96PinElectronics* pPe);

	CSCDpin96PinElectronics* GetDpin96PinElct(unsigned int iPin);

	void UpdateChnlsGrp(unsigned int uiChnlGrp, int iCol, unsigned int uiValue);

	virtual void UpdateCpuRegValue(CSCDpin96PinElectronics *pPe, int eCpuReg, unsigned int uiVal);

	static const int sm_iBusCol[][2];

	static int sm_arrDriveRegs[];

	static int sm_arrHiZRegs[];

	static int sm_arrCompBRegs[];

	static int sm_arrCompARegs[];

private:
    typedef std::vector<CSCDpin96PinElectronics*> CSCDpin96PEArr;
	CSCDpin96PEArr m_Dpin96PEArr;
};

#endif // !defined(AFX_PEDRIVECOMPARESTATEDOC_H__8C988D85_9C45_4B60_A957_1B22B03AA2FD__INCLUDED_)
