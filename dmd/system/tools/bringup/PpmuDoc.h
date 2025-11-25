// PpmuDoc.h: interface for the CSCPpmuDoc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PPMUDOC_H__F3707DBA_95DF_4197_A315_B47C20412708__INCLUDED_)
#define AFX_PPMUDOC_H__F3707DBA_95DF_4197_A315_B47C20412708__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "VenusDoc.h"
#include "Dpin96Ppmu.h"

//-------------------------------------------------------------------------------
//              CSCPpmuDoc 
//-------------------------------------------------------------------------------
//#define BLOCK_TEST

class CSCPpmuDoc:public CSCPateDoc
{
    DECLARE_DYNAMIC_CLASS(CSCPpmuDoc)

  public:
    CSCPpmuDoc();
    CSCPpmuDoc(CSCInstDpin96 * pInstDpin96, int iPin);
      virtual ~ CSCPpmuDoc();

    enum EPpmuElements
    {
        DAC_V_CL_HI,
        DAC_V_CL_LO,
        DAC_V_FV,
        DAC_V_FI,

        MUX_SEL_EXT_DAC_0,
        MUX_SEL_EXT_DAC_1,
        MUX_FI_FV_0,
        MUX_LOOP,
        MUX_FI_FV_1,
        MUX_SV,
        MUX_SEL_MV,
        MUX_SEL_EXT_SENSE,


        REG_EN_EXT_FORCE,       //PE_PPMU_EXT_F_S    D0-D1    /  EN_EXT_F
        REG_EN_EXT_SENSE,       //PE_PPMU_EXT_F_S    D2-D3    /  EN_EXT_S
        REG_SEL_EXT_SENSE,      //PE_PPMU_EXT_F_S    D4-D5    /  SEL_EXT_SENSE
        REG_SEL_EXT_DAC,        //PE_PPMU_EXT_F_S    D6-D7    /  SEL_EXT_DAC


        REG_FI_FV,              //PE_PPMU_CFG        D0-D1    /  PE_FI_FV
        REG_LOOP,               //PE_PPMU_CFG        D4-D5    /  PE_PPMU_LOOP
        REG_SEL_MV,             //PE_PPMU_CFG        D8-D9    /  PE_PPMU_SEL_MV
        REG_V_CL_EN,            //PE_PPMU_CFG        D10-D11  /  PE_CL_EN
        REG_PPMU_EN,            //PE_PPMU_CFG        D12-D13  /  PE_PPMU_EN

        EXT_SIGNAL_SV,

/*
      EN_EXT_FORCE,  //PE_PPMU_EXT_F_S D0-D1 /  EN_EXT_F
      EN_EXT_SENSE,  //PE_PPMU_EXT_F_S D2-D3 /  EN_EXT_F
      SEL_EXT_SENSE, //PE_PPMU_EXT_F_S D4-D5 /  SEL_EXT_SENSE
      SEL_EXT_DAC,   //PE_PPMU_EXT_F_S D6-D7 /  SEL_EXT_DAC

      FI_FV,         //PE_PPMU_CFG  D0-D1 /  PE_FI_FV
      MI_MV,         //PE_PPMU_CFG  D2-D3 /  PE_MI_MV
      LOOP,          //PE_PPMU_CFG  D4-D5 /  PE_PPMU_LOOP
      SEL_MU,        //PE_PPMU_CFG  D6-D7 /  PE_PPMU_SEL_MU
      SEL_MV,        //PE_PPMU_CFG  D8-D9 /  PE_PPMU_SEL_MV
      CL_EN,         //PE_PPMU_CFG  D10-D11  /  PE_CL_EN
      PPMU_EN,       //PE_PPMU_CFG  D12-D13  /  PE_PPMU_EN

      MON_OE,        //PE_CENT_MNTR D0-D1 /  PE_MON_OE
      SEL_MON,       //PE_CENT_MNTR D2-D3 /  PE_SEL_MON
      
      SEL_MU_DIAG,   //PE_PPMU_DIAG D6-D7 /  SEL_MU_DIAG

      CPU_SV,         //PE_CPU_FORCE      D4-D5
*/

        COMP_PPMU_EN,

        TEXT_VF,
        TEXT_FEEDBACK,
        TETX_VOP_AMP,
        TEXT_V_FB,
        TEXT_MI,
        TEXT_MV,
        TEXT_PPMU_F,
        TEXT_MVF,
        TEXT_MVS,

        ISENSE,

        BUS_IR,

        SWITCH_SV,
        SWITCH_EN_EXT_FORCE,
        SWITCH_EN_EXT_SENSE,

        PORT_DOUT,
        PORT_EXT_SENSE,
        PORT_EXT_FORCE,


        CLAMPS_MODULE,

        AND_V_CL_EN,

        AMPLIFIER_MVF,

        //Intersect
        INTERSECT_START = AMPLIFIER_MVF,
        INTERSECT_SEL_EXT_DAC,
        INTERSECT_MUX_SEL_EXT_DAC_1,
        INTERSECT_MUX_LOOP,
        INTERSECT_PORT_DOUT,
        INTERSECT_MUX_SV_0,
        INTERSECT_MUX_SV_1,
        INTERSECT_EXT_SIGNAL_SV,
        INTERSECT_MUX_FI_FV_0,
        INTERSECT_MUX_FI_FV_1,
        INTERSECT_ISENSE,
        INTERSECT_SWITCH_EN_EXT_FORCE,
        INTERSECT_AMPLIFIER_MVF,
        INTERSECT_PORT_EXT_SENSE,
        INTERSECT_PORT_EXT_FORCE,
        INTERSECT_TEXT_MVF,
        INTERSECT_MUX_SEL_EXT_SENSE,

#ifndef BLOCK_TEST
        BLOCKS,
#else
        BLOCKS = 0,
#endif


