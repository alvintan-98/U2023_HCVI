// Dpin96PateDaigramAndTest.cpp: implementation of the CSCDpin96PateDaigramAndTest class.
//
//////////////////////////////////////////////////////////////////////

#include "Dpin96PateDiagAndTest.h"
#include "Instrument.h"
#include "string.h"

#ifndef EMULATOR
#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
#endif

using namespace std;

CSCDpin96PinElectronics::ECpuRegister CSCDpin96PateDiagAndTest::
    sm_uiCpuRegCrossRef[CSCDpin96PateDiagAndTest::DT_CPU_REGISTERS] = {
		CSCDpin96PinElectronics::CR_MON_OE, 
		CSCDpin96PinElectronics::CR_SEL_MON,
        CSCDpin96PinElectronics::CR_SEL_MU, 
		CSCDpin96PinElectronics::CR_SEL_MU_DIAG,
        CSCDpin96PinElectronics::CR_MI_MV};

CSCDpin96PinElectronics::ECpuRegister CSCDpin96PateDiagAndTest::
    sm_uiCpuBusCrossRef[CSCDpin96PateDiagAndTest::DT_CPU_BUSES] = {
		CSCDpin96PinElectronics::CB_MU_DIAG};



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDpin96PateDiagAndTest::CSCDpin96PateDiagAndTest(CSCInstDpin96 * pInstDpin96, int iPin, 
										 CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc):
CSCDpin96Pate(pInstDpin96, iPin, pPE, pDoc)
{

}

CSCDpin96PateDiagAndTest::~CSCDpin96PateDiagAndTest()
{

}

void
CSCDpin96PateDiagAndTest::FromHW(unsigned int (&uiDacArr)[DT_DACS],
                                 bool(&bCpuRegArr)[DT_CPU_REGISTERS],
                                 unsigned int &uiMU_Diag)
{
#if !defined(EMULATOR)
    DMD_TRY 

	m_pPE->ReadDacLvlGrpRangeIndex(m_pDoc, CSCDpin96PinElectronics::LG_PPMU);

	int i;
    for (i = CSCDpin96PinElectronics::DAC_CVA_PPMU; i <= CSCDpin96PinElectronics::DAC_CVB_PPMU; i++) {
		uiDacArr[i - CSCDpin96PinElectronics::DAC_CVA_PPMU] = m_pPE->ReadDacIntValue(m_pDoc, i);
    }

    for (i = 0; i < DT_CPU_REGISTERS; i++)
        bCpuRegArr[i] = m_pPE->getCpuRegister(sm_uiCpuRegCrossRef[i]);

    uiMU_Diag = m_pPE->getCpuRegister(CSCDpin96PinElectronics::CB_MU_DIAG);

    DMD_CATCH
#endif //!defined(EMULATOR)
}

void
CSCDpin96PateDiagAndTest::ToHW(unsigned int (&uiDacArr)[DT_DACS],
                               bool(&bCpuRegArr)[DT_CPU_REGISTERS],
                               unsigned int uiMU_Diag)
{
#if !defined(EMULATOR)
    DMD_TRY int i;


    for (i = CSCDpin96PinElectronics::DAC_CVA_PPMU; i <= CSCDpin96PinElectronics::DAC_CVB_PPMU; i++) {
		m_pPE->FlashDacLvl(i);
    }

    for (i = 0; i < DT_CPU_REGISTERS; i++) {
        m_pPE->setCpuRegister(sm_uiCpuRegCrossRef[i], bCpuRegArr[i]);
    }

    m_pPE->setCpuRegister(CSCDpin96PinElectronics::CB_MU_DIAG, uiMU_Diag);

    DMD_CATCH
#endif //!defined(EMULATOR)
}
