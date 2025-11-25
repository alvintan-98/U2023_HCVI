#ifndef TR_PIN_GROUPS
#define TR_PIN_GROUPS

#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif
#ifndef evPINMAP_HXX
#include <evPinMap.hxx>
#endif

/***********************************************************

        File: tr_pin_groups.h

        Created: Don Organ, September 11, 1989

	Modified: Mei-Mei Su, Mar 7, 1990
	  01-09-01  vas  Revised END_OF_ITEM to match new pgid limits

 *************************************************************/

#include <stdlib.h>
#include <string.h>
#ifndef __D_ARRAY_H__
#include <d_array.h>
#endif
#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif

#ifndef MULTISITE_HXX
#include <Multisite.hxx>
#endif

#ifndef TPA_H
#include <tpa.h>
#endif

#define END_OF_ITEM	99996	/* End of item list marker */

#ifndef evPINMAP_HXX
#include <evPinMap.hxx>
#endif
#ifndef EVITERATOR_HXX
#include <evIterator.hxx>
#endif

#if !defined(TMS)
extern int evSinglePinFilter;	/* the pin group number of a single pin pin filter */
#endif

/********************************************************************************/

#define EV_PIN_DEF_BLK	1	/* one pin at a time */ 


/********************************************************************************/
/*			ev_pin_grp						*/
/********************************************************************************/

class ev_pin_grp {
	std::vector<evPin> PinList;	/* The real pin list in an adjustable int array */
	evMultiPinMap	*PinFilter;	/* Pin Filter array */

	bool		PinAttrDirty;	/* Flag indicating whether PinAttr needs to be computed for current Pin Group */

	/**************** Private routines used by ev_pin_grp class *************/

	/**************************************************/
	/* Kill the pin filter if it exists               */

	void KillFilter() {
		if (PinFilter != (evMultiPinMap *) NULL) {
			delete PinFilter;	/* discard the old filter */
			PinFilter = (evMultiPinMap *) NULL;
		}
	}

	/**************************************************/
	/* Set the Pin list to the one specified in "ptr" */

	void SetList(int size, int *ptr);
				
    public:
	
	/******************************************************************************/
	/* Constructor of ev_pin_grp, the default is no list, but a list can be added */

   	ev_pin_grp(int size = 0, int *ptr = (int *) NULL) :
		PinList(size, TR_NULL_PIN), PinFilter((evMultiPinMap *) NULL) {
//		TR_DEBUG2(TR_PIN_GRP_DEBUG, BIT_1,0,"ev_pin_grp(size = %d ptr = %08x)",
//			size, ptr);
		SetList(size, ptr);
		// Note : Following SetPinAttrDirty () is commented out, since SetList (...) calls it.
		// SetPinAttrDirty ();	/* Mark the PinAttr filter dirty for current PinGroup */
	}

	~ev_pin_grp() {
//		TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_1,0,"~ev_pin_grp(Pins = %08x)",
//			Pins);
		KillFilter();
	}

	/***************************************************/
	/* Set the pin filter to this pin group            */
	      /***    body of routine found in - rtts/pins/ev_pin_util.cxx  **/
	void SetFilter();

	void SingleFilterUpdate (int pin);


	/***************************************************/
	/* Reset the pin filter to the one in cxt          */
	      /***    body of routine found in - rtts/pins/ev_pin_util.cxx  **/
	void ResetFilter();
		
	evPin *GetPins() { return PinList.data(); }

	/*******************************************************************************/
	/* Set the value at the index to pin.                                          */
	/* this must be handled specially because it can cause the pin array to resize */

	void Set(int pin, int index = TR_NULL_PIN);	/* default to adding at the end */


	/*******************************************************************************/
	/* Overload operator = so A = B will create the necessary dynamic memory       */
	
	ev_pin_grp &operator = ( ev_pin_grp &source);

	void SetPinAttrDirty ();
	void ResetPinAttrDirty ();
	bool GetPinAttrDirty () const;
};
			




/********************************************************************************/

#define EV_GRP_DEF_BLK	64			/* 64 groups at a time */ 

	/* offset to top of the group numbers send down from the TC */
#define EV_TOP_OF_GRP	(EV_GROUP_START)

	/* offset to top of the group numbers Allocated locally on the TPA */
#define EV_TOP_OF_LOCAL_GRP	(EV_GROUP_START - EV_GRP_DEF_BLK)


/********************************************************************************/
/*			ev_grp_array						*/
/********************************************************************************/

class ev_grp_array {
    protected:
	d_array	List;		/* list of Pin Groups */
	int Copied;		/* a flag to indicate whether or not this is only a copy */
	void **Dependent;	/* if List resizes, then this must be told */

    public:
	ev_grp_array (int size = 0) : 	/* defaults to no pin groups */
		List(size, EV_GRP_DEF_BLK, 0),	
		Copied(FALSE),		/* constructed not copied */
		Dependent((void **) NULL)
	{
//		TR_DEBUG2(TR_PIN_GRP_DEBUG, BIT_2,0,"ev_grp_array(size = %d) blk size = %d",
//			size, EV_GRP_DEF_BLK);

	}

