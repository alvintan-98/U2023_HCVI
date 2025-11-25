/*************************************************************************
* (c) Copyright 2002-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "WFCapture.hxx"
#include "GhostExec.hxx"
#include "Profiler/Region_Timer.hxx"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#undef TC
#include <boost/foreach.hpp>
#include <algorithm>

// some static maps that handle the WFC_Waveform structures per pgid
map<int, EVW_WFC_Waveform*> &EVW_WFCapture::
GetWFCHolder()
{
    static map<int, EVW_WFC_Waveform*> *wfc_holder = new map<int, EVW_WFC_Waveform*>();
    return *wfc_holder;
}

map<int, EVW_WFC_Waveform*> &EVW_WFCapture::
GetAnalogWFCHolder()
{
    static map<int, EVW_WFC_Waveform*> *analog_wfc_holder = new map<int, EVW_WFC_Waveform*>();
    return *analog_wfc_holder;
}

boolean EVW_WFCapture::
ExpandPins(ev_SiteNumber site)
{
    TR_DEBUG2(WF_CAPTURE, BIT_0, FALSE, "Entering EVW_WFCapture::ExpandPins() - this = %X %s", this, Id());

    boolean status = TRUE;

    for (int row = 0; row < NumRows(); row++)
    {
        if (GetRowEnable(row))
        {
            Expr *Pge = Rows[row]->GetPins();

            if ((Pge != NULL) && (Pge->GetIntValue() != TR_NULL_PIN))
            {
//                Row->SetPgid(Pge->GetPgid());
//                status = Row->SetPinArray(site, GetScopeEnable(row));
            }
            else
            {
//                Row->SetPgid(EV_Pgid::NIL);
//                Row->SetPinArray(site, GetScopeEnable(row));
                status = FALSE;
            }

//            TR_DEBUG2(WF_CAPTURE, BIT_0, FALSE, "Exiting EVW_WFCapture::ExpandPins() - pgid = %d, size = %d",
//                      (int)Row->GetPgid(), Row->GetNumPins());
            if (status == FALSE)
            {
                char error_string[1024];
                Expr *error_pins = GetPins(row);
                const char *pins_string = NULL;
                if (error_pins != NULL)
                {
                    pins_string = error_pins->GetString();
                }
                sprintf(error_string, "Unable to execute Waveform Capture.  The Pins Expression in row %d did not resolve.\n\t%s", row + 1, EV_NS(pins_string));
                tr_error_handler(EVERROR, WF_CAPTURE, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, error_string);
            }
        }
    }
    return (status);
}


//
// Get PinML from expression and filter out pins which are not in the current
// concurrent test context.
bool
ExpandPinsFor (Expr *ee, EVW_WFDataLog *dl, UTL::PinML& pins)
{
    Region_Timer rt( "EVW_WFCapture::ExpandPinsForScope ()", __FILE__, __LINE__, 0 );
    TR_DEBUG0 (WF_CAPTURE, BIT_0, FALSE, "Entering ExpandPinsForScope()");

    bool status = true;
    if (ee != NULL) {
	EV_Pgid temp_pgid = ee -> GetPgid ();

	if (temp_pgid.IsGroup ()) {
            int num_temp_pins = 0;
            int *temp_pins_list = temp_pgid.GetPinList (num_temp_pins);
            for (int ii = 0; ii < num_temp_pins; ii++)
            {
                if ( WFCCTestIsPinInContext((EV_Pgid)temp_pins_list[ii]) )
                    pins += UTL_GetPinMFromPgid(temp_pins_list[ii]);
            }
	}
	else if (temp_pgid.IsPin ()) {
	    if ( WFCCTestIsPinInContext(temp_pgid) ) {
                    pins += UTL_GetPinMFromPgid(temp_pgid);
	    }
	}
        else
        {
            status = false;
            tr_error_handler (ERR_NO_LOG, WF_CAPTURE, ERR_TR, "WFC_NO_PINS", 0, __FILE__, __LINE__);
        }
    }
    return status;
}

bool EVW_WFCapture::
CheckRowParams ()
{
    bool rval = true;
    int num_rows = NumRows ();
    for (int row = 0; row < num_rows; row++) {
        if (!GetRowEnable (row))
            continue;

        if (GetScopeEnable(row))
        {
            Expr *scopeLow = GetScopeLowLevel(row); 
            if (!scopeLow || scopeLow->GetFundementalType() != EXPR_REAL || (scopeLow->GetValue() == TR_NO_FLOAT))
            {
                ostringstream errMsg;
                errMsg << "Waveform capture object " << EV_NS(GetName()) << " Row:" << row << " is enabled for";
                errMsg << " scope mode, but does not have a valid low level expression.";
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                rval = false;
            }
            Expr *scopeHigh = GetScopeHighLevel(row); 
            if (!scopeHigh || scopeHigh->GetFundementalType() != EXPR_REAL || (scopeHigh->GetValue() == TR_NO_FLOAT))
            {
                ostringstream errMsg;
                errMsg << "Waveform capture object " << EV_NS(GetName()) << " Row:" << row << " is enabled for";
                errMsg << " scope mode, but does not have a valid high level expression.";
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                rval = false;
            }
        }
    }
    return rval;
}

/* ***************************************************************************** */
int 
EVW_WFCapture::GetPartnerPgid (int pgid, bool &isPrimary)
{
    // the tester bus resource item should tell us the partner pin and whether the pin is
    // the primary of the pair or the secondary.
    utl_PinSRec pinRec = UTL_GetPinRecFromPgid(pgid, ((UTL::SITE)EV_CURTP->GetDisplayableSite()));
    const LTXC::Core::ResourceItem& resourceItem = pinRec.GetTesterBusResourceItem();
    const std::set<std::string>& isPrimaryStringSet = resourceItem.getAttribute("pinIsPrimary");
    const std::set<std::string>& partnerPinStringSet = resourceItem.getAttribute("partnerPin");
    if (!isPrimaryStringSet.empty() && !partnerPinStringSet.empty())
    {
        isPrimary = (*(isPrimaryStringSet.begin()) == "true");
        string partnerPinString = *(partnerPinStringSet.begin());
        bool valid = false;
        // lookup partner resource by name
        LTXC::Core::Resource partnerResource(partnerPinString, &valid); 
        if (valid && !partnerResource.empty())
        {
            const LTXC::Core::ResourceItem& partnerResourceItem = partnerResource.getFirstResourceItem();
            string pinAndSiteName = partnerResourceItem.getName();          // this string is in the form pinName.site#
            string pinName = pinAndSiteName.substr(0, pinAndSiteName.find("."));   // strip off the site#
            if (!pinName.empty())
            {
                UTL::PinM pin(pinName.c_str());                             // make a PinM initialized to the name of the pin
                if (pin.Valid())
                    return UTL_GetPgidFromPinM(pin);                        // get the Pgid from the PinM
            }       
        }
    }
    return (-1);
}

/* ***************************************************************************** */
int 
EVW_WFCapture::GetMuxPartnerPgid (int pgid, bool &isPrimary)
{
    // Use below block of code going forward to get the mux partner pgids. 
    std::vector<UTL::PinM> partnerPinsVector;
    UTL::PinM masterPin;
    
    WFCGetMuxPartnerPins(UTL_GetPinMFromPgid(pgid), (UTL::SITE)EV_CURTP->GetDisplayableSite(), partnerPinsVector, masterPin);
    if (!partnerPinsVector.empty()) 
    {
        isPrimary = (pgid == UTL_GetPgidFromPinM(masterPin)) ? true : false;
	for (int ii = 0; ii < partnerPinsVector.size() ; ++ii) {
	    int partnerPgid = UTL_GetPgidFromPinM(partnerPinsVector[ii]);
	    if (partnerPgid != pgid)
	        return (partnerPgid);	
	}	
    }
    else 
    {
        // This block of code to get mux partner pgids has been deprecated.
        // the tester bus resource item should tell us the partner pin and whether the pin is
        // the primary of the pair or the secondary.
        utl_PinSRec pinRec = UTL_GetPinRecFromPgid(pgid, ((UTL::SITE)EV_CURTP->GetDisplayableSite()));
        const LTXC::Core::ResourceItem& resourceItem = pinRec.GetTesterBusResourceItem();
        const std::set<std::string>& isPrimaryStringSet = resourceItem.getAttribute("pinIsPrimary");
        const std::set<std::string>& partnerPinStringSet = resourceItem.getAttribute("partnerPin");
        if (!isPrimaryStringSet.empty() && !partnerPinStringSet.empty())
        {
            isPrimary = (*(isPrimaryStringSet.begin()) == "true");
            string partnerPinString = *(partnerPinStringSet.begin());
            bool valid = false;
            // lookup partner resource by name
            LTXC::Core::Resource partnerResource(partnerPinString, &valid); 
            if (valid && !partnerResource.empty())
            {
                const LTXC::Core::ResourceItem& partnerResourceItem = partnerResource.getFirstResourceItem();
                string pinAndSiteName = partnerResourceItem.getName();          // this string is in the form pinName.site#
                string pinName = pinAndSiteName.substr(0, pinAndSiteName.find("."));   // strip off the site#
                if (!pinName.empty())
                {
                    UTL::PinM pin(pinName.c_str());                             // make a PinM initialized to the name of the pin
                    if (pin.Valid())
                        return UTL_GetPgidFromPinM(pin);                        // get the Pgid from the PinM
                }       
            }
        }
    }
    return (-1);
}

int 
EVW_WFCapture::GetDiffPartnerPgid (int pgid, bool &isPrimary)
{
    // the tester bus resource item should tell us the partner pin and whether the pin is
    // the primary of the pair or the secondary.
    utl_PinSRec pinRec = UTL_GetPinRecFromPgid(pgid, ((UTL::SITE)EV_CURTP->GetDisplayableSite()));
    const LTXC::Core::ResourceItem& resourceItem = pinRec.GetTesterBusResourceItem();
    const std::set<std::string>& isPrimaryStringSet = resourceItem.getAttribute("pinIsPrimary");
    const std::set<std::string>& partnerPinStringSet = resourceItem.getAttribute("partnerPin");
    if (!isPrimaryStringSet.empty() && !partnerPinStringSet.empty())
    {
        isPrimary = (*(isPrimaryStringSet.begin()) == "true");
        string partnerPinString = *(partnerPinStringSet.begin());
        bool valid = false;
        // lookup partner resource by name
        LTXC::Core::Resource partnerResource(partnerPinString, &valid); 
        if (valid && !partnerResource.empty())
        {
            const LTXC::Core::ResourceItem& partnerResourceItem = partnerResource.getFirstResourceItem();
            string pinAndSiteName = partnerResourceItem.getName();          // this string is in the form pinName.site#
            string pinName = pinAndSiteName.substr(0, pinAndSiteName.find("."));   // strip off the site#
            if (!pinName.empty())
            {
                UTL::PinM pin(pinName.c_str());                             // make a PinM initialized to the name of the pin
                if (pin.Valid())
                    return UTL_GetPgidFromPinM(pin);                        // get the Pgid from the PinM
            }       
        }
    }
    return (-1);
}

