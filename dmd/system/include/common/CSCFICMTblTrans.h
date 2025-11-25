#ifndef _CSC_FICM_TBL_TRANS_
#define _CSC_FICM_TBL_TRANS_

#include "CSCFICMTbl.h"

class CSCFICMTblTrans:public CSCFICMTbl {
 public:
  
  CSCFICMTblTrans();
  ~CSCFICMTblTrans();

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
