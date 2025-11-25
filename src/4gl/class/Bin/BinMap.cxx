//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Fannie Ho
// Module: Bin.cxx
// Created: Oct 27, 1994
// Description: This files contains member functions of class EVO_Bin.
//

#include <TestProg.hxx>
#include "EventsAPI.h"

const char* BIN_RESULT_EXPR = "ExecResult";

inline 	
const SharedString* 
EVO_BinMap::GetSharedString (const char* string)
{
    	return EV_CURTP -> GetSharedStringTable ().Submit (EV_BIN_MAP, string);
}

EVO_BinMap::
EVO_BinMap (const char* name) :
	BaseSymbol (EV_BIN_MAP, name),
	BinNumbers (BASE_SYMBOL_SHMINFO, EVB_NullBin),
	SoftBins (BASE_SYMBOL_SHMINFO)
{
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
}

/* ***************************************************************************** */

EVO_BinMap::
EVO_BinMap (const EVO_BinMap& other) :
	BaseSymbol (other),
	BinNumbers (BASE_SYMBOL_SHMINFO, EVB_NullBin),
	SoftBins (BASE_SYMBOL_SHMINFO)
{
    int NumSoftBins = other.SoftBins.LargestDefined () + 1;
    if (NumSoftBins > 0) {
	BinNumbers.PreSize (NumSoftBins - 1);
	SoftBins.PreSize (NumSoftBins - 1);
    	for (int ii = 0; ii < NumSoftBins; ii++) {
	    EVO_Bin *Bin = other.GetBin (ii);
	    if (Bin != NULL)
	    	AddHWBin (*Bin, other.BinNumbers[ii]);
	}
    }
}

/* ***************************************************************************** */

EVO_BinMap::
~EVO_BinMap ()
{
    if (EV_CURTP -> GetActiveBinMap () == this) {
	EVO_Bin::ClearLinkToHWBins ();				/* Got to remove my reference from test program object */
	EV_CURTP->ClearActiveBinMap();
    }
    if (EV_CURTP->GetDefaultBinMap() == this) {
      EV_CURTP->ClearDefaultBinMap();
    }

    int NumBins = SoftBins.LargestDefined () + 1;
    for (int ii = 0; ii < NumBins; ii++) {
       RemoveHWBin (ii);
    }
}

/* ***************************************************************************** */
void EVO_BinMap::AddHWBinOnlyWhenNull( const EVO_Bin& bin, int number )
{
   int index = SoftBins.FindPtr( bin );
   if( index < 0 )
   {
      index = SoftBins.FindEmpty();
      tr_assert( index >= 0 );
      SoftBins[index] = bin;
      BinNumbers[index] = number;
      ( (EVO_Bin*)&bin )->AddAncestor( this );
   }
   else if( BinNumbers[index] == EVB_NullBin )
      BinNumbers[index] = number;
}

//------------------------------------------------------------------------------
void EVO_BinMap::
AddHWBin (const EVO_Bin &Bin, int BinNum)
{
    // Notify UIPC clients of children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

    int BinIndex = SoftBins.FindPtr (Bin);
    if (BinIndex < 0) {
	BinIndex = SoftBins.FindEmpty ();
	tr_assert (BinIndex >= 0);
	SoftBins[BinIndex] = Bin;
	BinNumbers[BinIndex] = BinNum;
	((EVO_Bin *) &Bin) -> AddAncestor (this);
    }
    else
	BinNumbers[BinIndex] = BinNum;

    // LTXun17269: When doing an overlay, Bin will be a NULL Object.  Do only
    // when the Bin is actually a bin.
    if(( Bin.GetType() == EV_BIN ) && ( EV_CURTP->GetActiveBinMap() == this ))
	((EVO_Bin *) &Bin) -> InstallHWBin (BinNumbers[BinIndex]);
}

/* ***************************************************************************** */
void EVO_BinMap::RemoveHWBin( int the_index )
{
   if( the_index < 0 ) return;

   EVO_Bin* bin = GetBin( the_index );
   if( bin == NULL ) return;

   // Notify UIPC clients of children change
   LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

   bin->DelAncestor( this );
   SoftBins.Zap( the_index );
   BinNumbers[ the_index ] = EVB_NullBin;
}

