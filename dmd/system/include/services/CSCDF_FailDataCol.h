#ifndef _CSCDF_FAIL_DATA_COL_H
#define _CSCDF_FAIL_DATA_COL_H

#include "CSCDF_FailData.h"
#include <map>

class CSCDF_FailDataCol {
 public:
  CSCDF_FailDataCol();
  CSCDF_FailDataCol( CSCDF_FailDataCol &src);
  ~CSCDF_FailDataCol();

  CSCDF_FailDataCol & operator = ( CSCDF_FailDataCol & src );


 private:


  // The first element of map is event number.
  // The event number is vector tag( 16 bit) + tag offset ( lower 32 bit)
  std::map<csc::UINT64, CSCDF_FailData *> m_mapFailData;
  

};

#endif
