// Dpin96Pate.h: interface for the CSCDpin96Pate class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DPIN96PATE_H__435EFE0A_3B91_4F4B_9921_1471DDAB46FE__INCLUDED_)
#define AFX_DPIN96PATE_H__435EFE0A_3B91_4F4B_9921_1471DDAB46FE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <vector>

#include <wx/string.h>

#ifndef EMULATOR
#include "DPIN96PlanetATE.h"
#include <iostream>
#endif

#include "BuCommon.h"
#include "wx/string.h"

#define DPIN96_PINS 96

class CSCInstDpin96;
class CSCDPIN96CardImp;
class BuDPIN96CardImp;
class CSCInteractDocBase;

//-------------------------------------------------------------------------------
//              CSCDpin96PinElectronics
//-------------------------------------------------------------------------------
class CSCDpin96PinElectronics
{
public:
	CSCDpin96PinElectronics(CSCInstDpin96 * pInstDpin96, unsigned int uiPin, CSCInteractDocBase* pDoc);
	virtual ~CSCDpin96PinElectronics();

    enum EDac
    {
        DAC_DVH,
        DAC_DVL,
        DAC_VTT,

        DAC_CVA,
        DAC_CVB,

        DAC_CVA_PPMU,
        DAC_CVB_PPMU,

        DAC_V_CL_HI,
        DAC_V_CL_LO,
        DAC_V_FV,
        DAC_V_FI,

        DACs,
        DAC_NULL
    };

    enum EDacLevelGroup
    {
        LG_Drive,
        LG_Comp,
        LG_PPMU,
        LG_FV,
        LG_FI,

        LG_Groups
    };

    enum EVoltageRange
    {
        VR0,
        VR1,
        VR2,
        VIR,
        VRs
    };


	void WriteDacIntValue(CSCInteractDocBase* pSrcDoc, int eDac, unsigned int uiDacValue);

	unsigned int ReadDacIntValue(CSCInteractDocBase* pSrcDoc, int eDac);

	void FlashDacLvl(int eDac);

	int ReadDacLvlGrpRangeIndex(CSCInteractDocBase* pSrcDoc, int eDacLvlGrp);

	void WriteDacLvlGrpRangeIndex(CSCInteractDocBase* pSrcDoc, int eDacLvlGrp, int iRangeIndex);

	void FlashVRange(int eDacLvlGrp);
    
	bool SetDacLevel(CSCInteractDocBase* pSrcDoc, int eDac, double dLvl, EVoltageRange eVoltageRange);


	int GetDacGroupVRange(int iDac){return m_iVRangeGrp[sm_DacLevelGroup[iDac]];};


	void AddDoc(CSCInteractDocBase* pDoc);
	void RemoveDoc(CSCInteractDocBase* pDoc);

	unsigned int GetPinNum(){return m_uiPin;};	

	public:
	  static bool CheckRange(double range, double dLvl);
	  static int RangeToIndex(double dRange);

	wxString
	DacValToStr(EDac eDac, unsigned int uiData, CSCBuCommon::EDataRadix radix);

	double
	convertVHexToValue(EDac eDac, unsigned int uiData);

    static const double sm_arrVoltageRange[VRs];

#if !defined(EMULATOR)
  public:

    typedef bool(BuDPIN96CardImp::*FuncIntDblDblType) (const int,
                                                       const double,
                                                       const double);
    static FuncIntDblDblType m_arrSetDacValFuncs[DACs];

    typedef bool(BuDPIN96CardImp::*FuncIntDblType) (unsigned int, double &);
    static FuncIntDblType m_arrGetDacValFuncs[DACs];

  private:
    static int sm_arrDacRegs[];
    static int sm_arrRegWeBis[][2];
#endif


private:
	void UpdateDocsDacValue(CSCInteractDocBase* pSrcDoc, int eDac);
	
