#ifndef _CSC_FICM_TBL
#define _CSC_FICM_TBL

#include <map>
#include <string>
#include "CSCFICMTblCell.h"

class CSCFICMTbl{
  
  
 public:
  CSCFICMTbl() {};
  virtual ~CSCFICMTbl() {};
  virtual int getEvent( csc::UINT08 data ) =0;
  virtual std::string getEventName( csc::UINT08 data ) =0;
  
 protected:
  
  virtual void init() {};
  virtual void clear() {};
  std::map<csc::UINT08, CSCFICMTblCell *> m_mapTblCell;
};

#endif