int EVW_WFCapture::
GetRowIndexForPin(int pinPgid)
{
    //
    // Get all pins from all enabled rows.
    int num_rows = NumRows();
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        EVw_WFCaptureRowPtr &Row = Rows[row_index];
        if (GetRowEnable(row_index))
        {
            Expr *Pge = Rows[row_index]->GetPins();
            if (Pge && Pge->GetFundementalType() == EXPR_PIN)
            {
                EV_Pgid rowPgid = Pge->GetPgid(); 
                if (rowPgid.ElementOf(pinPgid))
                    return row_index;
            }
        }
    }
    // didn't find it, maybe it's a partner pin of another?
    bool isPrimary;
    int partnerPgid = GetMuxPartnerPgid (pinPgid, isPrimary);
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        EVw_WFCaptureRowPtr &Row = Rows[row_index];
        if (GetRowEnable(row_index))
        {
            Expr *Pge = Rows[row_index]->GetPins();
            if (Pge && Pge->GetFundementalType() == EXPR_PIN)
            {
                EV_Pgid rowPgid = Pge->GetPgid(); 
                if (rowPgid.ElementOf(partnerPgid))
                    return row_index;
            }
        }
    }
    // didn't find it, maybe it's a partner pin of another?
    partnerPgid = GetDiffPartnerPgid (pinPgid, isPrimary);
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        EVw_WFCaptureRowPtr &Row = Rows[row_index];
        if (GetRowEnable(row_index))
        {
            Expr *Pge = Rows[row_index]->GetPins();
            if (Pge && Pge->GetFundementalType() == EXPR_PIN)
            {
                EV_Pgid rowPgid = Pge->GetPgid(); 
                if (rowPgid.ElementOf(partnerPgid))
                    return row_index;
            }
        }
    }    
    return -1;
}

//
// Get the list of pins defined by the digital capture
EV_Pgid EVW_WFCapture::
GetWFCapturePins(int slice)
{
    EV_Clocking *clocking = (LocPatSetup ? LocPatSetup->GetClockingControl() : 0);
    EV_Pgid pgid = EV_CURTP->ev_GetCachedPgid(); // get temporary pgid
    //
    // Get all pins from all enabled rows.
    int num_rows = NumRows();
    for (int row_index = 0; row_index < num_rows; row_index++)
    {
        const vector<int> &rowPins = GetRowPins(row_index);
        for (vector<int>::const_iterator rowPinsIter = rowPins.begin(); rowPinsIter != rowPins.end(); rowPinsIter++)
        {
            if (slice == -1 || clocking && slice == clocking->GetSliceIndexForPin(*rowPinsIter))
                pgid += EV_Pgid(*rowPinsIter); 
        }
    }
    return (pgid);
}

//
// Take the passed in pgid and add in the other half of a mux/diff pair.
EV_Pgid EVW_WFCapture::
AddPartnerPins(EV_Pgid pgid)
{
    EVO_PatSetup* patsetup = EV_CURTP->GetActivePatSetup();
    if (!patsetup)
        return pgid;

    // iterator over the passed in pgid and search for partner pins which are not in the pgid already.
    int pinsize = 0;
    int* pinlist = pgid.GetPinList(pinsize);
    std::vector<int> extra_pins;
    for (int pinIdx = 0; pinIdx < pinsize; pinIdx++)
    {
        int pin = pinlist[pinIdx];

        // see if this pin has mux or differential defined
        int row_index = -1, sub_row_index = -1;
        const EVM_PinModesRow *row = NULL;
        if (patsetup->FindPinModesRow(pin, row_index, sub_row_index) &&
            (row = patsetup->GetPinModesRow(row_index, sub_row_index)) != NULL)
        {
            evPM_pin_mux_t mux = row->GetMux();
            evPM_pin_diff_t diff = row->GetDiff();
            if (mux == EVPM_MuxDualPin || mux == EVPM_MuxQuadPin)               
            {
                bool isMuxEvenChannel;
                int muxpartner_pgid = EVW_WFCapture::GetMuxPartnerPgid(pin, isMuxEvenChannel); // get the partner for this pin in the pgid
                int *pinListOffset = std::find(pinlist, pinlist + pinsize, muxpartner_pgid); // search for the partner in the pin list
                if (pinListOffset == pinlist + pinsize) // this partner_pgid was not found in the pin list.
                    extra_pins.push_back(muxpartner_pgid);               // add it to the list of pins to be added to the original pin list
            }
            if (diff == EVPM_DiffIn || diff == EVPM_DiffOut || diff == EVPM_DiffBidirect)
            {
                bool isDiffEvenChannel;
                int diffpartner_pgid = EVW_WFCapture::GetDiffPartnerPgid(pin, isDiffEvenChannel); // get the partner for this pin in the pgid
                int *pinListOffset = std::find(pinlist, pinlist + pinsize, diffpartner_pgid); // search for the partner in the pin list
                if (pinListOffset == pinlist + pinsize) // this partner_pgid was not found in the pin list.
                    extra_pins.push_back(diffpartner_pgid);               // add it to the list of pins to be added to the original pin list
            }
        }
    }
    
    if (!extra_pins.empty())
    {   // we have some partners to be added to the list
        EV_Pgid new_pgid = EV_CURTP->ev_GetCachedPgid(); // get temporary pgid
        new_pgid += pgid; // add in the original list
        // add in the extra pins
        for (std::vector<int>::const_iterator extra_pins_iterator = extra_pins.begin(); extra_pins_iterator != extra_pins.end(); extra_pins_iterator++)
            new_pgid += EV_Pgid(*extra_pins_iterator);
        return new_pgid;
    }
    return pgid;
}

const vector<int> &EVW_WFCapture::
GetRowPins(int row_index) const
{
    static vector<int> rval;
    rval.clear();

    int site = EV_CURTP->GetDisplayableSite();
    if (GetRowEnable(row_index))
    {
        const EVw_WFCaptureRowPtr &Row = Rows[row_index];
        const Expr *Pge = Rows[row_index]->GetPins();
        EV_Pgid rowPgid;
        if (Pge && Pge->GetFundementalType() == EXPR_PIN)
            rowPgid = Pge->GetPgid();

        if (!rowPgid.Valid())
            return rval;

        int num_pins = 0; 
        int *rowPins = rowPgid.GetPinList(num_pins);
        for (int pin = 0; pin < num_pins; pin++)
        {
            EV_Pgid pinId = rowPins[pin];
            // ensure the pin is in the current concurrent test context
            if (!WFCCTestIsPinInContext(pinId))
                continue;
            // filter out null pins
            if (pinId.GetPinType() == NULL_PIN)
                continue;
            rval.push_back ((int)pinId);
        }
    }
    return rval;
}

bool EVw_WFCaptureGlobalCache::
CopyParams (const EVw_WFCaptureGlobal& global)
{
    EVO_PatSetup* patsetup = EV_CURTP->GetActivePatSetup();
    if (!patsetup) return false;
    EV_Clocking *clocking = patsetup->GetClockingControl(); 

    const int captureMaxCycles = 1000000; // shouldn't matter, just insurance
    const int captureMaxVsteps = 63;
    const int captureMinVsteps = 2;

    bool rval = true;
    Expr* startExpr = global.GetStart();
    Expr* stopExpr = global.GetStop();
    Expr* voltageStepsExpr = global.GetVoltageSteps();
    Expr* resolutionExpr = global.GetResolution();

    // initialize stuff
    Start.count = -1;
    Stop.count = -1;
    Start.plid = EV_Plid::NULL_PLID;
    Stop.plid = EV_Plid::NULL_PLID;
    if (!startExpr || !stopExpr)
        return false;

    startExpr -> GetValue(); // force an evaluate, so that we can get the type
    stopExpr -> GetValue();

    // set the start / stop - plid / count based on what is in the user expression params
    if (startExpr->GetFundementalType () == EXPR_PAT_LABEL)
        Start.plid = startExpr->GetPlid ();
    else if (startExpr->IsIntegerScalar())
    {
        Start.count = startExpr->GetIntValue();
        if (Start.count < 1)
            Start.count = 1;
    }
    else
    {
        ostringstream errMsg;
        errMsg << "Waveform Capture start expression:\"" << startExpr->GetString() << "\" is not valid.";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        return false;
    }

    if (stopExpr->GetFundementalType () == EXPR_PAT_LABEL)
        Stop.plid = stopExpr->GetPlid ();
    else if (stopExpr->IsIntegerScalar())
        Stop.count = stopExpr->GetIntValue();
    else
    {
        ostringstream errMsg;
        errMsg << "Waveform Capture stop expression:\"" << stopExpr->GetString() << "\" is not valid.";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        return false;
    }

    //
    // now use the simulator to get start and stop counts and times.
    // we need these values to pass to the drivers.
    UTLDigitalSlice referenceSlice = clocking->GetDigitalSlice(clocking->GetReferenceSliceIndex());
    EV_VSegData startData, stopData;
    EVO_PatSetup *pat_setup = EV_CURTP->GetActivePatSetup();
    if (pat_setup == NULL) return false;

    if (Start.plid.Valid())
    {   // the system enforces global labels being on a frame boundary
        if (pat_setup->GetSegmentInfo (referenceSlice, Start.plid, startData) == FALSE)
        {
            ostringstream errMsg;
            errMsg << "Waveform Capture error with start label: ";
            if (startData.DataStatus & EVP_SegError)
            {
                if (startData.DataStatus & EVP_BeyondEndOfData)
                    errMsg << "start label:\"" << EV_NS(Start.plid.LabelName()) << "\" was not found."; 
                else
                    errMsg << "pattern simulation error: " << startData.GetErrorString();
            }
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
            return false;
        }
    }
    else
    {   // start count might need to be moved back to the start of the frame
        int startCount = ConvertToSlice (referenceSlice, Start.count, false);
        if (pat_setup->GetSegmentInfo (referenceSlice, startCount, startData) == FALSE)
        {
            ostringstream errMsg;
            errMsg << "Waveform Capture error: ";
            if (startData.DataStatus & EVP_SegError)
            {
                if (startData.DataStatus & EVP_BeyondEndOfData)
                    errMsg << "start count " << startCount << " was not found."; 
                else
                    errMsg << "pattern simulation error: " << startData.GetErrorString();
            }
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
            return false;
        }
    }
    m_startCycle = startData.GetCount();
    m_startTime = startData.GetStartTic();

    if (Stop.plid.Valid())
    {   // this is weird, but get the count from the label and then advance that
        // count to the end of the frame and GetSegmentInfo on that count.   
        if (pat_setup->GetSegmentInfo (referenceSlice, Stop.plid, stopData) == FALSE)
        {
            if (stopData.DataStatus & EVP_SegError)
            {
                if (!(stopData.DataStatus & EVP_BeyondEndOfData))
                {
                    ostringstream errMsg;
                    errMsg << "Waveform Capture error with stop label: " << stopData.GetErrorString();
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
                    return false;
                }
            }
        }
        int stopCount = ConvertToSlice (referenceSlice, stopData.GetCount(), true);
        pat_setup->GetSegmentInfo (referenceSlice, stopCount, stopData);
    }
    else
    {   // stop count might need to be moved ahead to the end of the frame
        int stopCount = ConvertToSlice (referenceSlice, m_startCycle + Stop.count - 1, true);
        if (pat_setup->GetSegmentInfo (referenceSlice, stopCount, stopData) == FALSE)
        {
            if (stopData.DataStatus & EVP_SegError)
            {
                if (!(stopData.DataStatus & EVP_BeyondEndOfData))
                {
                    ostringstream errMsg;
                    errMsg << "Waveform Capture error with stop count: " << stopData.GetErrorString();
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
                    return false;
                }
            }
        }
    }
    m_stopCycle = stopData.GetCount();
    m_stopTime = stopData.GetEndTic();

    if ((m_stopCycle - m_startCycle) > captureMaxCycles)
    {
        ostringstream errMsg;
        errMsg << "Waveform Capture error: ";
        errMsg << " capture exceeds max number of cycles: " << captureMaxCycles;
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }

    Resolution = resolutionExpr ? resolutionExpr->GetValue() : TR_NO_FLOAT;
    VoltageSteps = voltageStepsExpr ? voltageStepsExpr->GetIntValue() : TR_NO_INT;
    if (VoltageSteps >= captureMaxVsteps)
    {
        ostringstream errMsg;
        errMsg << "Waveform Capture error: " << VoltageSteps;
        errMsg << " exceeds max number of " << (captureMaxVsteps-1) << " voltage steps.";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    if (VoltageSteps < captureMinVsteps)
    {
        ostringstream errMsg;
        errMsg << "Waveform Capture error: " << VoltageSteps;
        errMsg << " is less than the minimum number of " << captureMinVsteps << " voltage steps.";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str(), 0, __FILE__, __LINE__);
        rval = false;
    }
    // only do this for the reference slice for now.
    int64 minPer = 0, maxPer = 0;
    if (pat_setup->GetSegmentPeriodInfo (referenceSlice, minPer, maxPer) == 0)
        SetMaxPeriod (referenceSlice, WFCTicksToTime(maxPer));

    return (rval); 
}


