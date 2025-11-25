//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2018 by Xcerra, Milpitas, California.                               //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_TxSkewTest.cpp
// Created: Febuary 22, 2018
// Description:
//             Implementation of SD1 Tx signal skew test
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iomanip>
#include <math.h>
#include "SD1_TxSkewTest.h"
#include "SD1_Check_TestID_Registry.h"
#include "UDSDiagSupport.h"
#include <sys/ioctl.h>
#include <linux/usb/tmc.h>
#include <values.h>

#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "core/testerbus/manager/InstrumentTable.h"  // for InstrumentTable
#include "dev/PinGroupFilter.h"

#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"

#include "config/phx_hsi1x/SV3D_RegDefinition.h"

#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "support_lib/helios_sv3/manageHwRuntime.h"  // check dual firmware version


#include "../common/SD1_DiagUtil.h"

#include "support_lib/hsix/cal_data/HSI1xCalData.h"

using namespace    LTXC;
using namespace DCV;
using namespace    LTXC::Core;
using Helios::SV3DResourceConverter;

#define DEBUG_ON                        0
// This is defined in Centos 7.6, but we need it now.
#ifndef USBTMC488_IOCTL_READ_STB
#define USBTMC488_IOCTL_READ_STB	_IOR(USBTMC_IOC_NR, 18, unsigned char)
#endif
#define USING_GPIB                      1       // Select either GPIB or USB interface
#define GPIB_PORT                       3       // GPIB address used
#define SIM_MODE_ENABLE                 1       // Using Cosmos delay function when test is under sim mode.
#define MANUAL_DEBUG_ENABLE             1
#define TEST_CONVERSION                 0
#define COLLECT_SCOPE_SETUP             0            
#define SKIP_SCOPE_NAME_CHECK           1       // Do not check scope name
#define SCOPE_TDS7254_ENABLE            0
#define SCOPE_TDS7404_ENABLE            1
#define PIN_COUNT                       32
#define LOADBOARD_DEBUG                 0   
#define RATE_1600M_BIT_ENABLE           1
#define USE_FIVE_RATE_CAL               0
#define DUMP_DEBUG_CAL_DATA             0

#if (!RATE_1600M_BIT_ENABLE)
#define BASE_RATE                       6400.0  // 6.4 Gbps or 3.2, 1.6 and so on. 6.4, 8, 9.6, 11.2, 12.8
#define RATE_INCREMENT                  1600.0   // 400 Mbps or 200 Mbps, 100 Mbps and so on
#define BASE_RATE_STOP                  12800.0  // 12.8 Gbps
#else
#define BASE_RATE                       1600.0 
#define RATE_INCREMENT                  100.0 
#define BASE_RATE_STOP                  3200.0
#endif
#define RATE_COUNT                      17
#define MAX_FREQUENCY                   17
#define MAX_CHANNEL                     32
#define MAX_GROUP                       8

#include "SD1_scopeInit.h"


#include <iostream>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/poll.h>

#if (USING_GPIB)
#include "gpib_wrapper.h"
#include <dlfcn.h>
#include <string.h>
#else  // USING_GPIB
#include <termios.h>
#include <unistd.h>
#endif  // USING_GPIB

namespace
{
    int const maxHsixTypes(2);
    double const HELIOS_JITTER_LSB(1/pow(2.0, 28));
    unsigned int const HELIOS_JITTER_REG_DATA(0xFFFFFFFF); // 32 bit register value

    int     scope_type(-1);

    int     _verbose(0);
    bool    is_sim(false);
    bool    skip_scope_setup(true);
    bool    file_set_scope(true);
    bool    hw_support(false);
    bool    cal_summary(false);

    double jitterOffset(1.171);
    double jitterSlope(-0.0458);
    double jitterSquare(-0.002654);
    double jitterCubic(0.0001322);

    const double RELAY_RELEASE_TIME = 50e-6;
    const double RELAY_CLOSE_TIME   = 300e-6;
    const int SKEW_CAL        = 1;
    const int INIT_CAL        = 2;
    const int LOAD_CAL_FILE   = 4;
    const int LOAD_CAL_EEPROM = 8;

    int lane_map[32] = { 1,  2,  3,  4,  5,  6,  7,  8,
                         9, 10, 11, 12, 13, 14, 15, 16,
                        17, 18, 19, 20, 21, 22, 23, 24,
                        25, 26, 27, 28, 29, 30, 31, 32
                       };

    int group_channel[MAX_GROUP][4] =
                               { { 0,  1,  2,  3},
                                 { 4,  5,  6,  7},
                                 { 8,  9, 12, 13},
                                 {10, 11, 14, 15},
                                 {16, 17, 18, 20},
                                 {19, 21, 22, 23},
                                 {24, 25, 28, 29},
                                 {26, 27, 30, 31}
                               };

    static int     fine_adjust[RATE_COUNT * MAX_GROUP];
    static int     coarse_adjust[RATE_COUNT * MAX_CHANNEL];
    
    static bool isFirmwareTxOnly(){
        bool isTxOnly = false;
        DiagSupportLib::GetTaskParameter("FirmwareTxOnly", isTxOnly, false);
        return isTxOnly;
    }

    static bool isEqualCalFileandMBDPatGenSN(Core::Instrument *myInstr, Helios::FactoryCalHSI1X *factoryCalData)
    {
        bool snStatus = true;
        std::stringstream  dlogSNMsg;
        std::string moduleName(Helios::UTL_HSI_PATTERN_GENERATOR);
        Core::InstrumentModule &module(myInstr->getModule(moduleName));
        std::string moduleHwSN(module.getId().serialNum());
        
        std::string moduleCalSN("0");
        const Cosmos::KeyNameToken &tPatGenSN(Cosmos::KeyNameToken::get("PatGenSN", true));
        Core::CalData::Attribute attriPatGenSN = factoryCalData->FineAdjust.getElement().getAttribute(tPatGenSN);
        
        if (isFirmwareTxOnly())
            attriPatGenSN = dynamic_cast<Helios::FactoryCalHSI2X*>(factoryCalData)->FineAdjust2.getElement().getAttribute(tPatGenSN);
        if (!attriPatGenSN.empty()) {
            std::string strPatGenSN(attriPatGenSN.value());
            moduleCalSN = strPatGenSN;
            snStatus &=  (moduleHwSN.compare(moduleCalSN) == 0) ? true : false;
        } else {
            snStatus &= false;
        }
        
        return snStatus;
    }

    // lane resource must be set by a caller
    static void restore_cal_data(const utl_IPinML& iPins, Core::Register &reg, int slot, int cal_mode)
    {
        bool isHsi2x = true;
        bool isFineAdjustValid = true;
        bool isCoarseAdjustValid = true;

        Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
        Core::Resource hsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
        hsi2xRsrc &= rsrc;
        if (hsi2xRsrc.any()) {
            isHsi2x = true;
            Helios::HSI2xCalData *calData = 0;
            if (cal_mode & LOAD_CAL_FILE)
                calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo(),Core::InstrCal::READONLY_CAL, true, true);
            else if (cal_mode & LOAD_CAL_EEPROM)
                calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo());
            
            if (isFirmwareTxOnly()){
                isFineAdjustValid = calData->factoryCal.FineAdjust2.isValid();
                isCoarseAdjustValid = calData->factoryCal.CoarseAdjust2.isValid();
            }else{
                isFineAdjustValid = calData->factoryCal.FineAdjust.isValid();
                isCoarseAdjustValid = calData->factoryCal.CoarseAdjust.isValid();
            }

            if (!isEqualCalFileandMBDPatGenSN(instr, &(calData->factoryCal))) {
                GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Cal File expected PatGen Module SN does not match the one installed on the board...cal restore aborted","");
                return;
            }

        } else {
            isHsi2x = false;
            Helios::HSI1xCalData *calData = 0;
            if (cal_mode & LOAD_CAL_FILE)
                calData = &Helios::HSI1xCalData::reference(instr->getInstrInfo(),Core::InstrCal::READONLY_CAL, true, true);
            else if (cal_mode & LOAD_CAL_EEPROM)
                calData = &Helios::HSI1xCalData::reference(instr->getInstrInfo());
            isFineAdjustValid = calData->factoryCal.FineAdjust.isValid();
            isCoarseAdjustValid = calData->factoryCal.CoarseAdjust.isValid();
        }

        if (!isCoarseAdjustValid || !isFineAdjustValid)
        {
            for (int i = 0; i < RATE_COUNT*MAX_CHANNEL; i++)
            {
                coarse_adjust[i] = 0;
            }
            for (int i = 0; i < RATE_COUNT*MAX_GROUP; i++)
            {
                fine_adjust[i] = 0;
            }
            
            Cosmos::ArrayOfInt coarseData(coarse_adjust, RATE_COUNT*MAX_CHANNEL, false);
            Cosmos::ArrayOfInt fineData(fine_adjust, RATE_COUNT*MAX_GROUP, false);

            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();  // wait for delay to complete
            reg.dmaWrite(TX_FIN_CALMEM, fineData);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();  // wait for delay to complete
            reg.dmaWrite(TX_CRS_CALMEM, coarseData);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();  // wait for delay to complete
        }
        else
        {
            Cosmos::ArrayOfInt coarseData;
            Cosmos::ArrayOfInt fineData;

            if (isHsi2x) {
                Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
                
                if (isFirmwareTxOnly()){
                    fineData = calData.factoryCal.FineAdjust2.getElement()[0].getIArray();
                    coarseData = calData.factoryCal.CoarseAdjust2.getElement()[0].getIArray();
                }else{
                    fineData = calData.factoryCal.FineAdjust.getElement()[0].getIArray();
                    coarseData = calData.factoryCal.CoarseAdjust.getElement()[0].getIArray();
                }
            } else {
                Helios::HSI1xCalData &calData(Helios::HSI1xCalData::reference(instr->getInstrInfo()));
                fineData = calData.factoryCal.FineAdjust.getElement()[0].getIArray();
                coarseData = calData.factoryCal.CoarseAdjust.getElement()[0].getIArray();
            }

            GenericDlog::DLogTestMessage(1,"Loading Calibration ...");
               
#           if (DUMP_DEBUG_CAL_DATA)
            std::cout << (isFirmwareTxOnly() ? "\nTX Only" : "\nTXRX") << std::endl;
            
            for(int i = 0; i < RATE_COUNT * MAX_GROUP; i++ ){
                if(i%8 == 0)
                    std::cout << "fineData Frequecy: " << i/8*RATE_INCREMENT + BASE_RATE;
                std::cout << " Group: " << i%8 << "= "<< fineData[i];
                if(i%8 == 7)
                    std::cout << std::endl;
            }
               
            for(int i = 0; i < RATE_COUNT * MAX_CHANNEL; i++ ){
                if(i%32 == 0)
                    std::cout <<"coarseData Frequecy: " << i/32*RATE_INCREMENT + BASE_RATE;
                std::cout << " Channel: " << i%32 << "= "<< coarseData[i];
                if(i%32 == 31)
                    std::cout << std::endl;
            }
               
            std::cout << "fineSize = " << fineData.size() <<std::endl;
            std::cout << "coarseSize = " << coarseData.size() <<std::endl;
#           endif

            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();  // wait for delay to complete
            reg.dmaWrite(TX_FIN_CALMEM, fineData);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();  // wait for delay to complete
            reg.dmaWrite(TX_CRS_CALMEM, coarseData);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();  // wait for delay to complete
        }
    }

    static bool write_cal_data(const utl_IPinML& iPins, int slot, int cal_mode)
    {
        Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
        Core::Register &reg(hwc.getRegister());
        const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
        hwc.usDelay().wait();  // wait for pending delay to complete

        for (Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr)
        {
            reg.setResource(*segLaneItr);
            
            if(cal_mode & (LOAD_CAL_FILE | LOAD_CAL_EEPROM))
            {
                restore_cal_data(iPins, reg, slot, cal_mode);
            }
            else
            {
                if (cal_mode == INIT_CAL)
                {
                    int init_value = 0;
                    DiagSupportLib::GetCharParameter("Init_Value", init_value);
                    coarse_adjust[0] = 0;
                    for (int i = 1; i < RATE_COUNT*MAX_CHANNEL; i++)
                    {
                        coarse_adjust[i] = init_value;
                    }
                    fine_adjust[0] = 0;
                    for (int i = 1; i < RATE_COUNT*MAX_GROUP; i++)
                    {
                        fine_adjust[i] = init_value;
                    }
                }

                Cosmos::ArrayOfInt coarseData(coarse_adjust, RATE_COUNT*MAX_CHANNEL, false);
                Cosmos::ArrayOfInt fineData(fine_adjust, RATE_COUNT*MAX_GROUP, false);

                if(cal_mode == SKEW_CAL) //Save data to Cal file
                {
                    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                    Core::Resource hsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
                    hsi2xRsrc &= iPins.GetFilteredTesterBusResource();
                    if (hsi2xRsrc.any()) {
                        Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
                        
                        if (isFirmwareTxOnly()){
                            calData.factoryCal.FineAdjust2.accessElement()[0].setIArray(fineData);
                            calData.factoryCal.CoarseAdjust2.accessElement()[0].setIArray(coarseData);
                        }else{
                            calData.factoryCal.FineAdjust.accessElement()[0].setIArray(fineData);
                            calData.factoryCal.CoarseAdjust.accessElement()[0].setIArray(coarseData);
                        }
                        calData.savePatGenModuleData(instr->getInstrInfo());
                    } else {
                        Helios::HSI1xCalData &calData(Helios::HSI1xCalData::reference(instr->getInstrInfo()));
                        calData.factoryCal.FineAdjust.accessElement()[0].setIArray(fineData);
                        calData.factoryCal.CoarseAdjust.accessElement()[0].setIArray(coarseData);
                    }
                }
                
#           if (DUMP_DEBUG_CAL_DATA)
            std::cout << (isFirmwareTxOnly() ? "\nTX Only" : "\nTXRX") << std::endl;
            
            for(int i = 0; i < RATE_COUNT * MAX_GROUP; i++ ){
                if(i%8 == 0)
                    std::cout << "fineData Frequecy: " << i/8*RATE_INCREMENT + BASE_RATE;
                std::cout << " Group: " << i%8 << "= "<< fineData[i];
                if(i%8 == 7)
                    std::cout << std::endl;
            }
               
            for(int i = 0; i < RATE_COUNT * MAX_CHANNEL; i++ ){
                if(i%32 == 0)
                    std::cout <<"coarseData Frequecy: " << i/32*RATE_INCREMENT + BASE_RATE;
                std::cout << " Channel: " << i%32 << "= "<< coarseData[i];
                if(i%32 == 31)
                    std::cout << std::endl;
            }
               
            std::cout << "fineSize = " << fineData.size() <<std::endl;
            std::cout << "coarseSize = " << coarseData.size() <<std::endl;
#           endif

                if (cal_mode == SKEW_CAL || cal_mode == INIT_CAL) {
                    unsigned int const jitterOffsetHw(Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                        jitterOffset, HELIOS_JITTER_LSB, HELIOS_JITTER_REG_DATA));
                    unsigned int const jitterSlopeHw(Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                        jitterSlope, HELIOS_JITTER_LSB, HELIOS_JITTER_REG_DATA));
                    unsigned int const jitterSquareHw(Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                        jitterSquare, HELIOS_JITTER_LSB, HELIOS_JITTER_REG_DATA));
                    unsigned int const jitterCubicHw(Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                        jitterCubic, HELIOS_JITTER_LSB, HELIOS_JITTER_REG_DATA));
