/*************************************************************************\
* (c) Copyright 2012, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// File:        DcvPowerMonitor.cpp
//
// History:     11/05/2012 Ming Fu.  Rev. 1.0  Created
//
// Description: This is a common file for Power Monitor Test. To support  
//              a different type of power monitor controller rather than
//              MAX16046, please add a new routine in doPowerMonitorTest().
//              The power monitor info (dcvPwrMonInfo) structure needs to
//              be filled by the caller and the routine will do the test.
//
//////////////////////////////////////////////////////////////////////////

#include <cmath>
#include "dev/DcvPowerMonitor.h"
#include "testerbus/manager/TesterBusIf.h"        // for Core::TesterBusIf
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "genericDlog.h"      // for GenericDlog::
#include "instrument_generic/i2c/I2cGpio.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/Instrument.h" // Resource::Instrument
#include "UDSDiagSupport.h"                                 // for DiagSupportLib::GetTaskLimits()
#include "utl_PinML.h"    // for utl_IPinML

using namespace LTXC;
using namespace UTL;
using namespace DCVAPI;

bool PwrMonTest_MAX16046(const dcvPwrMonInfo &pwrMonInfo, const utl_IPinML &pinsToTest);
bool PwrMonTest_ADM1266(const dcvPwrMonInfo &pwrMonInfo, const utl_IPinML &pinsToTest);
bool PwrMonRevision_ADM1266(const dcvPwrMonInfo &pwrMonInfo, const utl_IPinML &pinsToTest);

/********************************************************************
 * Common Function: doPowerMonitorTest()
 ********************************************************************/
bool DcvPowerMonitor::doPowerMonitorTest(const dcvPwrMonInfo &pwrMonCtxt, const utl_IPinML &pinsToTest)
{
    bool status=true;

    // Device: MAX16046
    if (pwrMonCtxt.partName == "MAX16046") {
        status &= PwrMonTest_MAX16046(pwrMonCtxt, pinsToTest);
    } 

    // Device: ADM1266
    else if (pwrMonCtxt.partName == "ADM1266") {
        status &= PwrMonTest_ADM1266(pwrMonCtxt, pinsToTest);
    } 

    // Device: TBD
    else if (pwrMonCtxt.partName == "TBD") {
        // Add different device here
    } 
    
    else { 
        DCV::GenericDlog::DLogTestMessage(1, "ERROR in DcvPowerMonitor() Unrecognized component name", pwrMonCtxt.partName.c_str());
        status = false;
    }
 
    return status;
}

/********************************************************************
 * Common Function: displayPowerMonitorRevision()
 ********************************************************************/
bool DcvPowerMonitor::displayPowerMonitorRevision(const dcvPwrMonInfo &pwrMonCtxt, const utl_IPinML &pinsToTest)
{
    bool status=true;

    // Device: MAX16046
    if (pwrMonCtxt.partName == "MAX16046") {
        DCV::GenericDlog::DLogTestMessage(1, "ERROR in DcvPowerMonitor(): Firmware revision not supported for", pwrMonCtxt.partName.c_str());
        status = false;
    } 

    // Device: ADM1266
    else if (pwrMonCtxt.partName == "ADM1266") {
        status &= PwrMonRevision_ADM1266(pwrMonCtxt, pinsToTest);
    } 

    // Device: TBD
    else if (pwrMonCtxt.partName == "TBD") {
        // Add different device here
    } 
    
    else { 
        DCV::GenericDlog::DLogTestMessage(1, "ERROR in DcvPowerMonitor() Unrecognized component name", pwrMonCtxt.partName.c_str());
        status = false;
    }
 
    return status;
}

/********************************************************************
 * Power Monitor Test for device MAX16046
 ********************************************************************/
