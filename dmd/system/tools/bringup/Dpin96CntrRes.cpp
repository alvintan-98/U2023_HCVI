// Dpin96CntrRes.cpp: implementation of the CSCDpin96CntrRes class.
//
//////////////////////////////////////////////////////////////////////

#include "Dpin96CntrRes.h"
#include "InstDpin96.h"

#ifndef EMULATOR
#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDpin96CntrRes::CSCDpin96CntrRes(CSCInstDpin96 * pInstDpin96):
m_pInstDpin96(pInstDpin96)
#ifdef EMULATOR
    , m_IC_PE_GRP_SEL(0),
m_ANS_ADC_IN_RLY_CNTL(0),
m_ANS_ADC_CAL_RLY_CNTL(0),
m_BI_CAL_BUS_RLY(false), m_ANS_DAC(0), m_ANS_ADC_DAT(0)
#endif // EMULATOR
{
}

CSCDpin96CntrRes::~CSCDpin96CntrRes()
{
}

//////////////////////////////////////////////////////////////////////////

void
CSCDpin96CntrRes::setPPmuBankRelay(const bool state, EPeGroup iRelay)
{
#ifdef EMULATOR
    m_IC_PE_GRP_SEL =
        state ? (m_IC_PE_GRP_SEL | iRelay) : (m_IC_PE_GRP_SEL & ~iRelay);
#else
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->setPPmuBankRelay(state, iRelay);
    DMD_CATCH
#endif
}


unsigned int
CSCDpin96CntrRes::getPPmuBankRelays()
{
#ifdef EMULATOR
    return m_IC_PE_GRP_SEL;
#else
    csc::UINT32 state;
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->getPPmuBankRelays(state);
    DMD_CATCH
    return state;
#endif
}

void
CSCDpin96CntrRes::setPPmuBankRelays(unsigned int state)
{
#ifdef EMULATOR
    m_IC_PE_GRP_SEL = state;
#else
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->setPPmuBankRelays(state);
    DMD_CATCH
#endif
}

//////////////////////////////////////////////////////////////////////////

void
CSCDpin96CntrRes::setADCRelay(const bool state, int iRelay)
{
#ifdef EMULATOR
    m_ANS_ADC_IN_RLY_CNTL =
        state ? (m_ANS_ADC_IN_RLY_CNTL | iRelay) : (m_ANS_ADC_IN_RLY_CNTL &
                                                    ~iRelay);
#else
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->setADCRelay(state, iRelay);
    DMD_CATCH
#endif
}



void
CSCDpin96CntrRes::setADCRelays(unsigned int state)
{
#ifdef EMULATOR
    m_ANS_ADC_IN_RLY_CNTL = state;
#else
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->setADCRelays(state);
    DMD_CATCH
#endif
}

unsigned int
CSCDpin96CntrRes::getADCRelays()
{
#ifdef EMULATOR
    return m_ANS_ADC_IN_RLY_CNTL;
#else
    csc::UINT32 state;
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->getADCRelays(state);
    DMD_CATCH
    return state;
#endif
}

//////////////////////////////////////////////////////////////////////////

void
CSCDpin96CntrRes::setCalResRelays(const bool state, EAdcCalRlyRes relayForce,
                                  EAdcCalRlyRes relaySense)
{
    int whichRelays = relayForce | relaySense;

#ifdef EMULATOR
    m_ANS_ADC_CAL_RLY_CNTL =
        state ? (m_ANS_ADC_CAL_RLY_CNTL | whichRelays)
        : (m_ANS_ADC_CAL_RLY_CNTL & ~whichRelays);
#else
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->setCalResRelays(state,
                                                             whichRelays);
    DMD_CATCH
#endif
}


unsigned int
CSCDpin96CntrRes::getCalResRelays()
{
#ifdef EMULATOR
    return m_ANS_ADC_CAL_RLY_CNTL;
#else
    csc::UINT32 state;
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->getCalResRelays(state);
    DMD_CATCH
    return state;
#endif
}