	void UpdateDocsDacLvlGrpRangeIndex(CSCInteractDocBase* pSrcDoc, int eDacLvlGrp);


protected:

	public:
	  static const unsigned int sm_uiDacRawDataMax;
	  static const EDacLevelGroup sm_DacLevelGroup[DACs];
	  static const EDac sm_LevelGroupDacs[LG_Groups][3];

	private:
	  static const int sm_RangeIndex[4];

private:

	unsigned int m_uiDacValue[DACs];

	int m_iVRangeGrp[LG_Groups];

//////////////////////////////////////////////////////////////////////////
public:
    enum ECpuRegister
    {
        CB_DZ,                  // 64    PE_DRV_DIN_T      D0:D1,D2
        CB_EZ,                  // 64    PE_DRV_DIN_T      D3:D4,D5
        CR_SEL_D_BP,            // 64    PE_DRV_DIN_T      D6, D7            
        CR_SEL_EN_BP,           // 64    PE_DRV_DIN_T      D8, D9

        CR_SEL_D,               // 65    PE_DRV_CFG        D0, D3   
        CR_SEL_EN,              // 65    PE_DRV_CFG        D1, D3
        CR_SEL_D_OR,            // 65    PE_DRV_CFG        D2, D3
        CR_SEL_SV_EN,           // 65    PE_DRV_CFG        D4, D5
        CR_FAST_HIZ_EN,         // 65    PE_DRV_CFG        D6, D7
        CR_HIZ_OVRD,            // 65    PE_DRV_CFG        D8, D9
        CR_SEL_EN_OR,           // 65    PE_DRV_CFG        D10, D11
        CR_D_XOR,               // 65    PE_DRV_CFG        D13, D15
        CR_CPU_XOR,             // 65    PE_DRV_CFG        D14, D15

        CR_SEL_RT_D,            // 66    PE_DRV_CNTL       D0, D1
        CR_SEL_RT_EN,           // 66    PE_DRV_CNTL       D2, D3
        CR_SEL_RT_SV,           // 66    PE_DRV_CNTL       D4, D5 
        CR_DR_MODE,             // 66    PE_DRV_CNTL       D6, D7
        CR_HOLD_D,              // 66    PE_DRV_CNTL       D10, D11
        CR_HOLD_EN,             // 66    PE_DRV_CNTL       D12, D13
        CR_HOLD_SV,             // 66    PE_DRV_CNTL       D14, D15

        CB_D_FD,                // 67    PE_D_DSK          D0:D3,D4
        CR_SEL_D_FD,            // 67    PE_D_DSK          D6, D7
        CB_D_CD,                // 67    PE_D_DSK          D8:D12,D13
        CR_SEL_D_CD,            // 67    PE_D_DSK          D14, D15

        CB_D_FFEA,              // 68    PE_D_FEAD         D0:D3,D4
        CR_SEL_D_FFEA,          // 68    PE_D_FEAD         D6, D7
        CB_D_CFEA,              // 68    PE_D_FEAD         D8:D12,D13
        CR_SEL_D_CFEA,          // 68    PE_D_FEAD         D14, D15

        CB_EN_FD,               // 69    PE_EN_DSK         D0:D3,D4
        CR_SEL_EN_FD,           // 69    PE_EN_DSK         D6, D7
        CB_EN_CD,               // 69    PE_EN_DSK         D8:D12,D13
        CR_SEL_EN_CD,           // 69    PE_EN_DSK         D14, D15

        CB_EN_FFEA,             // 70    PE_EN_FEAD        D0:D3,D4
        CR_SEL_EN_FFEA,         // 70    PE_EN_FEAD        D6, D7
        CB_EN_CFEA,             // 70    PE_EN_FEAD        D8:D12,D13
        CR_SEL_EN_CFEA,         // 70    PE_EN_FEAD        D14, D15

