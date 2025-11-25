// Dps16Diag.h: interface for the CSCDps16Diag class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DPS16DIAG_H__3968DE00_C21A_46C5_9C58_DF983217A278__INCLUDED_)
#define AFX_DPS16DIAG_H__3968DE00_C21A_46C5_9C58_DF983217A278__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <iostream>
#include <vector>


#if !defined(EMULATOR)

#include "CSCDpsDiagSetGet.h"

#endif //EMULATOR

class CSCInstDps16;

class CSCDps16Diag  
{
public:
	CSCDps16Diag(CSCInstDps16 *pInstDps16, int iChan);
	virtual ~CSCDps16Diag();
    
    enum ECircuitId
    {
		CI_FV_DAC,
		CI_ILimit_DAC,
		
		CI_IRange_2A,
		CI_IRange_200mA,
		CI_IRange_2mA,
		CI_IRange_200uA,

		CI_Switch_A,
		CI_Switch_B,
		CI_Switch_C
	};

	double GetDacValue(ECircuitId eDac);

	void SetDacValue(ECircuitId eDac, double dValue);

	ECircuitId GetIRange();

	void SetIRange(ECircuitId eId);

    void FromHW(double &dFvDac, double &dILimit, ECircuitId &eCircuitId);

    void ToHW(double dFvDac, double dILimit, ECircuitId eCircuitId);


protected:
    CSCInstDps16 *m_pInstDps16;
	std::vector<int> m_iChannels;

#if !defined(EMULATOR)

    CSC::Diag::Dps16::CSCDpsDiagSetGet *m_pCDpsDiagSetGet;

#endif //EMULATOR


};

#endif // !defined(AFX_DPS16DIAG_H__3968DE00_C21A_46C5_9C58_DF983217A278__INCLUDED_)
