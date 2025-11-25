
#include "LbSupport.h"
#include "UnisonDiagnosticDrivers.h"
#include "UnisonDriverDiag.h"
#include "vs1khdw.h"
#include "VS1KCheckerInternal.h"
#include <cmath>
#include <sstream>
#include "DiagCommonSupport.h"             // for WriteSVArray
#include "DcvDlogControl.h"

#include "genericDlog.h"
#include "testerbus/manager/TesterBusIf.h"

#include "dev/DcvApiDiagSupport.h"
#include <stdarg.h>


using namespace LTXC;
using namespace UTL;
using namespace DCV;
using namespace DCVAPI;

using namespace std;





static UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

void VS1K_CHECKER::SetupChecker()
{
   	bool tmpBool = false;
    	if(DiagSupportAPI::GetCharParameter("EnableAllTests", tmpBool)) EnableAllTests= tmpBool;
    		else	EnableAllTests= false;
    	tmpBool = false;
    	if(DiagSupportAPI::GetCharParameter("EnableInternalSupplyTests", tmpBool)) EnableInternalSupplyTests= tmpBool;
    	 	else	EnableInternalSupplyTests= false;
    	tmpBool = false;
    	if(DiagSupportAPI::GetCharParameter("EnableISinkTest", tmpBool))  EnableISinkTest= tmpBool;
			else	 EnableISinkTest= false;
    	tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableDigitalTests", tmpBool))   EnableDigitalTests= tmpBool;
    	   	else	  EnableDigitalTests= false;
       	tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableVProgIProgTest", tmpBool))  EnableVProgIProgTest= tmpBool;
        	else	 EnableVProgIProgTest= false;
        tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableSweepVProgTest", tmpBool))  EnableSweepVProgTest= tmpBool;
           	else	 EnableSweepVProgTest= false;
       	tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableSourceVRangesTest", tmpBool))  EnableSourceVRangesTest= tmpBool;
         	else	 EnableSourceVRangesTest= false;
        tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableSourceBandwidthRisetimeTest", tmpBool))  EnableSourceBandwidthRisetimeTest= tmpBool;
			else	 EnableSourceBandwidthRisetimeTest= false;
        tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableSourceBandwidthFalltimeTest", tmpBool))  EnableSourceBandwidthFalltimeTest= tmpBool;
          	else	 EnableSourceBandwidthFalltimeTest= false;
        tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableIClampEnableTest", tmpBool))  EnableIClampEnableTest= tmpBool;
           	else	 EnableIClampEnableTest= false;
        tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableIClampGainTest", tmpBool))  EnableIClampGainTest= tmpBool;
           	else	 EnableIClampGainTest= false;
      	tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableCurrentMeasurementTest", tmpBool))  EnableCurrentMeasurementTest= tmpBool;
        	else	 EnableCurrentMeasurementTest= false;
        tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableCurrentRangesTest", tmpBool))  EnableCurrentRangesTest= tmpBool;
           	else	 EnableCurrentRangesTest= false;
       	tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableLoopbackSourceAndVoltmeterTest", tmpBool))  EnableLoopbackSourceAndVoltmeterTest= tmpBool;
         	else	 EnableLoopbackSourceAndVoltmeterTest= false;
        tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableSmallVoltagesTest", tmpBool))  EnableSmallVoltagesTest= tmpBool;
			else	 EnableSmallVoltagesTest= false;
        tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableEnergyTests", tmpBool))  EnableEnergyTests= tmpBool;
          	else	 EnableEnergyTests= false;
        tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableDutI0AltVIChk", tmpBool))  EnableDutI0AltVIChk= tmpBool;
           	else	 EnableDutI0AltVIChk= false;
        tmpBool = false;
        if(DiagSupportAPI::GetCharParameter("EnableDutIOHVInterconnectChk", tmpBool))  EnableDutIOHVInterconnectChk= tmpBool;
           	else	 EnableDutIOHVInterconnectChk= false;

}

std::string VS1K_CHECKER::oviPinName (int vs1kSlot)
{
    //  For example: Slot2_VI_1
    int slotsPerCage, oviSlot;

    Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
    slotsPerCage = xlator.getMaxLogicalSlotsPerCage();

    oviSlot = ((vs1kSlot / slotsPerCage) * 32) + 2;
	
    std::stringstream strm;
    strm << "Slot" << oviSlot << "_VI_1";
    return strm.str();
}

// Initiaize Static properties
LB_TYPE VS1K_CHECKER::CurrentLoadBoardType = LB_NONE;

VS1K_CHECKER::VS1K_CHECKER ()
{
}

bool VS1K_CHECKER::Checker(UINT slot)
{
    bool dlogPassed = true;

    //_GetUserSelections();

    // Ignore all cal factors (use nominal values) - 
    // FROG we need to set the flag in both VIDIAG and VS1Khdw because there are 2 copies - Eventually, we need to convert all driver calls to VIDIAG calls 
    VIDIAG.SetDebug(VS1K_DEBUG_CAL_BYPASS_FV | VS1K_DEBUG_CAL_BYPASS_MV | VS1K_DEBUG_CAL_BYPASS_MI, true);

    // This is a bitmask of all the channels to test.  If there's a menu
    // option to select/deselect channels, this can be set accordingly.  It
    // gets passed to all of the channel-based tests.
    USHORT chan_list = 0xFF;

    if(SelectedChan !=0)
    {
        chan_list &= 1 << (SelectedChan - 1);
    }

    // Bulk should be off to start with
    VIDIAG.PowerBulkSupply(slot, false);

    if( EnableAllTests || EnableDigitalTests) dlogPassed &= Digital_Checks(slot, chan_list);

    // That destroyed a bunch of stuff, so we'll reset the board before continuing.
    // Keep the current sinks off for now
    VIDIAG.ResetSlot(slot, true, false);

    if( EnableAllTests || EnableInternalSupplyTests) dlogPassed &= Internal_Supply_Checks(slot, chan_list);

    if( EnableAllTests || EnableISinkTest ) dlogPassed &= Load_and_Cal_Checks(slot, chan_list);

    // That destroyed a bunch of stuff, so we'll reset the board before continuing
    VIDIAG.ResetSlot(slot, true, true);

    dlogPassed &= Bulk_Supply_Checks(slot, chan_list);

    dlogPassed &= Source_Checks(slot, chan_list);

    // Bulk should be fully up for the remaining tests
    VIDIAG.SetBulkSupply(slot, VS1K_BULK_FULL_SCALE_V, VS1K_BULK_FULL_SCALE_I);
    VIDIAG.PowerBulkSupply(slot, true);

    dlogPassed &= Ammeter_Checks(slot, chan_list);

    dlogPassed &= Loopback_Tests(slot, chan_list);

    if( EnableAllTests || EnableEnergyTests) dlogPassed &= Energy_Tests(slot, chan_list);

    if( EnableAllTests || EnableDutI0AltVIChk || EnableDutIOHVInterconnectChk) dlogPassed &= DUTIO_Tests(slot, chan_list);

    VIDIAG.SetBulkSupply(slot, 0.0, 0.0);
    VIDIAG.PowerBulkSupply(slot, false);

    return(dlogPassed);
}


bool VS1K_CHECKER::Digital_Checks(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;

    dlogPassed &= ID_Prom(slot);
    dlogPassed &= FPGA_Rev(slot);
    dlogPassed &= Temperature_Check(slot);
    dlogPassed &= Databus_Uniqueness(slot);
    dlogPassed &= Reset_Test(slot);
    dlogPassed &= AddressBus_Uniqueness(slot, chan_list);
    dlogPassed &= Bulk_Interlock(slot);
    dlogPassed &= Cable_Interlocks(slot);
    dlogPassed &= DUT_Site_On(slot);
    dlogPassed &= Channel_DAC_Uniqueness(slot, chan_list);
    dlogPassed &= Temperature_Sensor(slot, chan_list);

    return(dlogPassed);
    
}


bool VS1K_CHECKER::ID_Prom(UINT slot)
{
    bool dlogPassed = true;

    const UINT id = 1309;
   
    const int testID = 100;
    DCV::GenericDlog::DLogTestTitle("ID Prom Chk");

    UINT board_id = VIDIAG.ReadRegister(slot, 0, SYS0_BOARD_ID);
    dlogPassed &= DCV::GenericDlog::DLog(testID, slot, 0, board_id, id, id, id, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Board ID from register");

    // We already have the ID from the eeprom stashed away, so just use that.
    //FROG need a way to get board ID out of eeprom
    //boardnum = _VS1K_GetBoardNum(slot)
    //    // FROG test_value integer(vs1k_boardids[boardnum]) lo id hi id comment "Board ID from eeprom" orinto failflag
    
    return(dlogPassed);

}


bool VS1K_CHECKER::FPGA_Rev(UINT slot)
{
    const int testID = 100;
    DCV::GenericDlog::DLogTestTitle("FPGA Rev Chk");

    UINT rev = (VIDIAG.ReadRegister(slot, 0, SYS1_FWREV_EE) & 0xFF00) >> 8;

    // Expect a minimum of rev E, since FPGA revs A-D were used on VS1K rev A
    // SPR154164: Bump the minimum to 0x10 since rev E causes databus errors
    bool dlogPassed = DCV::GenericDlog::DLog(testID, slot, 0, rev, 0x10, 0x10, 0xFF, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "FPGA_Rev");

    return(dlogPassed);

}

bool VS1K_CHECKER::Temperature_Check(UINT slot)
{

    double temp;
    USHORT channel;
    bool dlogPassed = true;

    const double temp_limit_exp = 25.0;
    const double temp_limit_low = 20.0;
    const double temp_limit_high = 40.0;

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Temperature Chk");

    UINT temp_init = VIDIAG.InitTemperatureSensors(slot, VS1K_TEMPERATURE_LIMIT_MIN, VS1K_TEMPERATURE_LIMIT_MAX) ? 1 : 0;

    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, temp_init, 1, 1, 1, 
                                         DLOG_SCALE_NONE, DLOG_UNIT_INT, "Temperature Sensor Init");

    temp = VIDIAG.ReadBoardTemperature(slot);
    DcvDlogControl::SetStdfEnable(false);
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, temp, temp_limit_exp, temp_limit_low, 
                             temp_limit_high, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE,
                             "Board Temperature");
    DcvDlogControl::SetStdfEnable(true);
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, temp, temp_limit_exp, 0.0, 
                             60.0, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE,
                             "Board Temperature");

    for (channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
      temp = VIDIAG.ReadChannelTemperature(slot, channel);
      DcvDlogControl::SetStdfEnable(false);
      dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel, temp, temp_limit_exp, temp_limit_low, temp_limit_high, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, "Channel Temperature");
      DcvDlogControl::SetStdfEnable(true);
      dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel, temp, temp_limit_exp, 0.0, 60.0, DLOG_SCALE_NONE, DLOG_UNIT_DEGREE, "Channel Temperature");
    }

    return(dlogPassed);

}

bool VS1K_CHECKER::Databus_Uniqueness(UINT slot)
{
    UINT reglist[3] = {CH_REL_MEAS_HI_LO, CH_MV_FILTER, CH_REL_GUARDS};
    UINT numbits[3] = {16, 8, 16};
    UINT reg, maxbit, data, readback;
    int i;
    char teststr[50];
    bool dlogPassed = true;

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Databus Uniqueness Chk");
    
    for (i = 0; i < 3; i++) {
        reg = reglist[i];
        maxbit = 1 << (numbits[i] - 1);
        for (data = 1; data <= maxbit; data <<= 1) {
            VIDIAG.WriteRegister(slot, 0, reg, data);
            readback = VIDIAG.ReadRegister(slot, 0, reg);
            sprintf(teststr, "Register 0x%4x, Data = 0x%4x", reg, data);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, readback, data, data, data, 
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);
        }
    }
        
    return(dlogPassed);
        
}  

bool VS1K_CHECKER::Reset_Test(UINT slot)
{
    char teststr[50];
    bool dlogPassed = true;

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Reset Chk");

    // Write some data into 3 regs, one on FPGA, one on each CPLD
    VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_HI_LO, 0x5A5A);
    VIDIAG.WriteRegister(slot, 0, CH_MV_FILTER, 0x5A5A);
    VIDIAG.WriteRegister(slot, 0, CH_REL_GUARDS, 0x5A5A);

    UINT data = VIDIAG.ReadRegister(slot, 0, CH_REL_MEAS_HI_LO);
    sprintf(teststr, "Pre-reset, Register 0x%4x", CH_REL_MEAS_HI_LO);
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, data, 
                                         0x5A5A, 0x5A5A, 0x5A5A, 
                                         DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

    data = VIDIAG.ReadRegister(slot, 0, CH_MV_FILTER);
    sprintf(teststr, "Pre-reset, Register 0x%4x", CH_MV_FILTER);
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, data, 
                                         0x5A, 0x5A, 0x5A,  // 8 bits
                                         DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

    data = VIDIAG.ReadRegister(slot, 0, CH_REL_GUARDS);
    sprintf(teststr, "Pre-reset, Register 0x%4x", CH_REL_GUARDS);
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, data, 
                                         0x5A5A, 0x5A5A, 0x5A5A, 
                                         DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

    // Reset
    VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, 0x1);
 
    data = VIDIAG.ReadRegister(slot, 0, CH_REL_MEAS_HI_LO);
    sprintf(teststr, "Post-reset, Register 0x%4x", CH_REL_MEAS_HI_LO);
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, data, 0, 0, 0, 
                                         DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

    data = VIDIAG.ReadRegister(slot, 0, CH_MV_FILTER);
    sprintf(teststr, "Post-reset, Register 0x%4x", CH_MV_FILTER);
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, data, 0, 0, 0, 
                                         DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

    data = VIDIAG.ReadRegister(slot, 0, CH_REL_GUARDS);
    sprintf(teststr, "Post-reset, Register 0x%4x", CH_REL_GUARDS);
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, data, 0, 0, 0, 
                                         DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

    return(dlogPassed);

}


bool VS1K_CHECKER::AddressBus_Uniqueness(UINT slot, USHORT chan_list)
{
    UINT i, addr, dummy, readback, channel;
    char str[50];
    bool dlogPassed = true;

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Address Bus Uniqueness Chk");

    // Test the board addressing
    for ( i = 0; i <= 8; i++) {
        
        addr = 1 << i;
        
        // Read the register back
        dummy = VIDIAG.ReadRegister(slot, 0, addr);
        readback = VIDIAG.ReadRegister(slot, 0, ADDRESS_INTEGRITY);
        
        readback = readback & 0x1FF;   // Keep just the intra board address bits
        
        sprintf(str, "Board addressing, address 0x%4x", addr);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, readback, addr, addr, addr, 
                                             DLOG_SCALE_NONE, DLOG_UNIT_HEX16, str);
    }
    
    // Test the channel addressing.  We do this for all channels, not just the
    // ones passed in, in case there is an addressing problem.
    for ( channel = 1; channel <= VS1K_NUM_CHANNELS; channel++)
        if (chan_list & (1 << (channel - 1))) {
            VIDIAG.WriteRegister(slot, channel, CHN_MV_INPUT_MUX, channel-1);
        }
    
    for ( channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {
            readback = VIDIAG.ReadRegister(slot, channel, CHN_MV_INPUT_MUX);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, readback, channel-1, channel-1, channel-1, 
                                                 DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Channel addressing");
        }
    }
    
    return(dlogPassed);
    
}

