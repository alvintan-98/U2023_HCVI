// PateDriverDoc.h: interface for the CSCPateDriverDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PATEDRIVERDOC_H__DD100364_CC95_4DD2_B20C_82B7798B529C__INCLUDED_)
#define AFX_PATEDRIVERDOC_H__DD100364_CC95_4DD2_B20C_82B7798B529C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "VenusDoc.h"
#include "Dpin96PateDriver.h"

class CSCPateDriverDoc:public CSCPateDoc
{
    DECLARE_DYNAMIC_CLASS(CSCPateDriverDoc)

  public:
    CSCPateDriverDoc();
    CSCPateDriverDoc(CSCInstDpin96 * pInstDpin96, int iPin);
      virtual ~ CSCPateDriverDoc();

    enum EPateDriverElements
    {
        //Blocks
        COMP_Z_1,
        COMP_Z_2,

        MUX_SEL_D,
        MUX_HOLD_D,
        MUX_D_DIAG,
        MUX_SEL_D_FFEA,
        MUX_SEL_D_CFEA,
        MUX_SEL_D_FD,
        MUX_SEL_D_CD,
        MUX_SEL_EN_OR,
        MUX_SEL_D_OR,
        MUX_SEL_D_BP,
        MUX_SEL_RT_D,
        MUX_SEL_RT_EN,
        MUX_SEL_EN_BP,
        MUX_SEL_RT_SV,
        MUX_SEL_SV_EN,
        MUX_D_XOR,
        MUX_SEL_EN_CD,
        MUX_SEL_EN_FD,
        MUX_SEL_EN_CFEA,
        MUX_SEL_EN_FFEA,
        MUX_EN_DIAG,
        MUX_HOLD_EN,
        MUX_SEL_EN,
        MUX_HOLD_SV,

        PORT_DATA,
        PORT_DATA_,
        PORT_DVH,
        PORT_DVL,
        PORT_DOUT,
        PORT_VTT,
        PORT_EN,
        PORT_EN_,
        PORT_SV,

        REG_SEL_D_BP,
        REG_SEL_EN_BP,
        REG_SEL_D,
        REG_SEL_EN,
        REG_SEL_D_OR,
        REG_SEL_SV_EN,
        REG_FAST_HIZ_EN,
        REG_HIZ_OVRD,
        REG_SEL_EN_OR,
        REG_D_XOR,
        REG_CPU_XOR,
        REG_SEL_RT_D,
        REG_SEL_RT_EN,
        REG_SEL_RT_SV,
        REG_DR_MODE,
        REG_HOLD_D,
        REG_HOLD_EN,
        REG_HOLD_SV,
        REG_SEL_D_FD,
        REG_SEL_D_CD,
        REG_SEL_D_FFEA,
        REG_SEL_D_CFEA,
        REG_SEL_EN_FD,
        REG_SEL_EN_CD,
        REG_SEL_EN_FFEA,
        REG_SEL_EN_CFEA,
        REG_EN_DIAG,
        REG_D_DIAG,
        REG_EN_EXT_SENSE,
        REG_CPU_D,
        REG_CPU_EN,
        REG_CPU_SV,

        TEXT_RT_D,
        TEXT_DATA,
        TEXT_EN,
        TEXT_RT_EN,
        TEXT_FAST_HIZ,
        TEXT_RT_SV,
        TEXT_RT_SV_EN,
        TEXT_D,
        TEXT_E,

        EXT_SIGNAL_RING,
        EXT_SIGNAL_SV,
        EXT_SIGNAL_RING_TRIG,

        DELAY_T_D_FFEA,
        DELAY_T_D_CFEA,
        DELAY_T_D_FD,
        DELAY_T_D_CD,
        DELAY_T_EN_CD,
        DELAY_T_EN_FD,
        DELAY_T_EN_CFEA,
        DELAY_T_EN_FFEA,

        BUS_DZ,
        BUS_EZ,
        BUS_D_FD,
        BUS_D_CD,
        BUS_D_FFEA,
        BUS_D_CFEA,
        BUS_EN_FD,
        BUS_EN_CD,
        BUS_EN_FFEA,
        BUS_EN_CFEA,

        ON_CHIP_TERM_1,
        ON_CHIP_TERM_2,

        OR_1,
        OR_2,

        XOR_1,

        DRIVERD_1,

        DAC_DVH_DRV,
        DAC_DVL_DRV,
        DAC_VTT_DRV,

        INVERSED_AND_1,

        AND1INV1I_HIZ_OVRD,

        AMPF_SV,
        AMPF_RING_TRIG,

        INVERTER_RT_SV_EN,

        //Intersect
        INTERSECT_START = INVERTER_RT_SV_EN,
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
        INTERSECT_18,
        INTERSECT_19,
        INTERSECT_20,
        INTERSECT_21,
        INTERSECT_22,
        INTERSECT_23,
        INTERSECT_24,
        INTERSECT_25,
        INTERSECT_26,
        INTERSECT_27,
        INTERSECT_28,
        INTERSECT_29,

#ifndef BLOCK_TEST
        BLOCKS,
#else
        BLOCKS = 0,
#endif

        //Wires
        WIRE_FROM_ON_CHIP_TERM_1_TO_INTERSECT_0 = 0,
        WIRE_FROM_ON_CHIP_TERM_1_TO_INTERSECT_1,
        WIRE_FROM_COMP_Z_1_TO_PORT_DATA,
        WIRE_FROM_COMP_Z_1_TO_PORT_DATA_,
        //WIRE_FROM_REG_DZ_TO_ON_CHIP_TERM_1,
        WIRE_FROM_COMP_Z_1_TO_MUX_SEL_D,
        WIRE_FROM_INTERSECT_2_TO_END,
        WIRE_FROM_MUX_SEL_D_TO_END,
        WIRE_FROM_MUX_SEL_D_TO_REG_SEL_D,
        WIRE_FROM_MUX_SEL_D_TO_MUX_HOLD_D,
        WIRE_FROM_MUX_HOLD_D_TO_REG_HOLD_D,
        WIRE_FROM_MUX_D_DIAG_TO_MUX_HOLD_D,
        WIRE_FROM_MUX_HOLD_D_TO_INTERSECTION_3,
        WIRE_FROM_MUX_D_DIAG_TO_REG_D_DIAG,
        WIRE_FROM_MUX_D_DIAG_TO_TEXT_RING,
//         WIRE_TEXT_RING,
        WIRE_FROM_MUX_D_DIAG_TO_MUX_SEL_D_FFEA,
        WIRE_FROM_MUX_SEL_D_FFEA_TO_DELAY_T_D_FFEA,
        WIRE_FROM_INTERSECT_5_TO_DELAY_T_D_FFEA,
        WIRE_FROM_MUX_SEL_D_FFEA_TO_REG_SEL_D_FFEA,
        WIRE_FROM_MUX_SEL_D_FFEA_TO_DELAY_T_D_CFEA,
        WIRE_FROM_INTERSECT_6_TO_MUX_SEL_D_CFEA,
        WIRE_FROM_MUX_SEL_D_FFEA_TO_MUX_SEL_D_CFEA,
        WIRE_FROM_MUX_SEL_D_CFEA_TO_REG_SEL_D_CFEA,
        WIRE_FROM_MUX_SEL_D_CFEA_TO_DELAY_T_D_DF,
        WIRE_FROM_INTERSECT_7_TO_MUX_SEL_D_DF,
        WIRE_FROM_MUX_SEL_D_CFEA_TO_MUX_SEL_D_DF,
        WIRE_FROM_MUX_SEL_D_DF_TO_REG_SEL_D_DF,
        WIRE_FROM_MUX_SEL_D_FD_TO_DELAY_T_D_CD,
        WIRE_FROM_INTERSECT_8_TO_MUX_SEL_D_CD,
        WIRE_FROM_MUX_SEL_D_FD_TO_MUX_SEL_D_CD,
        WIRE_FROM_MUX_SEL_D_CD_TO_REG_SEL_D_CD,
        WIRE_FROM_MUX_SEL_D_CD_TO_OR_1,
        WIRE_FROM_MUX_SEL_EN_OR_TO_INTERSECT_9,
        WIRE_FROM_OR_1_TO_SEL_EN_OR,
        WIRE_FROM_MUX_SEL_EN_OR_TO_REG_SEL_EN_OR,
        WIRE_FROM_INTERSECT_11_TO_OR_2,
        WIRE_FROM_OR_2_TO_MUX_SEL_D_OR,
        WIRE_FROM_INTERSECT_10_TO_END,
        WIRE_FROM_MUX_SEL_EN_OR_TO_MUX_SEL_D_OR,
        WIRE_FROM_MUX_SEL_D_OR_TO_REG_SEL_D_OR,
        WIRE_FROM_MUX_SEL_D_OR_TO_XOR_1,
        WIRE_FROM_XOR1_TO_MUX_SEL_D_BP,
        WIRE_FROM_REG_SEL_D_BP_TO_MUX_SEL_D_BP,
        WIRE_FROM_MUX_SEL_D_BP_TO_INTERSECT_12,
        WIRE_FROM_MUX_SEL_D_BP_TO_MUX_SEL_RT_D,
        WIRE_FROM_MUX_SEL_RT_D_TO_REG_SEL_RT_D,
        WIRE_FROM_MUX_SEL_RT_D_TO_REG_CPU_D,
        WIRE_FROM_MUX_SEL_RT_D_TO_DRIVERD_1,
        WIRE_FROM_INTERSECT_12_TO_DRIVERD_1,
        WIRE_FROM_DAC_DVL_TO_INTERSECT_12,
        WIRE_FROM_DRIVERD_1_TO_INTERSECT_13,
        WIRE_FROM_DAC_DVH_TO_PORT_DVH,
        WIRE_FROM_DAC_DVL_TO_PORT_DVL,
        WIRE_FROM_DRIVERD_1_TO_PORT_DOUT,
        WIRE_FROM_DRIVERD_1_TO_REG_DR_MODE,
        WIRE_FROM_DRIVERD_1_TO_INTERSECT_14,
        WIRE_FROM_DAC_VTT_TO_PORT_VTT,
        WIRE_FROM_DRIVERD_1_TO_MUX_SEL_RT_EN,
        WIRE_FROM_MUX_SEL_RT_EN_TO_REG_CPU_EN,
        WIRE_FROM_MUX_SEL_RT_EN_TO_REG_SEL_RT_EN,
        WIRE_FROM_DRIVERD_1_TO_INVERSED_AND_1,
        WIRE_FROM_INVERSED_AND_1_TO_REG_FAST_HIZ_EN,
        WIRE_FROM_INVERSED_AND_1_TO_REG_EN_EXT_SENSE,
        WIRE_FROM_MUX_SEL_RT_SV_TO_REG_CPU_SV,
        WIRE_FROM_MUX_SEL_RT_SV_TO_REG_SEL_RT_SV,
        WIRE_FROM_MUX_SEL_RT_SV_TO_TEXT_SV,
//         WIRE_TEXT_SV_END,
        WIRE_FROM_INVERSED_AND_1_TO_AND1INV1I_HIZ_OVRD,
        WIRE_FROM_AND1INV1I_HIZ_OVER_TO_REG_HIZ_OVRD,
        WIRE_FROM_AND1INV1I_HIZ_OVRD_TO_INTERSECT_15,   //
        WIRE_FROM_MUX_SEL_RT_SV_TO_MUX_SEL_SV_EN,
        WIRE_FROM_MUX_SEL_SV_EN_TO_REG_SEL_SV_EN,
        WIRE_FROM_MUX_D_XOR_TO_INTERSECT_16,
        WIRE_FROM_OR_2_TO_END,
        WIRE_FROM_XOR_1_TO_MUX_D_XOR,
        WIRE_FROM_MUX_D_XOR_TO_REG_D_XOR,
        WIRE_FROM_MUX_D_XOR_TO_REG_CPU_XOR,
        WIRE_FROM_OR_1_TO_INTERSECT_17,
        WIRE_FROM_MUX_SEL_RT_EN_TO_MUX_SEL_EN_BP,
        WIRE_FROM__MUX_SEL_EN_BP_TO_REG_SEL_EN_BP,
        WIRE_FROM__MUX_SEL_EN_BP_TO_MUX_SEL_EN_CD,
        WIRE_FROM_MUX_SEL_EN_CD_TO_REG_SEL_EN_CD,
        WIRE_FROM_MUX_SEL_EN_CD_TO_BUS_EN_CD,
        WIRE_FROM_MUX_SEL_EN_FD_TO_DELAY_T_EN_CD,
        WIRE_FROM_MUX_SEL_EN_FD_TO_REG_SEL_EN_FD,
        WIRE_FROM_MUX_SEL_EN_CD_TO_INTERSECT_18,

