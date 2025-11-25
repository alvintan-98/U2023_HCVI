// PateComparatorDoc.h: interface for the CSCPateComparatorDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PATECOMPARATORDOC_H__509280DC_31AA_45A5_B1A6_4A99EECBFE83__INCLUDED_)
#define AFX_PATECOMPARATORDOC_H__509280DC_31AA_45A5_B1A6_4A99EECBFE83__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "VenusDoc.h"
#include "Dpin96PateComparator.h"

class CSCPateComparatorDoc:public CSCPateDoc
{
    DECLARE_DYNAMIC_CLASS(CSCPateComparatorDoc)

  public:
    CSCPateComparatorDoc();
    CSCPateComparatorDoc(CSCInstDpin96 * pInstDpin96, int iPin);
      virtual ~ CSCPateComparatorDoc();

    enum EPateComparatorElements
    {
        //Blocks with pen width 1
        PORT_COMP_B,
        PORT_COMP_B_,
        PORT_DOUT,
        PORT_COMP_A_,
        PORT_COMP_A,

        DIFF_OUTPUT_B,
        DIFF_OUTPUT_A,

        MUX_SEL_C_BP_0,
        MUX_SEL_CB_FD,
        MUX_SEL_CB_CD,
        MUX_SEL_CB_FFEA,
        MUX_SEL_CH_MUX_0,
        MUX_SEL_MU_B,
        MUX_CPU_CB,
        MUX_CPU_CA,
        MUX_SEL_MU_A,
        MUX_SEL_CH_MUX_1,
        MUX_SEL_CA_FFEA,
        MUX_SEL_CA_CD,
        MUX_SEL_CA_FD,
        MUX_SEL_C_BP_1,
        MUX_SEL_C_DIAG,

        REG_SEL_MU_A,
        REG_SEL_MU_B,
        REG_SEL_CH_MUX,
        REG_SEL_CPU_C,
        REG_CPU_CA,
        REG_CPU_CB,
        REG_SEL_C_BP,
        REG_SEL_CA_FD,
        REG_SEL_CA_CD,
        REG_SEL_CA_FFEA,
        REG_SEL_CB_FD,
        REG_SEL_CB_CD,
        REG_SEL_CB_FFEA,
        REG_RING_EN,
        REG_SEL_C_DIAG,
        REG_EN_SV,
        REG_EDGE_PAR,
        REG_CPU_PULSE,

        REG_RT_CA,
        REG_RT_CB,
        REG_PPMU_CA,
        REG_PPMU_CB,

        DELAY_T_CB_FD,
        DELAY_T_CB_CD,
        DELAY_T_CB_FFEA,
        DELAY_T_CA_FFEA,
        DELAY_T_CA_CD,
        DELAY_T_CA_FD,

        BUS_CA_FD,
        BUS_CA_CD,
        BUS_CA_FFEA,
        BUS_CB_FD,
        BUS_CB_CD,
        BUS_CB_FFEA,

        COMP_PPMU_CB,
        COMP_PPMU_CA,
        COMP_RT_CB,
        COMP_RT_CA,

        TEXT_PPMU_CB,
        TEXT_PPMU_CA,
        TEXT_RT_CB,
        TEXT_RT_CA,
        TEXT_CA,
        TEXT_CB,

        EXT_SIGNAL_V_MU,
        EXT_SIGNAL_RING_TRIG,
        EXT_SIGNAL_RING,

        DAC_CVA,
        DAC_CVB,
        DAC_CVA_PPMU,
        DAC_CVB_PPMU,

        AND_RING_EN,
        AND_EN_SV,

        XOR_EDGE_PAR_0,
        XOR_RING,

        ONE_SHOT_0,

        OR3IN_0,

        //Intersect with pen width 1 and color - RED
        INTERSECT_START = OR3IN_0,
        INTERSECT_0,
        INTERSECT_1,
        INTERSECT_2,
        INTERSECT_3,
        INTERSECT_4,
        INTERSECT_5,
        INTERSECT_6,
        INTERSECT_7,
        INTERSECT_8,
        INTERSECT_9,
        INTERSECT_10,
        INTERSECT_11,
        INTERSECT_12,
        INTERSECT_13,
        INTERSECT_14,
        INTERSECT_15,
        INTERSECT_16,
        INTERSECT_17,

        //Bus Intersect with pen width 3 and color - BLUE
        BUS_INTERSECT_START = INTERSECT_17,
        BUS_INTERSECT_0,
        BUS_INTERSECT_1,

        //Blocks with pen width 3
        BUS_BLOCKS_START = BUS_INTERSECT_1,
        BUS_PORT_VOH,
        BUS_PORT_VOL,

#ifndef BLOCK_TEST
        BLOCKS,
#else
        BLOCKS = 0,
#endif