bool VS1K_CHECKER::Bulk_Interlock(UINT slot)
{
    bool dlogPassed = true;

    const int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Bulk Interlock Chk");

    UINT readback = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
    UINT interlock = (readback & BULK_INTERLOCK) ? 1 : 0;
    
    dlogPassed &= DCV::GenericDlog::DLog(testID, slot, 0, interlock, 1, 1, 1, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Bulk Interlock");

    return(dlogPassed);

}

bool VS1K_CHECKER::Cable_Interlocks(UINT slot)
{
    bool dlogPassed = true;

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Cable Interlock Chk");

    // Check the state of the bit depending on whether or not a loadboard is
    // present.  Note that at the moment, this runs with loadboard removed,
    // so the bits will be low.  The interconnect checker, which runs with
    // loadboard present, will test that the bits get set.
    UINT loadboard = 0;

    UINT readback = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
    UINT interlock1 = (readback & INTERLOCK_CBL1) ? 1 : 0;
    UINT interlock2 = (readback & INTERLOCK_CBL2) ? 1 : 0;
    
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, interlock1, loadboard, loadboard, loadboard, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Cable Interlock 1");
    dlogPassed &= DCV::GenericDlog::DLog(testID, slot, 0, interlock2, loadboard, loadboard, loadboard, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Cable Interlock 2");

    return(dlogPassed);

}

bool VS1K_CHECKER::DUT_Site_On(UINT slot)
{
    bool dlogPassed = true;

    const int testID = 100;
    DCV::GenericDlog::DLogTestTitle("DUT Site On Chk");

    UINT readback = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
    UINT on = (readback & DUT_SITE_ON) ? 1 : 0;
    
    dlogPassed &= DCV::GenericDlog::DLog(testID, slot, 0, on, 1, 1, 1, DLOG_SCALE_NONE, DLOG_UNIT_INT, "DUT Site On");

    return(dlogPassed);

}

bool VS1K_CHECKER::Channel_DAC_Uniqueness(UINT slot, USHORT chan_list)
{
    UINT channel, readback;
    bool dlogPassed = true;

    DCV::GenericDlog::DLogTestTitle("Channel DAC Uniqueness Chk");

    for (channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
    
        if (chan_list & (1 << (channel - 1))) {
            VIDIAG.WriteChannelDACRaw(slot, channel, false, channel);
            VIDIAG.WriteChannelDACRaw(slot, channel, true, channel << 4);
        }
    }

    for (channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {

        if (chan_list & (1 << (channel - 1))) {
            int testID = 100;

            readback = VIDIAG.ReadChannelDACRaw(slot, channel, false);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, readback, channel, channel, channel, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "FV DAC");

            readback = VIDIAG.ReadChannelDACRaw(slot, channel, true);
            dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel, readback, channel<<4, channel<<4, channel<<4, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "ISink DAC");
        }
    }

    return(dlogPassed);

}

bool VS1K_CHECKER::Temperature_Sensor(UINT slot, USHORT chan_list)
{
    USHORT channel;
    char teststr[50];
    double current_temp;
    UINT bitmask, csr, faults;
    int temp_fault, safety_fault;
    bool dlogPassed = true;

    DCV::GenericDlog::DLogTestTitle("Temperature Sensor Chk");

    VIDIAG.ResetSlot(slot, false, false);

    // Note: the board sensor does not set any alarms.  Only check the channel sensors.
    for (channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {

        if (chan_list & (1 << (channel - 1))) {
            int testID = 100;

            // Be sure all bits are clear
            csr = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (csr & BOARD_TEMP_FAULT), 0, 0, 0, 
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Initial Temp Fault");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (csr & CTRL_SAFETY), 0, 0, 0,
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Initial Safety");
            faults = VIDIAG.ReadRegister(slot, 0, CH_TEMP_FAULT_STS);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, faults, 0, 0, 0, 
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Channel Temp Faults");

            // Measure ambient
            current_temp = VIDIAG.ReadChannelTemperature(slot, channel);

            // Set limit such that ambient is too high
            VIDIAG.SetAlarmTemperature(slot, channel, current_temp - 5.0, current_temp - 5.0);

            // Check bits
            csr = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
            sprintf(teststr, "Temp Fault");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, csr & BOARD_TEMP_FAULT, BOARD_TEMP_FAULT, BOARD_TEMP_FAULT, BOARD_TEMP_FAULT, 
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

            sprintf(teststr, "Safety Fault");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (csr & CTRL_SAFETY), CTRL_SAFETY, CTRL_SAFETY, CTRL_SAFETY, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);
            faults = VIDIAG.ReadRegister(slot, 0, CH_TEMP_FAULT_STS);

            bitmask = 1 << (channel - 1);
            sprintf(teststr, "Temp Fault");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, faults, bitmask, bitmask, bitmask, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

            // Raise the lower limit to clear the fault        
            VIDIAG.SetAlarmTemperature(slot, channel, current_temp + 5.0, current_temp + 5.0);
            // Check bits
            csr = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
            sprintf(teststr, "Temp Fault Clear");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (csr & BOARD_TEMP_FAULT), 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

            sprintf(teststr, "Safety Latched");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (csr & CTRL_SAFETY), CTRL_SAFETY, CTRL_SAFETY, CTRL_SAFETY, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

            faults = VIDIAG.ReadRegister(slot, 0, CH_TEMP_FAULT_STS);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, faults, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Channel Temp Faults");

            // Clear the safety bit
            VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
            DelayMan->Wait(10e-3);
            csr = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
            sprintf(teststr, "Safety Cleared");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, csr & CTRL_SAFETY, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

            // Put the original limits back  
            VIDIAG.SetAlarmTemperature(slot, channel, VS1K_TEMPERATURE_LIMIT_MIN, VS1K_TEMPERATURE_LIMIT_MAX);
        }

    }

    return(dlogPassed);
}



bool VS1K_CHECKER::Internal_Supply_Checks(UINT slot, USHORT chan_list)
{

    bool dlogPassed = true;

    dlogPassed &= Measure_Ground(slot, chan_list);
    dlogPassed &= Measure_VREFs(slot, chan_list);
    dlogPassed &= Measure_Supplies(slot, chan_list);

    return(dlogPassed);

}

bool VS1K_CHECKER::Measure_Ground(UINT slot, USHORT chan_list)
{
    USHORT channel;
    bool dlogPassed = true;
    UINT slot_ary[VS1K_NUM_CHANNELS];
    UINT chan_ary[VS1K_NUM_CHANNELS];
    UINT sample_ary[VS1K_NUM_CHANNELS];
    int ary_idx;
    UnsignedS1D slotS1D( VS1K_NUM_CHANNELS), chanS1D( VS1K_NUM_CHANNELS), samplesS1D( VS1K_NUM_CHANNELS);

    const UINT samples = 32;
    const double lo_lim = -100e-3;
    const double hi_lim = 100e-3;
    const double timeout = 500e-3;  // arbitrarily large

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Measure Ground Chk");

    // Set up all 8 channels for measurement
    ary_idx = 0;
    for (channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {
            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_GND);
            VIDIAG.SetMeasureVChannel(slot, channel, 100.0, samples);
            slotS1D[ary_idx] = slot_ary[ary_idx] = slot;
            chanS1D[ary_idx] = chan_ary[ary_idx] = channel;
            samplesS1D[ary_idx] = sample_ary[ary_idx] = samples;
            ary_idx++;
        }
    }
    slotS1D.Resize(ary_idx, SV_CONTENT_KEEP);
    chanS1D.Resize(ary_idx, SV_CONTENT_KEEP);
    samplesS1D.Resize(ary_idx, SV_CONTENT_KEEP);

    // Measure, with filter
    VIDIAG.SetMeasureFilterChannels(slotS1D, chanS1D, VI_FILTER_LOW_PASS);

    VIDIAG.StartMeasureChannels(slotS1D, chanS1D, samplesS1D, VI_MEASURE_V);
    bool timedout = VIDIAG.WaitForMeasureDone(slotS1D, chanS1D, VI_MEASURE_V, timeout);
    for (int i = 0; i < ary_idx; i++) {
        double value = VIDIAG.ReadMeasureAverageChannel(slot, chan_ary[i], VI_MEASURE_V, samples, 100.0);
        dlogPassed &= DCV::GenericDlog::DLog(testID, slot, chan_ary[i], value, 0.0, lo_lim, hi_lim, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Ground, with filter");
    }

    // Measure, no filter
    VIDIAG.SetMeasureFilterChannels(slotS1D, chanS1D, VI_FILTER_BYPASS);

    VIDIAG.StartMeasureChannels(slotS1D, chanS1D, samplesS1D, VI_MEASURE_V);
    timedout = VIDIAG.WaitForMeasureDone(slotS1D, chanS1D, VI_MEASURE_V, timeout);

    testID++;

    for (int i = 0; i < ary_idx; i++) {
        double value = VIDIAG.ReadMeasureAverageChannel(slot, chan_ary[i], VI_MEASURE_V, samples, 100.0);
        dlogPassed &= DCV::GenericDlog::DLog(testID, slot, chan_ary[i], value, 0.0, lo_lim, hi_lim, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Ground, no filter");
    }

    return(dlogPassed);

}


bool VS1K_CHECKER::Measure_VREFs(UINT slot, USHORT chan_list)
{
    USHORT channel;
    bool dlogPassed = true;
    UINT slot_ary[VS1K_NUM_CHANNELS];
    UINT chan_ary[VS1K_NUM_CHANNELS];
    UINT sample_ary[VS1K_NUM_CHANNELS];
    int ary_idx;
    UnsignedS1D slotS1D( VS1K_NUM_CHANNELS), chanS1D( VS1K_NUM_CHANNELS), samplesS1D( VS1K_NUM_CHANNELS);
    char str[50];
    
    const double vrefs[] = { 4.096, 3.3 };
    const UINT vrefmuxinputs[] = { VM_MUX_M_4V, VM_MUX_M_3V3 };
    
    const UINT samples = 32;
    const double lo_pct = 0.95;
    const double hi_pct = 1.05;
    const double timeout = 500e-3;  // arbitrarily large
    
    int testID;
    DCV::GenericDlog::DLogTestTitle("Measure VREFs Chk");
    
    for (int vidx = 0; vidx < 2; vidx++) {
        
        double lo_lim = vrefs[vidx] * lo_pct;
        double hi_lim = vrefs[vidx] * hi_pct;
        
        // Set up all 8 channels for measurement
        ary_idx = 0;
        for (channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
            if (chan_list & (1 << (channel - 1))) {
                VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, vrefmuxinputs[vidx]);
                VIDIAG.SetMeasureVChannel(slot, channel, 1000.0, samples);
                slotS1D[ary_idx] = slot_ary[ary_idx] = slot;
                chanS1D[ary_idx] = chan_ary[ary_idx] = channel;
                samplesS1D[ary_idx] = sample_ary[ary_idx] = samples;
                ary_idx++;
            }
        }
        slotS1D.Resize(ary_idx, SV_CONTENT_KEEP);
        chanS1D.Resize(ary_idx, SV_CONTENT_KEEP);
        samplesS1D.Resize(ary_idx, SV_CONTENT_KEEP);
        
        // Measure, with filter
        VIDIAG.SetMeasureFilterChannels(slotS1D, chanS1D, VI_FILTER_LOW_PASS);

        VIDIAG.StartMeasureChannels(slotS1D, chanS1D, samplesS1D, VI_MEASURE_V);
        bool timedout = VIDIAG.WaitForMeasureDone(slotS1D, chanS1D, VI_MEASURE_V, timeout);

        // Datalog Measure, with filter
        testID = 100 + vidx;
        for (int i = 0; i < ary_idx; i++) {
            double value = VIDIAG.ReadMeasureAverageChannel(slot, chan_ary[i], VI_MEASURE_V, samples, 1000.0) / -100;
            sprintf(str, "%gV, with filter", vrefs[vidx]);
            dlogPassed &= DCV::GenericDlog::DLog(testID, slot, chan_ary[i], value, vrefs[vidx], lo_lim, hi_lim, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
        }
        
        // Measure, no filter
        VIDIAG.SetMeasureFilterChannels(slotS1D, chanS1D, VI_FILTER_BYPASS);

        VIDIAG.StartMeasureChannels(slotS1D, chanS1D, samplesS1D, VI_MEASURE_V);
        timedout = VIDIAG.WaitForMeasureDone(slotS1D, chanS1D, VI_MEASURE_V, timeout);

        // Datalog Measure, no filter
        testID = 200 + vidx;
        for (int i = 0; i < ary_idx; i++) {
            double value = VIDIAG.ReadMeasureAverageChannel(slot, chan_ary[i], VI_MEASURE_V, samples, 1000.0) / -100;
            sprintf(str, "%gV, no filter", vrefs[vidx]);
            dlogPassed &= DCV::GenericDlog::DLog(testID, slot, chan_ary[i], value, vrefs[vidx], lo_lim, hi_lim, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
        }
    }

    return(dlogPassed);

}


bool VS1K_CHECKER::Measure_Supplies(UINT slot, USHORT chan_list)
{
    USHORT channel;
    bool dlogPassed = true;
    
    const UINT samples = 32;
    const double lo_pct = 0.95;
    const double hi_pct = 1.05;
    const double timeout = 500e-3;  // arbitrarily large

    double direct_2_values[] = { 12, 15, -15, -20 };
    const char* direct_2_names[] = { "+12V", "+15V", "-15V", "-20V" };
    double direct_values[] = { 3.3, 5, 5, -5, 1.8, 2.5, 5, 1.2 };
    const char* direct_names[] = { "+3.3V", "+5V", "+5V_A", "-5V_A", "+1.8V", "+2.5V", "VREF_5V", "+1.2V"};

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Measure Supplies Chk");
    
    // This test ignores chan_list, since different supplies are connected to meter inputs
    // on different channels.
    UINT slot_ary[] = { slot, slot, slot, slot, slot, slot, slot, slot };
    UINT chan_ary[] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    UINT sample_ary[] = { samples, samples, samples, samples, samples, samples, samples, samples };
    UnsignedS1D slotS1D( slot_ary), chanS1D( chan_ary), samplesS1D( sample_ary);
    
    // Run these with filter bypassed
    VIDIAG.SetMeasureFilterChannels(slotS1D, chanS1D, VI_FILTER_LOW_PASS);

    // First we do the supplies on the "DIRECT/2" inputs, only the first 4 channels
    int num_chans = 4;

    for (channel = 1; channel <= num_chans; channel++) {
        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_DIRECT_2, VM_MUX_M_GND);
        VIDIAG.SetMeasureVChannel(slot, channel, 1000.0, samples);
    }

    VIDIAG.StartMeasureChannels(slotS1D, chanS1D, samplesS1D, VI_MEASURE_V);
    bool timedout = VIDIAG.WaitForMeasureDone(slotS1D, chanS1D, VI_MEASURE_V, timeout);

    // DIRECT/2 inputs are 50V full scale
    for (int i = 0; i < num_chans; i++) {
        double value = VIDIAG.ReadMeasureAverageChannel(slot, chan_ary[i], VI_MEASURE_V, samples, 1000.0) / 50;
        double lo_lim = direct_2_values[i] * lo_pct;
        double hi_lim = direct_2_values[i] * hi_pct;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, chan_ary[i], value, 
                                             direct_2_values[i], 
                                             lo_lim > 0 ? lo_lim : hi_lim, 
                                             hi_lim > 0 ? hi_lim : lo_lim, 
                                             DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                                             direct_2_names[i]);
    }

    // Now do the supplies on the "DIRECT" inputs, all 8 channels
    num_chans = 8;

    for (channel = 1; channel <= 8; channel++) {
        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_DIRECT, VM_MUX_M_GND);
        VIDIAG.SetMeasureVChannel(slot, channel, 1000.0, samples);
    }

    VIDIAG.StartMeasureChannels(slotS1D, chanS1D, samplesS1D, VI_MEASURE_V);
    timedout = VIDIAG.WaitForMeasureDone(slotS1D, chanS1D, VI_MEASURE_V, timeout);

    // DIRECT inputs are 10V full scale
    for (int i = 0; i < num_chans; i++) {
        double value = VIDIAG.ReadMeasureAverageChannel(slot, chan_ary[i], VI_MEASURE_V, samples, 1000.0) / 100;
        double lo_lim = direct_values[i] * lo_pct;
        double hi_lim = direct_values[i] * hi_pct;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, chan_ary[i], value, 
                                             direct_values[i], 
                                             lo_lim > 0 ? lo_lim : hi_lim, 
                                             hi_lim > 0 ? hi_lim : lo_lim, 
                                             DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                                             direct_names[i]);
    }

    return(dlogPassed);

}


