// PateDiagAndTestDoc.h: interface for the CSCPateDiagAndTestDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PATEDIAGANDTESTDOC_H__5F89C421_7BB0_421B_B916_C5A947764E7F__INCLUDED_)
#define AFX_PATEDIAGANDTESTDOC_H__5F89C421_7BB0_421B_B916_C5A947764E7F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "VenusDoc.h"

class CSCPateDiagAndTestDoc:public CSCPateDoc
{
    DECLARE_DYNAMIC_CLASS(CSCPateDiagAndTestDoc)

  public:
    CSCPateDiagAndTestDoc();
    CSCPateDiagAndTestDoc(CSCInstDpin96 * pInstDpin96, int iPin);
      virtual ~ CSCPateDiagAndTestDoc();

    enum EPateDiagAndTestElements
    {
        //Blocks
        EXT_SIGNAL_PMU_CA,
        EXT_SIGNAL_PMU_CB,
        EXT_SIGNAL_MI,
        EXT_SIGNAL_MV,

        EXT_SIGNAL_CVA,
        EXT_SIGNAL_CVB,
        EXT_SIGNAL_CVA_PPMU,
        EXT_SIGNAL_CVB_PPMU,
        EXT_SIGNAL_V_FV,
        EXT_SIGNAL_V_FI,
        EXT_SIGNAL_VA_TJ,
        EXT_SIGNAL_VB_TJ,
        EXT_SIGNAL_V_CL_HI,
        EXT_SIGNAL_V_CL_LO,
        EXT_SIGNAL_VREF3,
        EXT_SIGNAL_VRES0,
        EXT_SIGNAL_VBIAS,
        EXT_SIGNAL_DUT_GND,
        EXT_SIGNAL_DAC_AP,
        EXT_SIGNAL_DAC_AN,

        TEXT_V_MU,
        TEXT_M,
        TEXT_TEST_AND_CAL,
        TEXT_V_SENSE,

        COMP_PMU_CA,
        COMP_PMU_CB,

        DAC_CVA_PPMU,
        DAC_CVB_PPMU,

        MUX_SEL_MU,
        MUX_SEL_MU_DIAG,
        MUX_MI_MV,
        MUX_SEL_MON,

        REG_MON_OE,
        REG_SEL_MON,
        REG_SEL_MU,
        REG_SEL_MU_DIAG,
        REG_MI_MV,

        MUX15IN,

        BUS_MU_DIAG,

        AMPLIFIER,

        SWITCH_MON_OE,

        PORT_MONITOR,

        //Intersect
        INTERSECT_START = PORT_MONITOR,
        INTERSECT_V_MU,
        INTERSECT_V_SENSE,
        INTERSECT_MUX_SEL_MON,

#ifndef BLOCK_TEST
        BLOCKS,
#else
        BLOCKS = 0,
#endif

        //Wires
        WIRE_FROM_EXT_SIGNAL_PMU_CA_TO_COMP_PMU_CA = 0,
        WIRE_FROM_COMP_PMU_CA_TO_COMP_PMU_CB,
        WIRE_FROM_COMP_PMU_CB_TO_EXT_SIGNAL_PMU_CB,
        WIRE_FROM_COMP_PMU_CA_TO_DAC_CVA_PPMU,
        WIRE_FROM_COMP_PMU_CB_TO_DAC_CVB_PPMU,
        WIRE_FROM_INTERSECT_V_MU_MUX_SEL_MU,
        WIRE_FROM_MUX_SEL_MU_TO_REG_SEL_MU,
        WIRE_FROM_MUX_SEL_MU_TO_END_BY_Y,
        WIRE_FROM_MUX_SEL_MU_TO_MUX_SEL_MU_DIAG,
        WIRE_FROM_MUX_SEL_MU_DIAG_TO_REG_SEL_MU_DIAG,
        WIRE_FROM_INTERSECT_V_SENSE_TO_END_BY_Y,
        WIRE_FROM_MUX_SEL_MU_DIAG_TO_MUX_MI_MV,
        WIRE_FROM_MUX_MI_MV_TO_REG_MI_MV,
        WIRE_FROM_MUX_MI_MV_TO_EXT_SIGNAL_MI,
        WIRE_FROM_MUX_MI_MV_TO_EXT_SIGNAL_MV,
        WIRE_FROM_MUX_SEL_MU_DIAG_TO_MUX15IN,

        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_CVA,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_CVB,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_CVA_PPMU,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_CVB_PPMU,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_V_FV,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_V_FI,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_VA_TJ,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_VB_TJ,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_V_CL_HI,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_V_CL_LO,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_VREF3,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_VRES0,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_VBIAS,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_DUT_GND,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_DAC_AP,
        WIRE_FROM_MUX15IN_TO_EXT_SIGNAL_DAC_AN,

        WIRE_FROM_INTERSECT_MUX_SEL_MON_TO_MUX_SEL_MON,
        WIRE_FROM_MUX_SEL_MON_TO_END_BY_Y,
        WIRE_FROM_MUX_SEL_MON_TO_REG_SEL_MON,
        WIRE_FROM_MUX_SEL_MON_TO_AMPLIFIER,
        WIRE_FROM_AMPLIFIER_TO_SWITCH_MON_OE,
        WIRE_FROM_SWITCH_MON_OE_TO_REG_MON_OE,
        WIRE_FROM_SWITCH_MON_OE_TO_PORT_MONITOR,

#ifndef BLOCK_TEST
        WIRES,
#else
        WIRES = 0
#endif
    };

    virtual void SetCpuRegBlkState(CSCCpuReg * pCR, bool bState);

    virtual void DataFromHw();
    virtual void DataToHw();

    virtual int FirstDacBlkIndex()
    {
        return DAC_CVA_PPMU;
    };
    virtual int LastDacBlkIndex()
    {
        return DAC_CVB_PPMU;
    };

//   virtual int FirstBusBlkIndex(){return BUS_MU_DIAG;};
//   virtual int LastBusBlkIndex(){ return BUS_MU_DIAG;};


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
    CSCBlock *GetArrayBlock(CSCPateDiagAndTestDoc::
                            EPateDiagAndTestElements elementId)
    {
        return m_parrBlock[elementId];
    };
};

#endif // !defined(AFX_PATEDIAGANDTESTDOC_H__5F89C421_7BB0_421B_B916_C5A947764E7F__INCLUDED_)