#if 0
                    std::cout << std::hex
                        << "  jitterOffsetHw=0x" << jitterOffsetHw
                        << "  jitterSlopeHw=0x"  << jitterSlopeHw
                        << "  jitterSquareHw=0x" << jitterSquareHw
                        << "  jitterCubicHw=0x"  << jitterCubicHw
                        << std::dec << std::endl;
#endif
                    int jitterOffsetHws   [MAX_GROUP];
                    int jitterSlopeHws    [MAX_GROUP];
                    int jitterSquareHws   [MAX_GROUP];
                    int jitterCubicHws    [MAX_GROUP];
                    // one value is used for 4 channels in each group and there are 8 groups total.
                    for (int gIdx(0); gIdx < MAX_GROUP; ++gIdx) {
                        jitterOffsetHws[gIdx] = jitterOffsetHw;
                        jitterSlopeHws[gIdx]  = jitterSlopeHw;
                        jitterSquareHws[gIdx] = jitterSquareHw;
                        jitterCubicHws[gIdx]  = jitterCubicHw;
                    }
                    Cosmos::ArrayOfInt jitterOffsetHwData(jitterOffsetHws, MAX_GROUP, false);
                    Cosmos::ArrayOfInt jitterSlopeHwData (jitterSlopeHws,  MAX_GROUP, false);
                    Cosmos::ArrayOfInt jitterSquareHwData(jitterSquareHws, MAX_GROUP, false);
                    Cosmos::ArrayOfInt jitterCubicHwData (jitterCubicHws,  MAX_GROUP, false);
                
                    hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
                    hwc.usDelay().wait();  // wait for delay to complete

                    reg.dmaWrite(JT_OFFSET, jitterOffsetHwData);
                    hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
                    hwc.usDelay().wait();  // wait for delay to complete

                    reg.dmaWrite(JT_SLOPE, jitterSlopeHwData);
                    hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
                    hwc.usDelay().wait();  // wait for delay to complete

                    reg.dmaWrite(JT_SQUARE, jitterSquareHwData);
                    hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
                    hwc.usDelay().wait();  // wait for delay to complete

                    reg.dmaWrite(JT_CUBIC, jitterCubicHwData);
                    hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
                    hwc.usDelay().wait();  // wait for delay to complete
                }

                reg.setResource(*segLaneItr);
                hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
                hwc.usDelay().wait();  // wait for delay to complete
                reg.dmaWrite(TX_FIN_CALMEM, fineData);
                hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
                hwc.usDelay().wait();  // wait for delay to complete
                reg.dmaWrite(TX_CRS_CALMEM, coarseData);
                hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
                hwc.usDelay().wait();  // wait for delay to complete
            }
        }

        hwc.usDelay().wait();  // wait for all segment delays to complete
        return true;
    }

#if (0)
    static bool clear_cal_reg(const utl_IPinML& iPins, int slot)
    {
        for (int i = 0; i < RATE_COUNT*MAX_CHANNEL; i++)
        {
            coarse_adjust[i] = 0;
        }
        for (int i = 0; i < RATE_COUNT*MAX_GROUP; i++)
        {
            fine_adjust[i] = 0;
        }

        return write_cal_data(iPins, slot, INIT_CAL);
    }