bool VS1K_CHECKER::Load_and_Cal_Checks(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;

    dlogPassed &= ISink_Test(slot);

    return(dlogPassed);
}

bool VS1K_CHECKER::ISink_Test(UINT slot)
{

    // Note, used to have 0.0125 but it's right at the pinch-off point, so we skip it
    double rawcurrents[] = { 0.0025, 0.005, 0.025, 0.05, 0.125, 0.25, 0.5, 1.0 };
    int num_rawcurrents = sizeof(rawcurrents)/sizeof(double);
    double ranges[] = { 400e-6, 40e-3 };
    int num_ranges = sizeof(ranges)/sizeof(double);
    char str[50];
    bool dlogPassed = true;

    const double lo_tol = 0.7;
    const double hi_tol = 1.3;

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Calibration ISink Chk");

    // Shut the channel current sinks off
    VIDIAG.ResetSlot(slot, true, false);

    // FROG check to be sure it's in the same crate - Fixed BJH
    std::string ovipin_name = oviPinName(slot);
    PinML ovipin(ovipin_name.c_str());

    if (!ovipin.Valid()){
        DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
			"OVI Pin Not Found, ","Skipping to next test" );
        dlogPassed = false;
        return(dlogPassed);
    }
    VI.Gate(ovipin, VI_GATE_OFF_LOZ);

    // FROG Can we just use the first pin? Think so
    PinML vs1kpin = _GetPinForSlotChannel(slot, 1); // get first pin for slot

    // connect ovi chan 1 to cal bus
    // connect ovi chan 1 board  ground sense    

    SYS.Connect (vs1kpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                 ovipin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
    VI.ConnectDZ(ovipin, VI_MODE_LOCAL);

    // Connect VS1K to calbus -- FROG should be able to remove this, but can't
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_HI_TO_ISINK | CAL_LO_TO_GND);
    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);

    // gate ovi chan 1 on
    VI.Gate(ovipin, VI_GATE_ON);

    for (int ri = 0; ri < num_ranges; ri++) {
    
        double range = ranges[ri];
 
        // There is an offset of 1.25% of range, below which the current is zero.
        // Note, in the Cadence checker we scale the current, but in Unison this is done
        // when programming the isink, so it's not necessary here.
        double zeropoint = range * 0.0125;
        double zerovalue = range * 0.01;  // arbitrarily set to 1%
       
        for (int ci = 0; ci < num_rawcurrents; ci++) {

            double current = rawcurrents[ci] * range;
            double ovicurrent = current * 1.2;
            double mincurrent, maxcurrent, expcurrent;

            // set ovi chan 1 to fv 0v measure i max ovicurrent clamp imax ovicurrent imin -1.0 * ovicurrent
            VI.Force(ovipin, VI_FORCE_V, 0, 16, ovicurrent, ovicurrent, ovicurrent*-1, UTL_VOID);

            if (current <= zeropoint) {
                expcurrent = 0.0;
                mincurrent = zerovalue * -1;
                maxcurrent = zerovalue;
            }
            else {
                expcurrent = current;
                mincurrent = expcurrent * lo_tol;
                maxcurrent = expcurrent * hi_tol;
            }

            VIDIAG.SetCalISink(slot, current, range);
            DelayMan->Wait(100e-3);

            //Measure on ovi
            // measure ovi i on chan 1 average 100 sampled every 10us into result
            FloatM1D Result;
            FloatM SimValue(expcurrent);
            VI.SetMeasureIRange(ovipin, FloatM(expcurrent));
            VI.SetMeasureSamples(ovipin, 100);
            VI.SetMeasureDelay(ovipin, 10e-6);
            VI.MeasureIAverage(ovipin, Result, SimValue);

            double avg;
            avg = Result[SITE_1][0];
            sprintf(str, "Range: %g, Current %g", range, current);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, avg, expcurrent, mincurrent, maxcurrent, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
        }
    }

    //gate ovi chan 1 off
    //disconnect ovi chan 1 from cal bus
    VI.Gate(ovipin, VI_GATE_OFF_LOZ);

    SYS.Disconnect (vs1kpin, ovipin);
    VI.Disconnect(ovipin);

    // Shut cal isink off, remove from calbus
    VIDIAG.SetCalISink(slot, 0.0, 40e-3);
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_OPEN);  // FROG remove after test real connect

    return(dlogPassed);

}



bool VS1K_CHECKER::Bulk_Supply_Checks(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;

    if( EnableAllTests) dlogPassed &= Bulk_Ref(slot);
    if( EnableAllTests || EnableVProgIProgTest) dlogPassed &= VProg_IProg(slot);
    if( EnableAllTests) dlogPassed &= Bulk_HVEN(slot);
    if( EnableAllTests || EnableSweepVProgTest) dlogPassed &= Sweep_VProg(slot);

    return(dlogPassed);
}


bool VS1K_CHECKER::Bulk_Ref(UINT slot)
{
    FloatS vprog, iprog, vmon, imon, ref;

    const int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Bulk Ref Chk");

    VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);
    
    bool dlogPassed = DCV::GenericDlog::DLog(testID, slot, 0, ref, 10.0, 9.0, 11.0, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Bulk 10V Reference");
 
    return(dlogPassed);

}

bool VS1K_CHECKER::VProg_IProg(UINT slot)
{
    FloatS vprog, iprog, vmon, imon, ref;
    char str[30];
    bool dlogPassed = true;

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("VProg IProg Chk");

    const double lo_zero = -3.1;
    const double hi_zero = 3.1;
    const double vmon_lo_zero = -10.0;
    double lo_tol = 0.9;
    double hi_tol = 1.1;

    // Make sure bulk supply is off for these tests
    VIDIAG.PowerBulkSupply(slot, false);

    for (double idx = 0.0; idx <= 1.0; idx += 0.1) {
    
        double vbulk = VS1K_BULK_FULL_SCALE_V * idx;
        double ibulk = VS1K_BULK_FULL_SCALE_I * idx;
        
        VIDIAG.SetBulkSupply(slot, vbulk, ibulk);
        TIME.Wait(100e-3);
        
        VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);
        
        sprintf(str, "Vprog = %g", vbulk);

        // widen the tolerance at the top of the range
        if (idx == 1.0) {
            lo_tol *= 2;
            hi_tol *= 2;
        }

        double vprog_lo = vbulk * lo_tol;
        double vprog_hi = vbulk * hi_tol;
        double iprog_lo = ibulk * lo_tol;
        double iprog_hi = ibulk * hi_tol;

        if (vbulk == 0.0)
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vprog, 0.0, 
                                   lo_zero, hi_zero, 
                                   DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
        else
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vprog, vbulk, 
                                   vprog_lo, vprog_hi, 
                                   DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

        sprintf(str, "Iprog = %g", ibulk);

        if (ibulk == 0.0)
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, iprog, 0.0, 
                                   lo_zero*1e-3, hi_zero*1e-3, 
                                   DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
        else
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, iprog, ibulk, 
                                   iprog_lo, iprog_hi, 
                                   DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

        // vmon floats negative when bulk is off; imon should be zero
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vmon, 0.0, vmon_lo_zero, hi_zero, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "VMon");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, imon, 0.0, lo_zero*1e-2, hi_zero*1e-2, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "IMon");
    }        
 
    return(dlogPassed);

}

bool VS1K_CHECKER::Bulk_HVEN(UINT slot)
{

    FloatS vprog, iprog, vmon, imon, ref;
    bool dlogPassed = true;

    const double vbulk = 150.0;
    const double ibulk = 50.0e-3;
    const double lo_tol = 0.9;
    const double hi_tol = 1.1;

    const double bulk_imon_offset = VS1K_BULK_FULL_SCALE_I * 0.005;
    const double bulk_imon_pcterr = 0.015;

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Bulk HVEN Chk");

    // Program all channels to 0V, and set all ISinks to 0
    for (int channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        VIDIAG.ForceVChannel(slot, channel, 0.0, 100.0);
        VIDIAG.WriteChannelDAC(slot, channel, true, 0.0, 0.0);
    }         

    DelayMan->Wait(50e-3); // 50ms wait
       
    // Set VProg and IProg low
    VIDIAG.SetBulkSupply(slot, vbulk, ibulk);
    
    // Turn on bulk
    VIDIAG.PowerBulkSupply(slot, true);
    DelayMan->Wait(400e-3);
    
    // Check BulkOK
    UINT reg = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS) & BULK_OK;
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, reg, BULK_OK, BULK_OK, BULK_OK, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "BulkOK");
   
    // Take the measurements    
    VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);
    
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vprog, vbulk, vbulk*lo_tol, vbulk*hi_tol, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Vprog");
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, iprog, ibulk, ibulk*lo_tol, ibulk*hi_tol, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Iprog");
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vmon, vbulk, vbulk*lo_tol, vbulk*hi_tol, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Vmon");

    // Expected current due to the per-channel load
    // FROG experimentally determined, need to verify
    double imonexp = (vbulk / 1.5e6) * VS1K_NUM_CHANNELS;
    double imon_lo = imonexp - ((imonexp*bulk_imon_pcterr)+bulk_imon_offset);
    double imon_hi = imonexp + ((imonexp*bulk_imon_pcterr)+bulk_imon_offset);
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, imon, imonexp, imon_lo, imon_hi, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Imon");

    return(dlogPassed);

}

bool VS1K_CHECKER::Sweep_VProg(UINT slot)
{
    FloatS vprog, iprog, vmon, imon, ref;
    char str[30];
    bool dlogPassed = true;

    int testID = 100;
    DCV::GenericDlog::DLogTestTitle("Sweep VProg Chk");

    const double voltages[] = { 150, 250, 500, 750, 1000, 1100, 1200 };
    const int num_voltages = sizeof(voltages)/sizeof(double);
    const double ibulk = 50.0e-3;
    const double lo_tol = 0.9;
    const double hi_tol = 1.1;
    const double lo_zero = -1.0;
    const double hi_zero = 1.0;
    const double vmon_lo_zero = -10.0;

    const double bulk_imon_offset = VS1K_BULK_FULL_SCALE_I * 0.005;
    const double bulk_imon_pcterr = 0.015;

    // Program all channels to 0V, and set all ISinks to 0
    for (int channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        VIDIAG.ForceVChannel(slot, channel, 0.0, 100.0);
        VIDIAG.WriteChannelDAC(slot, channel, true, 0.0, 0.0);
    }         

    // Here we go, turn on the bulk, at zero volts
    VIDIAG.SetBulkSupply(slot, 0.0, ibulk);
    VIDIAG.PowerBulkSupply(slot, true);
    DelayMan->Wait(400e-3);

    for (int i = 0; i < num_voltages; i++) {  

        VIDIAG.SetBulkSupply(slot, voltages[i], ibulk);
        
        VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);

        double vprog_lo = voltages[i] * lo_tol;
        double vprog_hi = voltages[i] * hi_tol;
        double iprog_lo = ibulk * lo_tol;
        double iprog_hi = ibulk * hi_tol;
        double vmon_lo = voltages[i] * lo_tol;
        double vmon_hi = voltages[i] * hi_tol;

        sprintf(str, "Vprog = %g", voltages[i]);

        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vprog, voltages[i], 
                           vprog_lo, vprog_hi, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, iprog, ibulk, 
                           iprog_lo, iprog_hi, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "IProg");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vmon, voltages[i], 
                           vmon_lo, vmon_hi, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "VMon");

        double imonexp = (voltages[i] / 1.5e6) * VS1K_NUM_CHANNELS;
        double imon_lo = imonexp - ((imonexp*bulk_imon_pcterr)+bulk_imon_offset);
        double imon_hi = imonexp + ((imonexp*bulk_imon_pcterr)+bulk_imon_offset);


        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, imon, imonexp, 
                           imon_lo, imon_hi, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Imon");

    }        
 
    return(dlogPassed);

}



bool VS1K_CHECKER::Source_Checks(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;

    if( !EnableAllTests)
    {
        // Program all channels to 0V, and set all ISinks to 0
        for (int channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
            VIDIAG.ForceVChannel(slot, channel, 0.0, 100.0);
            VIDIAG.WriteChannelDAC(slot, channel, true, 0.0, 0.0);
        }         
    }

    VIDIAG.SetBulkSupply(slot, 150, 25.0e-3);
    VIDIAG.PowerBulkSupply(slot, true);
    DelayMan->Wait(400e-3);

    if( EnableAllTests || EnableSourceVRangesTest) dlogPassed &= Source_VRanges(slot, chan_list);

    VIDIAG.SetBulkSupply(slot, 150, 25.0e-3);
    VIDIAG.PowerBulkSupply(slot, true);
    DelayMan->Wait(400e-3);

    // Set all ISinks to default
    for (int channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
    }         
    DelayMan->Wait(20e-3);

    if( EnableAllTests) dlogPassed &= Meter_Filter(slot, chan_list);

    if( EnableAllTests) dlogPassed &= Source_Bandwidth_Settings(slot, chan_list);

    if( EnableAllTests) dlogPassed &= Integr_Out(slot, chan_list);

    VIDIAG.SetBulkSupply(slot, VS1K_BULK_DEFAULT_V, 25.0e-3);

    if( EnableAllTests || EnableSourceBandwidthRisetimeTest) dlogPassed &= Source_Bandwidth_RiseTime(slot, chan_list);
    if( EnableAllTests || EnableSourceBandwidthFalltimeTest) dlogPassed &= Source_Bandwidth_FallTime(slot, chan_list);

    VIDIAG.SetBulkSupply(slot, VS1K_BULK_DEFAULT_V, VS1K_BULK_DEFAULT_I);

    if( EnableAllTests || EnableIClampEnableTest) dlogPassed &= IClamp_Enable(slot, chan_list);
    if( EnableAllTests || EnableIClampGainTest) dlogPassed &= IClamp_Gain(slot, chan_list);

    return(dlogPassed);

}

bool VS1K_CHECKER::Source_VRanges(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;

    DCV::GenericDlog::DLogTestTitle("Source VRanges Chk");

    // Test some smaller voltages
    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 100;

            dlogPassed &= _Test_One_Voltage(slot, channel, 0.0, 100.0, true, 100.0, false, testID);
            dlogPassed &= _Test_One_Voltage(slot, channel, 90.0, 100.0, true, 100.0, false, testID);
            dlogPassed &= _Test_One_Voltage(slot, channel, 100.0, 100.0, true, 200.0, false, testID);
        }
    }

    // Crank the bulk and test higher voltages
    VIDIAG.SetBulkSupply(slot, 1100.0, 25.0e-3);
    
    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 200;

            dlogPassed &= _Test_One_Voltage(slot, channel, 250.0, 1000.0, true, 500.0, false, testID);
            dlogPassed &= _Test_One_Voltage(slot, channel, 1000.0, 1000.0, true, 1000.0, false, testID);
        }
    } 

    // Shut it back off for safety
    VIDIAG.SetBulkSupply(slot, 0.0, 0.0);
    VIDIAG.PowerBulkSupply(slot, false);
    
    return(dlogPassed);

}

