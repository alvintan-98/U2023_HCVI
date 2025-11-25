/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* Vis72 VI Physical driver (Diagnostics functions)                        *
* 2013-11-28 ADo                                                          *
\*************************************************************************/

#include "vis72_vi_diags.h"
#include "vis72_vi_admin.h"
#include "vis72_vi_support.h"   // for support functions
#include "vis72_vi_cal_support.h"   // for cal support functions
#include <map>

using namespace LTXC::PHX_VIS72::SEG1::HAWK;
using namespace LTXC;
using namespace VIS72::VI::PCL;


VIS72_VI_DIAGS::VIS72_VI_DIAGS()
{
}

VIS72_VI_DIAGS& VIS72_VI_DIAGS::GetInstance()
{
    static VIS72_VI_DIAGS vis72_vi_DiagObj;
    return vis72_vi_DiagObj;
}

UTL::IntM1D VIS72_VI_DIAGS::RegRead(const UTL::PinML& pins, const UTL::IntS& address, const UTL::IntS& simvalue)
{
    IntM1D results(pins.GetNumPins());

    if ((simvalue == UTL_VOID) || (false == VIS72_VI_SUPPORT::IsSim()))
    {
        //access registers in case we are running with hardware or when no simulated value is given
        unsigned int addressInt = (unsigned)address.GetScalarValue();
        utl_IPinML IPins = UTL_GetInternalPinML(pins);

        // Space where to DMA the raw results from the HW:
        std::map <int, unsigned int> resultmap;

        VIS72_VI_SUPPORT::ReadDMA(IPins, address, resultmap);

        // put results into the user variable:
        utl_IPinMLIter piter;
        utl_IRWIntM1DIter results_iter (results, piter);
        for (piter = IPins.Begin(); !piter.End(); ++piter)
        {
            *results_iter = resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()];
        }
    }
    else
    {
        //return simulation value
        results = IntM1D(pins.GetNumPins(), simvalue.GetScalarValue());
    }
    return results;
}