#endif

    static void offset_group(int grp, int freq, int coarse_adj_offset)
    {
        int counter;

        for (counter = 0; counter < 4; counter++)
        {
            coarse_adjust[freq * MAX_CHANNEL + group_channel[grp][counter]] =
                            coarse_adjust[freq * MAX_CHANNEL +group_channel[grp][counter]] + coarse_adj_offset; 
        }  
    }

    static double update_skew_offset(int grp, int freq, double step_size, double skew_values[RATE_COUNT][MAX_CHANNEL],
                    double skew_val_adj[MAX_CHANNEL])
    {
        double skew_adj_min;
        double skew_adj_max;
        double skew_adj_mid;
        int counter;

        for (counter = 0; counter < 4; counter++)
        {
            skew_val_adj[group_channel[grp][counter]] =
                    (skew_values[freq][group_channel[grp][counter]] -
                    (coarse_adjust[freq * MAX_CHANNEL + group_channel[grp][counter]] * step_size));
        }
  
        skew_adj_min = skew_val_adj[group_channel[grp][0]];
        skew_adj_max = skew_val_adj[group_channel[grp][0]];

        for (counter = 1; counter < 4; counter++)
        {
            if (skew_adj_min > skew_val_adj[group_channel[grp][counter]])
                skew_adj_min = skew_val_adj[group_channel[grp][counter]];
            if (skew_adj_max < skew_val_adj[group_channel[grp][counter]])
                skew_adj_max = skew_val_adj[group_channel[grp][counter]];
        }
        skew_adj_mid = (skew_adj_min + skew_adj_max)/2;

        return(skew_adj_mid);
    }
  
    static double align_group(int grp, int freq, double step_size, double skew_values[RATE_COUNT][MAX_CHANNEL],
                        double skew_val_adj[MAX_CHANNEL])
    {
        double skew_adj_min;
        double skew_adj_max;
        double skew_adj_mid;
        double skew_adj_spread;
        double skew_val_adj_temp[4];
        double skew_adj_spread_temp;
        int coarse_adj_temp[2][4];
        int counter;
        int order[4];
        int num_inc;

        /* Bring the second third and forth channels in each group as close to the first channel as possible.
           Calculate the number of steps requird per channel and calculate the new channel skew values.
           Then find the mid-point of the spread of the channel skews.
         */
        for (counter = 0; counter < 4; counter++)
        {
            coarse_adjust[freq * MAX_CHANNEL + group_channel[grp][counter]] = 
                        round((skew_values[freq][group_channel[grp][counter]] - skew_values[freq][group_channel[grp][0]])/step_size);
            skew_val_adj[group_channel[grp][counter]] = (skew_values[freq][group_channel[grp][counter]] - 
                                        (coarse_adjust[freq * MAX_CHANNEL + group_channel[grp][counter]] * step_size));  
        }
  
        skew_adj_min = skew_val_adj[group_channel[grp][0]];
        skew_adj_max = skew_val_adj[group_channel[grp][0]];
        for (counter = 1; counter < 4; counter++)
        {
            if (skew_adj_min > skew_val_adj[group_channel[grp][counter]]) skew_adj_min = skew_val_adj[group_channel[grp][counter]];
            if (skew_adj_max < skew_val_adj[group_channel[grp][counter]]) skew_adj_max = skew_val_adj[group_channel[grp][counter]];
        }
        skew_adj_mid = (skew_adj_min + skew_adj_max)/2;
        skew_adj_spread = skew_adj_max-skew_adj_min;
  
        /* Make a copy of the current skew adjust value so we can play with it.
           Make a copy of the current coarse adjust value so we can play with it.
           Number of channels in group with smaller skew value.
         */
        for (counter = 0; counter < 4; counter++)
        {
            skew_val_adj_temp[counter] = skew_val_adj[group_channel[grp][counter]];
            coarse_adj_temp[0][counter] = coarse_adjust[freq * MAX_CHANNEL + group_channel[grp][counter]];
            coarse_adj_temp[1][counter] = 0;
        }

        /* Find order of channels min skew to max skew. */
        for (counter = 1; counter < 4; counter++)
        { 
            if (skew_val_adj_temp[counter] < skew_val_adj_temp[0]) coarse_adj_temp[1][0]++;
        }
        if (skew_val_adj_temp[0] < skew_val_adj_temp[1]) coarse_adj_temp[1][1]++;
        if (skew_val_adj_temp[2] < skew_val_adj_temp[1]) coarse_adj_temp[1][1]++;
        if (skew_val_adj_temp[3] < skew_val_adj_temp[1]) coarse_adj_temp[1][1]++;
  
        if (skew_val_adj_temp[0] < skew_val_adj_temp[2]) coarse_adj_temp[1][2]++;
        if (skew_val_adj_temp[1] < skew_val_adj_temp[2]) coarse_adj_temp[1][2]++;
        if (skew_val_adj_temp[3] < skew_val_adj_temp[2]) coarse_adj_temp[1][2]++;
  
        for (counter = 0; counter < 3; counter++)
        { 
            if (skew_val_adj_temp[counter] < skew_val_adj_temp[3]) coarse_adj_temp[1][3]++;
        }

        for (counter = 0; counter < 4; counter++)
        { 
            order[coarse_adj_temp[1][counter]] = counter;
        }
  
        /* Find the order of the pins in the group that results in the smallest spread between the channels.
           "num_inc" is the number of channels in the group that need to be shifted later by one step to get
           the minimum spread between the channels.
         */
        num_inc = 0;
   
        for (counter = 0; counter < 3; counter++)
        {
            skew_val_adj_temp[order[counter]] = skew_val_adj_temp[order[counter]] + step_size;
            skew_adj_spread_temp = skew_val_adj_temp[order[counter]] - skew_val_adj_temp[order[counter+1]];
            if (skew_adj_spread_temp < skew_adj_spread)
            {
                skew_adj_spread = skew_adj_spread_temp;
                num_inc = counter + 1;
            }
        }
  
        if (num_inc > 0)
        {
            /* Decrease by 1 the coarse adjust for those channels that need to be shifted.
               Note: Reducing the coarse adjust shifts the channel later in time.
             */
            for (counter = 0; counter < num_inc; counter++)
            {
                coarse_adj_temp[0][order[counter]]--;
            }
  
            /* save off the new coarse adjust values and recalculate the skew adjust values */
            for (counter = 0; counter < 4; counter++)
            {
                coarse_adjust[freq * MAX_CHANNEL + group_channel[grp][counter]] = coarse_adj_temp[0][counter];
                skew_val_adj[group_channel[grp][counter]] = (skew_values[freq][group_channel[grp][counter]] -
                                                    (coarse_adjust[freq * MAX_CHANNEL + group_channel[grp][counter]] * step_size));
            }

            skew_adj_min = skew_val_adj[group_channel[grp][0]];
            skew_adj_max = skew_val_adj[group_channel[grp][0]];

            for (counter = 1; counter < 4; counter++)
            {
                if (skew_adj_min > skew_val_adj[group_channel[grp][counter]]) skew_adj_min = skew_val_adj[group_channel[grp][counter]];
                if (skew_adj_max < skew_val_adj[group_channel[grp][counter]]) skew_adj_max = skew_val_adj[group_channel[grp][counter]];
            }

            skew_adj_mid = (skew_adj_min + skew_adj_max)/2;
            skew_adj_spread = skew_adj_max-skew_adj_min;
        }
  
        return(skew_adj_mid);
    }
  
    // int generate_cal_data()
    static void write_cal_reg(const utl_IPinML& iPins, int slot, double skew_values[RATE_COUNT][MAX_CHANNEL])
    {
        int frequency;
        int channel;
        double skew_values_adjust[MAX_CHANNEL];
        int coarse_adjust_offset[MAX_GROUP];
        double skew_adjust_mid[MAX_GROUP];
        double step_value;
        int group_number;
        int coarse_adjust_min;
        int coarse_adjust_max;
        double coarse_adjust_mid;
        double skew_adjust_all_min;
        double skew_adjust_all_max;
        double skew_adjust_all_mid;
        int channel_counter;

        for (frequency = 0; frequency < MAX_FREQUENCY; frequency++)
        {
            step_value = 1/(6.4e9 + (frequency * 0.4e9));

            for (group_number = 0; group_number < MAX_GROUP; group_number++)
            {
                skew_adjust_mid[group_number] =
                            align_group(group_number, frequency, step_value, skew_values, skew_values_adjust);
            }
    
            for (group_number = 0; group_number < MAX_GROUP; group_number++)
            {       
                coarse_adjust_offset[group_number] = 
                            round((skew_adjust_mid[group_number] - skew_adjust_mid[0])/step_value); 
            }

            for (group_number = 0; group_number < MAX_GROUP; group_number++)
            {
                offset_group(group_number, frequency, coarse_adjust_offset[group_number]);
            }

            coarse_adjust_min = coarse_adjust[frequency * MAX_CHANNEL + 0];
            coarse_adjust_max = coarse_adjust[frequency * MAX_CHANNEL + 0];
            for (channel_counter = 1; channel_counter < MAX_CHANNEL; channel_counter++)
            {
                if (coarse_adjust_min > coarse_adjust[frequency * MAX_CHANNEL + channel_counter])
                    coarse_adjust_min = coarse_adjust[frequency * MAX_CHANNEL + channel_counter];
                if (coarse_adjust_max < coarse_adjust[frequency * MAX_CHANNEL + channel_counter])
                    coarse_adjust_max = coarse_adjust[frequency * MAX_CHANNEL + channel_counter];
            }
            coarse_adjust_mid = (coarse_adjust_max + coarse_adjust_min)/2;
    
            for (channel_counter = 0; channel_counter < MAX_CHANNEL; channel_counter++)
            {
                coarse_adjust[frequency * MAX_CHANNEL + channel_counter] =
                            coarse_adjust[frequency * MAX_CHANNEL + channel_counter] - round(coarse_adjust_mid);
            }

            for (group_number = 0; group_number < MAX_GROUP; group_number++)
            {
                skew_adjust_mid[group_number] =
                            update_skew_offset(group_number, frequency, step_value, skew_values, skew_values_adjust);
                // printf("r=%d skew_adj_mid[%d]=%e\n", frequency, group_number, skew_adjust_mid[group_number]);
            }
    
            skew_adjust_all_min = skew_values_adjust[0];
            skew_adjust_all_max = skew_values_adjust[0];
            for (channel = 1; channel < MAX_CHANNEL; channel++)
            {
                if (skew_adjust_all_min > skew_values_adjust[channel])
                    skew_adjust_all_min = skew_values_adjust[channel];
                if (skew_adjust_all_max < skew_values_adjust[channel])
                    skew_adjust_all_max = skew_values_adjust[channel];
            }
            skew_adjust_all_mid = (skew_adjust_all_max + skew_adjust_all_min)/2;
            // printf("skew_adj_all max=%e min=%e mid=%e\n", skew_adjust_all_max, skew_adjust_all_min, skew_adjust_all_mid);
    
            for (group_number = 0; group_number < MAX_GROUP; group_number++)
            {
                fine_adjust[frequency * MAX_GROUP + group_number] =  
                                    // round((skew_adjust_all_mid - skew_adjust_mid[group_number])/0.000001);
                                    round((skew_adjust_all_mid - skew_adjust_mid[group_number])/1.0e-15);
                // printf("g=%d find_adj=%d skew_adjust_all_mid - skew_adjust_mid[group_number]=%e\n", group_number,
                //                    fine_adjust[frequency * MAX_GROUP + group_number],
                //                    skew_adjust_all_mid - skew_adjust_mid[group_number]);

                // for (channel = 0; channel < 4; channel++)
                // {
                //     skew_values_adjust[group_channel[group_number][channel]] =
                //                     skew_values_adjust[group_channel[group_number][channel]] +
                //                     (fine_adjust[frequency * MAX_GROUP + group_number] * 0.000001);
                // }
            }
  
            // skew_adjust_all_min = skew_values_adjust[0];
            // skew_adjust_all_max = skew_values_adjust[0];
            // for (channel = 1; channel < MAX_CHANNEL; channel++)
            // {
            //     if (skew_adjust_all_min > skew_values_adjust[channel])
            //         skew_adjust_all_min = skew_values_adjust[channel];
            //     if (skew_adjust_all_max < skew_values_adjust[channel])
            //         skew_adjust_all_max = skew_values_adjust[channel];
            // }
            // skew_adjust_all_mid = (skew_adjust_all_max + skew_adjust_all_min)/2;
            // skew_adjust_all_spread = skew_adjust_all_max - skew_adjust_all_min;
            // printf ("The calculated calibrated spread at %f Mbs  is   %f   ns\n", (6.4 + (frequency * 0.4)), skew_adjust_all_spread);
        }

        if (cal_summary)
        {
            for (int i = 0; i < MAX_FREQUENCY; i++) 
            {
                for (int j = 0;j < MAX_CHANNEL; j++)
                {
                    printf("%d ", coarse_adjust[i * MAX_CHANNEL + j]);
                }
                printf("\n");
                for (int j = 0;j < MAX_GROUP; j++)
                {
                    printf("%d ", fine_adjust[i * MAX_GROUP + j]);
                }
                printf("\n");
            }
        }

#       if (!TEST_CONVERSION)
          PinGroupFilter filtGrpBy128(iPins, 128);
        utl_IPinML pins(filtGrpBy128.PinMLGroup());

        write_cal_data(pins, slot, SKEW_CAL);
#       endif // TEST_CONVERSION
    }

    typedef struct ClockRegData {
        unsigned int addr;
        unsigned int data;
    } ClockRegData;


    // # Si5338 Registers Script,
    // # ,
    // # Part: Si5338,
    // # Project File: \\usmilsamba\Phoenix\hmaassen\HSI3x\HSI3x_tcal_tver\Si5338_Tver_loadboard\Si5338-RevB-Project_HSI3X_Tver_100MHzpu.slabtimeproj,
    // # Bits 6:0 in addr 27d/0x1B will be 0 always,
    // # Creator: ClockBuilder Pro v4.14 [2024-12-02],
    // # Created On: 2025-04-10 13:34:48 GMT-07:00,
    // # Address,Data
    std::vector<ClockRegData> regAddrDataSeq = {
        {6,0x00},
        {27,0x70},
        {28,0x03},
        {29,0x42},
        {30,0x42},
        {31,0xC0},
        {32,0xE3},
        {33,0xE3},
        {34,0xC0},
        {35,0x00},
        {36,0x04},
        {37,0x00},
        {38,0x00},
        {39,0x06},
        {40,0xEF},
        {41,0x0D},
        {42,0x23},
        {45,0x00},
        {46,0x00},
        {47,0x14},
        {48,0xB5},
        {49,0x00},
        {50,0xC3},
        {51,0x07},
        {52,0x11},
        {53,0x00},
        {54,0x0B},
        {55,0x00},
        {56,0x00},
        {57,0x00},
        {58,0x00},
        {59,0x01},
        {60,0x00},
        {61,0x00},
        {62,0x00},
        {63,0x11},
        {64,0x00},
        {65,0x00},
        {66,0x00},
        {67,0x00},
        {68,0x00},
        {69,0x00},
        {70,0x00},
        {71,0x00},
        {72,0x00},
        {73,0x00},
        {74,0x11},
        {75,0x00},
        {76,0x00},
        {77,0x00},
        {78,0x00},
        {79,0x00},
        {80,0x00},
        {81,0x00},
        {82,0x00},
        {83,0x00},
        {84,0x00},
        {85,0x11},
        {86,0x00},
        {87,0x0B },
        {88,0x00},
        {89,0x00},
        {90,0x00},
        {91,0x00},
        {92,0x01},
        {93,0x00},
        {94,0x00},
        {95,0x00},
        {97,0x00},
        {98,0x32},
        {99,0x00},
        {100,0x00},
        {101,0x00},
        {102,0x00},
        {103,0x01},
        {104,0x00},
        {105,0x00},
        {106,0x80},
        {107,0x00},
        {108,0x00},
        {109,0x00},
        {110,0x40},
        {111,0x00},
        {112,0x00},
        {113,0x00},
        {114,0x40},
        {115,0x00},
        {116,0x80},
        {117,0x00},
        {118,0x40},
        {119,0x00},
        {120,0x00},
        {121,0x00},
        {122,0xC0},
        {123,0x00},
        {124,0x00},
        {125,0x00},
        {126,0x00},
        {127,0x00},
        {128,0x00},
        {129,0x00},
        {130,0x00},
        {131,0x00},
        {132,0x00},
        {133,0x00},
        {134,0x00},
        {135,0x00},
        {136,0x00},
        {137,0x00},
        {138,0x00},
        {139,0x00},
        {140,0x00},
        {141,0x00},
        {142,0x00},
        {143,0x00},
        {144,0x00},
        {152,0x00},
        {153,0x00},
        {154,0x00},
        {155,0x00},
        {156,0x00},
        {157,0x00},
        {158,0x00},
        {159,0x00},
        {160,0x00},
        {161,0x00},
        {162,0x00},
        {163,0x00},
        {164,0x00},
        {165,0x00},
        {166,0x00},
        {167,0x00},
        {168,0x00},
        {169,0x00},
        {170,0x00},
        {171,0x00},
        {172,0x00},
        {173,0x00},
        {174,0x00},
        {175,0x00},
        {176,0x00},
        {177,0x00},
        {178,0x00},
        {179,0x00},
        {180,0x00},
        {181,0x00},
        {182,0x00},
        {183,0x00},
        {184,0x00},
        {185,0x00},
        {186,0x00},
        {187,0x00},
        {188,0x00},
        {189,0x00},
        {190,0x00},
        {191,0x00},
        {192,0x00},
        {193,0x00},
        {194,0x00},
        {195,0x00},
        {196,0x00},
        {197,0x00},
        {198,0x00},
        {199,0x00},
        {200,0x00},
        {201,0x00},
        {202,0x00},
        {203,0x00},
        {204,0x00},
        {205,0x00},
        {206,0x00},
        {207,0x00},
        {208,0x00},
        {209,0x00},
        {210,0x00},
        {211,0x00},
        {212,0x00},
        {213,0x00},
        {214,0x00},
        {215,0x00},
        {216,0x00},
        {217,0x00},
        {230,0x06},
        {287,0x00},
        {288,0x00},
        {289,0x01},
        {290,0x00},
        {291,0x00},
        {292,0x90},
        {293,0x31},
        {294,0x00},
        {295,0x00},
        {296,0x01},
        {297,0x00},
        {298,0x00},
        {299,0x00},
        {303,0x00},
        {304,0x00},
        {305,0x01},
        {306,0x00},
        {307,0x00},
        {308,0x90},
        {309,0x31},
        {310,0x00},
        {311,0x00},
        {312,0x01},
        {313,0x00},
        {314,0x00},
        {315,0x00},
        {319,0x00},
        {320,0x00},
        {321,0x01},
        {322,0x00},
        {323,0x00},
        {324,0x90},
        {325,0x31},
        {326,0x00},
        {327,0x00},
        {328,0x01},
        {329,0x00},
        {330,0x00},
        {331,0x00},
        {335,0x00},
        {336,0x00},
        {337,0x00},
        {338,0x00},
        {339,0x00},
        {340,0x90},
        {341,0x31},
        {342,0x00},
        {343,0x00},
        {344,0x01},
        {345,0x00},
        {346,0x00},
        {347,0x00},
        {246,0x02}
    
    };

    bool setTverClockGen()
    {
        Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();

        PinM   userI2C("Slot0_I2C_1");

        SYSBusExtendedConfigInfoStruct Config;
        Config.ClockFrequency = 400000.0;
        Config.SlaveID = 0x70;
        Config.AddressLength = 1;

        SYS.ConfigDUTBus(userI2C, Config);

        for (auto it = regAddrDataSeq.begin(); it != regAddrDataSeq.end(); ++it) {
            UnsignedM page(0);
            UnsignedM data(it->data);
            UnsignedS addr(it->addr);
            UnsignedS addrPage(255);

            if (addr >= 256)
            {
                addr = addr - 256;
                page = 1;
            }
            SYS.WriteDUTBus(userI2C, addrPage, page);
            SYS.WriteDUTBus(userI2C, addr, data);

            hwc.usDelay().wait(hwc.getRegister().getTag(1000).get());
        }

        //wait 10ms for clock generator chip to stabilize before reading status registers.
        hwc.usDelay().wait(hwc.getRegister().getTag(10000).get());

        UnsignedM dataStatus(0);
        SYS.WriteDUTBus(userI2C, 255, 0);
        SYS.ReadDUTBus(userI2C, 218, dataStatus, dataStatus);

        UnsignedM dataStatusFlag(0x1D);
        dataStatus &= dataStatusFlag;

        if (dataStatus != 0){
            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 27,"Tver Loadboard Clock Generator found a problem","");
            std::cout << "Status Value: " << " 0x" << std::hex << dataStatus << std::endl;
            std::cout << " **** Bit4 PLL loss of lock; bit3 Feedback clock loss of signal;  ****"<< std::endl;
            std::cout << " **** Bit2 Main clock loss of signal; Bit1 is reserved; Bit0 Device Cal in Process.  bits=4,3,2,0 should be 0. **** " << std::endl;
            return false;
        }

        return true;
    }



    // CBITS 31-0
    const unsigned int    slot8_word1[32] = {
        0x00000000, 0x00000002, 0x00020000, 0x00020004, 0x02000000, 0x02000008, 0x02040000, 0x02040010,
        0x20000000, 0x20000020, 0x20080000, 0x20080040, 0x24000000, 0x24000080, 0x24100000, 0x24100100,
        0x80000000, 0x80000200, 0x80200000, 0x80200400, 0x88000000, 0x88000800, 0x88400000, 0x88401000,
        0xc0000000, 0xc0002000, 0xc0800000, 0xc0804000, 0xd0000000, 0xd0008000, 0xd1000000, 0xd1010000 };

    // CBITS 63-32
    const unsigned int    slot8_word2[32] = {
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 };

    // CBITS 31-0
    const unsigned int    slot9_word1[32] = {
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
        0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 };

    // CBITS 63-32
    const unsigned int    slot9_word2[32] = { 
        0x00000001, 0x00000003, 0x00020001, 0x00020005, 0x02000001, 0x02000009, 0x02040001, 0x02040011,
        0x20000001, 0x20000021, 0x20080001, 0x20080041, 0x24000001, 0x24000081, 0x24100001, 0x24100101,
        0x80000001, 0x80000201, 0x80200001, 0x80200401, 0x88000001, 0x88000801, 0x88400001, 0x88401001,
        0xc0000001, 0xc0002001, 0xc0800001, 0xc0804001, 0xd0000001, 0xd0008001, 0xd1000001, 0xd1010001 };


    const unsigned int disconnect_scope[4] = { 0x00000000, 0x80000000, 0x00000000, 0x00000000 };

    /**
     * Open all CBITS which bit in the mask is set to 1
     *
     * @param mask a struct with 128 bits split up over 4 int variables
     */
    static void open_cbits_int( unsigned int mask1, unsigned int mask2,
                                unsigned int mask3, unsigned int mask4 )
    {
        PinML disablePins = UTL_VOID;
        char nameBuf[ 100 ];

        int tempMask = 0;
        for( int i = 0; i < 4; i++ )
        {
            switch( i )
            {
                case 0 : tempMask = mask1; break;
                case 1 : tempMask = mask2; break;
                case 2 : tempMask = mask3; break;
                case 3 : tempMask = mask4; break;
                default: tempMask = 0; break;
            }
            if( 0 == tempMask) continue;

            for( int j = 0; j < 32; j++ )
            {
                int index = ( i * 32 ) + j;

                if( true == ( 0x01 & (tempMask >> j ) ) )
                {
                    std::ostringstream name;
                    name << "Slot0_CBIT_" << ( index + 1 );
                    std::string namestring =  name.str();
                    strcpy( nameBuf, namestring.c_str());
                    StringS pinName = nameBuf;
                    PinM tempPin( pinName );

                    disablePins += tempPin;
                }
                else
                {
                    //do nothing
                }
            }
        }
#       if (LOADBOARD_DEBUG)                    
        std::cout << "off > " << disablePins << std::endl;
#       endif

        if( disablePins != UTL_VOID  )// make sure the pins are not empty before calling the driver
            CBIT.Open( disablePins );

        //close-time of the relais-contacts
        TIME.Wait( RELAY_CLOSE_TIME );
    }

    /**
     * Close all CBITS which bit in the mask is set to 1
     *
     * @param mask a struct with 128 bits split up over 4 int variables
     */
    static void close_cbits_int( unsigned int mask1, unsigned int mask2,
                                 unsigned int mask3, unsigned int mask4 )
    {
        PinML enablePins = UTL_VOID;
        char nameBuf[ 100 ];
        int tempMask = 0;
        for( int i = 0; i < 4; i++ )
        {
            switch( i )
            {
                case 0 : tempMask = mask1; break;
                case 1 : tempMask = mask2; break;
                case 2 : tempMask = mask3; break;
                case 3 : tempMask = mask4; break;
                default: tempMask = 0;     break;
            }
            if( 0 == tempMask) continue;

            for( int j = 0; j < 32; j++ )
            {
                int index = ( i * 32 ) + j;

                if( true == ( 0x01 & (tempMask >> j ) ) )
                {
                    std::ostringstream name;
                    name << "Slot0_CBIT_" << ( index + 1 );
                    std::string namestring =  name.str();
                    strcpy( nameBuf, namestring.c_str());
                    StringS pinName = nameBuf;
                    PinM tempPin( pinName );
                    enablePins += tempPin;
                }
                else
                {
                    //do nothing
                }
            }
        }
    
#       if (LOADBOARD_DEBUG)                    
        std::cout << "off > " << enablePins << std::endl;
#       endif
        CBIT.Close( enablePins );

        //close-time of the relais-contacts
        TIME.Wait( RELAY_CLOSE_TIME );
    }

    static void connect_scope(bool yes)
    {
        PinML connectPins = UTL_VOID;
        char nameBuf[ 100 ];

        strcpy( nameBuf, "Slot0_CBIT_64");
        StringS pinName = nameBuf;
        PinM tempPin( pinName );

        connectPins += tempPin;
#       if (LOADBOARD_DEBUG)                    
        std::cout << "Scope pin > " << tempPin << std::endl;
#       endif
    
        if (yes)
            CBIT.Open( connectPins );
        else
            CBIT.Close( connectPins );

        //close-time of the relais-contacts
        TIME.Wait( RELAY_CLOSE_TIME );
    }

