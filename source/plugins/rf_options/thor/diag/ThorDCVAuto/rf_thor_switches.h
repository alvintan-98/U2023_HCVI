#pragma once

#include "support_lib/rf/rf32AutoCal_Switches.h"
#include "rf_thor_dio.h"

namespace RFS
{

  enum THOR_CAL_PATH
  {
    POWER_SENSOR,
    RX_PATH,
    VECTOR_PATH
  };

  class LB_THOR_SWITCHES 
  {	

    public:
      
      LB_THOR_SWITCHES() { } 
      ~LB_THOR_SWITCHES() { } 
      void Connect(unsigned portA,  THOR_CAL_PATH path);
      void LoadContactCounts();  
      void StoreContactCounts(); 
      void EndConnections();
      void Init(THOR_LB_DIO& dio, LB_INFO& info);

      void StartConnections();

      LB_THOR_SWITCHES(const LB_THOR_SWITCHES&) = delete; // No copies
      LB_THOR_SWITCHES &operator=(const LB_THOR_SWITCHES&) = delete; // No assignment

    private:
    
      void ConnectTwoPorts(unsigned port,  THOR_CAL_PATH path);

      THOR_LB_DIO* _dio;
      LB_INFO* _info;
      
      LBSwitchSetting portSwitchToSensor[6];
      LBSwitchSetting portSwitchToVector[6];
      LBSwitchSetting portSwitchToMeasure;

      LBSwitchList _all_sws;
      LBSwitchesToSwitches _sws_to_sws;
};

};
