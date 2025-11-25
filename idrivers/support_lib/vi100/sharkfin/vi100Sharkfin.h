#pragma once
/**************************************************************************
 * (c) Copyright 2021-2024, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: vi100Sharkfin.h
//
// Purpose: Utility functions for use by VI100 sharkfin diags
//
//////////////////////////////////////////////////////////////////////////

#include "dev/PinSupport.h" // for UTL::PinML
#include <string>
#include <vector>
#include <Unison.h>

// ---------------------------------------------------------------------------

namespace VI100SHARKFIN
{
    const char* const preDmmType[2] = {"I","V"};
    const StringS1D dmmTypeArr (preDmmType);
    enum DMM_TYPE {
        DMM_MI,
        DMM_MV
    };

    const char* const preLoadType[14] = {
    //         |        |        |       |       |
           "R1",   "R10",  "R100",  "R1K", "R10K",
        "R100K",  "R10M",   "C1U","C100N", "C10N",
          "C1N","NEG_CC","POS_CC",  "GND"
    };
    const StringS1D loadTypeArr (preLoadType);
    enum LOAD_TYPE {
    //         |        |        |       |       |
             R1,     R10,    R100,    R1K,   R10K,
          R100K,    R10M,     C1U,  C100N,   C10N,
            C1N,  NEG_CC,  POS_CC,    GND
    };

    const char* const preVI100Bank[4] = {"B1","B2","B3","B4"};
    const StringS1D vi100BankArr (preVI100Bank);
    enum VI100BANK {
        BANK1,
        BANK2,
        BANK3,
        BANK4
    };

    const char* const preRlyState[2] = {"OPEN","CLOSE"};
    const StringS1D rlyStateArr (preRlyState);
    enum RLY_STATE {
        RLY_OPEN,
        RLY_CLOSE
    };
    
    const char* const preCmd[27] = {
        //             |              |               |             |
        "*IDN?",        "*RST",        "GROup:ADD",    "GROup:SET",  "RELay:ADD",
        "RELay:ADD:HEX","RELay:STATe", "RELay:CLEar",  "RELay:CLEar:ALL","RELay?",
        "CHANnel:SET",  "CHANnel:DMM", "CHANnel:DMM:ALL","CHANnel:LOAD","CHANnel:LOAD:ALL",
        "HVAuth:STATe", "CHANnel:CONNect","CHANnel:CONNect:LOOP","CHANnel:DISConnect","CHANnel:DISConnect:LOOP",
        "RELay:CONFirm","RELay:",      "GROUP?",       "PCURRENT",   "NCURRENT",
        "SCOPE:TRG",    "SPI2"
    };
    const StringS1D cmdArr (preCmd);
    enum CMD {
        //             |              |               |             |
        READ_ID,        RST,           GROUP_ADD,      GROUP_SET,    RLY_ADD,
        RLY_ADD_HEX,    RLY_STATE_SET, RLY_CLEAR,      RLY_CLEAR_ALL,RLY_READ,
        CH_SET,         CH_DMM,        CH_DMM_ALL,     CH_LOAD,      CH_LOAD_ALL,
        HV_AUTH_STATE,  CH_CONNECT,    CH_CONNECT_LOOP,CH_DISCONNECT,CH_DISCONNECT_LOOP,
        RLY_CONFIRM,    RLY,           GROUP_READ,     PCURRENT,     NCURRENT,
        SCOPE_TRG,      SPI2
    };

    constexpr int channelGroupSize = 64;
    const char* const channelGroup[channelGroupSize] = {
         "CH_1_A", "CH_2_A", "CH_3_A", "CH_4_A", "CH_5_A", "CH_6_A", "CH_7_A", "CH_8_A",
         "CH_9_A","CH_10_A","CH_11_A","CH_12_A","CH_13_A","CH_14_A","CH_15_A","CH_16_A",
        "CH_17_A","CH_18_A","CH_19_A","CH_20_A","CH_21_A","CH_22_A","CH_23_A","CH_24_A",
        "CH_25_A","CH_26_A","CH_27_A","CH_28_A","CH_29_A","CH_30_A","CH_31_A","CH_32_A",
         "CH_1_B", "CH_2_B", "CH_3_B", "CH_4_B", "CH_5_B", "CH_6_B", "CH_7_B", "CH_8_B",
         "CH_9_B","CH_10_B","CH_11_B","CH_12_B","CH_13_B","CH_14_B","CH_15_B","CH_16_B",
        "CH_17_B","CH_18_B","CH_19_B","CH_20_B","CH_21_B","CH_22_B","CH_23_B","CH_24_B",
        "CH_25_B","CH_26_B","CH_27_B","CH_28_B","CH_29_B","CH_30_B","CH_31_B","CH_32_B"
        };
    const StringS1D CHANNEL_NAME(channelGroup);

class VI100Sharkfin
{
public:
    VI100Sharkfin(bool automatic = true);

    // SDU ===================

    // Set SDU I2C bus config by hardcore
    void SharkfinI2CConfig(bool enableTrace, int sduSlot = 0);
    void SharkfinI2CConfig(bool enableTrace, const UTL::PinM pin);

    // Enable SDU power resource for I2C bus
    void SharkfinDutPowerEnable(int sduSlot = 0);
    void SharkfinDutPowerEnable(const UTL::PinML pins);
    void SharkfinDutPowerDisable(int sduSlot = 0);
    void SharkfinDutPowerDisable(const UTL::PinML pins);

    // This command resets the VI100 Sharkfin to a power-up state, switching off all relays and resetting all groups
    void SharkfinReset();

    // This command returns (over the I2C bus) identification info for the VI100 Sharkfin.
    // It is currently set to return a string formatted as follows: VI100_Sharkfin,SN,11572886,FRU,974-1856-01,Rev,D 
    std::string SharkfinIDNumberRead();

    // VI100 ===================

    // GROup:ADD
    void SharkfinGroupAdd(StringS group_name);
    // GROup:SET
    void SharkfinGroupSet(StringS group_name);
    // CHANel:SET
    // This command adds/removes relays to the active group based on the channel name.
    void SharkfinChannelSet(const UTL::PinML &Pins, RLY_STATE state);
    // CHANnel:DMM
    // This command adds/removes relays to the active group based on the chosen DMM state and bank.
    void SharkfinDMM(DMM_TYPE dmmType, int bankIdx, RLY_STATE status);
    void SharkfinDMMAll(DMM_TYPE dmmType, RLY_STATE status);
    // CHANnel:LOAD
    // This command adds/removes relays to the active group based on the chosen load and bank.
    void SharkfinLoad(LOAD_TYPE loadType, int bankIdx, RLY_STATE status);
    //void SharkfinLoadAll(LOAD_TYPE loadType, RLY_STATE status);
    // RELay:STATe
    // This command lets the user of the VI100 Sharkfin close or open relays based on the relays added to the active group.
    void SharkfinRelaySet(RLY_STATE status);
    // RELay?
    // This command returns a string of the schematic names of the relays currently set in the passed-in group.
    void SharkfinRelayRead(StringS group_name);
    void SharkfinGroupRead();
    
    void SharkfinRelay(StringS group_name, StringS relay_name, RLY_STATE state);
    void SharkfinPCurrent(StringS stateName);
    void SharkfinNCurrent(StringS stateName);
    void SharkfinScopeTrg(StringS delaytime);
    void SharkfinSPI2(StringS spi2);
    void SharkfinRelayClear();
    void SharkfinRelayClearAll();

    // Un-Implement function ==========
    //SharkfinReadStatus(command)
    //SharkfinRelay(group_name, relay_name, status);
    //SharkfinRelayClear()
    //SharkfinRelayClearAll()
    //SharkfinHVAuthEnable()
    //SharkfinHVAuthDisable()
    //SharkfinChannelConnect(iPins, R10M, B2)
    //SharkfinChannelConnectLoop(iPins)
    //SharkfinChannelDisconnect(iPins, R10M, B2)
    //SharkfinChannelDisconnectLoop(iPins)
    //SharkfinRelayConfirm()
    //SharkfinSingleRelay(relay_name, status)

    UnsignedS1D & StringStoUnsignedS1D(UnsignedS1D &out, const StringS in);

    UnsignedS i2cAddr; // For I2C bus address.
    int i2cBusDly;     // For I2C bus delay.
    int waitBeforeRead; // Wait time between writng a quiry and read back
    int waitInit;       // Wait time for initialization ooperation
    bool showLog;
private:
    PinML i2cPwrPins; // For SYS.EnableDUTPower()
    PinM  i2cPin;     // For PinM of User I2C bus.
};
} //namespace VI100SHARKFIN
