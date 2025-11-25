#ifndef CSCCP_DRV_DATA_EDGE
#define CSCCP_DRV_DATA_EDGE

#include <iostream>
#include "CSCBasicTypes.h"

// this class is per edge information
class CSCCP_DrvData_Edge{
 public:

  enum Edge_Fmt{
    Edge_Fmt_Data_0,
    Edge_Fmt_Data_1,
    Edge_Fmt_HIZ,
    Edge_Fmt_DONT_CARE
  };

  CSCCP_DrvData_Edge();
  CSCCP_DrvData_Edge( const CSCCP_DrvData_Edge &src);
  ~CSCCP_DrvData_Edge();

  CSCCP_DrvData_Edge & operator = (CSCCP_DrvData_Edge & src );
  void setDD_data( char bitData );


  void setHIZ_data(char bitData );


  void setTsetTime( csc::UINT32 tsetTime );


  friend std::ostream& operator << (std::ostream&os, const CSCCP_DrvData_Edge &obj);

 private:

  char *m_pData;         
  csc::UINT32 m_uiTsetTime;

};


#endif