        CR_Sel_MU_A,            // 80   PE_COMP_CFG       D0,D2
        CR_Sel_MU_B,            // 80   PE_COMP_CFG       D1,D2
        CR_Sel_Ch_Mux,          // 80   PE_COMP_CFG       D4,D5
        CR_Sel_CPU_C,           // 80   PE_COMP_CFG       D6,D7
        CR_CPU_CA,              // 80   PE_COMP_CFG       D8,D10
        CR_CPU_CB,              // 80   PE_COMP_CFG       D9,D10
        CR_Sel_C_BP,            // 80   PE_COMP_CFG       D11,D12

        CB_CA_FD,               // 81   PE_COMP_A_DSK     D0:D3,D4
        CR_Sel_CA_FD,           // 81   PE_COMP_A_DSK     D6,D7
        CB_CA_CD,               // 81   PE_COMP_A_DSK     D8:D12,D13
        CR_Sel_CA_CD,           // 81   PE_COMP_A_DSK     D14,D15

        CB_CA_FFEA,             // 82   PE_COMP_A_FEAD    D0:D4,D5
        CR_Sel_CA_FFEA,         // 82   PE_COMP_A_FEAD    D7,D8

        CB_CB_FD,               // 83   PE_COMP_B_DSK     D0:D3,D4
        CR_Sel_CB_FD,           // 83   PE_COMP_B_DSK     D6,D7
        CB_CB_CD,               // 83   PE_COMP_B_DSK     D8:D12,D13
        CR_Sel_CB_CD,           // 83   PE_COMP_B_DSK     D14,D15

        CB_CB_FFEA,             // 84   PE_COMP_B_FEAD    D0:D4,D5
        CR_Sel_CB_FFEA,         // 84   PE_COMP_B_FEAD    D7,D8

        CR_Ring_En,             // 85   PE_COMP_DIAG      D0,D6
        CR_Sel_C_Diag,          // 85   PE_COMP_DIAG      D1,D6
        CR_En_Sv,               // 85   PE_COMP_DIAG      D2,D6
        CR_Edge_Par,            // 85   PE_COMP_DIAG      D3,D6
        CR_EN_DIAG,             // 85   PE_COMP_DIAG      D4,D6
        CR_D_DIAG,              // 85   PE_COMP_DIAG      D5,D6
        CR_CPU_Pulse,           // 85   PE_COMP_DIAG      D7,D8
        CR_RT_CA,               // 85   PE_COMP_DIAG      D12
        CR_RT_CB,               // 85   PE_COMP_DIAG      D13
        CR_PPMU_CA,             // 85   PE_COMP_DIAG      D14
        CR_PPMU_CB,             // 85   PE_COMP_DIAG      D15

        CR_FI_FV,               // 96    PE_PPMU_CFG       D0-D1 
        CR_MI_MV,               // 96    PE_PPMU_CFG       D2-D3 
        CR_LOOP,                // 96    PE_PPMU_CFG       D4-D5 
        CR_SEL_MU,              // 96    PE_PPMU_CFG       D6-D7 
        CR_SEL_MV,              // 96    PE_PPMU_CFG       D8-D9 
        CR_CL_EN,               // 96    PE_PPMU_CFG       D10-D11  
        CR_PPMU_EN,             // 96    PE_PPMU_CFG       D12-D13  

        CB_IR,                  // 96    PE_PPMU_IR        D0:D7,D8 

        CR_EN_EXT_FORCE,        // 98    PE_PPMU_EXT_F_S   D0, D1
        CR_EN_EXT_SENSE,        // 98    PE_PPMU_EXT_F_S   D2, D3
        CR_SEL_EXT_SENSE,       // 98    PE_PPMU_EXT_F_S   D4, D5
        CR_SEL_EXT_DAC,         // 98    PE_PPMU_EXT_F_S   D6, D7

        CB_MU_DIAG,             // 99    PE_PPMU_DIAG      D0:D3,D4 
        CR_SEL_MU_DIAG,         // 99    PE_PPMU_DIAG      D6-D7 