        WIRE_FROM_MUX_SEL_EN_FD_TO_DELAY_T_EN_FD,
        WIRE_FROM_MUX_SEL_EN_CFEA_TO_REG_SEL_EN_CFEA,
        WIRE_FROM_MUX_SEL_EN_CFEA_TO_DELAY_T_EN_FD,
        WIRE_FROM_MUX_SEL_EN_FD_TO_INTERSECT_19,

        WIRE_FROM_MUX_SEL_EN_CFEA_TO_DELAY_T_EN_CFEA,
        WIRE_FROM_MUX_SEL_EN_FFEA_TO_REG_SEL_EN_FFEA,
        WIRE_FROM_MUX_SEL_EN_FFEA_TO_DELAY_T_EN_CFEA,
        WIRE_FROM_MUX_SEL_EN_CFEA_TO_INTERSECT_20,

        WIRE_FROM_MUX_SEL_EN_FFEA_TO_DELAY_T_EN_FFEA,
        WIRE_FROM_MUX_EN_DIAG_TO_REG_SEL_EN_DIAG,
        WIRE_FROM_MUX_EN_DIAG_TO_DELAY_T_EN_FFEA,
        WIRE_FROM_MUX_SEL_EN_FFEA_TO_INTERSECT_21,

        WIRE_FROM_INTERSECT_4_TO_MUX_EN_DIAG,
        WIRE_FROM_MUX_HOLD_EN_TO_REG_HOLD_EN,
        WIRE_FROM_MUX_EN_DIAG_TO_MUX_HOLD_EN,
        WIRE_FROM_MUX_HOLD_EN_TO_INTERSECTION_22,
        WIRE_FROM_MUX_SEL_EN_TO_REG_SEL_EN,
        //WIRE_FROM_REG_EZ_TO_ON_CHIP_TERM_2,
        WIRE_FROM_MUX_HOLD_EN_TO_MUX_SEL_EN,
        WIRE_FROM_MUX_SEL_EN_TO_END,
        WIRE_FROM_MUX_SEL_EN_TO_COMP_Z_2,
        WIRE_FROM_INTERSECT_22_TO_END,
        WIRE1_FROME_COMP_Z_2_TO_PORT_EN,
        WIRE1_FROME_COMP_Z_2_TO_PORT_EN_,
        WIRE_FROM_ON_CHIP_TERM_2_TO_INTERSECT_24,
        WIRE_FROM_ON_CHIP_TERM_2__TO_INTERSECT_25,
        WIRE_FROM_MUX_SEL_SV_EN_TO_MUX_HOLD_SV,
        WIRE_FROM_MUX_HOLD_SV_TO_INTERSECT_26,
        WIRE_FROM_MUX_HOLD_SV_TO_REG_HOLD_SV,
        WIRE_FROM_PORT_SV_TO_AMPF_SV,
        WIRE_FROM_MUX_HOLD_SV_TO_AMPF_SV,
        WIRE_FROM_INTERSECT_27_TO_AMPF_RING_TRIG,
        WIRE_FROM_AMPF_RING_TRIG_TO_TEXT_RING_TRIG,
//         WIRE_TEXT_RING_TRIG,
        WIRE_FROM_INVERTER_RT_SV_EN_TO_INTERSECT_28,
        WIRE_FROM_INVERTER_RT_SV_EN_TO_MUX_SEL_SV_EN,
        WIRE_FROM_MUX_SEL_EN_BP_TO_INTERSECT_29,

