#include <evIterator.hxx>

#if TPA
#include <pin_group.h>
#endif

#include <PinAttr.hxx>

#if TPA

/********************* TPASinglePinIterator *********************/

TPASinglePinIterator::
TPASinglePinIterator(int pin, int mapped ) :
        Mapped(mapped)
{
        SetPin(pin);
}

int TPASinglePinIterator::
Next()
{
	return ( Mapped ?
		evMultiPinMap::GetMappedTesterChannel( Pin, site, index) :
		evMultiPinMap::GetTesterChannel( Pin, site, index) );
}

/********************* TPAPinIterator *********************/

int TPAPinIterator::
NextPinGrp()
{

	while(ptr[Index].Get() == TR_NULL_PIN && ptr[Index] != evPin::EndOfPin) {
		Index++;
	}
	if ( ptr[Index] != evPin::EndOfPin ) {
		Pin = ptr[Index].Get();
		Index++;
	} else  {
		Pin = TR_NULL_PIN;
	}
	return ( Pin != TR_NULL_PIN );
}

int TPAPinIterator::
NextPin()
{
	if (ptr != NULL) {
		return NextPinGrp();
	} else if (Index == 1) {
		Index = (-1 * (Pin + 1));
		Pin =  TR_NULL_PIN;
	} else if (Index == 0) {
		Index++ ;
	}
	return (Pin != TR_NULL_PIN);
}

void TPAPinIterator::
SetPgid(int pgid)
{
	Pin = pgid;
	Index = 0;
	ptr = (evPin *) NULL;
	if (EV_ValidGroup(Pin)) {
		ptr = EV_GetGroup(Pin).GetPins();
		if (ptr == NULL) {
			Pin = TR_NULL_PIN;
		}
	} 
}

evITERATOR_RTN_TYPE TPAPinIterator::
Start()
{
	if (ptr == NULL) {
		if (Index) {
			Pin = ((Index * -1 ) - 1);
		}
		Index = 1;
	} else {
		Index = 0;
		NextPinGrp();
	}
	return Pin;
}

void TPAPinIterator::
SetPgid(const EV_Pgid &pgid)
{
	SetPgid((int) pgid);
}


TPAPinIterator::
TPAPinIterator( int pgid )
{
	SetPgid(pgid);
}


TPAPinIterator::
TPAPinIterator( const EV_Pgid &pgid )
{
	SetPgid(pgid);
}

TPAPinIterator::
~TPAPinIterator()
{
	Index = 0;
	ptr = (evPin *) NULL;
	Pin = TR_NULL_PIN;
}


evITERATOR_RTN_TYPE TPAPinIterator::
Next()
{
	NextPin();
	return Pin;
}


/********************* TPAChannelIterator *********************/


void TPAChannelIterator::
SetPgid(int pgid)
{
	PinLoop.SetPgid(pgid);
	SPinLoop.SetPin(PinLoop.Start());

}

int TPAChannelIterator::
Next()
{
	channel = TR_NULL_PIN;
	evITERATOR_PIN_TYPE pin = PinLoop.GetPin();
	while(!PinLoop.Done() && channel == TR_NULL_PIN ) {
		while(channel == TR_NULL_PIN && !SPinLoop.Done()) {
			channel = SPinLoop.Next();
		}
		if (channel == TR_NULL_PIN)  {
			pin = PinLoop.Next();
			SPinLoop.SetPin(pin);
		} 
	}
	return channel;
}

void TPAChannelIterator::
SetPgid(const EV_Pgid &pgid)
{
	SetPgid((int) pgid);
}


TPAChannelIterator::
TPAChannelIterator(const EV_Pgid &pgid, int mapped) : PinLoop(pgid), SPinLoop(TR_NULL_PIN, mapped)
{
	SetPgid(pgid);
	
}

TPAChannelIterator::
TPAChannelIterator(int pgid, int mapped) : PinLoop(pgid), SPinLoop(TR_NULL_PIN, mapped)
{
	SetPgid(pgid);
}

int TPAChannelIterator::
Start()
{
	channel = TR_NULL_PIN;
	evITERATOR_PIN_TYPE  pin = PinLoop.Start();
	while (!PinLoop.Done() && channel==TR_NULL_PIN)  {
		SPinLoop.SetPin(pin);
		while(channel == TR_NULL_PIN && !SPinLoop.Done()) {
			channel = SPinLoop.Next();
		}
		if (channel == TR_NULL_PIN) {
			pin=PinLoop.Next();
		}
		
	}
	return channel;
}


