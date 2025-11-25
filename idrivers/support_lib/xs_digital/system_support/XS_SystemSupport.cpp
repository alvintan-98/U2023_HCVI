// ***************************************************************************** 
// XS_SystemSupport.cpp
// System support drivers for XS digital.
// ***************************************************************************** 


#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

#ifndef TPA_TEST_CONTEXT_H
#include <tpa_test_context.h>
#endif

#ifndef MULTISITE_HXX
#endif

#include <ev_stored_state.h>

#ifndef BASE_OBJ_SUPPORT_H
#include <BaseObjSupport.h>
#endif


#ifndef XS_SYSTEM_SUPPORT_H
#include <XS_SystemSupport.h>
#endif

#ifndef OBJECT_BASE_H
#endif
#include "UnisonDriver.h"


#include <dev/UTL_ModelSupport.h>

#ifndef UTL_SYSTEM_SUPPORT_H
#include <dev/UTLSystemSupport.h>
#endif

#include <dev/UTLDigitalSupport.h>

#include <XS_Utilities.h>

// ---------------------------------------------------------------------------
// Static support methods
// ---------------------------------------------------------------------------

static void ConvertUtlSiteToPackedSiteInfo (const UTL::SITE *utl_sites_array, const int num_sites, ev_PackedSiteInfo &returnSites)
{
    returnSites.Reset ();
    if (utl_sites_array != NULL) {
        for (int ii = 0; ii < num_sites; ii++) {
            returnSites.AddSite (utl_sites_array[ii]);
        } // for (int ii = 0; ...)
    } // if (utl_sites_array != NULL)
} // ConvertUtlSiteToPackedSiteInfo ()

// ---------------------------------------------------------------------------

static int XS_SinglePinFilter = 0;
// ---------------------------------------------------------------------------
// Definition for class : XS_SystemSupport
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

void
XS_SystemSupport::UpdateLoadedSites ()
{
    if (cxt != NULL) {
        ev_PackedSiteInfo localLoadedSites;
        int num_loaded_sites = 0;
        const UTL::SITE *utl_loaded_sites_array = UTL_SiteInfo::GetLoadedSites (num_loaded_sites);
        ConvertUtlSiteToPackedSiteInfo (utl_loaded_sites_array, num_loaded_sites, localLoadedSites);
        cxt -> SetLoadedSites (localLoadedSites);
    } // if (cxt != NULL)
} // XS_SystemSupport::UpdateLoadedSites ()

// ---------------------------------------------------------------------------

void
XS_SystemSupport::UpdateActiveSites ()
{
    if (cxt != NULL) {
        ev_PackedSiteInfo localActiveSites;
        int num_active_sites = 0;
        const UTL::SITE *utl_active_sites_array = UTL_SiteInfo::GetActiveSites (num_active_sites);
        ConvertUtlSiteToPackedSiteInfo (utl_active_sites_array, num_active_sites, localActiveSites);
        cxt -> SetActiveSites (localActiveSites);
    } // if (cxt != NULL)
} // XS_SystemSupport::UpdateLoadedSites ()

// ---------------------------------------------------------------------------

extern void EVm_NotifyAdapterBoardChange (); // Defined in EVm_MSDI.cpp.

void
XS_SystemSupport::UpdatePinMap (utl_IPinML &pinML)
{
    const int iNumPins = pinML.GetNumPins ();
    if (iNumPins > 0) {
        // Clear the PinAttr cache, before adding per pin Attributes
        UTL_XS_InitSystemPinAttr ();
        IntS1D PinArray (iNumPins);
        IntS1D PinSiteTChArray (iNumPins);
        int *pPinArrayStart = NULL, *pPinArrayEnd = NULL;
        int *pPinSiteTChArrayStart = NULL, *pPinSiteTChArrayEnd = NULL;
        PinArray.GetPointers (pPinArrayStart, pPinArrayEnd);
        PinSiteTChArray.GetPointers (pPinSiteTChArrayStart, pPinSiteTChArrayEnd);
        // Step 1 : Update the PinAttr based on channel usage
        pinML.DisableInvalidPins ();
        for (SiteIter site_iter = LoadedSites.Begin (); !site_iter.End (); ++site_iter) {
          // Loaded sites per-site actions
          const UTL::SITE current_site = (*site_iter);
          // Iterator over pins for specified site
          for (utl_IPinMLIter siteIPinMlIter = pinML.Begin (current_site); !siteIPinMlIter.End (); siteIPinMlIter++) {
            int pin_pgid = (*siteIPinMlIter).GetPgid ();
            int tester_resource = (*siteIPinMlIter).GetResource ();
            // Update the pin attributes
#if 0
            UTL_XS_AddPinAttr (pin_pgid, tester_resource, (int)current_site);
#else
            UTL_XS_AddPinAttr (pin_pgid, evX_ResourceInstance( (ev_TesterResource)tester_resource ), (int)current_site);
#endif
          } // for (utl_IPinMLIter siteIPinMlIter = pinML.Begin (current_site); ...)
        } // for (SiteIter site_iter = LoadedSites.Begin (); ...)
        pinML.EnableInvalidPins ();
        // Step 2 : Recompute the System ChAttr, as well as send 16TCH/32TCH cache and download to TPA
        UTL_XS_UpdateSystemPinAttr ();
        // Step 3 : Now send the notification to the TPA driver for pin attribute updates
        if ((pPinArrayStart != NULL) && (pPinSiteTChArrayStart != NULL)) {
            pinML.DisableInvalidPins ();
            for (SiteIter site_iter = LoadedSites.Begin (); !site_iter.End (); ++site_iter) {
                // Loaded sites per-site actions
                const UTL::SITE current_site = (*site_iter);
                int num_valid_pins = 0;
                // Iterator over pins for specified site
                for (utl_IPinMLIter siteIPinMlIter = pinML.Begin (current_site); !siteIPinMlIter.End (); siteIPinMlIter++) {
                    int pin_pgid = (*siteIPinMlIter).GetPgid ();
                    pPinArrayStart[num_valid_pins] = pin_pgid;
                    int tester_resource = (*siteIPinMlIter).GetResource ();
                    pPinSiteTChArrayStart[num_valid_pins] = tester_resource;
                    num_valid_pins++;
                } // for (utl_IPinMLIter siteIPinMlIter = pinML.Begin (current_site); ...)
                if (num_valid_pins > 0) {
                    tr_pin_map (current_site, pPinArrayStart, num_valid_pins, pPinSiteTChArrayStart, num_valid_pins);
                } // if (num_valid_pins > 0)
            } // for (SiteIter site_iter = LoadedSites.Begin (); ...)
            pinML.EnableInvalidPins ();
        } // if ((pPinArrayStart != NULL) && ...)
        if (XS_SinglePinFilter != 0) {
            cxt -> PinGroup.DeallocGroup (XS_SinglePinFilter);
            XS_SinglePinFilter = 0;
        }
	// Notify the active AdapterBoard change to the DSP waveform definitions. Defined in EVm_MSDI.cpp.
        EVm_NotifyAdapterBoardChange();
    } // if (iNumPins > 0)
} // XS_SystemSupport::UpdatePinMap ()

