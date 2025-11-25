// PElevelsDoc.h: interface for the CSCPElevelsDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PELEVELSDOC_H__EADF1903_EFBF_4016_81C0_A8FB4EE575F0__INCLUDED_)
#define AFX_PELEVELSDOC_H__EADF1903_EFBF_4016_81C0_A8FB4EE575F0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <vector>

#include "wx/docview.h"

#include "InteractDoc.h"

class CSCInstDpin96;
class CSCDpin96PinElectronics;

#define GRID_COLS 11 + 5

class CSCPElevelsDoc : public CSCInteractChnlDoc  
{
    DECLARE_DYNAMIC_CLASS(CSCPElevelsDoc)

public:
    CSCPElevelsDoc();
    CSCPElevelsDoc(CSCInstDpin96 * pInstDpin96,	const ChanRangeList * pChanRangeList);

	virtual ~CSCPElevelsDoc();

    virtual void HwToTable();

    virtual void TableToHw();

	void Init();

	CSCDpin96PinElectronics* GetDpin96PinElct(unsigned int iPin);

	virtual void UpdateDacIntValue(unsigned int iPin, int eDac, unsigned int uiVal);

	virtual void UpdateDacLvlGrpRangeIndex(unsigned int iPin, int eDacLvlGrp, int iRangeIndex);

	void UpdateChnlsGrp(unsigned int uiChnlGrp, int iCol, unsigned int uiValue);

	static int sm_iDacCol[];


	int Col2VRangeGroup(int iCol);

	static int sm_Dac2Col[];

	static int sm_VRange2Col[];


private:
    typedef std::vector<CSCDpin96PinElectronics*> CSCDpin96PEArr;
	CSCDpin96PEArr m_Dpin96PEArr;


};

#endif // !defined(AFX_PELEVELSDOC_H__EADF1903_EFBF_4016_81C0_A8FB4EE575F0__INCLUDED_)