#   if (!USING_GPIB)
    int m_fd    = -1;
    int m_port  = -1;

    static int usb_writePort(char const cmd[])
    {
        int length = strlen(cmd);  // requires that cmd is null-terminated!
        int iOut = write(m_fd, cmd, length);
        tcdrain(m_fd);   // wait for output buffer to drain

        // Allow time for the meter to process the command.
        // 300 msec delay was sufficient on a Xeon 2.4GHz 8-core CPU, and 200 msec
        // was not.  I have set the delay at 500 msec to allow plenty of margin for
        // different CPU's, meters in an unusual state, etc.  Ben, 2013-06-24.
        Cosmos::MicroSecDelay::wait(500000);   // usec

        if (iOut < length) {
            std::cout << "write error " << errno << " " << strerror(errno) << std::endl;
        }
        return(iOut);
    }

    static int usb_readPort(char *strResponse, int iMax)
    {
        char buf[ 200];
        int iIn = 0;
        const unsigned int timeOut = 400;   // milliseconds

        struct pollfd pfd;
        pfd.fd = m_fd;
        pfd.events = POLLIN;
        pfd.revents  = 0;

        iIn = -1;
        strResponse [ 0 ] = '\0';

        time_t t;
        time (&t);

        for ( bool done = false ; false == done;  )
        {
            int v(0),stb;
	    if (ioctl(m_fd, USBTMC488_IOCTL_READ_STB, &stb) >= 0) { // Centos 7.6
		int ioTmo(timeOut);
		while ((stb & 0x10) == 0 && ioTmo-- > 0) {
		    Cosmos::MicroSecDelay::wait(1000);
		    ioctl(m_fd, USBTMC488_IOCTL_READ_STB, &stb);
		}
		v = (stb & 0x10);
	    }
	    else
		v = poll ( &pfd, 1, timeOut);
            if ( v > 0 )
            {
                // Data is available
                iIn = read(m_fd, buf, sizeof( buf ) - 1);
                buf[  iIn ] = '\0';
                // std::cout << buf << std::endl;
                strcat ( strResponse, buf );
                iIn = strlen  ( strResponse );
                done = ( '\n' == strResponse[  iIn - 1 ] );
            }
            else if (v == 0)
            {
                // timeout condition
                time_t now;
                time (&now);

                done = true;
                // displayResp ( strResponse );
                strncpy(strResponse, "N/A", iMax<4?iMax:4);
                iIn = -1;
            }
            else
            {
                // Error condition
                std::cout << "Error " << errno << " when polling serial port, "
                          << strerror(errno)
                          << " file " << __FILE__ << " line " << __LINE__ << std::endl;
                done = true;
            }
        }  // for done

        return (iIn);
    }

    static void usb_openPort()
    {
        if (m_fd == -1)
        {
#            if (DEBUG_ON)
            std::cout << "CWLEE Open USB port" << std::endl;
#            endif
            char portName[32];
            // sprintf(portName, "/dev/ttyUSB%d", m_port);
            sprintf(portName, "/dev/usbtmc%d", m_port);
            m_fd = open(portName, O_RDWR);
        }
    }

    static void usb_closePort()
    {
        if(m_fd > 0) close(m_fd);
        m_fd   = -1;
        m_port = -1;
    }

    static bool usb_Init()
    {
        char portName[32];

        for (int n = 0; n < 10; n++)
        {
            sprintf(portName, "/dev/usbtmc%d", n);
            // sprintf(portName, "/dev/ttyUSB%d", n); // When we use GPIB-USB converter
            m_fd = open(portName, O_RDWR);
            if (m_fd != -1)
            {
                usb_writePort("*RST;\n");
                usb_writePort("*IDN?\n");

                char readBuffer[256];
                int len = usb_readPort(readBuffer, 255);
                readBuffer[255] = 0;
#                if (DEBUG_ON)
                std::cout << "len=" << len <<" buffer=" << readBuffer << std::endl;
#                endif
                if (len)
                {
                    if (strstr(readBuffer, "TDS7704")
                    {
                        scope_type = 1;
                    }
                    else if (strstr(readBuffer, "TDS7404")
                    {
                        scope_type = 2;
                    }
                    else if (strstr(readBuffer, "DPO70404C")
                    {
                        scope_type = 3;
                    }
                    printf("scope_type=%d\n", scope_type);

                    // check readBuffer content
#                   if (SKIP_SCOPE_NAME_CHECK)
                    if (1)
#                   else
                    if (strstr(readBuffer, "TEKTRONIX,TDS7254B"))
#                   endif
                    {
#                        if (DEBUG_ON)
                        std::cout << portName << " is used for testing." << std::endl;
#                        endif
                        m_port = n;
                        usb_openPort();

                        // usb_writePort("*RST");
                        // usb_writePort("*CLS");
                        usb_writePort(setbuf_0);

                        return true;
                    }
                }
            }
        }
        if (m_port == -1)
        {
            printf("No valid scope found\n");
            return false;
        }
        return true;
    }

#   else

    int     m_device    = -1;

    static void gpib_closePort()
    {
        if(m_device >= 0) ibonl(m_device,0);
    }

    static bool gpib_openPort(int boardindex, int pad, int sad, int tmo)
    {
        if(m_device >=0)
            gpib_closePort();

#        if (_verbose)
        std::cout << "Open GPIB port" << std::endl;
#        endif
        // CWLEE m_device = ibdev(boardindex,pad,sad,tmo,1,REOS | XEOS | '\n');
        // boardindex: Base on number of GPIB card exist, range=0 to (num_GPIB_card - 1)
        //             0 is used for most of the cases.
        // pad : Primary GPIB address
        // sad : Secondary GPIB address
        // tmo : timeout settings
        // eos : EOS byte (0x1E)
        // REOS : Terminate read on EOS
        // XEOS : Set EOI with EOS write
        m_device = ibdev(0,GPIB_PORT,0,12,1,REOS | XEOS | '\n');

        if(m_device < 0)
        {
#            if (DEBUG_ON)
            std::cout << "GPIB port open failed." << std::endl;
#            endif
            return false;
        }

#        if (DEBUG_ON)
        std::cout << "GPIB port = " << m_device << std::endl;
#       endif

        return true;
    }

    static int gpib_writePort(char const cmd[])
    {
        int ret = 0;

        ret = ibwrt(m_device, (void*)cmd, strlen(cmd));
        if ((ret & 0x100) == 0) return -1;

        return ret;
    }

    static int gpib_readPort(char *strResponse, int iMax)
    {
        int ret = 0;

        ret = ibrd(m_device,strResponse,iMax);
        if (((ret & 0x02000) == 0) || ((ret & 0x0100) == 0)) return -1;

        strResponse[iMax-1] = '\0';
        return ret;  
    }

#if COLLECT_SCOPE_SETUP
    static int scope_getstatus();
#endif // COLLECT_SCOPE_SETUP

    static bool gpib_Init()
    {
        char    recBuf[256];

        recBuf[0] = 0x00;

        gpib_writePort("*IDN?");

        for (int i = 0; i < 256; i++) recBuf[i] = 0;

        int exist = gpib_readPort(recBuf, 256);
        if ((exist == -1) || (exist == 0))
        {
            printf("No scope is not found\n");
            return false;
        }

        printf("scope=%s\n", recBuf);

        if (strstr(recBuf, "TDS7704"))
        {
            scope_type = 1;
        }
        else if (strstr(recBuf, "TDS7404"))
        {
            scope_type = 2;
        }
        else if (strstr(recBuf, "DPO70404"))
        {
            scope_type = 3;
        }

        if (1)
        {
#           if (!COLLECT_SCOPE_SETUP)
            if (!skip_scope_setup)
            {
                if (!file_set_scope)
                {
                    if (scope_type == 1)
                    {
                        // printf("Doing 7704 setup\n");
                        gpib_writePort(setbuf_tds7704);
                        Cosmos::MicroSecDelay::wait((int)((int)1000000));
                        gpib_writePort(setbuf_tds7704);
                    }
                    else if (scope_type == 2)
                    {
                        // printf("Doing 7404 setup\n");
                        gpib_writePort(setbuf_tds7404);
                        Cosmos::MicroSecDelay::wait((int)((int)1000000));
                        gpib_writePort(setbuf_tds7404);
                    }
                    else if (scope_type == 3)   // CWLEE: Use scope file to setup scope
                    {
                        // printf("Doing DPO 70404C setup\n");
                        gpib_writePort("RECALL:SETUP \"C:\\Temp\\HSI1x_skew.set\"");
                        Cosmos::MicroSecDelay::wait((int)((int)1000000));
                    }
                    else
                    {
                        GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 27,"The scope is not supported to do setup.","");
                    }
                }
                else
                {
                    // printf("Using RECALL::SETUP \"P:/phx_lab/chengwle_set.set\"\n");
                    // gpib_writePort("RECALL:SETUP \"P:/phx_lab/chengwle_set.set\"");
                }
            }

#else       // COLLECT_SCOPE_SETUP
            scope_getstatus();
#endif      // COLLECT_SCOPE_SETUP

            return true;
        }
        else
        {
            printf("Expected scope is not found\n");
            return false;
        }
   }

#   endif // USING_GPIB

    static int scope_writePort(char const cmd[])
    {
#       if (USING_GPIB)
        return gpib_writePort(cmd);
#       else
        return usb_writePort(cmd);
#       endif
    }

    static int scope_readPort(char *strResponse, int iMax)
    {
#       if (USING_GPIB)
        return gpib_readPort(strResponse, iMax);
#       else
        return usb_readPort(strResponse, iMax);
#       endif
    }
 
    static void scope_closePort()
    {
#       if (USING_GPIB)
        gpib_closePort();
#       else
        usb_closePort();
#       endif
    }

#if COLLECT_SCOPE_SETUP
    // Used to collect setup from the scope
    static int scope_getstatus()
    {
        scope_writePort("*LRN?");
        char scope_setup_buf[800000];
        scope_readPort(scope_setup_buf, 800000);
        printf("Ans=%s\n", scope_setup_buf);
        return(0);
    }
#endif // COLLECT_SCOPE_SETUP

    static int scope_busy()
    {
        char recBuf[32];
        int busy = 0;

        scope_writePort("BUSY?");
        scope_readPort(recBuf, 32);
        sscanf(recBuf, "%d ", &busy);
        return(busy);
    }

    static bool scope_meas_run()
    {
        scope_writePort("ACQ:STATE RUN");

        int     timeout = 0;
        while (1)
        {
            // Wait for 1 mS
#           if (!SIM_MODE_ENABLE)
            Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
            hwc.usDelay() |= hwc.getRegister().getTag(0.001*1e6).get();
            hwc.usDelay().wait();
#           else
            Cosmos::MicroSecDelay::wait((int)((int)1000));
#           endif
            timeout++;
            if (scope_busy() == 0)
            {
                break;
            }
            if (timeout >= 2500)
            {
                if (_verbose) printf("Start measure stays busy!\n");
                return false;
            }
        }
        return true;
    }

    static bool scope_meas_stop()
    {
        scope_writePort("ACQ:STATE STOP");

        int     timeout = 0;
        while (1)
        {
            // Wait for 1 mS
#           if (!SIM_MODE_ENABLE)
            Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
            hwc.usDelay() |= hwc.getRegister().getTag(0.001*1e6).get();
            hwc.usDelay().wait();
#           else
            Cosmos::MicroSecDelay::wait((int)((int)1000));
#           endif
            timeout++;
            if (scope_busy() == 0)
            {
                break;
            }
            if (timeout >= 2500)
            {
                if (_verbose) printf("Stop measure stays busy!\n");
                return false;
            }
        }
        return true;

    }

    static void scope_set_deskew(int ch, float deskew_val)
    {
        char    buff[128];

        sprintf(buff, "CH%d:DESKEW %e", ch, deskew_val);
        scope_writePort(buff);
    }

    static int scope_test()
    {
        char recBuf[128];

        scope_writePort("MEASUREMENT:MEAS1:MAX?");
        scope_readPort(recBuf, 128);
        // printf("MEASUREMENT:MEAS1:MAX?=%s\n", recBuf);
        float max = 0.0;
        sscanf(recBuf, "%e ", &max);
        printf("max=%e\n", max);

        scope_writePort("MEASUREMENT:MEAS1:MEAN?");
        scope_readPort(recBuf, 128);
        // printf("MEASUREMENT:MEAS1:MEAN?=%s\n", recBuf);
        float mean = 0.0;
        sscanf(recBuf, "%e ", &mean);
        printf("mean=%e\n", mean);

        scope_writePort("MEASUREMENT:MEAS1:MINI?");
        scope_readPort(recBuf, 128);
        // printf("MEASUREMENT:MEAS1:MINI?=%s\n", recBuf);
        float min = 0.0;
        sscanf(recBuf, "%e ", &min);
        printf("min=%e\n", min);

        scope_writePort("MEASUREMENT:MEAS1:STD?");
        scope_readPort(recBuf, 128);
        // printf("MEASUREMENT:MEAS1:STD?=%s\n", recBuf);
        float std = 0.0;
        sscanf(recBuf, "%e ", &std);
        printf("std=%e\n", std);

        scope_writePort("MEASUREMENT:MEAS1:VALUE?");
        scope_readPort(recBuf, 128);
        // printf("MEASUREMENT:MEAS1:VALUE?=%s\n", recBuf);
        float val = 0.0;
        sscanf(recBuf, "%e ", &val);
        printf("val=%e\n", val);

        return(0);
    }

    static void gen_serdes_signal(const utl_IPinML& iPins, const PinML txpins, int index)
    {
        double  data_rate = BASE_RATE + RATE_INCREMENT * index;
        SD1DcvUtil::setBaseFreq(iPins, data_rate, hw_support);

        SERDES.DeleteAllWaveforms();
        SERDES.DeleteAllSequences();

        StringS1D pinstr(0);

#       if (!RATE_1600M_BIT_ENABLE)
        UnsignedS1D Data(4);

        if (index == 0) // 32 high 32 low
        {
            Data[3] = 0x00000000;   // MSW
            Data[2] = 0xFFFFFFFF;
            Data[1] = 0x00000000;
            Data[0] = 0xFFFFFFFF;   // LSW
        }
        else if (index == 1) //  40 High 40 low
        {
        
            Data[3] = 0x00FFFFFF;   // MSW
            Data[2] = 0xFFFF0000;
            Data[1] = 0x000000FF;
            Data[0] = 0xFFFFFFFF;   // LSW
        }
        else if (index == 2)  //  48High 48low
        {
            Data[3] = 0xFFFFFFFF;   // MSW
            Data[2] = 0x00000000;
            Data[1] = 0x0000FFFF;
            Data[0] = 0xFFFFFFFF;   // LSW
        }

        else if (index == 3)  //  56High 56low
        {
            Data[3] = 0xFFFF0000;   // MSW
            Data[2] = 0x00000000;
            Data[1] = 0x00FFFFFF;
            Data[0] = 0xFFFFFFFF;   // LSW
        }
        else    //  64High 64low
        {
            Data[3] = 0x00000000;   // MSW
            Data[2] = 0x00000000;
            Data[1] = 0xFFFFFFFF;
            Data[0] = 0xFFFFFFFF;   // LSW
        }


        //DatasetStruct TxDStruct("Drive",   "SRAM", "", "COUNT 32, RPT INF");
        DatasetStruct TxDStruct("Drive",   "SRAM", "", "COUNT 1, RPT INF");
        SERDES.DefineDataset("TX_DataSet", txpins, TxDStruct, Data, pinstr);
        SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, 64 + (16 * index)); 
        SERDES.AddDataset("TX_Sequence", "TX_DataSet"); 
        SERDES.EndSequence("TX_Sequence");
#else   // RATE_1600M_BIT_ENABLE
        UnsignedS1D Data(2);

        switch (index)
        {
            case 0:
            case 1:
                Data[1] = 0x00000000;
                Data[0] = 0x000000FF;
                break;
            case 2:
            case 3:
                Data[1] = 0x00000000;
                Data[0] = 0x000001FF;
                break;
            case 4:
            case 5:
                Data[1] = 0x00000000;
                Data[0] = 0x000003FF;
                break;
            case 6:
            case 7:
                Data[1] = 0x00000000;
                Data[0] = 0x000007FF;
                break;
            case 8:
            case 9:
                Data[1] = 0x00000000;
                Data[0] = 0x00000FFF;
                break;
            case 10:
            case 11:
                Data[1] = 0x00000000;
                Data[0] = 0x00001FFF;
                break;
            case 12:
            case 13:
                Data[1] = 0x00000000;
                Data[0] = 0x00003FFF;
                break;
            case 14:
            case 15:
                Data[1] = 0x00000000;
                Data[0] = 0x00007FFF;
                break;
            case 16:
            default:
                Data[1] = 0x00000000;
                Data[0] = 0x0000FFFF;
                break;

        }
        DatasetStruct TxDStruct("Drive",   "SRAM", "", "COUNT 1, RPT INF");
        SERDES.DefineDataset("TX_DataSet", txpins, TxDStruct, Data, pinstr);
        SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, 16 + index); 
        SERDES.AddDataset("TX_Sequence", "TX_DataSet"); 
        SERDES.EndSequence("TX_Sequence");

#endif   // RATE_1600M_BIT_ENABLE

        SERDES.Select("TX_Sequence");
        SERDES.Prepare();
        SERDES.Start("TX_Sequence", false);
        SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
        SERDES.Stop("TX_Sequence");
        SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
    }

};  // namespace

