// Venus.h: interface for the CSCVenus class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_VENUS_H__19089B26_0D43_4BF7_8968_3A52A9B9D4E9__INCLUDED_)
#define AFX_VENUS_H__19089B26_0D43_4BF7_8968_3A52A9B9D4E9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Dpin96Pate.h"

class CSCInstDpin96;
class CSCDPIN96CardImp;
class BuDPIN96CardImp;

//-------------------------------------------------------------------------------
//              CSCVenus 
//-------------------------------------------------------------------------------

class CSCVenus:public CSCDpin96Pate
{
  public:
    CSCVenus(CSCInstDpin96 * pInstDpin96, int iPin, CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc);
	
	virtual ~ CSCVenus();

    enum EDrvCircuits
    {
        VENUS_DACS = 11,
        VENUS_CPU_REGISTERS = 4,
    };

    void FromHW(unsigned int (&uiDacArr)[VENUS_DACS],
                bool(&bCpuRegArr)[VENUS_CPU_REGISTERS]);

    void ToHW(unsigned int (&uiDacArr)[VENUS_DACS],
              bool(&bCpuRegArr)[VENUS_CPU_REGISTERS]);

    virtual int FirstDac()
    {
        return CSCDpin96PinElectronics::DAC_DVH;
    };

  private:
    static CSCDpin96PinElectronics::ECpuRegister sm_uiCpuRegCrossRef[];
};


#endif // !defined(AFX_VENUS_H__19089B26_0D43_4BF7_8968_3A52A9B9D4E9__INCLUDED_)
