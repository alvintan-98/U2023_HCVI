//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: DNT_CellTransitions.cxx
// Created: Sep 30, 1997
// Description:   
//
//    This file contains the CellTransition Table object used by the DNT Pattern
//    system for timing validation. The table constists of an array of shared
//    memory  pointers (one per pin) which point to EV_IdTransitTbl objects. 
//    These object store the Cell to Cell transitions that are contained in the
//    pattern object.  

#include <DNT_CellTransition.hxx>


//=====================================================================
// This class is used to store the CellId transitions on for each pin
// of the pattern object. The object contains an array of pointers (one 
// per pin) to IDTransitTbl objects.
//=====================================================================

//--------------------------------------------------------------------
// Constructor for CellTransition object
//--------------------------------------------------------------------
DNT_CellTransitions::
DNT_CellTransitions(): 
  EV_IdTransitTblArray(BASE_SHARED_SHMINFO, 1, 0), 
  Cache(FALSE), 
  NumPins(0),
  CacheTransitionTables(NULL),
  DataPagedIn(FALSE)
  
{
}

//--------------------------------------------------------------------
// Destructor for CellTransition object.
//--------------------------------------------------------------------
DNT_CellTransitions::
~DNT_CellTransitions()
  
{
  int num_pins = LargestDefined() +1;
  EV_IdTransitTblPtr* TransitionTables = GetArray();
  for (int  pin = 0; pin < num_pins; pin++)
    {
      if (!TransitionTables[pin].IsNull())
	{
	  EV_IdTransitTbl* table = TransitionTables[pin].dref();
	  delete table;
	}
    }

  if(( Cache == TRUE ) && CacheTransitionTables )
     DisableCache();
}


//--------------------------------------------------------------------
// Removes all shared memory used by the CellTransitionTable object
//--------------------------------------------------------------------
void DNT_CellTransitions::
RemoveMemory()
  
{
  int num_pins = LargestDefined() +1;
  EV_IdTransitTblPtr* TransitionTables = GetArray();
  for (int  pin = 0; pin < num_pins; pin++)
    {
      if (!TransitionTables[pin].IsNull())
	{
	  EV_IdTransitTbl* table = TransitionTables[pin].dref();
	  delete table;
	}
    }

  // free up the memory for the pin array
  Zap();

  // free any memory used if this object was cached
  if (Cache == TRUE)
    delete [] CacheTransitionTables;

  Cache = FALSE;
  NumPins =0;
  CacheTransitionTables = NULL;
  DataPagedIn = FALSE;
}



//--------------------------------------------------------------------
// Allocate the Shmptr array for the specified number of pins. Initially
// the contents of the array will be SHMNULL. When transitions are added
// The array will point to EV_IDTransitTbl objects (one per pin that is 
// used).
//--------------------------------------------------------------------
void DNT_CellTransitions::
Initialize (const EV_Pgid& pin_list)
  
{
  // check to see if the transition table object was already initialized.
  if (NumPins > 0) return;

  NumPins = (int)pin_list.Largest() +1;

  int size = 0;
  int* pins = pin_list.GetPinList(size);

  PreSize(NumPins-1);
  
  // get the list of pointer to the tranlsation table objects.
  EV_IdTransitTblPtr* TransitionTables =  GetArray();
   
    for (int index = 0; index < size; index++)
    {
#if !defined(STAND_ALONE)
      // create a TransitionTable for each pin used.
      TransitionTables[pins[index]] = new(BASE_SHARED_SHMINFO) EV_IdTransitTbl();
#else
      // create a TransitionTable for each pin used.
      TransitionTables[pins[index]] = new SAC_IdTransitTbl();
#endif // defined(STAND_ALONE)

    }
    
  /*
    */
}

//--------------------------------------------------------------------
// Allocate the Shmptr array for the specified number of pins. The
// contents of ShmptrArray will be set to  SHMNULL. This method is 
// used by the DNT_CellTransitionFileData when the transition data is
// read from the flex file.
// --------------------------------------------------------------------
#ifndef EVP_DO_DNT_CellTransitions_INLINES
void DNT_CellTransitions::Initialize (int num_pins) { NumPins = num_pins; PreSize(num_pins-1);   DataPagedIn = TRUE;}
#endif
  



