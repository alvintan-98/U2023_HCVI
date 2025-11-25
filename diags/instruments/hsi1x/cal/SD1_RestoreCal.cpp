//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2019 by Cohu Inc., Milpitas, California.                            //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    Xcerra reserves all rights, title and interest with respect to copying,       //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: SD1_RestoreCal.cpp
// Created: January 07, 2019
// Description:
//            Restore the cal factord from EEPROM/file
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iomanip>
#include "SD1_RestoreCal.h"
#include "cal/SD1_Cal_TestID_Registry.h"
#include "UDSDiagSupport.h"

#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "core/testerbus/manager/InstrumentTable.h"  // for InstrumentTable
#include "testerbus/resource/SegmentRsrcIter.h"
#include "dev/PinGroupFilter.h"

#include "instrument_generic/generic/InstrumentBusSM.h" // for Mainstreet->getBus();

#include "config/phx_hsi1x/SV3D_RegDefinition.h"

#include "../common/SD1_DiagUtil.h"

#include "support_lib/hsix/cal_data/HSI1xCalData.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "support_lib/helios_sv3/manageHwRuntime.h"  // check dual firmware version

using namespace LTXC;
using namespace DCV;
using namespace LTXC::Core;
using Helios::SV3DResourceConverter;

#define DUMP_DEBUG_CAL_DATA     0

namespace
{

    const int LOAD_CAL_FILE   = 4;
    const int LOAD_CAL_EEPROM = 8;
    const int MAX_CHANNEL     = 32;
    const int MAX_GROUP       = 8;
    const int RATE_COUNT      = 17;

    double const HELIOS_JITTER_LSB(1/pow(2.0, 28));
    unsigned int const HELIOS_JITTER_REG_DATA(0xFFFFFFFF); // 32 bit register value

    double jitterOffset(1.171);
    double jitterSlope(-0.0458);
    double jitterSquare(-0.002654);
    double jitterCubic(0.0001322);
    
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

    static void write_cal_data(
        const utl_IPinML& iPins,
        Helios::FactoryCalHSI1X * factoryCalData)
    {
        bool isFineAdjustValid = true;
        bool isCoarseAdjustValid = true;
        
        if (isFirmwareTxOnly()){
            isFineAdjustValid = dynamic_cast<Helios::FactoryCalHSI2X*>(factoryCalData)->FineAdjust2.isValid();
            isCoarseAdjustValid = dynamic_cast<Helios::FactoryCalHSI2X*>(factoryCalData)->CoarseAdjust2.isValid();
        }else{
            isFineAdjustValid = factoryCalData->FineAdjust.isValid();
            isCoarseAdjustValid = factoryCalData->CoarseAdjust.isValid();
        }
        if (!(isFineAdjustValid && isCoarseAdjustValid))
        {
            GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 1,"Timing Cal not valid.","");
            return;
        }


        Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
        Core::Register &reg(hwc.getRegister());
        const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
        hwc.usDelay().wait();  // wait for pending delay to complete

