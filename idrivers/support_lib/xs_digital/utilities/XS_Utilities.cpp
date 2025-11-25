//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_Utilities.h
// Created: Dec 20, 2010
// Description: General purpose utilities definition used by X-Series digital.
//

// UPDATE UOX/UOX currently using enVision include files
// need to change to get typedefs from new file or re-write them.
#include "rtts_stubs.h"
// HELP, Niraj: Hack to include Pgid.hxx without TPA directive
#if defined TPA
#undef TPA
#endif
#include "Pgid.hxx"
// HELP, Niraj: Hack to restore after include Pgid.hxx without TPA directive
#define TPA

// ---------------------------------------------------------------------------

#include "XS_Utilities.h"
#include "dev/UTLSystem.h"
#include "dev/UTL_ModelSupport.h"

using namespace XS;

// ---------------------------------------------------------------------------

void
XS_VerifyPinGroup (const UTL::PinML &pins)
{
    if (pins.ValidGroup ()) {
        utl_IPinML iPins = UTL_GetInternalPinML (pins);
        XS_VerifyPinGroup (iPins);
    }
} // XS_VerifyPinGroup (...)

// ---------------------------------------------------------------------------

void
XS_VerifyPinGroup (const utl_IPinML &pins)
{
    int pgid = pins.GetPgid ();
    XS_VerifyPinGroup (pgid);
} // XS_VerifyPinGroup (...)

// ---------------------------------------------------------------------------

void
XS_VerifyPinGroup (const int &pgid)
{
    EV_Pgid Pgid (pgid);
    if (Pgid.IsGroup ()) {
        static int xIFid = UTL_GetInfrastructureID (SYSTEM_X_NAME);
        if (UTL_ModelPinGroupDirty (pgid, xIFid)) {
            EV_PinGroupData *data = Pgid.GetData ();
            if (data != NULL) {
                int *pgid_pins = data -> GetPinArray ();
                int num_pgid_pins = data -> NumOfPins ();
                tr_grp_change_list (0, pgid, pgid_pins, num_pgid_pins);  /* load group into TPA data-structures. */
            }
        }
    }
} // XS_VerifyPinGroup (...)

// ---------------------------------------------------------------------------

/* ***************************************************************************** */
//
// These should be part of the SV API
bool XS::AllSitesSame (const UTL::FloatM &var)
{
    if (var != UTL::UTL_VOID && var.Valid() && var.GetConfig() != UTL::SV_SCALAR_S)
    {
        int num_loaded_sites = 0;
        const UTL::SITE *loaded_sites = UTL_SiteInfo::GetLoadedSites (num_loaded_sites);
        double value = var[loaded_sites[0]];
        for (int siteIdx = 1; siteIdx < num_loaded_sites; siteIdx++) {
		double next_val = var[loaded_sites[siteIdx]];
                if ((next_val < (value * 0.999)) || (next_val > (value * 1.001)))
                    return false;
	}
    }
    return true;
}

double XS::GetScalarValue (const UTL::FloatM &var)
{
    if (var == UTL::UTL_VOID || !var.Valid())
        return TR_NO_FLOAT;

    if (var.GetDataConfig() == UTL::SV_SCALAR_S)
	return var.GetScalarValue();

    if (!AllSitesSame(var))
        return TR_NO_FLOAT;
    int num_loaded_sites = 0;
    const UTL::SITE *loaded_sites = UTL_SiteInfo::GetLoadedSites (num_loaded_sites);
    return var[loaded_sites[0]];
}
