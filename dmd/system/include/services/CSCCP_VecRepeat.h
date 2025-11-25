#ifndef _CSCCP_VEC_REPEAT_
#define _CSCCP_VEC_REPEAT_

#include <ostream>
#include "CSCCP_VecRec.h"

#include <vector>

class CSCCP_VecRepeat: public CSCCP_VecRec {
 public:

  CSCCP_VecRepeat( csc::UINT32 buffLen );
  CSCCP_VecRepeat( CSCCP_VecRepeat &src );
  ~CSCCP_VecRepeat();

  CSCCP_VecRepeat & operator = (CSCCP_VecRepeat &rhs );
  virtual void assign( CSCCP_VecRec *pVecRec );

  virtual void setExp( bool bExp );
  virtual void setExp( bool bExp, csc::CycleCount &currCyc, csc::CycleCount totalCyc );
  virtual void setVecData( CSCCP_VecData &vecData );

  virtual void getExpVecData( std::vector< CSCCP_VecData *> &vecExpData );

  virtual void insertVecData( CSCCP_VecData *pVecData );
  virtual void insertVecRec( std::vector< CSCCP_VecRec *> &vecRec );

  void setRepeatCnt( csc::UINT32 uiRepeat );
  
  csc::UINT32 getRepeatCnt() { return m_uiRepeatCnt; }

  csc::UINT32 getSubLeave();

  friend std::ostream& operator << (std::ostream&os, CSCCP_VecRepeat &obj);
 
 protected:
  
  csc::UINT32 m_uiRepeatCnt;

};


#endif
