
/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Created	: Mei-Mei Su
 *
 *  Purpose	: 
 *		Contains a set of member and utility routines for
 *		the pin array and the pin group classes.
 *
 *  History	:
 *	3-21-94  vas  Revised SetMapping for multiple TPAs
 *
 ******************************************************************************/

#include <stdio.h>

// Get the context from the proper source TMS/TPA
#ifdef TMS
#include <tms/TMSContext.hxx>
#else
#include <tpa_context.h>
#endif

	
/**************************************************************************/
/* Set the current pin filter array to be used by the primitives to this  */
/* pin group.  								  */

void ev_pin_grp::
SetFilter() 
{	
	TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_0,0,"SetFilter() Size = %d",
		PinList.size());
	if (PinFilter == (evMultiPinMap *) NULL) {	/* if no filter exists? */
		PinFilter = new evMultiPinMap;		/* create it */
		if (PinFilter == (evMultiPinMap *) NULL) {	/* no more memory */
			/* This should be replace with an error thing */
			EV_ASSERT0((FALSE), "ev_pin_grp::SetFilter() Ran out of memory!");
		}
#ifdef TMS
		PinFilter->SetMapping(PinList.size()-1/* for end of list marker */, 
					PinList.data(), TMSContext.PinMap());
#else  /* #if !defined(PHASE_TMS) */
		PinFilter->SetMapping(PinList.size()-1/* for end of list marker */, 
					PinList.data(), cxt->PinMap());
#endif /* PHASE_TMS */
	}
#ifdef TMS

	// What do we do for Multisite in TMSs?

#else  /* #if !defined(PHASE_TMS) */
	PinFilter->SetWorkingMap(cxt->ActiveSites);
#endif /* PHASE_TMS */
}


/*******************************************************************/
/* Reset the the pin array back to the original one in the context */

void ev_pin_grp::
ResetFilter() 
{	
#ifdef TMS

	// What do we do for Multisite in TMSs?

#else  /* #if !defined(PHASE_TMS) */
	TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_0,0,
		"ResetFilter() set back to %08x",&(cxt->PinMap()));

	/* Return the pointer to non-filtered array */
	(cxt->PinMap()).SetWorkingMap(cxt->ActiveSites);
#endif /* PHASE_TMS */
}



/**************************************************/
/* Set the Pin list to the one specified in "ptr" */

void ev_pin_grp::
SetList(int size, int *ptr) 
{
	if (PinList.size() <= size)
		PinList.resize(size+1);

    PinList[size].SetEND(); /* mark the end of pin list */
	for(; --size >= 0; ) {	/* make the assignment */
		PinList[size] = ptr[size];
	}
	/* The array allocated is always size+1 */
	KillFilter();
	SetPinAttrDirty ();	/* Mark the PinAttr filter dirty for current PinGroup */
}
				

/*******************************************************************************/
/* Set the value at the index to pin.                                          */
/* this must be handled specially because it can cause the pin array to resize */

void ev_pin_grp::
Set(int pin, int index) 
{
	size_t list_size = PinList.size();
	int NeedToDelete = 1;
	/* size start with the number 1, and the index is really a number that start*/
	/* with 0, so index is 1 less then size. */
	if (index == TR_NULL_PIN) {
		/* find the end of list */
		for(index = 0; index < list_size &&
			       PinList[index] != END_OF_ITEM; index++);
		index++;	/* add one item */
	}
	list_size--; /* remember index is one less then size */
	if (index == list_size) { /* the index is already at the end of the list */
		index++; 	/* so we need to add to the end */
	}
	if (index > list_size) {	/* resize */
		TR_DEBUG4(GHOST, BIT_0,0,"ev_pin_grp::Set(%d %d) %x Resizing %d", pin, index, this, list_size);
		PinList.resize(index+1);
		PinList[index].SetEND();
		PinList[index-1] = pin;
	} else {
		NeedToDelete = (int)  (PinList[index] != pin);
		PinList[index] = pin;	/* no resize required */

	}
	if (NeedToDelete) {
		KillFilter();	/* kill any existing filters */
	}
	SetPinAttrDirty ();	/* Mark the PinAttr filter dirty for current PinGroup */
}

void ev_pin_grp::
SingleFilterUpdate (int pin)
{
	tr_assert (PinList.size () == 2);	/* one for pin and one for ending TR_NULL_PIN */
	int last = PinList[0].Get();
	if (pin != last) {
		PinList[0] = pin;
		tr_assert (PinFilter != (evMultiPinMap *) NULL);
		PinFilter -> SinglePinUpdate (last, pin);
	}
}

/*******************************************************************************/
/* Overload operator = so A = B will create the necessary dynamic memory       */

ev_pin_grp  &ev_pin_grp::
operator = ( ev_pin_grp &source) 
{
	if (this==&source) return *this;
	PinList = source.PinList; 	/* copy Pin lists */
	if (source.PinFilter != (evMultiPinMap *) NULL) { /* if there is a pin filter, copy it */
		KillFilter();
		PinFilter = new evMultiPinMap(*(source.PinFilter));
	}
	SetPinAttrDirty ();	/* Mark the PinAttr filter dirty for current PinGroup */
	return(*this);
}
		
/* ***************************************************************************** */

void ev_pin_grp::
SetPinAttrDirty ()
{
	PinAttrDirty = true;
}

/* ***************************************************************************** */

