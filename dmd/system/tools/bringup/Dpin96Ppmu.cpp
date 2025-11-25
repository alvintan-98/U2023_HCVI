// Dpin96Ppmu.cpp: implementation of the CSCDpin96Ppmu class.
//
//////////////////////////////////////////////////////////////////////

#include "Dpin96Ppmu.h"
#include "Instrument.h"
#include "string.h"

#ifndef EMULATOR
#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
#endif

using namespace std;

//#define INTERACTIVE_SV_SWITCH

CSCDpin96PinElectronics::ECpuRegister CSCDpin96Ppmu::
    sm_uiCpuRegCrossRef[PPMU_CPU_REGISTERS] = {
		CSCDpin96PinElectronics::CR_EN_EXT_FORCE,     //EN_EXT_FORCE,  //PE_PPMU_EXT_F_S D0-D1 /  EN_EXT_F
        CSCDpin96PinElectronics::CR_EN_EXT_SENSE, //EN_EXT_SENSE,  //PE_PPMU_EXT_F_S D2-D3 /  EN_EXT_F
        CSCDpin96PinElectronics::CR_SEL_EXT_SENSE,        //SEL_EXT_SENSE, //PE_PPMU_EXT_F_S D4-D5 /  SEL_EXT_SENSE
        CSCDpin96PinElectronics::CR_SEL_EXT_DAC,  //SEL_EXT_DAC,   //PE_PPMU_EXT_F_S D6-D7 /  SEL_EXT_DAC
        CSCDpin96PinElectronics::CR_FI_FV,        //FI_FV,         //PE_PPMU_CFG  D0-D1 /  PE_FI_FV
        CSCDpin96PinElectronics::CR_LOOP, //LOOP,          //PE_PPMU_CFG  D4-D5 /  PE_PPMU_LOOP
        CSCDpin96PinElectronics::CR_SEL_MV,       //SEL_MV,        //PE_PPMU_CFG  D8-D9 /  PE_PPMU_SEL_MV
        CSCDpin96PinElectronics::CR_CL_EN,        //CL_EN,         //PE_PPMU_CFG  D10-D11  /  PE_CL_EN
        CSCDpin96PinElectronics::CR_PPMU_EN,      //PPMU_EN,       //PE_PPMU_CFG  D12-D13  /  PE_PPMU_EN
        CSCDpin96PinElectronics::CR_CPU_SV,       // 113   PE_CPU_FORCE      D4, D5
        CSCDpin96PinElectronics::CR_SEL_RT_SV,    //SEL_RT_SV_CPU, //PE_DRV-CNTL     D4-D5 /  PE_SEL_RT_SV_CPU
};

CSCDpin96PinElectronics::ECpuRegister CSCDpin96Ppmu::
    sm_uiCpuBusCrossRef[PPMU_CPU_BUSES] = {
    CSCDpin96PinElectronics::CB_IR,       //PE_PPMU_IR   D0-D8
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDpin96Ppmu::CSCDpin96Ppmu(CSCInstDpin96 * pInstDpin96, int iPin, CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc):
CSCDpin96Pate(pInstDpin96, iPin, pPE, pDoc)
{
}

CSCDpin96Ppmu::~CSCDpin96Ppmu()
{

}

void
CSCDpin96Ppmu::FromHW(unsigned int (&uiDacArr)[PPMU_DACS],
                      bool(&bCpuRegArr)[PPMU_CPU_REGISTERS],
                      unsigned int &uiIR)
{
#if !defined(EMULATOR)
    DMD_TRY 

	m_pPE->ReadDacLvlGrpRangeIndex(m_pDoc, CSCDpin96PinElectronics::LG_FV);
	m_pPE->ReadDacLvlGrpRangeIndex(m_pDoc, CSCDpin96PinElectronics::LG_FI);

    int i;
	for (i = CSCDpin96PinElectronics::DAC_V_CL_HI; i <= CSCDpin96PinElectronics::DAC_V_FI; i++) {
		uiDacArr[i - CSCDpin96PinElectronics::DAC_V_CL_HI] = m_pPE->ReadDacIntValue(m_pDoc, i);
    }

    for (i = 0; i < PPMU_CPU_REGISTERS; i++)
        bCpuRegArr[i] = m_pPE->getCpuRegister(sm_uiCpuRegCrossRef[i]);

    uiIR = m_pPE->getCpuRegister(CSCDpin96PinElectronics::CB_IR);

    DMD_CATCH
#endif //!defined(EMULATOR)
}

void
CSCDpin96Ppmu::ToHW(unsigned int (&uiDacArr)[PPMU_DACS],
                    bool(&bCpuRegArr)[PPMU_CPU_REGISTERS],
                    unsigned int uiIR)
{
#if !defined(EMULATOR)
    DMD_TRY int i;


    for (i = CSCDpin96PinElectronics::DAC_V_CL_HI; i <= CSCDpin96PinElectronics::DAC_V_FI; i++) {
		m_pPE->FlashDacLvl(i);
    }

#ifdef INTERACTIVE_SV_SWITCH
    for (i = 0; i < PPMU_CPU_REGISTERS - 1; i++)
#else
    for (i = 0; i < PPMU_CPU_REGISTERS - 2; i++)
#endif
    {
        m_pPE->setCpuRegister(sm_uiCpuRegCrossRef[i], bCpuRegArr[i]);
    }

    m_pPE->setCpuRegister(CSCDpin96PinElectronics::CB_IR, uiIR);

    DMD_CATCH
#endif //!defined(EMULATOR)
}