        //Wires, pen width = 1, color - red
        WIRE_FROM_PORT_COMP_B_TO_DIFF_OUTPUT_B = 0,
        WIRE_FROM_PORT_COMP_B__TO_DIFF_OUTPUT_B,
        WIRE_FROM_MUX_SEL_C_BP_0_TO_DIFF_OUTPUT_B,
        WIRE_FROM_MUX_SEL_C_BP_0_TO_MUX_SEL_CB_FD,
        WIRE_FROM_MUX_SEL_CB_FD_TO_REG_SEL_CB_FD,
        WIRE_FROM_MUX_SEL_CB_FD_TO_DELAY_T_CB_FD,
        WIRE_FROM_DELAY_T_CB_FD_TO_MUX_SEL_CB_CD,
        WIRE_FROM_MUX_SEL_CB_FD_TO_INTERSECT_0,
        WIRE_FROM_MUX_SEL_CB_CD_TO_REG_SEL_CB_CD,
        WIRE_FROM_MUX_SEL_CB_CD_TO_DELAY_T_CB_CD,
        WIRE_FROM_DELAY_T_CB_CD_TO_MUX_SEL_CB_FFEA,
        WIRE_FROM_MUX_SEL_CB_CD_TO_INTERSECT_1,
        WIRE_FROM_MUX_SEL_CB_FFEA_TO_REG_SEL_CB_FFEA,
        WIRE_FROM_MUX_SEL_CB_FFEA_TO_DELAY_T_CB_FFEA,
        WIRE_FROM_DELAY_T_CB_FFEA_TO_MUX_SEL_CH_MUX_0,
        WIRE_FROM_MUX_SEL_CB_FFEA_TO_INTERSECT_2,
        WIRE_FROM_MUX_SEL_CH_MUX_0_TO_MUX_SEL_MU_B,
        WIRE_FROM_INTERSECT_3_TO_END_BY_Y,
        WIRE_FROM_MUX_SEL_CH_MUX_0_TO_END_BY_Y,
        WIRE_FROM_MUX_SEL_MU_B_TO_REG_SEL_MU_B,
        WIRE_FROM_MUX_SEL_MU_B_TO_MUX_CPU_CB,
        WIRE_FROM_MUX_CPU_CB_TO_REG_CPU_CB,
        WIRE_FROM_MUX_CPU_CB_TO_COMP_PPMU_CB,
        WIRE_FROM_COMP_PPMU_CB_TO_DAC_CVB_PPMU,
        WIRE_FROM_COMP_PPMU_CB_TO_COMP_PPMU_CA,
        WIRE_FROM_COMP_PPMU_CA_TO_DAC_CVA_PPMU,
        WIRE_FROM_COMP_PPMU_CA_TO_MUX_CPU_CA,
        WIRE_FROM_INTERSECT_4_TO_TEXT_V_MU,
//    WIRE_TEXT_V_MU_END,
        WIRE_FROM_MUX_CPU_CA_TO_REG_CPU_CA,
        WIRE_FROM_MUX_CPU_CB_TO_MUX_CPU_CA,
        WIRE_FROM_REG_SEL_CPU_C_TO_INTERSECT_5,
        WIRE_FROM_COMP_RT_CB_TO_DAC_CVB,
        WIRE_FROM_COMP_RT_CB_TO_COMP_RT_CA,
        WIRE_FROM_COMP_RT_CA_TO_DAC_CVA,
        WIRE_FROM_PORT_DOUT_TO_INTERSECT_6,
        WIRE_FROM_COMP_RT_CB_TO_MUX_SEL_C_BP_0,
        WIRE_FROM_MUX_SEL_MU_B_TO_INTERSECT_7,
        WIRE_FROM_MUX_SEL_MU_A_TO_REG_SEL_MU_A,
        WIRE_FROM_MUX_CPU_CA_TO_MUX_SEL_MU_A,
        WIRE_FROM_MUX_SEL_MU_A_TO_INTERSECT_8,
        WIRE_FROM_MUX_SEL_MU_A_TO_MUX_SEL_CH_MUX_1,
        WIRE_FROM_MUX_SEL_CH_MUX_1_TO_END_BY_Y,
        WIRE_FROM_INTERSECT_9_TO_END_BY_Y,
        WIRE_FROM_MUX_SEL_CH_MUX_0_TO_MUX_SEL_CH_MUX_1,
        WIRE_FROM_REG_SEL_CH_MUX_TO_INTERSECT_10,
        WIRE_FROM_REG_SEL_C_BP_TO_INTERSECT_11,
        WIRE_FROM_MUX_SEL_CH_MUX_1_TO_DELAY_T_CA_FFEA,
        WIRE_FROM_DELAY_T_CA_FFEA_TO_MUX_SEL_CA_FFEA,
        WIRE_FROM_REG_SEL_CA_FFEA_TO_MUX_SEL_CA_FFEA,
        WIRE_FROM_MUX_SEL_CA_FFEA_TO_INTERSECT_12,
        WIRE_FROM_MUX_SEL_CA_FFEA_TO_DELAY_T_CA_CD,
        WIRE_FROM_DELAY_T_CA_CD_TO_MUX_SEL_CA_CD,
        WIRE_FROM_REG_SEL_CA_CD_TO_MUX_SEL_CA_CD,
        WIRE_FROM_MUX_SEL_CA_CD_TO_INTERSECT_13,
        WIRE_FROM_MUX_SEL_CA_CD_TO_DELAY_T_CA_FD,
        WIRE_FROM_DELAY_T_CA_FD_TO_MUX_SEL_CA_FD,
        WIRE_FROM_REG_SEL_CA_FD_TO_MUX_SEL_CA_FD,
        WIRE_FROM_MUX_SEL_CA_FD_TO_INTERSECT_14,
        WIRE_FROM_MUX_SEL_CA_FD_TO_MUX_SEL_C_BP_1,
        WIRE_FROM_COMP_RT_CA_TO_MUX_SEL_C_BP_1,
        WIRE_FROM_MUX_SEL_C_BP_0_TO_MUX_SEL_C_BP_1,
        WIRE_FROM_MUX_SEL_C_BP_1_TO_DIFF_OUTPUT_A,
        WIRE_FROM_PORT_COMP_A__TO_DIFF_OUTPUT_A,
        WIRE_FROM_PORT_COMP_A_TO_DIFF_OUTPUT_A,
        WIRE_FROM_INTERSECT_15_TO_MUX_SEL_C_DIAG,
        WIRE_FROM_INTERSECT_16_TO_MUX_SEL_C_DIAG,
        WIRE_FROM_REG_SEL_C_DIAG_TO_MUX_SEL_C_DIAG,
        WIRE_FROM_AND_RING_EN_TO_MUX_SEL_C_DIAG,
        WIRE_FROM_REG_RING_EN_TO_AND_RING_EN,
        WIRE_FROM_AND_RING_EN_TO_XOR_EDGE_PAR_0,
        WIRE_FROM_REG_EDGE_PAR_TO_XOR_EDGE_PAR_0,
        WIRE_FROM_XOR_EDGE_PAR_0_TO_ONE_SHOT_0,
        WIRE_FROM_OR3IN_0_TO_ONE_SHOT_0,
        WIRE_FROM_OR3IN_0_TO_REG_CPU_PULSE,
        WIRE_FROM_AND_EN_SV_TO_OR3IN_0,
        WIRE_FROM_REG_EN_SV_TO_AND_EN_SV,
        WIRE_FROM_AND_EN_SV_TO_TEXT_RING_TRIG,
//    WIRE_TEXT_RING_TRIG_END,
        WIRE_FROM_OR3IN_0_TO_XOR_RING,
        WIRE_FROM_INTERSECT_17_TO_XOR_RING,
        WIRE_FROM_XOR_RING_TO_TEXT_RING,
//    WIRE_TEXT_RING_END,