void EVO_BinMap::
RemoveHWBin (const EVO_Bin &Bin)
{
   RemoveHWBin( SoftBins.FindPtr( Bin ));
}

/* ***************************************************************************** */

int EVO_BinMap::
GetHWBin (const EVO_Bin &Bin) const
{
    int BinIndex = SoftBins.FindPtr (Bin);
    if (BinIndex >= 0)
	return BinNumbers[BinIndex];
    return EVB_NullBin;
}

/* ***************************************************************************** */

EVO_Bin *EVO_BinMap::
GetBin (int index) const
{
    if (index >= 0)
	return  SoftBins[index].dref ();
    return NULL;
}

/* ***************************************************************************** */

void EVO_BinMap::
InstallBinMap () const
{
    int NumBins = SoftBins.LargestDefined () + 1;
    int *BinNums = BinNumbers.GetArray ();
    int NumBinNums = BinNumbers.LargestDefined () + 1;
    for (int ii = 0; ii < NumBins; ii++) {
	EVO_Bin *Bin = GetBin (ii);
	if (Bin != NULL) {
	    tr_assert (ii < NumBinNums);

            // diana,spr103167 - this function gets called at load time when the
            // active binmap is set during EVA_TestProg::Load. At that point in the
            // load process, it is possible for a bin to be an EVO_NullSymbol if it
            // is a reference to the auto-generated evResetBin, which doesn't get
            // created until later. When that happens, our SetAncChange will replace
            // the null symbol and install the bin. So here just make sure this bin
            // object is really an EV_BIN 
            if (((BaseSymbol*)Bin)->GetType() == EV_BIN)
              Bin -> InstallHWBin (BinNums[ii]);
	}
    }
}

/* ***************************************************************************** */

void EVO_BinMap::
DebugDump__vtl (FILE* file, unsigned int indent, const char* select) const
{
    BaseSymbol::DebugDump__vtl (file, indent, select);
    EVO_BinMap *Ptr = (EVO_BinMap *) this;

    int NumBins = SoftBins.LargestDefined () + 1;
    for (int ii = 0; ii < NumBins; ii++) {
	EVO_Bin *Bin = GetBin (ii);
	if (Bin != NULL) {
	    fprintf (file, "%s%3d) Bin %20s = %d\n", EV_NS(Indent (indent + 1)), ii, EV_NS(Bin -> GetName ()), BinNumbers[ii]);
	}
    }
}

/* ***************************************************************************** */

void EVO_BinMap::
SetChange__vtl (const EVO_Status &  /*  stat  */)
{
	/* No action presently */
}

/* ***************************************************************************** */
void EVO_BinMap::SetAncChange__vtl( BaseStatusObj*    the_obj,
                                    const EVO_Status& the_status,
                                    EVO_StatusData*   the_data  )
{
   if(( the_status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
      ( the_status.IsChangeBitSet( EVO_Status::ChangedSubObj )))
   {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = ( const BaseSymbol* )the_obj;
      const BaseSymbol* newobj = NULL;
      if( the_data && ( the_data->GetType() == EVO_StatusData::SubObjChange ))
      {
         EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )the_data;
         oldobj = data->GetOldSymbol();
         newobj = data->GetNewSymbol();
      }

      boolean found = FALSE;
      ev_type atype = ( oldobj ? oldobj->GetType() : EV_NOTHING );
      if( atype == EV_NULL_SYMBOL )
         atype = (( EVO_NullSymbol* )oldobj )->GetOldType();

      if( atype == EV_BIN )
         for( int ii = SoftBins.LargestDefined(); !found && ( ii >= 0 ); ii-- )
            if( GetBin( ii ) == oldobj )
            {
               int hwbin = BinNumbers[ii];
               RemoveHWBin( ii );
               if( newobj != NULL) AddHWBin( *(( const EVO_Bin* )newobj ), hwbin );
               found = TRUE;
	    }
   }

    if (the_status.IsChangeBitSet(EVO_Status::RenameSubObj))
    {
        WN.Notify(EVO_BinMapPtr (this), EV_RENAME);
    }
}



/* ***************************************************************************** */