void
CSCDpin96CntrRes::setCalResRelays(unsigned int state)
{
#ifdef EMULATOR
    m_ANS_ADC_CAL_RLY_CNTL = state;
#else
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->setCalResRelays(state);
    DMD_CATCH
#endif
}

//////////////////////////////////////////////////////////////////////////

void
CSCDpin96CntrRes::setBPCalBusRelay(const bool state)
{
#ifdef EMULATOR
    m_BI_CAL_BUS_RLY = state;
#else
    DMD_TRY
        m_pInstDpin96->Dpin96CardImpPtr()->setBPCalBusRelay(state);
    DMD_CATCH
#endif
}

bool
CSCDpin96CntrRes::getBPCalBusRelay()
{
#ifdef EMULATOR
    return m_BI_CAL_BUS_RLY;
#else
    bool state;

    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->getBPCalBusRelay(state);
    DMD_CATCH
    return state;
#endif
}

//////////////////////////////////////////////////////////////////////////

void
CSCDpin96CntrRes::setVRefVolt(unsigned int uiCalDac)
{
#ifdef EMULATOR
    m_ANS_DAC = uiCalDac;
#else
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->setVRefVolt((csc::UINT32) uiCalDac);
    DMD_CATCH
#endif
}

bool
CSCDpin96CntrRes::getVRefVolt(unsigned int &uiCalDac)
{
#ifdef EMULATOR
    uiCalDac = m_ANS_DAC;
#else
    DMD_TRY
        csc::UINT32 temp(0);
        m_pInstDpin96->BuDpin96CardImpPtr()->getVRefVolt(temp);
        uiCalDac=(unsigned int) temp;
    DMD_CATCH
#endif
        return true;
}

//////////////////////////////////////////////////////////////////////////

void
CSCDpin96CntrRes::startADCConversion()
{
#ifndef EMULATOR
    DMD_TRY
        m_pInstDpin96->Dpin96CardImpPtr()->startADCConversion();
    DMD_CATCH
#endif
}

bool
CSCDpin96CntrRes::getADCMeasResult(unsigned int &uiMeasResult)
{
    startADCConversion();
	usleep(10);

#ifdef EMULATOR
    uiMeasResult = 0;
#else
    csc::UINT32 measResult;
    DMD_TRY
        m_pInstDpin96->BuDpin96CardImpPtr()->getADCMeasResult(measResult);
    DMD_CATCH
    uiMeasResult = measResult & 0xFFFF;
#endif
    return true;
}

//////////////////////////////////////////////////////////////////////////

void
CSCDpin96CntrRes::FormHW(int &iIC_PE_GRP_SEL,
                         int &iANS_ADC_IN_RLY_CNTL,
                         int &iANS_ADC_CAL_RLY_CNTL,
                         bool & bBI_CAL_BUS_RLY,
                         unsigned int &uiANS_DAC, unsigned int &uiANS_ADC_DAT)
{
    iIC_PE_GRP_SEL = getPPmuBankRelays();
    iANS_ADC_CAL_RLY_CNTL = getCalResRelays();
    iANS_ADC_IN_RLY_CNTL = getADCRelays();
    bBI_CAL_BUS_RLY = getBPCalBusRelay();
    getVRefVolt(uiANS_DAC);

    startADCConversion();
    getADCMeasResult(uiANS_ADC_DAT);
}


void
CSCDpin96CntrRes::ToHW(int iIC_PE_GRP_SEL,
                       int iANS_ADC_IN_RLY_CNTL,
                       int iANS_ADC_CAL_RLY_CNTL,
                       bool bBI_CAL_BUS_RLY, int iANS_DAC)
{
    setPPmuBankRelays(iIC_PE_GRP_SEL);
    setCalResRelays(iANS_ADC_CAL_RLY_CNTL);
    setADCRelays(iANS_ADC_IN_RLY_CNTL);
    setBPCalBusRelay(bBI_CAL_BUS_RLY);
    setVRefVolt(iANS_DAC);
}