bool VS1K_CHECKER::Meter_Filter(UINT slot, USHORT chan_list)
{
    double data[1023];
    char str[40];
    bool dlogPassed = true;

    const UINT samples = 1023;
    const double lo_lim = 4.096*0.95;
    const double hi_lim = 4.096*1.05;
    const double filter_2568Hz_exp = 145000; // 142us
    const double filter_10p6KHz_exp = 30000; // 30us
    const double timeout = 500e-3;  // arbitrarily large
    double expected;
    double tol;
    double hiLimit;
    double loLimit;

    StringS1D ChannelStringS1D(VS1K_NUM_CHANNELS, "Ch");
    BoolS1D IsChanSelected( VS1K_NUM_CHANNELS, false);
    FloatS1D dataArray(samples);
    ArrayOfFloatS1D RisetimeBypassFilterData( VS1K_NUM_CHANNELS, dataArray);
    ArrayOfFloatS1D RisetimeLowpassFilterData( VS1K_NUM_CHANNELS, dataArray);
    StringS SerialNumString = SYSTEMDIAG.ReadSerialNumber(slot); //VIDIAG.GetSerialNumber(slot);
    
    DCV::GenericDlog::DLogTestTitle("Meter Filter Chk");

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            IsChanSelected[channel-1] = true;
            ChannelStringS1D[channel-1] += UnsignedS(channel).GetText();

            int testID = 100;

            // Start with meter inputs grounded
            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_GND);

            // Meter filter off
            VIDIAG.SetMeasureFilterChannel(slot, channel, VI_FILTER_BYPASS);
            DelayMan->Wait(2e-3);

            // Measure the voltage.  Right after the start, switch the meter input to 4V so we see the edge.
            VIDIAG.SetMeasureVChannel(slot, channel, 1000, samples);
            VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);
            DelayMan->Wait(300*VS1K_MV_SAMPLE_DELAY);  // wait 300 samples, then switch
            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_4V);

            VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);

            VIDIAG.ReadMeasureSamplesChannel(slot, channel, VI_MEASURE_V, samples, 1000, dataArray);

            // Scale the internal voltage
            dataArray /= -100.0;
            for (int i = 0; i < samples; i++)
                data[i] = dataArray[i];

            RisetimeBypassFilterData[ channel-1] = data;

            // Test final value 
            double finalvalue = data[samples-1];
            sprintf(str, "Final value, filter bypass");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, finalvalue, 4.096, lo_lim, hi_lim, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

            UINT risetime_nofilter = _Rise_Time(data, samples, finalvalue * 0.1, finalvalue * 0.9, VS1K_MV_SAMPLE_PERIOD);

            // Test rise time without filter
            // FROG values determined experimentally, make sure they're OK
            expected = filter_10p6KHz_exp*1e-9;
            tol = 40e-6;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            sprintf(str, "Risetime, filter bypass");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, risetime_nofilter*1e-9, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_SEC, str);

            // Meter filter on
            VIDIAG.SetMeasureFilterChannel(slot, channel, VI_FILTER_LOW_PASS);
 
            // Start with meter inputs grounded
            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_GND);
            DelayMan->Wait(2e-3);

            // Measure the voltage.  Right after the start, switch the meter input to 4V so we see the edge.
            VIDIAG.SetMeasureVChannel(slot, channel, 1000, samples);
            VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);
            DelayMan->Wait(300*VS1K_MV_SAMPLE_DELAY);  // wait 300 samples, then switch
            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_4V);

            VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);

            VIDIAG.ReadMeasureSamplesChannel(slot, channel, VI_MEASURE_V, samples, 1000, dataArray);
            dataArray /= -100.0;

            // Scale the internal voltage
            for (int i = 0; i < samples; i++)
                data[i] = dataArray[i];

            RisetimeLowpassFilterData[ channel-1] = data;

            // Test final value 
            finalvalue = data[samples-1];
            sprintf(str, "Final value, filter low pass");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, finalvalue, 4.096, lo_lim, hi_lim, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

            UINT risetime_filter = _Rise_Time(data, samples, finalvalue * 0.1, finalvalue * 0.9, VS1K_MV_SAMPLE_PERIOD);

            // Test rise time with filter, should be slower
            expected = filter_2568Hz_exp*1e-9;
            tol = 80e-6;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            sprintf(str, "Risetime, filter low pass");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, risetime_filter*1e-9, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_SEC, str);

            // Test difference between rise time of filter low pass vs filter bypass.
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, 
                               (risetime_filter > risetime_nofilter ? 1 : 0), 1, 1, 1, 
                               DLOG_SCALE_NONE, DLOG_UNIT_INT, "Risetime, filter low pass > filter bypass");

        }
    }        
    //--------------------------------------------------------------------------------------------------
    //  Plot Risetimes
    //--------------------------------------------------------------------------------------------------
    PlotXYArrayOfFloatS1D(
                           RisetimeBypassFilterData,       // the  ArrayOfFloatS1D
                           VS1K_MV_SAMPLE_DELAY,          // time delay between samples
                           "MeterFilterRisetimeBypassFilter",         // plotFileName,
                           "Meter Filter Risetime, Bypass Filter, SN" +SerialNumString,    // plotTitle,
                           "seconds",                     // XLabel,
                           "Volts",                       // YLabel,
                           SerialNumString,               // Serial Number of board
                           "Bypass Filter",               // SeriesPrefix,
                           ChannelStringS1D,            // seriesStringArray,
                           IsChanSelected                 // Dimension Selection BoolS1D,
                           );

    PlotXYArrayOfFloatS1D(
                           RisetimeLowpassFilterData,      // the  ArrayOfFloatS1D
                           VS1K_MV_SAMPLE_DELAY,          // time delay between samples
                           "MeterFilterRisetimeLowpassFilter",        // plotFileName,
                           "Meter Filter Risetime, Lowpass Filter, SN" +SerialNumString,    // plotTitle,
                           "seconds",                     // XLabel,
                           "volts",                       // YLabel,
                           SerialNumString,               // Serial Number of board
                           "Lowpass Filter",              // SeriesPrefix,
                           ChannelStringS1D,            // seriesStringArray,
                           IsChanSelected                 // Dimension Selection BoolS1D,
                           );

    return(dlogPassed);

}


bool VS1K_CHECKER::Source_Bandwidth_Settings(UINT slot, USHORT chan_list)
{
    double bandwidths[] = { 200, 400, 800, 1600 };
    int num_bandwidths = sizeof(bandwidths)/sizeof(double);
    bool dlogPassed = true;

    DCV::GenericDlog::DLogTestTitle("Source Bandwidth Settings Chk");

    dlogPassed = true;

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            for (int i = 0; i < num_bandwidths; i++) {

                int testID = (int)bandwidths[i];

                VIDIAG.SetBandwidthChannel(slot, channel, bandwidths[i]);
                dlogPassed &= _Test_One_Voltage(slot, channel, 100, 100, true, 200, false, testID);
            }            
        }
    }            
    return(dlogPassed);
}



bool VS1K_CHECKER::Integr_Out(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;

    const UINT samples = 32;
    const double timeout = 500e-3;  // arbitrarily large

    DCV::GenericDlog::DLogTestTitle("Integrator Out Chk");

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 100;

            VIDIAG.SetCompensation(slot, channel, VI_COMP_MIN_RISE_TIME);
            VIDIAG.SetMeasureFilterChannel(slot, channel, VI_FILTER_BYPASS);

            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_INTEGR_OUT, VM_MUX_M_GND);
    
            // At 0V, we sit at around -5V
            VIDIAG.ForceVChannel(slot, channel, 0.0, 100);
            DelayMan->Wait(20e-3);

            VIDIAG.SetMeasureVChannel(slot, channel, 1000.0, samples);
            VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);
            VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);

            double integr_out = VIDIAG.ReadMeasureAverageChannel(slot, channel, VI_MEASURE_V, samples, 1000.0) / 100;

            UINT underflow = VIDIAG.ReadMeasureVoltageAlarms(slot) & (MV_UNDER << (channel - 1)) ? 1 : 0;
        
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, integr_out, -5.5, -7.0, -4.0, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Integrator at 0V");
           
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, underflow, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Underflow at 0V");

            // At 1KV, we hit the negative clamp limit, about -11V, which means the voltmeter underflows
            VIDIAG.ForceVChannel(slot, channel, 1000.0, 1000);
            DelayMan->Wait(20e-3);

            VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);
            VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);
            integr_out = VIDIAG.ReadMeasureAverageChannel(slot, channel, VI_MEASURE_V, samples, 1000.0) / 100;

            underflow = VIDIAG.ReadMeasureVoltageAlarms(slot) & (MV_UNDER << (channel - 1)) ? 1 : 0;
        
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, integr_out, -11.0, -11.0, -10.0, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Integrator at 1000V");

            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, underflow, 1, 1, 1, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Underflow at 1000V");
        }
    }
        
    return(dlogPassed);
       
}


bool VS1K_CHECKER::Source_Bandwidth_RiseTime(UINT slot, USHORT chan_list)
{
    double data[1023];
    double bandwidths[] = { 200, 400, 800, 1600 };
    const char* bandwidthStrings[] = { "200", "400", "800", "1600" };
    int risetimes[] = { 5000, 3000, 2200, 2070 }; //in us
    int num_bandwidths = sizeof(bandwidths)/sizeof(double);
    char str[50];
    bool dlogPassed = true;

    const UINT samples = 1023;
    const double timeout = 500e-3;  // arbitrarily large
    double expected;
    double tol;
    double hiLimit;
    double loLimit;

    StringS1D BandwidthStringsS1D = bandwidthStrings;
    BoolS1D IsBandwidthSelected( num_bandwidths, true);
    FloatS1D dataArray(samples);
    ArrayOfFloatS1D RisetimeBandwidthData( num_bandwidths, dataArray);
    StringS SerialNumString = SYSTEMDIAG.ReadSerialNumber(slot); //VIDIAG.GetSerialNumber(slot);

    DCV::GenericDlog::DLogTestTitle("Source Bandwidth Risetime Chk");

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            VIDIAG.SetCompensation(slot, channel, VI_COMP_MIN_SETTLING_TIME);
            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_HI_FORCE_100, VM_MUX_M_GND); // same as ConnectVM(slot, channel, VI_MEASURE_V)

            for (int i = 0; i < num_bandwidths; i++) {

                int testID = (int)bandwidths[i];

                VIDIAG.SetBandwidthChannel(slot, channel, bandwidths[i]);
                
                // Force 0V
                VIDIAG.ForceVChannel(slot, channel, 0.0, 1000.0);
                DelayMan->Wait(100e-3);

                // Measure the voltage.  Right after the start, kick the voltage to 800V
                VIDIAG.SetMeasureVChannel(slot, channel, 1000, samples);
                VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);
                //                DelayMan->Wait(50*5e-6);  // wait, then switch
                VIDIAG.ForceVChannel(slot, channel, 800.0, 1000.0);

                VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);
                VIDIAG.ReadMeasureSamplesChannel(slot, channel, VI_MEASURE_V, samples, 1000, dataArray);
                RisetimeBandwidthData[i] = dataArray;

                for (int idx = 0; idx < samples; idx++)
                    data[idx] = dataArray[idx];

                UINT risetime;
                double lo_lim;
                double hi_lim = 800 * 1.05;
                if (i == 0) {  // 200Hz
                    // too slow, so we cheat and take half and then double it
                    risetime = 2 * _Rise_Time(data, samples, 800*0.1, 800*0.9/2, VS1K_MV_SAMPLE_PERIOD);
                    lo_lim = (800*0.9/2)*0.95;
                }
                else {
                    risetime = _Rise_Time(data, samples, 800*0.1, 800*0.9, VS1K_MV_SAMPLE_PERIOD);
                    lo_lim = 800 * 0.95;
                }
                
                // Test rise time
                expected = risetimes[i]*1000*1e-9;
                tol = risetimes[i]*200*1e-9;
                hiLimit = expected + tol;
                loLimit = expected - tol;
                sprintf(str, "Bandwidth %g Risetime", bandwidths[i]);
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, risetime*1e-9, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_SEC, str);
         
                // Test final value  
                sprintf(str, "Bandwidth %g Final Value", bandwidths[i]);
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, data[samples-1], 800, lo_lim, hi_lim, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

            }
            //--------------------------------------------------------------------------------------------------
            //  Plot Risetimes
            //--------------------------------------------------------------------------------------------------
            PlotXYArrayOfFloatS1D(
                                   RisetimeBandwidthData,         // the  ArrayOfFloatS1D
                                   VS1K_MV_SAMPLE_DELAY,          // time delay between samples
                                   "SourceBandwidthRisetimeCh"+UnsignedS(channel).GetText(),         // plotFileName,
                                   "Source Bandwidth Risetime, Channel "+UnsignedS(channel).GetText()+", SN" +SerialNumString,    // plotTitle,
                                   "seconds",                     // XLabel,
                                   "Volts",                       // YLabel,
                                   SerialNumString,               // Serial Number of board
                                   "Bandwidth",                   // SeriesPrefix,
                                   BandwidthStringsS1D,           // seriesStringArray,
                                   IsBandwidthSelected            // Dimension Selection BoolS1D,
                                   );


            // Force 0V
            VIDIAG.ForceVChannel(slot, channel, 0.0, 1000.0);
        }       
    }
           
    return(dlogPassed);
}


bool VS1K_CHECKER::Source_Bandwidth_FallTime(UINT slot, USHORT chan_list)
{
    double data[1023];
    double isinks[] = { 500e-6, 5e-3 };
    const char* isinkStrings[] = { "500uA", "5mA" };
    UINT falltimes[] = { 1760000, 1360000 };
    int num_isinks = sizeof(isinks)/sizeof(double);
    char str[50];
    bool dlogPassed = true;

    const UINT samples = 1023;
    const double lo_lim = -10.0;
    const double hi_lim = 10.0;
    const double timeout = 500e-3;  // arbitrarily large
    double finalVoltage[] = { -9.0, 0.0 }; // need to account for undershoot for smaller current sink
    double expected;
    double tol;
    double hiLimit;
    double loLimit;

    StringS1D IsinkStringsS1D = isinkStrings;
    BoolS1D IsIsinkSelected( num_isinks, true);
    FloatS1D dataArray(samples);
    ArrayOfFloatS1D FalltimeBandwidthData( num_isinks, dataArray);
    StringS SerialNumString = SYSTEMDIAG.ReadSerialNumber(slot); //VIDIAG.GetSerialNumber(slot);

    DCV::GenericDlog::DLogTestTitle("Source Bandwidth Falltime Chk");

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 100;

            VIDIAG.SetCompensation(slot, channel, VI_COMP_MIN_RISE_TIME);
            VIDIAG.SetBandwidthChannel(slot, channel, 800);  // arbitrarily chosen
            
            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_HI_FORCE_100, VM_MUX_M_GND); // same as ConnectVM(slot, channel, VI_MEASURE_V)

            for (int i = 0; i < num_isinks; i++) {
    
                // Write the current sink
                VIDIAG.WriteChannelDAC(slot, channel, true, isinks[i], 0.0);
                DelayMan->Wait(100e-3);
                    
                VIDIAG.ForceVChannel(slot, channel, 800, 1000);
                DelayMan->Wait(100e-3);

                // Start the measure
                VIDIAG.SetMeasureVChannel(slot, channel, 1000.0, samples);
                VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);

                // While the measure is running, drop voltage to 0
                DelayMan->Wait(50*VS1K_MV_SAMPLE_PERIOD*1e-9);  //start 50 samples in
                VIDIAG.ForceVChannel(slot, channel, 0, 1000); 

                VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);

                VIDIAG.ReadMeasureSamplesChannel(slot, channel, VI_MEASURE_V, samples, 1000, dataArray);
                FalltimeBandwidthData[i] = dataArray;

                for (int idx = 0; idx < samples; idx++)
                    data[idx] = dataArray[idx];

                UINT falltime = _Fall_Time(data, samples, 800*0.1, 800*0.9, VS1K_MV_SAMPLE_PERIOD);
            
                // Test fall time
                expected = falltimes[i]*1e-9;
                tol = 0.25*falltimes[i]*1e-9;
                hiLimit = expected + tol;
                loLimit = expected - tol;
                sprintf(str, "Falltime, %g", isinks[i]);
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, falltime*1e-9, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_SEC, str);

                // Test final value
                expected = finalVoltage[i];
                tol = hi_lim;
                hiLimit = expected + tol;
                loLimit = expected - tol;
                sprintf(str, "Final value, %g", isinks[i]);
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, data[samples-1], expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
            }

            // Restore the sink current
            VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);

            //--------------------------------------------------------------------------------------------------
            //  Plot Risetimes
            //--------------------------------------------------------------------------------------------------
            PlotXYArrayOfFloatS1D(
                                   FalltimeBandwidthData,       // the  ArrayOfFloatS1D
                                   VS1K_MV_SAMPLE_DELAY,          // time delay between samples
                                   "SourceBandwidthFalltimeCh"+UnsignedS(channel).GetText(),         // plotFileName,
                                   "Source Bandwidth Falltime, Channel "+UnsignedS(channel).GetText()+", SN" +SerialNumString,    // plotTitle,
                                   "seconds",                     // XLabel,
                                   "Volts",                       // YLabel,
                                   SerialNumString,               // Serial Number of board
                                   "Isink",                       // SeriesPrefix,
                                   IsinkStringsS1D,               // seriesStringArray,
                                   IsIsinkSelected                // Dimension Selection BoolS1D,
                                   );

        }

    }        

    return(dlogPassed);
}



