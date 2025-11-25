#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// forward declarations
class utl_IPinML;
namespace LTXC {
  namespace Core {
    class HWContext;
  }
}

namespace LTXC {
  namespace PHX_HCVI {
    class CalConnect {
      public:
        enum SwitchState {
          DISCONNECT = 0,
          CONNECT = 1,
        };
        // CalBus to BackPlane
        enum CalbusRly {
          CAL_HF = 0x1,
          CAL_LF = 0x2,
          CAL_HS = 0x4,
          CAL_LS = 0x8,
          CAL_GUARD = 0x10,
          CAL_ALL = CAL_HF | CAL_LF | CAL_HS | CAL_LS,
          CAL_ALL_WITH_GUARD = CAL_ALL | CAL_GUARD,
        };

        // Per-Chan Relays
        enum IoHsLsRly {
          HS_A = 0x1,
          LS_A = 0x2,
          HS_B = 0x4,
          LS_B = 0x8,
          HS_LS = 0x10,
          GND_COMM = 0x20,
          LOCAL_LS = 0x40,
          LOCAL_HS = 0x80,
          HS_CAL = 0x100,
          LS_CAL = 0x200,
        };

        enum IoHfLfRly {
          HF_A = 0x1,
          LF_A = 0x2,
          HF_B = 0x4,
          LF_B = 0x8,
          HF_CAL = 0x10,
          LF_CAL = 0x20,
        };

        enum IoHexSenseRly {
          HHS_A = 0x1,
          LHS_A = 0x2,                   
          HHS_B = 0x4,                 
          LHS_B = 0x8,
          HHS_A_CAL = 0x10,
          HHS_B_CAL = 0x20,
          LHS_A_CAL = 0x40,
          LHS_B_CAL = 0x80
        };
        
        // Methods to connect/disconnect relays
        static void connectBoardCalResistor(LTXC::Core::HWContext &hwc, double resistor);
        static void disconnectBoardCalResistor(LTXC::Core::HWContext &hwc, double resistor);
        
        static void connectBoardGndCalRelay(LTXC::Core::HWContext &hwc);
        static void disconnectBoardGndCalRelay(LTXC::Core::HWContext &hwc);
        
        static void connectBoardCalBusToBackplane(LTXC::Core::HWContext &hwc, int calbusRly);
        static void disconnectBoardCalBusToBackplane(LTXC::Core::HWContext &hwc, int calbusRly);

        static void connectChanHsLsRelays(LTXC::Core::HWContext &hwc, int rly);
        static void disconnectChanHsLsRelays(LTXC::Core::HWContext &hwc, int rly);

        static void connectChanHfLfRelays(LTXC::Core::HWContext &hwc, int rly);
        static void disconnectChanHfLfRelays(LTXC::Core::HWContext &hwc, int rly);

        static void connectChanHexSenseRelays(LTXC::Core::HWContext &hwc, int rly);
        static void disconnectChanHexSenseRelays(LTXC::Core::HWContext &hwc, int rly);

        // Overloaded methods for utl_IPinML
        static void connectBoardCalResistor(utl_IPinML const &iPins, double resistor);
        static void disconnectBoardCalResistor(utl_IPinML const &iPins, double resistor);
        
        static void connectBoardGndCalRelay(utl_IPinML const &iPins);
        static void disconnectBoardGndCalRelay(utl_IPinML const &iPins);
        
        static void connectBoardCalBusToBackplane(utl_IPinML const &iPins, int calbusRly);
        static void disconnectBoardCalBusToBackplane(utl_IPinML const &iPins, int calbusRly);

        static void connectChanHsLsRelays(utl_IPinML const &iPins, int rly);
        static void disconnectChanHsLsRelays(utl_IPinML const &iPins, int rly);

        static void connectChanHfLfRelays(utl_IPinML const &iPins, int rly);
        static void disconnectChanHfLfRelays(utl_IPinML const &iPins, int rly);

        static void connectChanHexSenseRelays(utl_IPinML const &iPins, int rly);
        static void disconnectChanHexSenseRelays(utl_IPinML const &iPins, int rly);
    };
  } // namespace PHX_HCVI
} // namespace LTXC
