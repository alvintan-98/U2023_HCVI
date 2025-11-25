/********************************************************************************

	File:		ev_PinFilter_oint.cxx
		
	Created:	Mei-Mei Su
	Date:		Aug 8, 1991

	Filters the pin channels with the pin group specified in "instance"
	The filters are not a summation. New Pin Filters will replace
	any old pin filters that exists.

	
	
 ********************************************************************************/

#include <tpa_context.h>

static int	FilterGroup = TR_NULL_GROUP;
int		evSinglePinFilter = 0;

int32 evR_PinFilter_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
	TR_DEBUG5(OINT,BIT_5,0,"evR_PinFilter_driver(%d,%d,%08x,%d)==> pin_group == %d",
		param,instance,value,range,instance);

	EV_ASSERT0 (cxt != NULL, "evR_PinFilter_driver: No context!");
        if (FilterGroup != TR_NULL_GROUP) {     /* there is really a filter */
                (cxt->PinGroup.GetGroup(FilterGroup)).ResetFilter();
                FilterGroup = TR_NULL_GROUP;
        }

	if (!EV_ValidGroup(instance)) {
		TR_DEBUG1(OINT,BIT_5,0,"evR_PinFilter_driver : pin_group(%d) is not valid assume group",
			instance);
		if (EV_IsPin(instance)) { /* valid pin number */
			TPASinglePinIterator Loop(instance);
			if (Loop.Next() != TR_NULL_PIN) { /* there is something there */
				if (evSinglePinFilter == 0) { /* must allocate something for it */
					evSinglePinFilter = cxt->PinGroup.AllocGroup();
					(cxt->PinGroup.GetGroup(evSinglePinFilter)).Set((int) instance, 0);
				}
				else
				    (cxt->PinGroup.GetGroup(evSinglePinFilter)).SingleFilterUpdate (instance);
				(cxt->PinGroup.GetGroup(evSinglePinFilter)).SetFilter();	/* set the filter */
				FilterGroup = evSinglePinFilter;	/* store the last group # */
			}
		} else {
			TR_DEBUG0(OINT,BIT_5,0,"evR_PinFilter_driver : No Filter created! instance maps to TR_NULL_PIN");
		}
			
	} else {
		TR_DEBUG1(OINT,BIT_5,0,"evR_PinFilter_driver : pin_group(%d) is valid",instance);
		(cxt->PinGroup.GetGroup(instance)).SetFilter();	/* set the filter */
		FilterGroup = instance;	/* store the last group # */
	}

	TR_DEBUG0(OINT,BIT_5,0,"evR_PinFilter_driver Exits");
   return 0; /* Added for C++3.0 compatability   Neela */
}

int32 evR_PinUnFilter_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
	TR_DEBUG5(OINT,BIT_5,0,"evR_PinUnFilter_driver(%d,%d,%08x,%d)==> pin_group == %d",
		param,instance,value,range,instance);

	EV_ASSERT0 (cxt != NULL, "evR_PinFilter_driver: No context!");

	TR_DEBUG1(OINT,BIT_5,0,"evR_PinUnFilter_driver FilterGroup = %08x",FilterGroup);
	if (FilterGroup != TR_NULL_GROUP) {	/* there is really a filter */
		(cxt->PinGroup.GetGroup(FilterGroup)).ResetFilter();	
		FilterGroup = TR_NULL_GROUP;
	}

	TR_DEBUG0(OINT,BIT_5,0,"evR_PinUnFilter_driver Exits");
    return 0; /* Added for C++3.0 compatability   Neela */
}
