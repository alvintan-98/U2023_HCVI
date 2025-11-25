//=============================================================================
//
// Classes
//	DPIN96TempSensors
//
// Description
//	This class is to provide APIs to read/write DPIN96 temperature sensors
//
// Copyright © Credence Systems Corporation, 2008,(2009).
//
// This program is the property of Credence Systems Corporation or others from
// whom Credence Systems has obtained a licensing right. It may not be used,
// copied or otherwise reproduced except in accordance with the Terms and
// Conditions of the Agreement.
//
//
// Hien Vu October 2008
//=============================================================================
#include "UtilImpl.h"                // wait()
#include <string>

#include "DPIN96TempSensors.h"

using namespace csc;
using namespace CSC::Services::DPIN96;
using LTXC::Cosmos::MicroSecDelay;

//
// DPIN96TempSensors - constructor
//
DPIN96TempSensors::DPIN96TempSensors(CSCDPIN96CardImp *dpin96):
    dpin(dpin96)
{
}

//
// DPIN96TempSensors - destructor
//
DPIN96TempSensors::~DPIN96TempSensors()
{
}

//
// readVenusSensor - Read the temperature on the Venus sensor of the
//                   specified dpin channel. Perform averaging on the result
//                   with the specified numAvgs. The first call on any sensor
//                   of a DPIN will need extra setups.
//
void DPIN96TempSensors::readVenusSensor(int channel, int numAvgs,
                                      double &temperature,
                                      bool setup)
{
    static const unsigned int PATE_MU0_DIAG_VA_TJ = 0x6;
    static const unsigned int PATE_MU0_DIAG_VB_TJ = 0x7;
    static const unsigned int PATE_MU0_DIAG_WE    = 0x10;  //write enable

    using namespace pate;

    if (setup){
        // Reset the hw
//         dp96DiagReset(IC_RST_GLB);

        dpin->init(0);
        dpin->setDriveModeHiZ(dpin96::SIG_SysAll);

        // Disable the monitoring on all channels
        disableMonitorAllChan();

        // Close ADC Relay mux to monitor bus
        selectAdcMonitor();
        CSCUtilImpl::DMD_wait(0.001);       // UtilImpl.h

        // Set all DACs to range 1
        dpin->loadPateDataByBrdAll(A_PE_PPMU_VR,
                                   Set_Dr_VRange_VR1
                                   | Set_Cmp_VRange_VR1
                                   | Set_FV_VRange_VR1
                                   | Set_Ppmu_VRange_VR1);
    }

    // Close PMU cal bus/monitor relays- each relay connects 16 channels
    closePMUGroupRelay(channel);
    CSCUtilImpl::DMD_wait(0.001);

    connectTestNCalToMonitor(channel);
    CSCUtilImpl::DMD_wait(0.001);

    // Read two temperature junctions.
    double tempV[2] = {0, 0};
    for (int junction=0; junction<2; junction++){
        dpin->loadPateDataByPin(channel,
                                A_PE_PPMU_DIAG,     // PateDiag.h
                                ((junction == 0)?
                                 (PATE_MU0_DIAG_VA_TJ | PATE_MU0_DIAG_WE):
                                 (PATE_MU0_DIAG_VB_TJ | PATE_MU0_DIAG_WE)));

        // Do NumAvgs averaging.
        double value;
        for (int avg=0; avg<numAvgs; avg++){
            CSCUtilImpl::DMD_wait(10.0E-06);
            dpin->startADCConversion();
            CSCUtilImpl::DMD_wait(100.0E-06);
            dpin->getADCMeasResult(value);
            tempV[junction] += value;
        }
        tempV[junction] /= numAvgs;
    }

    // Convert the measured values from Volt to temperature in degrees C.
    temperature = (tempV[0] - tempV[1]) * 1637 - 221;

    // Disable VS-100 from montitor bus before going to next Venus.
    disableMonitorAllChan();
}

