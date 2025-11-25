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
// Module: SD1_ModuleTest.cpp
// Description:
//   Implementation of check the consistancy between instrument type and module type..
//
//////////////////////////////////////////////////////////////////////////////////////

#include <iomanip>
#include <Unison.h>                                  //For PinML, etc.

#include "SD1_Check_TestID_Registry.h"
#include "dev/PinGroupFilter.h"
#include "config/phx_hsi1x/SV3D_RegDefinition.h" // for XDB::REG_ADDR_TYPE MAX_DATA_RATE
#include "support_lib/hsix/resource_converter/sv3dResourceConverter.h"

#include "genericDlog.h"                             // for GenericDlog

#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()


#include "testerbus/resource/SegmentRsrcIter.h"
#include "SD1_ModuleTest.h"

#include "XDB/Phoenix/derived/registers/PHX_HSI1X.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace DCVAPI; // for PinGroupFilter
using namespace LTXC::PHX_HSI1X::SEG1::HELIOS;
using Helios::SV3DResourceConverter;

// = = = = = = = = = = = = = = = = = = = = = = = = = = = = 
//
// = = = = = = = = = = = = = = = = = = = = = = = = = = = = 
LTXC::DCVAPI::DiagStatus SD1_ModuleTest::Execute(const utl_IPinML& iPins)
{
    unsigned int   slot_num[40];
    unsigned int   slot_var[40];
    unsigned int   slot_grad[80];
    int            slot_count = 0;

    DCV::GenericDlog::useRegistry(SD1_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Speed Grade vs Board Rev Chk");

    PinGroupFilter filterAllPinPerSlot(iPins, 128);		 // Select all channels on the slot
    SlotIPinMLMap allPinPerSlotMap(filterAllPinPerSlot.SlotPinMLGroupMap());

    SlotIPinMLMap::iterator slotItr;
    for (slotItr = allPinPerSlotMap.begin(); slotItr!= allPinPerSlotMap.end(); slotItr++ )
    {
        int slot = slotItr->first;

        BoolS           SlotValid;
        BoardInfoStruct info = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
        if (SlotValid)
        {
            unsigned int var   = (unsigned int)info.Variation;

            switch (var)
            {
	    case 0: slot_var[slot_count] = 128; // 12.8G
                        break;
                case 10:slot_var[slot_count] = 80; // 80G
                        break;
                default:
                case 20:slot_var[slot_count] = 40; // 4.0G
                        break;
            }
            slot_num[slot_count] = slot;
            slot_count++;
        }
    }

    int index = 0;
    const SV3DResourceConverter lanes(iPins.GetFilteredTesterBusResource());
    
    Core::HWContext &hwc = Core::TesterBusIf().getThreadInfo().getHWContext();
	Core::Register &reg(hwc.getRegister());

    for (Core::SegmentRsrcIter laneSegItr(lanes); !laneSegItr.atEnd(); ++laneSegItr)
    {
        Core::RegisterBus &rbus(laneSegItr.getRegisterBus());
        reg.setRegisterBus(rbus);
        slot_grad[index] = (reg.read64(HELIOS::SV3D::MAX_DATA_RATE) / 1000000000);
        index++;
    }

    char buff[128];

    for (int i = 0; i < slot_count; i++)
    {
        if (slot_var[i] == slot_grad[i * 2])
        {
            switch (slot_var[i])
            {
                case 40: sprintf(buff, "Speed = 4.0 Gbps");
                        break;
                case 80: sprintf(buff, "Speed = 8.0 Gbps");
                        break;
                case 128: sprintf(buff, "Speed = 12.8 Gbps");
                        break;
            }

            DCV::GenericDlog::DLog(10, slot_num[i], TR_NO_INT, 1, 1,
                                    1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, buff);
        }
        else
        {
            char mod[16];
            char ins[16];

            switch (slot_grad[i * 2])
            {
                case 40: sprintf(mod, "4.0 Gbps");
                        break;
                case 80: sprintf(mod, "8.0 Gbps");
                        break;
                case 128: sprintf(mod, "12.8 Gbps");
                        break;
            }
            switch (slot_var[i])
            {
                case 40: sprintf(ins, "4.0 Gbps");
                        break;
                case 80: sprintf(ins, "8.0 Gbps");
                        break;
                case 128: sprintf(ins, "12.8 Gbps");
                        break;
            }

            sprintf(buff, "Speed inconsistant. Module=%s; Instrument=%s\n", mod, ins);

            DCV::GenericDlog::DLog(10, slot_num[i], TR_NO_INT, 0, 1,
                                    1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, buff);
        }
    }

    return DCVAPI::DIAGSTATUS_DONE;
}
