
/*************************************************************************\
*   (c) Copyright 2017-2017 by Xcerra, Milpitas, California.              *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: SD1_DiagUtil.cpp
//
// Purpose: Utility functions for use by HSI1X diags.
//
// History:
//   08/02/2017              Created
//
//////////////////////////////////////////////////////////////////////////

#include <cmath>
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/InstrTypeRsrcIter.h"
#include "core/instrument_generic/jtag/JTagMaster.h"
#include "core/instrument_generic/jtag/JTagSvfParser.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"

// #include "UTLDCVDispatch.h"
#include "UnisonPlugin.h"

#include "dev/PinGroupFilter.h"

//#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"


#include "genericDlog.h"                             // for GenericDlog

#include <iomanip>
#include "SD1_DiagUtil.h"

#include "cosmlib/numeric/EngValue.h"
#include "support_lib/helios_sv3/helios.h"
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"
#include "support_lib/helios_sv3/manageHwRuntime.h"  // set firmware version

#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"      // for MainStreet access.
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoardHandler.h"
#include "dev/DcvApiDiagSupport.h"
#include "UDSDiagSupport.h"
#include "instrument_generic/generic/InstrumentBusSM.h" // for Mainstreet->getBus();
#include "instrument_generic/i2c/I2cBus.h"              // for findI2cBus();
#include "instrument_generic/i2c/I2cGpio.h"             // for GPIO device (supports PCA9501 GPIO section).

#include "dcv_optionscfg/DCVOptions.h"

#define DISPLAY_PIN_NAME_ENABLE     0

// using namespace UTL;
using namespace LTXC;
// using namespace LTXC::DCVAPI;
// using namespace LTXC::HELIOS::SV3D;
// using namespace LTXC::Core;
using Core::JTagSvfParser;
using Helios::SV3DResourceConverter;

int SD1DcvUtil::slot_count    = 0;
int SD1DcvUtil::slot_num[40]  = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
int SD1DcvUtil::slot_rate[40]  = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

Core::Instrument * SD1DcvUtil::lbMod0 = NULL;
Core::Instrument * SD1DcvUtil::lbMod1 = NULL;
Core::Instrument * SD1DcvUtil::curLB  = NULL;

//***************************************************************************
//*Data for gain, equaliztion and emphasis settings.
//***************************************************************************
double gain_r0[4][24];
double gain_r1[4][4];
double gain_r2[4][4];

double equal_r0[4][24];
double equal_r1[4][4];
double equal_r2[4][4];

int    emphasis_pre_data_r0[4][24];
int    emphasis_post1_data_r0[4][24];
int    emphasis_post2_data_r0[4][24];
int    emphasis_pre_data_r1[4][4];
int    emphasis_post1_data_r1[4][4];
int    emphasis_post2_data_r1[4][4];
int    emphasis_pre_data_r2[4][4];
int    emphasis_post1_data_r2[4][4];
int    emphasis_post2_data_r2[4][4];

double emphasis_pre_r0[4][24]   =     {{  0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0  },
                                       {  0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0  },
                                       { -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,
                                         -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,
                                         -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0  },
                                       {  0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0  }};

double emphasis_post1_r0[4][24] =     {{  0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0  },
                                       { -0.125, -0.125, -0.125, -0.125, -0.125, -0.125, -0.125, -0.125,
                                         -0.125, -0.125, -0.125, -0.125, -0.125, -0.125, -0.125, -0.125,
                                         -0.125, -0.125, -0.125, -0.125, -0.125, -0.125, -0.125, -0.125},
                                       { -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,
                                         -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,
                                         -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0,   -1.0  },
                                       {  0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0  }};

double emphasis_post2_r0[4][24] =     {{  0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0  },
                                       {  0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0  },
                                       {  0.95,   0.95,   0.95,   0.95,   0.95,   0.95,   0.95,   0.95,
                                          0.95,   0.95,   0.95,   0.95,   0.95,   0.95,   0.95,   0.95,
                                          0.95,   0.95,   0.95,   0.95,   0.95,   0.95,   0.95,   0.95 },
                                       {  0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,
                                          0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0,    0.0  }};

double emphasis_pre_r1[4][4]    =     {{  0.0,    0.0,    0.0,    0.0  },
                                       {  0.0,    0.0,    0.0,    0.0  },
                                       { -1.0,   -1.0,   -1.0,   -1.0  },
                                       {  0.0,    0.0,    0.0,    0.0  }};
double emphasis_post1_r1[4][4]  =     {{  0.0,    0.0,    0.0,    0.0  },
                                       { -0.125, -0.125, -0.125, -0.125},
                                       { -1.0,   -1.0,   -1.0,   -1.0  },
                                       {  0.0,    0.0,    0.0,    0.0  }};
double emphasis_post2_r1[4][4]  =     {{  0.0,    0.0,    0.0,    0.0  },
                                       {  0.0,    0.0,    0.0,    0.0  },
                                       {  0.95,   0.95,   0.95,   0.95 },
                                       {  0.0,    0.0,    0.0,    0.0  }};

double emphasis_pre_r2[4][4]    =     {{  0.0,    0.0,    0.0,    0.0  },
                                       {  0.0,    0.0,    0.0,    0.0  },
                                       { -1.0,   -1.0,   -1.0,   -1.0  },
                                       {  0.0,    0.0,    0.0,    0.0  }};
double emphasis_post1_r2[4][4]  =     {{  0.0,    0.0,    0.0,    0.0  },
                                       { -0.125  -0.125, -0.125, -0.125},
                                       { -1.0,   -1.0,   -1.0,   -1.0  },
                                       {  0.0,    0.0,    0.0,    0.0  }};
double emphasis_post2_r2[4][4]  =     {{  0.0,    0.0,    0.0,    0.0  },
                                       {  0.0,    0.0,    0.0,    0.0  },
                                       {  0.95,   0.95,   0.95,   0.95 },
                                       {  0.0,    0.0,    0.0,    0.0  }};


// Copy constructor
PinInfoStatusData::PinInfoStatusData(const PinInfoStatusData &from)
{
  slot = from.slot;
  chNum = from.chNum;
  meas1D = from.meas1D;
  expect1D = from.expect1D;
  isPass = from.isPass;
}

PinInfoStatusData& PinInfoStatusData::operator=(const PinInfoStatusData &rhs)
{
  if (this != &rhs) {
    slot = rhs.slot;
    chNum = rhs.chNum;
    meas1D = rhs.meas1D;
    expect1D = rhs.expect1D;
    isPass = rhs.isPass;
  }
  return *this;
}

//****************************************************************************************** 
// The following code is preserved in case we are going to use register 0x954 to 
// control cal EEPROM contents usage.
//****************************************************************************************** 
//
//void SD1DcvUtil::disableEEProm(const utl_IPinML& iPins, bool disable)
//{
//	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
//    
//    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
//	Core::Register &reg(hwc.getRegister());
//
//    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
//    {
//        Core::RegisterBus &rbus(segItr.getRegisterBus());
//        reg.setRegisterBus(rbus);
//        if (disable)
//        {
//		    reg.write(0x954, 1);
//        }
//        else
//        {
//		    reg.write(0x954, 0);
//        }
//	}
//    microSecDly(iPins, 20000);
//}
//******************************************************************************
// Write cal factors to user data area for specified data rate
// Argument zero is used to determine to get cal factors from cal file or put
// zero instead.
//******************************************************************************
// void SD1DcvUtil::writeUserDelayValues(const utl_IPinML& iPins, int slot, int rate, bool zero)
// {
//     Cosmos::ArrayOfInt fineData;
//     Cosmos::ArrayOfInt coarseData;
//            
//     Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
//     Helios::HSI1xCalData &calData(Helios::HSI1xCalData::reference(instr->getInstrInfo(),Core::InstrCal::READONLY_CAL, true, true));
//     fineData   = calData.factoryCal.FineAdjust.getElement()[0].getIArray();
//     coarseData = calData.factoryCal.CoarseAdjust.getElement()[0].getIArray();
//                
// 	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
//     Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
//     Core::Register &reg(hwc.getRegister());
// 
//     const int delay_time = 10000;
//     unsigned int seg_count = 0;
// 
//     if (rate == 0) rate = 15;
//     for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
//     {
//         reg.setResource(*segItr); // Select all pins on the segment.
// 
//         unsigned int coarse_mask = 1;
//         for (int count = 0; count < 16; count++)
//         {
//             unsigned int i = rate * MAX_CHANNEL + 16 * seg_count + count;
// 		    reg.write(CFG_TARGT_MSK, coarse_mask); coarse_mask <<= 1;
//             hwc.usDelay().wait(reg.getTag(20000).get()); // Delay 20 mS
//             if (zero)
//             {
// 		        reg.write(TX_CRS_DELAY, 0);
//             }
//             else
//             {
// 		        reg.write(TX_CRS_DELAY, coarseData[i]);
//             }
//             hwc.usDelay().wait(reg.getTag(20000).get()); // Delay 20 mS
//         }
//         seg_count++;
// 	}
// 
//     seg_count = 0;
//     for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
//     {
//         reg.setResource(*segItr); // Select all pins on the segment.
// 
//         unsigned int fine_mask = 1;
//         for (int count = 0; count < 4; count++)
//         {
// 		    reg.write(CFG_TARGT_MSK, fine_mask); fine_mask <<= 1;
//             hwc.usDelay().wait(reg.getTag(20000).get()); // Delay 20 mS
//             if (zero)
//             {
// 		        reg.write(TX_FIN_DELAY, 0);
//             }
//             else
//             {
//                 unsigned int i = rate * MAX_GROUP + 4 * seg_count + count;
// 		        reg.write(TX_FIN_DELAY, fineData[i]);
//             }
//             hwc.usDelay().wait(reg.getTag(20000).get()); // Delay 20 mS
//         }
//         seg_count++;
// 	}
// }
//****************************************************************************************** 

//******************************************************************************
// Set the base frequency
//******************************************************************************
void SD1DcvUtil::setBaseFreq(const utl_IPinML& iPins, double freq_Mbps, bool hw_support)
{
    FloatM1D value(iPins.GetNumPins(), freq_Mbps * 1.0e6);
  UTL::PinML hsi1xPins;
  UTL::PinML hsi2xPins;
  getPinMLFromIPinMLForHsix(iPins, hsi1xPins, hsi2xPins);
  utl_IPinML hsi1xIPins = UTL_GetInternalPinML(hsi1xPins);
  utl_IPinML hsi2xIPins = UTL_GetInternalPinML(hsi2xPins);

  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::Resource allHsi1xRsrc(Helios::UTL_INSTR_NAME_HSI1x);
  allHsi1xRsrc &= rsrc;
  if (allHsi1xRsrc.any()) {
    HELIOS_DRIVER *hsi1xDvr(HeliosDriverMrg::getInstance()->getHeliosDriver(allHsi1xRsrc));
    hsi1xDvr->SetDataRate(hsi1xIPins, value); // This call will update the info in the cache memory
  }

  Core::Resource allHsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
  allHsi2xRsrc &= rsrc;
  if (allHsi2xRsrc.any()) {
    HELIOS_DRIVER *hsi2xDvr(HeliosDriverMrg::getInstance()->getHeliosDriver(allHsi2xRsrc));
    hsi2xDvr->SetDataRate(hsi2xIPins, value); // This call will update the info in the cache memory
  }

    SD1DcvUtil::updateCal(iPins, hw_support);
}

//******************************************************************************
// Reflash
//******************************************************************************
bool SD1DcvUtil::reflashBoard(const utl_IPinML& iPins)
{
    return reflashBoard(iPins, false);
}

bool SD1DcvUtil::reflashBoard(const utl_IPinML& iPins, bool TxOnly)
{
    std::string path = getenv("CUSTOMER_DIR");
    path = path + "/plugins/config/optional/PHX/hsi1x";
    std::string svfFile(UTL::Plugin::FindPathFile(UTL::Plugin::GetPathFiles(path), "sv3dReconfig.svf"));

    const Core::Resource    testRsrc(iPins.GetFilteredTesterBusResource());
	Cosmos::MicroSecDelay   waitDly;
    int                     delay_time  = 0;

    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();

    // reconfigure SV3D through JTAG
    for(Core::SlotRsrcIter sitr(testRsrc); !sitr.atEnd(); ++sitr)
    {
        int slot = sitr.getSlotId();

        Core::JTagPort &jport(sitr.getInstrument().getBus().getJTagPort("JTag2_0"));

        Core::JTagDeviceList devList;
        const Core::JTagChain &chain(jport.master().getChain(jport));
        devList.push_back(chain[0]);  // Port2_0 chain only has 1 device so directly push into devlist.

        Core::JTagAccess jacc(hwc, devList);
        Core::JTagSvfParser::Pointer doParse(new JTagSvfParser(svfFile));
        if (!doParse->validate())
        {
            GenericDlog::DLogFailMessage(slot, TR_NO_INT, 403,"Fail to find svf file to reflash HSI1x.","");
            return false;
        }

        bool stat(doParse->load(&jacc));
        if (!stat) {
            GenericDlog::DLogFailMessage(slot, TR_NO_INT, 403,"Fail to load svf file to reflash HSI1x.","");
            return false;
        }   
        delay_time += 10000000; // Start 10 sec delay for this board, but do not wait.
    }
    waitDly.wait(delay_time); // Wait here after all boards have been reconfigured.

    Helios::RuntimeManager &rMngr(Helios::RuntimeManager::Reference());

    // set SV3D Personality in Runtime Manager
    if (TxOnly) {
        rMngr.setSV3dType(iPins, Helios::TX32Type);
    }
    else {
        rMngr.setSV3dType(iPins, Helios::TX32RX24Type);
    }
    // initialize system clock on SV3D
    rMngr.SV3DSelfReset(iPins);
    rMngr.dumpSV3dType(iPins);
    
    // Do post load
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::Resource allHsi1xRsrc(Helios::UTL_INSTR_NAME_HSI1x);
  allHsi1xRsrc &= rsrc;
  if (allHsi1xRsrc.any())
    dvrMgr->GetDriver("HSI1x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
  Core::Resource allHsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
  allHsi2xRsrc &= rsrc;
  if (allHsi2xRsrc.any()) {
    dvrMgr->GetDriver("HSI2x")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    dvrMgr->GetDriver("hsi2x_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
  }

    return true;
}

//******************************************************************************
// Update Cal
//******************************************************************************
void SD1DcvUtil::updateCal(const utl_IPinML& iPins, bool hw_support)
{
    int     fine_cal_map[8] = { 1,  2,  3,  4, 17, 18, 19, 20};
    PinML   txppins;
    PinML   txnpins;
    PinML   rxppins;
    PinML   rxnpins;
    int     map_count   = sizeof(fine_cal_map) / sizeof(int);

    buildChannelGroups(iPins, -1, txppins, txnpins, rxppins, rxnpins, fine_cal_map, fine_cal_map, map_count);
    PinML   txpins = txppins + txnpins;
  	utl_IPinML iTxpins = UTL_GetInternalPinML(txpins);

  const SV3DResourceConverter lanes1(iPins.GetFilteredTesterBusResource());
  const SV3DResourceConverter lanes2(iTxpins.GetFilteredTesterBusResource());
    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());

  for (Core::SegmentRsrcIter segLaneItr(lanes1); !segLaneItr.atEnd(); ++segLaneItr)
    {
    reg.setResource(*segLaneItr); // Select all pins on the segment.
		reg.write(TX_CRS_DELAY, 1);
    hwc.usDelay().wait(reg.getTag(20000).get()); // Delay 20 mS
	}
    // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 403,"write 1 to TX_CRS_DELAY","");

  for (Core::SegmentRsrcIter segLaneItr(lanes2); !segLaneItr.atEnd(); ++segLaneItr)
    {
    reg.setResource(*segLaneItr); // Select all groups on the segment.
		reg.write(TX_FIN_DELAY, 15000);
    hwc.usDelay().wait(reg.getTag(20000).get()); // Delay 20 mS
	}
    // GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 403,"write 15000 to TX_FIN_DELAY","");

  for (Core::SegmentRsrcIter segLaneItr(lanes1); !segLaneItr.atEnd(); ++segLaneItr)
    {
    reg.setResource(*segLaneItr); // Select all pins on the segment.
        if (hw_support)
		    reg.write(TX_CRS_DELAY, 0);
    else
		    reg.write(TX_CRS_DELAY, 750);
    hwc.usDelay().wait(reg.getTag(20000).get()); // Delay 20 mS
	}

    //if (hw_support)
    //    GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 403,"write 750 to TX_CRS_DELAY","");
    //else
    //    GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 403,"write 0 to TX_CRS_DELAY","");

  for (Core::SegmentRsrcIter segLaneItr(lanes2); !segLaneItr.atEnd(); ++segLaneItr)
    {
    reg.setResource(*segLaneItr); // Select all pins on the segment.
        if (hw_support)
		    reg.write(TX_FIN_DELAY, 0);
    else
		    reg.write(TX_FIN_DELAY, -300000);
    hwc.usDelay().wait(reg.getTag(20000).get()); // Delay 20 mS
	}
    // if (hw_support)
    //     GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 403,"write 0 to TX_FIN_DELAY","");
    // else
    //     GenericDlog::DLogFailMessage(TR_NO_INT, TR_NO_INT, 403,"write -300000 to TX_FIN_DELAY","");

    // GenericDlog::DLogPassMessage(TR_NO_INT, TR_NO_INT, 50,"updateCal is called.","");
}

void  SD1DcvUtil::buildTestSlot( const utl_IPinML & iPins)
{
    slot_count  = 0;

    PinGroupFilter filterAllPinPerSlot(iPins, 128);		 // Select all channels on the slot
    SlotIPinMLMap allPinPerSlotMap(filterAllPinPerSlot.SlotPinMLGroupMap());

    SlotIPinMLMap::iterator slotItr;
    for (slotItr = allPinPerSlotMap.begin(); slotItr!= allPinPerSlotMap.end(); slotItr++ )
    {
        int             slot = slotItr->first;
        BoolS           SlotValid;
        BoardInfoStruct info = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
        slot_num[slot_count] = slot;

        // unsigned  pref= (unsigned int)info.Prefix;
        // unsigned  part= (unsigned int)info.PartNumber;
        unsigned  var = (unsigned int)info.Variation;
        // std::cout << "Inst=" << pref << "-" << part << "-" << var << std::endl;
        switch (var)
        {
            case 0: slot_rate[slot_count] = 3;  // 12.8 G
                    break;
            case 10:slot_rate[slot_count] = 2;  // 8.0 G
                    break;
            case 20:
            default:
                    slot_rate[slot_count] = 1;  // 4.0 G
                    break;
        }
        slot_count++;
    }
}

//******************************************************************************
// Build channel groups for TX-positive, RX-positive, TX-negative &
// RX-negative pin types
//******************************************************************************
void SD1DcvUtil::buildChannelGroups(
  const utl_IPinML & allPins,
  int freq_select,
  PinML &txppins,
  PinML &txnpins,
  PinML &rxppins,
  PinML &rxnpins,
  int *map_tx,
  int *map_rx,
  int map_count)
{
    bool first = true;
  	utl_IPinML iPins    = allPins;

    if (freq_select != -1)
    {
        PinGroupFilter filtGrp(allPins, 1);
        SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());
        SlotIPinMLMap::iterator slotItr;

        PinML   used_pins;

	    for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ )
	    {
            int     slot    = (*slotItr).first;
            int     index   = -1;

            for (int i = 0; i < slot_count; i++)
            {
                if (slot_num[i] == slot)
                {
                    index = i;
                    break;
                }
            }

            if (index == -1)                    continue;
            if (slot_rate[index] < freq_select) continue;

	        utl_IPinML	slot_pins	= (*slotItr).second;

            if (first)
            {
                used_pins   = UTL_GetPinMLFromPgid(slot_pins.GetPgid());
                first = false;
            }
            else
            {
                used_pins   = used_pins + UTL_GetPinMLFromPgid(slot_pins.GetPgid());
            }
        }
  	    iPins    = UTL_GetInternalPinML(used_pins);
    }

    first = true;
    for (int count = 0; count < map_count; count++)
    {
        int chan_txp = map_tx[count] - 1;
        int chan_txn = map_tx[count] - 1 + 64 ;
        int chan_rxp = map_rx[count] - 1 + 32;
        int chan_rxn = map_rx[count] - 1 + 96 ;

        PinGroupFilter	filtGrpBySlot_txp(iPins, 128, chan_txp);
        PinGroupFilter	filtGrpBySlot_txn(iPins, 128, chan_txn);
        PinGroupFilter	filtGrpBySlot_rxp(iPins, 128, chan_rxp);
        PinGroupFilter	filtGrpBySlot_rxn(iPins, 128, chan_rxn);

    	utl_IPinML		pinInfoGrpBySlot_txp(filtGrpBySlot_txp.PinMLGroup());
    	utl_IPinML		pinInfoGrpBySlot_txn(filtGrpBySlot_txn.PinMLGroup());
    	utl_IPinML		pinInfoGrpBySlot_rxp(filtGrpBySlot_rxp.PinMLGroup());
    	utl_IPinML		pinInfoGrpBySlot_rxn(filtGrpBySlot_rxn.PinMLGroup());

		PinML 			pins_txp = UTL_GetPinMLFromPgid(pinInfoGrpBySlot_txp.GetPgid());
		PinML 			pins_txn = UTL_GetPinMLFromPgid(pinInfoGrpBySlot_txn.GetPgid());
		PinML 			pins_rxp = UTL_GetPinMLFromPgid(pinInfoGrpBySlot_rxp.GetPgid());
		PinML 			pins_rxn = UTL_GetPinMLFromPgid(pinInfoGrpBySlot_rxn.GetPgid());

#       if (DISPLAY_PIN_NAME_ENABLE)
        std::cout << "TXP:" << chan_txp << " " << pins_txp << std::endl;
        std::cout << "TXN:" << chan_txn << " " << pins_txn << std::endl;
        std::cout << "RXP:" << chan_rxp << " " << pins_rxp << std::endl;
        std::cout << "RXN:" << chan_rxn << " " << pins_rxn << std::endl;
#       endif

        if (first)
        {
            txppins = pins_txp;
            txnpins = pins_txn;
            rxppins = pins_rxp;
            rxnpins = pins_rxn;
            first = false;
        }
        else
        {
            txppins += pins_txp;
            txnpins += pins_txn;
            rxppins += pins_rxp;
            rxnpins += pins_rxn;
        }
    }
}

//****************************************************************
// Check finger board
//****************************************************************
bool SD1DcvUtil::FingerBoardCheck(const utl_IPinML& iPins, string fbName)
{
  bool    ret_val = true;

  if (fbName.size() <= 0) //empty string means skip check, return true since FBCheck was succesfully skipped
    return true;

  PinGroupFilter filterAllPinPerSlot(iPins, 1);         // Select all channels on the slot
  SlotIPinMLMap allPinPerSlotMap(filterAllPinPerSlot.SlotPinMLGroupMap());

  SlotIPinMLMap::iterator slotItr;
  for (slotItr = allPinPerSlotMap.begin(); slotItr!= allPinPerSlotMap.end(); slotItr++ )
  {
    int slot = slotItr->first;
    utl_IPinML iPinsPerSlot = ((*slotItr).second);
    int slot_per_cage = (slot < 32)? slot: slot - 32;
    std::ostringstream sname;
    // std::string sname;
    sname<<"Slot"<<slot_per_cage;
    int modNum = (slot < 32) ? 0 : 1;
    bool isHsi1x = SD1DcvUtil::IsHSI1x(iPinsPerSlot);

    switch (modNum)
    {
      case 0:
        lbMod0 = Phx_digitalUtils::getMainStreet(0);
        curLB = lbMod0;
        break;
      case 1:
        lbMod1 = Phx_digitalUtils::getMainStreet(1);
        curLB = lbMod1;
        break;
    }

    if (curLB != NULL)
    {
      CommonSys::LoadBoard *mainStreet(dynamic_cast<CommonSys::LoadBoard*>(curLB));
      if (!mainStreet)
      {
        GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Mainstreet is not found.","");
        ret_val = false;
        continue;
      }

      if (! DCVAPI::DiagSupportAPI::rightFingerBoard(curLB, slot, fbName))
      {
        GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Improper/No Finger board.","");
        ret_val = false;
        continue;
      }

      int fbRev = DiagSupportLib::getFingerDashNum();

      if (!(isHsi1x || fbRev >= 3) && (fbName.compare(fbStandard) == 0))
      {
        GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Improper Finger board version.","");
        ret_val = false;
        continue;
      }

    }
    else
    {
      GenericDlog::DLogFailMessage(slot, TR_NO_INT, 0,"Cannot find Mainstreet for the slot.","");
      ret_val = false;
      continue;
    }

  }   // for (slotItr ...

  return ret_val;
}   // end of FingerBoardCheck

//****************************************************************
// Setup KF switches on the finger board
//****************************************************************
void SD1DcvUtil::SetupSwitchKF(const utl_IPinML& iPins, int type)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

  PinGroupFilter filterAllPinPerSlot(iPins, 1);         // Select all channels on the slot
  SlotIPinMLMap allPinPerSlotMap(filterAllPinPerSlot.SlotPinMLGroupMap());

  long value = 0x00;
  if      (type == 1) value = 0x24;
  else if (type == 2) value = 0x48;
  else if (type == 3) value = 0x90;

  SlotIPinMLMap::iterator slotItr;
  for (slotItr = allPinPerSlotMap.begin(); slotItr!= allPinPerSlotMap.end(); slotItr++ )
  {
    int slot = slotItr->first;
    int slot_per_cage = (slot < 32)? slot: slot - 32;;
    std::ostringstream sname;
    // std::string sname;
    sname<<"Slot"<<slot_per_cage;
    int modNum = (slot < 32) ? 0 : 1;

    switch (modNum)
    {
      case 0:
        if (lbMod0 == NULL)
        {
          lbMod0 = Phx_digitalUtils::getMainStreet(0);
        }
        curLB = lbMod0;
        break;
      case 1:
        if (lbMod1 == NULL)
        {
          lbMod1 = Phx_digitalUtils::getMainStreet(1);
        }
        curLB = lbMod1;
        break;
    }

    Core::I2C_Bus *fbBus = 0;
    if (curLB != NULL)
    {
      CommonSys::LoadBoard *mainStreet(dynamic_cast<CommonSys::LoadBoard*>(curLB));

      fbBus = mainStreet->getBus().findI2cBus(sname.str().c_str());

      Core::I2C_Gpio gpioA(*fbBus, 48);                  
      Core::I2C_Gpio gpioB(*fbBus, 54);                  
      gpioA.setGpio(hwc, value);
      gpioB.setGpio(hwc, value);

#     if (0)
        printf("KF switch state value=%X (kf1:bit3 kf2:bit4)\n", value);

#     endif
    }   // for (slotItr ...
  }
}   // end of SetupSwitchKF

//******************************************************************
// New handler to read Introspect module setttings from XML file
//******************************************************************
double SD1DcvUtil::convert_pre_post2(int val)
{
    double resolution = 2.0 / 30.0;
    double ret = resolution * val;
    // printf("Pre:Post2:%d:%f\n", val, ret);

    return ret;
}

double SD1DcvUtil::convert_post1(int val)
{
    double resolution = 1.0/31;

    double ret = resolution * val * -1.0;
    // printf("Post1:%d:%f\n", val, ret);

    return ret;
}

void SD1DcvUtil::convert_tx_to_map_index(int chan, int &group, int &index)
{
    int tx0_map0[]  = {1,  2,  3,  6, 7, 8, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31};
    int tx0_map1[]  = {4, 13, 19, 30};
    int tx0_map2[]  = {5, 16, 22, 32};

    for (int grp = 0; grp < 3; grp++)
    {
        int idx_size;
        int *map;

        switch (grp)
        {
            case 0: idx_size = 24;
                    map = tx0_map0;
                    break;
            case 1: idx_size = 4;
                    map = tx0_map1;
                    break;
            case 2: idx_size = 4;
                    map = tx0_map2;
                    break;
        }

        for (int idx = 0; idx < idx_size; idx++)
        {
            if (*map == chan)
            {
                group = grp;
                index = idx;
                return;
            }
            map++;
        }
    }
    // It should not reach here
    group = -1;
    index = -1;
    return;
}

void SD1DcvUtil::convert_rx_to_map_index(int chan, int group, int &index)
{
    int rx0_map0[]  = {1,  2,  3,  6, 7, 8, 9, 10, 11, 12, 14, 15, 17, 18, 20, 21, 23, 24, 25, 26, 27, 28, 29, 31};
    int rx0_map1[]  = {6, 11, 23, 27}; //shared for map1 and map2

    int idx_size(0);
    int *map(0);

    switch (group)
    {
        case 0: idx_size = 24;
                map = rx0_map0;
                break;
        case 1: idx_size = 4;
                map = rx0_map1;
                break;
        case 2: idx_size = 4;
                map = rx0_map1;
                break;
    }

    for (int idx = 0; idx < idx_size; idx++)
    {
        if (*map == chan)
        {
            index = idx;
            return;
        }
        map++;
    }

    // It should not reach here
    index = -1;
    return;
}

string SD1DcvUtil::getFile(string filename)
{
    string  buffer;
    char    c;

    buffer.clear();
    ifstream inf;

    inf.open(filename, ifstream::in);
    if (inf)
    {
        c = inf.get();
        while (inf.good())
        {
           buffer += c;
           c = inf.get();
        }
        inf.close();
    }
    return buffer;
}


int SD1DcvUtil::updateEmphGainEqu(string filename, bool debug, int mode, int pre, int post1, int post2, int dcgain, int equ)
{
    int    start = 0;
    int    pos   = 0;
    string text        = getFile(filename);
    const double dcGainStep = 0.95;
    const double equalizationStep = 0.0650;

    if (text.size() == 0)
    {
        cout << filename << " is not found." << endl;
        return(0);
    }
    
    //****************************************************
    // Check XML file header
    //****************************************************
    start = text.find("<?xml version=\"1.0\"?", start);
    if (start == static_cast<int> (string::npos))
    {
        cout << " Input file is in wrong format" << endl; 
        return 0;
    }
    pos = text.find(">", start);
    if (pos == static_cast<int> (string::npos))
    {
        cout << " Input file is in wrong format" << endl; 
        return 0;
    }

    text.erase(start, pos - start + 1);

    //*********************************************************
    // Remove comments from the file
    //*********************************************************
    start = 0;
    pos   = 0;
    while (1)
    {
        start = text.find("<!--", start);
        if (start == static_cast<int> (string::npos)) break;
        pos = text.find("-->", start);
        if (pos == static_cast<int> (string::npos))
        {
            cout << "Fail to find the tag for end of comment." << endl;
            return(0);
        }
        text.erase(start, pos - start + 3);
    }
    

    //*********************************************************
    // Start parse Bit rate
    //*********************************************************
    start = 0;
    string rate_name[4] = {"400Mbps", "4Gbps", "8Gbps", "12.8Gbps"};
    int rate_start[4], rate_end[4];
    rate_start[0]  = text.find("<Rate400>",    start);  // 400Mbps
    rate_end[0]    = text.find("</Rate400>",   start);
    rate_start[1]  = text.find("<Rate4000>",   start);  // 4Gbps
    rate_end[1]    = text.find("</Rate4000>",  start);
    rate_start[2]  = text.find("<Rate8000>",   start);  // 8Gbps
    rate_end[2]    = text.find("</Rate8000>",  start);
    rate_start[3]  = text.find("<Rate12800>",  start);  // 12.8Gbps
    rate_end[3]    = text.find("</Rate12800>", start);

    bool good = true;
    for (int n = 0; n < 4; n++)
    {
        // printf("CWLEE n=%d start=%d end=%d\n", n, rate_start[n], rate_end[n]);
        if (rate_start[n] == static_cast<int> (string::npos))
        {
            cout << "Fail to find tag for bit rate " <<  rate_name[n] << endl;
            good = false;
        }

        if (rate_end[n] == static_cast<int> (string::npos))
        {
            cout << "Fail to find end tag for bit rate " <<  rate_name[n] << endl;
            good = false;
        }   
    }
    if (!good) return(0);

    for (int n = 0; n < 4; n++)
    {
        start = rate_start[n];

        int m = 0;
        while (start < rate_end[n])
        {
            int data1 = text.find("<Data>", start);
            if ((data1 < rate_start[n]) || (data1 > rate_end[n])) break;
            data1 = text.find(">", data1);
            data1++;
            int data2 = text.find("</Data>", data1);
            int data3 = text.find(">", data2);
            int len   = data2 - data1;
            string str = text.substr(data1, len);
            int  chan, a, b, c, d, e;
            sscanf(str.c_str(), "%d, %d, %d, %d, %d, %d", &chan, &a, &b, &c, &d, &e);

            if (mode != 0) {
                if (mode & 0x1) { //rx overwrites file
                    d = dcgain;
                    e = equ;
                }
                if (mode & 0x10) { //tx overwrite file
                    a = pre;
                    b = post1;
                    c = post2;
                }
                if (mode & 0x2) { //rx offset from file
                    d += dcgain;
                    e += equ;
                }
                if (mode & 0x20) { //tx offset from file
                    a += pre;
                    b += post1;
                    c += post2;
                }
            }

            double valPreEmphasis = convert_pre_post2(a);
            double valPost1Emphasis = convert_post1(b);
            double valPost2Emphasis = convert_pre_post2(c);
            double valDcGain = (double)(d*dcGainStep + 1);
            double valEqualization = equalizationStep * e;

            if (debug) {
                printf("%s: file value n=%d ch=%d preEmph=%d, post1Emph=%d, post2Emph=%d, dcgain=%d, equalz=%d\n", rate_name[n].c_str(), n, chan, a, b, c, d, e);
                printf("%s: driver value n=%d ch=%d preEmph=%f, post1Emph=%f, post2Emph=%f, dcgain=%f, equalz=%f\n", rate_name[n].c_str(), n, chan, valPreEmphasis, valPost1Emphasis, valPost2Emphasis, valDcGain, valEqualization);
            }
            

            int group = -1;
            int index = -1;
            convert_tx_to_map_index(chan, group, index);
            // printf("CWLEE ch=%d grp=%d idx=%d\n", chan, group, index);
            switch (group)
            {
                case 0:
                    emphasis_pre_r0[n][index]       = valPreEmphasis;
                    emphasis_post1_r0[n][index]     = valPost1Emphasis;
                    emphasis_post2_r0[n][index]     = valPost2Emphasis;
                    emphasis_pre_data_r0[n][index]  = a;
                    emphasis_post1_data_r0[n][index]= b;
                    emphasis_post2_data_r0[n][index]= c;
                    gain_r0[n][index]               = valDcGain;
                    equal_r0[n][index]              = valEqualization;
                    break;
                case 1:
                    emphasis_pre_r1[n][index]       = valPreEmphasis;
                    emphasis_post1_r1[n][index]     = valPost1Emphasis;
                    emphasis_post2_r1[n][index]     = valPost2Emphasis;
                    emphasis_pre_data_r1[n][index]  = a;
                    emphasis_post1_data_r1[n][index]= b;
                    emphasis_post2_data_r1[n][index]= c;
                    gain_r1[n][index]               = valDcGain;
                    equal_r1[n][index]              = valEqualization;
                    break;
                case 2:
                    emphasis_pre_r2[n][index]       = valPreEmphasis;
                    emphasis_post1_r2[n][index]     = valPost1Emphasis;
                    emphasis_post2_r2[n][index]     = valPost2Emphasis;
                    emphasis_pre_data_r2[n][index]  = a;
                    emphasis_post1_data_r2[n][index]= b;
                    emphasis_post2_data_r2[n][index]= c;
                    gain_r2[n][index]               = valDcGain;
                    equal_r2[n][index]              = valEqualization;
                    break;
            }

            start = data3 + 1;
            m++;
        }
    }
    return(1);
}

void SD1DcvUtil::setupLaneCompensation(PinML txppins, PinML rxppins,
                                int relay_state, int freq_select, int freq_use, double vswing, bool debug)
{
    int emp_count = 0;
    int group = -1;
    // TX positive
    for (PinMLIter pinMlItr = txppins.Begin(); !pinMlItr.End(); ++pinMlItr)
    {
        PinML pin = *pinMlItr;
        double adj_vswing(0.0);

        utl_IPinML iPin = UTL_GetInternalPinML(pin);
        Core::Resource rsrcPin(iPin.GetFilteredTesterBusResource());
        int chan = rsrcPin.getInstrRelativeId()%32 + 1;
        convert_tx_to_map_index(chan,group,emp_count);

        switch (group)
        {
            case 0:
                SERDES.SetEmphasis(pin, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   emphasis_pre_r0[freq_use][emp_count]);
                SERDES.SetEmphasis(pin, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), emphasis_post1_r0[freq_use][emp_count]);
                SERDES.SetEmphasis(pin, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), emphasis_post2_r0[freq_use][emp_count]);

                adj_vswing = vswing - (emphasis_pre_data_r0[freq_use][emp_count] * 0.02) + (emphasis_post1_data_r0[freq_use][emp_count] * 0.02) -
                                    (emphasis_post2_data_r0[freq_use][emp_count] * 0.02);

                break;
            case 1:
                SERDES.SetEmphasis(pin, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   emphasis_pre_r1[freq_use][emp_count]);
                SERDES.SetEmphasis(pin, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), emphasis_post1_r1[freq_use][emp_count]);
                SERDES.SetEmphasis(pin, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), emphasis_post2_r1[freq_use][emp_count]);

                adj_vswing = vswing - (emphasis_pre_data_r1[freq_use][emp_count] * 0.02) + (emphasis_post1_data_r1[freq_use][emp_count] * 0.02) -
                                    (emphasis_post2_data_r1[freq_use][emp_count] * 0.02);

                break;
            case 2:
                SERDES.SetEmphasis(pin, SerdesEmphasisControlM(SERDES_EMPHASIS_PRE_TAP),   emphasis_pre_r2[freq_use][emp_count]);
                SERDES.SetEmphasis(pin, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP1), emphasis_post1_r2[freq_use][emp_count]);
                SERDES.SetEmphasis(pin, SerdesEmphasisControlM(SERDES_EMPHASIS_POST_TAP2), emphasis_post2_r2[freq_use][emp_count]);
               
                adj_vswing = vswing - (emphasis_pre_data_r2[freq_use][emp_count] * 0.02) + (emphasis_post1_data_r2[freq_use][emp_count] * 0.02) -
                                    (emphasis_post2_data_r2[freq_use][emp_count] * 0.02);

                break;
        }
        if (adj_vswing > 1.0)
        {
            adj_vswing = 1.0;
        }

        SERDES.SetVswing(pin, adj_vswing);

        if(debug){
            FloatM1D preEmphM1D = SERDES.GetEmphasis(pin, (SERDES_EMPHASIS_PRE_TAP));
            FloatM1D post1EmphM1D = SERDES.GetEmphasis(pin, (SERDES_EMPHASIS_POST_TAP1));
            FloatM1D post2EmphM1D = SERDES.GetEmphasis(pin, (SERDES_EMPHASIS_POST_TAP2));
            FloatM1D swingM1D = SERDES.GetVswing(pin);

            std::cout << " pin: " << pin
                    << " group = " << group 
                    << " preEmph = " << preEmphM1D 
                    << " post1Emph = " << post1EmphM1D 
                    << " post2Emph = " << post2EmphM1D 
                    << " swing = " << swingM1D 
                    << std::endl; 
        }
    }

    // Setup the compensation of the receiving lane
    emp_count = 0;
    // RX positive
    for (PinMLIter pinMlItr = rxppins.Begin(); !pinMlItr.End(); ++pinMlItr)
    {
        PinML pin = *pinMlItr;

        utl_IPinML iPin = UTL_GetInternalPinML(pin);
        Core::Resource rsrcPin(iPin.GetFilteredTesterBusResource());
        int chan = rsrcPin.getInstrRelativeId()%32 + 1;
        convert_rx_to_map_index(chan,relay_state,emp_count);

        switch (relay_state)
        {
            case 0:
                SERDES.SetEqualization(pin, equal_r0[freq_use][emp_count], gain_r0[freq_use][emp_count]);   // Equalization & gain
                break;
            case 1:
                SERDES.SetEqualization(pin, equal_r1[freq_use][emp_count], gain_r1[freq_use][emp_count]);   // Equalization & gain
                break;
            case 2:
                SERDES.SetEqualization(pin, equal_r2[freq_use][emp_count], gain_r2[freq_use][emp_count]);   // Equalization & gain
                break;
        }

        if(debug){

            FloatM1D dcGainM1D(1,0.0);
            FloatM1D equalizationM1D = SERDES.GetEqualization(pin, dcGainM1D);
    
            std::cout << " pin: " << pin
                    << " relay state = " << relay_state 
                    << " equ = " << equalizationM1D 
                    << " dcgain = " << dcGainM1D 
                    << std::endl; 
        }
    }
}





void SD1DcvUtil::setSV3DCalModeState(const utl_IPinML& iPins, int caltype, int value){

    int stateReg = 0;

    const double SV3D_SWING_STATE = 0x956;
    const double SV3D_VOD_STATE = 0x958;

    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());
    const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());

    switch(caltype){
        case SV3D_SWING:
            stateReg = SV3D_SWING_STATE;
            break;
        case SV3D_VOD:
            stateReg = SV3D_VOD_STATE;
            break;
        default:
            return;
    }

    for (Core::SegmentRsrcIter segItr(lanes); !segItr.atEnd(); ++segItr){
        //int chan = ((*rItr).getInstrRelativeId()%128+1);
        //int const slot(segItr.getSlotId());
        // Push resource into the hardware context for access.Node
        //Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
        reg.setResource(*segItr);
        reg.write(stateReg, value);
    } //for (SegmentRsrcIter

    return;
}



void SD1DcvUtil::writeSwingDefaultCaltoHwTempRegs(const utl_IPinML& iPins, bool isRead)
{
    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());
    const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
    double const HELIOS_SWING_OFFSET_LSB(1.0e-6);
    double const HELIOS_SWING_SLOPE_LSB(1/pow(2.0, 28));
    int cmOffOffsetDefault = 0.0 / HELIOS_SWING_OFFSET_LSB;
    int cmOffGainDefault = 1.0 / HELIOS_SWING_SLOPE_LSB;
    int cmOnOffsetDefault = 0.0 / HELIOS_SWING_OFFSET_LSB;
    int cmOnGainDefault = 2.0 / HELIOS_SWING_SLOPE_LSB;

    for (Core::SegmentRsrcIter segItr(lanes); !segItr.atEnd(); ++segItr) {
        int slot = segItr->getSlotId();


        for (Core::RsrcItemIter itr(*segItr); !itr.atEnd(); ++itr) {
            int chan = (*itr).getInstrRelativeId()%128;
            reg.setResource(*itr);

            int swingOffset = cmOffOffsetDefault;;
            int swingSlope = cmOffGainDefault;
            int swingCmOnOffset = cmOnOffsetDefault;
            int swingCmOnSlope = cmOnGainDefault;


            if (!isRead) {
                reg.write(0x514,swingOffset);
                reg.write(0x516,swingSlope);
                reg.write(0x518,swingCmOnOffset);
                reg.write(0x51A,swingCmOnSlope);
            } else {

                int value1 = reg.read(0x514);
                int value2 = reg.read(0x516);
                int value3 = reg.read(0x518);
                int value4 = reg.read(0x51A);
                int value5 = reg.read(0x956);

                std::cout << "Slot: " << slot << " chan: " << chan+1 << " Bus: " << itr.getRegisterBus().getName() << std::endl;
                std::cout << " reg 0x514 : " << value1 << std::endl;
                std::cout << " reg 0x516 : " << value2 << std::endl;
                std::cout << " reg 0x518 : " << value3 << std::endl;
                std::cout << " reg 0x51A : " << value4 << std::endl;
                std::cout << " reg 0x956 : " << value5 << std::endl;
            }
        }
    }
}




void SD1DcvUtil::writeVodDefaultCaltoHwTempRegs(const utl_IPinML& iPins, bool isRead)
{
    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
    Core::Register &reg(hwc.getRegister());
    const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
    double const HELIOS_VOD_SLOPE_LSB(1/pow(2.0, 28));
    double const HELIOS_VOD_4th5th_LSB(1/pow(2.0, 44));
    double const HELIOS_VOD_OFFSET_LSB(1.0e-6);
    double const HELIOS_VOD_SQUARE_LSB((HELIOS_VOD_SLOPE_LSB/1.0e-3));
    double const HELIOS_VOD_CUBIC_LSB((HELIOS_VOD_SLOPE_LSB/HELIOS_VOD_OFFSET_LSB));
    double const HELIOS_VOD_QUAD_LSB((HELIOS_VOD_4th5th_LSB/(HELIOS_VOD_OFFSET_LSB*1.0e-3)));
    double const HELIOS_VOD_QUINT_LSB((HELIOS_VOD_4th5th_LSB/(HELIOS_VOD_OFFSET_LSB*HELIOS_VOD_OFFSET_LSB)));

    int vodOffset = (0.0 / HELIOS_VOD_OFFSET_LSB);
    int vodGain = (1.0 / HELIOS_VOD_SLOPE_LSB);
    int vodSquare = (0.0 / HELIOS_VOD_SQUARE_LSB);
    int vodCubic = (0.0 / HELIOS_VOD_CUBIC_LSB);
    int vodQuad = (0.0 / HELIOS_VOD_QUAD_LSB);
    int vodQuint = (0.0 / HELIOS_VOD_QUINT_LSB);


    for (Core::SegmentRsrcIter segItr(lanes); !segItr.atEnd(); ++segItr) {
        int slot = segItr->getSlotId();

        //reg.setResource(*segItr);
        ///std::cout << " Bus: " << reg.getRegisterBusName() << " getRsrcCode() " << std::hex << reg.getRsrcCode() << std::dec << std::endl;

        for (Core::RsrcItemIter itr(*segItr); !itr.atEnd(); ++itr) {
            int chan = (*itr).getInstrRelativeId()%128;
            reg.setResource(*itr);


            if (!isRead) {
                reg.write(0x414, vodOffset);
                reg.write(0x416, vodGain);
                reg.write(0x418, vodSquare);
                reg.write(0x41A, vodCubic);
                reg.write(0x41C, vodQuad);
                reg.write(0x41E, vodQuint);
            } else {

                int value1 = reg.read(0x414);
                int value2 = reg.read(0x416);
                int value3 = reg.read(0x418);
                int value4 = reg.read(0x41A);
                int value5 = reg.read(0x41C);
                int value6 = reg.read(0x41E);
                int value7 = reg.read(0x958);

                std::cout << "Slot: " << slot << " chan: " << chan+1 << " Bus: " << itr.getRegisterBus().getName() << std::endl;
                std::cout << " reg 0x414 : " << value1 << std::endl;
                std::cout << " reg 0x416 : " << value2 << std::endl;
                std::cout << " reg 0x418 : " << value3 << std::endl;
                std::cout << " reg 0x41A : " << value4 << std::endl;
                std::cout << " reg 0x41C : " << value5 << std::endl;
                std::cout << " reg 0x41E : " << value6 << std::endl;
                std::cout << " reg 0x958 : " << value7 << std::endl;

            }
        }
    }
}







void SD1DcvUtil::connectMechaRly( utl_IPinML const & iPins, int mechaRly, HSI2xSwitchState state)
{
  using namespace LTXC::PHX_HSI2x::SEG1::HS2;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();

  int chSwState(0);
  double delayTime(0.0);

  //Check which relay should change
  if (state == CONNECT){
    chSwState =
      ((mechaRly & DBG_DUT_CONNECT_AC_CTRL) ? DBG_DUT_CONNECT_AC_CTRL | DBG_DUT_CONNECT_AC_CTRL_WE : 0 )                          |
      ((mechaRly & DBG_DUT_CONNECT_DC_CTRL) ? DBG_DUT_CONNECT_DC_CTRL | DBG_DUT_CONNECT_DC_CTRL_WE : 0 )                          |
      ((mechaRly & DBG_DUT_CONNECT_CM_DRV_CTRL) ? DBG_DUT_CONNECT_CM_DRV_CTRL | DBG_DUT_CONNECT_CM_DRV_CTRL_WE : 0 )              |
      ((mechaRly & DBG_DUT_CONNECT_CM_DUT_CTRL) ? DBG_DUT_CONNECT_CM_DUT_CTRL | DBG_DUT_CONNECT_CM_DUT_CTRL_WE : 0 )              |
      ((mechaRly & DBG_DUT_CONNECT_PMU_CTRL) ? DBG_DUT_CONNECT_PMU_CTRL | DBG_DUT_CONNECT_PMU_CTRL_WE : 0 )                       |
      ((mechaRly & DBG_DUT_CONNECT_SP_DRV_RCV_CTRL) ? DBG_DUT_CONNECT_SP_DRV_RCV_CTRL | DBG_DUT_CONNECT_SP_DRV_RCV_CTRL_WE : 0 )  |
      ((mechaRly & DBG_DUT_CONNECT_DUT_SAFE) ? DBG_DUT_CONNECT_DUT_SAFE | DBG_DUT_CONNECT_DUT_SAFE_WE : 0 );
        
    delayTime = MEM_SWITCH_CLOSE_DELAY;
  } else if (state == DISCONNECT) {
    chSwState =
      ((mechaRly & DBG_DUT_CONNECT_AC_CTRL) ? DBG_DUT_CONNECT_AC_CTRL_WE : 0 )                    |
      ((mechaRly & DBG_DUT_CONNECT_DC_CTRL) ? DBG_DUT_CONNECT_DC_CTRL_WE : 0 )                    |
      ((mechaRly & DBG_DUT_CONNECT_CM_DRV_CTRL) ? DBG_DUT_CONNECT_CM_DRV_CTRL_WE : 0 )            |
      ((mechaRly & DBG_DUT_CONNECT_CM_DUT_CTRL) ? DBG_DUT_CONNECT_CM_DUT_CTRL_WE : 0 )            |
      ((mechaRly & DBG_DUT_CONNECT_PMU_CTRL) ? DBG_DUT_CONNECT_PMU_CTRL_WE : 0 )                  |
      ((mechaRly & DBG_DUT_CONNECT_SP_DRV_RCV_CTRL) ? DBG_DUT_CONNECT_SP_DRV_RCV_CTRL_WE : 0 )    |
      ((mechaRly & DBG_DUT_CONNECT_DUT_SAFE) ? DBG_DUT_CONNECT_DUT_SAFE_WE : 0 );
        
    delayTime = MEM_SWITCH_OPEN_DELAY;
  }

  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr){
//    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
//      int chan = ((*rItr).getInstrRelativeId()+1);
//      int const slot(segItr.getSlotId());
      // Push resource into the hardware context for access.Node
      Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
      reg.setResource(hwc.getResource());
      reg.write(DBG_DUT_CONNECT, chSwState);
//    } // for rItr
  } //for (SegmentRsrcIter
  int  delayTimeInUSec(delayTime * 1000000);
  hwc.usDelay().wait(reg.getTag(delayTimeInUSec).get()); 
}

void SD1DcvUtil::safeDisconnect(const utl_IPinML& iPins)
{
  PinML pinsML = UTL_GetPinMLFromPgid(iPins.GetPgid());

  SERDES.Initialize(pinsML);//set to a known initial state
  SERDES.SetDriveMode(pinsML, SERDES_DRV_MODE_HIGH);//drive p high and n low all the time   
  SERDES.SetVswing(pinsML, 20.0e-3);   // VSwing  = 20mV (lowest setting). All pins to low voltage to reduce noise
  SERDES.SetVcom(pinsML, 0.675);

  connectMechaRly(iPins, DUT_ALL, DISCONNECT);

  VI.Disconnect (pinsML);

}

//****************************************************
// This routine can be used under per slot only
//****************************************************
bool  SD1DcvUtil::IsHSI1x(const utl_IPinML & iPins)
{
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::Resource allHsi1xRsrc(Helios::UTL_INSTR_NAME_HSI1x);
  allHsi1xRsrc &= rsrc;
  if (allHsi1xRsrc.any())
  {
      return  true;
  }
  return false;
}


void SD1DcvUtil::getPinMLFromIPinMLForHsix(
  const utl_IPinML & iPins,
  PinML & hsi1xPins,
  PinML & hsi2xPins)
{
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  Core::Resource allHsi1xRsrc(Helios::UTL_INSTR_NAME_HSI1x);
  allHsi1xRsrc &= rsrc;
  if (allHsi1xRsrc.any()) {
    for (Core::SlotRsrcIter slotItr(allHsi1xRsrc); !slotItr.atEnd(); ++slotItr) {
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
        utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
        int pgid = pinRec.GetPgid();
        hsi1xPins += UTL_GetPinMLFromPgid(pgid);
      }
    }
  }
  Core::Resource allHsi2xRsrc(Helios::UTL_INSTR_NAME_HSI2x);
  allHsi2xRsrc &= rsrc;
  if (allHsi2xRsrc.any()) {
    for (Core::SlotRsrcIter slotItr(allHsi2xRsrc); !slotItr.atEnd(); ++slotItr) {
      for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
        utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
        int pgid = pinRec.GetPgid();
        hsi2xPins += UTL_GetPinMLFromPgid(pgid);
      }
    }
  }
}

bool SD1DcvUtil::datalogMeasurements(
  utl_IPinML const & iPins,
  int testID,
  FloatM1D &measM1D,
  double expected,
  double loLimit,
  double hiLimit,
  DCV::DLOG_UNIT_ENUM BASE_UNIT,
  const std::stringstream &dlogMsg,
  bool simulation)
{
  int pinIdx(0);
  bool status(true);
  Core::Resource pinRsrc;

  for (utl_IPinMLIter pinIter(iPins.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {

    pinRsrc = pinIter->GetTesterBusResourceItem();
    int chan = pinRsrc.getInstrRelativeId();
    int slot = pinRsrc.getSlotId();
    double meas(measM1D[SITE_1][pinIdx]);  
    if(simulation)
      meas = expected;

    status &= GenericDlog::DLog(
      /* testID   */ testID,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ meas,
      /* expected */ expected,
      /* loLim    */ loLimit,
      /* hiLim    */ hiLimit,
      /* scaling  */ DCV::DLOG_SCALE_AUTO,
      /* units    */ BASE_UNIT,
      /* comment  */ dlogMsg.str().c_str());
  }

  return status; 
}

