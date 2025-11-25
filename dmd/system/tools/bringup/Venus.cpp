// Venus.cpp: implementation of the CSCVenus class.
//
//////////////////////////////////////////////////////////////////////

#include "Venus.h"
#include "Instrument.h"
#include "string.h"
#include "InteractDoc.h"

#ifndef EMULATOR
#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
#include <string>
#endif

using namespace std;

//#define INTERACTIVE_SV_SWITCH

//===============================================================================
//              CSCVenus 
//===============================================================================
CSCDpin96PinElectronics::ECpuRegister CSCVenus::sm_uiCpuRegCrossRef[] = {
	CSCDpin96PinElectronics::CR_EN_EXT_FORCE,
    CSCDpin96PinElectronics::CR_EN_EXT_SENSE,
    CSCDpin96PinElectronics::CR_CPU_SV, 
	CSCDpin96PinElectronics::CR_SEL_RT_SV
};
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCVenus::CSCVenus(CSCInstDpin96 * pInstDpin96, int iPin, CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc):
CSCDpin96Pate(pInstDpin96, iPin, pPE, pDoc)
{

}

CSCVenus::~CSCVenus()
{

}

void
CSCVenus::FromHW(unsigned int (&uiDacArr)[VENUS_DACS],
                 bool(&bCpuRegArr)[VENUS_CPU_REGISTERS])
{
#if !defined(EMULATOR)

    DMD_TRY 

    int i;

    for (i = 0; i < CSCDpin96PinElectronics::LG_Groups; i++) 
	{
		m_pPE->ReadDacLvlGrpRangeIndex(m_pDoc, i);
	}

    for (i = 0; i < VENUS_DACS; i++) 
	{
		uiDacArr[i] = m_pPE->ReadDacIntValue(m_pDoc, i);
    }

    for (i = 0; i < VENUS_CPU_REGISTERS; i++) {
        bCpuRegArr[i] = m_pPE->ReadCpuRegister(m_pDoc, sm_uiCpuRegCrossRef[i]);
    }

    DMD_CATCH
#endif
}

void
CSCVenus::ToHW(unsigned int (&uiDacArr)[VENUS_DACS],
               bool(&bCpuRegArr)[VENUS_CPU_REGISTERS])
{
#ifndef EMULATOR

    DMD_TRY 
	
	int i;

    for (i = 0; i < VENUS_DACS; i++) {
		m_pPE->FlashDacLvl(i);
    }

#ifdef INTERACTIVE_SV_SWITCH
    for (i = 0; i < VENUS_CPU_REGISTERS - 1; i++)
#else
    for (i = 0; i < VENUS_CPU_REGISTERS - 2; i++)
#endif
    {
        m_pPE->FlashCpuReg(sm_uiCpuRegCrossRef[i]);
    }

    DMD_CATCH
#endif
}