        CR_MON_OE,              // 112   PE_CENT_MNTR      D0-D1 
        CR_SEL_MON,             // 112   PE_CENT_MNTR      D2-D3 

        CR_CPU_D,               // 113   PE_CPU_FORCE      D0, D1
        CR_CPU_EN,              // 113   PE_CPU_FORCE      D2, D3
        CR_CPU_SV,              // 113   PE_CPU_FORCE      D4, D5

        CPU_REGISTERS
    };

    virtual unsigned int ReadCpuRegister(CSCInteractDocBase* pSrcDoc, ECpuRegister eCpuRegister);

	void UpdateDocsCpuRegValue(CSCInteractDocBase* pSrcDoc, int eCpuRegister);

    virtual void WriteCpuRegister(CSCInteractDocBase* pSrcDoc, ECpuRegister eCpuRegister, unsigned int uiData);

	void FlashCpuReg(int eCpuRegister);

	unsigned int GetCpuRegValue(ECpuRegister eCpuRegister){return m_uiCpuRegValues[eCpuRegister];};
	
    unsigned int getCpuRegister(ECpuRegister eCpuRegister);

    void setCpuRegister(ECpuRegister eCpuRegister, unsigned int uiData);


#if !defined(EMULATOR)

public:
    typedef bool(CSCDPIN96PlanetATE::*FuncSetRegDataType) (csc::UINT32,
                                                           csc::UINT16);
    typedef bool(CSCDPIN96PlanetATE::*FuncGetRegDataType) (csc::UINT32,
                                                           csc::UINT16 &);

private:

	static FuncSetRegDataType m_arrSetBitStateFuncs[];
	static FuncGetRegDataType m_arrGetBitStateFuncs[];

	CSCDPIN96PlanetATE *m_pDpin96Pate;
#endif //EMULATOR

	unsigned int m_uiCpuRegValues[CPU_REGISTERS];

	static const unsigned int sm_uiBusMaxValue[];
	
//////////////////////////////////////////////////////////////////////////

private:
    CSCInstDpin96 * m_pInstDpin96;
    unsigned int m_uiPin;
    typedef std::vector<CSCInteractDocBase*> InteractDocBaseArr;
	InteractDocBaseArr m_Docs;

};

//-------------------------------------------------------------------------------
//              CSCDpin96Pins
//-------------------------------------------------------------------------------

class CSCDpin96Pins
{
public:
	CSCDpin96Pins(CSCInstDpin96 * pInstDpin96);
	~CSCDpin96Pins();

	CSCDpin96PinElectronics* GetPinElectronics(unsigned int uiPin, CSCInteractDocBase* pDoc);

protected:

private:
      CSCInstDpin96 * m_pInstDpin96;
	
	  CSCDpin96PinElectronics** m_pDpin96PEs;
	  
};

//-------------------------------------------------------------------------------
//              CSCDpin96Pate 
//-------------------------------------------------------------------------------

class CSCDpin96Pate
{
  public:
	CSCDpin96Pate(CSCInstDpin96 * pInstDpin96, int iPin);
	CSCDpin96Pate(CSCInstDpin96 * pInstDpin96, int iPin, CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc);
	virtual ~ CSCDpin96Pate();

  public:

    virtual int FirstDac();

	void ClonePateChannel(unsigned int uiDest);

  protected:
    CSCInstDpin96 * m_pInstDpin96;
    unsigned int m_uiPin;

#if !defined(EMULATOR)
  private:

    static int sm_arrDacRegs[];
    static int sm_arrRegWeBis[][2];

    CSCDPIN96PlanetATE *m_pDpin96Pate;
#endif

  protected:
	CSCDpin96PinElectronics* m_pPE;
	CSCInteractDocBase* m_pDoc;
};



#endif // !defined(AFX_DPIN96PATE_H__435EFE0A_3B91_4F4B_9921_1471DDAB46FE__INCLUDED_)
