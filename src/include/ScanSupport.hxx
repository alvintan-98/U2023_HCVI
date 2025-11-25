
//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: ScanSupport.hxx
// Created: May 07, 1999
//
// Description:  This file contains data structures used to determine the maximum number
//               of pins to shift for a scan pattern. 
//

#ifndef SCANSUPPORT_HXX
#define SCANSUPPORT_HXX

const int MAX_SCAN_SHIFT_PINS = 16;


struct ScanShiftOrder {
  int num_pins_to_shift;
  int shift_order[MAX_SCAN_SHIFT_PINS];
  
};


//==================================================================================
// Define bus to port number mapping for FX2 scan hardware. 
//==================================================================================

const int EVP_NumPatGenScanBuses = 15;
const int EVP_PortsPerPatgen = 10;

enum EVP_PortName {
  EVP_PG0_0 = 0,
  EVP_PG0_1,
  EVP_PG0_2,
  EVP_PG0_3,
  EVP_PG0_4,
  EVP_PG0_5,
  EVP_PG0_6,
  EVP_PG0_7,
  EVP_PG0_8,
  EVP_PG0_9,
  EVP_PG1_0,
  EVP_PG1_1,
  EVP_PG1_2,
  EVP_PG1_3,
  EVP_PG1_4,
  EVP_PG1_5,
  EVP_PG1_6,
  EVP_PG1_7,
  EVP_PG1_8,
  EVP_PG1_9,
  EVP_PG2_0,
  EVP_PG2_1,
  EVP_PG2_2,
  EVP_PG2_3,
  EVP_PG2_4,
  EVP_PG2_5,
  EVP_PG2_6,
  EVP_PG2_7,
  EVP_PG2_8,
  EVP_PG2_9,
  EVP_PG3_0,
  EVP_PG3_1,
  EVP_PG3_2,
  EVP_PG3_3,
  EVP_PG3_4,
  EVP_PG3_5,
  EVP_PG3_6,
  EVP_PG3_7,
  EVP_PG3_8,
  EVP_PG3_9
};


struct EVP_BusToPortData {
  int portA;
  int portB;
};

const EVP_BusToPortData EVP_ScanBusToPort[EVP_NumPatGenScanBuses] = {
  { 0, 0  },   // bus 0
  { EVP_PG0_4, EVP_PG1_7  },   // bus 1
  { EVP_PG0_5, EVP_PG1_8  },   // bus 2
  { EVP_PG0_6, EVP_PG1_9  },   // bus 3
  { EVP_PG1_4, EVP_PG2_7  },   // bus 4
  { EVP_PG1_5, EVP_PG2_8  },   // bus 5
  { EVP_PG1_6, EVP_PG2_9  },   // bus 6
  { EVP_PG2_4, EVP_PG3_7  },   // bus 7
  { EVP_PG2_5, EVP_PG3_8  },   // bus 8
  { EVP_PG2_6, EVP_PG3_9  },   // bus 9
  { EVP_PG1_2, EVP_PG2_2  },   // bus 10
  { EVP_PG0_2, EVP_PG3_2  },   // bus 11
  { EVP_PG0_3, EVP_PG3_3  },   // bus 12
  { EVP_PG0_1, EVP_PG2_3  },   // bus 13
  { EVP_PG1_3, EVP_PG3_1  },   // bus 14

};

const int EVP_Port_To_InputBits[EVP_PortsPerPatgen*4] = 
  { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
  };

const int EVP_Port_To_OutputBits[EVP_PortsPerPatgen*4] = 
  { 0, 9, 1, 2, 3, 4, 5, 6, 7, 8,
    0, 9, 1, 2, 3, 4, 5, 6, 7, 8,
    0, 9, 1, 2, 3, 4, 5, 6, 7, 8,
    0, 9, 1, 2, 3, 4, 5, 6, 7, 8,
  };



//==================================================================================
// Define the Scan Shift orders for the DNT (Fusion Vx250) tester
//==================================================================================

ScanShiftOrder Scan_ShiftOrder = 

{16, 
   {
     
     0, 1, 2, 3, 4, 5, 6, 7, 12, 13, 14, 15, 8, 9, 10, 11
   }
};

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif





