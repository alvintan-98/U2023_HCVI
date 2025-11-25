
//   History:
//     11-17-95  vas  Revised ConvertIndex() for DPS/CBITS mapping
//      8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
//                    Remove unneeded S_TPA #defines.
//     12-16-02  vas  Revised for digital pin expansion above 1024 (SPR LTXun23525)
//


// Get the context from the proper source TMS/TPA
#if defined(TMS)
#include <tms/TMSContext.hxx>
#else
#include <tpa_context.h>
#endif

void evMultiPinMap::
ResetMapping(int OneToOne, ev_SiteNumber site)
{
	TR_DEBUG2(TR_PIN_GRP_DEBUG, BIT_26, 0, "evMultiPinMap::ResetMapping() this = %08x site = %d", this, site);
	int cnt = 1;
	int max_site = ev_MaxSite;
	if (site != ev_AllSites) {	/* control the loop so it only does one */
		cnt = site;
		max_site = site;
	}
	while(cnt <= max_site) {
		if (Map[cnt] != (evPinMap *) NULL) {
			Map[cnt]->ResetMapping(OneToOne);
		}
		cnt++;
	}
}


evMultiPinMap:: 
evMultiPinMap()
{
	Map[0] = new evPinMap;
	Map[1] = new evPinMap;	/* since the default mapping is for site 1 */

	for (int cnt = 2; cnt <= ev_MaxSite; cnt++) {
		Map[cnt] = (evPinMap *) NULL;
	}
}


evMultiPinMap:: 
evMultiPinMap(evMultiPinMap &MultiPinMap)
{
	for (int cnt = 0; cnt <= ev_MaxSite; cnt++) {
		Map[cnt] = new evPinMap(*(MultiPinMap.Map[cnt]));
	}
}


evMultiPinMap:: 
~evMultiPinMap()
{
	for(int cnt = 0; cnt <= ev_MaxSite; cnt++) {
		if (Map[cnt] != NULL) {
			delete (Map[cnt]);
			Map[cnt] = NULL;
		}
	}
}


void evMultiPinMap::
SetMapping(int size, int *pins, int *mapping, ev_SiteNumber site)
{
	TR_DEBUG5(TR_PIN_GRP_DEBUG, BIT_26, 0, "evMultiPinMap::SetMapping(int, int) this = %08x size = %d pins=%08x mapping=%008x site = %d", this, size, pins, mapping, site);
	if (ValidSite(site)) {
		if (Map[site] == NULL) {
			Map[site] = new evPinMap;
		}
		Map[site]->SetMapping(size, pins, mapping);
	}
}


void evMultiPinMap::
SetMapping(int size, evPin *pins, const evMultiPinMap &PinMap)
{
	TR_DEBUG3(TR_PIN_GRP_DEBUG, BIT_26, 0, "evMultiPinMap::SetMapping(evPin, evMultiPinMap) this = %08x size = %d pins=%08x ", this, size, pins);
	for(int cnt = 0; cnt <= ev_MaxSite; cnt++) {
		if (PinMap.Map[cnt] != (evPinMap *) NULL) {
			if (Map[cnt] == NULL) {
				Map[cnt] = new evPinMap;
			}
			Map[cnt]->SetMapping(size, pins, PinMap.Map[cnt]);
		}
	}
}

void evMultiPinMap::
SetWorkingMap(ev_PackedSiteInfo &Sites)
{
	TR_DEBUG3(TR_PIN_GRP_DEBUG, BIT_25, 0, "evMultiPinMap::SetWorkingMap() this = %08x from %08x %d", this, WorkingMap, 
		(TRUE ? DebugDump(), 0:1));
	if (WorkingMap != this || ActiveWorkingSites != Sites) { 
		int cnt = 0;
		/* need to recalculate the ActiveWorkingIndex */
		int site = 0;
		ev_SiteIndexT word_index = 0;
		site = Sites.NextSite(word_index);
		while (site != ev_NoSite) {
			ActiveWorkingIndex[cnt++] = site;
			site = Sites.NextSite(word_index);
		}
		ActiveWorkingIndex[cnt] = ev_NoSite;
		ActiveWorkingSites = Sites;
		WorkingMap = this;
	}
}

