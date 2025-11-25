#ifndef _CSCDM_DELTA_DATA_H
#define _CSCDM_DELTA_DATA_H

#include "CSCBasicTypes.h"
#include <map>

class CSCDM_DeltaData {
 public:
  CSCDM_DeltaData();
  CSCDM_DeltaData( CSCDM_DeltaData & src );
  ~CSCDM_DeltaData();

  CSCDM_DeltaData & operator = ( CSCDM_DeltaData & rhs );
  
  void setIncDelta( double incDelta ) {
    m_dIncDelta = incDelta;
  }

  double getIncDelta() { return m_dIncDelta; }


  static void setNSample( csc::UINT32 nSample ) {
    m_uiNSample = nSample;
  }
  static csc::UINT32 getNSample(){
    return m_uiNSample;
  }

  void insertData( double deltaT, csc::UINT32 event );


  void setData( double deltaT, csc::UINT32 event );

  void optimizeEvent();
  void getOptimizeEventMap( std::map<double, csc::UINT32> &m_mapOptData );


 private:

  double m_dIncDelta;
  static csc::UINT32 m_uiNSample;
  std::map<double, csc::UINT32 > m_mapData;
  std::map<double, csc::UINT32 > m_mapOptData;

};


#endif