//-------------------------------------------------------------------
//                  MAX16046 I2C slave address
//-------------------------------------------------------------------
//  A0   |  Slave Address |  MAX16046 Addr  |  ChipId
//-------------------------------------------------------------------
//  0    |  1010 00XR     |  SEQ A    0xA0  |  0
//  1    |  1010 01XR     |  SEQ B    0xA4  |  2
//-------------------------------------------------------------------
// Note: X = Don't care, 
//       R = Read/Write select bit
//-------------------------------------------------------------------

// Command Codes for block read, block write, and others
#define MAX16046_WRITE_BLOCK             0x94
#define MAX16046_READ_BLOCK              0x95
#define MAX16046_REBOOT_EEPROM           0x96
#define MAX16046_TRIGGER_FAULT           0x97
#define MAX16046_EXTENDED_ACCESS_ON      0x98
#define MAX16046_EXTENDED_ACCESS_OFF     0x99
#define MAX16046_EEPROM_ACCESS_ON        0x9A
#define MAX16046_EEPROM_ACCESS_OFF       0x9B

// ADC Conversion Register Address
#define MAX16046_EXTENDED_ADDR_ADC1      0x00
#define MAX16046_EXTENDED_ADDR_ADC9      0x10 

// Voltage Range Selections
#define MAX16046_RANGE_SELECT_START      0x0F 
#define MAX16046_RANGE_SELECT_0          5.46e-3
#define MAX16046_RANGE_SELECT_1          2.73e-3
#define MAX16046_RANGE_SELECT_2          1.36e-3
#define MAX16046_RANGE_SELECT_3          0.0

// Total number of channels
#define MAX16046_TOTAL_CHANNELS          12

static int verbose(0);

