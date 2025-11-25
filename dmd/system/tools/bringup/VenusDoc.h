// VenusDoc.h: interface for the CSCVenusDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VENUSDOC_H__F3707DBA_95DF_4197_A315_B47C20412708__INCLUDED_)
#define AFX_VENUSDOC_H__F3707DBA_95DF_4197_A315_B47C20412708__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DiagramDoc.h"
#include "Venus.h"

class CSCDpin96PinElectronics;

//-------------------------------------------------------------------------------
//              CSCPateDoc 
//-------------------------------------------------------------------------------

class CSCPateDoc:public CSCDiagramDoc
{
    DECLARE_DYNAMIC_CLASS(CSCPateDoc)

  public:
    CSCPateDoc();
    CSCPateDoc(CSCInstDpin96 * pInstDpin96, int iPin);
      virtual ~ CSCPateDoc();

    bool CompareDocParams(wxString & strViewTitle,
                          CSCInstDpin96 * pInstDpin96, int iPin);

    virtual bool SetDacLvl(CSCDac * pDac, double dVal, int iVoltageRange);

    virtual bool SetDacGroupRange(CSCDac * pDac, int iVoltageRange);

    int GetSelectedVoltageRange(int iCircuitId);

    virtual int FirstDacBlkIndex()
    {
        assert(false);
        return -1;
    };
    virtual int LastDacBlkIndex()
    {
        assert(false);
        return -1;
    };

    virtual int FirstBusBlkIndex()
    {
        return -1;
    };
    virtual int LastBusBlkIndex()
    {
        return -1;
    };

    virtual int FirstRegBlkIndex()
    {
        return -1;
    };
    virtual int LastRegBlkIndex()
    {
        return -1;
    };


    CSCDpin96Pate *GetDpin96Pate()
    {
        return m_pPate;
    }

    void SetCpuRegState(CSCCpuReg * pCR, bool bState);

    virtual void SetCpuRegBlkState(CSCCpuReg * pCR, bool bState)
    {
    };

    bool SetCpuBusVal(CSCCpuBusBlue * pBus, wxString str);

    void ShowDataByRadix();

	virtual void UpdateDacIntValue(unsigned int iPin, int eDac, unsigned int uiVal);

	virtual void UpdateDacLvlGrpRangeIndex(unsigned int iPin, int eDacLvlGrp, int iRangeIndex);

	virtual void UpdateCpuRegValue(CSCDpin96PinElectronics *pPe, int eCpuReg, unsigned int uiVal);

	CSCDpin96PinElectronics* GetPE(){return m_pPE;};
    

    void setCpuRegister(CSCDpin96PinElectronics::ECpuRegister eCpuRegister, unsigned int uiData);


  protected:
    int m_iPin;

    CSCDpin96Pate *m_pPate;
	CSCDpin96PinElectronics* m_pPE;
};


//-------------------------------------------------------------------------------
//              CSCVenusDoc 
//-------------------------------------------------------------------------------
//#define BLOCK_TEST

class CSCVenusDoc:public CSCPateDoc
{
    DECLARE_DYNAMIC_CLASS(CSCVenusDoc)

  public:
    CSCVenusDoc();
    CSCVenusDoc(CSCInstDpin96 * pInstDpin96, int iPin);
      virtual ~ CSCVenusDoc();

    enum EVenusElements
    {
        //Blocks
        PORT_DATA,
        PORT_EN,
        PORT_COMP_B,
        PORT_COMP_A,
        PORT_DOUT,
        PORT_EXT_FORCE,
        PORT_MONITOR,
        PORT_EXT_SENSE,

        DAC_DVH,
        DAC_DVL,
        DAC_VTT,
        DAC_CVA,
        DAC_CVB,
        DAC_CVA_PPMU,
        DAC_CVB_PPMU,
/////////////////
        DAC_CL_HI,
        DAC_CL_LO,
        DAC_V_FV,
        DAC_V_FI,
/////////////////

        DELAY_DATA,
        DELAY_EN,
        DELAY_COMP_B,
        DELAY_COMP_A,

        BUS_WIDTH_DATA,
        BUS_WIDTH_EN,
        BUS_WIDTH_COMP_B,
        BUS_WIDTH_COMP_A,

        DRIVER,

        MUX_COMP_B,
        MUX_COMP_A,
        MUX_MONITOR,

        COMP_CVB,
        COMP_CVA,
        COMP_CVA_PPMU,
        COMP_CVB_PPMU,

        PMU_MODULE,

        SWITCH_FORCE,
        SWITCH_SENSE,
        SWITCH_SV,

        TEXT_F_S,
        TEXT_V_MU,

        //Intersect
        INTERSECT_START = TEXT_V_MU,
        INTERSECT_DOUT,
        INTERSECT_SENSE,
        INTERSECT_CVB,
        INTERSECT_CVA,
        INTERSECT_SWITCH,
        INTERSECT_CVA_PPMU,
        INTERSECT_V_MU,
        INTERSECT_EXT_FORCE,
        INTERSECT_EXT_SENSE,

#ifndef BLOCK_TEST
        BLOCKS,
#else
        BLOCKS = 8,
#endif

