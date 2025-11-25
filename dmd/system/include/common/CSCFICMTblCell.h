#ifndef _CSC_FICM_TBL_CELL_
#define _CSC_FICM_TBL_CELL_

#include "CSCBasicTypes.h"
#include <string>

struct CSCFICMTblCell {
  /*
 public:
  CSCFICMTblCell() {}
  ~CSCFICMTblCell() {}
  void setEnum( int enumNum ) { m_enumNum = enumNum; }
  void setData( csc::UINT08 data ) { m_data = data; }
  void setName( std::string name ) { m_strName = name; }
  
  int getEnum() { return m_enumNum; }
  csc::UINT08 getData() { return m_data; }
  std::string getName() { return m_strName; }
 public:
  */
  int m_enumNum;
  csc::UINT08 m_data;
  std::string name;
  
};


#endif