bool VS1K_CHECKER::IClamp_Enable(UINT slot, USHORT chan_list)
{
    FloatS vprog, iprog, vmon, imon_zero, imon, ref;
    bool dlogPassed = true;

    DCV::GenericDlog::DLogTestTitle("IClamp Enable Chk");

    // Set the bulk to a small value        
    VIDIAG.SetBulkSupply(slot, 150.0, 60.0e-3);

    // Set channel isinks to zero
    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1)))
            VIDIAG.WriteChannelDAC(slot, channel, true, 0.0, 0.0);
    }

    // Disable the clamp, turn down the gain on all channels
    VIDIAG.WriteRegister(slot, 0, CH_ICLMP_DIS, ICLMP_DISABLE);
    VIDIAG.WriteRegister(slot, 0, CH_ICLMP_GAIN, 0);
    
    // Measure bulk imon at quiescent state, stuff that away
    VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon_zero, ref);
    
    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 100;
            
            // Force zero volts, using Low Voltage mode, which disables the clamp
            VIDIAG.SetCompensation(slot, channel, VI_COMP_MIN_SETTLING_TIME);
            VIDIAG.ForceVChannel(slot, channel, 0.0, 100.0);
        
            // Set ISink for that channel to 33mA
            VIDIAG.WriteChannelDAC(slot, channel, true, 33.0e-3, 0.0);
            DelayMan->Wait(20e-3);
        
            // Measure, expect 33mA 
            VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);

            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, imon - imon_zero, 33e-3, 30e-3, 36e-3, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Clamp Disabled");
   
            // Turn on the clamp
            VIDIAG.WriteRegister(slot, 0, CH_ICLMP_DIS, ICLMP_ENABLE);
            VIDIAG.WriteRegister(slot, 0, CH_ICLMP_GAIN, 1<<(channel-1));
            DelayMan->Wait(20e-3);
        
            // Measure, expect ~27mA
            VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, imon - imon_zero, 27e-3, 22e-3, 32e-3, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Clamped");
        
            // Disable the clamp again, set the global disable, measure, expect 33mA
            VIDIAG.WriteRegister(slot, 0, CH_ICLMP_GAIN, 0);
            VIDIAG.WriteRegister(slot, 0, CH_ICLMP_DIS, ICLMP_DISABLE);
            DelayMan->Wait(20e-3);

            VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, imon - imon_zero, 33e-3, 30e-3, 36e-3, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Global Disable");
        
            // Put ISink back to 0
            VIDIAG.WriteChannelDAC(slot, channel, true, 0.0, 0.0);

        }
    }
    
    // Put bulk back
    VIDIAG.SetBulkSupply(slot, VS1K_BULK_FULL_SCALE_V, VS1K_BULK_FULL_SCALE_I);

    // Put channel isinks back
    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1)))
            VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
    }

    // Leave clamp enabled
    VIDIAG.WriteRegister(slot, 0, CH_ICLMP_DIS, ICLMP_ENABLE);
        
    return(dlogPassed);    

}


bool VS1K_CHECKER::IClamp_Gain(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;

    const UINT samples = 1023;
    const double finalv_lo_lim = 900;
    const double finalv_hi_lim = 1100;
    const double timeout = 500e-3;  // arbitrarily large
    double expected;
    double tol;
    double hiLimit;
    double loLimit;

    StringS1D ChannelStringS1D(VS1K_NUM_CHANNELS, "Ch");
    BoolS1D IsChanSelected( VS1K_NUM_CHANNELS, false);
    FloatS1D dataArray(samples);
    ArrayOfFloatS1D RisetimeGainEnabledData( VS1K_NUM_CHANNELS, dataArray);
    ArrayOfFloatS1D RisetimeGainDisabledData( VS1K_NUM_CHANNELS, dataArray);
    StringS SerialNumString = SYSTEMDIAG.ReadSerialNumber(slot); //VIDIAG.GetSerialNumber(slot);

    DCV::GenericDlog::DLogTestTitle("IClamp Gain Chk");

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            IsChanSelected[channel-1] = true;
            ChannelStringS1D[channel-1] += UnsignedS(channel).GetText();

            int testID = 100;
            double data[samples];

            // Use the fastest bandwidth setting
            VIDIAG.SetBandwidthChannel(slot, channel, 1600);
            VIDIAG.SetCompensation(slot, channel, VI_COMP_MIN_RISE_TIME); //highvoltage
            VIDIAG.SetMeasureFilterChannel(slot, channel, VI_FILTER_BYPASS);
            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_HI_FORCE_100, VM_MUX_M_GND); // same as ConnectVM(slot, channel, VI_MEASURE_V)

            VIDIAG.ForceVChannel(slot, channel, 0.0, 1000);
            DelayMan->Wait(10e-3);

            // Start the measure
            VIDIAG.SetMeasureVChannel(slot, channel, 1000.0, samples);
            VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);

            // While the measure is running, force to 1000V so we can measure the rise time
            DelayMan->Wait(50*VS1K_MV_SAMPLE_PERIOD*1e-9);  //start 50 samples in
            VIDIAG.ForceVChannel(slot, channel, 1000, 1000); 

            VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);

            VIDIAG.ReadMeasureSamplesChannel(slot, channel, VI_MEASURE_V, samples, 1000, dataArray);
            RisetimeGainEnabledData[ channel-1] = dataArray;

            for (int idx = 0; idx < samples; idx++)
                data[idx] = dataArray[idx];

            UINT risetime_gain = _Rise_Time(data, samples, 1000*0.1, 1000*0.9, VS1K_MV_SAMPLE_PERIOD);
            
            // Test rise time
            expected = 2.49e-3;
            tol = 0.5e-3;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, risetime_gain*1e-9, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_SEC, "Risetime, gain enabled");
         
            // Test final value  
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, data[samples-1], 1000, finalv_lo_lim, finalv_hi_lim, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Final value, gain enabled");

            // Reset voltage to zero
            VIDIAG.ForceVChannel(slot, channel, 0.0, 1000);
            DelayMan->Wait(10e-3);

            // Now kill ICLMP_GAIN and rerun the test
            VIDIAG.WriteRegister(slot, 0, CH_ICLMP_GAIN, 0);

            VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);

            // While the measure is running, force to 1000V so we can measure the rise time
            DelayMan->Wait(50*VS1K_MV_SAMPLE_PERIOD*1e-9);  //start 50 samples in
            VIDIAG.ForceVChannel(slot, channel, 1000, 1000); 

            VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);

            VIDIAG.ReadMeasureSamplesChannel(slot, channel, VI_MEASURE_V, samples, 1000, dataArray);
            RisetimeGainDisabledData[ channel-1] = dataArray;

            for (int idx = 0; idx < samples; idx++)
                data[idx] = dataArray[idx];

            UINT risetime_nogain = _Rise_Time(data, samples, 1000*0.1, 1000*0.9, VS1K_MV_SAMPLE_PERIOD);
            
            // Test rise time
            expected = 2.58e-3;
            tol = 0.5e-3;
            hiLimit = expected + tol;
            loLimit = expected - tol;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, risetime_nogain*1e-9, expected, loLimit, hiLimit, DLOG_SCALE_AUTO, DLOG_UNIT_SEC, "Risetime, gain disabled");

         
            // Test final value  
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, data[samples-1], 1000, finalv_lo_lim, finalv_hi_lim, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Final value, gain disabled");

            // Test difference between rise time with gain enabled vs disabled.
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, 
                               (risetime_nogain > risetime_gain ? 1 : 0), 1, 1, 1, 
                               DLOG_SCALE_NONE, DLOG_UNIT_INT, "Risetime, gain disabled > gain enabled");
         
            // Reset voltage to zero
            VIDIAG.ForceVChannel(slot, channel, 0.0, 1000);
       
        }
    }
    //--------------------------------------------------------------------------------------------------
    //  Plot Risetimes
    //--------------------------------------------------------------------------------------------------
    PlotXYArrayOfFloatS1D(
                           RisetimeGainEnabledData,       // the  ArrayOfFloatS1D
                           VS1K_MV_SAMPLE_DELAY,          // time delay between samples
                           "IClampGainRisetimeGainEnabled",         // plotFileName,
                           "IClamp Gain Risetime, Gain Enabled, SN" +SerialNumString,    // plotTitle,
                           "seconds",                     // XLabel,
                           "Volts",                       // YLabel,
                           SerialNumString,               // Serial Number of board
                           "Gain Enabled",                // SeriesPrefix,
                           ChannelStringS1D,            // seriesStringArray,
                           IsChanSelected                 // Dimension Selection BoolS1D,
                           );

    PlotXYArrayOfFloatS1D(
                           RisetimeGainDisabledData,      // the  ArrayOfFloatS1D
                           VS1K_MV_SAMPLE_DELAY,          // time delay between samples
                           "IClampGainRisetimeGainDisabled",        // plotFileName,
                           "IClamp Gain Risetime, Gain Disabled, SN" +SerialNumString,    // plotTitle,
                           "seconds",                     // XLabel,
                           "volts",                       // YLabel,
                           SerialNumString,               // Serial Number of board
                           "Gain Disabled",               // SeriesPrefix,
                           ChannelStringS1D,            // seriesStringArray,
                           IsChanSelected                 // Dimension Selection BoolS1D,
                           );

    return(dlogPassed);
}


bool VS1K_CHECKER::Ammeter_Checks(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;

    if( EnableAllTests || EnableCurrentMeasurementTest) dlogPassed &= Current_Measurement(slot, chan_list);
    if( EnableAllTests || EnableCurrentRangesTest) dlogPassed &= Current_Ranges(slot, chan_list);
    if( EnableAllTests) dlogPassed &= Ammeter_Supply_Stability(slot, chan_list);

    return(dlogPassed);

}

bool VS1K_CHECKER::Current_Measurement(UINT slot, USHORT chan_list)
{
    double currents[] = { 0.0, 2.0e-3, 1.0e-3, 100.0e-6, 10.0e-6, -1.0e-3, -2.0e-3, -100.0e-6, -10.0e-6 };
    double currentranges[] = { 20e-6, 2e-3, 2e-3, 200e-6, 20e-6, 2e-3, 2e-3, 200e-6, 20e-6 };
    int num_currents = sizeof(currents)/sizeof(double);
    char str[40];
    bool dlogPassed = true;

    const UINT samples = 32;
    const double lo_zero = -0.1;
    const double hi_zero = 0.1;
    const double lo_tol = 0.9;
    const double hi_tol = 1.1;
    const double timeout = 500e-3;  // arbitrarily large

    DCV::GenericDlog::DLogTestTitle("Current Measurement Chk");

    std::string ovipin_name = oviPinName(slot);
    PinML ovipin(ovipin_name.c_str());
    if (!ovipin.Valid()){
        DCV::GenericDlog::DLogAbortMessage(slot, /*chan*/TR_NO_INT, /*testID*/0, 
			"OVI Pin Not Found, ","Skipping to next test" );
        dlogPassed = false;
        return(dlogPassed);
    }

    //gate ovi chan 1 off
    VI.Gate(ovipin, VI_GATE_OFF_LOZ);

    // Program all channels to 0V
    for (int channel = 1; channel <= VS1K_NUM_CHANNELS; channel++)
        VIDIAG.ForceVChannel(slot, channel, 0.0, 100.0);

    //connect ovi chan 1 to cal
    PinML vs1kpin = _GetPinForSlotChannel(slot, 1); // get first pin for slot
    SYS.Connect (vs1kpin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                 ovipin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
    
    //set ovi chan 1 to fv 0v measure i max 15mA clamp imax 15mA imin -15mA
    VI.Force(ovipin, VI_FORCE_V, 0.0, 16.0, 15e-3);

    // Connect to system calbus -- FROG replace this with real interface
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_LO_TO_GND);
    DelayMan->Wait(5e-3);

    //gate ovi chan 1 on
    VI.Gate(ovipin, VI_GATE_ON);

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 100;

            // Put this channel on calbus
            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, (REL_CAL_HI|REL_CAL_LO) << (channel - 1));
            DelayMan->Wait(5e-3);

            for (int i = 0; i < num_currents; i++) {

                // set ovi chan 1 to fi currents[i] clamp vmax 16v vmin -16v
                // wait(10ms)
                VI.Force(ovipin, VI_FORCE_I, currents[i], currents[i], 16, -16);
                DelayMan->Wait(10e-3);

                // Measure current
                VIDIAG.SetMeasureIChannel(slot, channel, currentranges[i], samples);
                // Current seems to take longer to settle when connected to
                // calbus with ovi sourcing, so add an extra delay.
                // FROG investigate this further.
                DelayMan->Wait(20e-3);
                VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_I);
                VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_I, timeout);

                double current = -1.0 * VIDIAG.ReadMeasureAverageChannel(slot, channel, VI_MEASURE_I, samples, currentranges[i]);

                // Test the over/underflow bits
                sprintf(str, "Measurement error");
                UINT measerror = VIDIAG.ReadMeasureVoltageAlarms(slot) & ((MV_OVER|MV_UNDER) << (channel - 1));
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, measerror, 0, 0, 0, 
                                         DLOG_SCALE_NONE, DLOG_UNIT_HEX16, str);
                
                sprintf(str, "Current = %g", currents[i]);
                if (currents[i] == 0.0)
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, current, 0,
                                       lo_zero, hi_zero, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
                else if (currents[i] < 0.0) 
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, current, 
                                       currents[i], currents[i]*hi_tol, currents[i]*lo_tol, 
                                       DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
                else
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, current, 
                                       currents[i], currents[i]*lo_tol, currents[i]*hi_tol, 
                                       DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
            }
            
            // Take channel off calbus
            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_OPEN);
            
        }
    }
    
    // gate ovi chan 1 off
    VI.Gate(ovipin, VI_GATE_OFF_LOZ);

    // disconnect ovi chan 1 from cal - FROG put in chan loop
    SYS.Disconnect (vs1kpin, ovipin);
    // set ovi chan 1 to fv 0v measure i max 2mA clamp imax 5mA imin -5mA
    //    VI.ForceV(ovipin, 0);
    // set ovi chan 1 to fi 0mA clamp vmax 16v vmin -16v
    //    VI.ForceI(ovipin, 0);

    // Take VS1K off cal bus -- FROG replace
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_OPEN);

    return(dlogPassed);

}



