#pragma once 

#include "support_lib/rf/rf_lb_main.h"
#include "rf_thor_dio.h"
#include "rf_thor_switches.h"
#include "rf_thor_factors.h"

namespace RFS {

class LB_THOR
  {
    public:
      
      LB_THOR();
      ~LB_THOR();

      THOR_LB_DIO& DIO() { return _dio; }
      THOR_FACTORS* Factors() { return _factors; }
      LB_THOR_SWITCHES* Switches() { return _switches; }
      
      void Connect();
      bool Close();
      
    private:
      
      THOR_LB_DIO _dio;
      THOR_FACTORS* _factors;
      LB_INFO* _info;
      LB_THOR_SWITCHES* _switches;
  };
  
};
