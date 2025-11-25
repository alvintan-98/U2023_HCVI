#ifndef CSCDM_CYC_DATA_H
#define CSCDM_CYC_DATA_H

#include "CSCDM_DeltaData.h"

#include <map>
#include <iostream>

class CSCDM_CycData {
 public:
  CSCDM_CycData();
  CSCDM_CycData( CSCDM_CycData & src );
  ~CSCDM_CycData();
  CSCDM_CycData & operator = ( CSCDM_CycData & rhs );  


  void insert( csc::CycleCount cyc, double deltaT, csc::UINT32 event );


  void setData( csc::CycleCount cyc, double deltaT, csc::UINT32 event );
  void optimizeEvent();
  void getOptimizeEventMap( csc::CycleCount cyc, std::map<double, csc::UINT32>& mapOptData);


 private:
  std::map< csc::CycleCount, CSCDM_DeltaData * > m_mapCycDelta;


};

#endif