bool VS1K_CHECKER::Current_Ranges(UINT slot, USHORT chan_list)
{
    char str[40];
    bool dlogPassed = true;

    const UINT samples = 32;
    const double lo_tol = 0.8;
    const double hi_tol = 1.2;
    const double timeout = 500e-3;  // arbitrarily large

    DCV::GenericDlog::DLogTestTitle("Current Ranges Chk");

    double currents[] = { 10e-6, 100e-6, 1e-3, 10e-3 };
    double isinkranges[] = { 400e-6, 400e-6, 40e-3, 40e-3 };
    double ranges[] = { 20e-6, 200e-6, 2e-3, 20e-3 };

    // Set all channels to 0V
    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {

        VIDIAG.SetCompensation(slot, channel, VI_COMP_MIN_RISE_TIME);
        VIDIAG.SetBandwidthChannel(slot, channel, 800);
        VIDIAG.ForceVChannel(slot, channel, 0.0, 100);
    }

    // Set cal Isink to 0.0 before switching relays
    VIDIAG.SetCalISink(slot, 0.0, 400e-6);
    DelayMan->Wait(10e-3);

    // Put the cal isink on the calbus
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_HI_TO_ISINK | CAL_LO_TO_GND);

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

          int testID = 100;
          
          // Put this channel on the calbus
          VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, (REL_CAL_HI | REL_CAL_LO) << (channel - 1));

          for (int i = 0; i < 4; i++) {

            // Set the Cal ISink to approximately mid-range for the MI range under cal.
            VIDIAG.SetCalISink(slot, currents[i], isinkranges[i]);
            DelayMan->Wait(100e-3);

            VIDIAG.SetMeasureIChannel(slot, channel, ranges[i], samples);
            VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_I);
            VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_I, timeout);
            
            double current = VIDIAG.ReadMeasureAverageChannel(slot, channel, VI_MEASURE_I, samples, ranges[i]);

            // Set cal Isink to 0.0 before changing the range that switches a relay
            VIDIAG.SetCalISink(slot, 0.0, isinkranges[i]);
            DelayMan->Wait(10e-3);

            // Test the over/underflow bits
            sprintf(str, "Measurement error");
            UINT measerror = VIDIAG.ReadMeasureVoltageAlarms(slot) & ((MV_OVER|MV_UNDER) << (channel - 1));
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, measerror, 0, 0, 0, 
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, str);

            sprintf(str, "Current, %g range", ranges[i]);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, current, currents[i], currents[i]*lo_tol, currents[i]*hi_tol, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
          }  

        }
    }      

    // Shut cal isink off
    VIDIAG.SetCalISink(slot, 0, 40e-3);

    // Clear cal bus
    VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, 0);
               
    return(dlogPassed);

}


bool VS1K_CHECKER::Ammeter_Supply_Stability(UINT slot, USHORT chan_list)
{
    const double current = 1000.0/20e6;  //50uA
    const double currentrange = 200e-6;
    const double timeout = 500e-3;  // arbitrarily large
    char str[40];
    bool dlogPassed = true;

    const UINT samples = 1023;
    double data[samples];
    FloatS1D dataArray(samples);
    const double lo_tol = 0.9;
    const double hi_tol = 1.1;
    const double delta_lo_tol = 0.9;
    const double delta_hi_tol = 1.1;

    DCV::GenericDlog::DLogTestTitle("Ammeter Supply Stability Chk");

    // Switch in the 20M divider
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL,  CAL_HI_DIV100_IN | CAL_LO_TO_GND);
    DelayMan->Wait(5e-3);

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 100;

            // Put the channel on the cal bus
            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (channel - 1));
            DelayMan->Wait(5e-3);
  
            // Force 1KV
            VIDIAG.SetBandwidthChannel(slot, channel, 800);
            VIDIAG.SetCompensation(slot, channel, VI_COMP_MIN_RISE_TIME);
            VIDIAG.ForceVChannel(slot, channel, 1000, 1000);
            DelayMan->Wait(20e-3);

            // Measure current
            VIDIAG.SetMeasureIChannel(slot, channel, currentrange, samples);
            VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_I);
            VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_I, timeout);

            double readavg = VIDIAG.ReadMeasureAverageChannel(slot, channel, VI_MEASURE_I, samples, currentrange);
            VIDIAG.ReadMeasureSamplesChannel(slot, channel, VI_MEASURE_I, samples, currentrange, dataArray);

            for (int idx = 0; idx < samples; idx++)
                data[idx] = dataArray[idx];

            // Find the min, max, and average. 
            double datamin = 9999;
            double datamax = -9999;
            double accum = 0;
            for (int i = 0; i < samples; i++) {
              if (data[i] < datamin) datamin = data[i];
              if (data[i] > datamax) datamax = data[i];
              accum += data[i];
            }
            double arrayavg = accum / samples;

            sprintf(str, "Current measurement");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, readavg, current, current*lo_tol, current*hi_tol, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

            // Test the over/underflow bits
            sprintf(str, "Measurement error");
            UINT measerror = VIDIAG.ReadMeasureVoltageAlarms(slot) & ((MV_OVER|MV_UNDER) << (channel - 1));
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, measerror, 0, 0, 0, 
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, str);

            sprintf(str, "Array average");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, arrayavg, current, current*lo_tol, current*hi_tol, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

            // Test the first 10 values
            for (int i = 0; i < 10; i++) {
              sprintf(str, "Sample %1d ", i);
              dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, data[i], current, current*lo_tol, current*hi_tol, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
            }

            // Test the last 10 samples
            for (int i = samples-10; i < samples; i++) {
              sprintf(str, "Sample %1d ", i);
              dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, data[i], current, current*lo_tol, current*hi_tol, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
            }

            // Test min and max
            sprintf(str, "Current minimum");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, datamin, current, current*delta_lo_tol, current*delta_hi_tol, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
      
            sprintf(str, "Current maximum");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, datamax, current, current*delta_lo_tol, current*delta_hi_tol, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

            // Put channel to 0v
            VIDIAG.ForceVChannel(slot, channel, 0, 1000);
            DelayMan->Wait(20e-3);

            // Take channel off calbus
            VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
            DelayMan->Wait(5e-3);
        }
    }

    // Clear out calbus
    VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, 0);
    DelayMan->Wait(5e-3);
  
    return(dlogPassed);

}

bool VS1K_CHECKER::Loopback_Tests(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;

    if( EnableAllTests || EnableLoopbackSourceAndVoltmeterTest) dlogPassed &= Loopback_Source_and_Voltmeter(slot, chan_list);
    if( EnableAllTests) dlogPassed &= Loopback_Bandwidth_Settings(slot, chan_list);
    if( EnableAllTests || EnableSmallVoltagesTest) dlogPassed &= Small_Voltages(slot, chan_list);

    return(dlogPassed);
    
}



bool VS1K_CHECKER::Loopback_Source_and_Voltmeter(UINT slot, USHORT chan_list)
{

    double voltages[] = { 10, 25, 50, 100, 250, 500, 750, 1000 };
    int num_voltages = sizeof(voltages)/sizeof(double);
    bool dlogPassed = true;

    DCV::GenericDlog::DLogTestTitle("Loopback Source and Voltmeter Chk");

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 100;

            for (int v = 0; v < num_voltages; v++)
                dlogPassed &= _Test_One_Voltage(slot, channel, voltages[v], voltages[v], true, voltages[v], true, testID);

        // Shut the channel off
        VIDIAG.ForceVChannel(slot, channel, 0.0, 100.0);
        }
    }

    return(dlogPassed);

}

bool VS1K_CHECKER::Loopback_Bandwidth_Settings(UINT slot, USHORT chan_list)
{

    double voltages[] = { 10, 25, 50, 100, 250, 500, 750, 1000 };
    int num_voltages = sizeof(voltages)/sizeof(double);
    double bandwidths[] = { 200, 400, 800, 1600 };
    int num_bandwidths = sizeof(bandwidths)/sizeof(double);
    bool dlogPassed = true;

    DCV::GenericDlog::DLogTestTitle("Loopback Bandwidth Settings Chk");

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 100;

            for (int v = 0; v < num_voltages; v++) {

                for (int b = 0; b < num_bandwidths; b++) {

                    VIDIAG.SetBandwidthChannel(slot, channel, bandwidths[b]);
                    dlogPassed &= _Test_One_Voltage(slot, channel, voltages[v], voltages[v], true, voltages[v], true, testID);
                }
            }

            // Shut the channel off
            VIDIAG.ForceVChannel(slot, channel, 0.0, 100.0);
        }
    }
           
    return(dlogPassed);

}

bool VS1K_CHECKER::Small_Voltages(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;
    
    DCV::GenericDlog::DLogTestTitle("Small Voltages Chk");

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 100;

            dlogPassed &= _Test_One_Voltage(slot, channel, 2.0, 100.0, true, 100.0, true, testID);
            dlogPassed &= _Test_One_Voltage(slot, channel, -2.0, 100.0, true, 100.0, true, testID);
            dlogPassed &= _Test_One_Voltage(slot, channel, 0.0, 100.0, true, 100.0, true, testID);
        }
    }
    return(dlogPassed);

}


bool VS1K_CHECKER::Energy_Tests(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;

    dlogPassed &= Energy_Reserve(slot, chan_list);
    dlogPassed &= Energy_Threshold(slot, chan_list);

    return(dlogPassed);
    
}




bool VS1K_CHECKER::Energy_Reserve(UINT slot, USHORT chan_list)
{

    // This is the approximate downward curve for the reserve percentage
    double curve[] = { 95, 49, 22, 6, 0 };
    int num_loops = sizeof(curve)/sizeof(double);
    UINT csr, noenergy, bulksts, safety;
    bool dlogPassed = true;

    const UINT samples = 32;
    const double timeout = 750e-3;  // arbitrarily large

    DCV::GenericDlog::DLogTestTitle("Energy Reserve Chk");

    // Unset the bit that causes the bulk to go down when energy runs out, to avoid the
    // bulk going down on every test.  (We will test that feature elsewhere.)
    UINT savedebugreg = VIDIAG.ReadRegister(slot, 0, DEBUG_REG);
    VIDIAG.WriteRegister(slot, 0, DEBUG_REG, savedebugreg & ~ENERGY_FAULT_DETECT);

    VIDIAG.SetEnergyThreshold(slot, 0.95);

    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            bool timedout = VIDIAG.WaitForEnergy(slot, channel, timeout);
            if( timedout)
                cout << "WaitForEnergy TIMED OUT: Never made it to 95% energy threshold. Slot " << slot << ", channel " << channel << endl;

            int testID = 100;

            UINT energymask = NO_ENERGY << (channel - 1);

            // Route the energy reserve to the voltmeter
            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_ENERGY_RESERVE);
        
            // Program 1000V
            VIDIAG.ForceVChannel(slot, channel, 1000.0, 1000.0);

            // Set the current sink to 5mA so we lose energy faster, and let it drop a little
            VIDIAG.WriteChannelDAC(slot, channel, true, 5e-3, 0.0);
            DelayMan->Wait(5e-3);

            VIDIAG.SetMeasureVChannel(slot, channel, 1000.0, samples);

            // Loop waiting for NO_ENERGY, read back voltmeter.  Expect it to drop to zero in about 1800ms.

            for (int t = 0; t < num_loops; t++) {

                double reservepct = VIDIAG.ReadEnergyLevel(slot, channel);
                
                csr = VIDIAG.ReadRegister(slot, 0, CH_ENERGY_CSR);
                noenergy = (csr & energymask) >> (channel - 1 + 8);
                
                bulksts = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
                safety = (bulksts & CTRL_SAFETY) >> 10;
                
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, reservepct, curve[t], curve[t]-12, curve[t]+12, DLOG_SCALE_AUTO, DLOG_UNIT_PERCENT, "Reserve");
                
                UINT noenergyexp = curve[t] <= 0.0 ? 1 : 0;

                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, noenergy, noenergyexp, noenergyexp, noenergyexp, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Noenergy");
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, safety, noenergyexp, noenergyexp, noenergyexp, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Safety");
            
                DelayMan->Wait(500e-3);
            }            
            
            // Put the channel DAC back and regain a little energy
            VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);

            DelayMan->Wait(200e-3);

            // Clear the noenergy bit
            VIDIAG.WriteRegister(slot, 0, CH_ENERGY_CSR, energymask);

            csr = VIDIAG.ReadRegister(slot, 0, CH_ENERGY_CSR);
            noenergy = (csr & energymask) >> (channel - 1 + 8);
            bulksts = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
            safety = (bulksts & CTRL_SAFETY) >> 10;

            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, noenergy, 0, 0, 0, 
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Noenergy cleared");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, safety, 1, 1, 1, 
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Safety, noenergy cleared");

            // Clear safety
            VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
        
            csr = VIDIAG.ReadRegister(slot, 0, CH_ENERGY_CSR);
            noenergy = (csr & energymask) >> (channel - 1 + 8);
            bulksts = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
            safety = (bulksts & CTRL_SAFETY) >> 10;

            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, noenergy, 0, 0, 0, 
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Noenergy, safety clered");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, safety, 0, 0, 0, 
                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Safety cleared");

            // Clean up        
            VIDIAG.ForceVChannel(slot, channel, 0.0, 1000.0);
        }
    }

    // Put debug register back
    VIDIAG.WriteRegister(slot, 0, DEBUG_REG, savedebugreg);
        
    return(dlogPassed);

}


bool VS1K_CHECKER::Energy_Threshold(UINT slot, USHORT chan_list)
{
    double thresholds[] = { 0, .25, .50, .75, 1 };
    int num_thresholds = sizeof(thresholds)/sizeof(double);
    UINT threshmask, csr, sts, ovrthresh;
    double lolim, hilim;
    char str[50];
    bool dlogPassed = true;

    DCV::GenericDlog::DLogTestTitle("Energy Threshold Chk");

    // Unset the bit that causes the bulk to go down when energy runs out, to avoid the
    // bulk going down on every test.  (We will test that feature elsewhere.)
    UINT savedebugreg = VIDIAG.ReadRegister(slot, 0, DEBUG_REG);
    VIDIAG.WriteRegister(slot, 0, DEBUG_REG, savedebugreg & ~ENERGY_FAULT_DETECT);
        
    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        if (chan_list & (1 << (channel - 1))) {

            int testID = 100;

            threshmask = OVR_THRESH << (channel - 1);

            // Route the energy reserve to the voltmeter
            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_ENERGY_RESERVE)        ;
        
            // Program 1000V
            VIDIAG.ForceVChannel(slot, channel, 1000, 1000);

            for (int t = 0; t < num_thresholds; t++) {
        
                lolim = thresholds[t] * 0.6 * 100;
                hilim = thresholds[t] * 1.25 * 100;
          
                VIDIAG.SetEnergyThreshold(slot, thresholds[t]);
          
                // Set the current sink to 5mA so we lose energy faster
                VIDIAG.WriteChannelDAC(slot, channel, true, 5e-3, 0.0);
                DelayMan->Wait(50e-3);
        
                // Loop waiting to hit threshold, read back voltmeter
                for (int ticktock = 0; ticktock < 25; ticktock++) {

                    double reservepct = VIDIAG.ReadEnergyLevel(slot, channel);

                    csr = VIDIAG.ReadRegister(slot, 0, CH_ENERGY_CSR);
                    sts = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
                    ovrthresh = (csr & threshmask) >> (channel - 1);

                    sprintf(str, "Threshold %g, reserve %g", thresholds[t], reservepct);

                    // We only test outside of a rather loose guardband
  
                    // We never see ovrthresh for a zero threshold          
                    if (thresholds[t] == 0.0)
                        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, ovrthresh, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, str);
                    else
                        if (reservepct > hilim) 
                            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, ovrthresh, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, str);
                        else if (reservepct < lolim)
                            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, ovrthresh, 1, 1, 1, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, str);
                    
                    // At zero shut the current off and let the energy recover
                    if (reservepct <= 0.0) {
                        VIDIAG.WriteChannelDAC(slot, channel, true, 0.0, 0.0);

                        // Build up a little energy so the flag clears
                        DelayMan->Wait(50e-3);

                        // Clear the flags for this channel
                        VIDIAG.WriteRegister(slot, 0, CH_ENERGY_CSR, NO_ENERGY << (channel-1));
                        VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
                    }

                    DelayMan->Wait(200e-3);
                    
                }

            }
            
            // Shut the channel off and put the current back
            VIDIAG.ForceVChannel(slot, channel, 0.0, 1000.0);
            VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
        }
    }       

    // Put the debug register back
    VIDIAG.WriteRegister(slot, 0, DEBUG_REG, savedebugreg);
        
    return(dlogPassed);
}


