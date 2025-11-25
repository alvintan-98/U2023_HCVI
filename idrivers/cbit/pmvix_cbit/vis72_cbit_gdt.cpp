/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include "UnisonDriver.h"

#include "support_lib/include/vis72/vis72.h"
#include "vis72_cbit_gdt.h"
#include "vis72_cbit.h"

#include "XDB/Phoenix/derived/registers/PHX_VIS72.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"

using namespace LTXC::PHX_VIS72::SEG1::HAWK;

namespace
{
    void ReadDMA(const utl_IPinML& pins, const unsigned int address, std::map<int,unsigned int>& resultmap)
    {
        LTXC::Core::Resource resources(pins.GetFilteredTesterBusResource());
        
        // just to be sure...
        resultmap.clear();

        // Get the hardware context:
        LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());

        // DMA access buffer for the HW transaction, sized for the max number of resources.
        // The buffer can auto-resize if necessary.
        LTXC::Core::DmaAccessBuffer dmabuff(hwc.getRegister(), resources.getNumResourceItems());

        // Need to do one segment at a time in case MT is disabled:
        for(LTXC::Core::SegmentRsrcIter segiter(resources); !segiter.atEnd(); ++segiter)
        {
            // Fix 167854
            // The first time through is redundant (since it is already clear) but harmless,
            // and guarantees the DmaAccessBuffer is clear and ready to be constructed for
            // just that segment.
            dmabuff.clear();

            // Go through the individual resources and post a read in the DMA buffer:
            for(LTXC::Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
            {
                // Select the RegisterBus object for the resource item
                dmabuff.setResource(*rsrciter);

                // Use absolute resource IDs for the map to not mix the segments.
                dmabuff.postRead (address, resultmap[rsrciter.getIterId()]);
            }

            // Process the buffer and wait for the DMA to finish.
            // Clear the buffer for the next segment after that.
            try 
            { 
                dmabuff.doDma();   
            } 
            catch (LTXC::Cosmos::BaseException &err) 
            { 
                std::cout << "Err caught in VIS72_VI_SUPPORT::ReadDMA processing dmabuff:" << std::endl; 
                std::cout << err.what() << std::endl; 
            } 
            catch (std::exception &e) 
            { 
                std::cout << "Err caught in VIS72_VI_SUPPORT::ReadDMA processing dmabuff:" << std::endl; 
                std::cout << e.what() << std::endl; 
            } 
        }
    }
}

void VIS72_CBIT_GDT_Instrument::GetProperties (const UTL::PinML& pins)
{
    const int npins = pins.GetNumPins();
    if (PropertyExists (CBIT_GDT_PR_OUTPUT_STATUS) && PropertyExists (VIS72_CBIT_GDT_PR_OUTPUT_RELAY))
    {
        BoolM1D status(npins);
        status = CBIT.GetBooleanStatus(pins);

        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; pIdx++)
            {
                if(true == status[*siter][pIdx])
                {
                    SetPropertyValueIntS (CBIT_GDT_PR_OUTPUT_STATUS, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueIntS (CBIT_GDT_PR_OUTPUT_STATUS, pIdx, *siter, 0);
                }
            }
        }

        SetPropertyValueBoolM1D (VIS72_CBIT_GDT_PR_OUTPUT_RELAY, pins, status);
    }

    if (PropertyExists (CBIT_GDT_PR_OUTPUT_STATUS))
    {
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        std::map<int,unsigned int> resultmap;
        ReadDMA(ipins, SWITCH_CONTROL, resultmap);
        
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
            for (int pIdx = 0; pIdx < npins; ++pIdx)
            {
                int res_id = ipins.GetPinRec(*siter, pIdx).GetTesterBusResourceItem().getRsrcNum();
                unsigned int hex_val = resultmap[res_id];
                if(SWITCH_CONTROL_BYPASS == (SWITCH_CONTROL_BYPASS & hex_val))
                {
                    SetPropertyValueBoolS (VIS72_CBIT_GDT_PR_LB_RELAY, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueBoolS (VIS72_CBIT_GDT_PR_LB_RELAY, pIdx, *siter, 0);
                }
            }
        }
    }
}

void VIS72_CBIT_GDT_Instrument::ApplyProperties (const UTL::PinM&  pin)
{
    if (PropertyExists (CBIT_GDT_PR_OUTPUT_STATUS) && PropertyHasNewValue (CBIT_GDT_PR_OUTPUT_STATUS, pin))
    {
        CBIT.Set(pin, GetPropertyValueIndexS(CBIT_GDT_PR_OUTPUT_STATUS, pin));
    }
}

int VIS72_CBIT_GDT_Instrument::Initialize(void)
{
    RegisterProperty (CBIT_GDT_PR_OUTPUT_STATUS,
        new UTL_GDT_PROPERTY ("CBIT Control", GDT_PROPERTY_TYPE_ENUM,
                              NULL, true, "CBIT Control"));

    RegisterProperty (VIS72_CBIT_GDT_PR_OUTPUT_RELAY,
        new UTL_GDT_PROPERTY ("CBIT Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, NULL));

    RegisterProperty (VIS72_CBIT_GDT_PR_LB_RELAY,
        new UTL_GDT_PROPERTY ("LoopBack Relay", GDT_PROPERTY_TYPE_BOOLEAN,
                              NULL, false, NULL));

    InitializeSpecific();
    
    return 0;
}

void VIS72_CBIT_GDT_Instrument::InitializeSpecific()
{
    // register the GDT panel for the hardware type
    if (VIS72_CBIT::VIS72_CBIT_DRIVER::GetHardwareTypePMVIx() != UTL_INVALID_HARDWARE_TYPE) {
        RegisterPanel( VIS72::CBIT::PHYSICAL_DRIVERNAME_PMVIx, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_VIS72_CBIT_Link", "PMVIx_CBIT_Channel.xml", "CBIT_PMVIx", VIS72_CBIT::VIS72_CBIT_DRIVER::GetHardwareTypePMVIx() ) );
    }

    LoadEnum( CBIT_GDT_PR_OUTPUT_STATUS,  0,  "Open",   0 );
    LoadEnum( CBIT_GDT_PR_OUTPUT_STATUS,  1,  "Close",  1 );
}
