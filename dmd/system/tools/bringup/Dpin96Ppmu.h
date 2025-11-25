// Dpin96Ppmu.h: interface for the CSCDpin96Ppmu class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DPIN96PPMU_H__6F7D8864_C2F3_4494_86FD_75501300CB01__INCLUDED_)
#define AFX_DPIN96PPMU_H__6F7D8864_C2F3_4494_86FD_75501300CB01__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Dpin96Pate.h"

class CSCInstDpin96;

class CSCDpin96Ppmu:public CSCDpin96Pate
{
  public:
    CSCDpin96Ppmu(CSCInstDpin96 * pInstDpin96, int uiPin, CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc);
      virtual ~ CSCDpin96Ppmu();

    enum EDrvCircuits
    {
        PPMU_DACS = 4,
        PPMU_CPU_REGISTERS = 11,
        PPMU_CPU_BUSES = 1
    };

    void FromHW(unsigned int (&uiDacArr)[PPMU_DACS],
                bool(&bCpuRegArr)[PPMU_CPU_REGISTERS],
                unsigned int &uiIR);

    void ToHW(unsigned int (&uiDacArr)[PPMU_DACS],
              bool(&bCpuRegArr)[PPMU_CPU_REGISTERS],
              unsigned int uiIR);

    virtual int FirstDac()
    {
        return CSCDpin96PinElectronics::DAC_V_CL_HI;
    };

  private:
    static CSCDpin96PinElectronics::ECpuRegister sm_uiCpuRegCrossRef[];
    static CSCDpin96PinElectronics::ECpuRegister sm_uiCpuBusCrossRef[];
};

#endif // !defined(AFX_DPIN96PPMU_H__6F7D8864_C2F3_4494_86FD_75501300CB01__INCLUDED_)