bool VS1K_CHECKER::DUTIO_Tests(UINT slot, USHORT chan_list)
{
    bool dlogPassed = true;
    StringS teststr;
    unsigned int testID;
    UnsignedS msrSamples = 128;
    UINT savedebugreg;

    DCV::GenericDlog::DLogTestTitle("DUT Interconnect Chk");

    PinML vs1kpins = ("ALL_VS1K"); // All pins from adapter board.
    PinML slotpins = _GetPinsForSlot(slot);
    //cout << "vs1kpins : " << vs1kpins << endl;

    // Unset the bit that causes the bulk to go down when energy runs out, to avoid the
    // bulk going down on every test.  (We will test that feature elsewhere.)
    savedebugreg = VIDIAG.ReadRegister(slot, 0, DEBUG_REG);
    VIDIAG.WriteRegister(slot, 0, DEBUG_REG, savedebugreg & ~INTERLOCK_FAULT_DETECT);
    DelayMan->Wait (10e-6);

    VI.Gate ("ALL_VS1K", VI_GATE_OFF_LOZ);

    // Put channel isinks back to default
    for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
        VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
    }

    if( EnableAllTests || EnableDutI0AltVIChk)
    {
        if(CurrentLoadBoardType!=LB_NONE)   // Checker will run if no loadboard is present
        {
            // Only check compatibility if a loadboard is present
            bool loadboardOK = DcvLoadboardInterface::IsInstrumentCompatible(slot);
            cout << endl;
            if ( !(loadboardOK) && !(using_sim))
            {
                // Unknown Loadboard -- ABORT DUTIO_Tests
                DCV::GenericDlog::DLogAbortMessage(slot,0,0, "Non VS1K Compatable Loadboard", "Failed");
                dlogPassed = false;
                return(dlogPassed);
            }

            bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(slot);
            cout << endl;
            if (!chickletOK) 
            {
                DCV::GenericDlog::DLogFailMessage(slot,0,0, "Chicklet Compatibility", "Failed");
                dlogPassed = false;
                return(dlogPassed);
            }

        }
        else // if no loadboard present datalog pass will not fail the checker but a "u" (untested) will NOT appear in the summary
        {
            DCV::GenericDlog::DLogPassMessage((int)slot, 0, 0, "", "");
            return(dlogPassed);
        }

        // -------------------------------------------------------------------------------------------------
        // loadboard is present so perform DUTIO_Tests
        // -------------------------------------------------------------------------------------------------

        // Set flag to disable CheckCableInterlocks
        VIDIAG.SetDebug(VS1K_DEBUG_INTERCONNECT_CHECK, true);

        // -------------------------------------------------------------------------------------------------
        // ALT_VI Inputs Tests
        // -------------------------------------------------------------------------------------------------
        // 

        for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) 
        {
            if (chan_list & (1 << (channel - 1))) 
            {
                UINT chanmask = 1 << (channel - 1);
                PinM testpin = slotpins[channel-1];
                PinML testgroup1    = slotpins[0]+slotpins[1]+slotpins[4]+slotpins[5];       // testgroup1 pins are 1, 2, 5, & 6 -  note that test group 2 are pins 3, 4, 7 & 8
                PinML interlockpins = testgroup1.HasIntersection(testpin) ? slotpins[2]+slotpins[6] : slotpins[0]+slotpins[4]; // select interlock pins 3 & 7 if testpin is in testgroup 1 otherwise select pins 1 & 5

                // Connect the outputs of interlockpins (3 & 7 or 1 & 5)
                VI.Connect (interlockpins, VI_TO_DUT, VI_MODE_REMOTE);
                VIDIAG.ForceV (interlockpins, -2.7);    // set voltage to 3 diode drops in order to set interlock pins to ~gnd
                VI.Gate (interlockpins, VI_GATE_ON);
                TIME.Wait(50e-3);

                // -------------------------------------------------------------------------------------------------
                // Check FORCE & ALT relay connections - Bypasses driver cache using register writes
                // -------------------------------------------------------------------------------------------------

                testID = 100; 
                VIDIAG.WriteRegister(slot, 0, CH_REL_ALT_F, chanmask);
                UINT data = VIDIAG.ReadRegister(slot, 0, CH_REL_ALT_F);
                IO.Print(teststr,  "CH_REL_ALT_F, Register 0x%4x", UnsignedS(CH_REL_ALT_F) );
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel, data, 
                                                     chanmask, chanmask, chanmask, 
                                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

                testID = 101;
                VIDIAG.WriteRegister(slot, 0, CH_REL_FORCE_HI, chanmask);
                data = VIDIAG.ReadRegister(slot, 0, CH_REL_FORCE_HI);
                IO.Print(teststr,  "CH_REL_FORCE_HI, Register 0x%4x", UnsignedS(CH_REL_FORCE_HI) );
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel, data, 
                                                     chanmask, chanmask, chanmask, 
                                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);


                // -------------------------------------------------------------------------------------------------
                // Measure DUTIO through OVI chicklet on UILB
                // -------------------------------------------------------------------------------------------------
                FloatM fv = 10.0, vrange = 100.0, currclamp = 10e-3;
                VI.Force(testpin, VI_FORCE_V, fv, vrange, currclamp );
                VI.Gate (testpin, VI_GATE_ON);
                VI.InitializeMeasure (testpin);
                VI.SetMeasureSamples (testpin, msrSamples);
                VI.SetMeasureIRange (testpin, 2e-3);
                VIDIAG.WriteChannelDAC(slot, channel, true, 5e-3, 0.0);
                TIME.Wait(400e-3);
                FloatM Imeas;
                double Iexpected = 1.58e-3;
                VI.MeasureIAverage (testpin, Imeas, Iexpected);

                testID = 200;
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel,
                                                     Imeas[SITE_1],
                                                     Iexpected,
                                                     Iexpected * 0.80, Iexpected * 1.20,   // lower & upper limits
                                                     DLOG_SCALE_NONE,
                                                     DLOG_UNIT_AMP,
                                                     "Imeasure ALT_VI Inputs Test");

                // Put channel isinks back to default value
                VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
                TIME.Wait(20e-3);

                // -------------------------------------------------------------------------------------------------
                // Check FORCE & ALT relay disconnections - Need to disconnect because we bypassed driver for connect
                // -------------------------------------------------------------------------------------------------
                VI.ForceV (testpin, 0.0); 
                VI.Gate (testpin, VI_GATE_OFF_LOZ);
                VI.Disconnect (testpin);

                //word = VIDIAG.ReadRegister(slot, 0, CH_REL_GUARDS);
                //cout <<  "CH_REL_GUARDS :"  << hex << word << dec << endl;

                testID = 300;
                chanmask = 0;
                VIDIAG.WriteRegister(slot, 0, CH_REL_ALT_F, chanmask);
                data = VIDIAG.ReadRegister(slot, 0, CH_REL_ALT_F);
                IO.Print(teststr,  "CH_REL_ALT_F, Register 0x%4x", UnsignedS(CH_REL_ALT_F) );
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel, data, 
                                                     chanmask, chanmask, chanmask, 
                                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);

                testID = 301;
                chanmask = 0;
                VIDIAG.WriteRegister(slot, 0, CH_REL_FORCE_HI, chanmask);
                data = VIDIAG.ReadRegister(slot, 0, CH_REL_FORCE_HI);
                IO.Print(teststr,  "CH_REL_FORCE_HI, Register 0x%4x", UnsignedS(CH_REL_FORCE_HI) );
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel, data, 
                                                     chanmask, chanmask, chanmask, 
                                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, teststr);


                VI.ForceV ("ALL_VS1K", 0.0); 
                VI.Gate ("ALL_VS1K", VI_GATE_OFF_LOZ);
                VI.WaitForCharge (testpin+interlockpins);
                VI.Disconnect ("ALL_VS1K");
                TIME.Wait(20e-3);

                // Clear the flags for this channel
                VIDIAG.WriteRegister(slot, 0, CH_ENERGY_CSR, NO_ENERGY << (channel-1));
                VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
                DelayMan->Wait (10e-6);
            }
        } // for (UINT channel

        // Clear the CTRL_SAFETY flag
        VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
        DelayMan->Wait (10e-6);

        // Clear flag to enable CheckCableInterlocks for DUTIO_Tests
        VIDIAG.SetDebug(VS1K_DEBUG_INTERCONNECT_CHECK, false);
        TIME.Wait(20e-3);

    } // if( EnableAllTests || EnableDutI0AltVIChk)

    // -------------------------------------------------------------------------------------------------
    // High Voltage Interconnect Tests using VS1K Interconnect Check Load Board
    // -------------------------------------------------------------------------------------------------
    // 

    if( EnableAllTests || EnableDutIOHVInterconnectChk)
    {
        // Check the state of the interlock bits. 
        // Note that the VS1K ckicklet does not ground the interlock pins, so the interlockState will be Low.  
        UINT interlockState = 0;

        UINT readback = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
        UINT interlock1 = (readback & INTERLOCK_CBL1) ? 1 : 0;
        UINT interlock2 = (readback & INTERLOCK_CBL2) ? 1 : 0;

        testID = 1000;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, interlock1, interlockState, interlockState, interlockState, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Cable Interlock 1 not grounded");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, interlock2, interlockState, interlockState, interlockState, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Cable Interlock 2 not grounded");

        if (interlock1 != interlockState || interlock2 != interlockState) 
        {
            DCV::GenericDlog::DLogFailMessage(slot,0,0, "Interlock Pins are grounded - Note that the VS1K ckicklet does not ground the interlock pins.", "");
            dlogPassed = false;

            // Clear the safety flag
            VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
            DelayMan->Wait (10e-6);

            // Put the debug register back
            VIDIAG.WriteRegister(slot, 0, DEBUG_REG, savedebugreg);
            DelayMan->Wait (10e-6);

            return(dlogPassed);
        }

        // Set flag to disable CheckCableInterlocks
        VIDIAG.SetDebug(VS1K_DEBUG_INTERCONNECT_CHECK, true);
        DelayMan->Wait (10e-6);

        for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) 
        {
            if (chan_list & (1 << (channel - 1))) 
            {
                UINT  chanmask      = 1 << (channel - 1);
                PinM  testpin       = slotpins[channel-1];
                PinM  guardpin      = channel % 2 ? slotpins[channel] : slotpins[channel-2]; // for odd testpin chan ground is even gaurd pin (odd chan + 1), for even testpin chan ground is odd gaurd pin (even chan - 1)
                PinML testgroup1    = slotpins[0]+slotpins[1]+slotpins[4]+slotpins[5];       // testgroup1 pins are 1, 2, 5, & 6 -  note that test group 2 are pins 3, 4, 7 & 8
                PinML interlockpins = testgroup1.HasIntersection(testpin) ? slotpins[2]+slotpins[6] : slotpins[0]+slotpins[4]; // select interlock pins 3 & 7 if testpin is in testgroup 1 otherwise select pins 1 & 5
                UINT  interlock1Ch  = testgroup1.HasIntersection(testpin) ? 3 : 1; // select interlock ch 3 & 7 if testpin is in testgroup 1 otherwise select ch 1 & 5
                UINT  interlock2Ch  = testgroup1.HasIntersection(testpin) ? 7 : 5; // select interlock ch 3 & 7 if testpin is in testgroup 1 otherwise select ch 1 & 5
                //UINT  interlockChs  = testgroup1.HasIntersection(testpin) ? 0x44 : 0x11; // select interlock ch 3 & 7 if testpin is in testgroup 1 otherwise select ch 1 & 5

                //cout << "testpin : " << testpin << ", ResourceInstance : " << testpin.GetResourceInstance() << endl;
                //cout << "guardpin : " << guardpin << ", ResourceInstance : " << guardpin.GetResourceInstance() << endl;
                //cout << "interlockpins : " << interlockpins << endl;
                //cout << "vs1kpins : " << vs1kpins << endl;
                //cout << "slotpins : " << slotpins << endl;

                // Gate off all channels
                VI.ForceV ("ALL_VS1K", 0.0); 
                VI.Gate ("ALL_VS1K", VI_GATE_OFF_LOZ);
                VI.Disconnect ("ALL_VS1K");
                TIME.Wait(20e-3);

                // Connect the outputs of interlockpins (3 & 7 or 1 & 5)
                VI.Connect (interlockpins, VI_TO_DUT, VI_MODE_REMOTE);
                VIDIAG.ForceV (interlockpins, -2.7);    // set voltage to 3 diode drops in order to set interlock pins to ~gnd
                VI.Gate (interlockpins, VI_GATE_ON);
                TIME.Wait((!EnableDutI0AltVIChk ? 300e-3 : 50e-3));

                // Check the state of the interlock bits. 
                // Note that sinking somewhat more than 333uA out of interlock pins enables the interlock, so the interlockState will be High.  
                interlockState = 1;

                readback = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
                interlock1 = (readback & INTERLOCK_CBL1) ? 1 : 0;
                interlock2 = (readback & INTERLOCK_CBL2) ? 1 : 0;

                testID = 1100;
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, interlock1, interlockState, interlockState, interlockState, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Cable Interlock 1  grounded");
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, interlock2, interlockState, interlockState, interlockState, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Cable Interlock 2  grounded");

                // Connect the outputs of the testpins 
                VI.Connect (testpin, VI_TO_DUT, VI_MODE_REMOTE); // note that the guard of testpin will be at the force voltage

                // Connect the guardpin channel to ground
                VI.Connect (guardpin, VI_TO_DUT, VI_MODE_REMOTE); // note that the guard of testpin will be at the force voltage
                VI.SetGuardDisconnectMode (guardpin, VI_GUARD_GROUNDED);
                VI.Disconnect (guardpin);
                TIME.Wait(2e-3);

                // Force 300V on testpin
                // Measure ammeter currents of testpin
                // Expect close to 200uA (300v/1.5M)
                FloatM fv = 30.0, vrange = 100.0, currclamp = 1e-3;
                VI.Force(testpin, VI_FORCE_V, fv, vrange, currclamp );
                VI.Gate (testpin, VI_GATE_ON);
                VI.SetMeasureSamples (testpin, msrSamples);
                VI.SetMeasureIRange (testpin, 2e-3);
                VIDIAG.WriteChannelDAC(slot, channel, true, 5e-3, 0.0);
                TIME.Wait(20e-3);

                FloatM Imeas;
                FloatM1D ImeasData;
                FloatM1D VmeasData;
                double expected = fv[SITE_1]/1.5e6; // Expect close to 200uA (300v/1.5M)
                double tol = expected * 0.20;
                double hiLimit = expected + tol;
                double loLimit = expected - tol;
                VI.MeasureIAverage (testpin, Imeas, expected);

                // Put channel isinks back to default value
                VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
                TIME.Wait(20e-3);

                testID = 1400;
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel,
                                                     Imeas[SITE_1],
                                                     expected,
                                                     loLimit, hiLimit,   // lower & upper limits
                                                     DLOG_SCALE_AUTO,
                                                     DLOG_UNIT_AMP,
                                                     "Imeasure High Voltage Interconnect Test");

                // Measure still disconnected V_MH and V_ML of testpin 
                // Expect near zero volts.
                FloatM Vmeas;
                expected = 0.0;
                tol = 2.0;
                hiLimit = expected + tol;
                loLimit = expected - tol;
                VI.InitializeMeasure (testpin);
                VI.SetMeasureSamples (testpin, msrSamples);
                VI.StartMeasure (testpin, VI_MEASURE_MS_HS, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage (testpin, Vmeas, expected);

                testID = 400;
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel,
                                                     Vmeas[SITE_1],
                                                     expected,
                                                     loLimit, hiLimit,   // lower & upper limits
                                                     DLOG_SCALE_NONE,
                                                     DLOG_UNIT_VOLT,
                                                     "V_MH Disconnected High Voltage Interconnect Test");

                VI.InitializeMeasure (testpin);
                VI.SetMeasureSamples (testpin, msrSamples);
                VI.StartMeasure (testpin, VI_MEASURE_MS_LS, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage (testpin, Vmeas, expected);

                testID = 1401;
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel,
                                                     Vmeas[SITE_1],
                                                     expected,
                                                     loLimit, hiLimit,   // lower & upper limits
                                                     DLOG_SCALE_NONE,
                                                     DLOG_UNIT_VOLT,
                                                     "V_ML Disconnected High Voltage Interconnect Test");

                // Connect V_MH and V_ML of testpin
                // Measure V_MH and V_ML of testpin 
                // Expect V_MH =~200v & V_ML =~100v for 300V force
                expected = fv[SITE_1] * (1.0e6/1.5e6);
                tol = 3.0;
                hiLimit = expected + tol;
                loLimit = expected - tol;
                VI.ConnectMS (testpin, VI_CONNECT_MS_BOTH);
                TIME.Wait(2e-3);
                VI.SetMeasureSamples (testpin, msrSamples);
                VI.StartMeasure (testpin, VI_MEASURE_MS_HS, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage (testpin, Vmeas, expected);

                testID = 1500;
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel,
                                                     Vmeas[SITE_1],
                                                     expected,
                                                     loLimit, hiLimit,   // lower & upper limits
                                                     DLOG_SCALE_NONE,
                                                     DLOG_UNIT_VOLT,
                                                     "V_MH Connected High Voltage Interconnect Test");

                // Connect V_ML of testpin
                // Measure V_ML of testpin 
                // Expect V_ML =~100v for 300V force
                expected = fv[SITE_1] * (0.5e6/1.5e6);
                tol = 3.0;
                hiLimit = expected + tol;
                loLimit = expected - tol;
                VI.SetMeasureSamples (testpin, msrSamples);
                VI.StartMeasure (testpin, VI_MEASURE_MS_LS, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage (testpin, Vmeas, expected);

                testID = 1501;
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel,
                                                     Vmeas[SITE_1],
                                                     expected,
                                                     loLimit, hiLimit,   // lower & upper limits
                                                     DLOG_SCALE_NONE,
                                                     DLOG_UNIT_VOLT,
                                                     "V_ML Connected High Voltage Interconnect Test");


                VI.DisconnectMS (testpin);

                // Set flag to enable VS1K_DEBUG_REGISTERS
                //VIDIAG.SetDebug(VS1K_DEBUG_REGISTERS, true);

                // Open the guard output
                VI.Gate (testpin, VI_GATE_OFF_LOZ);
                VI.WaitForCharge (testpin);
                VI.Connect (guardpin, VI_TO_DUT, VI_MODE_REMOTE); // note that the guard of testpin will be at the force voltage
                VI.SetGuardDisconnectMode (guardpin, VI_GUARD_FLOATING);
                VI.Disconnect (guardpin);
                VI.Gate (testpin, VI_GATE_ON);
                TIME.Wait(20e-3);

                // Clear flag to disable VS1K_DEBUG_REGISTERS
                //VIDIAG.SetDebug(VS1K_DEBUG_REGISTERS, false);

                // Measure ammeter currents of channels 1 & 2
                VI.InitializeMeasure (testpin);
                VI.SetMeasureSamples (testpin, msrSamples);
                VI.SetMeasureIRange (testpin, 2e-3);

                // Set the current sink to 5mA so we lose energy faster
                VIDIAG.WriteChannelDAC(slot, channel, true, 5e-3, 0.0);
                TIME.Wait(20e-3);

                expected = 0.0; 
                tol = 4e-6;
                hiLimit = expected + tol;
                loLimit = expected - tol;
                VI.MeasureIAverage (testpin, Imeas, expected);

                // Put channel isinks back to default value
                VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
                TIME.Wait(20e-3);

                testID = 1600;
                dlogPassed &= DCV::GenericDlog::DLog(testID, slot, channel,
                                                     Imeas[SITE_1],
                                                     expected,
                                                     loLimit, hiLimit,   // lower & upper limits
                                                     DLOG_SCALE_AUTO,
                                                     DLOG_UNIT_AMP,
                                                     "Imeasure Guard Disconnected High Voltage Interconnect Test");

                VI.ForceV ("ALL_VS1K", 0.0); 
                VI.Gate ("ALL_VS1K", VI_GATE_OFF_LOZ);
                VI.WaitForCharge (testpin+interlockpins);
                VI.Disconnect ("ALL_VS1K");
                TIME.Wait(20e-3);
            } // if (chan_list

            // Clear the flags for this channel
            VIDIAG.WriteRegister(slot, 0, CH_ENERGY_CSR, NO_ENERGY << (channel-1));
            VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
            DelayMan->Wait (10e-6);

        } // for (UINT channel

        // Clear the safety flag
        VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
        DelayMan->Wait (10e-6);

        // Clear flag to enable CheckCableInterlocks for DUTIO_Tests
        VIDIAG.SetDebug(VS1K_DEBUG_INTERCONNECT_CHECK, false);
        DelayMan->Wait (10e-6);

    } // if( EnableAllTests || EnableDutIOHVInterconnectChk)

    // Put the debug register back
    VIDIAG.WriteRegister(slot, 0, DEBUG_REG, savedebugreg);

    // Shut bulk back off for safety
    VIDIAG.SetBulkSupply(slot, 0.0, 0.0);
    VIDIAG.PowerBulkSupply(slot, false);
    TIME.Wait(100e-3);

    return(dlogPassed);

}



