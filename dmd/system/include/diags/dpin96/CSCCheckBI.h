#pragma once
#if !defined(_CSCCHECKBI_H_)
#define  _CSCCHECKBI_H_


#include "dcTaskBase.h"
#include "DiagCommonValues.h"
#include "testerbus/instrument/InstrumentInfo.h"

class CSCCheckBI
{
 public:

   CSCCheckBI(CTaskBase *ptrDCInterface)  { m_DCInterface = ptrDCInterface; };

   virtual ~ CSCCheckBI() { };

   CSC::Diag::teDiagResult runTask(int slot, LTXC::Core::InstrumentInfo const * instInfo);

   CSC::Diag::teDiagResult check_bi0_central(unsigned int chipID, unsigned int &testID);
   CSC::Diag::teDiagResult check_bi0_alarm(unsigned int &testID);
   CSC::Diag::teDiagResult check_bi0_psmon(unsigned int &testID);

 private:

   // These functions are private, because one or the other is chosen based on
   // board revision.  They are not to be invoked directly by SMC.
   CSC::Diag::teDiagResult check_bi0_alarm_rev2(unsigned int &testID);
   CSC::Diag::teDiagResult check_bi0_alarm_rev3(unsigned int &testID);
   CSC::Diag::teDiagResult check_bi0_psmon_rev2(unsigned int &testID);
   CSC::Diag::teDiagResult check_bi0_psmon_rev3(unsigned int &testID);

   CTaskBase  *m_DCInterface;

};



#endif // _CSCCHECKBI_H_