//
// Sort the output streams so that pins within slices are grouped together
boolean EVW_WFCapture::
SortPins()
{
    boolean status = TRUE;

    EV_Clocking *clocking = LocPatSetup->GetClockingControl();

    vector<int> sliceIndexForRow;
    //
    // Get all pins from all enabled rows.
    int num_rows = NumRows();
    vector<vector<int> > pinsPerRow(num_rows);
    for (int row_index = 0; row_index < num_rows; row_index++)
        pinsPerRow[row_index] = GetRowPins(row_index);

    if (!LocDL)
        return (FALSE);
    //
    // Generate the list of header streams needed
    unsigned32 SegmentBits = 0;
    vector<int> SliceIndexForHeaderRow;
    for (int rowIdx = 0; rowIdx < pinsPerRow.size(); rowIdx++)
    {
        int rowSize = pinsPerRow[rowIdx].size();
        for (int pinIdx = 0; pinIdx < rowSize; pinIdx++)
        {
            int pgid = pinsPerRow[rowIdx][pinIdx];
            int sliceIndex = clocking->GetSliceIndexForPin(pgid);
            if (sliceIndex != -1)
            {
                if (!(SegmentBits & (1 << sliceIndex)) &&
                    (CacheGlobal.GetSliceHandle(sliceIndex) == WF_NULL_STREAM_HDL))
                {
                    SegmentBits |= (1 << sliceIndex);
                    SliceIndexForHeaderRow.push_back(sliceIndex);
                }
            }

        }
    }

    //
    // Now create the streams
    vector<EV_Pgid> Pgids;
    vector<unsigned32> RowDatas;
    vector<EVW_WFCStreamType> Stypes;
    //
    // Generate entries for header streams
    int ii = 0;
    int TotalHeaders = SliceIndexForHeaderRow.size();
    for (ii = 0; ii < TotalHeaders; ii++)
    {
        Pgids.push_back(SliceIndexForHeaderRow[ii]);
        RowDatas.push_back(0);
        Stypes.push_back(EVW_WFCHeader);
    }

    //
    // Generate entries for Drive / Response / Scope streams
    for (int rowIdx = 0; rowIdx < pinsPerRow.size(); rowIdx++)
    {
        int rowSize = pinsPerRow[rowIdx].size();
        for (int pinIdx = 0; pinIdx < rowSize; pinIdx++)
        {
            int pgid = pinsPerRow[rowIdx][pinIdx];

            boolean DriveEnable = GetDriveEnable(rowIdx);
            boolean ResponseEnable = GetResponseEnable(rowIdx);
            boolean ScopeEnable = GetScopeEnable(rowIdx);

            int sliceIndex = clocking->GetSliceIndexForPin(pgid);
            if (sliceIndex == -1)
                continue;

            if (DriveEnable)
            {
                if (LocDL->GetStream(pgid, EVW_WFCDrive) == WF_NULL_STREAM_HDL)
                {
                    Pgids.push_back(pgid);
                    RowDatas.push_back(GetRowDataWord(rowIdx));
                    Stypes.push_back(EVW_WFCDrive);
                }
                if (LocDL->GetStream(pgid, EVW_WFCCompare) == WF_NULL_STREAM_HDL)
                {
                    Pgids.push_back(pgid);
                    RowDatas.push_back(GetRowDataWord(rowIdx));
                    Stypes.push_back(EVW_WFCCompare);
                }
            }
            if (ResponseEnable)
            {
                if (LocDL->GetStream(pgid, EVW_WFCResponse) == WF_NULL_STREAM_HDL)
                {
                    Pgids.push_back(pgid);
                    RowDatas.push_back(GetRowDataWord(rowIdx));
                    Stypes.push_back(EVW_WFCResponse);
                }
            }
            if (ScopeEnable)
            {
                if (LocDL->GetStream(pgid, EVW_WFCAnalogWaveform) == WF_NULL_STREAM_HDL)
                {
                    Pgids.push_back(pgid);
                    RowDatas.push_back(GetRowDataWord(rowIdx));
                    Stypes.push_back(EVW_WFCAnalogWaveform);
                }
            }
        }
    }
    // Now create the streams
    if (!Pgids.empty())
        LocDL->AddStreams(Pgids.size(), &(Pgids.front()), &(Stypes.front()), NULL, &(RowDatas.front()), FALSE);

    // Update the cache with the handles of the generated streams
    for (ii = 0; ii < TotalHeaders; ii++)
    {
        EVW_WFStreamHdl HeaderHandle = LocDL->GetStream(SliceIndexForHeaderRow[ii], EVW_WFCHeader);
        LocDL->SetHeaderHandle(HeaderHandle, HeaderHandle);
        CacheGlobal.SetSliceHandle(SliceIndexForHeaderRow[ii], HeaderHandle);
    }

    // Update the cache with the handles of the generated streams
    int row_num = 0;
    boolean new_row = FALSE;
    for (int rowIdx = 0; rowIdx < pinsPerRow.size(); rowIdx++)
    {
        int rowSize = pinsPerRow[rowIdx].size();
        for (int pinIdx = 0; pinIdx < rowSize; pinIdx++)
        {
            int pgid = pinsPerRow[rowIdx][pinIdx];

            boolean DriveEnable = GetDriveEnable(rowIdx);
            boolean ResponseEnable = GetResponseEnable(rowIdx);
            boolean ScopeEnable = GetScopeEnable(rowIdx);

            int sliceIndex = clocking->GetSliceIndexForPin(pgid);
            if (sliceIndex == -1)
                continue;

            EVW_WFStreamHdl HeaderHandle = LocDL->GetStream(sliceIndex, EVW_WFCHeader);
            if (DriveEnable)
            {
                EVW_WFStreamHdl driveHandle = LocDL->GetStream(pgid, EVW_WFCDrive);
                LocDL->SetHeaderHandle(driveHandle, HeaderHandle);
                EVW_WFStreamHdl compareHandle = LocDL->GetStream(pgid, EVW_WFCCompare);
                LocDL->SetHeaderHandle(compareHandle, HeaderHandle);
            }
            if (ResponseEnable)
                LocDL->SetHeaderHandle(LocDL->GetStream(pgid, EVW_WFCResponse), HeaderHandle);

            boolean scope_pin = FALSE;
            if (ScopeEnable)
                LocDL->SetHeaderHandle(LocDL->GetStream(pgid, EVW_WFCAnalogWaveform), HeaderHandle);
        }
    }
    // Now set the display rows for the streams
    int displayRow = 0;
    map<int, int> setupRowToDisplayRowMap;
    set<int> allocatedHandles; // track the handles that have been allocated rows already
    for (int headerRow = 0; headerRow < TotalHeaders; headerRow++)
    {
        int sliceIndex = SliceIndexForHeaderRow[headerRow];
        // We are not allocating a display row for for headers, they will be handled as
        // a special case in the capture tool.
        for (int rowIdx = 0; rowIdx < pinsPerRow.size(); rowIdx++)
        {
            int rowSize = pinsPerRow[rowIdx].size();
            for (int pinIdx = 0; pinIdx < rowSize; pinIdx++)
            {
                int pgid = pinsPerRow[rowIdx][pinIdx];
                if (sliceIndex != clocking->GetSliceIndexForPin(pgid))
                    continue;

                int rowIdx = GetRowIndexForPin(pgid);

                EVw_WFCaptureRowPtr& Row = Rows[rowIdx];
                boolean bus = Row->GetBusEnable();
                bool mergeAll = (Row->GetMergeRows() == EVW_Merge_All);
                bool mergeDC = (Row->GetMergeRows() == EVW_Merge_DriveCompare);
                bool mergeDR = (Row->GetMergeRows() == EVW_Merge_DriveResponse);
                bool mergeCR = (Row->GetMergeRows() == EVW_Merge_CompareResponse);

                int allRow = -1;
                int driveRow = -1;
                int compareRow = -1;
                int responseRow = -1;
                int scopeRow = -1;
                bool newBusRow = FALSE;
                if (bus)
                {
                    map<int, int>::iterator setupRowToDisplayRowMapIter = setupRowToDisplayRowMap.find(rowIdx);
                    if (setupRowToDisplayRowMapIter == setupRowToDisplayRowMap.end())
                    {
                        setupRowToDisplayRowMap[rowIdx] = displayRow++;
                        newBusRow = TRUE;
                    }
                }
                EVW_WFStreamHdl driveHandle = LocDL->GetStream(pgid, EVW_WFCDrive);
                if (driveHandle != WF_NULL_STREAM_HDL &&
                    allocatedHandles.find(driveHandle) == allocatedHandles.end())
                {
                    if (bus)
                    {
                        LocDL->ShowStream(setupRowToDisplayRowMap[rowIdx], driveHandle, newBusRow);
                        newBusRow = FALSE;
                    }
                    else
                    {
                        allRow = driveRow = displayRow++;
                        LocDL->ShowStream(driveRow, driveHandle, TRUE);
                    }
                    allocatedHandles.insert(driveHandle);
                }

                EVW_WFStreamHdl compareHandle = LocDL->GetStream(pgid, EVW_WFCCompare);
                if (compareHandle != WF_NULL_STREAM_HDL &&
                    allocatedHandles.find(compareHandle) == allocatedHandles.end())
                {
                    if (bus)
                    {
                        LocDL->ShowStream(setupRowToDisplayRowMap[rowIdx], compareHandle, newBusRow);
                        newBusRow = FALSE;
                    }
                    else
                    {
                        int oldDisplayRow = displayRow;
                        allRow = compareRow = (mergeAll && allRow != -1) ? allRow :
                            (mergeDC && driveRow != -1) ? driveRow :
                            displayRow++;
                        LocDL->ShowStream(compareRow, compareHandle, displayRow != oldDisplayRow);
                    }
                    allocatedHandles.insert(compareHandle);
                }

                EVW_WFStreamHdl responseHandle = LocDL->GetStream(pgid, EVW_WFCResponse);
                if (responseHandle != WF_NULL_STREAM_HDL &&
                    allocatedHandles.find(responseHandle) == allocatedHandles.end())
                {
                    if (bus)
                    {
                        LocDL->ShowStream(setupRowToDisplayRowMap[rowIdx], responseHandle, newBusRow);
                        newBusRow = FALSE;
                    }
                    else
                    {
                        int oldDisplayRow = displayRow;
                        allRow = responseRow = (mergeAll && allRow != -1) ? allRow :
                            (mergeDR && driveRow != -1) ? driveRow :
                            (mergeCR && compareRow != -1) ? compareRow :
                            displayRow++;
                        LocDL->ShowStream(responseRow, responseHandle, displayRow != oldDisplayRow);
                    }
                    allocatedHandles.insert(responseHandle);
                }

                EVW_WFStreamHdl scopeHandle = LocDL->GetStream(pgid, EVW_WFCAnalogWaveform);
                if (scopeHandle != WF_NULL_STREAM_HDL &&
                    allocatedHandles.find(scopeHandle) == allocatedHandles.end())
                {
                    if (bus)
                    {
                        LocDL->ShowStream(setupRowToDisplayRowMap[rowIdx], scopeHandle, newBusRow);
                        newBusRow = FALSE;
                    }
                    else
                    {
                        int oldDisplayRow = displayRow;
                        scopeRow = (mergeAll && driveRow != -1) ? driveRow : displayRow++;
                        LocDL->ShowStream(scopeRow, scopeHandle, displayRow != oldDisplayRow);
                    }
                    allocatedHandles.insert(scopeHandle);
                }
            }
        }
    }
    
    if (TR_DEBUG(WF_CAPTURE, BIT_4, FALSE))
    {
        int TotalHeaders = SliceIndexForHeaderRow.size();
        for (ii = 0; ii < TotalHeaders; ii++)
        {
            TR_DEBUG3(WF_CAPTURE, BIT_4, 0, " Header %d vseg %d @ row %d",
                      ii, SliceIndexForHeaderRow[ii], LocDL->GetStream(SliceIndexForHeaderRow[ii], EVW_WFCHeader));
        }
        for (int rowIdx = 0; rowIdx < pinsPerRow.size(); rowIdx++)
        {
            int rowSize = pinsPerRow[rowIdx].size();
            for (int pinIdx = 0; pinIdx < rowSize; pinIdx++)
            {
                int pgid = pinsPerRow[rowIdx][pinIdx];

                TR_DEBUG4(WF_CAPTURE, BIT_4, 0, " PatternLog Pin %3d (%s) @ drive row %d - compare row %d",
                          ii, EV_Pgid(pgid).GetName(), LocDL->GetStream(pgid, EVW_WFCDrive),
                          LocDL->GetStream(pgid, EVW_WFCCompare));
                
                TR_DEBUG3(WF_CAPTURE, BIT_4, 0, " ResponseLog Pin %3d (%s) @ row %d",
                          ii, EV_Pgid(pgid).GetName(), LocDL->GetStream(pgid, EVW_WFCResponse));
                
                TR_DEBUG3(WF_CAPTURE, BIT_4, 0, " ScopeLog Pin %3d (%s) @ row %d",
                          ii, EV_Pgid(pgid).GetName(), LocDL->GetStream(pgid, EVW_WFCAnalogWaveform));
            }
        }
    }
    return (status);
}