//--------------------------------------------------------------------
// Set DataPagedIn attribute
// --------------------------------------------------------------------
#ifndef EVP_DO_DNT_CellTransitions_INLINES
void DNT_CellTransitions::SetPagedIn (int Set) { DataPagedIn = Set;}
#endif
  



//--------------------------------------------------------------------
// Enables caching the transition table data. This will create an array
// of virtual memory pointers to IdTransitTbl objects (one per pin). This
// array will allow the DNT_PatternLV object to get to a transition
// table for a pin without having to perform 2 drefs per pin (1 to get to 
// the array of EV_IdTransitTblPtr and another one to get to the table object).
// Note: the caching is only used which the pattern compile (original load
// from the .evo) is taking place.
//--------------------------------------------------------------------
void DNT_CellTransitions::
EnableCache()
{
  delete [] CacheTransitionTables;
  CacheTransitionTables = new EV_IdTransitTbl*[NumPins];

  
  EV_IdTransitTblPtr* TransitionTables = GetArray();
  for (int pin = 0; pin < NumPins; pin++)
    {
      if (!TransitionTables[pin].IsNull())
	{
	  CacheTransitionTables[pin] = TransitionTables[pin].dref();
	  CacheTransitionTables[pin]->EnableCache();
	}
      else
	CacheTransitionTables[pin] = NULL;
    }
  Cache = TRUE;
}

  
//--------------------------------------------------------------------
// Disables the transition table caching. This method deletes the array
// of pointers are sets the cache flag to FALSE.
//--------------------------------------------------------------------
void DNT_CellTransitions::
DisableCache()
{
  if (Cache == TRUE && CacheTransitionTables != NULL)
    {
      for (int pin = 0; pin < NumPins; pin++)
	{
	  if (CacheTransitionTables[pin] != NULL)
	    CacheTransitionTables[pin]->DisableCache();
	}
      
      delete [] CacheTransitionTables;
    }

  CacheTransitionTables = NULL;
  Cache = FALSE;
}

//--------------------------------------------------------------------
// Returns the number of pins of CellTransitions that are contained 
// in this object.
// --------------------------------------------------------------------
#ifndef EVP_DO_DNT_CellTransitions_INLINES
int DNT_CellTransitions::GetNumPins() { return NumPins; }
#endif


#if !defined(STAND_ALONE)
//--------------------------------------------------------------------
// Returns a pointer to the EV_IdTransitTbl object for the specified
// pin. If the pin is not used the return value will be NULL.  This method
// will get the pointer from the Cached array of pointer if the cache
// is enabled (EnableCache()), otherwise it will dref the ShmptrArray
// to get this data.
// --------------------------------------------------------------------

EV_IdTransitTbl* DNT_CellTransitions::
GetTransitionTable(int pin) const
  
{
  if (NumPins <= 0) return NULL;
  if (pin > NumPins || pin < 0) return NULL;
  if (Cache == TRUE) 
    return CacheTransitionTables[pin];
  else 
    return GetTransTable(pin);

}
#endif // !defined(STAND_ALONE)

//--------------------------------------------------------------------
// Returns a pointer to the EV_IdTransitTbl object for the specified
// pin. If the pin is not used the return value will be NULL.
//--------------------------------------------------------------------
EV_IdTransitTbl* DNT_CellTransitions::
GetTransTable(int pin) const
{
  EV_IdTransitTblPtr* TransitionTables = GetArray();
  if (!TransitionTables[pin].IsNull())
    return TransitionTables[pin].dref();

  return NULL;
}

//--------------------------------------------------------------------
// Displays the contents of the Transition Table object
//--------------------------------------------------------------------
void DNT_CellTransitions::
DebugDump(FILE *file, int indent) const

{
  fprintf (file, "%sDebugDump of DNT_CellTransitions, NumPins = %d \n",  BaseSharedObject::Indent(indent), NumPins);
  for (int pin = 0; pin < NumPins; pin++)
    {
      EV_IdTransitTbl* trans_table = GetTransitionTable(pin);
      if (trans_table != NULL)
	{
	  fprintf (file, "%sTransitions for Pin %d\n",  BaseSharedObject::Indent(indent +1), pin);
	  trans_table->DebugDump(file, indent +2);
	}
    }

  fprintf (file, "\n");

}
	       

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