LTXC::DCVAPI::DiagStatus SD1_TxSkewTest::Execute(const utl_IPinML& allIPins)
{
    bool    is_cal              = true;
    bool    slot8_pass          = true;
    bool    slot9_pass          = true;
    bool    cal_init            = false;
    bool    restore_cal         = false;
    bool    chan_list_enable    = false;
    bool    keep_acq_state      = false;
    bool    seq_enable          = false;
    bool    tver_enable         = true;
    bool    break_enable        = false;
    bool    isTxOnly            = false;

    int     tmpInt              = 0;
    int     meas_list           = 1;
    int     stop_frequency      = 1600;

    double  expect_value64      = 0.0;
    double  lo_limit64          = 0.0;
    double  hi_limit64          = 0.0;
    double  exp_scope_limit     = 0.0;
    double  hi_scope_limit      = 0.0;
    double  lo_scope_limit      = 0.0;

    double  vrf_factor_6_4G_exp = 0.0;
    double  vrf_factor_6_4G_lo  = 0.0;
    double  vrf_factor_6_4G_hi  = 0.0;
    double  vrf_factor_8_0G_exp = 0.0;
    double  vrf_factor_8_0G_lo  = 0.0;
    double  vrf_factor_8_0G_hi  = 0.0;

    double  expectedFirstChan   = 0.0;
    double  highLimitsFirstChan = 0.0;
    double  lowLimitsFirstChan  = 0.0;

	bool enableCPHYSettings(true);
	bool enableVcomConnection(false);
	double vcomValue(0.0);
	double swingValue(0.8);
	double emphasisPre(0.0);
	double emphasisPost1(0.0);
	double emphasisPost2(0.0);
	double swingMinValue(0.02);

    DCV::GenericDlog::useRegistry(SD1_ck_Registry);

    DiagSupportAPI::GetTaskParameter("Calibration", is_cal, true/*default*/);
    DiagSupportLib::GetCharParameter("CalInit", cal_init);
    DiagSupportLib::GetCharParameter("CalRestore", restore_cal);

    DiagSupportLib::GetCharParameter("JitterOffset", jitterOffset);
    DiagSupportLib::GetCharParameter("JitterSlope", jitterSlope);
    DiagSupportLib::GetCharParameter("JitterSquare", jitterSquare);
    DiagSupportLib::GetCharParameter("JitterCubic", jitterCubic);
    DiagSupportLib::GetCharParameter("Stop_frequency", stop_frequency);
    DiagSupportLib::GetTaskParameter("FirmwareTxOnly", isTxOnly, false);
    
    if (isTxOnly){
        Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
        bool containsComboFw = rMngr.containsComboFirmware();
        if (containsComboFw == false){
            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0,"The current Firmware does not support TX Only mode","");
            return DCVAPI::DIAGSTATUS_ERROR;
        }
    }

	DiagSupportLib::GetCharParameter("EnableCPHYSettings", enableCPHYSettings);
	DiagSupportLib::GetCharParameter("EnableVcomConnection", enableVcomConnection);
	DiagSupportLib::GetCharParameter("VcomValue", vcomValue);
	DiagSupportLib::GetCharParameter("SwingMinValue", swingMinValue);

    if (restore_cal)
        DCV::GenericDlog::DLogTestTitle("Restore Tx Skew Cal from Calfile");
    else
        DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    if (!(cal_init || restore_cal))
    {
        char part_number[32];

        BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUTBoardIDPromS(DUT_BOARD_MAIN));
        sprintf(part_number, "%d-%d", (unsigned)info.Prefix, (unsigned)info.PartNumber);

        if (strcmp("974-1759", part_number))
        {
            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 20,"Please mount TVER loadboard before test starts.","");
            return DCVAPI::DIAGSTATUS_DONE;
        }

        if (!is_cal)
        {
            DiagSupportLib::GetTaskLimits("6_4G_VRF_LIMITS",
                /* outputs  */ vrf_factor_6_4G_exp, vrf_factor_6_4G_lo, vrf_factor_6_4G_hi,
                /* defaults */ vrf_factor_6_4G_exp, vrf_factor_6_4G_lo, vrf_factor_6_4G_hi);
            DiagSupportLib::GetTaskLimits("8_0G_VRF_LIMITS",
                /* outputs  */ vrf_factor_8_0G_exp, vrf_factor_8_0G_lo, vrf_factor_8_0G_hi,
                /* defaults */ vrf_factor_8_0G_exp, vrf_factor_8_0G_lo, vrf_factor_8_0G_hi);
        }
    }

    is_sim     = LTXC::Core::TesterBusIf().isSimMode();

    if (cal_init)
    {
        PinGroupFilter filtGrp(allIPins, 128);
        SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;

        for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
        {
            int         slot        = (*slotItr).first;

            if ((slot != 8) && (slot != 9)) continue;

            utl_IPinML    slot_pins    = (*slotItr).second;
            write_cal_data(slot_pins, slot, INIT_CAL);

            DCV::GenericDlog::DLogPassMessage(slot, TR_NO_INT, 0, NULL, NULL);
        }
        //Reflash all boards at the same time
        //  Reflash with an incoplete pin list will cause issues 
        //  with the pin recourse list until setSV3DType is called 
        //  again with a complete list of pins
        Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
    
        // Reflash here
        bool ret = SD1DcvUtil::reflashBoard(allIPins, isFirmwareTxOnly());
                                            
        if (ret != false)
        {
            char buff[128];
            sprintf(buff, "\nCal data has been reflashed for all slots.");
            GenericDlog::DLogTestMessage(2, buff);
        }
        else
        {
            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0,"Failed to reflash Cal data, calibration failed.","");
        }
//        rMngr.dumpSV3dType(allIPins);
                           
        return DCVAPI::DIAGSTATUS_DONE;
    }

    if(restore_cal)
    {
        PinGroupFilter filtGrp(allIPins, 128);
        SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;
        
        for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
        {
            int slot = (*slotItr).first;
            // if ((slot != 8) && (slot != 9)) continue; //TCAL/TVER loadboard only supports slots 8 and 9
        
            utl_IPinML slot_pins = (*slotItr).second;
            write_cal_data(slot_pins, slot, LOAD_CAL_FILE);
        
            DCV::GenericDlog::DLogPassMessage(slot, TR_NO_INT, 0, NULL, NULL);
        }
        //Reflash all boards at the same time
        //  Reflash with an incoplete pin list will cause issues 
        //  with the pin recourse list until setSV3DType is called 
        //  again with a complete list of pins
        Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
        
        // Reflash here
        bool ret = SD1DcvUtil::reflashBoard(allIPins, isFirmwareTxOnly());
                                            
        if (ret != false)
        {
            char buff[128];
            sprintf(buff, "\nCal data has been reflashed for all slots.");
            GenericDlog::DLogTestMessage(2, buff);
        }
        else
        {
            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 0,"Failed to reflash Cal data, calibration failed.","");
        }
//        rMngr.dumpSV3dType(allIPins);
                           
        return DCVAPI::DIAGSTATUS_DONE;
    }    
    DiagSupportLib::GetCharParameter("TVER_USED", tver_enable);
    DiagSupportLib::GetCharParameter("Break_ENABLE", break_enable);
    DiagSupportLib::GetCharParameter("SequenceEnable", seq_enable);
    DiagSupportLib::GetCharParameter("SkipScopeSetup", skip_scope_setup);
    if (!skip_scope_setup)
    {
        DiagSupportLib::GetCharParameter("UsingFileSetScope", file_set_scope);
    }
    DiagSupportLib::GetCharParameter("MeasList", meas_list);
    DiagSupportLib::GetCharParameter("ChanListEnable", chan_list_enable);
    DiagSupportLib::GetCharParameter("KeepAcqState", keep_acq_state);
    DiagSupportLib::GetCharParameter("SetCrsFinToZero", hw_support);
    DiagSupportLib::GetCharParameter("DisplayCalSummary", cal_summary);

    const char *chan_list(0);
    int         chan_list_map[32] = { 
                                        -1, -1, -1, -1, -1, -1, -1, -1,
                                        -1, -1, -1, -1, -1, -1, -1, -1,
                                        -1, -1, -1, -1, -1, -1, -1, -1,
                                        -1, -1, -1, -1, -1, -1, -1, -1
                                    };

    if (chan_list_enable)
    {
        char temp_buf[256];
        DiagSupportLib::GetCharParameter("ChanList", chan_list);
        strncpy(temp_buf, chan_list, 256);
       
        char *  p    = temp_buf;
        int     i    = 0;
        int     num  = 0;
        int     sign = 1;
        while (*p != 0)
        {
            if      (*p == ' ')                     continue;
            else if ((*p >= '0') && (*p <= '9'))    num = num * 10 + (*p - '0');
            else if (*p == '-')                     sign = -1;
            else if (*p == ',')
            {
                chan_list_map[i] = num * sign;
                i++;
                num = 0;
                sign = 1;
            }
            p++;
        }
        if (num != 0) chan_list_map[i] = num * sign;
    }

    DiagSupportLib::GetCharParameter("Verbose", tmpInt);
    if (tmpInt != 0)
    {
        _verbose = tmpInt;
    }
    else
    {
        _verbose = 0;
    }

    DiagSupportLib::GetTaskLimits("64LIMITS",
        /* outputs  */ expect_value64, lo_limit64, hi_limit64,
        /* defaults */ expect_value64, lo_limit64, hi_limit64);
    DiagSupportLib::GetTaskLimits("SCOPELIMITS",
        /* outputs  */  exp_scope_limit, lo_scope_limit, hi_scope_limit,
        /* defaultss */ exp_scope_limit, lo_scope_limit, hi_scope_limit);
    DiagSupportLib::GetTaskLimits("FirstChanLimits",
        /* outputs  */ expectedFirstChan, lowLimitsFirstChan, highLimitsFirstChan,
        /* defaults */ expectedFirstChan, lowLimitsFirstChan, highLimitsFirstChan);

    PinM   supplyr5v("Slot0_R5V_1");
    PinM   supplyp5v("Slot0_P5V_1");
    PinM   supplyn5v("Slot0_N5V_1");

    PinML  supply(supplyr5v + supplyp5v + supplyn5v);

    SYS.EnableDUTPower(supply);
    GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 901,"Power SDU on","");
    Cosmos::MicroSecDelay::wait(100000);

    if (tver_enable && !is_sim)
    {
        if (!setTverClockGen())
            return DCVAPI::DIAGSTATUS_DONE;
    }

