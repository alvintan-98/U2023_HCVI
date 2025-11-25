#ifndef _CSCCP_DRV_DATA_CHAN_
#define _CSCCP_DRV_DATA_CHAN_

#include "CSCInstrumentTypes.h"
#include <string>
#include "CSCCP_DrvData_Edge.h"

#include <map>
#include <iostream>

// collection of per channel information

class CSCCP_DrvData_Chan {
 public:
  CSCCP_DrvData_Chan();
  ~CSCCP_DrvData_Chan();

  void setChan( csc::UINT32 chan );


  void insert( csc::keTG_Edge tgEdge, CSCCP_DrvData_Edge *pDrvEdge );


  bool getLastEvent( CSCCP_DrvData_Edge *pDataEdge );
  bool getPrevEdge( csc::keTG_Edge tgEdge, CSCCP_DrvData_Edge *pDataEdge);

  friend std::ostream& operator << (std::ostream&os, const CSCCP_DrvData_Chan &obj);

 private:
  void clear();

  csc::UINT32 m_uiChan;  // channel identification
  std::map<csc::keTG_Edge, CSCCP_DrvData_Edge*> m_mapTgEdge;

};

#endif
