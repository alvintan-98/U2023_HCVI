// Dpin96PateDriver.h: interface for the CSCDpin96PateDriver class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PATEDRIVER_H__018B951B_16F1_44E2_AE27_C90120E3A6F6__INCLUDED_)
#define AFX_PATEDRIVER_H__018B951B_16F1_44E2_AE27_C90120E3A6F6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Dpin96Pate.h"

class CSCDpin96PateDriver:public CSCDpin96Pate
{
  public:

    enum EDrvCircuits
    {
        DRV_DACS = 3,
        DRV_CPU_REGISTERS = 32,
        DRV_CPU_BUSES = 10
    };

      CSCDpin96PateDriver(CSCInstDpin96 * pInstDpin96, int iPin, CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc);
      virtual ~ CSCDpin96PateDriver();

    void FromHW(unsigned int (&uiDacArr)[DRV_DACS],
                bool(&bCpuRegArr)[DRV_CPU_REGISTERS],
                unsigned int (&uiCpuBuses)[DRV_CPU_BUSES]);

    void ToHW(unsigned int (&uiDacArr)[DRV_DACS],
              bool(&bCpuRegArr)[DRV_CPU_REGISTERS],
              unsigned int (&uiCpuBuses)[DRV_CPU_BUSES]);


    virtual int FirstDac()
    {
        return CSCDpin96PinElectronics::DAC_DVH;
    };

    unsigned int GetBusMaxValue(CSCDpin96PinElectronics::ECpuRegister eBus);

  protected:
    static unsigned int sm_uiBusMaxValue[];
    static CSCDpin96PinElectronics::ECpuRegister sm_uiCpuRegCrossRef[];
    static CSCDpin96PinElectronics::ECpuRegister sm_uiCpuBusCrossRef[];

};

#endif // !defined(AFX_PATEDRIVER_H__018B951B_16F1_44E2_AE27_C90120E3A6F6__INCLUDED_)
