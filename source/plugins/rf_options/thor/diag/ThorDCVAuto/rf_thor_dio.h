#pragma once

#include <linux/hiddev.h>
#include "dio_manager.h"
#include <string>

class THOR_LB_DIO
  {
    public:
      THOR_LB_DIO() : _descriptor(-1) {}
      bool Active(void);
      bool ConnectDevice(std::string DeviceName);
      bool Open();
      void Close();
      void Write(__u8 port, __u8 value);
      
    private:
      
      int Report(__u8 reportID, __u8* vals, int num_vals, int delay);

      int _descriptor;
  };
