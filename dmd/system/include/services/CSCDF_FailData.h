#ifndef _CSCDF_FAIL_DATA_H
#define _CSCDF_FAIL_DATA_H

#include "CSCBasicTypes.h"
#include <vector>

class CSCDF_FailData {
 public:
  CSCDF_FailData();
  CSCDF_FailData( CSCDF_FailData &src );
  ~CSCDF_FailData();
  
  CSCDF_FailData & operator = ( CSCDF_FailData & src );


 private:

  std::vector<csc::Channel>  m_vecChannel;
  std::vector<csc::SignalID> m_vecSigID;
  csc::UINT32 m_uiVecTag;      // 16 bits 
  static const csc::UINT32 MASK_VEC_TAG;
  csc::UINT32 m_uiTagOffset;   // 28 bits
  static const csc::UINT32 MASK_TAG_OFFSET;
 
};
#endif

