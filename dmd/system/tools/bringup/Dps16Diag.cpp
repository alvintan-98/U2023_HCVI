// Dps16Diag.cpp: implementation of the CSCDps16Diag class.
//
//////////////////////////////////////////////////////////////////////

#include "Dps16Diag.h"
#include "InstDps16.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCDps16Diag::CSCDps16Diag(CSCInstDps16 *pInstDps16, int iChan):
	m_pInstDps16(pInstDps16)
{
	m_iChannels.push_back(iChan);
#if !defined(EMULATOR)
	const std::string configuration;

	m_pCDpsDiagSetGet = new CSC::Diag::Dps16::CSCDpsDiagSetGet(configuration, pInstDps16->getSlot());
#endif //EMULATOR
}

CSCDps16Diag::~CSCDps16Diag()
{

}


double CSCDps16Diag::GetDacValue(ECircuitId eDac)
{
	double dDac = 0;

#if !defined(EMULATOR)

	std::vector<double>  dDacValues;

	switch(eDac) {
	case CI_FV_DAC:
		m_pCDpsDiagSetGet->getDpsVoltage(m_iChannels, dDacValues);
		break;
	case CI_ILimit_DAC:
		m_pCDpsDiagSetGet->getDpsClamps(m_iChannels, dDacValues);
		break;
	default:
		assert(false);
		break;
	}

	dDac = dDacValues.front();

#endif //EMULATOR

	return dDac;
}

void CSCDps16Diag::SetDacValue(ECircuitId eDac, double dValue)
{
#if !defined(EMULATOR)
	switch(eDac) {
	case CI_FV_DAC:
		m_pCDpsDiagSetGet->setVForce(m_iChannels, dValue);
		break;
	case CI_ILimit_DAC:
		m_pCDpsDiagSetGet->setIClamp(m_iChannels, dValue);
		break;
	default:
		assert(0);
		break;
	}

#endif //EMULATOR
}

CSCDps16Diag::ECircuitId CSCDps16Diag::GetIRange()
{
#if defined(EMULATOR)

	return CI_IRange_2A;

#else
	
	std::vector<double> dIRanges;

	//m_pCDpsDiagSetGet->setIRange(m_iChannels, DPS16_IRANGE_200MA);
	m_pCDpsDiagSetGet->getIrange( m_iChannels, dIRanges );
	
	double dIR = dIRanges.front();

	if (dIR == DPS16_IRANGE_2A)
		return  CI_IRange_2A;

	if (dIR == DPS16_IRANGE_200MA)
		return  CI_IRange_200mA;

	if (dIR == DPS16_IRANGE_2MA)
		return  CI_IRange_2mA;

	if (dIR == DPS16_IRANGE_200UA)
		return  CI_IRange_200uA;


	assert(0);
	return CI_IRange_2A;

#endif //EMULATOR
}

void CSCDps16Diag::SetIRange(ECircuitId eId)
{
	assert(eId >= CI_IRange_2A && eId <= CI_IRange_200uA);
	
#if !defined(EMULATOR)
	m_pCDpsDiagSetGet->setIRange ( m_iChannels, (dps16::IRangeHexCode) (eId - CI_IRange_2A));
#endif //EMULATOR

}

void CSCDps16Diag::FromHW(double &dFvDac, double &dILimit, ECircuitId &eCircuitId)
{
	dFvDac = GetDacValue(CI_FV_DAC);
	dILimit = GetDacValue(CI_ILimit_DAC);
	eCircuitId = GetIRange();
}

void CSCDps16Diag::ToHW(double dFvDac, double dILimit, ECircuitId eCircuitId)
{
	SetDacValue(CI_FV_DAC, dFvDac);
	SetDacValue(CI_ILimit_DAC, dILimit);
	SetIRange(eCircuitId);
}

