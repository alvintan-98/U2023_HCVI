/**************************************************************************
 * (c) Copyright 2021-2022, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: vi100Sharkfin.cpp
//
// Purpose: Utility functions for use by VI100 sharkfin diags
//
//////////////////////////////////////////////////////////////////////////

#include "dev/PinSupport.h"
#include "../../system/apps/SYSTEM.h"
#include "../../../lc-comp/cosmos/cosmlib/time/MicroSecDelay.h"
#include "../../../diags/include/dev/PinGroupFilter.h"
#include "vi100Sharkfin.h"
#include "../config/vi100ConfigSupport.h"
#include <string>
#include <vector>
#include <Unison.h>

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI;
using namespace VI100SHARKFIN;
using namespace LTXC::VI100_SUP_LIB;
// --------------------------------------------------------------------------

VI100Sharkfin::VI100Sharkfin(bool automatic) {
    // When automatic is set to False, the specified I2C pins are configured using SharkfinI2CConfig(), and the I2C power pins are configured using SharkfinDutPowerEnable().
    
    i2cAddr = 8; // For I2C bus address.
    i2cBusDly = 40000;
    // Wait time between writng a quiry and read back
    waitBeforeRead = 13000;
    // Wait time for initialization ooperation
    waitInit = 100000;

    if (automatic) {
        i2cPin     = isDxV() ? "" : "Slot0_I2C_1";
        i2cPwrPins = isDxV() ? "" : "Slot0_N15V_1+Slot0_P12V_1+Slot0_P5V_1+Slot0_R5V_1";
    }

    showLog = false;
}

// ================================
// Convert a string to an vector of unsigned int
// ================================
UnsignedS1D & VI100Sharkfin::StringStoUnsignedS1D(UnsignedS1D &out, const StringS in)
{
    int n = in.Length();
    out.Resize(n+1, SV_CONTENT_LOSE);
    out = 0; // Required per SharkFin protocol.

    while (n--) {
        out[n+1] = in[n];
    }
    return out;
}
// ================================
// Set SDU I2C bus config by hardcore
// ================================
void VI100Sharkfin::SharkfinI2CConfig(bool enableTrace, int sduSlot)
{
    // Update "showLog" in the initialization function
    if (enableTrace == true)
        showLog = true;
    else
        showLog = false;

    if (sduSlot != 0 || isDxV())
    {
        if(isDxV())
            sduSlot = 1;
        std::stringstream i2cRsrcName;
        // ex: Slot0_I2C_1
        i2cRsrcName << "Slot" << sduSlot << "_I2C_1";
        i2cPin = i2cRsrcName.str().c_str();
    }
    if (showLog)
        std::cout << "DBG: SharkfinConfig i2cPin.GetName()=" << i2cPin.GetName() << std::endl;

    // Initialization.
    SYSBusExtendedConfigInfoStruct Config;
    Config.ClockFrequency = 100e3;
    Config.SlaveID = 8;
    Config.AddressLength = 0;
    SYS.ConfigDUTBus(i2cPin, Config);
    // Allow a little time for I2C setup.
    Cosmos::MicroSecDelay::wait(waitInit);
}

// ================================
// Set SDU I2C bus config by PinML
// ================================
void VI100Sharkfin::SharkfinI2CConfig(bool enableTrace, const UTL::PinM pin)
{
    // Update "showLog" in the initialization function
    if (enableTrace == true)
        showLog = true;
    else
        showLog = false;
    
    i2cPin = pin;

    if (showLog)
        std::cout << "DBG: SharkfinConfig i2cPin.GetName()=" << i2cPin.GetName() << std::endl;

    // Initialization.
    SYSBusExtendedConfigInfoStruct Config;
    Config.ClockFrequency = 100e3;
    Config.SlaveID = 8;
    Config.AddressLength = 0;
    SYS.ConfigDUTBus(i2cPin, Config);
    // Allow a little time for I2C setup.
    Cosmos::MicroSecDelay::wait(waitInit);
}

// ================================
// Enable SDU power resource for I2c bus
// ================================
void VI100Sharkfin::SharkfinDutPowerEnable(int sduSlot)
{
    if (sduSlot != 0 || isDxV())
    {
        if(isDxV())
            sduSlot = 1;
        std::stringstream sduN5VRsrcName;
        std::stringstream sduP12VRsrcName;
        std::stringstream sduP5VRsrcName;
        std::stringstream sduR5VRsrcName;
        std::stringstream sduN15VRsrcName;
        sduN5VRsrcName  << "Slot" << sduSlot << "_N5V_1";  //ex: Slot0_N5V_1
        sduP12VRsrcName << "Slot" << sduSlot << "_P12V_1"; //ex: Slot0_P12V_1
        sduP5VRsrcName  << "Slot" << sduSlot << "_P5V_1";  //ex: Slot0_P5V_1
        sduR5VRsrcName  << "Slot" << sduSlot << "_R5V_1";  //ex: Slot0_R5V_1
        sduN15VRsrcName << "Slot" << sduSlot << "_N15V_1";  //ex: Slot0_N15V_1
        const PinM sduN5VPin(sduN5VRsrcName.str().c_str());
        const PinM sduP12VPin(sduP12VRsrcName.str().c_str());
        const PinM sduP5VPin(sduP5VRsrcName.str().c_str());
        const PinM sduR5VPin(sduR5VRsrcName.str().c_str());
        const PinM sduN15VPin(sduN15VRsrcName.str().c_str());
        i2cPwrPins = sduN15VPin + sduP12VPin + sduP5VPin + sduR5VPin;
    }
    if (showLog)
        std::cout << "DBG: SharkfinPowerEnable i2cPwrPins=" << i2cPwrPins << std::endl;

    SYS.EnableDUTPower(i2cPwrPins);
    // Another little wait.
    Cosmos::MicroSecDelay::wait(waitInit);
}

// ================================
// Enable SDU power resource for I2c bus
// ================================
void VI100Sharkfin::SharkfinDutPowerEnable(const UTL::PinML pins)
{
    i2cPwrPins = pins;
    if (showLog)
        std::cout << "DBG: SharkfinPowerEnable i2cPwrPins=" << i2cPwrPins << std::endl;

    SYS.EnableDUTPower(i2cPwrPins);
    // Another little wait.
    Cosmos::MicroSecDelay::wait(waitInit);
}
// ================================
// Disable SDU power resource for I2c bus
// ================================
void VI100Sharkfin::SharkfinDutPowerDisable(int sduSlot)
{
    // Setup i2cPwrPin. Since this API might be called alone, it need to setup the i2cPwrPin in advance.
    if (sduSlot != 0 || isDxV())
    {
        if(isDxV())
            sduSlot = 1;
        std::stringstream sduN5VRsrcName;
        std::stringstream sduP12VRsrcName;
        std::stringstream sduP5VRsrcName;
        std::stringstream sduR5VRsrcName;
        std::stringstream sduN15VRsrcName;
        sduN5VRsrcName  << "Slot" << sduSlot << "_N5V_1";  //ex: Slot0_N5V_1
        sduP12VRsrcName << "Slot" << sduSlot << "_P12V_1"; //ex: Slot0_P12V_1
        sduP5VRsrcName  << "Slot" << sduSlot << "_P5V_1";  //ex: Slot0_P5V_1
        sduR5VRsrcName  << "Slot" << sduSlot << "_R5V_1";  //ex: Slot0_R5V_1
        sduN15VRsrcName << "Slot" << sduSlot << "_N15V_1";  //ex: Slot0_N15V_1
        const PinM sduN5VPin(sduN5VRsrcName.str().c_str());
        const PinM sduP12VPin(sduP12VRsrcName.str().c_str());
        const PinM sduP5VPin(sduP5VRsrcName.str().c_str());
        const PinM sduR5VPin(sduR5VRsrcName.str().c_str());
        const PinM sduN15VPin(sduN15VRsrcName.str().c_str());
        i2cPwrPins = sduN15VPin + sduP12VPin + sduP5VPin + sduR5VPin;
    }
    if (showLog)
        std::cout << "DBG: SharkfinPowerDisable i2cPwrPins=" << i2cPwrPins << std::endl;

    SYS.DisableDUTPower(i2cPwrPins);
    // Another little wait.
    Cosmos::MicroSecDelay::wait(1000);
}
// ================================
// Disable SDU power resource for I2c bus
// ================================
void VI100Sharkfin::SharkfinDutPowerDisable(const UTL::PinML pins)
{
    // Setup i2cPwrPin. Since this API might be called alone, it need to setup the i2cPwrPin in advance.
    i2cPwrPins = pins;
    if (showLog)
        std::cout << "DBG: SharkfinPowerDisable i2cPwrPins=" << i2cPwrPins << std::endl;

    SYS.DisableDUTPower(i2cPwrPins);
    // Another little wait.
    Cosmos::MicroSecDelay::wait(1000);
}
// ================================
// This command resets the VI100 Sharkfin to a power-up state, switching off all relays and resetting all groups
// ================================
void VI100Sharkfin::SharkfinReset()
{
    StringS cmd = cmdArr[RST];
    if (showLog)
        std::cout << "DBG: SharkfinReset " << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}
// ================================
// Adds a group name
// ================================
void VI100Sharkfin::SharkfinGroupAdd(StringS group_name)
{
    // ex: GROup:ADD example1
    StringS cmd = cmdArr[GROUP_ADD] + " " + group_name;
    if (showLog)
        std::cout << "DBG: SharkfinGroupAdd " << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}
// ================================
// Set the group active
// ================================
void VI100Sharkfin::SharkfinGroupSet(StringS group_name)
{
    // ex: GROup:SET example1
    StringS cmd = cmdArr[GROUP_SET] + " " + group_name;
    if (showLog)
        std::cout << "DBG: SharkfinGroupSet " << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}
// ================================
// This command adds/removes relays to the active group based on the channel name.
// ================================
void VI100Sharkfin::SharkfinChannelSet(const UTL::PinML &Pins, RLY_STATE state)
{
    for (PinMLIter PinIter = Pins.Begin(); !PinIter.End(); ++PinIter)
    {
        UTL::PinM Pin = *PinIter;
        StringS chName = Pin.GetName(); //ex: Slot3_VI_1_A
        // Breakdown the channel number. ex Slot3_VI_1_A -> chNameBreakDown[]=["Slot3","VI","1","A"]
        chName += "_"; // Use '_' as delimiter. Slot3_VI_1_A -> Slot3_VI_1_A_
        std::vector <StringS> chNameBreakDown;
        int index = 0;
        int subStringStart  = 0;
        int subStringLength = 0;
        for (IntS n = 0; n < chName.Length(); ++n)
        {
            if ( chName[n] == '_' ) // ''for char; ""for string
            {
                subStringLength = n - subStringStart;
                chNameBreakDown.push_back(chName.Substring(subStringStart, subStringLength));
                subStringStart = n + 1;
                ++index;
            }
        }
        // Index of VI100SHARKFIN::CHANNEL_NAME
        int pinIdxSize = chNameBreakDown[2].Length();
        std::string chIndexString = "";
        for (int i=0; i< pinIdxSize; ++i) {
            chIndexString.push_back(chNameBreakDown[2][i]);
        }
        int chIndexDec = std::stoi(chIndexString);
        if (chNameBreakDown[3] == "B")
            chIndexDec = chIndexDec + (VI100SHARKFIN::channelGroupSize / 2);
        //ex: CHANnel:SET CH_1_A,CLOSE
        StringS cmd = cmdArr[CH_SET] + " " + VI100SHARKFIN::CHANNEL_NAME[chIndexDec-1] + "," + rlyStateArr[state];
        if (showLog) std::cout << "DBG: SharkfinChannelSet " << cmd << std::endl;

        UnsignedS1D RelayData;
        SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
        Cosmos::MicroSecDelay::wait(i2cBusDly);
    }
}
// ================================
// This command adds/removes relays to the active group based on the chosen DMM state and bank.
// ================================
void VI100Sharkfin::SharkfinDMM(DMM_TYPE dmmType, int bankIdx, RLY_STATE status)
{
    // ex: CHANnel:DMM I,B1,CLOSE
    StringS cmd = cmdArr[CH_DMM] + " " + dmmTypeArr[dmmType] + "," + vi100BankArr[bankIdx] + "," + rlyStateArr[status];
    if (showLog)
        std::cout << "DBG: SharkfinDMM " << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}
// ================================
void VI100Sharkfin::SharkfinDMMAll(DMM_TYPE dmmType, RLY_STATE status)
{
    // ex: CHANnel:DMM:ALL V,CLOSE
    StringS cmd = cmdArr[CH_DMM_ALL] + " " + dmmTypeArr[dmmType] + "," + rlyStateArr[status];
    if (showLog)
        std::cout << "DBG: SharkfinDMMAll" << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}
// ================================
// This command adds/removes relays to the active group based on the chosen load and bank.
// ================================
void VI100Sharkfin::SharkfinLoad(LOAD_TYPE loadType, int bankIdx, RLY_STATE status)
{
    // ex: CHANnel:LOAD R10,B1,CLOSE
    StringS cmd = cmdArr[CH_LOAD] + " " + loadTypeArr[loadType] + "," + vi100BankArr[bankIdx] + "," + rlyStateArr[status];
    if (showLog)
        std::cout << "DBG: SharkfinLoad " << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}
// ================================
// This command lets the user of the VI100 Sharkfin close or open relays based on the relays added to the active group.
// ================================
void VI100Sharkfin::SharkfinRelaySet(RLY_STATE status)
{
    // ex: RELay:STATe CLOSE
    StringS cmd = cmdArr[RLY_STATE_SET] + " " + rlyStateArr[status];
    if (showLog)
        std::cout << "DBG: SharkfinRelaySet " << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}
// ================================
// This command returns (over the I2C bus) identification info for the VI100 Sharkfin.
// ================================
std::string VI100Sharkfin::SharkfinIDNumberRead()
{
    // ex: *IDN?
    StringS cmd = cmdArr[READ_ID] + " Sharkfin";
    if (showLog)
        std::cout << "DBG: SharkfinIDNumberRead " << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);

    UnsignedM1D readData(100, 0);
    UnsignedM1D readSimData(100, 0);
    UnsignedS readInt;
    readInt = 100;
    UnsignedS bytesToRead = 100;

    SYS.ReadDUTBus(i2cPin, i2cAddr, bytesToRead, readData, readSimData);
    TIME.Wait(1000_msec);
    std::string sharkfinID;
    std::cout << "*IDN? : ";
    for (int i(0); i < readData.GetSize(); ++ i)
    {
        if(readData[SITE_1][i] > 0x7E)
            break;
        if(readData[SITE_1][i] < 0x20)
            continue;
        sharkfinID.append(1, static_cast<char>(readData[SITE_1][i]));
    }
    std::cout << sharkfinID << std::endl;
    return sharkfinID;
}
// ================================
// This command returns a string of the schematic names of the relays currently set in the passed-in group.
// ================================
void VI100Sharkfin::SharkfinRelayRead(StringS group_name)
{
    // ex: RELay? example1
    StringS cmd = cmdArr[RLY_READ] + " " + group_name;
    if (showLog)
        std::cout << "DBG: SharkfinRelayRead." << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    // Delay time is critical for read stability
    Cosmos::MicroSecDelay::wait(waitBeforeRead);

    UnsignedM1D readData(100, 0);
    UnsignedM1D readSimData(100, 0);
    UnsignedS readInt;
    readInt = 100;
    UnsignedS bytesToRead = 100;

    SYS.ReadDUTBus(i2cPin, i2cAddr, bytesToRead, readData, readSimData);
    TIME.Wait(1000_msec);
    std::cout << "RELay? : " << std::endl;
    for (int i(0); i < readData.GetSize(); ++ i)
    {
        if(readData[SITE_1][i] > 0x7E)
            break;
        std::cout << (char)readData[SITE_1][i];
    }
    std::cout << std::endl;

    Cosmos::MicroSecDelay::wait(i2cBusDly);
}
// ================================
// SharkfinGroupRead
// ================================
void VI100Sharkfin::SharkfinGroupRead()
{
    // ex: GROUP?
    StringS cmd = cmdArr[GROUP_READ];
    if (showLog)
        std::cout << "DBG: SharkfinGroupRead." << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    // Delay time is critical for read stability
    Cosmos::MicroSecDelay::wait(waitBeforeRead);

    UnsignedM1D readData(100, 0);
    UnsignedM1D readSimData(100, 0);
    UnsignedS readInt;
    readInt = 100;
    UnsignedS bytesToRead = 100;

    SYS.ReadDUTBus(i2cPin, i2cAddr, bytesToRead, readData, readSimData);
    TIME.Wait(1000_msec);
    std::cout << "GROUP? : ";
    for (int i(0); i < readData.GetSize(); ++ i) {
        if(readData[SITE_1][i] > 0x7E)
            break;
        std::cout << (char)readData[SITE_1][i];
    }
    std::cout << std::endl;

    Cosmos::MicroSecDelay::wait(i2cBusDly);
}
void VI100Sharkfin::SharkfinRelay(StringS group_name, StringS relay_name, RLY_STATE state)
{
    StringS cmd = cmdArr[GROUP_SET] + " " + group_name;
    if (showLog)
        std::cout << "DBG: SharkfinGroupSet " << cmd << std::endl;

    UnsignedS1D RelayData;
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
    
    cmd = cmdArr[RLY_ADD] + " " + rlyStateArr[state] + "," + relay_name;
    if (showLog)
        std::cout << "DBG: SharkfinRelay " << cmd << std::endl;
        
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}

void VI100Sharkfin::SharkfinPCurrent(StringS stateName)
{
    UnsignedS1D RelayData;
    StringS cmd = cmdArr[PCURRENT] + " " + stateName;
    if (showLog)
        std::cout << "DBG: SharkfinPCurrent " << cmd << std::endl;
        
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}

void VI100Sharkfin::SharkfinNCurrent(StringS stateName)
{
    UnsignedS1D RelayData;
    StringS cmd = cmdArr[NCURRENT] + " " + stateName;
    if (showLog)
        std::cout << "DBG: SharkfinNCurrent " << cmd << std::endl;
        
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}

void VI100Sharkfin::SharkfinScopeTrg(StringS delaytime)
{
    UnsignedS1D RelayData;
    StringS cmd = cmdArr[SCOPE_TRG] + " " + delaytime;
    if (showLog)
        std::cout << "DBG: SharkfinScopeTrg " << cmd << std::endl;
        
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}

// This API controls U58 and U59 of Sharkfin circuit.
// First number controls U58 and the second number controls U59.
// OUTx: 1 2 3 4  5  6  7   8
// Bity: 1 2 4 8 16 32 64 128
void VI100Sharkfin::SharkfinSPI2(StringS spi2)
{
    UnsignedS1D RelayData;
    StringS cmd = cmdArr[SPI2] + " " + spi2;
    if (showLog)
        std::cout << "DBG: SharkfinSPI2 " << cmd << std::endl;
        
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}

void VI100Sharkfin::SharkfinRelayClear()
{
    UnsignedS1D RelayData;
    StringS cmd = cmdArr[RLY_CLEAR];
    if (showLog)
        std::cout << "DBG: SharkfinRelayClear " << cmd << std::endl;
        
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}

void VI100Sharkfin::SharkfinRelayClearAll()
{
    UnsignedS1D RelayData;
    StringS cmd = cmdArr[RLY_CLEAR_ALL];
    if (showLog)
        std::cout << "DBG: SharkfinRelayClearAll " << cmd << std::endl;
        
    SYS.WriteDUTBus(i2cPin, i2cAddr, StringStoUnsignedS1D(RelayData, cmd));
    Cosmos::MicroSecDelay::wait(i2cBusDly);
}
