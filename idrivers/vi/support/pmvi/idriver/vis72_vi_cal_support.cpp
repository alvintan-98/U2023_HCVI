/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Calibration support functions)                *
* 2013-11-28 NCo                                                          *
\*************************************************************************/

#include "vis72_vi_cal_support.h"
#include "instrument_generic/caldata/CalDataCharacterizer.h"
#include "testerbus/resource/RsrcItemIter.h"

using namespace LTXC;
using namespace VIS72::CAL;

namespace
{
    const int MAX_CHANNELS_PER_BOARD = 72;
}

void VIS72_VI_CAL_SUPPORT::GetCalIndex(const CAL_STRUCTURE structure, int& index_lvl0, int& index_lvl1)
{
    index_lvl0 = (((int)structure) & 0xF0) >> 4;
    index_lvl1 = (((int)structure) & 0x0F);
}

void VIS72_VI_CAL_SUPPORT::AccessCalValues(
                const int slot, 
                const int channel, 
                const CAL_STRUCTURE structure, 
                const CAL_RANGE_INDEX rangeindex, 
                Cosmos::ArrayOfDouble& values,
                bool update)
{
    int range_min = 0, range_max = 0;
    int instrchannel = channel;
    int cal_index_lvl0, cal_index_lvl1;
    
    GetCalIndex(structure, cal_index_lvl0, cal_index_lvl1);
    
    Core::InstrCal* caltable = Core::InstrCal::findCalTable(slot);
    
    if(NULL == caltable)
    {
        COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::AccessValues() error","Calibration table not found");
    }
    
    if((0 > instrchannel) || (MAX_CHANNELS_PER_BOARD <= instrchannel))
    {
        COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::AccessValues() error","Illegal Channel selection");
    }
    
    switch(structure)
    {
        case CAL_STRUCT_DMM_USED:
            range_min = CAL_RANGE_DMM_USED;
            range_max = CAL_RANGE_DMM_USED;
            break;
        case CAL_STRUCT_RESISTORS:
            range_min = CAL_RANGE_RESISTORS_SEG0;
            range_max = CAL_RANGE_RESISTORS_SEG2;
            break;
        case CAL_STRUCT_DPS_FV:
            range_min = CAL_RANGE_DPS_FV_RANGE_20_V;
            range_max = CAL_RANGE_DPS_FV_RANGE_20_V;
            break;
        case CAL_STRUCT_DPS_CL:
            range_min = CAL_RANGE_DPS_CL_RANGE_LO;
            range_max = CAL_RANGE_DPS_CL_RANGE_HI;
            break;
        case CAL_STRUCT_DPS_CPV: 
            range_min = CAL_RANGE_DPS_CPL_RANGE_V;
            range_max = CAL_RANGE_DPS_CPH_RANGE_V;
            break;
        case CAL_STRUCT_DPS_CPI: 
            range_min = CAL_RANGE_DPS_CPL_RANGE_5_uA;
            range_max = CAL_RANGE_DPS_CPH_RANGE_1000_mA;
            break;
        case CAL_STRUCT_PCL_SI:
            range_min = CAL_RANGE_PCL_SI_RANGE_200_mA;
            range_max = CAL_RANGE_PCL_SI_RANGE_1000_mA;
            break;
        case CAL_STRUCT_PCL_OV:
            range_min = CAL_RANGE_PCL_LEV;
            range_max = CAL_RANGE_PCL_LEV;
            break;
        case CAL_STRUCT_PCL_VP:
            range_min = CAL_RANGE_PCL_VPROT;
            range_max = CAL_RANGE_PCL_VPROT;
            break;
        case CAL_STRUCT_DPS_MV:
            range_min = CAL_RANGE_DPS_MV_RANGE_10_V;
            range_max = CAL_RANGE_DPS_MV_RANGE_20_V;
            break;
        case CAL_STRUCT_DPS_MI:
            range_min = CAL_RANGE_DPS_MI_RANGE_5_uA;
            range_max = CAL_RANGE_DPS_MI_RANGE_1000_mA;
            break;
       case CAL_STRUCT_PVM_MV:
            range_min = CAL_RANGE_PVM_MV_RANGE_6_V;
            range_max = CAL_RANGE_PVM_MV_RANGE_20_V;
            break;
        case CAL_STRUCT_PCL_MI:
            range_min = CAL_RANGE_PCL_MI_RANGE_200_mA;
            range_max = CAL_RANGE_PCL_MI_RANGE_1000_mA;
            break;
        default:
            COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::AccessValues() error","Illegal Calibration Structure");
            break;
    }
    
    if((range_min > rangeindex) || (range_max < rangeindex))
    {
        COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::AccessValues() error","Illegal Range selection");
    }
    
    if(     (0 > cal_index_lvl0) || 
            (0 > cal_index_lvl1) || 
            (cal_index_lvl0 >= caltable->getRoot().getChildren().size()) || 
            (cal_index_lvl1 >= caltable->getRoot().getChildren()[cal_index_lvl0]->getChildren().size()))
    {
        COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::AccessValues() error","Unexpected caltable size or cal structure index out of bounds");
    }
    
    if(update)
    {
        caltable->getRoot().                                // LTXC_PHX_VIS72
                    getChildren()[cal_index_lvl0]->         // VIS72 section
                        getChildren()[cal_index_lvl1]->     // Cal structure
                            accessElement()[(int)rangeindex][instrchannel].setDArray(values);
    }
    else
    {
        values = caltable->getRoot().                       // LTXC_PHX_VIS72
                    getChildren()[cal_index_lvl0]->         // VIS72 section
                        getChildren()[cal_index_lvl1]->     // Cal structure
                            getElement()[(int)rangeindex][instrchannel].getDArray();
    }
}
                
                
void VIS72_VI_CAL_SUPPORT::WriteCalToHW(const utl_IPinML& pins)
{
    LTXC::Core::Resource rsrc(pins.GetFilteredTesterBusResource()); 
    LTXC::Core::HWContext hwc;
    Core::InstrCal* caltable = NULL;
    int prevslot = 0;

    for(Core::RsrcItemIter itr(rsrc); !itr.atEnd(); ++itr)
    {
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *itr); 
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*itr);
        
        if((NULL == caltable) || ((itr).getSlotId() != prevslot))
        {
            prevslot = (itr).getSlotId();
            caltable = Core::InstrCal::findCalTable(prevslot);
        }
    
        if(NULL == caltable)
        {
            COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW() error","Calibration table not found");
        }
        
        caltable->writeDataToHw(hwc);
    }
}