        //WIRES

        WIRE_FROM_DAC_V_FI_TO_MUX_SEL_EXT_DAC_0 = 0,
        WIRE_FROM_MUX_SEL_EXT_DAC_0_TO_MUX_SEL_EXT_DAC_1,
        WIRE_FROM_MUX_SEL_EXT_DAC_1_TO_DAC_V_FV,
        WIRE_FROM_INTERSECT_SEL_EXT_DAC_TO_REG_SEL_EXT_DAC,
        WIRE_FROM_MUX_SEL_EXT_DAC_1_TO_INTERSECT_MUX_SEL_EXT_DAC_1,
        WIRE_FROM_MUX_SEL_EXT_DAC_1_TO_END_BY_Y,
        WIRE_FROM_MUX_SEL_EXT_DAC_0_TO_MUX_FI_FV_0,
        WIRE_FROM_MUX_SEL_EXT_DAC_1_TO_MUX_FI_FV_0,
        WIRE_FROM_MUX_FI_FV_0_TO_COMP_PPMU_EN,
        WIRE_FROM_COMP_PPMU_EN_TO_MUX_LOOP,
        WIRE_FROM_COMP_PPMU_EN_TO_REG_PPMU_EN,
        WIRE_FROM_MUX_LOOP_TO_REG_LOOP,
        WIRE_FROM_MUX_LOOP_TO_INTERSECT_MUX_LOOP,
        WIRE_FROM_COMP_PPMU_EN_TO_ISENSE,
        WIRE_FROM_ISENSE_TO_MUX_FI_FV_1,
        WIRE_FROM_MUX_FI_FV_1_TO_MUX_LOOP,
        WIRE_FROM_ISENSE_TO_SWITCH_SV,
        WIRE_FROM_SWITCH_SV_TO_PORT_DOUT,
        WIRE_FROM_INTERSECT_MUX_SV_0_TO_MUX_SV,
        WIRE_FROM_INTERSECT_MUX_SV_1_TO_MUX_SV,
        WIRE_FROM_EXT_SIGNAL_SV_TO_SWITCH_SV,
        WIRE_FROM_INTERSECT_EXT_SIGNAL_SV_TO_MUX_SV,
        WIRE_FROM_MUX_SV_TO_CLAMPS_MODULE,
        WIRE_FROM_CLAMPS_MODULE_TO_DAC_V_CL_LO,
        WIRE_FROM_CLAMPS_MODULE_TO_DAC_V_CL_HI,
        WIRE_FROM_CLAMPS_MODULE_TO_AND_V_CL_EN,
        WIRE_FROM_AND_V_CL_EN_TO_REG_V_CL_EN,
        WIRE_FROM_AND_V_CL_EN_TO_REG_FI_FV,
        WIRE_FROM_MUX_FI_FV_0_TO_INTERSECT_MUX_FI_FV_0,
        WIRE_FROM_MUX_FI_FV_1_TO_INTERSECT_MUX_FI_FV_1,
        WIRE_FROM_SWITCH_EN_EXT_FORCE_TO_INTERSECT_ISENSE,
        WIRE_FROM_SWITCH_EN_EXT_FORCE_TO_INTERSECT_SWITCH_EN_EXT_FORCE,
        WIRE_FROM_SWITCH_EN_EXT_FORCE_TO_REG_EN_EXT_FORCE,
        WIRE_FROM_INTERSECT_AMPLIFIER_MVF_TO_AMPLIFIER_MVF,
        WIRE_FROM_INTERSECT_PORT_DOUT_TO_SWITCH_EN_EXT_SENSE,
        WIRE_FROM_SWITCH_EN_EXT_SENSE_TO_REG_EN_EXT_SENSE,
        WIRE_FROM_INTERSECT_PORT_EXT_FORCE_TO_PORT_EXT_FORCE,
        WIRE_FROM_SWITCH_EN_EXT_SENSE_TO_END_BY_Y,
        WIRE_FROM_MUX_FI_FV_1_TO_MUX_SEL_MV,
        WIRE_FROM_MUX_SEL_MV_TO_REG_SEL_MV,
        WIRE_FROM_MUX_SEL_MV_TO_AMPLIFIER_MVF,
        WIRE_FROM_INTERSECT_TEXT_MVF_TO_END_BY_Y,
        WIRE_FROM_MUX_SEL_EXT_SENSE_TO_REG_SEL_EXT_SENSE,
        WIRE_FROM_MUX_SEL_MV_TO_MUX_SEL_EXT_SENSE,
        WIRE_FROM_MUX_SEL_EXT_SENSE_TO_END_BY_Y_0,
        WIRE_FROM_MUX_SEL_EXT_SENSE_TO_PORT_EXT_SENSE,
        WIRE_FROM_MUX_SEL_EXT_SENSE_TO_END_BY_Y_1,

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
    CSCBlock *GetArrayBlock(CSCPpmuDoc::EPpmuElements elementId)
    {
        return m_parrBlock[elementId];
    };
    CSCDpin96Ppmu *GetDpin96Ppmu()
    {
        return (CSCDpin96Ppmu *) m_pPate;
    }

    virtual int FirstDacBlkIndex()
    {
        return DAC_V_CL_HI;
    };
    virtual int LastDacBlkIndex()
    {
        return DAC_V_FI;
    };

    virtual int FirstBusBlkIndex()
    {
        return BUS_IR;
    };
    virtual int LastBusBlkIndex()
    {
        return BUS_IR;
    };
};

#endif
