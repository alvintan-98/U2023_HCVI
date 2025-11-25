// Dpin96CntrResDoc.h: interface for the CSCDpin96CntrREsDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DPIN96CNTRRESDOC_H__865F6361_BBDD_46B5_9363_3A0887A41598__INCLUDED_)
#define AFX_DPIN96CNTRRESDOC_H__865F6361_BBDD_46B5_9363_3A0887A41598__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramDoc.h"
#include "Dpin96CntrRes.h"

//-------------------------------------------------------------------------------
//              CSCDpin96CntrResDoc 
//-------------------------------------------------------------------------------
//#define BLOCK_TEST

class CSCDpin96CntrResDoc:public CSCDiagramDoc
{
    DECLARE_DYNAMIC_CLASS(CSCDpin96CntrResDoc)

  public:
      CSCDpin96CntrResDoc();
      CSCDpin96CntrResDoc(CSCInstDpin96 * pInstDpin96);
      virtual ~ CSCDpin96CntrResDoc();

    enum ECentralElements
    {
        PE_GROUP_0,
        PE_GROUP_1,
        PE_GROUP_2,
        PE_GROUP_3,

        ADC_CAL_FORCE_RELAY,
        ADC_CAL_SENSE_RELAY,

        ADC_IN_RELAY_2,
        ADC_IN_RELAY_0,
        ADC_IN_RELAY_1,

        CENTRAL_ADC,
        CENTRAL_DAC,

        RESISTOR_1M,
        RESISTOR_249K,
        RESISTOR_62K,
        RESISTOR_16K,
        RESISTOR_39K,
        RESISTOR_1K,
        RESISTOR_255,
        RESISTOR_64,

        CENTRAL_GROUND,
        CENTRAL_SWITCH,

        TEXT_0,
        TEXT_1,
        TEXT_2,
        TEXT_3,
        TEXT_4,
        TEXT_5,
        TEXT_6,
        TEXT_7,
        TEXT_8,
        TEXT_9,
        TEXT_10,
        TEXT_11,
        TEXT_12,
        TEXT_13,
        TEXT_14,
        TEXT_15,
        TEXT_16,
        TEXT_17,
        TEXT_18,
        TEXT_19,
        TEXT_20,
        TEXT_21,
        TEXT_22,
        TEXT_23,
        TEXT_24,
        TEXT_25,
        TEXT_26,
        TEXT_27,
        TEXT_28,
        TEXT_29,
        TEXT_30,
        TEXT_31,
        TEXT_32,
        TEXT_33,
        TEXT_34,
        TEXT_35,
        TEXT_36,
        TEXT_37,
        TEXT_38,
        TEXT_39,
        TEXT_40,
        TEXT_41,
        TEXT_42,
        TEXT_43,
        TEXT_44,
        TEXT_45,
        TEXT_46,
        TEXT_47,
        TEXT_48,
        TEXT_49,
        TEXT_50,

        //WIRES

        PMUF_0 = 0,
        PMUF_1,
        PMUF_2,
        PMUF_3,
        PMUF_4,
        PMUF_5,
        PMUF_6,

        PMUS_0,
        PMUS_1,
        PMUS_2,
        PMUS_3,
        PMUS_4,
        PMUS_5,
        PMUS_6,

        MON_0,
        MON_1,
        MON_2,
        MON_3,

        WIRE_DAC,
        WIRE_ADC,
        WIRE_RES1M_0,
        WIRE_RES249K_0,
        WIRE_RES62K_0,
        WIRE_RES16K_0,
        WIRE_RES39K_0,
        WIRE_RES1K_0,
        WIRE_RES255_0,
        WIRE_RES64_0,
        WIRE_RES1M_1,
        WIRE_RES249K_1,
        WIRE_RES62K_1,
        WIRE_RES16K_1,
        WIRE_RES39K_1,
        WIRE_RES1K_1,
        WIRE_RES255_1,
        WIRE_RES64_1,
        WIRE_1M_TO_GROUND,
        WIRE_RES1M_2,
        WIRE_RES249K_2,
        WIRE_RES62K_2,
        WIRE_RES16K_2,
        WIRE_RES39K_2,
        WIRE_RES1K_2,
        WIRE_RES255_2,
        WIRE_RES64_2,
        WIRE_ADC_IN_RELAY_2,
        WIRE_ADC_IN_RELAY_0,
        WIRE_ADC_IN_RELAY_1,
        WIRE_ADC_2_TO_1,


#ifndef BLOCK_TEST
        BLOCKS = 72,
        WIRES = 49,
#else
        BLOCKS = 1,
        WIRES = 0,
#endif


    };

    virtual void DataFromHw();
    virtual void DataToHw();

	virtual void InitBlocks();

    virtual void Draw(wxDC * pDc);
    virtual int BlockCount()
    {
        return BLOCKS;
    };
    virtual int WireCount()
    {
        return WIRES;
    };
    virtual void CreateBlocks();


    void SetAdcRelayState(CSCRelay * pRelay, bool bState);
    void SetCalRelayState(CSCRelay * pRelay, bool bState, bool bBoth);
    void SetParallelRelayState(CSCParallelRelay * pParRelay, bool bState);
    
    void SetBPCalBusRelayState(CSCParallelRelay * pParRelay, bool bState);

    bool SetDacVal(CSCCentralDac * pDac, unsigned int uiVal);

// wxString GetDacVal();

    bool SetAdcVal(CSCCentralADC * pADC);

    void ShowDataByRadix();
    wxString DataByRadixToStr(unsigned int uiData);

	int GetCardNum() { return m_iCardNum; }

    double IntToFloat(unsigned int uiVal);

	unsigned int FloatToInt(double dVal);


  public:
    static const double sm_dMinValue;
    static const double sm_dMaxValue;
    static const double sm_dValueRange;


  private:
    CSCDpin96CntrRes * m_pCentral;
	int m_iCardNum;
    double m_AdcResl;
};

#endif // !defined(AFX_DPIN96CNTRRESDOC_H__865F6361_BBDD_46B5_9363_3A0887A41598__INCLUDED_)
