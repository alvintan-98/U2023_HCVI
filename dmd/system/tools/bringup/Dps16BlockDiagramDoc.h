// SCDps16BlockDiagramDoc.h: interface for the CSCDps16BlockDiagramDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SCDPS16BLOCKDIAGRAMDOC_H__B29A7FFF_48C4_401A_B3EC_9B8438DA2914__INCLUDED_)
#define AFX_SCDPS16BLOCKDIAGRAMDOC_H__B29A7FFF_48C4_401A_B3EC_9B8438DA2914__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramDoc.h"

class CSCInstDps16;
class CSCDps16Diag;
class CSCDac0;
class CSCResistor0;

class CSCDps16BlockDiagramDoc : public CSCDiagramDoc  
{
	DECLARE_DYNAMIC_CLASS(CSCDps16BlockDiagramDoc)
		
public:
    CSCDps16BlockDiagramDoc();
    CSCDps16BlockDiagramDoc(CSCInstDps16 *pInstDps16, int iPin);
    virtual ~ CSCDps16BlockDiagramDoc();
	
    enum EElements
	{
		AMPLIFIER0_0,
		ARROW_0,
		COMPARATOR0_0,
		COMPARATOR0_1,
		COMPARATOR0_LARGE_0,
		COMPARATOR0_LARGE_1,
		COMPARATOR1_0,
		DAC_FV,
		DAC_FV_GAIN,
		DAC_FV_OFFSET,
		DAC_ILIMIT,
		DAC_ILIMIT_OFFSET,
		DOT_BLOCK_MEZ,
		DOT_RECT_EXT,
		EXT_DMM,
		GROUND_0,
		GROUND_1,
		GROUND_REFERENCE,
		RESISTOR_0,
		RESISTOR_1,
		RESISTOR_2,
		RESISTOR_30,
		RESISTOR_30K,
		RESISTOR_3K,
		RESISTOR_3_,
		RESISTOR_IR0_2A,
		RESISTOR_IR1_200mA,
		RESISTOR_IR2_2mA,
		RESISTOR_IR3_200uA,
		SWITCH_0,
		SWITCH_200MA,
		SWITCH_200UA,
		SWITCH_2A,
		SWITCH_2MA,
		SWITCH_4,
		SWITCH_5,
		SWITCH_6,
		SWITCH_7,
		SWITCH_8,
		SWITCH_A,
		SWITCH_B,
		SWITCH_C,
		SWITCH_DPS_OUTPUT,
		SWITCH_HI_CAL_BUS,
		SWITCH_LO_CAL_BUS,
		TEXT_0_6_V,
		TEXT_0v_NO_LIMIT,
		TEXT_3V_MAX_LIMIT,
		TEXT_3V_MINUS,
		TEXT_3V_PLUS_0,
		TEXT_3V_PLUS_1,
		TEXT_CAL,
		TEXT_GROUND_REFERENCE,
		TEXT_HI_RANGE,
		TEXT_ILIMIT,
		TEXT_IRANGE_SENSE,
		TEXT_LO_RNG,
		TEXT_VSENSE,
		V3_REFERENCE,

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
		INTERSECTION13,
		INTERSECTION14,
		INTERSECTION15,
		INTERSECTION16,
		INTERSECTION17,
		INTERSECTION18,
		INTERSECTION19,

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
		Wire32,
		Wire33,
		Wire34,
		Wire35,
		Wire36,
		Wire37,
		Wire38,
		Wire39,
		Wire40,
		Wire41,
		Wire42,
		Wire43,
		Wire44,
		Wire45,
		Wire46,
		Wire47,
		Wire48,
		Wire49,
		Wire50,

		WIRES,

	};

	 virtual int BlockCount() { return BLOCKS; };
	 virtual int WireCount() { return WIRES; };
	 
	 virtual void CreateBlocks();
	 
	 virtual void Draw(wxDC * pDc);
	 virtual void DataFromHw();
	 virtual void DataToHw();
	 
	 bool CompareDocParams(wxString & strViewTitle,
		 CSCInstDps16 * pInstDps16, int iPin);

     void SetDacVal(CSCDac0 *pDac, double dVal);
	
	 void SetIRange(CSCResistor0 *pIR);

	 void SetIRangeBlockStates(int iCI);
	 
protected:

	int m_iPin;

    CSCDps16Diag *m_pDps16Diag;
};

#endif // !defined(AFX_SCDPS16BLOCKDIAGRAMDOC_H__B29A7FFF_48C4_401A_B3EC_9B8438DA2914__INCLUDED_)