//////////////////////////////////////////////////////////////////////////////////////
// Utility functions
//////////////////////////////////////////////////////////////////////////////////////



// Find an edge in the captured data, and calculate the rise time between the two
// specified thresholds, in units of the supplied period.
// See also _Rise_Time().
UINT VS1K_CHECKER::_Fall_Time(double *data, UINT samples, double lothresh, double hithresh, UINT period)
{
    UINT ret;
    
    UINT hisample = samples/2;
    UINT losample = hisample;
    UINT interval = samples/4;
    
    do {
        if (data[losample] < hithresh)
            losample -= interval;
        else
            losample += interval;
        
        if (data[hisample] > lothresh)
            hisample +=  interval;
        else
            hisample -= interval;
        
        interval /= 2;
    }
    while (interval != 0);
        
    hisample--;    // want the one below the threshold
    
    // If the samples are at the boundaries, we didn't find an edge, so return rise time = 0    
    if ((losample == 0) || (losample == samples) || (hisample == 0) || (hisample == samples))
        ret = 0;
    else
        ret = (hisample - losample) * period;
    
    return(ret);
    
}


// Find an edge in the captured data, and calculate the rise time between the two
// specified thresholds, in units of the supplied period.
// See also _Fall_Time().
UINT VS1K_CHECKER::_Rise_Time(double *data, UINT samples, double lothresh, double hithresh, UINT period)
{
    UINT ret;
    
    UINT hisample = samples/2;
    UINT losample = hisample;
    UINT interval = samples/4;
    
    do {
        if (data[losample] > lothresh)
            losample -= interval;
        else
            losample += interval;
        
        if (data[hisample] < hithresh)
            hisample += interval;
        else
            hisample -= interval;
        
        interval /= 2;
    }
    while (interval != 0);
    
    hisample--;    // want the one below the threshold
    
    // If the samples are at the boundaries, we didn't find an edge, so return rise time = 0    
    if ((losample == 0) || (losample == samples) || (hisample == 0) || (hisample == samples))
        ret = 0;
    else
        ret = (hisample - losample) * period;
    
    return(ret);
    
}


// Test a single voltage for a single channel, also through the sense paths if "thorough" is specified
bool VS1K_CHECKER::_Test_One_Voltage(UINT slot, UINT channel, double fv, double vrange, bool highvoltage, double mvrange, bool thorough, int& testID)
{

    double lo_tol, hi_tol;
    bool dlogPassed = true;

    const UINT samples = 128;
    const double timeout = 500e-3;  // arbitrarily large
    const double lo_zero = -1.5; //-0.7;
    const double hi_zero = 1.5; //0.7;

    // Smaller voltages require a wider tolerance, since this must pass without cal
    if (fabs(fv) <= 10.0) {
        lo_tol = 0.5;
        hi_tol = 1.5;
    }
    else {
        lo_tol = 0.85;
        hi_tol = 1.15;
    }

    // Set voltage mode
    if (highvoltage)
        VIDIAG.SetCompensation(slot, channel, VI_COMP_MIN_RISE_TIME);
    else
        VIDIAG.SetCompensation(slot, channel, VI_COMP_MIN_SETTLING_TIME);

    // Set the voltage, and measure it
//    PinML slotpin = _GetPinForSlotChannel(slot, channel);
//    cout << "slotpin : " << slotpin << endl;
    VIDIAG.ForceVChannel(slot, channel, fv, vrange);
    TIME.Wait(10e-3);
    
    VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_HI_FORCE_100, VM_MUX_M_GND); // same as ConnectVM(slot, channel, VI_MEASURE_V)
    TIME.Wait(2e-3);
    
    VIDIAG.SetMeasureVChannel(slot, channel, mvrange, samples);

    // Take a measurement
    VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);
    bool timedout = VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);
    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (UINT)(timedout ? 1 : 0), 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Measurement timeout, force_hi");

    double value = VIDIAG.ReadMeasureAverageChannel(slot, channel, VI_MEASURE_V, samples, mvrange);
    if (fv == 0.0)
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, 0.0, lo_zero, hi_zero,
                                 DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Voltage, force_hi");
    else if (fv < 0.0)
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, fv, 
                      fv*hi_tol+lo_zero, fv*lo_tol+hi_zero, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Voltage, force_hi");

    else
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, fv, 
                      fv*lo_tol+lo_zero, fv*hi_tol+hi_zero, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Voltage, force_hi");


    if (thorough) {

        // Measure through force and sense lines
        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_SENSE_P, VM_MUX_M_GND);

        // also connect REL_MEAS_FORCE_P
        VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_FORCE, REL_MEAS_FORCE_P << (channel - 1));
        TIME.Wait(2e-3);

        // Take a measurement
        VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);
        timedout = VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (UINT)(timedout ? 1 : 0), 0, 0, 0, DLOG_SCALE_AUTO, DLOG_UNIT_INT, "Measurement timeout, sense_p");

        value = VIDIAG.ReadMeasureAverageChannel(slot, channel, VI_MEASURE_V, samples, mvrange);

        if (fv == 0.0)
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, 0, lo_zero, hi_zero, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Voltage, sense_p");
        else if (fv < 0.0) 
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, fv, fv*hi_tol+lo_zero, fv*lo_tol+hi_zero, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Voltage, sense_p");
        else
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, fv, fv*lo_tol+lo_zero, fv*hi_tol+hi_zero, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Voltage, sense_p");

        // Now do sense_m, through the negative because this is what we give the user
        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_SENSE_M);

        //leave FORCE_P, also connect REL_MEAS_SHORT
        VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_SHORT, REL_MEAS_SHORT << (channel - 1));
        TIME.Wait(2e-3);
        
        // Take a measurement
        VIDIAG.StartMeasureChannel(slot, channel, samples, VI_MEASURE_V);
        timedout = VIDIAG.WaitForMeasureDone(slot, channel, VI_MEASURE_V, timeout);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (UINT)(timedout ? 1 : 0), 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_INT, "Measurement timeout, sense_m");

        value = VIDIAG.ReadMeasureAverageChannel(slot, channel, VI_MEASURE_V, samples, mvrange) * -1.0;

        if (fv == 0.0)
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, 0, lo_zero, hi_zero, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Voltage, sense_m");
        else if (fv < 0.0)
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, fv, fv*hi_tol+lo_zero, fv*lo_tol+hi_zero, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Voltage, sense_m");
        else
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, fv, fv*lo_tol+lo_zero, fv*hi_tol+hi_zero, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Voltage, sense_m");

        VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_FORCE, 0);
        VIDIAG.WriteRegister(slot, 0, CH_REL_MEAS_SHORT, 0);
    }

    // Shut the channel off
    VIDIAG.ForceVChannel(slot, channel, 0.0, vrange);
        
    return(dlogPassed);
    
}

PinML VS1K_CHECKER::_GetPinsForSlot( UINT slot)
{
    PinML vs1kpins("ALL_VS1K"); // All pins from adapter board.
    PinML slotpins;
    
    // get index of first pin in slot
    PinM  firstpin = _GetPinForSlotChannel(slot, 1);
    int firstpindx = vs1kpins.Find(firstpin);

    // get the 8 pins for the slot
    for( int idx =0; idx < 8 && vs1kpins[firstpindx + idx].ValidPin(); idx++ )
    {
        slotpins += vs1kpins[firstpindx + idx];
    }

   return( slotpins);
}

PinM VS1K_CHECKER::_GetPinForSlotChannel( UINT slot, UINT channel)
{
    PinML vs1kpins("ALL_VS1K"); // All pins from adapter board.
    PinM pin;
    
    // get pin for slot channel
    for( int pindx = 0; pindx < vs1kpins.GetNumPins() ; pindx++) 
    {
        pin = vs1kpins[pindx];
        if( (vs1kpins[pindx].GetSlotNumber() == slot) && (vs1kpins[pindx].GetSlotChannel() == channel) )
        {
            pin = vs1kpins[pindx];
            break;
        }
//        else
//        {
//            cout << "_GetPinForSlotChannel() FAILED: Could not find pin for slot " << slot << ", channel " << channel << endl;
//        }
    }
    return (pin);
}


//////////////////////////////////////////////////////////////////////////////////////
// Get Optool Opvar Utility functions - remove when VS1K diags are derived from DCVBase
//////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////
// Plot routines
//////////////////////////////////////////////////////////////////////////////////////

void VS1K_CHECKER::PlotXYArrayOfFloatS1D(
                                        ArrayOfFloatS1D& inArray,           // the ArrayOfFloatS1D
                                        const FloatS&  sampleDelay,         // time delay between samples
                                        const StringS& plotFileName,        // plotFileName,
                                        const StringS& title,               // plotTitle,
                                        const StringS& xLabel,              // XLabel,
                                        const StringS& yLabel,              // YLabel,
                                        const StringS& serialNumber,        // Serial Number of board
                                        const StringS& seriesPrefix,        // SeriesPrefix,
                                        const StringS1D& seriesStringS1D,   // seriesStringArray,
                                        const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
                                        const BoolS& savePngBool,           // save a plot in png file format
                                        const BoolS& showGridBool,          // Show Grid
                                        const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
                                        )
{

    IntS xyDataIdx;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim2Size = inArray[0].GetSize();

    // x-axis indices
    FloatS1D xData(dim2Size, 0.0);
    for(UnsignedS sample = 0; sample < dim2Size; ++sample)
        xData[sample] = sample*sampleDelay;

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option-1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot
    }// for( UnsignedS dim1Option

    FloatS2D    currentXYdata(ySize,dim2Size);  // XY plot series    
    StringS1D   XYheader(ySize,"");
    xyDataIdx = 0;
    XYheader[0] = title; // seriesDescription;
    currentXYdata[xyDataIdx]=xData;
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option-1] == false) continue;

        XYheader[++xyDataIdx] = seriesPrefix+" "+seriesStringS1D[dim1Option-1]; //+dim1Option.GetText();
        currentXYdata[xyDataIdx] = inArray[dim1Option-1];
    }// for( UnsignedS dim1Option

    if( EnablePlot )
    {
        GNUPlotSV  plotSV(plotFileName, title);
        if( savePngBool )
            plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else
            plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid( showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(currentXYdata,XYheader,"", "", false, false);          
        if( savePngBool )
            plotSV.DoPlot("/tmp/VS1K_"+plotFileName+"_"+serialNumber+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

    //if( EnableWriteTmpPlotFiles ) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/VS1K_")+plotFileName+"_"+serialNumber+".txt");
    WriteSVArray(currentXYdata, XYheader, StringS("/tmp/VS1K_")+plotFileName+"_"+serialNumber+".txt");

} // PlotXYArrayOfFloatS1D()

