#include <EVm_ChanMap.h>
#include <EVm_ChanMapImp.h>
#include <FXConst.h>
#include <IMasterList.h>
#include <EvPinResource.h>
#include <IPinGroup.h>

// System-dependent implementations of functions related to converting
// pattern channel maps to Pgids
#include <Pgid.hxx>
//#include "TestProg.hxx"

EV_Pgid MSDCreateTmpPgid()
{
	return EV_Pgid(TR_NULL_PIN);
}

EV_Pgid MSDCreatePgid()
{
	return MSDCreateTmpPgid();
}


// The LockPgid/UnlockPgid are meaningful only in TestScape
// because it does not allow direct modification of persistent pgid contents
void MSDLockPgid(EV_Pgid& pgid)
{
	pgid.Attach();
}

void MSDUnlockPgid(EV_Pgid& pgid)
{
	pgid.Detach();
}

ev_SiteInfo MSDGetSiteInfo(MSD_SITE_INFO_TYPE siteInfoType)
{
    switch (siteInfoType) {
    case MSD_LOADED_SITES:
		return ISiteInfo (ISiteAvailable);
    case MSD_ENABLED_SITES:
    case MSD_ACTIVE_SITES:
		return ISiteInfo (ISiteEnabled);
    }

    return ISiteInfo(ISiteAll);
}

EV_Pgid MSDPinValueToPgid(unsigned long value, bool replicateAllPECs)
{
    // This function implements CX digital convention that pins in the pattern are addressed by their
    // channel at site 1

	// Under Windows Digital System was using virtual pins
    if (!replicateAllPECs) 
        return EV_Pgid(value);
    else {
        EV_Pgid result = MSDCreateTmpPgid();
        int chan = value % Num_MSD_Pins_per_PEC;
        while (chan < Num_MSD_Pins) {
            EV_Pgid pgid = EVm_ChannelToPgid(chan);
            if (msd_is_valid_pin(pgid))         
                result += pgid;
			chan += Num_MSD_Pins_per_PEC;
        }
        if (result.NumPins() > 0) 
            return result;    
        else
            return EV_Pgid::NIL;
    }
}

EV_Pgid MSDFindPgidByName(const char* name)
{    
    return EV_Pgid::NameToPin(name);
}

static EvResource * GetFxMap ( void )
{
	EvResource * map = (EvResource *)IMasterList::GetPinMapping(EV_INSTRUMENT);

	if (!map)
	{
		map = new EvResource;
		IMasterList::SetPinMapping (EV_INSTRUMENT, (IPinResource*)map);
	}

	return map;
}

MSD_STATUS EVm_MapDUTPin(const int pin, const int chans[], const ev_SiteInfo siteInfo)
{
	EvResource * map = GetFxMap();

	ev_SiteIterator i(siteInfo);
	for (int site = i.Start(); !i.Done(); site = i.Next())
		map->PinUpdate (pin, chans[site - 1], site);

	return MSD_OK;
}

MSD_STATUS EVm_MapDUTPin(const int pin, const ev_SiteNumber site, const int chan)
{
	EvResource * map = GetFxMap();
	map->PinUpdate (pin, chan, site);
	return MSD_OK;
}

MSD_STATUS EVm_SetPinName (const int pin, const char* name)
{
	IPin ipin(pin, EV_INSTRUMENT);
	ipin.SetName(name);
	if (ipin.Attach())
		return MSD_OK;
	else
		return MSD_ERROR;
}

MSD_STATUS EVm_UnMapDUTPin (const int pin)
{
	EvResource * map = GetFxMap();
	map->UnmapPin(pin, ev_AllSites);
	return MSD_OK;
}

MSD_ETIC_API MSD_STATUS EVm_UnMap(void)
{
	IMasterList::RemovePinMapping (EV_INSTRUMENT);
	return MSD_OK;
}

MSD_STATUS EVm_EnableSite ( const ev_SiteNumber siteNum )
{
	return (IMasterList::EnableSite ((ISiteNumber)siteNum))?MSD_OK:MSD_ERROR;
}

MSD_STATUS EVm_DisableSite ( const ev_SiteNumber siteNum )
{
	return (IMasterList::DisableSite ((ISiteNumber)siteNum))?MSD_OK:MSD_ERROR;
}

MSD_STATUS EVm_SelectSite	( const ev_SiteNumber siteNum )
{
	return (IMasterList::SetCurrentSite ((ISiteNumber)siteNum))?MSD_OK:MSD_ERROR; 
}

MSD_STATUS EVm_SetEnabledSites ( ev_SiteInfo sites)
{
	return (IMasterList::SetSitesEnabledMask (sites))?MSD_OK:MSD_ERROR; 
}
	
MSD_STATUS EVm_SetSiteLoaded ( const ev_SiteNumber siteNum)
{
	IMasterList::SetSiteAvailable (siteNum);
	return MSD_OK;
}

MSD_STATUS EVm_SetLoadedSites ( const ev_SiteInfo sites)
{
	return (IMasterList::SetSitesAvailableMask (sites))?MSD_OK:MSD_ERROR; 
}

void MSDDeallocatePgid(EV_Pgid pgid)
{
	pgid.Detach();
}

int MsdObjectID()
{
    return 0;
}
