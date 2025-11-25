// Dpin96PateDaigramAndTest.h: interface for the CSCDpin96PateDaigramAndTest class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DPIN96PATEDAIGRAMANDTEST_H__B31C4942_C99B_4C9D_A34E_16A5DFA914FF__INCLUDED_)
#define AFX_DPIN96PATEDAIGRAMANDTEST_H__B31C4942_C99B_4C9D_A34E_16A5DFA914FF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Dpin96Pate.h"

class CSCDpin96PateDiagAndTest:public CSCDpin96Pate
{
  public:
  public:

    enum EDTCircuits
    {
        DT_DACS = 2,
        DT_CPU_REGISTERS = 5,
        DT_CPU_BUSES = 1
    };

      CSCDpin96PateDiagAndTest(CSCInstDpin96 * pInstDpin96, int iPin, CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc);
      virtual ~ CSCDpin96PateDiagAndTest();

    void FromHW(unsigned int (&uiDacArr)[DT_DACS],
                bool(&bCpuRegArr)[DT_CPU_REGISTERS],
                unsigned int &uiMU_Diag);

    void ToHW(unsigned int (&uiDacArr)[DT_DACS],
              bool(&bCpuRegArr)[DT_CPU_REGISTERS],
              unsigned int uiMU_Diag);


    virtual int FirstDac()
    {
        return CSCDpin96PinElectronics::DAC_CVA_PPMU;
    };

    unsigned int GetBusMaxValue(CSCDpin96PinElectronics::ECpuRegister eBus);

  protected:
    static unsigned int sm_uiBusMaxValue[];
    static CSCDpin96PinElectronics::ECpuRegister sm_uiCpuRegCrossRef[];
    static CSCDpin96PinElectronics::ECpuRegister sm_uiCpuBusCrossRef[];

};

#endif // !defined(AFX_DPIN96PATEDAIGRAMANDTEST_H__B31C4942_C99B_4C9D_A34E_16A5DFA914FF__INCLUDED_)