void evMultiPinMap::
SinglePinUpdate (int From, int To)
{
#if defined(TMS)

	// What do we do about multi-site for TMSs?

#else  /* TMS */
	int site = 0;
	ev_SiteIndexT word_index = 0;
	site = cxt -> LoadedSites.NextSite (word_index);
	while (site != ev_NoSite) {
		Map[site] -> SinglePinUpdate (From, To, cxt -> PinMap ().Map[site]);
		site = cxt -> LoadedSites.NextSite (word_index);
	}
#endif /* TMS */	
	From = From;
	To = To;      	    //Added to remove compiler warning	
}

int evMultiPinMap::
GetMappedTesterChannel(const evPin &pin, int &site, int& site_index)
{

#if defined(SPECIAL_DEBUG)
	TR_DEBUG4(TR_PIN_GRP_DEBUG, BIT_24, 0, "evMultiPinMap::GetMappedTesterChannel() pin=%d site=%d site_index = %d (%x)", pin.Get(), site, site_index, ActiveWorkingIndex[site_index]);
#endif /* SPECIAL_DEBUG */

	for(site = ActiveWorkingIndex[site_index++]; site != ev_NoSite; site = ActiveWorkingIndex[site_index++]) {
#if defined(TMS)
		int channel = pin.MapToTestCh(site);
#else
		int channel = (evTestChAttrFilter::IsFilterAttrSet ()) ? pin.MapToFilteredTestCh(site) : pin.MapToTestCh(site);
#endif
		if (channel != TR_NULL_PIN) {
			if (pin.Get() >= EV_MAX_EVPIN_NUMBER) {
				site = ev_NoSite;
			}
#if defined(SPECIAL_DEBUG)
			TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_24, 0, "evMultiPinMap::GetMappedTesterChannel() return channel = %d", channel);
#endif /* SPECIAL_DEBUG */
			return channel;
		}
	}
	return TR_NULL_PIN;
}

int evMultiPinMap::
GetTesterChannel(const evPin &pin, int &site, int &site_index)
{
#if defined(SPECIAL_DEBUG)
	TR_DEBUG4(TR_PIN_GRP_DEBUG, BIT_24, 0, "evMultiPinMap::GetTesterChannel() pin=%d site=%d site_index = %d (%x)", pin.Get(), site, site_index, ActiveWorkingIndex[site_index]);
#endif /* SPECIAL_DEBUG */

	for(site = ActiveWorkingIndex[site_index++]; site != ev_NoSite; site = ActiveWorkingIndex[site_index++]) {
		int channel = pin.Get();
		if (channel != TR_NULL_PIN) {
			site = ev_NoSite;
                        if (channel >= EV_MAX_POSSIBLE_PINS) {
				channel = channel - EV_MAX_POSSIBLE_PINS;
			}
#if !defined(TMS)
			// After site and channel has been updated, check for filter matching
			channel = evTestChAttrFilter::CheckFilterAttr (channel);
#endif
#if defined(SPECIAL_DEBUG)
			TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_24, 0, "evMultiPinMap::GetTesterChannel() return channel = %d", channel);
#endif /* SPECIAL_DEBUG */
                        return (channel);
		}
	} 
	return TR_NULL_PIN;
}

int evMultiPinMap::
GetFilteredMapped(const evPin &pin, ev_SiteNumber Site) const
{
	int mapped_channel = TR_NULL_PIN;
	if (Map[Site] != NULL) {
		mapped_channel = (int)Map[Site]->GetInt(pin);
#if !defined(TMS)
		mapped_channel = evTestChAttrFilter::CheckFilterAttr (mapped_channel);
#endif
	}
	return (mapped_channel);
}

// int evMultiPinMap::
// GetFilteredMappedTesterChannel(const evPin &pin, int &site, int& site_index)
// {

// #if defined(SPECIAL_DEBUG)
// 	TR_DEBUG4(TR_PIN_GRP_DEBUG, BIT_24, 0, "evMultiPinMap::GetFilteredMappedTesterChannel() pin=%d site=%d site_index = %d (%x)", pin.Get(), site, site_index, ActiveWorkingIndex[site_index]);
// #endif /* SPECIAL_DEBUG */