/* ***************************************************************************** */

EVw_row_data::
EVw_row_data ()
{
    word = 0;
    data.DriveEnable = 1;
    data.ResponseEnable = 1;
}

/* ***************************************************************************** */

void EVw_WFCaptureGlobalCache::
SetSliceHandle (int index, int value)
{
    m_sliceHandleLookup[index] = value;
}

int EVw_WFCaptureGlobalCache::
GetSliceHandle (int index) const
{
    if (index >= 0 && index <= m_sliceHandleLookup.LargestDefined())
	return (m_sliceHandleLookup[index]); 
    return -1;
}

/* ***************************************************************************** */

EVw_WFCaptureRow::
EVw_WFCaptureRow () : BaseSharedObject (), RowData ()
{
    TR_DEBUG1 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::EVw_WFCaptureRow () - this=%s", Id ());

    Expr *ee = NULL;

    ee = new (BASE_SHARED_SHMINFO) Expr ();
    ee -> FixType (EXPR_PIN);
    Pins = *ee;

    ee = new (BASE_SHARED_SHMINFO) Expr ();
    ResponseVOL = *ee;

    ee = new (BASE_SHARED_SHMINFO) Expr ();
    ResponseVOH = *ee;

    ee = new (BASE_SHARED_SHMINFO) Expr ();
    ee -> FixType ("V");
    ScopeLowLevel = *ee;

    ee = new (BASE_SHARED_SHMINFO) Expr ();
    ee -> FixType ("V");
    ScopeHighLevel = *ee;

    TR_DEBUG1 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureRow::EVw_WFCaptureRow () - this=%s", Id ());
}

EVw_WFCaptureRow::
EVw_WFCaptureRow (const EVw_WFCaptureRow &other) : BaseSharedObject ()
{
    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::EVw_WFCaptureRow (other = %s) - this=%s", other.Id (), Id ());

    *this = other;

    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureRow::EVw_WFCaptureRow (other = %s) - this=%s", other.Id (), Id ());
}

EVw_WFCaptureRow::
~EVw_WFCaptureRow ()
{
    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::~EVw_WFCaptureRow () - this = %X %s", this, Id ());

    Expr *ee = NULL;

    ee = GetPins ();
    if (ee != NULL)
	delete ee;

    ee = GetResponseVOL ();
    if (ee != NULL)
	delete ee;

    ee = GetResponseVOH ();
    if (ee != NULL)
	delete ee;

    ee = GetScopeLowLevel ();
    if (ee != NULL)
	delete ee;

    ee = GetScopeHighLevel ();
    if (ee != NULL)
	delete ee;

    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureRow::~EVw_WFCaptureRow ()");
}

EVw_WFCaptureRow &EVw_WFCaptureRow::
operator = (const EVw_WFCaptureRow &other)
{
    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::operator = (other = %s) - this = %s", other.Id (), Id ());

    Expr *ee = Pins.dref ();
    if (ee != NULL)
	delete ee;
    Expr *other_ee = other.Pins.dref ();
    if (other_ee != NULL)
	ee = new (BASE_SHARED_SHMINFO) Expr (*other_ee);
    else {
	ee = new (BASE_SHARED_SHMINFO) Expr ();
	ee -> FixType (EXPR_PIN);
    }
    Pins = *ee;

    ee = ResponseVOL.dref ();
    if (ee != NULL)
	delete ee;
    other_ee = other.ResponseVOL.dref ();
    if (other_ee != NULL)
	ee = new (BASE_SHARED_SHMINFO) Expr (*other_ee);
    else {
	ee = new (BASE_SHARED_SHMINFO) Expr ();
    }
    ResponseVOL = *ee;

    ee = ResponseVOH.dref ();
    if (ee != NULL)
	delete ee;
    other_ee = other.ResponseVOH.dref ();
    if (other_ee != NULL)
	ee = new (BASE_SHARED_SHMINFO) Expr (*other_ee);
    else {
	ee = new (BASE_SHARED_SHMINFO) Expr ();
    }
    ResponseVOH = *ee;

    ee = ScopeLowLevel.dref ();
    if (ee != NULL)
	delete ee;
    other_ee = other.ScopeLowLevel.dref ();
    if (other_ee != NULL)
	ee = new (BASE_SHARED_SHMINFO) Expr (*other_ee);
    else {
	ee = new (BASE_SHARED_SHMINFO) Expr ();
	ee -> FixType ("V");
    }
    ScopeLowLevel = *ee;

    ee = ScopeHighLevel.dref ();
    if (ee != NULL)
	delete ee;
    other_ee = other.ScopeHighLevel.dref ();
    if (other_ee != NULL)
	ee = new (BASE_SHARED_SHMINFO) Expr (*other_ee);
    else {
	ee = new (BASE_SHARED_SHMINFO) Expr ();
	ee -> FixType ("V");
    }
    ScopeHighLevel = *ee;

    RowData.word = other.RowData.word;

    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureRow::operator = (other = %s) - this = %s", other.Id (), Id ());

    return *this;
}

void EVw_WFCaptureRow::
SetPins (const char *value)
{
    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::SetPins (%s) - this = %X %s",
	    value, this, Id ());

    if (value != NULL) {
	Expr *ee = GetPins ();
	EV_ASSERT0 ((ee != NULL), " NULL expression encountered in EVw_WFCaptureRow::SetPins ()");
	ee -> Change (value);
    }
    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureRow::SetPins ()");
}

Expr *EVw_WFCaptureRow::
GetPins () const
{
    return Pins.dref ();
}

void EVw_WFCaptureRow::
SetResponseVOL (const char *value)
{
    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::SetResponseVOL (%s) - this = %X %s",
	    value, this, Id ());
    if (value != NULL) {
	Expr *ee = new (BASE_SHARED_SHMINFO) Expr ();
	ee -> Change (value);
	double f_value = ee -> GetValue ();
	if (f_value != BAD_FLOAT_NUMBER) {	/* if string parsed without error */
	    boolean Good = TRUE;
	    ExprFundementalType etype = ee -> GetFundementalType ();
	    switch (etype) {
		case EXPR_REAL:
		case EXPR_ANY_REAL:
		case EXPR_RATIO:
		    break;
		default:
		    if ((value != NULL) && (value[0] != '\0')) {
			tr_error_handler (ERR_NO_LOG, WF_CAPTURE, ERR_TR, "WFC_BAD_CMP_LEVEL", 0, __FILE__, __LINE__,
				EV_NS (ee -> GetString ()), "VOL", EV_NS (ee -> GetType ()));
			Good = FALSE;
		    }
		    break;
	    }
	    if (Good) {
		Expr *old_ee = GetResponseVOL ();	/* delete old expr */
		if (old_ee != NULL)
		    delete old_ee;
		SetResponseVOL (ee);  /* and put new one in it's place */
	    }
	}
    }
    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureRow::SetResponseVOL ()");
}

void EVw_WFCaptureRow::
SetResponseVOL (Expr *ee)
{
    ResponseVOL = *ee;
}

Expr *EVw_WFCaptureRow::
GetResponseVOL () const
{
    return ResponseVOL.dref ();
}

void EVw_WFCaptureRow::
SetResponseVOH (const char *value)
{
    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::SetResponseVOH (%s) - this = %X %s",
	    value, this, Id ());
    if (value != NULL) {
	Expr *ee = new (BASE_SHARED_SHMINFO) Expr ();
	ee -> Change (value);
	double f_value = ee -> GetValue ();
	if (f_value != BAD_FLOAT_NUMBER) {	/* if string parsed without error */
	    boolean Good = TRUE;
	    ExprFundementalType etype = ee -> GetFundementalType ();
	    switch (etype) {
		case EXPR_REAL:
		case EXPR_ANY_REAL:
		case EXPR_RATIO:
		    break;
		default:
		    if ((value != NULL) && (value[0] != '\0')) {
			tr_error_handler (ERR_NO_LOG, WF_CAPTURE, ERR_TR, "WFC_BAD_CMP_LEVEL", 0, __FILE__, __LINE__,
				EV_NS (ee -> GetString ()), "VOL", EV_NS (ee -> GetType ()));
			Good = FALSE;
		    }
		    break;
	    }
	    if (Good) {
		Expr *old_ee = GetResponseVOH ();	/* delete old expr */
		if (old_ee != NULL)
		    delete old_ee;
		SetResponseVOH (ee);  /* and put new one in it's place */
	    }
	}
    }
    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureRow::SetResponseVOH ()");
}

void EVw_WFCaptureRow::
SetResponseVOH (Expr *ee)
{
    ResponseVOH = *ee;
}

Expr *EVw_WFCaptureRow::
GetResponseVOH () const
{
    return ResponseVOH.dref ();
}