void ev_pin_grp::
ResetPinAttrDirty ()
{
	PinAttrDirty = false;
}

/* ***************************************************************************** */

bool ev_pin_grp::
GetPinAttrDirty () const
{
	return (PinAttrDirty);
}

/* ***************************************************************************** */
/*******************************************************************************/
const D_ARRAY_BASE_TYPE ev_grp_array::
operator[] (int index)	{ /* you can only look */
	tr_assert(!Copied);
	index = ev_grp_array::PgidToIndex(index);
	if (index < List.Size())  { /* must be within range */
	  return(List[index]);
	} else return(0);
}

/***************************************************************************/
/* Destructor have to free memory only if it is not a copy of a real array */

ev_PinGrpArray::
~ev_PinGrpArray() 
{
	TR_DEBUG0(TR_PIN_GRP_DEBUG, BIT_3,0,"~ev_PinGrpArray");
	if (!Copied) {	/* if it is not copy, kill the Pin groups in the list */
		ev_pin_grp *ptr;
		for(int cnt = (List.Size() - 1); cnt >= 0; cnt--) {
			if (PinGroup[cnt] != NULL) {
				ptr = (ev_pin_grp *) PinGroup[cnt];
				delete ptr;
				PinGroup[cnt] = NULL;
			}
		}
		Disowned();	/* disown any dependents */
	}
}


/***********************************************************************************************/
/* set the group at pgid to the list in ptr. A set operation can cause the Pin group to resize */

void ev_PinGrpArray::
SetGroup(int pgid, int size, int *ptr) 	
{	
	EV_ASSERT0(!Copied, "ev_PinGrpArray::SetGroup() Trying to set a copy!");
	int index = ev_grp_array::PgidToIndex(pgid); 	/* must resize the pin group */

	if (List[index] != 0) {	/* if something is there already */
		ev_pin_grp *l_ptr = (ev_pin_grp *) PinGroup[index];
		delete l_ptr;
	}
	/* reassociate the pointer in case it have changed */
	PinGroup = (ev_pin_grp **) &List;	
	PinGroup[index] = new ev_pin_grp(size, ptr);	/* create the pin group */
	if (Dependent != (void **) NULL) { /* have to go update someone */
		*Dependent = (void *) &List;
	}
}

/******************************************************************/
/* Allocate a local pin group and return its ID to the caller     */
/* If no more can be allocated then a TRE_PG_OVERFLOW is returned */

int ev_PinGrpArray::
AllocGroup() 
{	
	EV_ASSERT0(!Copied, "ev_PinGrpArray::AllocGroup() Trying to allocate a copy!");
	
	/* search the local list for a free id */
        int cnt = 0;
	for( cnt = 0; (cnt < EV_GRP_DEF_BLK) && List[cnt] != 0; cnt++);
	if (cnt < EV_GRP_DEF_BLK) {	/* found a free spot */
		PinGroup = (ev_pin_grp **) &List; /* reassign incase it have changed */
		PinGroup[cnt] = new ev_pin_grp;	/* get a pin group */
		if (Dependent != (void **) NULL) { /* have to go update someone */
			*Dependent = (void *) &List;
		}
		return(ev_grp_array::IndexToPgid(cnt));
	} else return(TRE_PG_OVERFLOW);
}
		
/******************************************************************************/
/* Deallocate an allocated group. Can only be done on an object that is not a */
/* copy of another. If it did delete something, then return pgid, otherwise 0 */

int ev_PinGrpArray::
DeallocGroup(int pgid) 
{
	EV_ASSERT0(!Copied, "ev_PinGrpArray::DeallocGroup() Trying to deallocate a copy!");
	int index = ev_grp_array::PgidToIndex(pgid);
	EV_ASSERT1(index < List.Size(), "ev_PinGrpArray::DeallocGroup() index too big %d",
		index);
	if (PinGroup[index] != NULL) {	/* something there to delete */
		ev_pin_grp *ptr = (ev_pin_grp *) PinGroup[index];
		delete ptr;	/* delete this pin group */
		List[index] = (unsigned int) NULL;	/* reset the value */
		return(pgid);
	} else return(0);
}

int ev_PinGrpArray::
ValidGroup(int pgid) {
    tr_assert(!Copied);
    int index = ev_grp_array::PgidToIndex(pgid);
    if (index < List.Size()) {
	return(PinGroup[index] != NULL);
    } else return(FALSE);
}



/******************************************************************************/
/* 	Tests to see if a Pin group exists.				      */
int EV_ValidGroup(int pgid) 
{
	if (pgid >= EV_TOP_OF_LOCAL_GRP) {
#ifdef TMS
		return( TMSContext.PinGroup().ValidGroup(pgid) );
#else  /* #ifndef TMS */
		return((cxt != NULL) ? cxt->PinGroup.ValidGroup(pgid) : FALSE);
#endif /* TMS */
	} else return(FALSE);
}

/* *************************************************************************** */

void evt_PG_UpdatePinAttr (int pgid)	/* To ensure pgid has its PinAttr updated */
{
    if (EV_IsGroup (pgid)) {
	ev_pin_grp &pin_group = EV_GetGroup (pgid);
	if (pin_group.GetPinAttrDirty ()) {
	    // Update the PinAttr for the pgid
	    ev_conf.ComputePinAttr (pgid);
	    pin_group.ResetPinAttrDirty ();
	}
    }
}

/* *************************************************************************** */
