// Dpin96PateComparator.h: interface for the CSCDpin96PateComparator class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PATECOMPARATOR_H__D50BB899_CACA_491A_BA71_9AEFB45CAE93__INCLUDED_)
#define AFX_PATECOMPARATOR_H__D50BB899_CACA_491A_BA71_9AEFB45CAE93__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Dpin96Pate.h"

class CSCDpin96PateComparator:public CSCDpin96Pate
{
  public:

    enum EDrvCircuits
    {
        COPM_DACS = 4,
        COPM_CPU_REGISTERS = 22,        //18
        COPM_CPU_BUSES = 6
    };

      CSCDpin96PateComparator(CSCInstDpin96 * pInstDpin96, int iPin, CSCDpin96PinElectronics* pPE, CSCInteractDocBase* pDoc);
      virtual ~ CSCDpin96PateComparator();

    void FromHW(unsigned int (&uiDacArr)[COPM_DACS],
                bool(&bCpuRegArr)[COPM_CPU_REGISTERS],
                unsigned int (&uiCpuBuses)[COPM_CPU_BUSES]);

    void ToHW(unsigned int (&uiDacArr)[COPM_DACS],
              bool(&bCpuRegArr)[COPM_CPU_REGISTERS],
              unsigned int (&uiCpuBuses)[COPM_CPU_BUSES]);


    virtual int FirstDac()
    {
        return CSCDpin96PinElectronics::DAC_CVA;
    };

    unsigned int GetBusMaxValue(CSCDpin96PinElectronics::ECpuRegister eBus);

  protected:
    static unsigned int sm_uiBusMaxValue[];
    static CSCDpin96PinElectronics::ECpuRegister sm_uiCpuRegCrossRef[];
    static CSCDpin96PinElectronics::ECpuRegister sm_uiCpuBusCrossRef[];

};

#endif // !defined(AFX_PATECOMPARATOR_H__D50BB899_CACA_491A_BA71_9AEFB45CAE93__INCLUDED_)
