#ifndef _CSCCP_DRV_DATA_H_
#define _CSCCP_DRV_DATA_H_

#include <string>
#include <ostream>
#include <map>
#include "CSCCP_DrvData_Chan.h"

class CSCCP_DrvData {
  
 public:
  
  CSCCP_DrvData( );
  CSCCP_DrvData( CSCCP_DrvData &src );
  ~CSCCP_DrvData();

  CSCCP_DrvData & operator = (CSCCP_DrvData & src );

  void insert( csc::UINT32 chan, CSCCP_DrvData_Chan *pDrvChan );


  bool getLastEvent( csc::UINT32 chan, CSCCP_DrvData_Edge *pDataEdge );
  bool getPreviousEvent(csc::UINT32 chan, csc::keTG_Edge tgEdge,CSCCP_DrvData_Edge *pDataEdge);

  friend std::ostream& operator << (std::ostream&os, const CSCCP_DrvData &obj);

 private:

  //map chans to CSCCP_DrvData_Chan Obj
  std::map<csc::UINT32 , CSCCP_DrvData_Chan * > m_mapDrvChan;

  // resID
  // channel num

};

#endif
