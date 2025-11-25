// VIS16CompPanelDiagramDoc.h: interface for the CSCVIS16CompPanelDiagramDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VIS16COMPPANELDIAGRAMDOC_H__C97BCCEC_A580_44EF_BB21_E0C114073E3F__INCLUDED_)
#define AFX_VIS16COMPPANELDIAGRAMDOC_H__C97BCCEC_A580_44EF_BB21_E0C114073E3F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramDoc.h"

class CSCInstVIS16;
class CSCVisChnl;

class CSCVIS16CompPanelDiagramDoc : public CSCDiagramDoc  
{
	DECLARE_DYNAMIC_CLASS(CSCVIS16CompPanelDiagramDoc)
		
public:
	CSCVIS16CompPanelDiagramDoc();
	CSCVIS16CompPanelDiagramDoc(CSCInstVIS16 *pInstVIS16, int iPin);
	virtual ~ CSCVIS16CompPanelDiagramDoc();

	enum EElements
	{
		BLOCK_COMP_0,
		BLOCK_COMP_1,
		BLOCK_COMP_2,
		BLOCK_COMP_3,
		BLOCK_RECT_0,
		BLOCK_RECT_1,
		BLOCK_RECT_2,
		BLOCK_RECT_3,
		BLOCK_WDG_IOH_I1,
		BLOCK_WDG_IOL_I2,
		BLOCK_WDG_VOH_V1,
		BLOCK_WDG_VOL_V2,
		TEXT_IRANGE,
		TEXT_IRANGE_VALUE,
		TEXT_LH_0,
		TEXT_LH_1,
		TEXT_LH_2,
		TEXT_LH_3,
		TEXT_VRANGE,
		TEXT_VRANGE_VALUE,
		TEXT_V_MEAS_ADC_0,
		TEXT_V_MEAS_ADC_1,

		INTERSECT_START,
		INTERSECTION0 = INTERSECT_START,
		INTERSECTION1,

		BLOCKS,

		Wire0 = 0,
		Wire1,
		Wire2,
		Wire3,
		Wire4,
		Wire5,
		Wire6,
		Wire7,
		Wire8,
		Wire9,
		Wire10,
		Wire11,

		WIRES,

	};
	
	virtual int BlockCount() { return BLOCKS; };
	virtual int WireCount() { return WIRES; };
	
	virtual void CreateBlocks();
	
	virtual void Draw(wxDC * pDc);
	virtual void DataFromHw();
	virtual void DataToHw();

	virtual void InitBlocks();
	
	bool CompareDocParams(wxString & strViewTitle,
		CSCInstVIS16 * pInstVIS16, int iPin);
	
	CSCVisChnl* VisChnlPtr() {return m_pVisChnl;};
	void ComparatorOutput();


protected:	
	int m_iPin;
	CSCVisChnl *m_pVisChnl;
	
};
#endif // !defined(AFX_VIS16COMPPANELDIAGRAMDOC_H__C97BCCEC_A580_44EF_BB21_E0C114073E3F__INCLUDED_)