UTL::IntM2D VIS72_VI_DIAGS::HydrantRead(const UTL::PinML& pins, const UTL::IntS& address, const UTL::IntS& count, const UTL::IntS& simvalue)
{
    IntM2D results(pins.GetNumPins(), count.GetScalarValue());
    int results_dim = results.GetSize(1);

    // read back if we are not in simulated mode or if there is no simulated value provided
    // this to check the simulated hydrant memory
    if(!VIS72_VI_SUPPORT::IsSim() || (simvalue == UTL_VOID))
    {
        //access registers in case we are running with hardware or when no simulated value is given
        unsigned int addressInt = (unsigned)address.GetScalarValue();
        utl_IPinML IPins = UTL_GetInternalPinML(pins);

        // Space where to DMA the raw results from the HW:
        std::map<int,LTXC::Cosmos::ArrayOfInt> resultmap;

        LTXC::Core::Resource res = IPins.GetFilteredTesterBusResource();
        VIS72_VI_SUPPORT::ReadDMA_Hydrant(res, addressInt, count.GetScalarValue(), resultmap);

        // put results into the user variable:
        for(SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
        {
            IntS2DRef res_persite = results[*site];
            int *start, *stop;
            res_persite.GetPointers(start, stop);

            for(utl_IPinMLIter piter = IPins.Begin(*site); !piter.End(); ++piter)
            {
                int* p_res = start + (results_dim * (*piter).GetPinIndex());

                LTXC::Cosmos::ArrayOfInt& rawres = resultmap[(*piter).GetTesterBusResourceItem().getRsrcNum()];

                if((start + rawres.size()) > stop)
                {
                    std::cout << "VIS72_VI_DIAGS::HydrantRead: HELP!! inconsistent sizes, gonna walk out of bounds at some point..." << std::endl;
                    continue;
                }

                for(int i = 0; i < rawres.size(); ++i)
                {
                    p_res[i] = rawres[i];
                }
            }
        }
    }
    else
    {
        //return simulation value
        results = IntM2D(pins.GetNumPins(), count.GetScalarValue(), simvalue.GetScalarValue());
    }
    return results;
}

void VIS72_VI_DIAGS::RegWrite(const UTL::PinML& pins, const UTL::IntS& address, const UTL::IntS& data, const bool extendSlaves)
{
    LTXC::Core::Resource resources;
    if (extendSlaves)
    {
        utl_IPinML iPins(UTL_GetInternalPinML(pins));
        VIS72_VI_ADMIN *pVis72Admin = VIS72_VI_SUPPORT::GetAdmin(iPins);
        resources = pVis72Admin->Gang()->GetResourceGang(iPins);

    }
    else
    {
        resources = UTL_GetInternalPinML(pins).GetFilteredTesterBusResource();
    }
    VIS72_VI_SUPPORT::RegWrite(resources, address, data);
}

void VIS72_VI_DIAGS::SetCalibrationRelay(const UTL::PinML& pins, const VIS72::VI::VIS72_CALIBRATION_RELAYS& relays, const bool& relclose)
{
    VIS72_VI_SUPPORT::setCalRelay(UTL_GetInternalPinML(pins), relays, relclose);
}

void VIS72_VI_DIAGS::SetBoardRelay(const UTL::PinML& pins,const VIS72::VI::VIS72_BOARD_RELAYS& relays, const bool& relclose)
{
    utl_IPinML iPins(UTL_GetInternalPinML(pins));
    
    unsigned int hexval        = 0;
    unsigned int hexval_gpo    = 0;
    bool write_switch           = false;
    bool write_gpo              = false;
    
    // check if the relays provided only contain valid options
    if( 0 != (relays & 0xD0000000))
    {
        COSMOS_THROW(LTXC::Cosmos::RuntimeError, "VIS72_VI_DIAGS::SetBoardRelay() error", 
                    "Internal error: One or more illegal relays received, did you use the correct enumerations?");        
    }
    
    if(VIS72::VI::REL_CON_LS_GND == (relays & VIS72::VI::REL_CON_LS_GND))
    {
        // set bit depending on close and add the WE bit
        hexval_gpo |= (relclose ? AD5560_DPS_REG2_GPO : 0) | AD5560_DPS_REG2_GPO_WE;  
        write_gpo = true;
    }
    
    if(VIS72::VI::REL_CAL_PHOTO == (relays & VIS72::VI::REL_CAL_PHOTO))
    {
        // set bit depending on close and add the WE bit
        hexval |= (relclose ? SWITCH_CONTROL_CAL_MOS : 0) | SWITCH_CONTROL_CAL_MOS_WE;  
        write_switch = true;
    }
    
    if(VIS72::VI::REL_PVM_BYPASS == (relays & VIS72::VI::REL_PVM_BYPASS))
    {
        // set bit depending on close and add the WE bit
        hexval |= (relclose ? SWITCH_CONTROL_CON_PVM : 0) | SWITCH_CONTROL_CON_PVM_WE;  
        write_switch = true;
    }
    
    if(VIS72::VI::REL_VI_BYPASS == (relays & VIS72::VI::REL_VI_BYPASS))
    {
        // set bit depending on close and add the WE bit
        hexval |= (relclose ? SWITCH_CONTROL_BYPASS : 0) | SWITCH_CONTROL_BYPASS_WE;  
        write_switch = true;
    }
    
    if(VIS72::VI::REL_CBIT == (relays & VIS72::VI::REL_CBIT))
    {
        // set bit depending on close and add the WE bit
        hexval |= (relclose ? SWITCH_CONTROL_CBIT : 0) | SWITCH_CONTROL_CBIT_WE;  
        write_switch = true;
    }
    
    // write to the hardware
    if(write_switch)
    {
        RegWrite(pins, SWITCH_CONTROL, hexval);
    }
    if(write_gpo)
    {
        RegWrite(pins, AD5560_DPS_REG2, hexval_gpo);        
    }

    if(VIS72::VI::REL_PCL_Q2 == (relays & VIS72::VI::REL_PCL_Q2))
    {
        if(relclose)
        {
            // set the PCL mode
            // set bit depending on close and add the WE bit
            hexval = PCL_CONNECT_PCL_MODE_Q2_ENABLE | PCL_CONNECT_PCL_MODE_WE;  
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);

            // connect force lines
            hexval = PCL_CONNECT_CON_FRC | PCL_CONNECT_CON_FRC_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);

            // do the actual connect
            hexval = PCL_CONNECT_CONNECT | PCL_CONNECT_CONNECT_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);
        }
        else
        {
            // disconnect first before disabling the PCL
            hexval = 0 | PCL_CONNECT_CONNECT_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);
            
            // disconnect force lines
            hexval = PCL_CONNECT_CON_FRC_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);

            // set the PCL mode
            // set bit depending on close and add the WE bit
            hexval = PCL_CONNECT_PCL_MODE_DISABLE | PCL_CONNECT_PCL_MODE_WE;  
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);            
        }        
    }
    
    if(VIS72::VI::REL_PCL_Q4_LO == (relays & VIS72::VI::REL_PCL_Q4_LO))
    {
        if(relclose)
        {
            // set the PCL mode
            // set bit depending on close and add the WE bit
            hexval = PCL_CONNECT_PCL_MODE_Q4_LC_ENABLE | PCL_CONNECT_PCL_MODE_WE;  
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);

            // connect force lines
            hexval = PCL_CONNECT_CON_FRC | PCL_CONNECT_CON_FRC_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);

            // do the actual connect
            hexval = PCL_CONNECT_CONNECT | PCL_CONNECT_CONNECT_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);
        }
        else
        {
            // disconnect first before disabling the PCL
            hexval = 0 | PCL_CONNECT_CONNECT_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);
            
            // disconnect force lines
            hexval = PCL_CONNECT_CON_FRC_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);
            
            // set the PCL mode
            // set bit depending on close and add the WE bit
            hexval = PCL_CONNECT_PCL_MODE_DISABLE | PCL_CONNECT_PCL_MODE_WE;  
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);            
        }
    }
    
    if(VIS72::VI::REL_PCL_Q4_HI == (relays & VIS72::VI::REL_PCL_Q4_HI))
    {
        if(relclose)
        {
            // set the PCL mode
            // set bit depending on close and add the WE bit
            hexval = PCL_CONNECT_PCL_MODE_Q4_HC_ENABLE | PCL_CONNECT_PCL_MODE_WE;  
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);

            // connect force lines
            hexval = PCL_CONNECT_CON_FRC | PCL_CONNECT_CON_FRC_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);

            // do the actual connect
            hexval = PCL_CONNECT_CONNECT | PCL_CONNECT_CONNECT_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);
        }
        else
        {
            // disconnect first before disabling the PCL
            hexval = 0 | PCL_CONNECT_CONNECT_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);
            
            // disconnect force lines
            hexval = PCL_CONNECT_CON_FRC_WE; 
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);
            
            // set the PCL mode
            // set bit depending on close and add the WE bit
            hexval = PCL_CONNECT_PCL_MODE_DISABLE | PCL_CONNECT_PCL_MODE_WE;  
            // write to the hardware
            RegWrite(pins, PCL_CONNECT, hexval);            
        }
    }
    
    // check for errors
    //Check power overload
    VIS72_VI_SUPPORT::CheckPowerOverload(iPins, "SetBoardRelay");
}