bool PwrMonTest_MAX16046(const dcvPwrMonInfo &pwrInfo, const utl_IPinML &pinsToTest)
{
    bool status=true, simMode=false;
    int  baseAddr=0xA0, devAddr, chipId;
    int  voltMSB[MAX16046_TOTAL_CHANNELS];
    int  voltLSB[MAX16046_TOTAL_CHANNELS];
    double rangeSel[MAX16046_TOTAL_CHANNELS];
    double voltage=0.0;
    const char* busName;
    unsigned char adc1[17], adc9[9], adcCfg[5];
    char  dlogMsg[128];
    char  dlogAdcStr[128];
    char  dlogAdcMsg[128];

    // Check the size of the chanList[] array
    if (pwrInfo.numOfChToTest > MAX16046_TOTAL_CHANNELS) {
        snprintf(dlogMsg, sizeof(dlogMsg),
            "ERROR: the requested number of channels(%lu) exceeds maximum(%d) for the MAX16046",
            pwrInfo.numOfChToTest, MAX16046_TOTAL_CHANNELS);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
        return false;
    }

    // Get test mode
    simMode = SYS.TesterSimulated();

    // Get test info
    busName = pwrInfo.busName.c_str();
    devAddr = pwrInfo.devAddr;
    chipId  = (devAddr & ~baseAddr) / 2;

    // Get tester bus resource
    Core::Resource rsrc;    
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

	std::set <int >slotsToTest;
	for (utl_IPinMLIter iPinsIter = pinsToTest.Begin(); !iPinsIter.End(); iPinsIter++)
	{
		int slotNum = (*iPinsIter).GetBoardSlot();
		slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
	}

	// initialize the first element since it won't be set anywhere.
	adc1[0]=0;
	adc9[0]=0;
	adcCfg[0]=0;

	std::set <int > ::iterator slot_iter;
	for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
	{
		int slot = (*slot_iter++);
        int voltNum=0;
        int j=0;

        // regFmt = 0: bus register. set the right segment
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        // I2C setup
        Core::I2C_Bus       &i2c(instr->getBus().getI2cBus(busName));
        Core::I2C_Gpio      cmdI2c(i2c, devAddr);        
        Core::I2C_EepromT0  eepI2c(instr->getInstrInfo(), "PwrMon", i2c, chipId, 512);
        
        // Enable Extened Access and disable EEPROM Access
        cmdI2c.setGpio(hwc, MAX16046_EXTENDED_ACCESS_ON);
        cmdI2c.setGpio(hwc, MAX16046_EEPROM_ACCESS_OFF);

        // Do byte read of 16 bytes + count (ADC 1-8)
        for(int i(0); i < (sizeof(adc1)-1); ++i)
            eepI2c.read(hwc, MAX16046_EXTENDED_ADDR_ADC1+i, &adc1[i+1], 1); 

        // Do byte read of 8 bytes + count (ADC 9-12) 
        for(int i(0); i < (sizeof(adc9)-1); ++i)
            eepI2c.read(hwc, MAX16046_EXTENDED_ADDR_ADC9+i, &adc9[i+1], 1); 

        // Disable Extened Access and enable EEPROM Access
        cmdI2c.setGpio(hwc, MAX16046_EXTENDED_ACCESS_OFF);
        cmdI2c.setGpio(hwc, MAX16046_EEPROM_ACCESS_ON);

        // Do byte read of 3 bytes + count (eeprom addr 0x0F, ADC range)
        for(int i(0); i < (sizeof(adcCfg)-1); ++i)
            eepI2c.read(hwc, MAX16046_RANGE_SELECT_START+i, &adcCfg[i+1], 1); 

        // Disable eeprom access
        cmdI2c.setGpio(hwc, MAX16046_EXTENDED_ACCESS_OFF);
        
        // Debug print
        if (verbose) {
            dlogAdcMsg[0] = '\0'; //just to be sure
            for (int i=1; i<sizeof(adc1)-1; i=i+2) {
                snprintf(dlogAdcStr, sizeof(dlogAdcStr), "0x%02X%02X ", 
                        adc1[i], adc1[i+1]);
                strcat (dlogAdcMsg, dlogAdcStr);
            }
            snprintf(dlogMsg, sizeof(dlogMsg),  "adc 1-8 : %s", dlogAdcMsg);
            DCV::GenericDlog::DLogTestMessage(1, dlogMsg);

            dlogAdcMsg[0] = '\0'; 
            for (int i=1; i<sizeof(adc9)-1; i=i+2) {
                snprintf(dlogAdcStr, sizeof(dlogAdcStr), "0x%02X%02X ", 
                        adc9[i], adc9[i+1]);
                strcat (dlogAdcMsg, dlogAdcStr);
            }
            snprintf(dlogMsg, sizeof(dlogMsg),  "adc 9-12: %s", dlogAdcMsg);
            DCV::GenericDlog::DLogTestMessage(1, dlogMsg);

            dlogAdcMsg[0] = '\0';
            for (int i=1; i<sizeof(adcCfg)-1; i=i+2) {
                snprintf(dlogAdcStr, sizeof(dlogAdcStr), "0x%02X%02X ", 
                        adcCfg[i], adcCfg[i+1]);
                strcat (dlogAdcMsg, dlogAdcStr);
            }
            snprintf(dlogMsg, sizeof(dlogMsg),  "adc cfg : %s", dlogAdcMsg);            
            DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
        }

        // ADC 1-8 MSB/LSB Conversion
        for (int i=1; i<sizeof(adc1)-1; i=i+2) {
            voltMSB[voltNum] = adc1[i];
            voltLSB[voltNum] = adc1[i+1];
            voltNum++;
        }

        // ADC 9-12 MSB/LSB Conversion
        for (int i=1; i<sizeof(adc9)-1; i=i+2) {
            voltMSB[voltNum] = adc9[i];
            voltLSB[voltNum] = adc9[i+1];
            voltNum++;
        }

        // Voltage range selection
        for (int k=0; k<voltNum; k++) {
          if (simMode) { // simulation mode
            rangeSel[k] = MAX16046_RANGE_SELECT_0;
          }
          else{
            int idx = (k/4)+1; //0,1,2
            int shiftBy= (k % 4) *2; //0,2,4,6
            int vRange=0;

            if (idx<sizeof(adcCfg))
              vRange= (adcCfg[idx] >> shiftBy) & 0x3;
            
            switch 	(vRange){
            case ( 0):   rangeSel[k] = MAX16046_RANGE_SELECT_0;
              break;
            case ( 1):   rangeSel[k] = MAX16046_RANGE_SELECT_1;
              break;
            case ( 2):   rangeSel[k] = MAX16046_RANGE_SELECT_2;     
              break;
            case ( 3):   rangeSel[k] = MAX16046_RANGE_SELECT_3;
              break;
            }
            // std:cout<<"in PowerMon idx="<<idx<<" shiftBy="<<shiftBy<<" vRange="<<vRange
            //    <<" adcCfg["<<idx<<"] ="<<adcCfg[idx]
            //    <<" rangeSel["<<k<<"]="<<rangeSel[k]<<std::endl;
          }//else
        }

        int chNum = 0;
        const dcvPwrMonChInfo * it = 0;

        // loop on all the channels in the vector 
        int idx;
        for (it = pwrInfo.chanList, idx = 0; idx < pwrInfo.numOfChToTest; ++it, ++idx)
        {
            chNum = it->channelNum;

            // No connection, skip 
            if ((rangeSel[chNum] == MAX16046_RANGE_SELECT_3) || 
                (it->voltageName.empty()))
            {
                // The input array (chanList) should not contain any unused elements; ignore them.
                continue;
            }

            // Calculate voltages
            if (simMode) {
                voltage = it->voltageExpt;
            } else {
                voltage = ((voltMSB[chNum]<<2) +
                          ((voltLSB[chNum]>>6)&0x3))*rangeSel[chNum];
            }

			double expected(it->voltageExpt);
			double loLim   (it->volLowLimit);
			double hiLim   (it->volHighLimit);

			DiagSupportLib::GetTaskLimits(
				it->voltageName.c_str(), expected, loLim, hiLim,
				it->voltageExpt, it->volLowLimit, it->volHighLimit);
            
			status &= DCV::GenericDlog::DLog(
				/* testID   */ 100*devAddr + chNum + 1,
				/* slot     */ slot,
				/* chan     */ 0,
				/* value    */ voltage,
				/* expected */ expected,
				/* loLim    */ loLim,
				/* hiLim    */ hiLim,
				/* scaling  */ DCV::DLOG_SCALE_NONE,
				/* units    */ DCV::DLOG_UNIT_VOLT,
				/* comment  */ it->voltageName.c_str(),
				/* digits   */ 3);

        }
    } //for(Core::RsrcItemIter

    return status;

} // end PwrMonTest_MAX16046()


