#include <TestProg.hxx>
#include "UnisonVars.h"
#include "UTLCommonBurstTypes.h"
#include "UTLCommonPatTypes.h"
#include "UnisonDriversCommon.h"
#include "UTLCommonDigitalSupport.h"
#include "vector"


ev_StoredStateArray::
ev_StoredStateArray(const ev_ShmDebugInfo &debugInfo, int Size) :
        IntPtrArray(debugInfo, ev_StoredStateId::MergeSSData((unsigned32) EV_SS_ID_INVALID,
                (unsigned32) ev_StoredStateId::Illegal)/* default value */,
                 1 /* step size */,
                 Size /* start size */ )
{
        TR_DEBUG1(EV_STORED_STATE, BIT_16, 0, "Constructor ev_StoredStateArray(%d)", Size);
}

void ev_StoredStateArray::
Zap(int index)  /* please note this will just zero the entry and not squeeze the array */
{
        ev_StoredStateId Thing((unsigned32) (*this)[index]);
        Thing.Zap();
        AddEntry(index, Thing);
}

ev_StoredStateId::
ev_StoredStateId(unsigned32 Formated)
{
        /* takes a Formated unsigned32 where the upper 16 bit is Id and lower */
        /* 16 bit is type */
        Parts.Id = GetId(Formated);
        Parts.SS_Type = GetType(Formated);
        Parts.Tc = GetTC(Formated);
        TR_DEBUG4(EV_STORED_STATE,BIT_0,0,
                "Constucted a ev_StoredStateId (%08x) Id = %08x type = %08x, TC = %d",
                Formated, Parts.Id, Parts.SS_Type, Parts.Tc);
}

boolean ev_StoredStateId::
Valid() const /* return true if there it is a valid stored state Id */
{
	TR_DEBUG3( EV_STORED_STATE, BIT_10, 0, "ev_StoredStateId::Valid %d %d %d",
		Parts.Id, Parts.SS_Type, ValidStoredStateId(Parts.Id) );
	boolean ret =  ((boolean) ( Parts.Id != EV_SS_ID_INVALID && Parts.SS_Type != Illegal &&
		ValidStoredStateId(Parts.Id, Parts.Tc) ));

	return ret;
}

void ev_StoredStateId::
DebugDump(FILE *fp, int /* indent */)const /* dump the stored state Id object */
{
	fprintf(fp, "ev_StoredStateId object -- Id = %d, TC = %d, SS_Type = ", Parts.Id, Parts.Tc);
	switch ( this -> Parts.SS_Type ) {
		case Sequential    : fprintf(fp, "Sequential\n"); break;
		case NonSequential : fprintf(fp, "NonSequential\n"); break;
		case Illegal       : fprintf(fp, "Illegal\n"); break;
		default            : fprintf(fp, "UNKNOWN (%08x)\n", Parts.SS_Type); break;
	}
}

/******************************************************************************/
/* Create a new stored state and open for writing */

boolean ev_StoredStateId::
OpenCreate(StoredStateType type)      
{
	TR_DEBUG3(EV_STORED_STATE,BIT_2,0
		,"OpenCreate ev_StoredStateId %d type = %d (%d)"
		,Parts.Id, type,Parts.SS_Type);
	if (Create(type)) { /* if creation is sucessful */
		return(OpenAppend()); /* now open it */
	} else return FALSE;
}

/******************************************************************************/

unsigned32 ev_StoredStateId::
MergeSSData(unsigned32 Id, unsigned32 SS_Type, unsigned32 tc) 
{
	ev_StoredStateId mergedSSData;
	mergedSSData.Parts.Id = Id;
	mergedSSData.Parts.SS_Type = (StoredStateType)SS_Type;
	mergedSSData.Parts.Tc = tc;
	return (mergedSSData.Whole);
}

/******************************************************************************/

ev_StoredStateId::StoredStateType ev_StoredStateId::
GetType(unsigned32 Data)
{
	ev_StoredStateId mergedSSData;
	mergedSSData.Whole = Data;
	return (mergedSSData.Parts.SS_Type);
}

/******************************************************************************/

unsigned16 ev_StoredStateId::
GetId(unsigned32 Data)
{
	ev_StoredStateId mergedSSData;
	mergedSSData.Whole = Data;
	return (mergedSSData.Parts.Id);
}

/******************************************************************************/

unsigned32 ev_StoredStateId::
GetTC(unsigned32 Data)
{
	ev_StoredStateId mergedSSData;
	mergedSSData.Whole = Data;
	return (mergedSSData.Parts.Tc);
}

/******************************************************************************/

ev_StoredStateId::
operator int() const
{
	EV_ASSERT2 (sizeof(int) >= sizeof(unsigned32), 
		"ev_StoredStateId: int (%d) too small to hold the result[unsigned32(%d)]",
		sizeof(int), sizeof(unsigned32) );
		
	return( MergeSSData((unsigned32) Parts.Id, (unsigned32) Parts.SS_Type, Parts.Tc) ); 
}

/******************************************************************************/
