#include <EVm_ChanMapImp.h>
#include <EVm_ChanMapPattern.h>
#include <EVm_Iterator.h>

#include "PatternList.h"
#include "FXConst.h"
#include "vector"
#include "map"
#include <VirtualSlotTable.h>


static inline int MSDPinListGetNumber (const char ** str )
{
    int num = 0;

    if ( !isdigit(**str) )
        return -1;

    for (; isdigit(**str); (*str)++)
    {
        num *= 10;
        num += **str - '0';
    }

    return num;
}

static inline bool MSDPinListIsSeparator (const char ** str)
{
    char seps[]   = " ,\t\n";

	bool isSep, status = false;
	char * sep;

	do
	{
		if ( !(**str) )		// EoL is a separator, however we do not wish to advance beyond that.
			return true;

		sep = seps;
		isSep = false;

		while (*sep && !isSep)
		{
			if ( **str == *sep )
			{
			  isSep = true;
			  status = true;
			}
	        sep++;
		}

		if ( isSep )
			(*str)++;
	}
	while (isSep);

    return status;
}


EV_Pgid MSDChanMapPgid(const ChannelMap* chmap, bool replicateAllPecs)
{
    const char* chmapName = chmap->Name();
    EV_Pgid result = MSDFindPgidByName(chmapName);
    if (result == EV_Pgid::NIL || TR_NULL_PIN == (int)result) {

        result = MSDCreateTmpPgid();
    
        EV_Pgid pgid;
        const Pin *pin;
        pin = chmap->FirstPin();
    
        while (pin != 0) {
            pgid = MSDPinValueToPgid(pin->Value(), replicateAllPecs);
            result += pgid;
    
            pin = (const Pin *) pin->Next();
        }
    }
    return result;
}

EV_Pgid MSDPatternLabelPgid(const Pattern* p, bool replicateAllPecs)
{
// scan all Pattern Label Channel Maps
    EV_Pgid result = MSDCreateTmpPgid();
    
    int numPins = result.NumPins();
    EV_Pgid pgid;
    ev_SiteInfo sitesInfo = MSDGetSiteInfo(MSD_LOADED_SITES);

    const ChannelMap  *plchmap  = p->FirstPatternLabelChannelMap();
    
    while (plchmap != 0) {
        pgid = MSDChanMapPgid(plchmap, replicateAllPecs);
        result += pgid;

        plchmap = (ChannelMap*) plchmap->Next();
	}

    return result;
}


EV_Pgid EVm_ChannelToPgid(int chan)
{
    EV_Pgid result(EV_MAX_POSSIBLE_PINS + chan);
    return result;
}

bool msd_is_valid_pin(const EV_Pgid& pin)
{
	bool result = true;
    int chan, vslot;
	MsdChannelIterator i(pin, MSD_LOADED_SITES);
	i.Start();
	while (result && !i.Done()) {
        chan = i.Channel();
        vslot = int((i.Channel()/Num_MSD_Pins_per_PEC)& Num_MSD_Slot_Mask);
		if (msd_GetPecPhysicalSlot(vslot) < 0)
			result = false;
        i.Next();
	}
	return result;
}


int32 MultiIntToInt(ev_multi_int32& result_multi) {
	    ev_SiteInfo sitesInfo = MSDGetSiteInfo(MSD_ACTIVE_SITES);
	    ev_SiteIterator siteIter(sitesInfo);
		int site = siteIter.Start();	
		int32 result = result_multi[site];
		return result;
}