void EVw_WFCaptureRow::
SetScopeLowLevel (const char *value)
{
    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::SetScopeLowLevel (%s) - this = %X %s",
	    value, this, Id ());
    if (value != NULL) {
	Expr *old_ee = GetScopeLowLevel ();
	Expr *ee = new (BASE_SHARED_SHMINFO) Expr ();
	ee -> Change (value);
	double f_value = ee -> GetValue ();
	ExprType e_type = ee->GetExprType ();
	if ((f_value == BAD_FLOAT_NUMBER || e_type != ExprType ("V")) && (value[0] != '\0')) {	/* if string parsed with error */
	    char s[132];
	    sprintf (s, "`%s' The Scope Low Level cell requires an expression that resolves to a Voltage. This expression resolves to %s.",
		    ee -> GetString (), ee -> GetType ());
	    tr_error_handler (ERR_NO_LOG, WF_CAPTURE, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, s);
	}
	else {
	    SetScopeLowLevel (ee);  /* and put new one in it's place */
	}
    }
    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureRow::SetScopeLowLevel ()");
}

void EVw_WFCaptureRow::
SetScopeLowLevel (Expr *ee)
{
    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::SetScopeLowLevel (Expr) - this = %X %s",
	    this, Id ());

    Expr *orig_ee = GetScopeLowLevel ();
    if (orig_ee != NULL){
	delete orig_ee;
    }
    ScopeLowLevel = *ee;
}

Expr *EVw_WFCaptureRow::
GetScopeLowLevel () const
{
    return ScopeLowLevel.dref ();
}

void EVw_WFCaptureRow::
SetScopeHighLevel (const char *value)
{
    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::SetScopeHighLevel (%s) - this = %X %s",
	    value, this, Id ());
    if (value != NULL) {
	Expr *old_ee = GetScopeHighLevel ();
	Expr *ee = new (BASE_SHARED_SHMINFO) Expr ();
	ee -> Change (value);
	double f_value = ee -> GetValue ();
	ExprType e_type = ee->GetExprType ();
	if ((f_value == BAD_FLOAT_NUMBER || e_type != ExprType ("V")) && (value[0] != '\0')) {	/* if string parsed with error */
	    char s[132];
	    sprintf (s, "`%s' The Scope High Level cell requires an expression that resolves to a Voltage. This expression resolves to %s.",
		    ee -> GetString (), ee -> GetType ());
	    tr_error_handler (ERR_NO_LOG, WF_CAPTURE, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, s);
	}
	else {
	    SetScopeHighLevel (ee);  /* and put new one in it's place */
	}
    }
    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureRow::SetScopeHighLevel ()");
}

void EVw_WFCaptureRow::
SetScopeHighLevel (Expr *ee)
{
    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureRow::SetScopeHighLevel (Expr) - this = %X %s",
	    this, Id ());

    Expr *orig_ee = GetScopeHighLevel ();
    if (orig_ee != NULL){
	delete orig_ee;
    }
    ScopeHighLevel = *ee;
}

Expr *EVw_WFCaptureRow::
GetScopeHighLevel () const
{
    return ScopeHighLevel.dref ();
}

void EVw_WFCaptureRow::
SetRowEnable (boolean value)
{
    RowData.data.RowEnable = value;
}

boolean EVw_WFCaptureRow::
GetRowEnable () const
{
    return (boolean) RowData.data.RowEnable;
}

void EVw_WFCaptureRow::
SetBusEnable (boolean value)
{
    RowData.data.BusEnable = value;
}

boolean EVw_WFCaptureRow::
GetBusEnable () const
{
    return (boolean) RowData.data.BusEnable;
}

void EVw_WFCaptureRow::
SetDriveEnable (boolean value)
{
    RowData.data.DriveEnable = value;
}

boolean EVw_WFCaptureRow::
GetDriveEnable () const
{
    return (boolean) RowData.data.DriveEnable;
}

void EVw_WFCaptureRow::
SetResponseEnable (boolean value)
{
    RowData.data.ResponseEnable = value;
}

boolean EVw_WFCaptureRow::
GetResponseEnable () const
{
    return (boolean) RowData.data.ResponseEnable;
}

void EVw_WFCaptureRow::
SetScopeEnable (boolean value)
{
    RowData.data.ScopeEnable = value;
}

boolean EVw_WFCaptureRow::
GetScopeEnable () const
{
    return (boolean) RowData.data.ScopeEnable;
}

void EVw_WFCaptureRow::
SetDriveRowSize (int value)
{
    RowData.data.DriveRowSize = value;
}

int EVw_WFCaptureRow::
GetDriveRowSize () const
{
    return (int) RowData.data.DriveRowSize;
}

void EVw_WFCaptureRow::
SetResponseRowSize (int value)
{
    RowData.data.ResponseRowSize = value;
}

int EVw_WFCaptureRow::
GetResponseRowSize () const
{
    return (int) RowData.data.ResponseRowSize;
}

void EVw_WFCaptureRow::
SetScopeRowSize (int value)
{
    RowData.data.ScopeRowSize = value;
}

int EVw_WFCaptureRow::
GetScopeRowSize () const
{
    return (int) RowData.data.ScopeRowSize;
}
void EVw_WFCaptureRow::
SetMergeRows (evW_Merge_Type value)
{
    RowData.data.MergeRows = value;
}

evW_Merge_Type EVw_WFCaptureRow::
GetMergeRows () const
{
    return (evW_Merge_Type) RowData.data.MergeRows;
}
unsigned32 EVw_WFCaptureRow::
GetRowDataWord () const
{
    return RowData.word;
}

void EVw_WFCaptureRow::
DebugDump (FILE *file, int indent) const
{
    fprintf (file, "%sPins: %s Type: %s\n", EV_NS(BaseSharedObject::Indent(indent)),
	    EV_NS(Pins->GetString ()), Pins->GetType ());
    fprintf (file, "%sResponseVOL: %s Type: %s\n", EV_NS(BaseSharedObject::Indent(indent)), 
	    EV_NS(ResponseVOL->GetString ()), ResponseVOL->GetType ());
    fprintf (file, "%sResponseVOH: %s Type: %s\n", EV_NS(BaseSharedObject::Indent(indent)),
	    EV_NS(ResponseVOH->GetString ()), ResponseVOH->GetType ());
    fprintf (file, "%sScopeLowLevel: %s Type: %s\n", EV_NS(BaseSharedObject::Indent(indent)),
	    EV_NS(ScopeLowLevel->GetString ()), ScopeLowLevel->GetType ());
    fprintf (file, "%sScopeHighLevel: %s Type: %s\n", EV_NS(BaseSharedObject::Indent(indent)),
	    EV_NS(ScopeHighLevel->GetString ()), ScopeHighLevel->GetType ());

    fprintf (file, "%sRowData: 0x%08X\n", EV_NS(BaseSharedObject::Indent(indent)), GetRowDataWord ());
    fprintf (file, "%sRowEnable:       %s\n", EV_NS(BaseSharedObject::Indent(indent+1)), GetRowEnable () ? " TRUE" : "FALSE");
    fprintf (file, "%sBusEnable:       %s\n", EV_NS(BaseSharedObject::Indent(indent+1)), GetBusEnable () ? " TRUE" : "FALSE");
    fprintf (file, "%sDriveEnable:     %s\n", EV_NS(BaseSharedObject::Indent(indent+1)), GetDriveEnable () ? " TRUE" : "FALSE");
    fprintf (file, "%sResponseEnable:  %s\n", EV_NS(BaseSharedObject::Indent(indent+1)), GetResponseEnable () ? " TRUE" : "FALSE");
    fprintf (file, "%sScopeEnable:     %s\n", EV_NS(BaseSharedObject::Indent(indent+1)), GetScopeEnable () ? " TRUE" : "FALSE");
    fprintf (file, "%sDriveRowSize:        %1d\n", EV_NS(BaseSharedObject::Indent(indent+1)), GetDriveRowSize ());
    fprintf (file, "%sResponseRowSize:     %1d\n", EV_NS(BaseSharedObject::Indent(indent+1)), GetResponseRowSize ());
    fprintf (file, "%sScopeRowSize:        %1d\n", EV_NS(BaseSharedObject::Indent(indent+1)), GetScopeRowSize ());
    fprintf (file, "%sMergeRows:           %1d (%s)\n", EV_NS(BaseSharedObject::Indent(indent+1)), (int)GetMergeRows (), evW_Merge_Type_String (GetMergeRows ()));
}

void EVw_WFCaptureRow::
DebugDump_dbx () const
{
    DebugDump (stderr, 0);
}

void EVw_WFCaptureRowArray::
DebugDump (FILE *file, int indent) const
{
	int num_rows = LargestDefined() + 1;

	(void)fprintf(file, "%sDump of Waveform Capture Rows: Num Rows = %d\n", EV_NS(BaseSharedObject::Indent(indent)), num_rows);
	for (int ii = 0; ii < num_rows; ii++) {
		(void)fprintf(file, "%srow:%d\n", EV_NS(BaseSharedObject::Indent(indent+1)), ii);
		EVw_WFCaptureRow *rowptr = operator[](ii).dref ();
		if (rowptr != NULL)
		    rowptr->DebugDump (file, indent+2);
	}
}

void EVw_WFCaptureRowArray::
DebugDump_dbx () const
{
    DebugDump (stderr, 0);
}

EVw_pid_struct_t::
EVw_pid_struct_t () : plid (EV_Plid::NULL_PLID), count (0)
{
}

void EVw_pid_struct_t::
Reset ()
{
    plid = EV_Plid::NULL_PLID;
    count = 0;
}

EVw_WFCaptureGlobalCache::
EVw_WFCaptureGlobalCache () : BaseSharedObject (), Resolution (0.0),
			      VoltageSteps (0),
			      m_sliceHandleLookup (BASE_SHARED_SHMINFO, WF_NULL_STREAM_HDL, 16, 16),
                              m_sliceMaxPeriod (BASE_SHARED_SHMINFO, TR_NO_FLOAT, 16, 16)
{
    TR_DEBUG1 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobalCache::EVw_WFCaptureGlobalCache () - this=%s", Id ());

    Start.Reset ();
    Stop.Reset ();
}


EVw_WFCaptureGlobalCache::
~EVw_WFCaptureGlobalCache ()
{
    m_sliceHandleLookup.Zap ();
    m_sliceMaxPeriod.Zap();
}

const EV_Plid &EVw_WFCaptureGlobalCache::
GetStartPlid () const
{
    return Start.plid;
}

int EVw_WFCaptureGlobalCache::
GetStartCount (const UTLDigitalSlice& slice) const
{
    return (ConvertToSlice(slice, Start.count, false)); 
}

//
// Get the start / stop counts in terms of the given slice with an optional time offset. The refTime parameter is
// in/out. It is called with the requested time offset and will be modified to the actual offset.
// The returned start count is relative to the start of the pattern (trigger-on-count mode) or to the start of the
// capture (trigger-on-label mode). 
// The returned stop count is relative to the returned start count.
// Both start and stop count are in terms of the requested digital slice.
// The returned values from this function are all derived from GetSegmentInfo which uses a simulation of the 
// pattern, YMMV.
bool EVw_WFCaptureGlobalCache::
GetStartStopFromReference (const UTLDigitalSlice& slice, int &startCount, double& startTime, int &stopCount, double &refTime) const
{
    startCount = 0;
    stopCount = 0;
    //
    // if we are doing trigger-on-label, count is referenced from the label (which is the startCycle of the capture), 
    // otherwise it is referenced from the pattern start.
    int countStartReference = (Start.plid.Valid()) ? GetStartCycle(slice) : 0;
    startTime = GetStartTime();
    if (refTime != 0.0)
    {
        EVO_PatSetup *pat_setup = EV_CURTP->GetActivePatSetup();
        if (!pat_setup) return false;
        EV_Clocking *clocking = pat_setup->GetClockingControl(); 
        UTLDigitalSlice referenceSlice = clocking->GetDigitalSlice(clocking->GetReferenceSliceIndex());
        //
        // Use segInfo to find the cycle that corresponds to the requested time
        EV_VSegData startData;
        double startCapTime = startTime + refTime; // get the capture start time
        pat_setup->GetSegmentInfo (referenceSlice, WFCTimeToTicks(startCapTime), startData); // get the start count at the time offset
        startCount = ConvertToSlice (slice, startData.GetCount(), false); // back up the start count to the frame boundary
        pat_setup->GetSegmentInfo (slice, startCount, startData);   // now call GetSegmentInfo to find the time offset of the start count
        startCount = startData.GetCount() - countStartReference;   // count referenced to pattern start or capture start
        refTime = startData.GetStartTime() - GetStartTime();       // time offset referenced to capture start
    }
    else 
    {
        startCount = Start.plid.Valid() ? 0 : GetStartCycle(slice);
    }
    if (!Stop.plid.Valid()) 
        stopCount = GetStopCycle(slice) - (startCount + countStartReference) + 1;
    return true;
}