        for (Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr)
        {
            reg.setResource(*segLaneItr);

            Cosmos::ArrayOfInt coarseData;
            Cosmos::ArrayOfInt fineData;

            GenericDlog::DLogTestMessage(1,"Loading Calibration ...");
            
            if (isFirmwareTxOnly()){
                fineData = dynamic_cast<Helios::FactoryCalHSI2X*>(factoryCalData)->FineAdjust2.getElement()[0].getIArray();
                coarseData = dynamic_cast<Helios::FactoryCalHSI2X*>(factoryCalData)->CoarseAdjust2.getElement()[0].getIArray();
            }else{
                fineData = factoryCalData->FineAdjust.getElement()[0].getIArray();
                coarseData = factoryCalData->CoarseAdjust.getElement()[0].getIArray();
            }
               
#           if (DUMP_DEBUG_CAL_DATA)
            for(int i = 0; i < RATE_COUNT * MAX_GROUP; i++ )
                std::cout <<"fineData [" << i << "]= "<< fineData[i] << std::endl;
               
            for(int i = 0; i < RATE_COUNT * MAX_CHANNEL; i++ )
                std::cout <<"coarseData [" << i << "]= "<< coarseData[i] << std::endl;
               
            std::cout << "fineSize = " << fineData.size() <<std::endl;
            std::cout << "coarseSize = " << coarseData.size() <<std::endl;
#           endif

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

    static int load_cal_data(const utl_IPinML& iPins, int slot, int cal_mode)
    {

        Core::Resource hsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
        hsi2xRsrc &= iPins.GetFilteredTesterBusResource();
        bool matchPatGenSN = true;

        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (cal_mode & LOAD_CAL_FILE)
        {
            if (hsi2xRsrc.any()) {
                // Load cal data to memory from cal file
                Helios::HSI2xCalData &calData(
                    Helios::HSI2xCalData::reference(instr->getInstrInfo(),
                    Core::InstrCal::READONLY_CAL,
                    true,
                    true));
                    
                if (isEqualCalFileandMBDPatGenSN(instr, &(calData.factoryCal)))
                    write_cal_data(iPins, &(calData.factoryCal));
                else
                    matchPatGenSN &= false;

            } else {
                // Load cal data to memory from cal file
                Helios::HSI1xCalData &calData(
                    Helios::HSI1xCalData::reference(instr->getInstrInfo(),
                    Core::InstrCal::READONLY_CAL,
                    true,
                    true));
                write_cal_data(iPins, &(calData.factoryCal));
            }
        }
        else if (cal_mode & LOAD_CAL_EEPROM)
        {
            if (hsi2xRsrc.any()) {
                // Load cal data to memory from EEProm
                Helios::HSI2xCalData &calData(
                    Helios::HSI2xCalData::reference(instr->getInstrInfo(),
                    Core::InstrCal::READONLY_CAL,
                    true,
                    false));

                if (isEqualCalFileandMBDPatGenSN(instr, &(calData.factoryCal)))
                    write_cal_data(iPins, &(calData.factoryCal));
                else
                    matchPatGenSN &= false;

            } else {
                // Load cal data to memory from EEProm
                Helios::HSI1xCalData &calData(
                    Helios::HSI1xCalData::reference(instr->getInstrInfo(),
                    Core::InstrCal::READONLY_CAL,
                    true,
                    false));
                write_cal_data(iPins, &(calData.factoryCal));
            }
        }

        if (!matchPatGenSN) {
            GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Cal File expected PatGen Module SN does not match the one installed on the board...cal restore aborted","");
            return -1;
        }

            return 0;
    }

    void writeSwingCaltoHw(const utl_IPinML& iPins, int cal_mode)
    {
        double const HELIOS_SWING_OFFSET_LSB(1.0e-6);
        double const HELIOS_SWING_SLOPE_LSB(1/pow(2.0, 28));
        unsigned int const HELIOS_SWING_REG_DATA(0xFFFFFFFF); // 32 bit register value
        const int MAX_CHANNEL = 32;

        Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
        Core::Register &reg(hwc.getRegister());
        const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
        int slot = 0;

        hwc.usDelay().wait();  // wait for pending delay to complete

        for (Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr)
        {
            if ((segLaneItr.getRegisterBus().getName().find("BusA") == std::string::npos))
                continue;

            //reg.setResource(*segLaneItr);
            Helios::HSI2xCalData *calData = 0;

            slot = segLaneItr->getSlotId();

            int swingOffset[MAX_CHANNEL];
            int swingSlope[MAX_CHANNEL];
            int swingCmOnOffset[MAX_CHANNEL];
            int swingCmOnSlope[MAX_CHANNEL];

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if(cal_mode & (LOAD_CAL_FILE | LOAD_CAL_EEPROM))
            {
                if (cal_mode & LOAD_CAL_FILE) {
                    calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true, true);
                }
                else if (cal_mode & LOAD_CAL_EEPROM) {
                    calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true, false);
                }

                if (!calData->factoryCal.swing.isValid()) {
                    GenericDlog::DLogFailMessage(slot, TR_NO_INT, 2,"Swing Cal not valid...swing cal restore aborted","");
                    return;
                }
            } else{
                return;
            }

            double convert = 0.0;
            for (int i = 0; i < MAX_CHANNEL; i++)
            {
                //disallow negative offset values for swing cal to workaround bug in Instrospect Module that wraps around and sets swing value to maximum if programmed value is low (near 20mV)
                convert = calData->factoryCal.swing.getElement()[0][i].getD(0);
                convert = (convert < 2.0e-6) ? 2.0e-6 : convert;
                swingOffset[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                    convert, HELIOS_SWING_OFFSET_LSB, HELIOS_SWING_REG_DATA);
                convert = calData->factoryCal.swing.getElement()[0][i].getD(1);
                swingSlope[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                    convert, HELIOS_SWING_SLOPE_LSB, HELIOS_SWING_REG_DATA);

                convert = calData->factoryCal.swing.getElement()[1][i].getD(0);
                convert = (convert < 2.0e-6) ? 2.0e-6 : convert;
                swingCmOnOffset[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                    convert, HELIOS_SWING_OFFSET_LSB, HELIOS_SWING_REG_DATA);
                convert = calData->factoryCal.swing.getElement()[1][i].getD(1);
                swingCmOnSlope[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                    convert, HELIOS_SWING_SLOPE_LSB, HELIOS_SWING_REG_DATA);
            }

            Cosmos::ArrayOfInt swingOffsetHw(swingOffset, MAX_CHANNEL, false);
            Cosmos::ArrayOfInt swingSlopeHw(swingSlope, MAX_CHANNEL, false);
            Cosmos::ArrayOfInt swingCmOnOffsetHw(swingCmOnOffset, MAX_CHANNEL, false);
            Cosmos::ArrayOfInt swingCmOnSlopeHw(swingCmOnSlope, MAX_CHANNEL, false);

#if 0
            for(int i = 0; i < MAX_CHANNEL; i++){
                std::cout <<"swingOffsetHw [" << i << "]= " << swingOffsetHw[i] << std::endl;
                std::cout <<"swingSlopeHw [" << i << "]= "<< std::hex << swingSlopeHw[i] << std::dec << std::endl;
                std::cout <<"swingCmOnOffsetHw [" << i << "]= " << swingCmOnOffsetHw[i] << std::endl;
                std::cout <<"swingCmOnSlopeHw [" << i << "]= "<< std::hex << swingCmOnSlopeHw[i] << std::dec << std::endl;
            }
#endif

            reg.setResource(*segLaneItr);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
            reg.dmaWrite(0x515, swingOffsetHw);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
            reg.dmaWrite(0x517, swingSlopeHw);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
            reg.dmaWrite(0x519, swingCmOnOffsetHw);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
            reg.dmaWrite(0x51B, swingCmOnSlopeHw);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
        }
    }

    void writeVodCaltoHw(const utl_IPinML& iPins, int cal_mode)
    {
        double const HELIOS_VOD_OFFSET_LSB(1.0e-6);
        double const HELIOS_VOD_SLOPE_LSB(1/pow(2.0, 28));
        double const HELIOS_VOD_4th5th_LSB(1/pow(2.0, 44));
        double const HELIOS_VOD_SQUARE_LSB(HELIOS_VOD_SLOPE_LSB/1.0e-3);
        double const HELIOS_VOD_CUBIC_LSB(HELIOS_VOD_SLOPE_LSB/(HELIOS_VOD_OFFSET_LSB));
        double const HELIOS_VOD_QUAD_LSB((HELIOS_VOD_4th5th_LSB/(HELIOS_VOD_OFFSET_LSB*1.0e-3)));
        double const HELIOS_VOD_QUINT_LSB((HELIOS_VOD_4th5th_LSB/(HELIOS_VOD_OFFSET_LSB*HELIOS_VOD_OFFSET_LSB)));
        unsigned int const HELIOS_VOD_REG_DATA(0xFFFFFFFF); // 32 bit register value
        const int MAX_CHANNEL = 32;

        Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
        Core::Register &reg(hwc.getRegister());
        const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
        int slot = 0;

        hwc.usDelay().wait();  // wait for pending delay to complete

        for (Core::SegmentRsrcIter segLaneItr(lanes); !segLaneItr.atEnd(); ++segLaneItr)
        {
            if ((segLaneItr.getRegisterBus().getName().find("BusA") == std::string::npos))
                continue;

            //reg.setResource(*segLaneItr);
            Helios::HSI2xCalData *calData = 0;

            slot = segLaneItr->getSlotId();

            int rxThresholdOffset[MAX_CHANNEL];
            int rxThresholdSlope[MAX_CHANNEL];
            int rxThresholdSquare[MAX_CHANNEL];
            int rxThresholdCubic[MAX_CHANNEL];
            int rxThresholdQuad[MAX_CHANNEL];
            int rxThresholdQuint[MAX_CHANNEL];

            Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
            if(cal_mode & (LOAD_CAL_FILE | LOAD_CAL_EEPROM))
            {
                if (cal_mode & LOAD_CAL_FILE) {
                    calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true, true);
                }
                else if (cal_mode & LOAD_CAL_EEPROM) {
                    calData = &Helios::HSI2xCalData::reference(instr->getInstrInfo(), Core::InstrCal::READONLY_CAL, true, false);
                }

                if (!calData->factoryCal.vod.isValid()) {
                    GenericDlog::DLogFailMessage(slot, TR_NO_INT, 1,"Vod Cal not valid...vod cal restore aborted","");
                    return;
                }
            } else{
                return;
            }

            double convert = 0.0;
            for (int i = 0; i < MAX_CHANNEL; i++)
            {
                convert = calData->factoryCal.vod.getElement()[i].getD(0);
                rxThresholdOffset[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                    convert, HELIOS_VOD_OFFSET_LSB, HELIOS_VOD_REG_DATA);
                convert = calData->factoryCal.vod.getElement()[i].getD(1);
                rxThresholdSlope[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                    convert, HELIOS_VOD_SLOPE_LSB, HELIOS_VOD_REG_DATA);
                convert = calData->factoryCal.vod.getElement()[i].getD(2);
                rxThresholdSquare[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                    convert, HELIOS_VOD_SQUARE_LSB, HELIOS_VOD_REG_DATA);
                convert = calData->factoryCal.vod.getElement()[i].getD(3);
                rxThresholdCubic[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                    convert, HELIOS_VOD_CUBIC_LSB, HELIOS_VOD_REG_DATA);
                convert = calData->factoryCal.vod.getElement()[i].getD(4);
                rxThresholdQuad[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                    convert, HELIOS_VOD_QUAD_LSB, HELIOS_VOD_REG_DATA);
                convert = calData->factoryCal.vod.getElement()[i].getD(5);
                rxThresholdQuint[i] = Helios::HSIxCalDataUtil::getInstance()->convertTwosComplement(
                    convert, HELIOS_VOD_QUINT_LSB, HELIOS_VOD_REG_DATA);
            }

            Cosmos::ArrayOfInt rxThresholdOffsetHw(rxThresholdOffset, MAX_CHANNEL, false);
            Cosmos::ArrayOfInt rxThresholdSlopeHw(rxThresholdSlope, MAX_CHANNEL, false);
            Cosmos::ArrayOfInt rxThresholdSquareHw(rxThresholdSquare, MAX_CHANNEL, false);
            Cosmos::ArrayOfInt rxThresholdCubicHw(rxThresholdCubic, MAX_CHANNEL, false);
            Cosmos::ArrayOfInt rxThresholdQuadHw(rxThresholdQuad, MAX_CHANNEL, false);
            Cosmos::ArrayOfInt rxThresholdQuintHw(rxThresholdQuint, MAX_CHANNEL, false);

            #if 0
            for(int i = 0; i < MAX_CHANNEL; i++){
                std::cout <<"rxThresholdOffsetHw [" << i << "]= " << std::hex << rxThresholdOffsetHw[i] << std::endl;
                std::cout <<"rxThresholdSlopeHw [" << i << "]= " << std::hex << rxThresholdSlopeHw[i] << std::endl;
                std::cout <<"rxThresholdSquareHw [" << i << "]= " << std::hex << rxThresholdSquareHw[i] << std::endl;
                std::cout <<"rxThresholdCubicHw [" << i << "]= " << std::hex << rxThresholdCubicHw[i] << std::endl;
                std::cout <<"rxThresholdQuadHw [" << i << "]= " << std::hex << rxThresholdQuadHw[i] << std::endl;
                std::cout <<"rxThresholdQuintHw [" << i << "]= " << std::hex << rxThresholdQuintHw[i] << std::endl;
            }
            #endif

            reg.setResource(*segLaneItr);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
            reg.dmaWrite(0x415, rxThresholdOffsetHw);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
            reg.dmaWrite(0x417, rxThresholdSlopeHw);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
            reg.dmaWrite(0x419, rxThresholdSquareHw);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
            reg.dmaWrite(0x41B, rxThresholdCubicHw);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
            reg.dmaWrite(0x41D, rxThresholdQuadHw);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
            reg.dmaWrite(0x41F, rxThresholdQuintHw);
            hwc.usDelay() |= reg.getTag(SV3D_CAL_REG_WR_DELAY).get();
            hwc.usDelay().wait();
        }

    }

}   // namespace


