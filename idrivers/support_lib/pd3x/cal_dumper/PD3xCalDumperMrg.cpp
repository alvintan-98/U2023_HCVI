/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, have no license to use or exploit this               *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <mutex>
#include <stdio.h>
#include <stdlib.h>

#include "PD3xCalDumperMrg.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/ThreadInfo.h"                  // for ThreadInfo
#include "testerbus/manager/TesterBusIf.h"                 // for TesterBusIf
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "instrument_generic/generic/Instrument.h" // For Instrument
#include "support_lib/pd3x/cal_support/PD3xCalData.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"

using namespace LTXC;
using namespace Core;
using namespace LTXC::PHX_PD3x;

namespace {
    // Singleton pattern for thread safety and destruction safety:
    std::recursive_mutex &mtx() {
        static std::recursive_mutex *instance(new std::recursive_mutex);
        return *instance;
    }
};

PD3xCalDumperMrg *PD3xCalDumperMrg::instance = 0;

PD3xCalDumperMrg *PD3xCalDumperMrg::getInstance(void)
{
    if (!instance) {
        std::lock_guard<std::recursive_mutex> lock(mtx());
        if (!instance) {
            Core::Resource allPd3xRsrc(LTXC::PHX_PD3x::UTL_PHX_HWTYPE_PD3x);
            instance = new PD3xCalDumperMrg(allPd3xRsrc);
        }
    }
    return instance;
}

// Working resource can only be established upon first singleton instanciation
PD3xCalDumperMrg::PD3xCalDumperMrg(const Core::Resource &newRsrc) : rsrc(newRsrc)
{
    for (Core::SlotRsrcIter slotIter(rsrc); !slotIter.atEnd(); ++slotIter) {
        int const slotId(slotIter.getSlotId());
        Core::Resource const slotRsrc(*slotIter);

        std::string const adcNameBase("PD3x_Adc");
        calDumperSlotMap.insert(std::pair<int, CalDumperAdcMap> (slotId, CalDumperAdcMap()));
        CalDumperAdcMap &calDumperAdcMap(calDumperSlotMap[slotId]);
        int const numOfAdcs(MAX_ADCS_PER_BOARD);
        // 40 ADCs per slot
        for (int adcIdx(0); adcIdx < numOfAdcs; ++adcIdx) {
            char idxStr[80];
            sprintf(idxStr, "%d", adcIdx);
            std::string const adcName(adcNameBase + std::string(idxStr));
            Core::Resource adcRsrc(adcName);
            adcRsrc &= slotRsrc;
            // Create a new cal dumper for each adc and insert into an indexed map
            calDumperAdcMap.insert(std::pair<int, PD3xCalDumper *> (adcIdx, new PD3xCalDumper(adcRsrc, adcIdx, slotId)));
        }
    }
}

PD3xCalDumperMrg::~PD3xCalDumperMrg()
{
    for (CalDumperSlotMap::iterator slotItr(calDumperSlotMap.begin()); slotItr != calDumperSlotMap.end(); ++slotItr) {
        CalDumperAdcMap &calDumperAdcMap(slotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            delete adcItr->second; 
        }
    }
}

void PD3xCalDumperMrg::dumpMasterDacAndResistors(){
    //MasterDac
    bool displayHeader = true;
    for (CalDumperSlotMap::iterator slotItr(calDumperSlotMap.begin()); slotItr != calDumperSlotMap.end(); ++slotItr) {
        CalDumperAdcMap &calDumperAdcMap(slotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            if(displayHeader){
                adcItr->second->displayMasterDacHeader();
                displayHeader = false;
            }
            
            adcItr->second->displayMasterDac(); 
        }
    }
    //MasterDacLSB
    displayHeader = true;
    for (CalDumperSlotMap::iterator slotItr(calDumperSlotMap.begin()); slotItr != calDumperSlotMap.end(); ++slotItr) {
        CalDumperAdcMap &calDumperAdcMap(slotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            if(displayHeader){
                adcItr->second->displayMasterDacLSBHeader();
                displayHeader = false;
            }
            
            adcItr->second->displayMasterDacLSB(); 
        }
    }
    //Resistors
    displayHeader = true;
    for (CalDumperSlotMap::iterator slotItr(calDumperSlotMap.begin()); slotItr != calDumperSlotMap.end(); ++slotItr) {
        bool displayResistorValue = true;
        CalDumperAdcMap &calDumperAdcMap(slotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            if(displayHeader){
                adcItr->second->displayResistorHeader();
                displayHeader = false;
            }
            if(displayResistorValue){
                adcItr->second->displayResistor();
                displayResistorValue = false;
            }
        }
    }
}