bool SD1DcvUtil::datalogMeasurements(utl_IPinML const & iPins,
  int testID,
  FloatS1D &measS1D,
  double expected,
  double loLimit,
  double hiLimit,
  DCV::DLOG_UNIT_ENUM BASE_UNIT,
  const std::stringstream &dlogMsg,
  bool simulation)
{
  int pinIdx(0);
  bool status(true);

  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());

  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr){
    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr, ++pinIdx) {
      int chan = (*rItr).getInstrRelativeId();
      int slot = rItr.getSlotId();
      double meas(measS1D[pinIdx]);  
      if(simulation)
        meas = expected;

      status &= GenericDlog::DLog(
        /* testID   */ testID,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ meas,
        /* expected */ expected,
        /* loLim    */ loLimit,
        /* hiLim    */ hiLimit,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ BASE_UNIT,
        /* comment  */ dlogMsg.str().c_str());
    } // for rItr
  } //for segItr
  return status; 
}

void SD1DcvUtil::connectSwitchtoCalbus(utl_IPinML const & iPins, const int switchRly, int type, HSI2xSwitchState state)
{
  using namespace LTXC::PHX_HSI2x::SEG1::HS2;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();

  int switchState(0);
  double delayTime(0.0);
  const unsigned seg1(1);
    
  //Check which relay should change
  if (state == CONNECT){

    switchState =
      (((switchRly & EF1) && (type & FORCE)) ? CAL_RLY_CAL_0_EF1_F | CAL_RLY_CAL_0_EF1_F_WE : 0 )                  |
      (((switchRly & EF2) && (type & FORCE)) ? CAL_RLY_CAL_0_EF2_F | CAL_RLY_CAL_0_EF2_F_WE : 0 )                  |
      (((switchRly & EF3) && (type & FORCE)) ? CAL_RLY_CAL_0_EF3_F | CAL_RLY_CAL_0_EF3_F_WE : 0 )                  |
      (((switchRly & EF4) && (type & FORCE)) ? CAL_RLY_CAL_0_EF4_F | CAL_RLY_CAL_0_EF4_F_WE : 0 )                  |
      (((switchRly & EF5) && (type & FORCE)) ? CAL_RLY_CAL_0_EF5_F | CAL_RLY_CAL_0_EF5_F_WE : 0 )                  |
      (((switchRly & EF6) && (type & FORCE)) ? CAL_RLY_CAL_0_EF6_F | CAL_RLY_CAL_0_EF6_F_WE : 0 )                  |
      (((switchRly & EF7) && (type & FORCE)) ? CAL_RLY_CAL_0_EF7_F | CAL_RLY_CAL_0_EF7_F_WE : 0 )                  |
      (((switchRly & EF8) && (type & FORCE)) ? CAL_RLY_CAL_0_EF8_F | CAL_RLY_CAL_0_EF8_F_WE : 0 )                  |
      (((switchRly & EF9) && (type & FORCE)) ? CAL_RLY_CAL_0_EF9_F | CAL_RLY_CAL_0_EF9_F_WE : 0 )                  |
      (((switchRly & EF10) && (type & FORCE)) ? CAL_RLY_CAL_0_EF10_F | CAL_RLY_CAL_0_EF10_F_WE : 0 )               |
      (((switchRly & SPARE1) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_0_SPARE1 | CAL_RLY_CAL_0_SPARE1_WE : 0 )        |
      (((switchRly & SPARE2) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_0_SPARE2 | CAL_RLY_CAL_0_SPARE2_WE : 0 )        |
      (((switchRly & R24P9) && (type & FORCE)) ? CAL_RLY_CAL_0_R24P9_F | CAL_RLY_CAL_0_R24P9_F_WE : 0 )            |
      (((switchRly & R100) && (type & FORCE)) ? CAL_RLY_CAL_0_R100_F | CAL_RLY_CAL_0_R100_F_WE : 0 )               |
      (((switchRly & R499) && (type & FORCE)) ? CAL_RLY_CAL_0_R499_F | CAL_RLY_CAL_0_R499_F_WE : 0 )               |
      (((switchRly & R2K37) && (type & FORCE)) ? CAL_RLY_CAL_0_R2K37_F | CAL_RLY_CAL_0_R2K37_F_WE : 0 )            ;
        
    delayTime = MEM_SWITCH_CLOSE_DELAY;
  } else if (state == DISCONNECT) {

    switchState =
      (((switchRly & EF1) && (type & FORCE)) ? CAL_RLY_CAL_0_EF1_F_WE : 0 )                  |
      (((switchRly & EF2) && (type & FORCE)) ? CAL_RLY_CAL_0_EF2_F_WE : 0 )                  |
      (((switchRly & EF3) && (type & FORCE)) ? CAL_RLY_CAL_0_EF3_F_WE : 0 )                  |
      (((switchRly & EF4) && (type & FORCE)) ? CAL_RLY_CAL_0_EF4_F_WE : 0 )                  |
      (((switchRly & EF5) && (type & FORCE)) ? CAL_RLY_CAL_0_EF5_F_WE : 0 )                  |
      (((switchRly & EF6) && (type & FORCE)) ? CAL_RLY_CAL_0_EF6_F_WE : 0 )                  |
      (((switchRly & EF7) && (type & FORCE)) ? CAL_RLY_CAL_0_EF7_F_WE : 0 )                  |
      (((switchRly & EF8) && (type & FORCE)) ? CAL_RLY_CAL_0_EF8_F_WE : 0 )                  |
      (((switchRly & EF9) && (type & FORCE)) ? CAL_RLY_CAL_0_EF9_F_WE : 0 )                  |
      (((switchRly & EF10) && (type & FORCE)) ? CAL_RLY_CAL_0_EF10_F_WE : 0 )                |
      (((switchRly & SPARE1) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_0_SPARE1_WE : 0 )         |
      (((switchRly & SPARE2) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_0_SPARE2_WE : 0 )         |
      (((switchRly & R24P9) && (type & FORCE)) ? CAL_RLY_CAL_0_R24P9_F_WE : 0 )              |
      (((switchRly & R100) && (type & FORCE)) ? CAL_RLY_CAL_0_R100_F_WE : 0 )                |
      (((switchRly & R499) && (type & FORCE)) ? CAL_RLY_CAL_0_R499_F_WE : 0 )                |
      (((switchRly & R2K37) && (type & FORCE)) ? CAL_RLY_CAL_0_R2K37_F_WE : 0 )              ;
        
    delayTime = MEM_SWITCH_OPEN_DELAY;
  }

  //skip write to register if no switch for this register is detected
  if(switchState != 0){

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the PPMU cal bus switches, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      // Push resource into the hardware context for access.
      Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      int slot = (*sItr).getSlotId();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      if (! instr) {
        std::stringstream detail;
        detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
        COSMOS_THROW(Cosmos::RuntimeError,
          "Core::Instrument object not found", detail.str());
      }  // if instr

      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
      reg.setRegisterBus( regBus  );
      reg.write(CAL_RLY_CAL_0, switchState);//set data
      reg.write(CAL_RLY_CTL, CAL_RLY_CTL_CAL_0_UPD_INV);//update switch state
      int  delayTimeInUSec(delayTime * 1000000);
      hwc.usDelay().wait(reg.getTag(delayTimeInUSec).get());
      /////////////waitForHwBusy(hwc, "CAL_0_SPI", 1e-6); //1us timeout
    } // for sItr  
  }
  
  switchState = 0;
  
  //Check which relay should change
  if (state == CONNECT){
    switchState =
      (((switchRly & EF1) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF1_S | CAL_RLY_CAL_1A_EF1_S_WE : 0 )                               |
      (((switchRly & EF2) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF2_S | CAL_RLY_CAL_1A_EF2_S_WE : 0 )                               |
      (((switchRly & EF3) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF3_S | CAL_RLY_CAL_1A_EF3_S_WE : 0 )                               |
      (((switchRly & EF4) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF4_S | CAL_RLY_CAL_1A_EF4_S_WE : 0 )                               |
      (((switchRly & EF5) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF5_S | CAL_RLY_CAL_1A_EF5_S_WE : 0 )                               |
      (((switchRly & EF6) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF6_S | CAL_RLY_CAL_1A_EF6_S_WE : 0 )                               |
      (((switchRly & EF7) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF7_S | CAL_RLY_CAL_1A_EF7_S_WE : 0 )                               |
      (((switchRly & EF8) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF8_S | CAL_RLY_CAL_1A_EF8_S_WE : 0 )                               |
      (((switchRly & EF9) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF9_S | CAL_RLY_CAL_1A_EF9_S_WE : 0 )                               |
      (((switchRly & EF10) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF10_S | CAL_RLY_CAL_1A_EF10_S_WE : 0 )                            |
      (((switchRly & N2V25_RAW) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_N2V25_RAW | CAL_RLY_CAL_1A_N2V25_RAW_WE : 0 )            |
      (((switchRly & BDGS) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_BDGS | CAL_RLY_CAL_1A_BDGS_WE : 0 )                           |
      (((switchRly & CAL_DAC_MUX) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_CAL_DAC_MUX | CAL_RLY_CAL_1A_CAL_DAC_MUX_WE : 0 )      |
      (((switchRly & V4V75_TEMP) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_V4V75_TEMP | CAL_RLY_CAL_1A_V4V75_TEMP_WE : 0 )         |
      (((switchRly & NEG2V25_TEMP) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_NEG2V25_TEMP | CAL_RLY_CAL_1A_NEG2V25_TEMP_WE : 0 )   |
      (((switchRly & MONITOR_TO_HF) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_MONITOR_TO_HF | CAL_RLY_CAL_1A_MONITOR_TO_HF_WE : 0 );
        
    delayTime = MEM_SWITCH_CLOSE_DELAY;
  } else if (state == DISCONNECT) {
    switchState =
      (((switchRly & EF1) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF1_S_WE : 0 )                       |
      (((switchRly & EF2) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF2_S_WE : 0 )                       |
      (((switchRly & EF3) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF3_S_WE : 0 )                       |
      (((switchRly & EF4) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF4_S_WE : 0 )                       |
      (((switchRly & EF5) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF5_S_WE : 0 )                       |
      (((switchRly & EF6) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF6_S_WE : 0 )                       |
      (((switchRly & EF7) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF7_S_WE : 0 )                       |
      (((switchRly & EF8) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF8_S_WE : 0 )                       |
      (((switchRly & EF9) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF9_S_WE : 0 )                       |
      (((switchRly & EF10) && (type & SENSE)) ? CAL_RLY_CAL_1A_EF10_S_WE : 0 )                     |
      (((switchRly & N2V25_RAW) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_N2V25_RAW_WE : 0 )        |
      (((switchRly & BDGS) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_BDGS_WE : 0 )                  |
      (((switchRly & CAL_DAC_MUX) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_CAL_DAC_MUX_WE : 0 )    |
      (((switchRly & V4V75_TEMP) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_V4V75_TEMP_WE : 0 )      |
      (((switchRly & NEG2V25_TEMP) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_NEG2V25_TEMP_WE : 0 )  |
      (((switchRly & MONITOR_TO_HF) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1A_MONITOR_TO_HF_WE : 0 );
        
    delayTime = MEM_SWITCH_OPEN_DELAY;
  }

  //skip write to register if no switch for this register is detected
  if(switchState != 0){
    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the PPMU cal bus switches, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      // Push resource into the hardware context for access.
      Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      int slot = (*sItr).getSlotId();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      if (! instr) {
        std::stringstream detail;
        detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
        COSMOS_THROW(Cosmos::RuntimeError,
          "Core::Instrument object not found", detail.str());
      }  // if instr

      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
      reg.setRegisterBus( regBus  );
      reg.write(CAL_RLY_CAL_1A, switchState);//set data
      reg.write(CAL_RLY_CTL, CAL_RLY_CTL_CAL_1_UPD_INV);//update switch state
      int  delayTimeInUSec(delayTime * 1000000);
      hwc.usDelay().wait(reg.getTag(delayTimeInUSec).get()); 
      //////////waitForHwBusy(hwc, "CAL_1_SPI", 1e-6); //1us timeout
    } // for sItr    
  }
  
  switchState = 0;
  
  //Check which relay should change
  if (state == CONNECT){
    switchState =
      (((switchRly & VLOW_2V375) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1B_VLOW_2V375 | CAL_RLY_CAL_1B_VLOW_2V375_WE : 0 )          |
      (((switchRly & VLOW_GND) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1B_VLOW_GND | CAL_RLY_CAL_1B_VLOW_GND_WE : 0 )                |
      (((switchRly & VLOW_NEG1V125) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1B_VLOW_NEG1V125 | CAL_RLY_CAL_1B_VLOW_NEG1V125_WE : 0 ) |
      (((switchRly & GSEN_0V1) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1B_GSEN_0V1 | CAL_RLY_CAL_1B_GSEN_0V1_WE : 0 )                |
      (((switchRly & R10K2) && (type & FORCE)) ? CAL_RLY_CAL_1B_R10K2_F | CAL_RLY_CAL_1B_R10K2_F_WE : 0 )                          |
      (((switchRly & R47K5) && (type & FORCE)) ? CAL_RLY_CAL_1B_R47K5_F | CAL_RLY_CAL_1B_R47K5_F_WE : 0 )                          |
      (((switchRly & R200K) && (type & FORCE)) ? CAL_RLY_CAL_1B_R200K_F | CAL_RLY_CAL_1B_R200K_F_WE : 0 )                          |
      (((switchRly & R953K) && (type & FORCE)) ? CAL_RLY_CAL_1B_R953K_F | CAL_RLY_CAL_1B_R953K_F_WE : 0 )                          |
      (((switchRly & R24P9) && (type & SENSE)) ? CAL_RLY_CAL_1B_R24P9_S | CAL_RLY_CAL_1B_R24P9_S_WE : 0 )                          |
      (((switchRly & R100)  && (type & SENSE)) ? CAL_RLY_CAL_1B_R100_S  | CAL_RLY_CAL_1B_R100_S_WE  : 0 )                          |
      (((switchRly & R499)  && (type & SENSE)) ? CAL_RLY_CAL_1B_R499_S  | CAL_RLY_CAL_1B_R499_S_WE  : 0 )                          |
      (((switchRly & R2K37) && (type & SENSE)) ? CAL_RLY_CAL_1B_R2K37_S | CAL_RLY_CAL_1B_R2K37_S_WE : 0 )                          |
      (((switchRly & R10K2) && (type & SENSE)) ? CAL_RLY_CAL_1B_R10K2_S | CAL_RLY_CAL_1B_R10K2_S_WE : 0 )                          |
      (((switchRly & R47K5) && (type & SENSE)) ? CAL_RLY_CAL_1B_R47K5_S | CAL_RLY_CAL_1B_R47K5_S_WE : 0 )                          |
      (((switchRly & R200K) && (type & SENSE)) ? CAL_RLY_CAL_1B_R200K_S | CAL_RLY_CAL_1B_R200K_S_WE : 0 )                          |
      (((switchRly & R953K) && (type & SENSE)) ? CAL_RLY_CAL_1B_R953K_S | CAL_RLY_CAL_1B_R953K_S_WE : 0 )                          ;
        
    delayTime = MEM_SWITCH_CLOSE_DELAY;
  } else if (state == DISCONNECT) {
    switchState =
      (((switchRly & VLOW_2V375) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1B_VLOW_2V375_WE : 0 )       |
      (((switchRly & VLOW_GND) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1B_VLOW_GND_WE : 0 )           |
      (((switchRly & VLOW_NEG1V125) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1B_VLOW_NEG1V125_WE : 0 ) |
      (((switchRly & GSEN_0V1) && (type & OTHER_TYPE)) ? CAL_RLY_CAL_1B_GSEN_0V1_WE : 0 )           |
      (((switchRly & R10K2) && (type & FORCE)) ? CAL_RLY_CAL_1B_R10K2_F_WE : 0 )                    |
      (((switchRly & R47K5) && (type & FORCE)) ? CAL_RLY_CAL_1B_R47K5_F_WE : 0 )                    |
      (((switchRly & R200K) && (type & FORCE)) ? CAL_RLY_CAL_1B_R200K_F_WE : 0 )                    |
      (((switchRly & R953K) && (type & FORCE)) ? CAL_RLY_CAL_1B_R953K_F_WE : 0 )                    |
      (((switchRly & R24P9) && (type & SENSE)) ? CAL_RLY_CAL_1B_R24P9_S_WE : 0 )                    |
      (((switchRly & R100) && (type & SENSE))  ? CAL_RLY_CAL_1B_R100_S_WE  : 0 )                    |
      (((switchRly & R499) && (type & SENSE))  ? CAL_RLY_CAL_1B_R499_S_WE  : 0 )                    |
      (((switchRly & R2K37) && (type & SENSE)) ? CAL_RLY_CAL_1B_R2K37_S_WE : 0 )                    |
      (((switchRly & R10K2) && (type & SENSE)) ? CAL_RLY_CAL_1B_R10K2_S_WE : 0 )                    |
      (((switchRly & R47K5) && (type & SENSE)) ? CAL_RLY_CAL_1B_R47K5_S_WE : 0 )                    |
      (((switchRly & R200K) && (type & SENSE)) ? CAL_RLY_CAL_1B_R200K_S_WE : 0 )                    |
      (((switchRly & R953K) && (type & SENSE)) ? CAL_RLY_CAL_1B_R953K_S_WE : 0 )                    ;
        
    delayTime = MEM_SWITCH_OPEN_DELAY;
  }

  //skip write to register if no switch for this register is detected
  if(switchState != 0){
    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the PPMU cal bus switches, are per-board resources.
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      // Push resource into the hardware context for access.
      Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      int slot = (*sItr).getSlotId();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      if (! instr) {
        std::stringstream detail;
        detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
        COSMOS_THROW(Cosmos::RuntimeError,
          "Core::Instrument object not found", detail.str());
      }  // if instr

      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
      reg.setRegisterBus( regBus  );
      reg.write(CAL_RLY_CAL_1B, switchState);//set data
      reg.write(CAL_RLY_CTL, CAL_RLY_CTL_CAL_1_UPD_INV);//update switch state
      int  delayTimeInUSec(delayTime * 1000000);
      hwc.usDelay().wait(reg.getTag(delayTimeInUSec).get()); 
      //////////waitForHwBusy(hwc, "CAL_1_SPI", 1e-6); //1us timeout
    } // for sItr      
  }
  
  //pol CAL_0/1 BUSY bits
  std::map<int,int>slotBusy;
  bool busy = true;
  int timeOutMax(10); // loops * 500us each = 5ms
  for (int tryIdx = 0; busy; ++tryIdx)
  {
    busy = false;
    for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
      // Push resource into the hardware context for access.
      Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());
    
      int slot = (*sItr).getSlotId();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      if (! instr) {
        std::stringstream detail;
        detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
        COSMOS_THROW(Cosmos::RuntimeError,
        "Core::Instrument object not found", detail.str());
      }  // if instr
   
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
      reg.setRegisterBus(regBus);
   
      unsigned int calSwitchesBusy = reg.read(CAL_RLY_CTL);//update switch state
    
      if (calSwitchesBusy & (CAL_RLY_CTL_CAL_0_BUSY | CAL_RLY_CTL_CAL_1_BUSY)) {
        busy = true;
        slotBusy[slot]=(calSwitchesBusy & (CAL_RLY_CTL_CAL_0_BUSY | CAL_RLY_CTL_CAL_1_BUSY));
      }
    }
    if (tryIdx >= timeOutMax) {
      // indicate which slot and bit timeout
      for(std::map <int, int>::iterator it = slotBusy.begin(); it!=slotBusy.end() ; ++it){
    
        int slot = it->first;
        bool statusCalSw = it->second;
    
        if(statusCalSw & CAL_RLY_CTL_CAL_0_BUSY)
          std::cout << "Slot: " << slot << " Cal 0 relay time-out. " << std::endl;
    
        if(statusCalSw & CAL_RLY_CTL_CAL_1_BUSY)
          std::cout << "Slot: " << slot << " Cal 1 relay time-out. " << std::endl;
      }
      break;//exit tryIdx loop
    
    }
  
    if (busy)
      hwc.usDelay().wait(reg.getTag(500).get()); // Delay 500 uS
  }
  return;
}

//This return pins corresponding to specified ppmu channel on a ppmu chip (0 to 11)
utl_IPinML SD1DcvUtil::getPerPpmuIPinML(const utl_IPinML & iPins, int pmuChipChan)
{

  vector<int> pmuPortChannelsList;
  SD1DcvUtil::getChanListofPmuChan(pmuChipChan, pmuPortChannelsList);
  PinGroupFilter filtOnePinPerPe(iPins, pmuPortChannelsList);// use pin filter to get one pin per slot for testing.
  utl_IPinML onePinPerPe(filtOnePinPerPe.PinMLGroup());

  PinML ppmuPins;
  Core::Resource allPMUChPins(onePinPerPe.GetFilteredTesterBusResource());

  for (Core::SlotRsrcIter slotItr(allPMUChPins); !slotItr.atEnd(); ++slotItr) {
    for (Core::RsrcItemIter rItr(*slotItr); !rItr.atEnd(); ++rItr){
      // keep this debug code
      // int slot = rItr.getSlotId();
      // int chan = (*rItr).getInstrRelativeId();
      // std::cout << " slot: " << slot << " chan: " << chan << std::endl;
      utl_PinSRec const & pinRec = utl_PinSRec::Lookup(rItr.getResourceItem());
      int pgid = pinRec.GetPgid();
      ppmuPins += UTL_GetPinMLFromPgid(pgid);
    }
  }

  utl_IPinML iPinstoReturn(UTL_GetInternalPinML(ppmuPins));

  return iPinstoReturn;
}

//This function returns the correponding EF (for EF_F and EF_F switches) for the ppmu channel passed
HSI2xSwitchtoCalbusList SD1DcvUtil::getPpmuEFSwitch(int ppmuChannel){

  if( 127 < ppmuChannel || ppmuChannel < 0){
    std::cout << "Channel number " << ppmuChannel << " not valid " << std::endl;
  }
    
  int modChan = ppmuChannel%64;
  int selectEFswitch = 0;

  if( 0 <= modChan && modChan < 32 ){
    selectEFswitch = modChan/6 + 1;
  } else{
    selectEFswitch = modChan/8 + 3;
  }

  switch(selectEFswitch){
  case 1:
    return EF1;
  case 2:
    return EF2;
  case 3:
    return EF3;
  case 4:
    return EF4;
  case 5:
    return EF5;
  case 6:
    return EF6;
  case 7:
    return EF7;
  case 8:
    return EF8;
  case 9:
    return EF9;
  case 10:
    return EF10;
  default:
    return UNKNOWN_SWITCH;
  }
}

//This function returns a designated number for the Ppmu chip ((and therefore ADC input)) on HSI2x
int SD1DcvUtil::getPpmuNumber(int ppmuChannel){

  if( 127 < ppmuChannel || ppmuChannel < 0){
    std::cout << "Channel number " << ppmuChannel << " not valid " << std::endl;
  }
    
  int modChan = ppmuChannel%64;
  int numPpmuChip = -1;

  if( 0 <= modChan && modChan < 32 ){
    numPpmuChip = modChan/6;
  } else{
    numPpmuChip = modChan/8 + 2;
  }
    
  return numPpmuChip;
}

double SD1DcvUtil::convertSignInt2Double(int hwVal, double lsb, unsigned int usedBits)
{
  unsigned int const signedBit((~usedBits >> 1) & usedBits);
  bool neg(false);
  if (hwVal & signedBit) {
    hwVal = ~hwVal + 1;
    neg = true;
  }
  double fVal((hwVal & usedBits) * lsb);
  if (neg)
    fVal = -fVal;
  return fVal;
}

void SD1DcvUtil::connectCalBusToBackplane( utl_IPinML const & iPins, int calbusRly, HSI2xSwitchState state)
{
  using namespace LTXC::PHX_HSI2x::SEG0::CPIN;

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher rsrcPush(hwc, iPins.GetFilteredTesterBusResource());

  const Core::Resource groupRsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());

  // do a polling before connect in case the runtime is in the middle of the sequence
  hwc.usDelay().wait();

  const unsigned seg0 = 0;
  int chSwState(0);
  double delayTime(0.0);

  //Check which relay should change
  if (state == CONNECT){

    chSwState =
      ((calbusRly & HF)    ? CALBUS_HF | CALBUS_HF_WE : 0 )      |
      ((calbusRly & LF)    ? CALBUS_LF | CALBUS_LF_WE : 0 )      |
      ((calbusRly & HS)    ? CALBUS_HS | CALBUS_HS_WE : 0 )      |
      ((calbusRly & LS)    ? CALBUS_LS | CALBUS_LS_WE : 0 )      |
      ((calbusRly & GUARD) ? CALBUS_G  | CALBUS_G_WE  : 0 )      ;

    delayTime = MEM_SWITCH_CLOSE_DELAY;
  } else if (state == DISCONNECT) {
    chSwState =
      ((calbusRly & HF)    ? CALBUS_HF_WE : 0 )      |
      ((calbusRly & LF)    ? CALBUS_LF_WE : 0 )      |
      ((calbusRly & HS)    ? CALBUS_HS_WE : 0 )      |
      ((calbusRly & LS)    ? CALBUS_LS_WE : 0 )      |
      ((calbusRly & GUARD) ? CALBUS_G_WE  : 0 )      ;

    delayTime = MEM_SWITCH_OPEN_DELAY;
  }

  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin (resource) list.
  // That's appropriate, because the cal bus relays, are per-board resources.
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    reg.setResource(hwc.getResource());
    int slot = (*sItr).getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));

    if (! instr) {
      std::stringstream detail;
      detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError,
        "Core::Instrument object not found", detail.str());
    }  // if instr

    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
    reg.setRegisterBus(regBus);
    reg.write(CALBUS, chSwState);
  }  // for sItr
  int  delayTimeInUSec(delayTime * 1000000);
  hwc.usDelay().wait(reg.getTag(delayTimeInUSec).get()); 
}

//Return List of channels belonging to the same PMU chip
void SD1DcvUtil::getChanListofPmuPort(int pmuPort, std::vector <int> &chanList)
{
  //Exit if invalid PMU Chip # is passed
  if(pmuPort >= Helios::MAX_PORTS_PER_BOARD) 
    return;

  const int maxChan = ((pmuPort == 5) ? 4 : Helios::MAX_DUTCHANNELS_PER_PORT);
  const int offset = Helios::MAX_DUTCHANNELS_PER_PORT*pmuPort;

  for(int chanIdx = 0; chanIdx < maxChan ; chanIdx++)
    chanList.push_back(PMU_CHANNEL_MAP[chanIdx + offset]);
}

//Return List of channels belonging to same relative chan # within PMU chip
void SD1DcvUtil::getChanListofPmuChan(int pmuChan, std::vector <int> &chanList)
{
  //Exit if invalid PMU chan # is passed
  if(pmuChan >= Helios::MAX_DUTCHANNELS_PER_PORT) 
    return;

  const int maxChan = Helios::MAX_PORTS_PER_BOARD;

  for(int portIdx = 0; portIdx < maxChan ; portIdx++)
  {
    int offset = Helios::MAX_DUTCHANNELS_PER_PORT*portIdx;
    int chan = PMU_CHANNEL_MAP[pmuChan + offset];
    if(chan == -1)
      continue;

    chanList.push_back(chan);
  }
}

//This function takes the passed channel and returns a channel number relative on the PMU Chip ( 0-11)
int SD1DcvUtil::getPpmuChan(int channel)
{
  if( 127 < channel || channel < 0)
    std::cout << "channel number " << channel << " not valid " << std::endl;
    
  int modChan = channel%64;
  int pmuPort = 0;

  if( 0 <= modChan && modChan < 32 )
    pmuPort = modChan/6;
  else
    pmuPort = modChan/8 + 2;

  const int offset = Helios::MAX_DUTCHANNELS_PER_PORT*pmuPort;

  for(int chanIdx = 0; chanIdx < Helios::MAX_DUTCHANNELS_PER_PORT ; chanIdx++)
  {
    if (channel == PMU_CHANNEL_MAP[chanIdx + offset])
      return chanIdx;
  }
    
  //chanel not found
  return -1;
}


void SD1DcvUtil::getStr2DoubleVector(std::string strData, std::vector<double> & vectorData)
{
    vectorData.clear(); // clear the previous data in the vector before parsing for new string
    std::size_t start(0); // start at the begin of the strData string
    std::string const del(","); // a delimiter
    std::size_t end(strData.find(del)); // find the first value in the strData string
    while (end != std::string::npos) {
        // parse the value number that end with a comma (ex. "2.0,")
        std::string const slotStr(strData.substr(start, end - start));

        double const val(std::stod(slotStr));
        vectorData.push_back(val);

        // find the next value after a comma
        start = end + del.size();
        end = strData.find(del, start);
    }
    // parse the number that end without a comma (ex. "12.0")
    std::string const slotStr(strData.substr(start, end - start));

    double const val(std::stod(slotStr));
    vectorData.push_back(val);

}

int SD1DcvUtil::getFilePreEmphasisParameters(PreEmphasisFileData& paramData) {

    std::stringstream freqFilePath;
    std::stringstream freqFileName;
    freqFileName << "HSI2x_PreEmphasis_Params.csv";
    freqFilePath  << "/opt/ltx/testers/" << SYS.GetTesterName() << "/calfiles/" << freqFileName.str().c_str();
    std::ifstream paramFile(freqFilePath.str());
    // Opening may fail, always check.
    if (!paramFile) {
        std::cout << "Could not find/open " << freqFilePath.str() << ". Loading default file " << std::endl; 
        std::string file;
        const char *cdEnv = getenv("CUSTOMER_DIR");
        if ( cdEnv ) {
            file = UTL::Plugin::FindPathFile(UTL::Plugin::GetPathFiles(UTL::Plugin::GetDiagnosticTaskPaths("hsi1x")), freqFileName.str().c_str());
            //std::cout << "Path: " << file << std::endl;
        }
        // Copy default file from build
        std::ifstream src(file);
        std::ofstream dst(freqFilePath.str());
        dst << src.rdbuf();

        // Try to open again
        paramFile.open(freqFilePath.str());
        if (!paramFile) {
            std::string errMesg = "Could not find/open default file " + freqFilePath.str();
            GenericDlog::DLogFailMessage(-1, TR_NO_INT, 0, errMesg.c_str(), "");   
            return -1;
        }
    }

    // Parse through file
    std::string ignoreData; // Ignore comments before values      
    getline(paramFile, ignoreData);
    getline(paramFile, ignoreData);

    std::string line;
    std::string temp;
    while(getline(paramFile, line)) {
        std::stringstream tempStream(line);
        getline(tempStream, temp, ',');
        paramData.swingValue = stod(temp);
        getline(tempStream, temp, ',');
        paramData.emphasisPre = stod(temp);
        getline(tempStream, temp, ',');
        paramData.emphasisPost1 = stod(temp);
        getline(tempStream, temp, ',');
        paramData.emphasisPost2 = stod(temp);

        getline(tempStream, temp, ',');
        paramData.vcomCalMin = stod(temp);
        getline(tempStream, temp, ',');
        paramData.vcomCalMax = stod(temp);
        getline(tempStream, temp, ',');
        paramData.vcomVrfMin = stod(temp);
        getline(tempStream, temp, ',');
        paramData.vcomVrfMax = stod(temp);
    }

    return 0;
}

bool SD1DcvUtil::isCphyExecutionFlow() {

    bool isCphyMode(false);

    try{
        auto dcvCfgFileData = stgcore::DCVConfigOptions::Parse();
        isCphyMode = dcvCfgFileData.instruments.hsi2x.enable_cphy_calibration;
    }
    catch (exception  &e)  { // Catch any exception and default Cphy option to false
        cerr << e.what() << endl;
        cerr << "\n ***Could not read 'enable_cphy_calibration' flag from dcv_options.cfg.***"  << endl;
        isCphyMode=false;
    }

    return isCphyMode;
}