        //Wires
        WIRE_FROM_PORT_DATA_TO_BUS_WIDTH_DATA = 0,
        WIRE_FROM_BUS_WIDTH_DATA_TO_DELAY_DATA,
        WIRE_FROM_DELAY_DATA_TO_DRIVER,
        WIRE_FROM_DRIVER_TO_DAC_DVL,
        WIRE_FROM_DRIVER_TO_DAC_DVH,
        WIRE_FROM_DRIVER_TO_DAC_VTT,
        WIRE_FROM_DRIVER_TO_DELAY_EN,
        WIRE_FROM_BUS_WIDTH_EN_TO_DELAY_EN,
        WIRE_FROM_BUS_WIDTH_EN_TO_PORT_EN,
        WIRE_FROM_DRIVER_TO_PORT_DOUT,
        WIRE_FROM_COMP_CVB_TO_DAC_CVB,
        WIRE_FROM_COMP_CVB_TO_INTERSECT_CVB,
        WIRE_FROM_COMP_CVB_TO_MUX_COMP_B,
        WIRE_FROM_PORT_COMP_B_TO_BUS_WIDTH_COMP_B,
        WIRE_FROM_BUS_WIDTH_COMP_B_TO_DELAY_COMP_B,
        WIRE_FROM_MUX_COMP_B_TO_DELAY_COMP_B,
        WIRE_FROM_COMP_CVA_TO_DAC_CVA,
        WIRE_FROM_COMP_CVA_TO_INTERSECT_CVA,
        WIRE_FROM_COMP_CVA_TO_MUX_COMP_A,
        WIRE_FROM_PORT_COMP_A_TO_BUS_WIDTH_COMP_A,
        WIRE_FROM_BUS_WIDTH_COMP_A_TO_DELAY_COMP_A,
        WIRE_FROM_MUX_COMP_A_TO_DELAY_COMP_A,
        WIRE_FROM_PMU_MODULE_TO_DAC_V_FI,
        WIRE_FROM_PMU_MODULE_TO_DAC_V_FV,
        WIRE_FROM_PMU_MODULE_TO_DAC_CL_HI,
        WIRE_FROM_PMU_MODULE_TO_DAC_CL_LO,
        WIRE_FROM_INTERSECT_DOUT_TO_SWITCH_SV,
        WIRE_FROM_SWITCH_SV_TO_INTERSECT_SWITCH,
        WIRE_FROM_MUX_COMP_A_TO_COMP_CVA_PPMU,
        WIRE_FROM_COMP_CVA_PPMU_TO_DAC_CVA_PPMU,
        WIRE_FROM_COMP_CVA_PPMU_TO_INTERSECT_CVA_PPMU,
        WIRE_FROM_MUX_COMP_B_TO_COMP_CVA_PPMU,
        WIRE_FROM_COMP_CVB_PPMU_TO_DAC_CVB_PPMU,
        WIRE_FROM_COMP_CVB_PPMU_TO_INTERSECT_V_MU,
        WIRE_FROM_PMU_MODULE_TO_SWITCH_FORCE,
        WIRE_FROM_INTERSECT_SENSE_TO_SWITCH_SENSE,
        WIRE_FROM_INTERSECT_FORCE_TO_PORT_EXT_FORCE,
        WIRE_FROM_PMU_MODULE_TO_MUX_MONITOR,
        WIRE_FROM_MUX_MONITOR_TO_END_BY_X,
        WIRE_FROM_SWITCH_FORCE_TO_END_BY_X,
        WIRE_FROM_SWITCH_SENSE_TO_END_BY_X,
        WIRE_FROM_INTERSECT_EXT_SENSE_TO_PORT_SENSE,
        WIRE_FROM_MUX_MONITOR_TO_PORT_MONITOR,

#ifndef BLOCK_TEST
        WIRES,
#else
        WIRES = 0
#endif
    };

    virtual int BlockCount()
    {
        return BLOCKS;
    };
    virtual int WireCount()
    {
        return WIRES;
    };

    wxString GetDacLvl(CSCDpin96PinElectronics::EDac eDac);

    void SetSwitchState(CSCSwitch * pSwitch, bool bState);

    virtual void Draw(wxDC * pDc);


    CSCVenus *GetVenus()
    {
        return (CSCVenus *) m_pPate;
    };

    virtual int FirstDacBlkIndex()
    {
        return DAC_DVH;
    };
    virtual int LastDacBlkIndex()
    {
        return DAC_V_FI;
    };

  public:
    virtual void DataFromHw();
    virtual void DataToHw();
    virtual void CreateBlocks();
};


#endif // !defined(AFX_VENUSDOC_H__F3707DBA_95DF_4197_A315_B47C20412708__INCLUDED_)