/********************************************************************
 * Power Monitor Test for device ADM1266
 ********************************************************************/

// Command Codes for block read, block write, and others
#define ADM1266_ALL_READ_VOUT      0xE8

// Total number of channels
#define ADM1266_TOTAL_CHANNELS          17

bool PwrMonTest_ADM1266(const dcvPwrMonInfo &pwrInfo, const utl_IPinML &pinsToTest)
{
    bool status=true, simMode=false;
    int  baseAddr=0x80, devAddr, chipId;
    unsigned int voutMantissa[ADM1266_TOTAL_CHANNELS];
    unsigned int voutExponent[ADM1266_TOTAL_CHANNELS];
    double voltage=0.0;
    const char* busName;
    int sizeAllReadVout = ADM1266_TOTAL_CHANNELS*3+1;
    unsigned char allReadVout[sizeAllReadVout]; //get read voltage in a single block read
    char  dlogMsg[128];

    // Check the size of the chanList[] array
    if (pwrInfo.numOfChToTest > ADM1266_TOTAL_CHANNELS) {
        snprintf(dlogMsg, sizeof(dlogMsg),
            "ERROR: the requested number of channels(%lu) exceeds maximum(%d) for the PwrMon",
            pwrInfo.numOfChToTest, ADM1266_TOTAL_CHANNELS);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
        return false;
    }

    // Get test mode
    simMode = SYS.TesterSimulated();

    // Get test info
    busName = pwrInfo.busName.c_str();
    devAddr = pwrInfo.devAddr;
    chipId  = (devAddr & ~baseAddr)/2;

    if ((chipId < 0) || (chipId > 15)) {
        snprintf(dlogMsg, sizeof(dlogMsg),
            "ERROR:: Illegal chipId, expected 0-15, ID= %d",chipId);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
        return false;
    }
    
    // Get tester bus resource 
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    
    std::set <int >slotsToTest;
    for (utl_IPinMLIter iPinsIter = pinsToTest.Begin(); !iPinsIter.End(); iPinsIter++)
    {
        int slotNum = (*iPinsIter).GetBoardSlot();
        slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
    }
    
    
    std::set <int > ::iterator slot_iter;
    for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
    {
       	int slot = (*slot_iter++);

        // regFmt = 0: bus register. set the right segment
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        // I2C setup
        Core::I2C_Bus       &i2c(instr->getBus().getI2cBus(busName));


        Cosmos::Mutex::Lock portLock(i2c.getMutex()); // Get access to port.
        i2c.init(hwc,Core::I2C_Bus::S400k);  // Select port and set scan speed.

        unsigned char wcmd[2];
        wcmd[0] = devAddr;
        wcmd[1] = (ADM1266_ALL_READ_VOUT & 0xff);
        unsigned char rcmd(wcmd[0] | 1); // Or in Rd for read switch-over.

        i2c.blockRead(hwc, wcmd, 2, &rcmd, 1, &allReadVout[0], sizeAllReadVout);

        std::string errStr;
        bool err(i2c.hasError(hwc, &errStr));

        if (err){
            snprintf(dlogMsg, sizeof(dlogMsg),  "ERROR:: I2C PwrMon slot %d chipId %d access error: %s", slot, chipId, errStr.c_str());
            DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
        }

        i2c.disable(hwc);   // Done, disable access.

        // Debug print
        if (verbose) {
            std::cout << "ALL_READ_VOUT block read data " << std::endl;
            for (int i=0; i<sizeAllReadVout; i++) {
                std::cout << "byte[ " << i << "] = " << std::hex << allReadVout[i] << std::dec << std::endl;
            }
        }

        // Get mantissa and exponent used to get the voltages
        for (int i=0; i<ADM1266_TOTAL_CHANNELS; i++) {
            voutMantissa[i] = (allReadVout[2*i+2] << 8) + (allReadVout[2*i+1]);
            voutExponent[i] = allReadVout[i+35]&0x1F;
        }

        // Debug print
        if (verbose) {
            std::cout << "ALL_READ_VOUT mantissa and exponent raw data " << std::endl;
            for (int i=0; i<ADM1266_TOTAL_CHANNELS; i++) {
                std::cout << "voutMantissa[ " << i << "] =" << voutMantissa[i] << " (dec)" << std::dec << std::endl;
                std::cout << "voutExponent[ " << i << "] =" << std::hex << voutExponent[i] << " (hex)" << std::dec << std::endl;
            }
        }

        int chNum = 0;
        const dcvPwrMonChInfo * it = 0;

        // loop on all the channels in the vector 
        int idx;
        for (it = pwrInfo.chanList, idx = 0; idx < pwrInfo.numOfChToTest; ++it, ++idx)
        {
            chNum = it->channelNum;

            // Calculate voltages
            if (simMode) {
                voltage = it->voltageExpt;
            } else {
                int exp = 0;
                if(voutExponent[chNum]&0x10)
                    exp = voutExponent[chNum] | ~((1 << 5) - 1); //5-bit 2s-complement to native int
                else
                    exp = voutExponent[chNum];

                double mantissa = voutMantissa[chNum];
                voltage = mantissa * pow(2.0, exp);
            }

            double expected(it->voltageExpt);
            double loLim   (it->volLowLimit);
            double hiLim   (it->volHighLimit);
            
            DiagSupportLib::GetTaskLimits(
                it->voltageName.c_str(), expected, loLim, hiLim,
                it->voltageExpt, it->volLowLimit, it->volHighLimit);
            
            status &= DCV::GenericDlog::DLog(
                /* testID   */ 100*devAddr + chNum + 1,
                /* slot     */ slot,
                /* chan     */ 0,
                /* value    */ voltage,
                /* expected */ expected,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ it->voltageName.c_str(),
                /* digits   */ 3);

        }
    } //for(slot_iter

    return status;

} // end PwrMonTest_ADM1266()