const EV_Plid &EVw_WFCaptureGlobalCache::
GetStopPlid () const
{
    return Stop.plid;
}

// Convert from reference slice to requested slice
// and advance to the end of the frame
int EVw_WFCaptureGlobalCache::
GetStopCount (const UTLDigitalSlice& slice) const
{
    return ConvertToSlice (slice, Stop.count, true);
}
int64 EVw_WFCaptureGlobalCache::GetStartTicks() const
{
    return m_startTime;
}
int64 EVw_WFCaptureGlobalCache::GetStopTicks() const
{
    return m_stopTime;
}

double EVw_WFCaptureGlobalCache::GetStartTime() const
{
    return WFCTicksToTime(m_startTime);
}

double EVw_WFCaptureGlobalCache::GetStopTime() const
{
    return WFCTicksToTime(m_stopTime);
}

void EVw_WFCaptureGlobalCache::SetMaxPeriod(const UTLDigitalSlice& slice, double maxPeriod)
{   // we will need to extend this once we actually support MTD on FX
    m_sliceMaxPeriod[0] = maxPeriod;
}

double EVw_WFCaptureGlobalCache::GetMaxPeriod(const UTLDigitalSlice& slice) const
{
    return m_sliceMaxPeriod[0];
}
// Convert from reference slice to requested slice
// and back up to the start of the frame
int EVw_WFCaptureGlobalCache::
GetStartCycle (const UTLDigitalSlice& slice) const
{
    return ConvertToSlice (slice, m_startCycle, false);
}
// Convert from reference slice to requested slice
// and advance to the end of the frame
int EVw_WFCaptureGlobalCache::
GetStopCycle (const UTLDigitalSlice& slice) const
{
    return ConvertToSlice (slice, m_stopCycle, true);
}
double EVw_WFCaptureGlobalCache::
GetResolution () const
{
    return Resolution;
}
int EVw_WFCaptureGlobalCache::
GetVoltageSteps () const
{
    return VoltageSteps;
}

void EVw_WFCaptureGlobalCache::
Reset ()
{
    m_sliceHandleLookup.Zap ();
    m_sliceMaxPeriod.Zap();

    Resolution = 0.0;
    VoltageSteps = 0;
    Start.Reset ();
    Stop.Reset ();
}
//
// convert the input value to the terms of the requested digital slice
// assuming the value was originally in terms of the reference slice.
// Round down or up depending on the advance parameter to the nearest
// even frame boundary.
int EVw_WFCaptureGlobalCache::
ConvertToSlice (const UTLDigitalSlice& slice, int value, bool advance) const
{
    if (value < 0)
        return -1;
    value -= 1; // convert to 0-referenced value for easier math

    EVO_PatSetup* patsetup = EV_CURTP->GetActivePatSetup();
    if (!patsetup) return -1;
    EV_Clocking *clocking = patsetup->GetClockingControl(); 
    int referenceSliceIndex = clocking->GetReferenceSliceIndex();
    int referenceDomainMultiplier = clocking->GetDomainRatio(referenceSliceIndex);
    int referenceDataRatio = clocking->GetDataRatio(referenceSliceIndex);
    int sliceIndex = clocking->FindSliceIndex(slice.GetDomainId(), slice.GetDataRatio());
    int sliceDomainMultiplier = clocking->GetDomainRatio(sliceIndex);
    int sliceDataRatio = slice.GetDataRatio();
    int frameSize = clocking->GetFrameSize(sliceIndex);

    // convert from the reference slice to the requested slice
    double convertedValueDouble = (double)value * referenceDomainMultiplier / referenceDataRatio * sliceDataRatio / sliceDomainMultiplier;

    // round to an even cycle count
    int convertedValue = trunc (convertedValueDouble);

    // regress to the first cycle of the frame
    convertedValue -= (convertedValue % frameSize);

    // advance is used for the stop value, advance to the last cycle of the frame
    if (advance)
	convertedValue += frameSize - 1; // advance one frame - 1 (last cycle of the frame)

    return (convertedValue + 1); // convert back to 1-referenced value
}



void EVw_WFCaptureGlobalCache::
DebugDump (FILE *file, int indent) const
{
    EVO_PatSetup* patsetup = EV_CURTP->GetActivePatSetup();
    if (!patsetup) return;
    EV_Clocking *clocking = patsetup->GetClockingControl(); 

    const UTLDigitalSlice &slice = clocking->GetDigitalSlice(clocking->GetReferenceSliceIndex());
    fprintf (file, "%sStart Plid %d\n", EV_NS(BaseSharedObject::Indent(indent+1)), (int)GetStartPlid ());
    fprintf (file, "%sStart Count %d\n", EV_NS(BaseSharedObject::Indent(indent+1)), GetStartCount (slice));
    fprintf (file, "%sStop Plid %d\n", EV_NS(BaseSharedObject::Indent(indent+1)), (int)GetStopPlid ());
    fprintf (file, "%sStop Count %d\n", EV_NS(BaseSharedObject::Indent(indent+1)), GetStopCount (slice));

    fprintf (file, "%sResolution %4.1fnS\n", EV_NS(BaseSharedObject::Indent(indent)), GetResolution () * 1e9);
    fprintf (file, "%sVoltageSteps %d\n", EV_NS(BaseSharedObject::Indent(indent)), GetVoltageSteps ());

    int numHandles = m_sliceHandleLookup.LargestDefined()+1;
    for (int sliceIndex = 0; sliceIndex < numHandles; sliceIndex++)
    {
        fprintf (file, "%sSlice%d=handle=%d/n", EV_NS(BaseSharedObject::Indent(indent)), sliceIndex, 
                 ((sliceIndex < numHandles) ? m_sliceHandleLookup[sliceIndex] : -1));
    }
    int numSlice = m_sliceMaxPeriod.LargestDefined()+1;
    for (int sliceIndex = 0; sliceIndex < numSlice; sliceIndex++)
    {
        fprintf (file, "%sSlice%d MaxPeriod=%f\n", EV_NS(BaseSharedObject::Indent(indent)), sliceIndex, m_sliceMaxPeriod[sliceIndex]);
    }
    fprintf (file, "\n");
}

void EVw_WFCaptureGlobalCache::
DebugDump_dbx () const
{
    DebugDump (stderr, 0);
}

EVw_WFCaptureGlobal::
EVw_WFCaptureGlobal () : BaseSharedObject (), ResultDatalog ()
{
    TR_DEBUG1 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::EVw_WFCaptureGlobal () - this=%s", Id ());

    Expr *ee = NULL;

    ee = new (BASE_SHARED_SHMINFO) Expr (EVw_DEFAULT_START_STR);
    Start = *ee;

    ee = new (BASE_SHARED_SHMINFO) Expr (EVw_DEFAULT_END_STR);
    Stop = *ee;

    ee = new (BASE_SHARED_SHMINFO) Expr (EVw_DEFAULT_LEV_STEP_STR);
    VoltageSteps = *ee;

    ee = new (BASE_SHARED_SHMINFO) Expr (EVw_DEFAULT_RESO_STR);
    Resolution = *ee;

    TR_DEBUG1 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureGlobal::EVw_WFCaptureGlobal () - this=%s", Id ());
}

EVw_WFCaptureGlobal::
EVw_WFCaptureGlobal (const EVw_WFCaptureGlobal &other) : BaseSharedObject (), ResultDatalog ()
{
    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::EVw_WFCaptureGlobal (other = %s) - this = %s", other.Id (), Id ());

    *this = other;

    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureGlobal::EVw_WFCaptureGlobal (other = %s) - this = %s", other.Id (), Id ());
}

EVw_WFCaptureGlobal::
~EVw_WFCaptureGlobal ()
{
    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::~EVw_WFCaptureGlobal () - this = %X %s", this, Id ());

    Expr *ee = NULL;

    ee = GetStart ();
    if (ee != NULL)
	delete ee;

    ee = GetStop ();
    if (ee != NULL)
	delete ee;

    ee = GetResolution ();
    if (ee != NULL)
	delete ee;

    ee = GetVoltageSteps ();
    if (ee != NULL)
	delete ee;

    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureGlobal::~EVw_WFCaptureGlobal ()");
}

EVw_WFCaptureGlobal &EVw_WFCaptureGlobal::
operator = (const EVw_WFCaptureGlobal &other)
{
    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::operator = (other = %s) - this = %s", other.Id (), Id ());

    Expr *ee = Start.dref ();
    if (ee != NULL)
	delete ee;
    Expr *other_ee = other.Start.dref ();
    if (other_ee != NULL)
	ee = new (BASE_SHARED_SHMINFO) Expr (*other_ee);
    else
	ee = new (BASE_SHARED_SHMINFO) Expr (EVw_DEFAULT_START_STR);
    Start = *ee;

    ee = Stop.dref ();
    if (ee != NULL)
	delete ee;
    other_ee = other.Stop.dref ();
    if (other_ee != NULL)
	ee = new (BASE_SHARED_SHMINFO) Expr (*other_ee);
    else
	ee = new (BASE_SHARED_SHMINFO) Expr (EVw_DEFAULT_END_STR);
    Stop = *ee;

    ee = Resolution.dref ();
    if (ee != NULL)
	delete ee;
    other_ee = other.Resolution.dref ();
    if (other_ee != NULL)
	ee = new (BASE_SHARED_SHMINFO) Expr (*other_ee);
    else
	ee = new (BASE_SHARED_SHMINFO) Expr (EVw_DEFAULT_RESO_STR);
    Resolution = *ee;

    ee = VoltageSteps.dref ();
    if (ee != NULL)
	delete ee;
    other_ee = other.VoltageSteps.dref ();
    if (other_ee != NULL)
	ee = new (BASE_SHARED_SHMINFO) Expr (*other_ee);
    else
	ee = new (BASE_SHARED_SHMINFO) Expr (EVw_DEFAULT_LEV_STEP_STR);
    VoltageSteps = *ee;

    TR_DEBUG2 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::operator = (other = %s) - this = %s", other.Id (), Id ());

    return *this;
}


