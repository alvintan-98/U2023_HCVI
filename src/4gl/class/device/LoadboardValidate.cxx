#include "Device.hxx"
#include "TestProg.hxx"
#include "PinSupport.h"
#include <sstream>
#include "dev/UTLResourceManager.h" // /vobs/idriver/include/dev  impl in idrivers/common

ostream& operator<< (ostream& out, ev_SiteInfo& siteInfo)
{
    ev_SiteNumber currentSite;
    int notFirst = 0;
    int index = 0;
    while ((currentSite = siteInfo.NextSite(index)) != ev_NoSite)
        out << ((notFirst++) ? ", " : "") << currentSite;
    return out;
}


 /* ***************************************************************************** */
bool Loadboard::
ValidatePinTypes() const
{
    bool rval = true;
    // validate that the pins in each pin type pin list are
    // pins in the current adapterboard that point to that
    // pin type
    std::vector<BaseSymbol *> ptVector = EV_GetObjectPtrVector(EV_PIN_TYPE, NULL, TRUE);
    for (auto ptVectorIter = ptVector.begin(); ptVectorIter != ptVector.end(); ptVectorIter++)
    {
        EVO_PinType *pt = static_cast<EVO_PinType*>(*ptVectorIter);
        EV_Pgid ptpgid = pt->GetPGID();
        vector<int> pinTypePins = ptpgid.GetPinVector();
        for (auto pinTypePinsIter = pinTypePins.begin(); pinTypePinsIter != pinTypePins.end(); 
              pinTypePinsIter++)
        {
            int pin_pgid = *pinTypePinsIter;
            if (!IS_PIN(pin_pgid))
            {
                ostringstream errMsg;
                errMsg << "Loadboard::ValidateLoadboard()  " << GetName() 
                << " the pgid: " << *pinTypePinsIter;
                errMsg << " is in the pin group for pin type " << pt->GetName();
                errMsg << " but " << *pinTypePinsIter << " is not a valid pgid.";
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                rval = false;
                continue;
            }
            const char *pinName = EV_NS(EV_Pgid(pin_pgid).GetName());
            const PackagePin *pp = const_cast<Loadboard*>(this)->GetPin(*pinTypePinsIter, true);
            if (!pp)
            {
                ostringstream errMsg;
                errMsg << "Loadboard::ValidateLoadboard() the pin: " << pinName;
                errMsg << " is in the pin group for pin type " << pt->GetName();
                errMsg << " but is not in the loadboard " << GetName();
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                rval = false;
                continue;
            }
            const EVO_PinType* pppt = static_cast<const EVO_PinType*>(pp->GetPinTypePtr());
            if (pt != pppt)
            {
                ostringstream errMsg;
                errMsg << "Loadboard::ValidateLoadboard() the pin: " << pinName;
                errMsg << " is in the pin group for pin type " << pt->GetName();
                errMsg << " but the package pin in loadboard " << GetName();
                errMsg << " has the pin type " << (pppt ? pppt->GetName() : "<NULL>");
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                rval = false;
            }
        }
    }
    return rval;
}

