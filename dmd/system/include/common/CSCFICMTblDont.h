#ifndef _CSC_FICM_TBL_DONT_
#define _CSC_FICM_TBL_DONT_

#include "CSCFICMTbl.h"

class CSCFICMTblDont:public CSCFICMTbl {
 public:
  
  CSCFICMTblDont();
  ~CSCFICMTblDont();

  int getEvent( csc::UINT08 data );
  std::string getEventName( csc::UINT08 data );

 protected:
  
  void init();
  void clear();
    
private:

	

};
#endif
