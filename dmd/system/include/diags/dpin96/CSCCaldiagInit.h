#pragma once
#if !defined(_CSCCALDIAGINIT_H_)
#define  _CSCCALDIAGINIT_H_


#include "DiagCommonValues.h"
#include "testerbus/instrument/InstrumentInfo.h" 

class CSCCaldiagInit  {
public:

   CSCCaldiagInit(void) {} ;
   virtual ~CSCCaldiagInit() {} ;

   CSC::Diag::teDiagResult init_one_board(unsigned int slot, LTXC::Core::InstrumentInfo const *instInfo);
   CSC::Diag::teDiagResult init_one_board(unsigned int slot);


private:

};



#endif   // _CSCCALDIAGINIT_H_