bool PwrMonRevision_ADM1266(const dcvPwrMonInfo &pwrInfo, const utl_IPinML &pinsToTest)
{
    bool status=true, simMode=false;;
    int  baseAddr=0x80, devAddr, chipId;
    const char* busName;
    char  dlogMsg[128];

    // Get test info
    busName = pwrInfo.busName.c_str();
    devAddr = pwrInfo.devAddr;
    chipId  = (devAddr & ~baseAddr)/2;
    
    // Get test mode
    simMode = SYS.TesterSimulated();

    if ((chipId < 0) || (chipId > 15)) {
        snprintf(dlogMsg, sizeof(dlogMsg),
            "ERROR:: Illegal chipId, expected 0-15, ID= %d",chipId);
        DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
        return false;
    }
    
    // Get tester bus resource 
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    
    std::set <int >slotsToTest;
    for (utl_IPinMLIter iPinsIter = pinsToTest.Begin(); !iPinsIter.End(); iPinsIter++)
    {
        int slotNum = (*iPinsIter).GetBoardSlot();
        slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
    }
    
    
    std::set <int > ::iterator slot_iter;
    for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
    {
       	int slot = (*slot_iter++);

        // regFmt = 0: bus register. set the right segment
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        // I2C setup
        Core::I2C_Bus       &i2c(instr->getBus().getI2cBus(busName));


        Cosmos::Mutex::Lock portLock(i2c.getMutex()); // Get access to port.
        i2c.init(hwc,Core::I2C_Bus::S400k);  // Select port and set scan speed.

        // Power Sequencer FW rev is stored in the USER_DATA(0xE3) register
        // in the ADM1266. However, we need to do the following writes
        // to read the data back (per ADI): 0xE3, 0x03, 0x80, 0x00, 0x00
        int rdSize (128);
        unsigned char userDataRead[rdSize]; //get read voltage in a single block read
        unsigned char wcmd[6];
        wcmd[0] = devAddr;
        wcmd[1] = (0xE3);
        wcmd[2] = (0x03);
        wcmd[3] = (0x80);
        wcmd[4] = (0x00);
        wcmd[5] = (0x00);
        unsigned char rcmd(wcmd[0] | 1); // Or in Rd for read switch-over.
        i2c.blockRead(hwc, wcmd, 6, &rcmd, 1, &userDataRead[0], rdSize);
        // Byte 0 contains the data length
        int actualSize = int(userDataRead[1]);        
        if (verbose)
          std::cout << "SIZE: " <<  actualSize  << std::endl;
        std::cout << "Slot: " << slot << " Power Sequencer Addr: 0x" << std::hex << (devAddr >> 1) << std::dec << " Firmware Revision: ";
        for (int i=3; i<actualSize; i++) {
          std::cout << userDataRead[i];
        }
        if (simMode)
          std::cout << "0.0";
        std::cout << std::endl;
        
        std::string errStr;
        bool err(i2c.hasError(hwc, &errStr));

        if (err){
          snprintf(dlogMsg, sizeof(dlogMsg),  "ERROR:: I2C PwrMon slot %d chipId %d access error: %s", slot, chipId, errStr.c_str());
          DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
          status = false;
        }
        
        i2c.disable(hwc);   // Done, disable access.
    } //for(slot_iter

    return status;
} // end PwrMonRevision_ADM1266()