// 	for(site = ActiveWorkingIndex[site_index++]; site != ev_NoSite; site = ActiveWorkingIndex[site_index++]) {
// 		int channel = pin.MapToFilteredTestCh(site);
// 		if (channel != TR_NULL_PIN) {
// 			if (pin.Get() >= EV_MAX_EVPIN_NUMBER) {
// 				site = ev_NoSite;
// 			}
// #if defined(SPECIAL_DEBUG)
// 			TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_24, 0, "evMultiPinMap::GetFilteredMappedTesterChannel() return channel = %d", channel);
// #endif /* SPECIAL_DEBUG */
// 			return channel;
// 		}
// 	}
// 	return TR_NULL_PIN;
// }

// int evMultiPinMap::
// GetFilteredTesterChannel(const evPin &pin, int &site, int &site_index)
// {
// #if defined(SPECIAL_DEBUG)
// 	TR_DEBUG4(TR_PIN_GRP_DEBUG, BIT_24, 0, "evMultiPinMap::GetFilteredTesterChannel() pin=%d site=%d site_index = %d (%x)", pin.Get(), site, site_index, ActiveWorkingIndex[site_index]);
// #endif /* SPECIAL_DEBUG */

// 	for(site = ActiveWorkingIndex[site_index++]; site != ev_NoSite; site = ActiveWorkingIndex[site_index++]) {
// 		int channel = pin.Get();
// 		if (channel != TR_NULL_PIN) {
// 			site = ev_NoSite;
//                         if (channel >= EV_MAX_POSSIBLE_PINS) {
// 				channel = channel - EV_MAX_POSSIBLE_PINS;
// 			}
// #if !defined(TMS)
// 			// After site and channel has been updated, check for filter matching
// 			channel = evTestChAttrFilter::CheckFilterAttr (channel);
// #endif
// #if defined(SPECIAL_DEBUG)
// 			TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_24, 0, "evMultiPinMap::GetFilteredTesterChannel() return channel = %d", channel);
// #endif /* SPECIAL_DEBUG */
//                         return (channel);
// 		}
// 	}
// 	return TR_NULL_PIN;
// }

void evMultiPinMap::
DebugDump(FILE *file, int indent) const
{
	fprintf(file,"%sevMultiPinMap(%p)size=%zd AllPinWriteMap=%p NormalMap=%p WorkingMap=%p:\n", 
			EV_NS(ev_Indent(indent)), this, sizeof(evMultiPinMap), AllPinWriteMap, 
			NormalMap, WorkingMap);
	for(int cnt = 0; cnt <= ev_MaxSite; cnt++) {
		if (Map[cnt] != NULL) {
			fprintf(file,"%sSite %d:\n", EV_NS(ev_Indent(indent)), cnt);
			Map[cnt]->DebugDump(file, indent);
		}
	}
}

evPinMap:: 
~evPinMap()
{
#if defined(SPECIAL_DEBUG)
	TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_28, 0,"evPinMap::~evPinMap() this = %x", this);
#endif /* SPECIAL_DEBUG */
}

void evPinMap::
DebugDump(FILE *file, int indent)
{
	int last_tr_null_pin = -1;
	fprintf(file,"%sevPinMap(%08tX)size = %zd :  ", EV_NS(ev_Indent(indent)), (uintptr_t)this, sizeof(evPinMap));
	int cnt = 0;
	for( cnt = 0; cnt < EV_MAX_POSSIBLE_PINS; cnt++) {
		if (Channel[cnt] != TR_NULL_PIN) {
			if (last_tr_null_pin != -1) {
				if (last_tr_null_pin == (cnt -1)){
					fprintf(file,"-**- ");
				} else fprintf(file,"(%d to %d -**-) ", last_tr_null_pin, cnt-1);
				last_tr_null_pin = -1;
			}
			fprintf(file,"%04d ", (int)Channel[cnt]);
		} else {
			if (last_tr_null_pin == -1) {
				last_tr_null_pin = cnt;
			}
		}
	}
	if (last_tr_null_pin != -1) {
		if (last_tr_null_pin == (cnt -1)){
			fprintf(file,"-**- ");
		} else fprintf(file,"(%d to %d -**-) ", last_tr_null_pin, cnt-1);
		last_tr_null_pin = -1;
	}
	fprintf(file,"\n");
}