//**************************************************************************************
//*                    Skew data conversion test 
//**************************************************************************************
#   if (TEST_CONVERSION)
    double test_array[RATE_COUNT][32] =
{
    {0.288198e-9,0.253122e-9,0.254451e-9,0.19324e-9,-0.04587e-9,-0.06187e-9,0.01647e-9,0.030573e-9,-0.06318e-9,-0.0373e-9,0.224905e-9,0.181137e-9,-0.10884e-9,-0.08329e-9,0.2e-9,0.16941e-9,0.069557e-9,0.007149e-9,-0.0256e-9,-0.17088e-9,0.027741e-9,-0.24469e-9,-0.2816e-9,-0.17833e-9,-0.30594e-9,-0.31941e-9,0.013816e-9,-0.03146e-9,-0.2668e-9,-0.33467e-9,-0.04078e-9,-0.04531e-9},
    {0.280916e-9,0.247231e-9,0.24723e-9,0.188418e-9,-0.04557e-9,-0.05837e-9,0.015637e-9,0.034116e-9,-0.06724e-9,-0.04133e-9,0.222789e-9,0.179659e-9,-0.11505e-9,-0.08203e-9,0.2e-9,0.165821e-9,0.079328e-9,0.01397e-9,-0.01497e-9,-0.15192e-9,0.036425e-9,-0.22918e-9,-0.26327e-9,-0.16273e-9,-0.31279e-9,-0.32119e-9,0.020213e-9,-0.02372e-9,-0.27553e-9,-0.33568e-9,-0.0338e-9,-0.04082e-9},
    {0.287554e-9,0.251627e-9,0.255609e-9,0.193722e-9,-0.04442e-9,-0.05488e-9,0.018387e-9,0.037606e-9,-0.06133e-9,-0.03722e-9,0.223758e-9,0.181788e-9,-0.10901e-9,-0.07373e-9,0.2e-9,0.166064e-9,0.078818e-9,0.017472e-9,-0.01506e-9,-0.14842e-9,0.038942e-9,-0.22528e-9,-0.26663e-9,-0.1555e-9,-0.30612e-9,-0.31487e-9,0.017885e-9,-0.02657e-9,-0.26805e-9,-0.3321e-9,-0.03418e-9,-0.04221e-9},
    {0.284732e-9,0.24841e-9,0.25233e-9,0.191919e-9,-0.04575e-9,-0.05933e-9,0.015742e-9,0.03161e-9,-0.06438e-9,-0.03658e-9,0.224614e-9,0.179558e-9,-0.11253e-9,-0.07853e-9,0.2e-9,0.167017e-9,0.075921e-9,0.015197e-9,-0.01866e-9,-0.15288e-9,0.032403e-9,-0.23016e-9,-0.26842e-9,-0.16237e-9,-0.31098e-9,-0.32108e-9,0.01755e-9,-0.02674e-9,-0.27161e-9,-0.33548e-9,-0.04066e-9,-0.04577e-9},
    {0.286692e-9,0.251784e-9,0.256144e-9,0.193716e-9,-0.0429e-9,-0.05783e-9,0.017606e-9,0.032631e-9,-0.06373e-9,-0.03692e-9,0.223632e-9,0.180169e-9,-0.1089e-9,-0.075e-9,0.2e-9,0.166956e-9,0.076387e-9,0.016523e-9,-0.01807e-9,-0.15488e-9,0.033779e-9,-0.22612e-9,-0.26849e-9,-0.16903e-9,-0.30661e-9,-0.31769e-9,0.018623e-9,-0.02436e-9,-0.27016e-9,-0.3324e-9,-0.03545e-9,-0.04117e-9},
    {0.289716e-9,0.253759e-9,0.257893e-9,0.195976e-9,-0.04299e-9,-0.05747e-9,0.018579e-9,0.034116e-9,-0.06061e-9,-0.03303e-9,0.223109e-9,0.179879e-9,-0.10901e-9,-0.07577e-9,0.2e-9,0.167067e-9,0.076276e-9,0.015589e-9,-0.0155e-9,-0.1494e-9,0.036621e-9,-0.22252e-9,-0.26416e-9,-0.16236e-9,-0.30498e-9,-0.31413e-9,0.021813e-9,-0.02314e-9,-0.26647e-9,-0.33088e-9,-0.03187e-9,-0.03826e-9},
    {0.292277e-9,0.252114e-9,0.257153e-9,0.199826e-9,-0.03718e-9,-0.06195e-9,0.019065e-9,0.034178e-9,-0.06248e-9,-0.03269e-9,0.223582e-9,0.179152e-9,-0.10877e-9,-0.07867e-9,0.2e-9,0.164222e-9,0.081108e-9,0.021757e-9,-0.01284e-9,-0.1501e-9,0.038334e-9,-0.22117e-9,-0.26239e-9,-0.1596e-9,-0.30533e-9,-0.312e-9,0.021591e-9,-0.02194e-9,-0.26138e-9,-0.3277e-9,-0.03263e-9,-0.03543e-9},
    {0.28381e-9,0.251142e-9,0.250659e-9,0.194551e-9,-0.04732e-9,-0.06231e-9,0.012019e-9,0.030554e-9,-0.06382e-9,-0.03867e-9,0.222103e-9,0.178465e-9,-0.11042e-9,-0.07808e-9,0.2e-9,0.165971e-9,0.074044e-9,0.009445e-9,-0.01751e-9,-0.15108e-9,0.034942e-9,-0.22765e-9,-0.26661e-9,-0.15899e-9,-0.30819e-9,-0.31255e-9,0.023496e-9,-0.02102e-9,-0.26467e-9,-0.32725e-9,-0.0284e-9,-0.03742e-9},
    {0.284111e-9,0.251258e-9,0.250355e-9,0.191741e-9,-0.04856e-9,-0.06309e-9,0.014078e-9,0.031183e-9,-0.06303e-9,-0.03781e-9,0.217411e-9,0.174228e-9,-0.11017e-9,-0.0788e-9,0.2e-9,0.163713e-9,0.075865e-9,0.01575e-9,-0.01418e-9,-0.14898e-9,0.036016e-9,-0.2252e-9,-0.26234e-9,-0.15886e-9,-0.30115e-9,-0.30986e-9,0.025437e-9,-0.01767e-9,-0.26019e-9,-0.31868e-9,-0.03059e-9,-0.03393e-9},
    {0.287364e-9,0.255683e-9,0.263651e-9,0.197987e-9,-0.04359e-9,-0.05905e-9,0.016692e-9,0.033528e-9,-0.05788e-9,-0.03191e-9,0.226503e-9,0.185906e-9,-0.1029e-9,-0.07127e-9,0.2e-9,0.171112e-9,0.087853e-9,0.022099e-9,-0.0088e-9,-0.1386e-9,0.040963e-9,-0.21663e-9,-0.25597e-9,-0.15399e-9,-0.29211e-9,-0.30024e-9,0.034232e-9,-0.01038e-9,-0.25073e-9,-0.31354e-9,-0.02484e-9,-0.02553e-9},
    {0.286375e-9,0.24849e-9,0.251831e-9,0.195705e-9,-0.04957e-9,-0.06488e-9,0.014465e-9,0.030197e-9,-0.06527e-9,-0.03642e-9,0.221369e-9,0.176487e-9,-0.10987e-9,-0.07813e-9,0.2e-9,0.166113e-9,0.078338e-9,0.01886e-9,-0.01177e-9,-0.14532e-9,0.038941e-9,-0.22184e-9,-0.25824e-9,-0.15733e-9,-0.29632e-9,-0.30751e-9,0.027273e-9,-0.01564e-9,-0.25686e-9,-0.32035e-9,-0.02566e-9,-0.03087e-9},
    {0.291007e-9,0.253335e-9,0.256445e-9,0.195407e-9,-0.04918e-9,-0.0643e-9,0.015161e-9,0.027098e-9,-0.05989e-9,-0.03371e-9,0.221967e-9,0.176908e-9,-0.10255e-9,-0.07503e-9,0.2e-9,0.166707e-9,0.077085e-9,0.020516e-9,-0.0158e-9,-0.14525e-9,0.034526e-9,-0.22229e-9,-0.25835e-9,-0.15844e-9,-0.29629e-9,-0.30678e-9,0.026665e-9,-0.01821e-9,-0.25524e-9,-0.31896e-9,-0.02947e-9,-0.03584e-9},
    {0.289511e-9,0.250377e-9,0.257465e-9,0.19468e-9,-0.05139e-9,-0.06575e-9,0.013361e-9,0.029984e-9,-0.06565e-9,-0.03849e-9,0.220793e-9,0.176321e-9,-0.10792e-9,-0.0787e-9,0.2e-9,0.166197e-9,0.075108e-9,0.012505e-9,-0.0204e-9,-0.15118e-9,0.030585e-9,-0.22244e-9,-0.26564e-9,-0.15888e-9,-0.30366e-9,-0.30879e-9,0.025874e-9,-0.01824e-9,-0.25689e-9,-0.32034e-9,-0.03153e-9,-0.03661e-9},
    {0.287746e-9,0.248181e-9,0.254065e-9,0.193772e-9,-0.05246e-9,-0.069e-9,0.009578e-9,0.024659e-9,-0.06682e-9,-0.03356e-9,0.221776e-9,0.177835e-9,-0.11166e-9,-0.07981e-9,0.2e-9,0.16458e-9,0.073605e-9,0.010927e-9,-0.02473e-9,-0.15433e-9,0.025136e-9,-0.22952e-9,-0.2721e-9,-0.16651e-9,-0.30652e-9,-0.31547e-9,0.020358e-9,-0.02121e-9,-0.26645e-9,-0.32707e-9,-0.03546e-9,-0.03847e-9},
    {0.281825e-9,0.25007e-9,0.250447e-9,0.195186e-9,-0.0546e-9,-0.07339e-9,0.005505e-9,0.026304e-9,-0.07029e-9,-0.04181e-9,0.222884e-9,0.17953e-9,-0.11817e-9,-0.08538e-9,0.2e-9,0.164584e-9,0.071289e-9,0.004219e-9,-0.02466e-9,-0.16002e-9,0.026323e-9,-0.2386e-9,-0.28157e-9,-0.17162e-9,-0.3106e-9,-0.32115e-9,0.020828e-9,-0.02454e-9,-0.27205e-9,-0.33522e-9,-0.03875e-9,-0.04339e-9},
    {0.28947e-9,0.254217e-9,0.253742e-9,0.194587e-9,-0.05163e-9,-0.06845e-9,0.0117e-9,0.027668e-9,-0.06848e-9,-0.03694e-9,0.222652e-9,0.181809e-9,-0.11435e-9,-0.08142e-9,0.2e-9,0.166847e-9,0.071981e-9,0.00386e-9,-0.02729e-9,-0.15977e-9,0.025726e-9,-0.24347e-9,-0.28304e-9,-0.17689e-9,-0.30998e-9,-0.31809e-9,0.015787e-9,-0.02882e-9,-0.27033e-9,-0.3301e-9,-0.04094e-9,-0.04345e-9},
    {0.288052e-9,0.255864e-9,0.258408e-9,0.19757e-9,-0.04546e-9,-0.06316e-9,0.017056e-9,0.032447e-9,-0.06321e-9,-0.03274e-9,0.226996e-9,0.184425e-9,-0.10998e-9,-0.07561e-9,0.2e-9,0.169281e-9,0.072602e-9,0.010531e-9,-0.02488e-9,-0.16732e-9,0.028664e-9,-0.24407e-9,-0.28388e-9,-0.17984e-9,-0.30636e-9,-0.31811e-9,0.016311e-9,-0.02808e-9,-0.26808e-9,-0.33196e-9,-0.04165e-9,-0.04586e-9}
};

    write_cal_reg(allIPins, 9, test_array);

    return DCVAPI::DIAGSTATUS_DONE;
#endif // TEST_CONVERSION
//**************************************************************************************
//*                    End of skew data conversion test 
//**************************************************************************************

    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());  //Used for register access

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    UTL::PinML hsi1xPins;
    UTL::PinML hsi2xPins;
    SD1DcvUtil::getPinMLFromIPinMLForHsix(allIPins, hsi1xPins, hsi2xPins);
    for (int hsixIdx(0); hsixIdx < maxHsixTypes; ++hsixIdx) {
        bool isHSI2x(false);
        utl_IPinML iPins = UTL_GetInternalPinML(hsixIdx == 0 ? hsi1xPins : hsi2xPins);
        if (iPins.GetNumPins() <= 0)
          continue;
        if (hsixIdx == 0)
            dvrMgr->GetDriver("HSI1x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
        else {
            dvrMgr->GetDriver("HSI2x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
            isHSI2x = true;
        }

        swingValue = (enableVcomConnection && isHSI2x) ? 0.4 : 0.8;

        if (enableCPHYSettings && isHSI2x) {

            PreEmphasisFileData paramData;
            if (SD1DcvUtil::getFilePreEmphasisParameters(paramData) < 0)
                return DCVAPI::DIAGSTATUS_FAIL;

            swingValue = paramData.swingValue;
            emphasisPre = paramData.emphasisPre;
            emphasisPost1 = paramData.emphasisPost1;
            emphasisPost2 = paramData.emphasisPost2;

            ///vcomValue = (is_cal) ? (paramData.vcomCalMax+paramData.vcomCalMin)/2 : (paramData.vcomVrfMax+paramData.vcomVrfMin)/2;
        }

        PinML txppins;
        PinML txnpins;
        PinML rxppins;
        PinML rxnpins;

        int map_count = sizeof(lane_map) / sizeof(int);

        SD1DcvUtil::buildChannelGroups(iPins, -1, txppins, txnpins, rxppins, rxnpins,
                                       lane_map, lane_map, map_count);

        PinML txpins(txppins + txnpins);
        PinML rxpins(rxppins + rxnpins);
        PinML allpins(txpins+rxpins);
 
        if (txpins.GetNumPins() == 0)
        {
            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 20,"There is no valid lane selected for testing.","");
            return DCVAPI::DIAGSTATUS_DONE;
        }

        utl_IPinML iTxpins   = UTL_GetInternalPinML(txpins);
        utl_IPinML iRxpins   = UTL_GetInternalPinML(rxpins);
        utl_IPinML iRxppins  = UTL_GetInternalPinML(rxppins);
        utl_IPinML itestpins = UTL_GetInternalPinML(allpins);

#       if (!USING_GPIB)
        if (!usb_Init() )     // Will search from usbtmc0 to usbtmc9 to find the scope.
        {
            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 100,"Fail to find scope.","");
            return DCVAPI::DIAGSTATUS_DONE;
        }
#       else    // USING_GPIB
            gpib_openPort(0, 0, 0, 0);

        if (!gpib_Init())
        {
            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 100,"Fail to find scope.","");
            return DCVAPI::DIAGSTATUS_DONE;
        }
#       endif // USING_GPIB

        bool    scope_test_enable   = false;
        bool    loop_again          = false;
        bool    statistic           = false;
        bool    disableSkewLaneAdj  = false;
        int     meas_count          = 1;
        double  delay_time          = 0.0;
        double  freq_val            = 0.0;
        DiagSupportLib::GetCharParameter("Delay", delay_time);
        DiagSupportLib::GetCharParameter("ScopeTestLoop", loop_again);
        DiagSupportLib::GetCharParameter("ScopeTestEnable", scope_test_enable);
        DiagSupportLib::GetCharParameter("MeasCount", meas_count);
        DiagSupportLib::GetCharParameter("Freq", freq_val);
        DiagSupportLib::GetCharParameter("Statistic", statistic);
        DiagSupportLib::GetCharParameter("DisableSkewLaneAdj", disableSkewLaneAdj);

        //**************************************************************************************
        //*                     Scope test
        //**************************************************************************************
        if (scope_test_enable)
        {
#           if (!SIM_MODE_ENABLE)
    hwc.usDelay() |= reg.getTag(1000000).get();
            hwc.usDelay().wait();
#           else
            Cosmos::MicroSecDelay::wait(1000000);
#           endif

            // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 1,"Start test.","");
            int chan = 0;
            while (1)
            {
                // run scope to set probe
                if (!scope_meas_run())
                {
                    GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 21,"Timeout, scope is busy","");
                    scope_closePort();

                    return DCVAPI::DIAGSTATUS_DONE;
                }   

                GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 22,"Set probe to desired channel.","");
#               if (!SIM_MODE_ENABLE)
        hwc.usDelay() |= reg.getTag(1000000).get();
                hwc.usDelay().wait();
#               else
                Cosmos::MicroSecDelay::wait(1000000);
#               endif

                // Stop scope before test starts
                if (!scope_meas_stop())
                {
                    GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 23,"Timeout, scope is busy","");
                    scope_closePort();

                    return DCVAPI::DIAGSTATUS_DONE;
                }

                // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 3,"Scope stop.","");

                // Wait 1 S after stop scope
#               if (!SIM_MODE_ENABLE)
        hwc.usDelay() |= reg.getTag(1000000).get();
                hwc.usDelay().wait();
#               else
                Cosmos::MicroSecDelay::wait(1000000);
#               endif

                // Reset statistic data on scope
                scope_writePort("MEASU:STATIS:COUNT RESET");
#               if (!SIM_MODE_ENABLE)
        hwc.usDelay() |= reg.getTag(1000000).get();
                hwc.usDelay().wait();
#               else
                Cosmos::MicroSecDelay::wait(1000000);
#               endif

                // Start Scope
                if (!scope_meas_run())
                {
                    GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 24,"Timeout, scope is busy","");
                    scope_closePort();

                    return DCVAPI::DIAGSTATUS_DONE;
                }

                // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 4,"Scope measure is on.","");
 
                // Wait for 1 second
#               if (!SIM_MODE_ENABLE)
                hwc.usDelay() |= reg.getTag(delay_time*1e6).get();
                hwc.usDelay().wait();
#               else
                Cosmos::MicroSecDelay::wait((int)(delay_time * 1000000));
#               endif

                // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 5,"Scope measure is going to stop, if go next.","");

                // stop scope 
                if (!scope_meas_stop())
                {
                    GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 25,"Timeout, scope is busy","");
                    scope_closePort();

                    return DCVAPI::DIAGSTATUS_DONE;
                }

                // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 6,"Scope measure stop and going to measure.","");

                // Extra 2 seconds delay is needed here to get readings stablized.
#               if (!SIM_MODE_ENABLE)
                hwc.usDelay() |= reg.getTag(2.0*1e6).get();
                hwc.usDelay().wait();
#               else
                Cosmos::MicroSecDelay::wait(2000000);
#               endif

                // Read all the measurements
                printf("chan=%d\n", chan);
                scope_test();
                chan++;

                // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 7,"Scope completed measurments.","");

                // Clear all statitic data on the scope from the previous measurements
#               if (0)
                scope_writePort("MEASU:STATIS:COUNT RESET");
#               if (!SIM_MODE_ENABLE)
        hwc.usDelay() |= reg.getTag(1000000).get();
                hwc.usDelay().wait();
#               else
                Cosmos::MicroSecDelay::wait(1000000);