//
// readPCBSensors - Read the temperature on the specified PCB dpin sensors.
//                  Perform averaging on the result with the specified
//                  numAvgs. The result will be set to -999.0 if the
//                  temperature is failed to be read.
//
void DPIN96TempSensors::readPCBSensor(int sensor, int numAvgs,
                                     double &temperature)
{
    static const unsigned int ulDataArray[] = {
        0x80000,
        0x180000,
        0x280000,
        0x380000
    };

    dpin->writePageDPIN96Reg(dpin96::Page_IC_0, A_BI_T_ALRM_VAL,
                         ulDataArray[sensor]);

    // Poll until the register is in the read mode or the
    // number of loops exceeds 10.
    bool done = false;
    int count = 0;
    do{
        csc::UINT32 data;
        CSCUtilImpl::DMD_wait(1.0e-3);
        dpin->readPageDPIN96Reg(dpin96::Page_IC_0, A_BI_T_ALRM_VAL,
                            data);
        if ((data & (1 << 21)) != 0)
            done = true;

    }while (!done && count++ < 10);

    // Set the result to -999.0 if failing to read the temp.
    if (!done){
        temperature = -999.0;
        return;
    }

    // Do numAvgs averagings.
    temperature = 0;
    for (int avg=0; avg<numAvgs; avg++){
        csc::UINT32 data;
        dpin->readPageDPIN96Reg(dpin96::Page_IC_0, A_BI_T_ALRM_VAL,
                            data);
        bool bSign = data & 0x8000; //D15
        //D8 carries a weight of 1 degree C
        double dFractionalPart =
            static_cast<double>(data & 0xFF) / 0x100;
        //D14 then is a weight of 64 degree C
        data >>= 0x8;
        double dIntegerPart = static_cast<double>(data & 0x7F);
        double result = dIntegerPart + dFractionalPart;
        result *= bSign ? -1.0 : 1.0;

        temperature += result;
    }

    temperature /= numAvgs;
}

void DPIN96TempSensors::disableMonitorAllChan()
{
    for(csc::UINT32 ch = 0; ch<96; ch++){
        dpin->loadPateDataByPin(ch, A_PE_CENT_MNTR, 2);
    }
}

void DPIN96TempSensors::selectAdcMonitor()
{
    static const unsigned int DP96_MONITOR = 0x100000;
    unsigned int data = DP96_MONITOR;

    if (dpin->getFeature()->getisDD109632Dash10()){
        //connect LOCAL GND to ADC GND
        data |= dpin96::LOCAL_GND_TO_ADC_GND;
    }
    dpin->writePageDPIN96Reg(dpin96::Page_IC_0,
                        A_ANS_ADC_IN_RLY_CNTL, data);
    MicroSecDelay::wait(100);
}

void DPIN96TempSensors::closePMUGroupRelay(int channel)
{
    static const unsigned int DP96_PMU_RELAY_CLOSE_0_23  = 0x1;
    static const unsigned int DP96_PMU_RELAY_CLOSE_24_47 = 0x2;
    static const unsigned int DP96_PMU_RELAY_CLOSE_48_71 = 0x4;
    static const unsigned int DP96_PMU_RELAY_CLOSE_72_95 = 0x8;

    UINT32 addr = A_IC_PE_GRP_SEL;

    if((channel >= 0) && (channel < 24)){
	dpin->writePageDPIN96Reg(dpin96::Page_IC_0, addr,
                            DP96_PMU_RELAY_CLOSE_0_23);
    } else if((channel >= 24) && (channel < 48)){
	dpin->writePageDPIN96Reg(dpin96::Page_IC_0, addr,
                            DP96_PMU_RELAY_CLOSE_24_47);
    } else if((channel >= 48) && (channel < 72)){
	dpin->writePageDPIN96Reg(dpin96::Page_IC_0, addr,
                            DP96_PMU_RELAY_CLOSE_48_71);
    } else if((channel >= 72) && (channel < 96)){
	dpin->writePageDPIN96Reg(dpin96::Page_IC_0, addr,
                            DP96_PMU_RELAY_CLOSE_72_95);
    }
    //  dpin->hardware_Busy(HardwareBusy_ADCIN_CNTL);
}

void DPIN96TempSensors::connectTestNCalToMonitor(int channel)
{
    static const unsigned int PATE_SEL_MU0_VSENSE_0  = 0x80;
    static const unsigned int PATE_SEL_MU0_TEST_CAL  = 0xC0;
    static const unsigned int PATE_MONITOR_OE_ENABLE = 0x3;
    static const unsigned int PATE_SEL_MONITOR_0 = 0x8;   //even chan
    static const unsigned int PATE_SEL_MONITOR_1 = 0xC;   //odd chan

    unsigned int pin;
//     unsigned int chnl = static_cast<unsigned int>(channel);

   //0xC0018C - test & Cal mux
   dpin->loadPateDataByPin(channel, A_PE_PPMU_DIAG,
                             PATE_SEL_MU0_TEST_CAL);

   MicroSecDelay::wait(10);

   //0xC00180 - connect vsense
   dpin->loadPateDataByPin(channel, A_PE_PPMU_CFG,
                             PATE_SEL_MU0_VSENSE_0);
   MicroSecDelay::wait(10);

   //monitor must keep track of even or odd pin on PATE
   if (channel %2) {
      pin = PATE_SEL_MONITOR_1;  //odd
   }else{
      pin = PATE_SEL_MONITOR_0;  //even
   }
   //0xC001C0 - connect sel mon & mon EN
   dpin->loadPateDataByPin(channel, A_PE_CENT_MNTR,
                             pin |
                           PATE_MONITOR_OE_ENABLE);
   MicroSecDelay::wait(10);
}