#if !defined(TMS)
/***************************************************************************************/
/* Convert the tester channnel number of the adapter board to one normalized for each  */
/* TPA. All tester channels start at 0 for each TPA.                                   */

int get_chan_for_tpa(int ch_num)
{
    if (ch_num == TR_NULL_PIN)
	return TR_NULL_PIN;
    else {
	if (ch_num < EV_NUM_LOGIC_PINS) {
	    /* PE tester channel */
	    ch_num -= PINS_PER_TPA * physical_tpa_number;
	    if ((ch_num >= 0) && (ch_num < PINS_PER_TPA))
		return ch_num;
	    else
		return TR_NULL_PIN;
	} else
	    if (ch_num < (EV_NUM_LOGIC_PINS + MAX_DPS)) {
		/* DPS channel */
		if ((ch_num >= (EV_NUM_LOGIC_PINS + (DPS_PER_TPA * physical_tpa_number))) &&
		    (ch_num < (EV_NUM_LOGIC_PINS + DPS_PER_TPA + (DPS_PER_TPA * physical_tpa_number))))
		    return ch_num;
		else
		    return TR_NULL_PIN;
	    } else
		if (ch_num < (EV_NUM_LOGIC_PINS + MAX_DPS + MAX_CBIT)) {
		    /* CBIT channel */
		    if ((ch_num >= (EV_NUM_LOGIC_PINS + MAX_DPS + (CBITS_PER_TPA * physical_tpa_number))) &&
			(ch_num < (EV_NUM_LOGIC_PINS + MAX_DPS + CBITS_PER_TPA + (CBITS_PER_TPA * physical_tpa_number))))
			return ch_num;
		    else
			return TR_NULL_PIN;
		} else {
		    /* GND or other */
		    if ((ch_num == (EV_NUM_LOGIC_PINS + MAX_DPS + MAX_CBIT))) /* GND */
			return ch_num;
		    else
			/* channel greater than GND */
			return TR_NULL_PIN;
		}
    }
}
#endif

/* the set up of the pin map is :                                   				*/
/* 	resources		index 						channel 	*/
/*   Pins TPA #0 : 	   0 to (PinsPerTPA-1) 					0 to PinsPerTPA	*/
/*   Pins TPA #1 : PinsPerTPA to (2*PinsPerTPA)-1) 				0 to PinsPerTPA	*/
/*   Pin Filler  : (2*PinsPerTPA) to EV_NUM_LOGIC_PINS-1			TR_NULL_PIN	*/
/*   DPS TPA #0	 : EV_NUM_LOGIC_PINS to EV_NUM_LOGIC_PINS + DPS_PER_TPA-1			*/
/*					EV_NUM_LOGIC_PINS to (EV_NUM_LOGIC_PINS + DPS_PER_TPA)-1 	*/
/*   DPS TPA #1	 : EV_NUM_LOGIC_PINS to EV_NUM_LOGIC_PINS + (2*DPS_PER_TPA)-1			*/
/*					EV_NUM_LOGIC_PINS to (EV_NUM_LOGIC_PINS + 2*DPS_PER_TPA)-1 	*/
/*   DPS Filler	 : EV_NUM_LOGIC_PINS+(2*DPS_PER_TPA) to EV_NUM_LOGIC_PINS+MAX_DPS-1	TR_NULL_PIN	*/
/*   CBIT TPA #0 : EV_NUM_LOGIC_PINS + MAX_DPS to EV_NUM_LOGIC_PINS + MAX_DPS + CBITS_PER_TPA -1 	*/
/*		EV_NUM_LOGIC_PINS + MAX_DPS to EV_NUM_LOGIC_PINS + MAX_DPS + CBITS_PER_TPA -1 	*/
/*   CBIT TPA #1 : EV_NUM_LOGIC_PINS + MAX_DPS + CBITS_PER_TPA to 				*/
/*			EV_NUM_LOGIC_PINS + MAX_DPS + 2*CBITS_PER_TPA -1 			*/
/*		EV_NUM_LOGIC_PINS + MAX_DPS to EV_NUM_LOGIC_PINS + MAX_DPS + CBITS_PER_TPA -1 	*/
/* For Normal usage, only tester channels in the specific TPA will be initiallized others will	*/
/* be TR_NULL_PIN */