void VIS72_VI_CAL_SUPPORT::WriteCalToHW(const utl_IPinML& pins, const VIS72::CAL::CAL_STRUCTURE structure)
{
    LTXC::Core::Resource rsrc(pins.GetFilteredTesterBusResource()); 
    LTXC::Core::HWContext hwc;
    Core::InstrCal* caltable = NULL;
    int prevslot = 0;
    int cal_index_lvl0, cal_index_lvl1;
    
    GetCalIndex(structure, cal_index_lvl0, cal_index_lvl1);

    for(Core::RsrcItemIter itr(rsrc); !itr.atEnd(); ++itr)
    {
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *itr); 
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*itr);
        
        if((NULL == caltable) || ((itr).getSlotId() != prevslot))
        {
            prevslot = (itr).getSlotId();
            caltable = Core::InstrCal::findCalTable(prevslot);
        }
    
        if(NULL == caltable)
        {
            COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW() error","Calibration table not found");
        }
        
        if(     (0 > (int)cal_index_lvl0) || 
                (0 > (int)cal_index_lvl1) || 
                (cal_index_lvl0 >= caltable->getRoot().getChildren().size()) || 
                (cal_index_lvl1 >= caltable->getRoot().getChildren()[cal_index_lvl0]->getChildren().size()))
        {
            COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW() error","Unexpected caltable size or cal structure index out of bounds");
        }
        
        caltable->getRoot().getChildren()[cal_index_lvl0]->getChildren()[cal_index_lvl1]->writeDataToHw(hwc);
    }
}

void VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(const utl_IPinML& pins)
{
    LTXC::Core::Resource rsrc(pins.GetFilteredTesterBusResource()); 
    LTXC::Core::HWContext hwc;
    Core::InstrCal* caltable = NULL;
    int prevslot = 0;

    for(Core::RsrcItemIter itr(rsrc); !itr.atEnd(); ++itr)
    {
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *itr); 
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*itr);
        
        if((NULL == caltable) || ((itr).getSlotId() != prevslot))
        {
            prevslot = (itr).getSlotId();
            caltable = Core::InstrCal::findCalTable(prevslot);
        }
    
        if(NULL == caltable)
        {
            COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW() error","Calibration table not found");
        }
        
        caltable->writeDefaultsToHw(hwc);
    }
}

void VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW(const utl_IPinML& pins, const VIS72::CAL::CAL_STRUCTURE structure)
{
    LTXC::Core::Resource rsrc(pins.GetFilteredTesterBusResource()); 
    LTXC::Core::HWContext hwc;
    Core::InstrCal* caltable = NULL;
    int prevslot = 0;
    int cal_index_lvl0, cal_index_lvl1;
    
    GetCalIndex(structure, cal_index_lvl0, cal_index_lvl1);

    for(Core::RsrcItemIter itr(rsrc); !itr.atEnd(); ++itr)
    {
        // Push resource into the context for access. 
        LTXC::Core::HWContext::ResourcePusher pushit(hwc, *itr); 
        LTXC::Core::Register &reg(hwc.getRegister()); 
        reg.setResource(*itr);
        
        if((NULL == caltable) || ((itr).getSlotId() != prevslot))
        {
            prevslot = (itr).getSlotId();
            caltable = Core::InstrCal::findCalTable(prevslot);
        }
    
        if(NULL == caltable)
        {
            COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW() error","Calibration table not found");
        }
        
        if(     (0 > (int)cal_index_lvl0) || 
                (0 > (int)cal_index_lvl1) || 
                (cal_index_lvl0 >= caltable->getRoot().getChildren().size()) || 
                (cal_index_lvl1 >= caltable->getRoot().getChildren()[cal_index_lvl0]->getChildren().size()))
        {
            COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::WriteDefaultCalToHW() error","Unexpected caltable size or cal structure index out of bounds");
        }
        
        caltable->getRoot().getChildren()[cal_index_lvl0]->getChildren()[cal_index_lvl1]->writeDefaultsToHw(hwc);
    }
}

void VIS72_VI_CAL_SUPPORT::SaveCalValues(const int slot)
{
    Core::InstrCal* caltable = Core::InstrCal::findCalTable(slot);
    
    if(NULL == caltable)
    {
        COSMOS_THROW(Cosmos::RuntimeError, "VIS72_VI_CAL_SUPPORT::SaveCalValues() error","Calibration table not found");
    }
    
    caltable->save();
}