#else		// if TPA

/********************* evSinglePinIterator *********************/

evSinglePinIterator::
evSinglePinIterator(int pin, int mapped, const ev_SiteInfo *Site ) :
        SiteInfo(Site),
        Mapped(mapped)
{
        SetPin(pin);
}

int evSinglePinIterator::
Next()
{
	// Need Pin Mapping stuff on the TC
	if (SiteInfo != (const ev_SiteInfo *) NULL) {
		do {
			site = SiteInfo->NextSite(index);
			if (site != ev_NoSite) {
				int channel = Pin.GetTCResource(site);
				if (channel >= 0) {
				    channel = evTestChAttrFilter::CheckFilterAttr (channel);
				    if (channel != TR_NULL_PIN) {
					return channel;
				    }
				}
			}
		} while (site != ev_NoSite);
	} 
	return TR_NULL_PIN;
}

/********************* evPinIterator *********************/

void evPinIterator::
SetPgid(int pgid)
{
	EV_Pgid PinId(pgid);
	SetPgid(PinId);
}

evITERATOR_RTN_TYPE evPinIterator::
Start()
{
	CurPosition = 0;
	return PinList[CurPosition];
}

void evPinIterator::
SetPgid(const EV_Pgid &pgid)
{
	if (pgid.IsPin()) {
		SinglePin = (int) pgid;
		PinList = &SinglePin;
		NumPins = 1;
		CurPosition = 0;
	} else {
		PinList = NULL;
		NumPins = 0;
		CurPosition = 0;
		EV_PinGroupData *pgdata = pgid.GetData();
		if (pgdata != NULL) {
			PinList = pgdata->GetPinArray();
			NumPins = pgdata->NumOfPins();
		}
	}
}


evPinIterator::
evPinIterator( int pgid )
{
	SetPgid(pgid);
}


evPinIterator::
evPinIterator( const EV_Pgid &pgid )
{
	SetPgid(pgid);
}

evPinIterator::
~evPinIterator()
{
	NumPins = 0;
	CurPosition = 0;
	PinList = (int *) NULL;
}


evITERATOR_RTN_TYPE evPinIterator::
Next()
{
	if (CurPosition < NumPins) {
		return EV_Pgid(PinList[CurPosition++]);
	} else {
		CurPosition++;
		return EV_Pgid::NIL;
	}
}


/********************* evChannelIterator *********************/


void evChannelIterator::
SetPgid(int pgid)
{
	PinLoop.SetPgid(pgid);
	SPinLoop.SetPin(PinLoop.Start());

}

int evChannelIterator::
Next()
{
	channel = TR_NULL_PIN;
	evITERATOR_PIN_TYPE pin = PinLoop.GetPin();
	while(!PinLoop.Done() && channel == TR_NULL_PIN ) {
		while(channel == TR_NULL_PIN && !SPinLoop.Done()) {
			channel = SPinLoop.Next();
		}
		if (channel == TR_NULL_PIN)  {
			pin = PinLoop.Next();
			SPinLoop.SetPin(pin);
		} 
	}
	return channel;
}

void evChannelIterator::
SetPgid(const EV_Pgid &pgid)
{
	SetPgid((int) pgid);
}


evChannelIterator::
evChannelIterator(const EV_Pgid &pgid, int mapped, const ev_SiteInfo *SiteInfo) : PinLoop(pgid), 
	SPinLoop(TR_NULL_PIN, mapped, SiteInfo)
{
	SetPgid(pgid);
	
}

evChannelIterator::
evChannelIterator(int pgid, int mapped, const ev_SiteInfo *SiteInfo) : PinLoop(pgid), 
	SPinLoop(TR_NULL_PIN, mapped, SiteInfo)
{
	SetPgid(pgid);
}

int evChannelIterator::
Start()
{
	channel = TR_NULL_PIN;
	evITERATOR_PIN_TYPE  pin = PinLoop.Start();
	while (!PinLoop.Done() && channel==TR_NULL_PIN)  {
		SPinLoop.SetPin(pin);
		while(channel == TR_NULL_PIN && !SPinLoop.Done()) {
			channel = SPinLoop.Next();
		}
		if (channel == TR_NULL_PIN) {
			pin=PinLoop.Next();
		}
		
	}
	return channel;
}

#endif		// else if TPA