inline int
ConvertIndex(int OneToOne, int index, int offset, int PerTPA) 
{
	int ret_index;

	if (OneToOne) {
		if ((index >= 0) && (index < EV_NUM_LOGIC_PINS))
			ret_index = (((index - offset) % PerTPA) + offset);
		else {
			ret_index = index;
		}
	} else {
#ifdef TMS
		ret_index = index;
#else
		ret_index = get_chan_for_tpa(index);
#endif
	}

	return ret_index;
}

int
IndexToTesterChannel(int index, int OneToOne )
{
    int channel = TR_NULL_PIN;
    if (index < EV_MAX_HW_RESOURCES)
        channel = ConvertIndex(OneToOne, index, 0, EV_MAX_HW_RESOURCES);
    return channel;
}

static void
FillMapping(evTestCh *Array, int OneToOne)
{
	int tpa = 0;
	int channel = 0;

	for(int cnt = 0; cnt < EV_MAX_HW_RESOURCES; cnt++) {
		Array[cnt] = IndexToTesterChannel(cnt, OneToOne );
	}
}

void evPinMap::
ResetMapping(int MapOneToOne )
{
	TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_27, 0, "evPinMap::ResetMapping() this = %08x", this);
	/* Pin map is set up so the areas 0 - EV_MAX_POSSIBLE_PINS-1 are for pin mapping and */
	/* EV_MAX_POSSIBLE_PINS to EV_MAX_EVPIN_NUMBER-1 is for tester channel mapping */
	FillMapping(&(Channel[0]), MapOneToOne); /* fill the pin mapping */
	FillMapping(&(Channel[EV_MAX_POSSIBLE_PINS]), MapOneToOne); /* fill the tester channel mapping */
}

void evPinMap::
ClearMapping()
{
	TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_27, 0, "evPinMap::ClearMapping() this = %08x ", this);
	for (int cnt = 0; cnt < EV_MAX_POSSIBLE_PINS; cnt++) {
		Channel[cnt] = TR_NULL_PIN;
	}
	FillMapping(&(Channel[EV_MAX_POSSIBLE_PINS]), 0); /* fill the tester channel mapping */
}


void evPinMap::
SetMapping(int size, int *pins, int *mapping )
{
	TR_DEBUG4(TR_PIN_GRP_DEBUG, BIT_27, 0, "evPinMap::SetMapping(int, int) this = %08x size = %d pins = %08x mapping = %08x", this, size, pins, mapping);

	int cnt = 0;
	for(cnt = 0; cnt < EV_MAX_POSSIBLE_PINS; cnt++) {
		Channel[cnt] = TR_NULL_PIN;
	}
	cnt = 0;
	if (mapping != (int *) NULL) {
		for(cnt = 0; cnt < size; cnt++) {
			int pin_index = pins[cnt];
			if (pin_index < EV_MAX_EVPIN_NUMBER) {
				Channel[pin_index] = mapping[cnt];
			}
		}
	}
}


void evPinMap::
SetMapping(int size, evPin *pins, evPinMap *mapping )
{
	TR_DEBUG4(TR_PIN_GRP_DEBUG, BIT_27, 0, "evPinMap::SetMapping(evPin, evPinMap) this = %08x size = %d evPin = %08x mapping = %08x", this, size, pins, mapping);

	int cnt = 0;
	for(cnt = 0; cnt < EV_MAX_POSSIBLE_PINS; cnt++) {
		Channel[cnt] = TR_NULL_PIN;
	}
	cnt = 0;
	if (mapping != (evPinMap *) NULL) {
		for(cnt = 0; cnt < size; cnt++) {
			int pin_index = pins[cnt].Get();
			if (pin_index < EV_MAX_EVPIN_NUMBER) {
				Channel[pin_index] = mapping->Channel[pin_index];
			}
		}
	}
}