void EVw_WFCaptureGlobal::
SetStart (const char *value)
{
    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::SetStart (%s) - this = %X %s",
	    value, this, Id ());

    if (value != NULL) {
	Expr *ee = GetStart ();
	char old_string[256];
	if (ee -> GetString ())
	    strcpy (old_string, ee -> GetString ());
	else  old_string[0] = '\0';
	ee -> Change (value);
	ExprFundementalType etype = ee -> GetFundementalType ();
	TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::SetStart (%s) FundementalType = %s units = %s",
		value, FundementalTypeName (etype), (char *) ee -> GetUnit ());
	switch (etype) {
	    case EXPR_PAT_LABEL:{
				    EV_Plid lid = ee -> GetPlid ();
				    if ((int) lid < -1) {
					ee -> Change (old_string);
				    }
				}
				break;
	    case EXPR_REAL:
	    case EXPR_ANY_REAL:
	    case EXPR_INTEGER:
				if (strcmp ("", (char *) ee -> GetUnit ()) == 0)	/* are you REALLY an INT ???? */
				    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE,
					    "Entering EVw_WFCaptureGlobal::SetStart (%s) FundementalType = %s, units = %s but its an INTEGER",
					    value, FundementalTypeName (etype), (char *) ee -> GetUnit ());
				break;
	    case EXPR_NONE:	       /* moderately useful for pattern simulate ? 6-5-92 VG */
				break;
	    default:
				{
				    char buffer[132];
				    sprintf (buffer, "the %s type expression is not allowed as a start position.", 
					    EV_NS (FundementalTypeName (etype)));
				    tr_error_handler (ERR_NO_LOG, WF_CAPTURE, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
					    buffer, "Resetting value, Allowed types are pattern labels and integers.");
				    ee -> Change (old_string);
				}
				break;
	}
    }

    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureGlobal::SetStart ()");
}

Expr *EVw_WFCaptureGlobal::
GetStart () const
{
    return Start.dref ();
}

void EVw_WFCaptureGlobal::
SetStop (const char *value)
{
    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::SetStop (%s) - this = %X %s",
	    value, this, Id ());

    if (value != NULL) {
	Expr *ee = GetStop ();
	char old_string[256];
	if (ee -> GetString ())
	    strcpy (old_string, ee -> GetString ());
	else  old_string[0] = '\0';
	ee -> Change (value);
	ExprFundementalType etype = ee -> GetFundementalType ();
	TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::SetStop (%s) FundementalType = %s units = %s",
		value, FundementalTypeName (etype), (char *) ee -> GetUnit ());
	switch (etype) {
	    case EXPR_PAT_LABEL:{
				    EV_Plid lid = ee -> GetPlid ();
				    if ((int) lid < -1) {
					ee -> Change (old_string);
				    }
				}
				break;
	    case EXPR_REAL:
	    case EXPR_ANY_REAL:
	    case EXPR_INTEGER:
				if (strcmp ("", (char *) ee -> GetUnit ()) == 0)	/* are you REALLY an INT ???? */
				    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE,
					    "Entering EVw_WFCaptureGlobal::SetStop (%s) FundementalType = %s, units = %s but its an INTEGER",
					    value, FundementalTypeName (etype), (char *) ee -> GetUnit ());
				break;
	    case EXPR_NONE:	       /* moderately useful for pattern simulate ? 6-5-92 VG */
				break;
	    default:
				{
				    char buffer[132];
				    sprintf (buffer, "the %s type expression is not allowed as a stop position.", 
					    EV_NS (FundementalTypeName (etype)));
				    tr_error_handler (ERR_NO_LOG, WF_CAPTURE, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
					    buffer, "Resetting value, Allowed types are pattern labels and integers.");
				    ee -> Change (old_string);
				}
				break;
	}
    }

    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureGlobal::SetStop ()");
}

Expr *EVw_WFCaptureGlobal::
GetStop () const
{
    return Stop.dref ();
}

void EVw_WFCaptureGlobal::
SetResolution (const char *value)
{
    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::SetResolution (%s) - this = %X %s",
	    value, this, Id ());
    if (value != NULL) {
	Expr *ee = GetResolution ();
	double old_value = ee -> GetValue ();
	ee -> Change (value);
	double f_value = ee -> GetValue ();
	if ((f_value == BAD_FLOAT_NUMBER) || (f_value == TR_NO_FLOAT))
	    f_value = old_value;
	if (strcmp(ee -> GetType (), "%") == 0) {
	    char sss[80];
	    f_value = f_value * EVw_MAX_RESO;
	    sprintf (sss, "%ss", EV_NS (feng(f_value,0)));
	    ee -> Change (sss);
	}
    }
    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureGlobal::SetResolution ()");
}

Expr *EVw_WFCaptureGlobal::
GetResolution () const
{
    return Resolution.dref ();
}

void EVw_WFCaptureGlobal::
SetVoltageSteps (const char *value)
{
    TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::SetVoltageSteps (%s) - this = %X %s",
	    value, this, Id ());

    if (value != NULL) {
	Expr *orig_ee = GetVoltageSteps ();
	Expr *ee = new (BASE_SHARED_SHMINFO) Expr ();
	ee -> Change (value);
	ExprFundementalType etype = ee -> GetFundementalType ();
	TR_DEBUG3 (WF_CAPTURE, BIT_1, FALSE, "Entering EVw_WFCaptureGlobal::SetVoltageSteps (%s) FundementalType = %s, units = %s",
		value, FundementalTypeName (etype), (char *) ee -> GetUnit ());
	switch (etype) {
	    case EXPR_INTEGER:
	    case EXPR_REAL:
	    case EXPR_NONE:	       /* moderately useful for pattern simulate ? 6-5-92 VG */
		delete orig_ee;
		SetVoltageSteps (ee);
		break;
	    default:
		{
		    char buffer[132];
		    sprintf (buffer, "the %s type expression is not allowed as voltage steps.", 
			    EV_NS (FundementalTypeName (etype)));
		    tr_error_handler (ERR_NO_LOG, WF_CAPTURE, ERR_TR, "ERROR_2_STR", 0, __FILE__, __LINE__,
			    buffer, "Resetting value, Allowed type is integer.");
		}
		break;
	}
    }

    TR_DEBUG0 (WF_CAPTURE, BIT_1, FALSE, "Exiting EVw_WFCaptureGlobal::SetVoltageSteps ()");
}

void EVw_WFCaptureGlobal::
SetVoltageSteps (Expr *ee)
{
    VoltageSteps = *ee;
}

Expr *EVw_WFCaptureGlobal::
GetVoltageSteps () const
{
    return VoltageSteps.dref ();
}

void EVw_WFCaptureGlobal::
SetOnContinuousFunctionCall (UTL_FunctionCall *functionCall)
{
    // Need to pass *uflow because the = operator of
    // MicroFlowPtr takes alias and not a ptr.
    OnContinuousFunctionCall = functionCall;
}

UTL_FunctionCall *EVw_WFCaptureGlobal::
GetOnContinuousFunctionCall () const
{
    return OnContinuousFunctionCall.dref ();
}

void EVw_WFCaptureGlobal::
ClearOnContinuousFunctionCall ()
{
    // Set the functioncall to point to null (no object).
    // should be SHMNULL
    OnContinuousFunctionCall.Zap ();
}

void EVw_WFCaptureGlobal::
SetResultDatalog (EVW_WFDataLog *Dlog)
{
    if (Dlog == NULL)
        ResultDatalog = EVW_WFDataLogPtr::SHMNULL();
    else
        ResultDatalog = *Dlog;
}

EVW_WFDataLog *EVw_WFCaptureGlobal::
GetResultDatalog () const
{
    return (EVW_WFDataLog *)ResultDatalog.dref ();
}
void EVw_WFCaptureGlobal::
DebugDump (FILE *file, int indent) const
{
    (void)fprintf(file, "%sDump of Waveform Capture Global.\n", EV_NS(BaseSharedObject::Indent(indent)));
    fprintf (file, "%sStart: %s Type: %s\n", EV_NS(BaseSharedObject::Indent(indent+1)),
	    EV_NS(Start->GetString ()), Start->GetType ());
    fprintf (file, "%sStop: %s Type: %s\n", EV_NS(BaseSharedObject::Indent(indent+1)),
	    EV_NS(Stop->GetString ()), Stop->GetType ());
    fprintf (file, "%sResolution: %s Type: %s\n", EV_NS(BaseSharedObject::Indent(indent+1)),
	    EV_NS(Resolution->GetString ()), Resolution->GetType ());
    fprintf (file, "%sVoltageSteps: %s Type: %s\n", EV_NS(BaseSharedObject::Indent(indent+1)),
	    EV_NS(VoltageSteps->GetString ()), VoltageSteps->GetType ());

    fprintf (file, "%sOnContinuous: %s\n", EV_NS(BaseSharedObject::Indent(indent+1)),
	    EV_NS(OnContinuousFunctionCall->GetName ()));
    fprintf (file, "%sResultDatalog: 0x%0*tX\n", EV_NS(BaseSharedObject::Indent(indent+1)), int(sizeof(uintptr_t)<<1), (uintptr_t)ResultDatalog.dref ()); // 32_to_64_porting
}

void EVw_WFCaptureGlobal::
DebugDump_dbx () const
{
    DebugDump (stderr, 0);
}

/* ***************************************************************************** */

const int EVw_WFCProgress::PercentPerAdvance = (int)5.0;

EVw_WFCProgress::
EVw_WFCProgress ()
{
    Reset ();
}

void EVw_WFCProgress::
Reset ()
{
    Total = 0;
    Percent = 0.0;

    ResetTmp ();
}

void EVw_WFCProgress::
ResetTmp ()
{
    Temp = 0;
    PercentTemp = 0.0;
    PercentComp = 0.0;
}


void EVw_WFCProgress::
Calc (int total)
{
    Total = total; // total number of increments in the full capture
    if (Total > 0) {
        // This is the amount of progress per increment
        Percent = (1.0 / (float) (Total - 1)) * 100.0;
    }
}

boolean EVw_WFCProgress::
Valid ()
{
    if ((Total > 0) && (Temp < Total) && (Percent > 0.0) && (Percent <= 100.0) && (PercentComp < 100.0))
	return TRUE;
    return FALSE;
}

void EVw_WFCProgress::
Advance (EVW_WFCapture *wfc)
{
    if (Valid () && (wfc != NULL)) {
	Temp++;
	PercentTemp += Percent;
        //
        // only advance the progress bar once 5% has passed
	while (((PercentTemp - PercentComp) >= PercentPerAdvance) && (PercentComp < 100.0)) {
	    PercentComp += PercentPerAdvance;
            wfc->Advance ();
	}
    }
}

/* ***************************************************************************** */

EVw_WFCStreamTrack::
EVw_WFCStreamTrack () : Pins (BASE_SHMINFO, EV_Pgid::NIL, 256, 256), Flags (BASE_SHMINFO,0, 256, 256)
{
}

EVw_WFCStreamTrack::
~EVw_WFCStreamTrack ()
{
}

int EVw_WFCStreamTrack::
NumPins () const
{
    return Pins.LargestDefined () + 1;
}

boolean EVw_WFCStreamTrack::
Check (int pin, int flag)
{
    int index = Pins.FindValue (pin);
    if (index == -1) { /* pin not found */
	index = NumPins ();
	Pins[index] = pin;
	Flags[index] = flag;
	return TRUE;
    }

    /* pin found */
    if ((Flags[index] & flag) == flag) {
	return FALSE; /* flag already set */
    }

    Flags[index] |= flag;
    return TRUE;
}
/* ***************************************************************************** */

EVW_WFCapture::
EVW_WFCapture ():BaseSymbol (EV_WFCAPTURE),
Global (),
CacheGlobal (),
Rows (BASE_SHARED_SHMINFO),
//CacheRows (BASE_SHARED_SHMINFO),
ExecState (EVW_READY_FOR_CAPTURE),
LocPatSetup (NULL),
LocDL (NULL),
scopePgid(-1),
responseLogPgid(-1),
CaptureID(EV_CURTP->AllocateObjectId(*this))
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    TR_DEBUG1 (WF_CAPTURE, BIT_0, FALSE, "Entering EVW_WFCapture::EVW_WFCapture() - this=%s", Id ());
    TR_DEBUG0 (WF_CAPTURE, BIT_0, FALSE, "Exiting EVW_WFCapture::EVW_WFCapture()");
}

/* ***************************************************************************** */