        //BUS Wires Pen Width = 3, color - blue
        BUS_WIRES_START = WIRE_FROM_MUX_SEL_EN_BP_TO_INTERSECT_29,
        BUS_WIRE_0,
        BUS_WIRE_1,
        BUS_WIRE_2,
        BUS_WIRE_3,
        BUS_WIRE_4,
        BUS_WIRE_5,
        BUS_WIRE_6,
        BUS_WIRE_7,

#ifndef BLOCK_TEST
        WIRES,
#else
        WIRES = 0
#endif
    };

    virtual void SetCpuRegBlkState(CSCCpuReg * pCR, bool bState);

    virtual void DataFromHw();
    virtual void DataToHw();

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
    CSCBlock *GetArrayBlock(CSCPateDriverDoc::EPateDriverElements elementId)
    {
        return m_parrBlock[elementId];
    };

    virtual int FirstDacBlkIndex()
    {
        return DAC_DVH_DRV;
    };
    virtual int LastDacBlkIndex()
    {
        return DAC_VTT_DRV;
    };

    virtual int FirstBusBlkIndex()
    {
        return BUS_DZ;
    };

	virtual int LastBusBlkIndex()
    {
        return BUS_EN_CFEA;
    };

	virtual int FirstRegBlkIndex()
    {
        return REG_SEL_D_BP;
    };

	virtual int LastRegBlkIndex()
    {
        return REG_CPU_SV;
    };
};

#endif // !defined(AFX_PATEDRIVERDOC_H__DD100364_CC95_4DD2_B20C_82B7798B529C__INCLUDED_)
