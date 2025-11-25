#ifndef _CSC_FICM_TBL_FORCE_
#define _CSC_FICM_TBL_FORCE_

#include "CSCFICMTbl.h"

class CSCFICMTblForce:public CSCFICMTbl {
 public:
  
  CSCFICMTblForce();
  ~CSCFICMTblForce();

  int getEvent( csc::UINT08 data );
  std::string getEventName( csc::UINT08 data );

 protected:
  
  void init();
  void clear();
  
  
 private:
  
  const csc::UINT32 m_uiStartPos;
  const csc::UINT32 m_uiEndPos;
};


#endif