LTXC::DCVAPI::DiagStatus SD1_RestoreCal::Execute(const utl_IPinML& iPins)
{
    bool    enable(false);
    bool    is_sim (false);
    bool    isTxOnly(false);

    DCV::GenericDlog::useRegistry(SD1_cal_Registry);
    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    DiagSupportLib::GetCharParameter("Enable", enable);

    DiagSupportLib::GetCharParameter("JitterOffset", jitterOffset);
    DiagSupportLib::GetCharParameter("JitterSlope", jitterSlope);
    DiagSupportLib::GetCharParameter("JitterSquare", jitterSquare);
    DiagSupportLib::GetCharParameter("JitterCubic", jitterCubic);
    DiagSupportLib::GetTaskParameter("FirmwareTxOnly", isTxOnly, false);
    
    if (isTxOnly){
        Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());
        bool containsComboFw = rMngr.containsComboFirmware();
        if (containsComboFw == false){
            std::cout << "The current Firmware does not support TX Only mode" << std::endl;
            return DCVAPI::DIAGSTATUS_ERROR;
        }
    }

    if(!enable)
    {
        std::cout << std::endl << "Char parameter (Enable) is not set, no action is taken."
            << std::endl << std::endl;

        return DCVAPI::DIAGSTATUS_FAIL;
    }

    is_sim     = LTXC::Core::TesterBusIf().isSimMode();

    PinGroupFilter filtGrp(iPins, 128);
    SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    
    for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
    {
        int slot = (*slotItr).first;

        if (is_sim)
        {
            DCV::GenericDlog::DLogPassMessage(slot, TR_NO_INT, 0, "Simulation mode: Done.", NULL);
        }
        else
        {
            utl_IPinML slot_pins = (*slotItr).second;
            bool isHsi1x = SD1DcvUtil::IsHSI1x(slot_pins);

            int statusCode = load_cal_data(slot_pins, slot, LOAD_CAL_EEPROM);

            if (!isHsi1x){
                if (statusCode == -1) continue; //module sn mismatch, skip module cal load
                writeSwingCaltoHw(slot_pins, LOAD_CAL_EEPROM);

                if (!isTxOnly)
                    writeVodCaltoHw(slot_pins, LOAD_CAL_EEPROM);
            }

            bool ret = SD1DcvUtil::reflashBoard(slot_pins);
            if (ret != false)
            {
                char buff[128];
                sprintf(buff, "\nSlot %d: Cal data has been reflashed.", slot);
                GenericDlog::DLogPassMessage(slot, TR_NO_INT, 0, buff, "");
            }
            else
            {
                GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,
                            "Failed to reflash Cal data, calibration failed.","");
            }
        }
    }

    return DCVAPI::DIAGSTATUS_DONE;
}