void evMultiPinMap::
SetAllPinWrite(int Set)
{
	if (AllPinWriteMap == (evMultiPinMap *) NULL) {
		AllPinWriteMap = new evMultiPinMap;
		AllPinWriteMap->ResetMapping(TRUE /* one to one */, ev_AllSites);
	}
	if (Set) { /* set all pin write */
		if (NormalMap == (evMultiPinMap *) NULL) {
			NormalMap = WorkingMap;
			WorkingMap = AllPinWriteMap;
		} /* otherwise already set */
	} else { /* unset all pin write mapping */
		if (NormalMap != (evMultiPinMap *) NULL) {
			WorkingMap = NormalMap;
			NormalMap = (evMultiPinMap *) NULL;
		}
	}
}

void evMultiPinMap::
ResetStaticMembers()
{
	ActiveWorkingIndex[0] = ev_NoSite;
	ActiveWorkingIndex[1] = ev_NoSite;
	ActiveWorkingSites.SetSite(ev_NoSite);
        if( AllPinWriteMap ) delete AllPinWriteMap;
	AllPinWriteMap = (evMultiPinMap *) 0;
	NormalMap = (evMultiPinMap *) 0;
	WorkingMap = (evMultiPinMap *) 0;
}


evPinMap:: 
evPinMap()
{
#if defined(SPECIAL_DEBUG)
	TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_28, 0,"evPinMap::evPinMap() this = %x", this);
#endif /* SPECIAL_DEBUG */
	ClearMapping();
}


evPinMap:: 
evPinMap(evPinMap &PinMap)
{
	for (int cnt = 0; cnt < EV_MAX_EVPIN_NUMBER; cnt++) {
		Channel[cnt] = PinMap.Channel[cnt];
	}
}


// int evPinMap::
// FindPin(int channel) const
// {
// 	int pin = TR_NULL_PIN;
// 	for(int cnt = 0; cnt < EV_MAX_POSSIBLE_PINS; cnt++) {
// 		if (Channel[cnt] == channel) {
// 			pin = cnt;
// 			break;
// 		}
// 	}
// 	return pin;
// }

// int evPinMap::
// FindPin(const evTestCh &channel) const
// {
// 	int pin = TR_NULL_PIN;
// 	for(int cnt = 0; cnt < EV_MAX_POSSIBLE_PINS; cnt++) {
// 		if (Channel[cnt] == channel) {
// 			pin = cnt;
// 			break;
// 		}
// 	}
// 	return pin;
// }

void evPinMap::
SinglePinUpdate (int From, int To, evPinMap *mapping)
{
	if ((From < EV_MAX_POSSIBLE_PINS) && (To < EV_MAX_POSSIBLE_PINS) && (mapping != NULL)) {
		Channel[From] = TR_NULL_PIN;
		Channel[To] = mapping -> Channel[To];
	}
}

ev_SiteNumber evMultiPinMap::ActiveWorkingIndex[ev_MaxSite+1];
ev_PackedSiteInfo evMultiPinMap::ActiveWorkingSites;
evMultiPinMap *evMultiPinMap::AllPinWriteMap = (evMultiPinMap *) 0;
evMultiPinMap *evMultiPinMap::NormalMap = (evMultiPinMap *) 0;
evMultiPinMap *evMultiPinMap::WorkingMap = (evMultiPinMap *) 0;

/* ***************************************************************************** */

evResourceMap::
evResourceMap () : CPMU (EV_NULL_RESOURCE)
{
    memset (Map, char (-1), sizeof (Map));
    for (int ii = 0; ii < EV_MAX_HW_RESOURCES; ii++)
	Map[EV_MAX_POSSIBLE_PINS + ii][evDigitalPin] = (unsigned16) ii;
}
          
evResourceMap::
~evResourceMap ()
{
}

void evResourceMap::
SetMap (int pin, int *Res, int size)
{
    if ((pin > 0) && (pin < EV_MAX_EVPIN_NUMBER)) {
	tr_assert (Res != NULL);
	for (int ii = 0; ii < size; ii++)
	    Map[pin][ii] = (unsigned16) Res[ii];
    }
}
