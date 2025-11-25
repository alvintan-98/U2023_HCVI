#pragma once

#include <map>
#include <math.h>
#include <UnisonDriver.h>

typedef std::pair<unsigned int, double> GX1_CompSetting; // PMU_IRNG_COMPC, settling time

class GX1_Compensation
{
public:
  static GX1_Compensation* getInstance(void);
  // Returns on GX1_CompSetting pair values - value for reg PMU_IRNG_COMPC, settling time value in seconds (s)
  void getFVSettlingTime(UTL::VI_COMPENSATION_TYPE compType,double vStep,unsigned int iRangeBit, GX1_CompSetting& compSetting);
  void getFISettlingTime(UTL::VI_COMPENSATION_TYPE compType, unsigned int iRangeBit, GX1_CompSetting& compSetting);
private:
  // Singleton constructor is private.
  GX1_Compensation()  {
    insertData();
  }
  void insertData();
  GX1_CompSetting m_pFVSmallCload[2];
  GX1_CompSetting m_pFVLargeCload[2][3];
  GX1_CompSetting m_pFISmallCload[3];
  GX1_CompSetting m_pFILargeCload[3];
};


