
//  History:
//    07-20-99  vas  Revised to force site 1 for all-pin-write mode pin mapping (SPR LTXun03852)
//


#include <pin_group.h>

evPin::
evPin(const evTestCh &value)
{
	Set(value.Get() + EV_MAX_POSSIBLE_PINS);
}

void evPin::
DebugDump(FILE *file, int indent) const
{
	fprintf(file,"%sevPin(%p) = %d\n", EV_NS(ev_Indent(indent)), this, Get());
}

void evPin::
SetEND()
{
	pin = END_OF_ITEM;
}

int evPin::
MapToTestCh(int site) const
{
	if ((pin != TR_NULL_PIN && pin != END_OF_ITEM && evMultiPinMap::WorkingMap != NULL)) {

#ifndef TMS	    
	    if (ev_conf.GetAllPinWrite())  // all-pin-write uses only site 1 one-to-one map
		return (int) evMultiPinMap::WorkingMap->GetMapped(*this, 1) ;
	    else
#endif
		return (int) evMultiPinMap::WorkingMap->GetMapped(*this, site) ;

	} else return pin;
}

int evPin::
MapToFilteredTestCh(int site) const
{
	if ((pin != TR_NULL_PIN && pin != END_OF_ITEM && evMultiPinMap::WorkingMap != NULL)) {

#ifndef TMS	    
	    if (ev_conf.GetAllPinWrite())  // all-pin-write uses only site 1 one-to-one map
		return (int) evMultiPinMap::WorkingMap->GetFilteredMapped(*this, 1) ;
	    else
#endif
		return (int) evMultiPinMap::WorkingMap->GetFilteredMapped(*this, site) ;

	} else return pin;
}


void evTestCh::
DebugDump(FILE *file, int indent) const
{
	fprintf(file,"%sevTestCh(%p) = %d\n", EV_NS(ev_Indent(indent)), this, Get());
}


evTestCh::
evTestCh(const evPin &value, int site)
{
	if (evMultiPinMap::WorkingMap != NULL) {
		Set(evMultiPinMap::WorkingMap->Get(value, site));
	} else Set(value.Get());
}

int evTestCh::
Set(int value)
{
// #if defined(TPA) || defined(TMS)
// 	tester_channel = ( value < EV_MAX_HW_RESOURCES && value >= 0 ? value : TR_NULL_PIN);
// #else
// 	tester_channel = ( value < EV_MAX_POSSIBLE_TESTER_PINS && value >= 0 ? value : TR_NULL_PIN);
// #endif
	// Pending, Niraj : Only valid resources are digital and HSIO
	//                  Need to validate value against those from respective descriptor
	//                  Temp. solution of not doing the check. Need to visit to avoid invalid resource assignment.
	tester_channel = value;
	return tester_channel;
}

const evPin evPin::EndOfPin;