#               endif
#               endif

                // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 8,"Clear statistic data","");

                if (loop_again == false) break;

                // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 9,"Loop again","");

            } // while (1)
            scope_closePort();

            return DCVAPI::DIAGSTATUS_DONE;
        }       // scope_test_enable
        //**************************************************************************************
        //*                     End of scope test
        //**************************************************************************************

        FloatM1D equal(iRxpins.GetNumPins(), 0.0);
        FloatM1D gain(iRxpins.GetNumPins(), 1.0);

        SERDES.Initialize(allpins);

        enum { BitSize32 = 32 };
        SerdesAlarmsM1D expAlarms(allpins.GetNumPins(), SERDES_ALARM_NONE);
        SerdesAlarmsM1D initAlarms = SERDES.ReadAlarms(allpins);

        if (enableCPHYSettings && isHSI2x)
            SERDES.SetInstrumentMode(txpins, "HSI2:EXT_PIN:C_PHY");

        SERDES.SetVswing(txpins, swingMinValue);   // VSwing  = 20mV. All pins to low voltage. For reducing the noise

        SERDES.SetVod   (rxpins, 0.00);    // VThresh = 0.0V
        if (enableVcomConnection && isHSI2x) {
            SERDES.SetCommonMode(txpins, SERDES_COM_MODE_ON); // allow vcom switch connection and swing value updates
            SERDES.SetVcom(txpins, 0.0);
        }
        SERDES.Connect(allpins, SERDES_DCL_TO_DUT);

        // Setup the compensation of the receiving lane
        SERDES.SetEqualization(rxpins, equal, gain);

        // Setup the compensation of the transmitting lane.
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   0.0);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0.0);
        SERDES.SetEmphasis(txpins, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0.0);

        if (1)
        {
            gen_serdes_signal(iPins, txpins, 0);
        }
        else 
        {
            SERDES.DeleteAllWaveforms();
            SERDES.DeleteAllSequences();

            // Cosmos::CpuTickTime tagSeq0;
            int expSymCount = 4124; // Must match compare count value.

            StringS1D pinstr(0);
            UnsignedS1D div32Data(4);
            div32Data[3] = 0x00000000; // MSW
            div32Data[2] = 0xFFFFFFFF;
            div32Data[1] = 0x00000000;
            div32Data[0] = 0xFFFFFFFF; // LSW

            DatasetStruct TxDStruct("Drive",   "SRAM", "", "COUNT 64, RPT INF");
            // std::cout << "tx pins=" << txpins << std::endl;
            // std::cout << "rx pins=" << rxpins << std::endl;

           SERDES.DefineDataset("TX_DataSet", txpins, TxDStruct, div32Data, pinstr);

           SERDES.DefineSequence("TX_Sequence", txpins, SERDES_DISPARITY_NONE, 32); 
           SERDES.AddDataset("TX_Sequence", "TX_DataSet"); 
           SERDES.EndSequence("TX_Sequence");

           SD1DcvUtil::setBaseFreq(iPins, 6400.0, hw_support);

           SERDES.Select("TX_Sequence");
           SERDES.Prepare();
           SERDES.Start("TX_Sequence", false);
           SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
           SERDES.Stop("TX_Sequence");
           SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
        }   // if (seq_enable)

        int     rcount      = 0;
        double  tx_rate     = 0.0;

        PinGroupFilter filtGrp(iPins, 1);
        SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;

        double  skew_readings_8[RATE_COUNT][32];
        double  skew_readings_9[RATE_COUNT][32];

        for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
        {
            int         slot        = (*slotItr).first;

            if ((slot != 8) && (slot != 9)) {
                DCV::GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0, "Test executed on invalid slot. TVER Loadboard only supports slots 8 and 9","");
                continue;
            }

            std::vector<double> skewLaneAdjFactor(32, 0.0);
            if (!disableSkewLaneAdj && slot == 9) { //only slot 9 for now.
                BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUTBoardIDPromS(DUT_BOARD_MAIN));
                std::stringstream strInfoSkewLaneAdjFactor;
                strInfoSkewLaneAdjFactor << "SkewLaneAdjFactorLBSN" << info.SerialNumber << "Slot" << slot;

                const char *cstrSkewLaneAdjFactor;
                bool paramStatus = DiagSupportAPI::GetTaskParameter(strInfoSkewLaneAdjFactor.str().c_str(), cstrSkewLaneAdjFactor, "0.0");
                std::string strSkewLaneAdjFactor = std::string(cstrSkewLaneAdjFactor);

                if (!paramStatus) {
                    std::cout << "Adjustment Factor not available for Loadboard/Slot. Using Defaults." << std::endl;
                    strInfoSkewLaneAdjFactor.str("");
                    strInfoSkewLaneAdjFactor << "SkewLaneAdjFactorLBSN" << "Default" << "Slot" << slot;

                    const char *cstrSkewLaneAdjFactorDefault;
                    DiagSupportAPI::GetTaskParameter(strInfoSkewLaneAdjFactor.str().c_str(), cstrSkewLaneAdjFactorDefault, "0.0");
                    strSkewLaneAdjFactor = std::string(cstrSkewLaneAdjFactorDefault);
                }

                std::vector<double> adjFactorBuffer;
                SD1DcvUtil::getStr2DoubleVector(strSkewLaneAdjFactor, adjFactorBuffer);

                if (adjFactorBuffer.size() == 32) { //there must be 32 adjustment factors (one for each TX channel); otherwise, something is wrong.
                    skewLaneAdjFactor.clear();
                    skewLaneAdjFactor = adjFactorBuffer;
                } else {
                    GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Adjustment Factor error detected","");
                }
            }


            PinML txppinsPerSlot;
            PinML txnpinsPerSlot;
            PinML rxppinsPerSlot;
            PinML rxnpinsPerSlot;

            SD1DcvUtil::buildChannelGroups(((*slotItr).second), -1,
                        txppinsPerSlot, txnpinsPerSlot, rxppinsPerSlot, rxnpinsPerSlot,
                        lane_map, lane_map, map_count);

            int n = 0;

            if (tver_enable)
            {
                open_cbits_int(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF); // Open all CBITS
                connect_scope(true);    // Connect figer card to scope
            }

            double  base_freq  = BASE_RATE;
            double  base_freq_stop  = BASE_RATE_STOP; // Loop until 12.8G or 6.4G (for smaller period 3.2G)
            int     loop_init  = 0;
            // int     loop_count = RATE_COUNT;
            if (freq_val != 0.0)
            {
                for (int i = 0; i < 17; i++)
                {
                    if ((BASE_RATE + i * RATE_INCREMENT) >= freq_val)
                    {
                        loop_init = i;
                        break;
                    }
                }
                base_freq  = freq_val;
                base_freq_stop = base_freq + RATE_INCREMENT; 
                // loop_count = loop_init + 1;
            }

            //loop_count=5; // only 5 freq for now.
            // for (rcount = loop_init, tx_rate = base_freq; rcount < loop_count; rcount++, tx_rate+=RATE_INCREMENT)
            for (rcount = loop_init, tx_rate = base_freq; tx_rate <= base_freq_stop; rcount++, tx_rate+=RATE_INCREMENT)
            {
#               if (RATE_1600M_BIT_ENABLE && USE_FIVE_RATE_CAL)
                if ((rcount != 0) && (rcount != 4)  && (rcount != 8)  && (rcount != 12)  && (rcount != 16))
                    continue;
#               endif

                char comments[64];
 
                sprintf(comments, "%f Mbps", tx_rate);

                if (seq_enable)
                {
                    gen_serdes_signal(iPins, txpins, rcount);
                }
                else 
                {
                    SD1DcvUtil::setBaseFreq(iPins, tx_rate, hw_support);
                }

                SERDES.SetVswing(txpins, swingMinValue); // Changing freq. resets it

#               if (!SIM_MODE_ENABLE)
                hwc.usDelay() |= reg.getTag(0.02*1e6).get();
                hwc.usDelay().wait();
#               else
                Cosmos::MicroSecDelay::wait((int)(20000));
#               endif

#               if (MANUAL_DEBUG_ENABLE)
                printf("TX rate=%f Mbps\n", tx_rate);
#               endif
                SERDES.Start("TX_Sequence", false); // Start transmitter (immediate).
                SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
                // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 801,"Start serdes","");

                bool    first_run   = true;
                double  ch_max      = -100000000.0;
                double  ch_min      =  100000000.0;
                int     firstChan   = -1;

                utl_IPinML iTxppins  = UTL_GetInternalPinML(txppinsPerSlot);
                for (utl_IPinMLIter pinIter(iTxppins.Begin()); !pinIter.End(); ++pinIter)
                {
                    PinM     pin_txp = UTL_GetPinMFromPgid((*pinIter).GetPgid());
                    SERDES.SetVcom(pin_txp, vcomValue);
                    SERDES.SetVswing(pin_txp, swingValue);   // VSwing  = 800mV. Program this channel to 0.8v Swing
                    // Setup the compensation of the transmitting lane.
                    SERDES.SetEmphasis(pin_txp, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   emphasisPre);
                    SERDES.SetEmphasis(pin_txp, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), emphasisPost1);
                    SERDES.SetEmphasis(pin_txp, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), emphasisPost2);
                hwc.usDelay() |= reg.getTag(50000).get(); // for settling of the levels
                    hwc.usDelay().wait();
                    int     chan = (*pinIter).GetTesterBusResourceItem().getInstrRelativeId();

                    if (chan_list_enable)
                    {
                        if (chan_list_map[n] != -1)
                        {
                            chan = chan_list_map[n] - 1;
                        }
                    }
                    if(break_enable)
                        printf("Slot=%d chan=%d\n", slot, chan);

                    if (tver_enable)
                    {
                        if (slot == 8)
                        {
                            close_cbits_int( slot8_word1[chan], slot8_word2[chan], 0x00000001,     0x00000000);
                        }
                        else
                        {
                            close_cbits_int( slot9_word1[chan], slot9_word2[chan], 0x00000001,     0x00000000);
                        }
                    }

#                   if (!SIM_MODE_ENABLE)
                hwc.usDelay() |= reg.getTag(500000).get();
                    hwc.usDelay().wait();
#                   else
                    Cosmos::MicroSecDelay::wait(500000);
#                   endif

#                   if (MANUAL_DEBUG_ENABLE & 0)
                    if ((rcount == 0) || (freq_val != 0.0))
                    {
                        if (!scope_meas_run())
                        {
                            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 102,"Timeout, scope is busy","");
                            scope_closePort();

                            return DCVAPI::DIAGSTATUS_DONE;
                        }

                        GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 1,"switch to tested channel.","");

                        // Stop scope before test starts
                        if (!scope_meas_stop())
                        {
                            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 101,"Timeout, scope is busy","");
                            scope_closePort();

                            return DCVAPI::DIAGSTATUS_DONE;
                        }
                    }

#                   if (!SIM_MODE_ENABLE)
                //hwc.usDelay() |= reg.getTag(1000000).get();
                    //hwc.usDelay().wait();  // wait for delay to complete
#                   else
                      // Cosmos::MicroSecDelay::wait(1000000);
#                   endif
#                   endif   // MANUAL_DEBUG_ENABLE

                    float   mean = 0.0;

                    // This loop is used to measure multiple time of data for each channel per settings.
                    // Purely for debug usage.
                    for (int meas_loop = 0; meas_loop < meas_count; meas_loop++)
                    {
                        if (keep_acq_state)
                        {
                            char    read_buf[64];

                            scope_writePort("ACQ:MODE?");
                            scope_readPort(read_buf, 64);
                            scope_writePort(read_buf);
                        }
                        else
                        {
                            scope_writePort("ACQ:MODE SAMPLE");
                            // scope_writePort("ACQ:NUMSAM 101");

                            scope_writePort("ACQ:MODE AVERAGE");
                            // scope_writePort("ACQ:NUMAV 111");
                        }

                        if (first_run)
                        {
                            // Reset statistic data on scope
                            scope_writePort("MEASU:STATIS:COUNT RESET");

                            scope_set_deskew(2, 0.0);

                            // Start scope for measurements
                            if (!scope_meas_run())
                            {
                                GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 102,"Timeout, scope is busy","");
                                scope_closePort();

                                return DCVAPI::DIAGSTATUS_DONE;
                            }

                            // Wait for 1 second    (default)
#                           if (!SIM_MODE_ENABLE)
                    hwc.usDelay() |= reg.getTag(delay_time*1000000).get();
                            hwc.usDelay().wait();
#                           else
                            Cosmos::MicroSecDelay::wait((int)(delay_time * 1000000));
#                           endif

                            // Stop scope in order to extract the measurements
                            if (!scope_meas_stop())
                            {
                                GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 103,"Timeout, scope is busy","");
                                scope_closePort();

                                return DCVAPI::DIAGSTATUS_DONE;
                            }

                            // Extra 0.2 seconds delay is needed here to get readings stablized.
#                           if (!SIM_MODE_ENABLE)
                            hwc.usDelay() |= reg.getTag(0.2*1e6).get();
                            hwc.usDelay().wait();
#                           else
                            Cosmos::MicroSecDelay::wait((int)(0.2 * 1000000));
#                           endif
       
                            char recBuf[64];
                            float meas;

                            for (int i = 0; i < 64; i++) recBuf[i] = 0;
                            scope_writePort("MEASUREMENT:MEAS1:MEAN?");
                            scope_readPort(recBuf, 32);
                            sscanf(recBuf, "%e ", &meas);

                            if(break_enable)
                            {
                                char    buff[64];
                                sprintf(buff, "Deskew setting for channel 2 is going to be %e\n", meas);
                                GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 802, buff, "");
                            }

                            scope_set_deskew(2, meas);
                            firstChan = chan;
                            first_run = false;
                        }

                        // Reset statistic data on scope
                        scope_writePort("MEASU:STATIS:COUNT RESET");

                        if(break_enable)
                            GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 2+(rcount*1000),"Clear scope data",""); // break

                        // Start scope for measurements
                        if (!scope_meas_run())
                        {
                            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 102,"Timeout, scope is busy","");
                            scope_closePort();

                            return DCVAPI::DIAGSTATUS_DONE;
                        }

                        if(break_enable)
                            GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 801+(rcount*1000),"Pattern Check point",""); // break

                        // Wait for 1 second    (default)
#                       if (!SIM_MODE_ENABLE)
                        hwc.usDelay() |= reg.getTag(delay_time*1e6).get();
                        hwc.usDelay().wait();
#                       else
                        Cosmos::MicroSecDelay::wait((int)(delay_time * 1000000));
#                       endif

                        // Stop scope in order to extract the measurements
                        if (!scope_meas_stop())
                        {
                            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 103,"Timeout, scope is busy","");
                            scope_closePort();

                            return DCVAPI::DIAGSTATUS_DONE;
                        }

                        // Extra 0.2 seconds delay is needed here to get readings stablized.
#                       if (!SIM_MODE_ENABLE)
                        hwc.usDelay() |= reg.getTag(0.2*1e6).get();
                        hwc.usDelay().wait();
#                       else
                        Cosmos::MicroSecDelay::wait((int)(0.2 * 1000000));
