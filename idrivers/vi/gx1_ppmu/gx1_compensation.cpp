#include "gx1_compensation.h"

using namespace std;

namespace {
  enum  {BitIRANGE_2uA = 1,BitIRANGE_20uA = 2,BitIRANGE_200uA = 4,
      BitIRANGE_2mA = 8, BitIRANGE_50mA = 16 };
  const double smallStepVoltage = 0.1001;
}

GX1_Compensation* GX1_Compensation::getInstance(void)
{
  static GX1_Compensation *instance = new GX1_Compensation();
  return instance;
}

void GX1_Compensation::getFVSettlingTime (UTL::VI_COMPENSATION_TYPE compType, double vStep, 
                           unsigned int iRangeBit, GX1_CompSetting& compSetting)
{
  if (compType == VI_COMP_MIN_SETTLING_TIME) { // Small Cload
    if (fabs(vStep) <= smallStepVoltage)
      compSetting = m_pFVSmallCload[0];
    else
      compSetting = m_pFVSmallCload[1];
  }
  else if (compType == VI_COMP_MIN_OVERSHOOT) { //Large Cload
    if (fabs(vStep) <= smallStepVoltage ) 
    {
      switch(iRangeBit) {
        case BitIRANGE_50mA: 
        case BitIRANGE_2mA:  
        case BitIRANGE_200uA: {  
          compSetting = m_pFVLargeCload[0][0];
          break;
        }
        case BitIRANGE_20uA: {
          compSetting = m_pFVLargeCload[0][1];
          break;
        }
        case BitIRANGE_2uA: {
          compSetting = m_pFVLargeCload[0][2];
          break;
        }
      }
    }
    else {
      switch(iRangeBit) {
        case BitIRANGE_50mA: 
        case BitIRANGE_2mA:  
        case BitIRANGE_200uA: {  
          compSetting = m_pFVLargeCload[1][0];
          break;
        }
        case BitIRANGE_20uA: {
          compSetting = m_pFVLargeCload[1][1];
          break;
        }
        case BitIRANGE_2uA: {
          compSetting = m_pFVLargeCload[1][2];
          break;
        }
      }
    }
  }
}

void GX1_Compensation::getFISettlingTime (UTL::VI_COMPENSATION_TYPE compType, 
    unsigned int iRangeBit, GX1_CompSetting& compSetting)
{
  if (compType == VI_COMP_MIN_SETTLING_TIME) {
    switch(iRangeBit) {
      case BitIRANGE_50mA: {  
        compSetting = m_pFISmallCload[0];
        break;
      }
      case BitIRANGE_2mA: {
        compSetting = m_pFISmallCload[1];
        break;
      }
      case BitIRANGE_200uA: {
        compSetting = m_pFISmallCload[2];
        break;
      }
    }
  }
  else if (compType == VI_COMP_MIN_OVERSHOOT) {
    switch(iRangeBit) {
      case BitIRANGE_50mA: {  
        compSetting = m_pFILargeCload[0];
        break;
      }
      case BitIRANGE_2mA: {
        compSetting = m_pFILargeCload[1];
        break;
      }
      case BitIRANGE_200uA: {
        compSetting = m_pFILargeCload[2];
        break;
      }
    }
  }
}


void GX1_Compensation::insertData() {
  // small Cload Vstep <= 0.1V
  m_pFVSmallCload[0] =  make_pair(0x0C00,0.000065 );
  // small Cloadfull range
  m_pFVSmallCload[1] =  make_pair(0x0C00,0.000100 );
  
  // large Cload Vstep <= 0.1V
  m_pFVLargeCload[0][0] = make_pair(0x0F80,0.000125 );
  m_pFVLargeCload[0][1] = make_pair(0x0F80,0.000600 );
  m_pFVLargeCload[0][2] = make_pair(0x0F80,0.003000 );

  // large Cload full range
  m_pFVLargeCload[1][0] = make_pair(0x0F80,0.000500 );
  m_pFVLargeCload[1][1] = make_pair(0x0F80,0.005000 );
  m_pFVLargeCload[1][2] = make_pair(0x0F80,0.035000 );
  // small Cload
  m_pFISmallCload[0] = make_pair(0x0C00,0.000200 ); 
  m_pFISmallCload[1] = make_pair(0x0C00,0.000015 ); 
  m_pFISmallCload[2] = make_pair(0x0C00,0.000025 );
  // large Cload
  m_pFILargeCload[0] = make_pair(0x0F80,0.000250 ); 
  m_pFILargeCload[1] = make_pair(0x0F80,0.000025 );
  m_pFILargeCload[2] = make_pair(0x0F80,0.000200 );
}