// ---------------------------------------------------------------------------

// Update the TPA side for segment context change events
void
XS_SystemSupport::SegmentContextEvent (int event, unsigned int param)
{
    switch (event) {
        case UTL_ABORT_PATTERN_EVENT:
            evReg.Write (SWABORTPAT, 0, param);
            break;
        default:
            // Intentionally kept blank
            break;
    } // switch (event)
} // XS_SystemSupport::SegmentContextEvent ()

// ---------------------------------------------------------------------------

static int XS_FilterGroup = TR_NULL_GROUP;

void XS_SystemSupport::
SetPinFilter (int pgid)
{
    EV_ASSERT0 (cxt != NULL, "evR_PinFilter_driver: No context!");
    if (XS_FilterGroup != TR_NULL_GROUP) {     /* there is really a filter */
        (cxt->PinGroup.GetGroup(XS_FilterGroup)).ResetFilter();
        XS_FilterGroup = TR_NULL_GROUP;
    }

    if (EV_IsPin(pgid)) { /* valid pin number */
        TPASinglePinIterator Loop(pgid);
        if (Loop.Next() != TR_NULL_PIN) { /* there is something there */
            if (XS_SinglePinFilter == 0) { /* must allocate something for it */
                XS_SinglePinFilter = cxt->PinGroup.AllocGroup();
                (cxt->PinGroup.GetGroup(XS_SinglePinFilter)).Set((int) pgid, 0);
            }
            else
                (cxt->PinGroup.GetGroup(XS_SinglePinFilter)).SingleFilterUpdate (pgid);
            (cxt->PinGroup.GetGroup(XS_SinglePinFilter)).SetFilter();        /* set the filter */
            XS_FilterGroup = XS_SinglePinFilter;        /* store the last group # */
        } 
    }
    else {
        XS_VerifyPinGroup(pgid);
        if (EV_ValidGroup(pgid)) {
            (cxt->PinGroup.GetGroup(pgid)).SetFilter(); /* set the filter */
            XS_FilterGroup = pgid; /* store the last group # */
        }
    }
}

void XS_SystemSupport::
UnsetPinFilter ()
{
    if (XS_FilterGroup != TR_NULL_GROUP) {     /* there is really a filter */
        (cxt->PinGroup.GetGroup(XS_FilterGroup)).ResetFilter();
        XS_FilterGroup = TR_NULL_GROUP;
    }
}

// ---------------------------------------------------------------------------

void XS_SystemSupport::StartOfFlowNode()
{
                                                                        // set the active FlowNode ID
    unsigned int NodeID = UTLFlowNode::GetActiveFlowNodeID();
    if (NodeID == 0xFFFFFFFF)
        evReg.Write(SEGEN, 0, 0x1FFFF);
    else {
        if ((NodeID > 0) && (Current_SS_Open != NULL) && (evInStoredState() == TRUE))
            Current_SS_Open -> SetFlowNodeID (int32(NodeID));
        ev_conf.SetCurrentFlowNodeId (int32(NodeID));
    }
                                                                        // set the active Calibration ID
    unsigned int CalID = UTLFlowNode::GetActiveCalibrationID();
    if ((CalID < cxt -> FocusCal.Size()) && (cxt -> FocusCal.GetBFT(CalID) != NULL))
        cxt -> FocusCal.SetCal(CalID);
    else
        cxt -> FocusCal.SetCal(0);
}

// ---------------------------------------------------------------------------
