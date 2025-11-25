// VIS16MainDiagramDoc.h: interface for the CSCVIS16MainDiagramDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VIS16MAINDIAGRAMDOC_H__4E115BF1_73AD_4338_8043_824ADA00746B__INCLUDED_)
#define AFX_VIS16MAINDIAGRAMDOC_H__4E115BF1_73AD_4338_8043_824ADA00746B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramDoc.h"

class CSCInstVIS16;
class CSCVisChnl;

class CSCVIS16MainDiagramDoc : public CSCDiagramDoc  
{
	DECLARE_DYNAMIC_CLASS(CSCVIS16MainDiagramDoc)
		
public:
	CSCVIS16MainDiagramDoc();
	CSCVIS16MainDiagramDoc(CSCInstVIS16 *pInstVIS16, int iPin);
	virtual ~ CSCVIS16MainDiagramDoc();
	
	enum EElements
	{
		BLOCK_CLAMP_HIGH,
		BLOCK_CLAMP_LOW,
		BLOCK_EXTERNAL_SIGNAL_0,
		BLOCK_EXTERNAL_SIGNAL_1,
		BLOCK_EXTERNAL_SIGNAL_2,
		BLOCK_EXTERNAL_SIGNAL_3,
		BLOCK_RECT_0,
		BLOCK_RECT_1,
		BLOCK_RECT_2,
		BLOCK_RESISTOR_100R_0,
		BLOCK_RESISTOR_100R_1,
		BLOCK_RESISTOR_1M_0,
		BLOCK_RESISTOR_1M_1,
		BLOCK_TIME_RECT,
		BLOCK_VIS16_VFORCE,
		BLOCK_WIDGET_IGATE,
		BLOCK_WIDGET_INEGLIMIT,
		BLOCK_WIDGET_IPOSLIMIT,
		BLOCK_WIDGET_IRANGE,
		BLOCK_WIDGET_MGATE,
		BLOCK_WIDGET_OGT_HIGH,
		BLOCK_WIDGET_OGT_LOW,
		BLOCK_WIDGET_OUTPUT_VOLTAGE,
		BLOCK_WIDGET_SETTLING_TIME,
		BLOCK_WIDGET_SLEW_RATE,
		BLOCK_WIDGET_VGATE,
		BLOCK_WIDGET_VNEGSUPPLY,
		BLOCK_WIDGET_VPOSSUPPLY,
		BLOCK_WIDGET_VRANGE,
		SWITCH_100R_H,
		SWITCH_100R_L,
		SWITCH_CLAMP_H,
		SWITCH_CLAMP_L,
		SWITCH_HI_F_CHX,
		SWITCH_HI_S_CHX,
		SWITCH_LO_S_CHX,
		TEXT_HIGH,
		TEXT_LOW,
		WIDGET_BLK_TIME,

		INTERSECT_START,
		INTERSECTION0 = INTERSECT_START,
		INTERSECTION1,
		INTERSECTION2,
		INTERSECTION3,
		INTERSECTION4,
		INTERSECTION5,
		INTERSECTION6,
		INTERSECTION7,
		INTERSECTION8,
		INTERSECTION9,
		INTERSECTION10,
		INTERSECTION11,
		INTERSECTION12,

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
		Wire12,
		Wire13,
		Wire14,
		Wire15,
		Wire16,
		Wire17,
		Wire18,
		Wire19,
		Wire20,
		Wire21,
		Wire22,
		Wire23,
		Wire24,
		Wire25,
		Wire26,
		Wire27,
		Wire28,
		Wire29,
		Wire30,
		Wire31,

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

protected:	
	int m_iPin;
	CSCVisChnl *m_pVisChnl;

	static wxString sm_s_vRange[4];
	static wxString sm_s_vPosSupply[3];
	static wxString sm_s_vNegSupply[3];
	static wxString sm_s_iRange[7];
	static wxString sm_s_OGT_HL[4];
	static wxString sm_s_SlewRate[2];
	static wxString sm_s_SettlingTime[4];
};

#endif // !defined(AFX_VIS16MAINDIAGRAMDOC_H__4E115BF1_73AD_4338_8043_824ADA00746B__INCLUDED_)
