// Dpin96PateDriver.cpp: implementation of the CSCDpin96PateDriver class.
//
//////////////////////////////////////////////////////////////////////

#include "Dpin96PateDriver.h"
#include "Instrument.h"
#include "string.h"
#if !defined(EMULATOR)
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
    CSCDpin96PateDriver::sm_uiBusMaxValue[CSCDpin96PateDriver::
                                          DRV_CPU_BUSES] = {
    0x3,                        // CB_DZ,
    0x3,                        // CB_EZ,
    0xf,                        // CB_D_FD,
    0x1f,                       // CB_D_CD, 
    0xf,                        // CB_D_FFEA,
    0xf,                        // CB_D_CFEA,
    0xf,                        // CB_EN_FD,
    0x1f,                       // CB_EN_CD,
    0xf,                        // CB_EN_FFEA,
    0xf                         // CB_EN_CFEA,
};

CSCDpin96PinElectronics::ECpuRegister CSCDpin96PateDriver::sm_uiCpuRegCrossRef[] = {
	CSCDpin96PinElectronics::CR_SEL_D_BP,
	CSCDpin96PinElectronics::CR_SEL_EN_BP,
	CSCDpin96PinElectronics::CR_SEL_D,
	CSCDpin96PinElectronics::CR_SEL_EN,
	CSCDpin96PinElectronics::CR_SEL_D_OR,
	CSCDpin96PinElectronics::CR_SEL_SV_EN,
	CSCDpin96PinElectronics::CR_FAST_HIZ_EN,
	CSCDpin96PinElectronics::CR_HIZ_OVRD,
	CSCDpin96PinElectronics::CR_SEL_EN_OR,
	CSCDpin96PinElectronics::CR_D_XOR,
	CSCDpin96PinElectronics::CR_CPU_XOR,
	CSCDpin96PinElectronics::CR_SEL_RT_D,
	CSCDpin96PinElectronics::CR_SEL_RT_EN,
	CSCDpin96PinElectronics::CR_SEL_RT_SV,
	CSCDpin96PinElectronics::CR_DR_MODE,
	CSCDpin96PinElectronics::CR_HOLD_D,
	CSCDpin96PinElectronics::CR_HOLD_EN,
	CSCDpin96PinElectronics::CR_HOLD_SV,
	CSCDpin96PinElectronics::CR_SEL_D_FD,
	CSCDpin96PinElectronics::CR_SEL_D_CD,
	CSCDpin96PinElectronics::CR_SEL_D_FFEA,
	CSCDpin96PinElectronics::CR_SEL_D_CFEA,
	CSCDpin96PinElectronics::CR_SEL_EN_FD,
	CSCDpin96PinElectronics::CR_SEL_EN_CD,
	CSCDpin96PinElectronics::CR_SEL_EN_FFEA,
	CSCDpin96PinElectronics::CR_SEL_EN_CFEA,
	CSCDpin96PinElectronics::CR_EN_DIAG,
	CSCDpin96PinElectronics::CR_D_DIAG,
	CSCDpin96PinElectronics::CR_EN_EXT_SENSE,
	CSCDpin96PinElectronics::CR_CPU_D,
	CSCDpin96PinElectronics::CR_CPU_EN, 
	CSCDpin96PinElectronics::CR_CPU_SV
};

CSCDpin96PinElectronics::ECpuRegister CSCDpin96PateDriver::sm_uiCpuBusCrossRef[] = {
	CSCDpin96PinElectronics::CB_DZ,
	CSCDpin96PinElectronics::CB_EZ,
	CSCDpin96PinElectronics::CB_D_FD,
	CSCDpin96PinElectronics::CB_D_CD,
	CSCDpin96PinElectronics::CB_D_FFEA,
	CSCDpin96PinElectronics::CB_D_CFEA,
	CSCDpin96PinElectronics::CB_EN_FD,
	CSCDpin96PinElectronics::CB_EN_CD,
	CSCDpin96PinElectronics::CB_EN_FFEA, 
	CSCDpin96PinElectronics::CB_EN_CFEA
};

CSCDpin96PateDriver::CSCDpin96PateDriver(CSCInstDpin96 * pInstDpin96, int iPin, 
										 CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc):
CSCDpin96Pate(pInstDpin96, iPin, pPE, pDoc)
{
}

CSCDpin96PateDriver::~CSCDpin96PateDriver()
{
}

void
CSCDpin96PateDriver::FromHW(unsigned int (&uiDacArr)[DRV_DACS],
                            bool(&bCpuRegArr)[DRV_CPU_REGISTERS],
                            unsigned int (&uiCpuBuses)[DRV_CPU_BUSES])
{
#if !defined(EMULATOR)
    DMD_TRY 
	
	m_pPE->ReadDacLvlGrpRangeIndex(m_pDoc, CSCDpin96PinElectronics::LG_Drive);

	int i;
    for (i = CSCDpin96PinElectronics::DAC_DVH; i <= CSCDpin96PinElectronics::DAC_VTT; i++) {
		uiDacArr[i] = m_pPE->ReadDacIntValue(m_pDoc, i);
    }

    CSCDpin96PinElectronics::ECpuRegister eCpuReg;

    for (i = 0; i < DRV_CPU_REGISTERS; i++) {
        eCpuReg = sm_uiCpuRegCrossRef[i];

        if (eCpuReg == CSCDpin96PinElectronics::CR_HIZ_OVRD)
            continue;

        bCpuRegArr[i] = m_pPE->ReadCpuRegister(m_pDoc, eCpuReg);
    }

    for (i = 0; i < DRV_CPU_BUSES; i++)
        uiCpuBuses[i] = m_pPE->ReadCpuRegister(m_pDoc, sm_uiCpuBusCrossRef[(CSCDpin96PinElectronics::ECpuRegister) i]);

    DMD_CATCH
#endif //!defined(EMULATOR)
}

void
CSCDpin96PateDriver::ToHW(unsigned int (&uiDacArr)[DRV_DACS],
                          bool(&bCpuRegArr)[DRV_CPU_REGISTERS],
                          unsigned int (&uiCpuBuses)[DRV_CPU_BUSES])
{
#if !defined(EMULATOR)

    DMD_TRY int i;

    for (i = CSCDpin96PinElectronics::DAC_DVH; i <= CSCDpin96PinElectronics::DAC_VTT; i++) {
		m_pPE->FlashDacLvl(i);
    }

    CSCDpin96PinElectronics::ECpuRegister eCpuReg;

    for (i = 0; i < DRV_CPU_REGISTERS; i++) {
        eCpuReg = sm_uiCpuRegCrossRef[i];

        if (eCpuReg == CSCDpin96PinElectronics::CR_HIZ_OVRD)
            continue;

        m_pPE->FlashCpuReg(eCpuReg);
    }

    for (i = 0; i < DRV_CPU_BUSES; i++) {
        m_pPE->FlashCpuReg(sm_uiCpuBusCrossRef[(CSCDpin96PinElectronics::ECpuRegister) i]);
    }

    DMD_CATCH
#endif //!defined(EMULATOR)
}

unsigned int
CSCDpin96PateDriver::GetBusMaxValue(CSCDpin96PinElectronics::ECpuRegister eBus)
{
    int i;

    for (i = 0; i < DRV_CPU_BUSES && sm_uiCpuBusCrossRef[i] != eBus; i++);
    return sm_uiBusMaxValue[i];
};
