#include "EVm_ChanMap.h"

// System-dependent implementations of functions related to converting
// pattern channel maps to Pgids
#include "TestProg.hxx"
#include "EVO_Msd.hxx"
#include "FXConst.h"

EV_Pgid MSDCreateTmpPgid()
{
    EV_Pgid result = EV_CURTP -> ev_GetCachedPgid ();

    return result;
}

EV_Pgid MSDCreatePgid()
{
    EV_Pgid pgid;
    pgid.Allocate();

    return pgid;
}

EV_Pgid MSDFindPgidByName(const char* name)
{    
    char *tmpName = (char*)name; // to work around char* parameter in EV_Pgid::NameToPin()
    EV_Pgid result = EV_Pgid::NameToPin(tmpName);

    if (TR_NULL_PIN == (int) result)
        return EV_Pgid::NIL;

    return result;
}

void MSDDeallocatePgid(EV_Pgid pgid)
{
    if (IS_PGID(((int)pgid)))
    {
        ev_PG_Deallocate(pgid);
    }
}

void MSDLockPgid(EV_Pgid& pgid)
{
    // On enVision do nothing
    //pgid; // supress warning
}

void MSDUnlockPgid(EV_Pgid& pgid)
{
    // On enVision do nothing
    //pgid; // supress warning
}

ev_SiteInfo MSDGetSiteInfo(MSD_SITE_INFO_TYPE siteInfoType)
{
    ev_SiteInfo sitesInfo;
    switch (siteInfoType) {
    case MSD_LOADED_SITES: 
        sitesInfo = EV_CURTP->GetLoadedSites();
        break;
    case MSD_ENABLED_SITES:
        sitesInfo = EV_CURTP->GetEnabledSites();
        break;
    case MSD_ACTIVE_SITES:
        sitesInfo = EV_CURTP->GetActiveSites();
        break;
    }
    return sitesInfo;
}

EV_Pgid MSDPinValueToPgid(unsigned int value, bool replicateAllPecs)
{
    // This function imlements CX digital convention that pins in the pattern are addressed by their
    // channel at site 1

    int32 chan = value;
    int32 site;
    int32 pin;
    EV_Pgid result = MSDCreateTmpPgid();

    if (replicateAllPecs) {
        chan = value % Num_MSD_Pins_per_PEC;
        while (chan < Num_MSD_Pins) {
            EV_Pgid pgid = EVm_ChannelToPgid(chan);
            if (msd_is_valid_pin(pgid))         
                result += pgid;
			chan += Num_MSD_Pins_per_PEC;
        }
    }
    else {
        if (EV_CURTP->GetTCLocP(chan, pin, site) && (site == 1)) {
            EV_Pgid pgid(pin);
            if (msd_is_valid_pin(pgid))         
                return pgid;
        }
    }

    if (result.NumPins() > 0) 
        return result;    
    else
        return EV_Pgid::NIL;
}


MSD_STATUS EVm_MapDUTPin(const int pin, const ev_SiteNumber site, const int chan)
{
	//TO DO: implement EVm_MapDUTPin(const int pin, const ISiteNumber site, const int chan)
	return MSD_OK;
}


MSD_STATUS EVm_SetEnabledSites ( ev_SiteInfo sites)
{
	//TO DO: implement EVm_SetEnabledSites ( ev_SiteInfo sites)
	return MSD_OK;
}
	
MSD_STATUS EVm_SetLoadedSites ( const ev_SiteInfo sites)
{
	//TO DO: implement EVm_SetLoadedSites ( const ev_SiteInfo sites)
	return MSD_OK;
}


int MsdObjectID()
{
    EVO_MSD* activeMsdObject;
    if (EV_CURTP != NULL && (activeMsdObject = EV_CURTP->GetActiveMSD()) != NULL)
        return activeMsdObject->GetMSDId();
    else
        return 0;
}