	~ev_grp_array() {
//		TR_DEBUG0(TR_PIN_GRP_DEBUG, BIT_2,0,"~ev_grp_array");
		if (Dependent != (void **) NULL) {
			*Dependent = (void *) NULL;
			Dependent = (void **) NULL;
		}
	}


	ev_grp_array &operator = (const ev_grp_array &source) { 	/* make a copy */
		if (!source.Copied) { /* the source cannot be a copy */
			Copied = TRUE;	/* this is a copy */
		}
		return(*this);
	}


	const D_ARRAY_BASE_TYPE operator[] (int index);

	void Owned(void **ptr) {
		Dependent = ptr;
	}
		

	void Disowned() {
		Dependent = (void **) NULL;
	}
	
	/********************* Local utilities used by ev_grp_array ********************/

	static int PgidToIndex(int pgid) {	/* convert a passed in pgid to the index */
		return(pgid - EV_TOP_OF_LOCAL_GRP);
	}

	static int IndexToPgid(int index) {
		return(index + EV_TOP_OF_LOCAL_GRP);
	}
};

class ev_PinGrpArray	: public ev_grp_array {
	ev_pin_grp **PinGroup;	/* a pointer to the list of pin groups */

    public:
	ev_PinGrpArray (int size = 0) : 	/* defaults to no pin groups */
		ev_grp_array(size)
	{
//		TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_3,0,"ev_PinGrpArray(size = %d)",size);
		/* PinGroup points to the address of the id array */
		PinGroup = (ev_pin_grp **) &(List);
#if !defined(TMS)
		evSinglePinFilter = 0; 	/* reset the single pin pin group number because of new array */
#endif
	}

	/* body is in rtts/pins/ev_pin_util.cxx */
	~ev_PinGrpArray();


	/***********************************************************************************************/
	/* set the group at pgid to the list in ptr. A set operation can cause the Pin group to resize */

	void SetGroup(int pgid, int size = 0, int *ptr = (int *) NULL );

	/********************************************************************************************/
	/* Get the group at pgid. This assumes that the group is there and already allocated. Cannot */
	/* cause a resize !! */
	ev_pin_grp &GetGroup(int pgid) {
	    return(*(PinGroup[ev_grp_array::PgidToIndex(pgid)]));
	}
		

	/******************************************************************/
	/* Allocate a local pin group and return its ID to the caller     */
	/* If no more can be allocated then a TRE_PG_OVERFLOW is returned */

	int AllocGroup();
			

	/******************************************************************************/
	/* Deallocate an allocated group. Can only be done on an object that is not a */
	/* copy of another. If it did delete something, then return pgid, otherwise 0 */

	int DeallocGroup(int pgid);

	int ValidGroup(int pgid);

	ev_PinGrpArray &operator = (ev_PinGrpArray &source) { 	/* make a copy */
		if (!source.Copied) { /* the source cannot be a copy */
			Copied = TRUE;	/* this is a copy */
			PinGroup = source.PinGroup;
			source.Owned((void **) &PinGroup);
		} 
		return(*this);
		
	}

	/*********************************************************/
	/* The address of this is really the address of PinGroup */
	ev_pin_grp **operator &() {
		return(PinGroup);
	}
		

	/*****************************************************************/
	/* when you do equate to pointer you are really setting PinGroup */
	ev_PinGrpArray &operator = (void *ptr) { 	/* set the PinGroup pointer to ptr */
		Copied = TRUE;	/* this is a copy */
		PinGroup = (ev_pin_grp **) ptr;
		return(*this);
	}


	/*********************************************************************************************/
	/* when you are doing compares to pointers, you really want compares to the PinGroup pointer */
	int operator != (void *ptr) {	/* if compared to a pointer */
		return (((void *) PinGroup != ptr));
	}

	int operator == (void *ptr) {	/* if compared to a pointer */
		return (((void *) PinGroup == ptr));
	}
};
		
		
/* current working pin group array... */
extern ev_PinGrpArray working_grps;


/* Extern functions */
int EV_ValidGroup(int pgid);   /* Test if there is a pin group there */

void evt_PG_UpdatePinAttr (int pgid);	/* To ensure pgid has its PinAttr updated */

	
/****** Inlined routines to support the above classes *****/

inline int	
EV_IsPin(int pin) {	/* return true if it is a valid pin number */
	return((pin >= 0 && pin < EV_MAX_EVPIN_NUMBER));
}


inline int 
EV_IsGroup(int grp) {	/* return true if it is a valid group number */
	return((grp >= EV_TOP_OF_LOCAL_GRP && grp < EV_GROUP_END));
}


inline
ev_pin_grp &EV_GetGroup(int pgid) {	/* get the group */
	return((working_grps.GetGroup(pgid)));
}


inline
int 
EV_IsTpaTesterPin(int pin) {	/* return true if it is a valid tester pin */
	return((pin >= (physical_tpa_number * PinsPerTPA)) &&
	       (pin <  (physical_tpa_number + 1) * PinsPerTPA));
}
	
	
inline
int 
EV_IsTpaDPS(int pin) {	/* return true if it is a valid DPS number */
	return((pin >= (ev_FIRST_PS + (physical_tpa_number * DPS_PER_TPA))) &&
	       (pin < (ev_FIRST_PS + ((physical_tpa_number + 1) * DPS_PER_TPA))));
}
	




#endif