// Validate the loadboard contents. This is for unit testing
bool Loadboard::
ValidateLoadboard() const
{
    bool rval = true;
    cout << "ValidateLoadboard on " << GetName() << endl;

    if (EV_CURTP->GetActiveLoadboard() != this)  // Validation won't pass unless this is the active adapterboard
    {
        ostringstream errMsg;
        errMsg << "Loadboard::ValidateLoadboard() on Loadboard: " << GetName()
               << " loadboard needs to be the ActiveLoadboard.";
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
        return false;
    }
    if (((EV_CURTP->TestChangeFlags(EVG_LOADBOARD_SWAP
                                    | EVG_PIN_TYPE_CHANGE
                                    | EVG_LB_NEEDS_RESOLVE
                                    | EVG_LOADED_SITE_CHANGE
                                    | EVG_LOADBOARD_CHANGE)) != 0))
    {
        ostringstream errMsg;
        errMsg << "Loadboard::ValidateLoadboard() adapterboard needs to be resolved.";
        UTL_ReportError (UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str());
        return false;
    }
    UTL_RESOURCE_MANAGER *rsrcMgr = UTL_RESOURCE_MANAGER::instance();
    int maxSite = MaxSite;

    ev_SiteInfo& LoadedSites = EV_CURTP->GetLoadedSites();
    ev_SiteIterator Iter(LoadedSites);
    //
    // Pin group
    EV_Pgid lbPinGroup(GetGroupID());
    if (!lbPinGroup.Valid() || !lbPinGroup.IsGroup())
    {
        ostringstream errMsg;
        errMsg << "Loadboard::ValidateLoadboard() loadboard pin group is not a valid pin group.";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
        rval = false;
    }
    std::set<int> lbPinGroupSet;
    std::vector<int> lbPinGroupVector = lbPinGroup.GetPinVector();
    lbPinGroupSet.insert(lbPinGroupVector.begin(), lbPinGroupVector.end());
    std::set<int> lbPinSet;
    for (int jj = 0; jj < NumberOfPins; jj++)
    {
        const PackagePin *lp = GetPin(jj);
        if (lp)
            lbPinSet.insert(lp->GetPgid());
    }
    if (lbPinGroupSet != lbPinSet)
    {
        ostringstream errMsg;
        errMsg << "Loadboard::ValidateLoadboard() loadboard pin group has different pins than the loadboard.";
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
        rval = false;
    }
    //
    // Pin loop
    for (int jj = 0; jj < NumberOfPins; jj++)
    {
        PackagePin *lp = Pin[jj].dref();
        if (!lp)
            continue;

        // Validate package pin index matches the index into the loadboard package pin array
        if (lp->GetIndex() != jj)
        {
            ostringstream errMsg;
            errMsg << "Loadboard::ValidateLoadboard() package pin " << jj << " does not have the correct index.";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = false;
        }
        EVO_Pin *pin = static_cast<EVO_Pin*>(lp->GetPinPtr());
        if (!pin)
        {
            ostringstream errMsg;
            errMsg << "Loadboard::ValidateLoadboard() package pin " << jj << " does not have an EVO_Pin object.";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = false;
            continue;
        }
        const char *pinName = lp->GetPinName();
        if (!PinIsInLoadboard(pin))
        {
            ostringstream errMsg;
            errMsg << "Loadboard::ValidateLoadboard()  pin " << EV_NS(pinName) << " is not in the active loadboard";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = false;
        }
        UTL::PinM pinM(pinName);
        if (!pinM.Valid())
        {
            ostringstream errMsg;
            errMsg << "Loadboard::ValidateLoadboard() pin " << EV_NS(pinName) << " is not a valid PinM";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = false;
            continue;
        }
        EV_Pgid pin_pgid = UTL_GetPgidFromPinM(pinM);
        if (!IS_PIN((int)pin_pgid))
        {
            ostringstream errMsg;
            errMsg << "Loadboard::ValidateLoadboard() pin " << EV_NS(pinName) << " pgid " << (int)pin_pgid << " is not a valid pin pgid.";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = false;
        }
        if ((int)pin_pgid != lp->GetPgid())
        {
            ostringstream errMsg;
            errMsg << "Loadboard::ValidateLoadboard() pin " << EV_NS(pinName) << " pgid " << (int)pin_pgid << " does not match the pgid cached in the packagePin: " << lp->GetPgid();
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = false;
        }
        if (!lbPinGroup.ElementOf(pin_pgid))
        {
            ostringstream errMsg;
            errMsg << "Loadboard::ValidateLoadboard() pin " << EV_NS(pinName) << " pgid " << (int)pin_pgid << " is not a member of the loadboard's pin group.";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = false;
        }
        EVO_Pin *evoPin = static_cast<EVO_Pin *>(TR_FindSymbol(pinName, EV_PIN));
        if (evoPin->GetPinNumber() != (int)pin_pgid)
        {
            ostringstream errMsg;
            errMsg << "Loadboard::ValidateLoadboard() pin " << EV_NS(pinName) << " pgid " << (int)pin_pgid << " does not match the value in the EVO_Pin expression.";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = false;
        }
        if (evoPin != EV_CURTP->GetPin(pin_pgid))
        {
            ostringstream errMsg;
            errMsg << "Loadboard::ValidateLoadboard() pin " << EV_NS(pinName) << " GetPin on pgid " << (int)pin_pgid << " does not retrieve correct EVO_Pin.";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = false;
        }

        const EVO_PinType* pppt = static_cast<const EVO_PinType*>(lp->GetPinTypePtr());
        if (!pppt)
        {
            ostringstream errMsg;
            errMsg << "Loadboard::ValidateLoadboard() the pin: " << EV_NS(pinName)
                   << " in the loadboard " << GetName()
                   << " has no pin type assigned.";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
            rval = false;
        }
        else if (pppt->GetType() != NULL_PIN) // don't bother with these validations for null pins
        {
            EV_Pgid ptpgid = pppt->GetPGID();
            if (!ptpgid.ElementOf(pin_pgid))
            {
                ostringstream errMsg;
                errMsg << "Loadboard::ValidateLoadboard() the pin: " << EV_NS(pinName)
                       << " in the loadboard " << GetName()
                       << " has the pin type " << EV_NS(ptpgid.GetName())
                       << " but is not in that pin type's pin group.";
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                rval = false;
            }
            // pin type constraint index lookup by pgid
            const EVO_PTConstraint *ptc = pppt ? pppt->GetConstraint() : NULL;
            int csind = ptc ? ptc->GetElementNum() : -1;
            if (EV_CURTP->GetCSIndex(pin_pgid) != csind)
            {
                ostringstream errMsg;
                errMsg << "Loadboard::ValidateLoadboard() the pin: " << EV_NS(pinName)
                       << " in the loadboard " << GetName()
                       << " has the pin type " << EV_NS(ptpgid.GetName())
                       << " but the CSIndex lookup for that pin in EV_CURTP does not match.";
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                rval = false;
            }
        }
        std::set<string> instrumentNamesForPin; 
        Connection *conn = lp->GetConnection(0);
        for (int idx = 0; idx < conn->GetNumInstruments(); idx++)
            instrumentNamesForPin.insert(conn->GetInstrumentName(idx));

        //
        // Validate that the resource specified in the ascii syntax is the one that got assigned
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        {
            utl_PinSRec pinSRec = UTL_GetPinRecFromPinM(pinM, (UTL::SITE)site);
            //
            // Special handling for NULL pins, they should have -1 as the resource id
            if (pppt->GetType() == NULL_PIN)
            {
                if (pinSRec.GetResource() != -1)
                {
                    ostringstream errMsg;
                    errMsg << "Loadboard::ValidateLoadboard() the pin: " << EV_NS(pinName)
                           << " in the loadboard " << GetName()
                           << " has the pin type NULL but the resource is " 
                           << pinSRec.GetResource() << " (should be -1).";
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                    rval = false;
                }
                continue; // skip the rest of the resource tests on this pin
            }
            TsCh *tsCh = (conn->GetMaxTCSite() == 1) ? conn->GetTsCh(UTL::SITE_1) : conn->GetTsCh(site); 
            if (!tsCh) continue; // can happen with null pins
            string lbResourceName = tsCh->GetTCStr();
            bool legalSlotInTester = (lbResourceName[0] == '@') || (rsrcMgr->GetResource(lbResourceName) >= 0);

            if (legalSlotInTester && lbResourceName != (const char *)(pinSRec.GetResourceName()))
            {
                ostringstream errMsg;
                errMsg << "Loadboard::ValidateLoadboard() pin " << EV_NS(pinName) << " site " << site
                       << " una specified resource: " << lbResourceName 
                       << " does not match the assigned resource name " << pinSRec.GetResourceName();
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                rval = false;
            }
            else if (lbResourceName[0] == '@')
            {
                int rsrcType = rsrcMgr->GetResourceType( pinSRec.GetResource() );
                const char* rsrcTypeName = rsrcMgr->GetResourceTypeName( rsrcType );

                // @ syntax. Verify that the syncToConfig flag is set and the hwtype is one of the
                // types in the instrument list.
                if (instrumentNamesForPin.count(rsrcTypeName) == 0)
                {
                    ostringstream errMsg;
                    errMsg << "Loadboard::ValidateLoadboard() pin " << EV_NS(pinName) << " site " << site 
                           << " una specified resource with @ syntax: " << lbResourceName 
                           << " has been assigned a resource of type " << rsrcTypeName
                           << " which is not in the list of instrument types for the pin.";
                    UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                    rval = false;
                }
            }
            int instance = evX_ResourceInstance(ev_TesterResource(tsCh->GetTC()));
            int pinLogInstance = EV_CURTP->GetPinLog(pin_pgid, site);
            if (legalSlotInTester && instance != pinLogInstance)
            {
                ostringstream errMsg;
                errMsg << "Loadboard::ValidateLoadboard() pin " << EV_NS(pinName) << " site " << site 
                       << " is assigned tester resource: " << tsCh->GetTC() 
                       << " but the TestProg lookup for that pin/site contains " << pinLogInstance;
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                rval = false;
            }
            else if (!legalSlotInTester && pinLogInstance != EV_NULL_CONFIG)
            {
                ostringstream errMsg;
                errMsg << "Loadboard::ValidateLoadboard() pin " << EV_NS(pinName) << " site " << site 
                       << " is assigned tester resource: " << tsCh->GetTCStr() 
                       << " which does not exist, but the TestProg lookup is not EV_NULL_CONFIG";
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errMsg.str().c_str());
                rval = false;
            }
        }
    }
    rval |= ValidatePinTypes();
    return rval;
}