EVW_WFCapture::
EVW_WFCapture (const char *name):BaseSymbol (name, EV_WFCAPTURE),
Global (),
CacheGlobal (),
Rows (BASE_SHARED_SHMINFO),
//CacheRows (BASE_SHARED_SHMINFO),
ExecState (EVW_READY_FOR_CAPTURE),
LocPatSetup (NULL),
LocDL (NULL),
scopePgid(-1),
responseLogPgid(-1),
CaptureID(EV_CURTP->AllocateObjectId(*this))
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    TR_DEBUG2 (WF_CAPTURE, BIT_0, FALSE, "Entering EVW_WFCapture::EVW_WFCapture(%s) - this=%s", name?name:"", Id ());
    
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();

    TR_DEBUG0 (WF_CAPTURE, BIT_0, FALSE, "Exiting EVW_WFCapture::EVW_WFCapture()");
}

/* ***************************************************************************** */
EVW_WFCapture::
EVW_WFCapture(const EVW_WFCapture &other) : BaseSymbol (other),
Global (),
CacheGlobal (),
Rows (BASE_SHARED_SHMINFO),
//CacheRows (BASE_SHARED_SHMINFO),
ExecState (EVW_READY_FOR_CAPTURE),
LocPatSetup (NULL),
LocDL (NULL),
scopePgid(-1),
responseLogPgid(-1),
CaptureID(EV_CURTP->AllocateObjectId(*this))
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    *this = other;
}

/* It is intentional that I do not copy the cache members */

EVW_WFCapture &EVW_WFCapture::
operator = (const EVW_WFCapture &other)
{
    LocPatSetup = NULL;
    int num_rows = other.NumRows ();
    for (int ii = 0; ii < num_rows; ii++) {
	EVw_WFCaptureRow *row_ptr = other.Rows[ii].dref ();
	if (row_ptr != NULL) {
	    Rows[ii] = new (BASE_SHARED_SHMINFO) EVw_WFCaptureRow (*row_ptr);
	}
	else {
	    Rows[ii].SetNull();
	}
    }

    return *this;
}

/* ***************************************************************************** */

EVW_WFCapture::
~EVW_WFCapture ()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    TR_DEBUG2 (WF_CAPTURE, BIT_0, FALSE, "Entering EVW_WFCapture::~EVW_WFCapture() - this = %X %s", this, Id ());

    int num_rows = NumRows ();
    for (int ii = 0; ii < num_rows; ii++) {
	EVw_WFCaptureRow *row_ptr = Rows[ii].dref ();
	if (row_ptr != NULL) {
	    delete row_ptr;
	    Rows[ii].SetNull();
	}
    }
    //
    // init the waveform holder cache. This is a global resource and it's a bit odd
    // to wipe it in the per-WFCapture destructor, but I'm trying to make valgrind happy.
    ClearResponseWaveforms();
    ClearScopeWaveforms();
    
    TR_DEBUG0 (WF_CAPTURE, BIT_0, FALSE, "Exiting EVW_WFCapture::~EVW_WFCapture()");

    EV_CURTP->DeallocateObjectId(CaptureID);
}

/* ***************************************************************************** */

void EVW_WFCapture::
InsertRow (int row)
{
// help - what is this? from Pin.cxx
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
 
    tr_assert (row >= 0);
    Rows.Skootch (row);
    if (row >= NumRows ())
    {
        EVw_WFCaptureRow *newrow = new(BASE_SHARED_SHMINFO) EVw_WFCaptureRow ();
        Rows[row] = *newrow;
    }
    EVw_WFCaptureRow *cc = Rows[row].dref ();
    if (cc == NULL)
    {
        cc = new(BASE_SHARED_SHMINFO) EVw_WFCaptureRow ();
        Rows[row] = *cc;
    }
}

boolean EVW_WFCapture::
DeleteRow (int row)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    boolean return_value = FALSE;

    if (row >= 0)
    {
	EVw_WFCaptureRow *row_ptr = Rows[row].dref ();
	if (row_ptr)
	{
	    delete row_ptr;
	    Rows[row].SetNull(); // help - is this necessary
	    return_value = TRUE;
	}
	Rows.Squeeze(row);
    }
    return return_value;
}

int EVW_WFCapture::
NumRows () const
{
    return Rows.LargestDefined () + 1;
}

const EVw_WFCaptureRow * EVW_WFCapture::
GetRow (int row) const
{
    if ((row >= 0) && (row < NumRows ()))
	return Rows[row].dref ();
    return NULL;
}

void EVW_WFCapture::
SetReferenceSegment (const char *value)
{
}

const char *EVW_WFCapture::
GetReferenceDomainName () const
{
    const char* rval = NULL;
    EVO_PatSetup* patsetup = EV_CURTP->GetActivePatSetup();
    if (patsetup)
    {
        EV_Clocking *clocking = patsetup->GetClockingControl();
        EVP_DomainId domainId(clocking->GetReferenceDomainId());
        if (domainId.Valid())
            return domainId.GetDomainName();
    }
    return rval;
}

int EVW_WFCapture::
GetReferenceDataRatio () const
{
    int rval = 1;
    EVO_PatSetup* patsetup = EV_CURTP->GetActivePatSetup();
    if (patsetup)
    {
        EV_Clocking *clocking = patsetup->GetClockingControl(); 
        rval = clocking->GetReferenceDataRatio();
    }
    return rval;
}

void EVW_WFCapture::
SetStart (const char *value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    Global.SetStart (value);
}

Expr *EVW_WFCapture::
GetStart () const
{
    return Global.GetStart ();
}

void EVW_WFCapture::
SetStop (const char *value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    Global.SetStop (value);
}

Expr *EVW_WFCapture::
GetStop () const
{
    return Global.GetStop ();
}

void EVW_WFCapture::
SetResolution (const char *value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    Global.SetResolution (value);
}

Expr *EVW_WFCapture::
GetResolution () const
{
    return Global.GetResolution ();
}

void EVW_WFCapture::
SetVoltageSteps (const char *value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    Global.SetVoltageSteps (value);
}

Expr *EVW_WFCapture::
GetVoltageSteps () const
{
    return Global.GetVoltageSteps ();
}

void EVW_WFCapture::
SetOnContinuousFunctionCall (UTL_FunctionCall *functionCall)
{
    Global.SetOnContinuousFunctionCall(functionCall);
}

UTL_FunctionCall *EVW_WFCapture::
GetOnContinuousFunctionCall () const
{
    return Global.GetOnContinuousFunctionCall ();
}

void EVW_WFCapture::
ClearOnContinuousFunctionCall ()
{
    Global.ClearOnContinuousFunctionCall ();
}

void EVW_WFCapture::
SetResultDatalog (EVW_WFDataLog *Dlog)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    Global.SetResultDatalog (Dlog);
}

EVW_WFDataLog *EVW_WFCapture::
GetResultDatalog () const
{
    return Global.GetResultDatalog ();
}


void EVW_WFCapture::
SetPins (int row, const char *value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetPins (value);
}

Expr *EVW_WFCapture::
GetPins (int row) const
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetPins ();
    return NULL;
}

void EVW_WFCapture::
SetResponseVOL (int row, const char *value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetResponseVOL (value);
}

Expr *EVW_WFCapture::
GetResponseVOL (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetResponseVOL ();
    return NULL;
}

void EVW_WFCapture::
SetResponseVOH (int row, const char *value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetResponseVOH (value);
}

Expr *EVW_WFCapture::
GetResponseVOH (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetResponseVOH ();
    return NULL;
}

void EVW_WFCapture::
SetScopeLowLevel (int row, const char *value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetScopeLowLevel (value);
}

Expr *EVW_WFCapture::
GetScopeLowLevel (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetScopeLowLevel ();
    return NULL;
}

void EVW_WFCapture::
SetScopeHighLevel (int row, const char *value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetScopeHighLevel (value);
}

Expr *EVW_WFCapture::
GetScopeHighLevel (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetScopeHighLevel ();
    return NULL;
}

void EVW_WFCapture::
SetRowEnable (int row, boolean value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetRowEnable (value);
}

boolean EVW_WFCapture::
GetRowEnable (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetRowEnable ();
    return FALSE;
}

void EVW_WFCapture::
SetBusEnable (int row, boolean value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetBusEnable (value);
}

boolean EVW_WFCapture::
GetBusEnable (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetBusEnable ();
    return FALSE;
}

void EVW_WFCapture::
SetDriveEnable (int row, boolean value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetDriveEnable (value);
}

boolean EVW_WFCapture::
GetDriveEnable (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetDriveEnable ();
    return FALSE;
}

void EVW_WFCapture::
SetResponseEnable (int row, boolean value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetResponseEnable (value);
}

boolean EVW_WFCapture::
GetResponseEnable (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetResponseEnable ();
    return FALSE;
}

void EVW_WFCapture::
SetScopeEnable (int row, boolean value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetScopeEnable (value);
}

boolean EVW_WFCapture::
GetScopeEnable (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetScopeEnable ();
    return FALSE;
}

void EVW_WFCapture::
SetDriveRowSize (int row, int value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetDriveRowSize (value);
}

int EVW_WFCapture::
GetDriveRowSize (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetDriveRowSize ();
    return 0;
}

void EVW_WFCapture::
SetResponseRowSize (int row, int value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetResponseRowSize (value);
}

int EVW_WFCapture::
GetResponseRowSize (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetResponseRowSize ();
    return 0;
}

void EVW_WFCapture::
SetScopeRowSize (int row, int value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetScopeRowSize (value);
}

int EVW_WFCapture::
GetScopeRowSize (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetScopeRowSize ();
    return 0;
}

void EVW_WFCapture::
SetMergeRows (int row, evW_Merge_Type value)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVw_WFCaptureRow *wfcap_row = (EVw_WFCaptureRow *) GetRow (row);
    if (wfcap_row != NULL)
	wfcap_row -> SetMergeRows (value);
}

evW_Merge_Type EVW_WFCapture::
GetMergeRows (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetMergeRows ();
    return EVW_Merge_DriveCompare;
}

unsigned32 EVW_WFCapture::
GetRowDataWord (int row) const
{
    const EVw_WFCaptureRow *wfcap_row = GetRow (row);
    if (wfcap_row != NULL)
	return wfcap_row -> GetRowDataWord ();
    return 0;
}

void EVW_WFCapture::
Advance ()
{
    Notify(EV_INTERTOOL, EV_CHANGE, 1);
}

/* ***************************************************************************** */

void EVW_WFCapture::
DebugDump__vtl (FILE *file, unsigned int indent, const char *) const
{
    fprintf (file, "%sWaveform Capture: %s\n", EV_NS(BaseSharedObject::Indent(indent)), GetName ());
    CacheGlobal.DebugDump (file, indent+1);
    Global.DebugDump (file, indent+1);
    Rows.DebugDump (file, indent+1);
//    if (LocDL != NULL) 
//	LocDL->DebugDump (file, indent+1, "hi");
    fprintf (file, "%sEnd Waveform Capture: %s\n", EV_NS(BaseSharedObject::Indent(indent)), GetName ());
}

/* ***************************************************************************** */

boolean EVW_WFCapture::
IssueCapture ()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    TR_DEBUG2 (WF_CAPTURE, BIT_0, FALSE, "Entering EVW_WFCapture::IssueCapture() - this = %X %s", this, Id ());

    boolean status = EV_Command (EXEC_OBJECT, *this);
    if (status == FALSE)
	ExecState = EVW_FAILING_EXEC;

    TR_DEBUG1 (WF_CAPTURE, BIT_0, FALSE, "Exiting EVW_WFCapture::IssueCapture() - returning %s", BooleanName (status));
    return status;
}

/* ***************************************************************************** */