#                       endif
       
                        for (int m = 1; m <= meas_list; m++)
                        {
                            char cmdBuf[64];
                            char recBuf[128];

                            for (int i = 0;i < 64; i++) recBuf[i] = 0;
                            sprintf(cmdBuf, "MEASUREMENT:MEAS%d:MEAN?", m);
                            scope_writePort(cmdBuf);
                            scope_readPort(recBuf, 128);
                            sscanf(recBuf, "%e ", &mean);
                            // printf("%d:meas%d:mean:%e", meas_loop, m, mean);

                            // GenericDlog::DLog(100 + rcount * 100, slot, n, mean, expect_value64, lo_limit64, hi_limit64,
                            //                 DCV::DLOG_SCALE_PICO, DCV::DLOG_UNIT_SEC, comments );
                            // if ((rcount == 2) && (slot == 9) && (chan == 5)) mean = 5000.0e-12;  // Insert fail for debuuging
                            if (firstChan == chan) {
                                std::string firstChanDlogMsg(comments);
                                firstChanDlogMsg += " deskew reference channel";
                                GenericDlog::DLog((300+(rcount*1000))+(chan+1), slot, chan + 1, mean, expectedFirstChan,
                                                lowLimitsFirstChan, highLimitsFirstChan, DCV::DLOG_SCALE_PICO, DCV::DLOG_UNIT_SEC,
                                                firstChanDlogMsg.c_str() );

                                //Apply skew adjustment factor. The first channel is used as reference for all channels' skew including itself, apply adjustment after datalog.
                                mean -= skewLaneAdjFactor[chan];

                            } else {
                                //Apply skew adjustment factor.
                                mean -= skewLaneAdjFactor[chan];
                                GenericDlog::DLog((200+(rcount*1000)), slot, chan + 1, mean, expect_value64,
                                                lo_limit64, hi_limit64, DCV::DLOG_SCALE_PICO, DCV::DLOG_UNIT_SEC,
                                                comments );
                            }
                    
                            if (mean > ch_max) ch_max = mean;
                            if (mean < ch_min) ch_min = mean;

                            if (statistic)
                            {
                                printf("mean=%e", mean);

                                sprintf(cmdBuf, "MEASUREMENT:MEAS%d:MAX?", m);
                                scope_writePort(cmdBuf);
                                scope_readPort(recBuf, 128);
                                float max = 0.0;
                                sscanf(recBuf, "%e ", &max);
                                printf(", max:%e", max);

                                sprintf(cmdBuf, "MEASUREMENT:MEAS%d:MINI?", m);
                                scope_writePort(cmdBuf);
                                scope_readPort(recBuf, 128);
                                float min = 0.0;
                                sscanf(recBuf, "%e ", &min);
                                printf(", min:%e", min);

                                sprintf(cmdBuf, "MEASUREMENT:MEAS%d:STD?", m);
                                scope_writePort(cmdBuf);
                                scope_readPort(recBuf, 128);
                                float std = 0.0;
                                sscanf(recBuf, "%e ", &std);
                                printf(", std:%e", std);

                                sprintf(cmdBuf, "MEASUREMENT:MEAS%d:VALUE?", m);
                                scope_writePort(cmdBuf);
                                scope_readPort(recBuf, 128);
                                float val = 0.0;
                                sscanf(recBuf, "%e ", &val);
                                printf(", val:%e", val);
                                printf("\n");
                            }
                        }   // meas_list
                    }   // meas_loop

                    // Reset all CBITS
                    if (slot == 8)
                    {
#                       if (!RATE_1600M_BIT_ENABLE)
                        int idxCnt = rcount*4;
                        skew_readings_8[idxCnt][chan] = mean;
                        if (tx_rate != base_freq_stop){
                            skew_readings_8[idxCnt+1][chan] = mean;
                            skew_readings_8[idxCnt+2][chan] = mean;
                            skew_readings_8[idxCnt+3][chan] = mean;
                        }
#                       else
                        skew_readings_8[rcount][chan] = mean;
#                       if (USE_FIVE_RATE_CAL)
                        if (rcount != 16)
                        {
                            skew_readings_8[rcount+1][chan] = mean;
                            skew_readings_8[rcount+2][chan] = mean;
                            skew_readings_8[rcount+3][chan] = mean;
                        }
#                       endif
#                       endif
                        if (tver_enable)
                            open_cbits_int( slot8_word1[chan], slot8_word2[chan], 0x00000000,     0x00000000);
                    }
                    else
                    {
#                       if (!RATE_1600M_BIT_ENABLE)
                        int idxCnt = rcount*4;
                        skew_readings_9[idxCnt][chan] = mean;
                        if (tx_rate != base_freq_stop){
                            skew_readings_9[idxCnt+1][chan] = mean;
                            skew_readings_9[idxCnt+2][chan] = mean;
                            skew_readings_9[idxCnt+3][chan] = mean;
                        }
#                       else
                        skew_readings_9[rcount][chan] = mean;
#                       if (USE_FIVE_RATE_CAL)
                        if (rcount != 16)
                        {
                            skew_readings_9[rcount+1][chan] = mean;
                            skew_readings_9[rcount+2][chan] = mean;
                            skew_readings_9[rcount+3][chan] = mean;
                        }
#                       endif
#                       endif
                        if (tver_enable)
                            open_cbits_int( slot9_word1[chan], slot9_word2[chan], 0x00000000, 0x00000000);
                    }

                    SERDES.SetEmphasis(pin_txp, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   0.0);
                    SERDES.SetEmphasis(pin_txp, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), 0.0);
                    SERDES.SetEmphasis(pin_txp, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), 0.0);

                    SERDES.SetVswing(pin_txp, swingMinValue);   // VSwing  = 20mV. For reducing the noise when done
                    SERDES.SetVcom(pin_txp, 0.0);
                hwc.usDelay() |= reg.getTag(50000).get(); // for settling of the levels
                    hwc.usDelay().wait();
                }   // for (utl_IPinMLIter pinIter. Per channel loop

                // This datalog is used to determine whether scope is working well.
                int scope_state = 1;
                char    scope_msg[132];
            
                sprintf(scope_msg, "The valid checking of scope readings\n");
                if (ch_max - ch_min <= exp_scope_limit) scope_state = 0;
                GenericDlog::DLog((200+(rcount*1000)+1), slot, TR_NO_INT, scope_state, 1,
                                    1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, scope_msg);

                SERDES.Stop("TX_Sequence");
                SERDES.WaitForSequenceResult("TX_Sequence", TM_PASS); // Assure started before moving on.
            }       // for (rcount = 

            SD1DcvUtil::setBaseFreq(iPins, BASE_RATE, hw_support);

#           if (!RATE_1600M_BIT_ENABLE)
            double drate = 6.4;
#           else
            double drate = 1.6;
#           endif

            if (slot == 8)
            {
                double max[RATE_COUNT];
                double min[RATE_COUNT];
                int     max_ch[RATE_COUNT];
                int     min_ch[RATE_COUNT];
                for (int freq = 0; freq < RATE_COUNT; freq++)
                {
                    max[freq] = -100000000.0;
                    min[freq] =  100000000.0;
                    max_ch[freq] = -1;
                    min_ch[freq] = -1;

                    if (cal_summary) printf("#%3.1f\n", drate);
                    for (int ch = 0; ch < PIN_COUNT; ch++)
                    {
                        if (max[freq] < skew_readings_8[freq][ch])
                        {
                            max[freq] = skew_readings_8[freq][ch];
                            max_ch[freq] = ch + 1;
                        }
                        if (min[freq] > skew_readings_8[freq][ch])
                        {
                            min[freq] = skew_readings_8[freq][ch];
                            min_ch[freq] = ch + 1;
                        }

                        if (cal_summary) printf("%10.7f\n", skew_readings_8[freq][ch] * 1.0e9);
                    }

                    if (chan_list_enable)
                    {
                        max_ch[freq] = chan_list_map[max_ch[freq]];
                        min_ch[freq] = chan_list_map[min_ch[freq]];
                    }

#                   if (!RATE_1600M_BIT_ENABLE)
                    drate += 0.4;
#                   else
                    drate += 0.1;
#                   endif
                }

#               if (!RATE_1600M_BIT_ENABLE)
                drate = 6.4;
#               else
                drate = 1.6;
#               endif

                double allMax   = -100000000.0;
                double allMin   =  100000000.0;
                int    allMaxCh = 0;
                int    allMinCh = 0;

                for (int freq = 0; freq < RATE_COUNT; freq++)
                {
                    char buff[128];

                    sprintf(buff, "Delta of %4.1f Mbps min_ch=%d min=%8.5f max_ch=%d max=%8.5f",
                        drate, min_ch[freq], min[freq]*1.0e9, max_ch[freq], max[freq]*1.0e9);

                    if (is_cal)
                    {
                        bool status = GenericDlog::DLog(2000 + freq * 5, slot, TR_NO_INT, max[freq]-min[freq],
                            0, TR_NO_FLOAT, 2000.0e-12, 
                            DCV::DLOG_SCALE_NANO, DCV::DLOG_UNIT_SEC, buff );
                        if (status == false) slot8_pass = false;
                    }
                    else
                    {
                        double limit   = 0.0;
                        double ui_size = 1.0 / (6.4e9 + 0.4e9 * freq);
                    
                        if (freq == 0)
                            limit = ui_size * vrf_factor_6_4G_hi;
                        else
                            limit = ui_size * vrf_factor_8_0G_hi;
                        GenericDlog::DLog(2000 + freq * 5, slot, TR_NO_INT, max[freq]-min[freq],
                            0, TR_NO_FLOAT, limit, 
                            DCV::DLOG_SCALE_NANO, DCV::DLOG_UNIT_SEC, buff );
                    }

#                   if (!RATE_1600M_BIT_ENABLE)
                    drate += 0.4;
#                   else
                    drate += 0.1;
#                   endif

                    if (allMax < max[freq])
                    {
                        allMax = max[freq];
                        allMaxCh = max_ch[freq];
                    }
                    if (allMin > min[freq])
                    {
                        allMin = min[freq];
                        allMinCh = min_ch[freq];
                    }
                }
                if (cal_summary)
                {
                    printf("Summary:\n");
                    printf("MAX=%10.7f, MAX_CH=%2d MIN=%10.7f MIN_CH=%2d DELTA=%10.7f\n", 
                            allMax * 1.0e9, allMaxCh, allMin * 1.0e9, allMinCh, (allMax-allMin)*1.0e9);
                }
            }
            else // Slot9
            {
                double max[RATE_COUNT];
                double min[RATE_COUNT];
                int     max_ch[RATE_COUNT];
                int     min_ch[RATE_COUNT];
                for (int freq = 0; freq < RATE_COUNT; freq++)
                {
                    max[freq] = -100000000.0;
                    min[freq] =  100000000.0;
                    max_ch[freq] = -1;
                    min_ch[freq] = -1;
                    if (cal_summary) printf("#%3.1f\n", drate);
                    for (int ch = 0; ch < PIN_COUNT; ch++)
                    {
                        if (max[freq] < skew_readings_9[freq][ch])
                        {
                            max[freq] = skew_readings_9[freq][ch];
                            max_ch[freq] = ch + 1;
                        }
                        if (min[freq] > skew_readings_9[freq][ch])
                        {
                            min[freq] = skew_readings_9[freq][ch];
                            min_ch[freq] = ch + 1;
                        }

                        if (cal_summary) printf("%10.7f\n", skew_readings_9[freq][ch] * 1.0e9);
                    }
                    if (chan_list_enable)
                    {
                        max_ch[freq] = chan_list_map[max_ch[freq]];
                        min_ch[freq] = chan_list_map[min_ch[freq]];
                    }

#                   if (!RATE_1600M_BIT_ENABLE)
                    drate += 0.4;
#                   else
                    drate += 0.1;
#                   endif
                }

#               if (!RATE_1600M_BIT_ENABLE)
                drate = 6.4;
#               else
                drate = 1.6;
#               endif

                double allMax   = -100000000.0;
                double allMin   =  100000000.0;
                int    allMaxCh = 0;
                int    allMinCh = 0;

                for (int freq = 0; freq < RATE_COUNT; freq++)
                {
                    char buff[128];

                    sprintf(buff, "Delta of %4.1f Mbps min_ch=%d min=%8.5f max_ch=%d max=%8.5f",
                        drate, min_ch[freq], min[freq]*1.0e9, max_ch[freq], max[freq]*1.0e9);

                    if (is_cal)
                    {
                        bool status = GenericDlog::DLog(2000 + freq * 5, slot, TR_NO_INT, max[freq]-min[freq],
                            0, TR_NO_FLOAT, 2000.0e-12, 
                            DCV::DLOG_SCALE_NANO, DCV::DLOG_UNIT_SEC, buff );
                        if (status == false) slot9_pass = false;
                    }
                    else
                    {
                        double limit   = 0.0;
                        double ui_size = 1.0 / (6.4e9 + 0.4e9 * freq);
                    
                        if (freq == 0)
                            limit = ui_size * vrf_factor_6_4G_hi;
                        else
                            limit = ui_size * vrf_factor_8_0G_hi;

                        GenericDlog::DLog(2000 + freq * 5, slot, TR_NO_INT, max[freq]-min[freq],
                            0, TR_NO_FLOAT, limit, 
                            DCV::DLOG_SCALE_NANO, DCV::DLOG_UNIT_SEC, buff );
                    }

#                   if (!RATE_1600M_BIT_ENABLE)
                    drate += 0.4;
#                   else
                    drate += 0.1;
#                   endif

                    if (allMax < max[freq])
                    {
                        allMax = max[freq];
                        allMaxCh = max_ch[freq];
                    }
                    if (allMin > min[freq])
                    {
                        allMin = min[freq];
                        allMinCh = min_ch[freq];
                    }
                }
                if (cal_summary)
                {
                    printf("Summary:\n");
                    printf("MAX=%10.7f, MAX_CH=%2d MIN=%10.7f MIN_CH=%2d DELTA=%10.7f\n", 
                            allMax * 1.0e9, allMaxCh, allMin * 1.0e9, allMinCh, (allMax-allMin)*1.0e9);
                }

            }       // slot 9
        }           // for (slotItr = 

        if (is_cal)
        {
            for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
            {
                int         slot = (*slotItr).first;
                utl_IPinML  iPinsSlot =((*slotItr).second);

                //double  skew_readings_8[RATE_COUNT][32];
                if (cal_summary)
                {
                    for (int i = 0; i < RATE_COUNT; i++)
                    {
                        for (int j = 0; j < 32; j++)
                        {
                            if (slot ==  8)
                            {
                                printf("%e ", skew_readings_8[i][j]);
                            }
                            else
                            {
                                printf("%e ", skew_readings_9[i][j]);
                            }
                        }
                        printf("\n");
                    }
                }

                PinGroupFilter    filtGrpBy128(iPinsSlot, 128);
                utl_IPinML         pins(filtGrpBy128.PinMLGroup());
                if (slot == 8)
                {
                    if (slot8_pass)
                        write_cal_reg(pins, slot, skew_readings_8);
                    else
                        write_cal_data(pins, slot, LOAD_CAL_EEPROM);
                }
                else if (slot == 9)
                {
                    if (slot9_pass)
                        write_cal_reg(pins, slot, skew_readings_9);
                    else
                        write_cal_data(pins, slot, LOAD_CAL_EEPROM);
                }
            }
            
            //Reflash all boards at the same time
            //  Reflash with an incoplete pin list will cause issues 
            //  with the pin recourse list until setSV3DType is called 
            //  again with a complete list of pins
            Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
        
            // Reflash here
            bool ret = SD1DcvUtil::reflashBoard(iPins, isFirmwareTxOnly());
            
            if (ret != false)
            {
                char buff[128];
                sprintf(buff, "\nCal data has been reflashed for all slots.");
                GenericDlog::DLogTestMessage(2, buff);
            }
            else
            {
                GenericDlog::DLogFailMessage(0, TR_NO_INT, 0,"Failed to reflash Cal data, calibration failed.","");
            }
//            rMngr.dumpSV3dType(iPins);
        }

        SERDES.Disconnect(allpins, SERDES_DCL_TO_DUT);
        if (enableVcomConnection && isHSI2x) {
            SERDES.SetCommonMode(txpins, SERDES_COM_MODE_OFF);
            SERDES.SetVcom(txpins, 0.0);
        }

        if (enableCPHYSettings && isHSI2x)
            SERDES.SetInstrumentMode(txpins, "HSI2:EXT_PIN:DIFF");

    } //for (int hsixIdx(0); hsixIdx < 2

    SYS.DisableDUTPower(supply);

    return DCVAPI::DIAGSTATUS_DONE;
}
