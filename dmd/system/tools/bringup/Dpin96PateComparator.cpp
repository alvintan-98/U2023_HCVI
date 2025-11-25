// Dpin96PateComparator.cpp: implementation of the CSCDpin96PateComparator class.
//
//////////////////////////////////////////////////////////////////////

#include "Dpin96PateComparator.h"
#include "Instrument.h"
#include "string.h"

#ifndef EMULATOR
#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
#endif

using namespace std;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
unsigned int
    CSCDpin96PateComparator::sm_uiBusMaxValue[CSCDpin96PateComparator::
                                              COPM_CPU_BUSES] = {
    0xf,                        // CB_CA_FD
    0x1f,                       // CB_CA_CD
    0x1f,                       // CB_CA_FFEA
    0xf,                        // CB_CB_FD
    0x1f,                       // CB_CB_CD
    0x1f,                       // CB_CB_FFEA
};

CSCDpin96PinElectronics::ECpuRegister CSCDpin96PateComparator::sm_uiCpuRegCrossRef[] = {
	CSCDpin96PinElectronics::CR_Sel_MU_A,
	CSCDpin96PinElectronics::CR_Sel_MU_B,
	CSCDpin96PinElectronics::CR_Sel_Ch_Mux,
	CSCDpin96PinElectronics::CR_Sel_CPU_C,
	CSCDpin96PinElectronics::CR_CPU_CA,
	CSCDpin96PinElectronics::CR_CPU_CB,
	CSCDpin96PinElectronics::CR_Sel_C_BP,
	CSCDpin96PinElectronics::CR_Sel_CA_FD,
	CSCDpin96PinElectronics::CR_Sel_CA_CD,
	CSCDpin96PinElectronics::CR_Sel_CA_FFEA,
	CSCDpin96PinElectronics::CR_Sel_CB_FD,
	CSCDpin96PinElectronics::CR_Sel_CB_CD,
	CSCDpin96PinElectronics::CR_Sel_CB_FFEA,
	CSCDpin96PinElectronics::CR_Ring_En,
	CSCDpin96PinElectronics::CR_Sel_C_Diag,
	CSCDpin96PinElectronics::CR_En_Sv,
	CSCDpin96PinElectronics::CR_Edge_Par,
	CSCDpin96PinElectronics::CR_CPU_Pulse,
	CSCDpin96PinElectronics::CR_RT_CA,
	CSCDpin96PinElectronics::CR_RT_CB,
	CSCDpin96PinElectronics::CR_PPMU_CA, 
	CSCDpin96PinElectronics::CR_PPMU_CB
};

CSCDpin96PinElectronics::ECpuRegister CSCDpin96PateComparator::sm_uiCpuBusCrossRef[] = {
	CSCDpin96PinElectronics::CB_CA_FD,
	CSCDpin96PinElectronics::CB_CA_CD,
	CSCDpin96PinElectronics::CB_CA_FFEA,
	CSCDpin96PinElectronics::CB_CB_FD,
	CSCDpin96PinElectronics::CB_CB_CD, 
	CSCDpin96PinElectronics::CB_CB_FFEA
};


CSCDpin96PateComparator::CSCDpin96PateComparator(CSCInstDpin96 * pInstDpin96, int iPin, 
										 CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc):
CSCDpin96Pate(pInstDpin96, iPin, pPE, pDoc)
{

}

CSCDpin96PateComparator::~CSCDpin96PateComparator()
{

}

void
CSCDpin96PateComparator::FromHW(unsigned int (&uiDacArr)[COPM_DACS],
                                bool(&bCpuRegArr)[COPM_CPU_REGISTERS],
                                unsigned int (&uiCpuBuses)[COPM_CPU_BUSES])
{
#if !defined(EMULATOR)
    DMD_TRY 

	m_pPE->ReadDacLvlGrpRangeIndex(m_pDoc, CSCDpin96PinElectronics::LG_Comp);
	m_pPE->ReadDacLvlGrpRangeIndex(m_pDoc, CSCDpin96PinElectronics::LG_PPMU);

	int i;

    for (i = CSCDpin96PinElectronics::DAC_CVA; i <= CSCDpin96PinElectronics::DAC_CVB_PPMU; i++) {
		uiDacArr[i - CSCDpin96PinElectronics::DAC_CVA] = m_pPE->ReadDacIntValue(m_pDoc, i);
    }
	
    CSCDpin96PinElectronics::ECpuRegister eCpuReg;

    for (i = 0; i < COPM_CPU_REGISTERS; i++) {
        eCpuReg = sm_uiCpuRegCrossRef[i];

        if (eCpuReg == CSCDpin96PinElectronics::CR_CPU_Pulse)
            continue;

        bCpuRegArr[i] = m_pPE->ReadCpuRegister(m_pDoc, eCpuReg);
    }

    for (i = 0; i < COPM_CPU_BUSES; i++)
        uiCpuBuses[i] = m_pPE->ReadCpuRegister(m_pDoc, sm_uiCpuBusCrossRef[i]);

    DMD_CATCH
#endif //!defined(EMULATOR)
}

void
CSCDpin96PateComparator::ToHW(unsigned int (&uiDacArr)[COPM_DACS],
                              bool(&bCpuRegArr)[COPM_CPU_REGISTERS],
                              unsigned int (&uiCpuBuses)[COPM_CPU_BUSES])
{
#if !defined(EMULATOR)
    DMD_TRY 
	
	int i;

    for (i = CSCDpin96PinElectronics::DAC_CVA; i <= CSCDpin96PinElectronics::DAC_CVB_PPMU; i++) {
		m_pPE->FlashDacLvl(i);
    }

    CSCDpin96PinElectronics::ECpuRegister eCpuReg;

    for (i = 0; i < COPM_CPU_REGISTERS; i++) {
        eCpuReg = sm_uiCpuRegCrossRef[i];

        if ((eCpuReg >= CSCDpin96PinElectronics::CR_RT_CA &&
             eCpuReg <= CSCDpin96PinElectronics::CR_PPMU_CB))
            continue;

        m_pPE->FlashCpuReg(eCpuReg);
    }

    for (i = 0; i < COPM_CPU_BUSES; i++) {
        m_pPE->FlashCpuReg(sm_uiCpuBusCrossRef[(CSCDpin96PinElectronics::ECpuRegister) i]);
    }

    DMD_CATCH
#endif //!defined(EMULATOR)
}
unsigned int
CSCDpin96PateComparator::GetBusMaxValue(CSCDpin96PinElectronics::ECpuRegister eBus)
{
    int i;

    for (i = 0; i < COPM_CPU_BUSES && sm_uiCpuBusCrossRef[i] != eBus; i++);
    return sm_uiBusMaxValue[i];
};