void PD3xCalDumperMrg::dump()
{
    for (CalDumperSlotMap::iterator slotItr(calDumperSlotMap.begin()); slotItr != calDumperSlotMap.end(); ++slotItr) {
        CalDumperAdcMap &calDumperAdcMap(slotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            adcItr->second->dump(); 
        }
    }
    dumpChannelDac(-1);
}

void PD3xCalDumperMrg::dumpChannelDac(const int channel)
{
    dumpMasterDacAndResistors();
    for (CalDumperSlotMap::iterator slotItr(calDumperSlotMap.begin()); slotItr != calDumperSlotMap.end(); ++slotItr) {
        CalDumperAdcMap &calDumperAdcMap(slotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            adcItr->second->displayChannelDac(channel);
        }
    }
}

void PD3xCalDumperMrg::dumpChannelDac(const int slotId, const int channel)
{
    dumpMasterDacAndResistors();
    CalDumperSlotMap::iterator calDumperSlotItr(calDumperSlotMap.find(slotId));
    if (calDumperSlotItr != calDumperSlotMap.end()) {
        CalDumperAdcMap & calDumperAdcMap(calDumperSlotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            adcItr->second->displayChannelDac(channel); 
        }
    }
}

void PD3xCalDumperMrg::dump(Core::HWContext& hwc)
{
    dumpMasterDacAndResistors();
    const Core::Resource &newRsrc(hwc.getResource());
    for (Core::SlotRsrcIter slotIter(newRsrc); !slotIter.atEnd(); ++slotIter) { 
        if (rsrc.hasIntersect(*slotIter)) {
            const Core::Resource & slotRsrc(*slotIter);
            CalDumperAdcMap &calDumperAdcMap(calDumperSlotMap[slotIter.getSlotId()]);
            for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
                adcItr->second->dump(slotRsrc); 
            }
        }
    }
}

void PD3xCalDumperMrg::dump(const int slotId)
{
    dumpMasterDacAndResistors();
    CalDumperSlotMap::iterator calDumperSlotItr(calDumperSlotMap.find(slotId));
    if (calDumperSlotItr != calDumperSlotMap.end()) {
        CalDumperAdcMap & calDumperAdcMap(calDumperSlotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            adcItr->second->dump(); 
        }
    }
}

void PD3xCalDumperMrg::dump(const std::string& rail)
{   
    dumpMasterDacAndResistors();
    for (CalDumperSlotMap::iterator slotItr(calDumperSlotMap.begin()); slotItr != calDumperSlotMap.end(); ++slotItr) {
        CalDumperAdcMap &calDumperAdcMap(slotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            adcItr->second->dump(rail);
        }
    }
}

void PD3xCalDumperMrg::dump(const int slotId, const int chanNum)
{
    dumpMasterDacAndResistors();
    CalDumperSlotMap::iterator calDumperSlotItr(calDumperSlotMap.find(slotId));
    if (calDumperSlotItr != calDumperSlotMap.end()) {
        CalDumperAdcMap & calDumperAdcMap(calDumperSlotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            adcItr->second->dump(chanNum); 
        }
    }
}

void PD3xCalDumperMrg::dump(const int slotId, const std::string& rail)
{
    dumpMasterDacAndResistors();
    CalDumperSlotMap::iterator calDumperSlotItr(calDumperSlotMap.find(slotId));
    if (calDumperSlotItr != calDumperSlotMap.end()) {
        CalDumperAdcMap & calDumperAdcMap(calDumperSlotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            adcItr->second->dump(rail);
        }
    }
}

void PD3xCalDumperMrg::dump(const int slotId, const std::string& rail, const int chanNum)
{
    dumpMasterDacAndResistors();
    CalDumperSlotMap::iterator calDumperSlotItr(calDumperSlotMap.find(slotId));
    if (calDumperSlotItr != calDumperSlotMap.end()) {
        CalDumperAdcMap & calDumperAdcMap(calDumperSlotItr->second);
        for (CalDumperAdcMap::iterator adcItr(calDumperAdcMap.begin()); adcItr != calDumperAdcMap.end(); ++adcItr) {
            adcItr->second->dump(chanNum, rail);
        }
    }
}

