/*******************************************************************\
* (c) Copyright 2016, LTX-Credence Corporation                     *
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



#include "cbit_dps1.h"
#include "cbit_dps1_gdt.h"

#include "config/phx_dps1/DPS1Globals.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;

void CBIT_DPS1_GDT_Instrument::GetProperties (const UTL::PinML& pins)
{
    const int npins = pins.GetNumPins();
    if ( PropertyExists(CBIT_GDT_PR_OUTPUT_STATUS) && PropertyExists(CBIT_DPS1_GDT_PR_OUTPUT_RELAY) )
    {
        BoolM1D status(npins);
        status = CBIT.GetBooleanStatus(pins);

        for ( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
        {
            for ( int pIdx = 0; pIdx < npins; pIdx++ )
            {
                if ( true == status[*siter][pIdx] )
                {
                    SetPropertyValueIntS (CBIT_GDT_PR_OUTPUT_STATUS, pIdx, *siter, 1);
                }
                else
                {
                    SetPropertyValueIntS (CBIT_GDT_PR_OUTPUT_STATUS, pIdx, *siter, 0);
                }
            }
        }

        SetPropertyValueBoolM1D (CBIT_DPS1_GDT_PR_OUTPUT_RELAY, pins, status);
    }
}

void CBIT_DPS1_GDT_Instrument::ApplyProperties (const UTL::PinM&  pin)
{
    if ( PropertyExists(CBIT_GDT_PR_OUTPUT_STATUS) && PropertyHasNewValue(CBIT_GDT_PR_OUTPUT_STATUS, pin) )
    {
        CBIT.Set(pin, GetPropertyValueIndexS(CBIT_GDT_PR_OUTPUT_STATUS, pin));
    }
}

int CBIT_DPS1_GDT_Instrument::Initialize(void)
{
    RegisterProperty(CBIT_GDT_PR_OUTPUT_STATUS,
        new UTL_GDT_PROPERTY("CBIT Control", GDT_PROPERTY_TYPE_ENUM, NULL, true, "CBIT Control"));

    RegisterProperty(CBIT_DPS1_GDT_PR_OUTPUT_RELAY,
        new UTL_GDT_PROPERTY("CBIT Relay", GDT_PROPERTY_TYPE_BOOLEAN, NULL, false, NULL));

    InitializeSpecific();
    
    return 0;
}

void CBIT_DPS1_GDT_Instrument::InitializeSpecific()
{
    // register the GDT panel for the hardware type
    RegisterPanel(DPS1_CBIT::DRIVER_NAME, VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_DPS1_CBIT_Link", "cbit_dps1_gdt.xml", UTL_PHX_HWTYPE_DPS1CBIT, GetHardwareType() ) );

    LoadEnum( CBIT_GDT_PR_OUTPUT_STATUS,  0,  "Open",   0 );
    LoadEnum( CBIT_GDT_PR_OUTPUT_STATUS,  1,  "Close",  1 );
}