        //BUS Wires Pen Width = 3, color - blue
        BUS_WIRES_START = WIRE_FROM_XOR_RING_TO_TEXT_RING,
        BUS_WIRE_FROM_DELAY_T_CB_FD_TO_BUS_CB_FD,
        BUS_WIRE_FROM_DELAY_T_CB_CD_TO_BUS_CB_CD,
        BUS_WIRE_FROM_DELAY_T_CB_FFEA_TO_BUS_CB_FFEA,
        BUS_WIRE_FROM_DELAY_T_CA_FFEA_TO_BUS_CA_FFEA,
        BUS_WIRE_FROM_DELAY_T_CA_CD_TO_BUS_CA_CD,
        BUS_WIRE_FROM_DELAY_T_CA_FD_TO_BUS_CA_FD,
        BUS_WIRE_FROM_DIFF_OUTPUT_B_TO_DIFF_OUTPUT_A_0,
        BUS_WIRE_FROM_DIFF_OUTPUT_B_TO_DIFF_OUTPUT_A_1,
        BUS_WIRE_FROM_BUS_INTERSECT_0_TO_BUS_PORT_VOH,
        BUS_WIRE_FROM_BUS_INTERSECT_1_TO_BUS_PORT_VOL,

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
        return DAC_CVA;
    };
    virtual int LastDacBlkIndex()
    {
        return DAC_CVB_PPMU;
    };

    virtual int FirstBusBlkIndex()
    {
        return BUS_CA_FD;
    };

	virtual int LastBusBlkIndex()
    {
        return BUS_CB_FFEA;
    };

    virtual int FirstRegBlkIndex()
    {
        return REG_SEL_MU_A;
    };

	virtual int LastRegBlkIndex()
    {
        return REG_CPU_PULSE;
    };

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
    CSCBlock *GetArrayBlock(CSCPateComparatorDoc::
                            EPateComparatorElements elementId)
    {
        return m_parrBlock[elementId];
    };
};

#endif // !defined(AFX_PATECOMPARATORDOC_H__509280DC_31AA_45A5_B1A6_4A99EECBFE83__INCLUDED_)
