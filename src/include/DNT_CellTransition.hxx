//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: DNT_CellTransition.hxx
// Created: Sep 30, 1997
// Description:
//

#ifndef DNT_CELLTRANSITION_HXX
#define DNT_CELLTRANSITION_HXX

#ifndef ID_TRANSIT_HXX
#include <IdTransit.hxx>
#endif

#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif


#else
// The object is to be build for use in shared memory


#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif

#endif // defined(STAND_ALONE)



// Uncoment these #define to enable inlining of potential inline methods.
#define EVP_DO_DNT_CellTransitions_INLINES
#include <array_typedefs.hxx>




//=====================================================================
// This class is used to store the CellId transitions on for each pin
// of the pattern object. The object contains an array of pointers (one 
// per pin) to IDTransitTbl objects.
//=====================================================================
class DNT_CellTransitions : public EV_IdTransitTblArray {
public:

  //--------------------------------------------------------------------
  // Constructor for CellTransition object
  //--------------------------------------------------------------------
  DNT_CellTransitions();

  //--------------------------------------------------------------------
  // Destructor for CellTransition object.
  //--------------------------------------------------------------------
  ~DNT_CellTransitions();

  //--------------------------------------------------------------------
  // Remove contents of the object, Returns the object to the state
  // it was before the constructor was called (all shared memory is
  // removed for the object.)
  //--------------------------------------------------------------------
  void RemoveMemory();

  //--------------------------------------------------------------------
  // Allocate the Shmptr array for the specified list of pins. A 
  // EV_IDTransitTbl object will be created for each pin in the pin_list.
  // If there are used pins in the pin list the array location for 
  // those pins will be set to SHMNULL. The EV_IdTransitTbl object will
  // have no transitions to start.
  //--------------------------------------------------------------------
  void Initialize (const EV_Pgid& pin_list);

  //--------------------------------------------------------------------
  // Enables caching the transition table data. This will create an array
  // of virtual memory pointers to IdTransitTbl objects (one per pin). This
  // array will allow the DNT_PatternLV object to get to a transition
  // table for a pin without having to perform 2 drefs per pin (1 to get to 
  // the array of EV_IdTransitTblPtr and another one to get to the table object).
  // Note: the caching is only used which the pattern compile (original load
  // from the .evo) is taking place.
  //--------------------------------------------------------------------
  void EnableCache();

  
  //--------------------------------------------------------------------
  // Disables the transition table caching. This method deletes the array
  // of pointers are sets the cache flag to FALSE.
  //--------------------------------------------------------------------
  void DisableCache();

  //--------------------------------------------------------------------
  // Returns the number of pins of CellTransitions that are contained 
  // in this object.
  //--------------------------------------------------------------------
  int GetNumPins();

  //--------------------------------------------------------------------
  // Returns a pointer to the EV_IdTransitTbl object for the specified
  // pin. If the pin is not used the return value will be NULL.  This method
  // will get the pointer from the Cached array of pointer if the cache
  // is enabled (EnableCache()), otherwise it will dref the ShmptrArray
  // to get this data.
  //--------------------------------------------------------------------
  EV_IdTransitTbl* GetTransitionTable(int pin) const;

  //--------------------------------------------------------------------
  // Displays the contents of the Transition Table object
  //--------------------------------------------------------------------
  void DebugDump(FILE *file, int indent) const;
  // this is here to resolve compiler hiding warnings
  void DebugDump(FILE *file, int indent, const char *) const
  { (*this).DebugDump(file,indent); }

  //--------------------------------------------------------------------
  // Returns TRUE if the cell transitions are currently in the object.
  // (They have been read from the .flex file, the cell transitions are
  // only in memory when they are being used, or the pattern is being
  // modified).
  //--------------------------------------------------------------------
  int TransitionsPagedIn();

  //--------------------------------------------------------------------
  // Set DataPagedIn attribute
  //--------------------------------------------------------------------
  void SetPagedIn (int Set);
      
private:
  friend class DNT_CellTransitionFileData;
  
  int               Cache;
  int               NumPins;
  EV_IdTransitTbl** CacheTransitionTables;
  int               DataPagedIn;
  

  //--------------------------------------------------------------------
  // Allocate the Shmptr array for the specified number of pins. The
  // contents of ShmptrArray will be set to  SHMNULL. This method is 
  // used by the DNT_CellTransitionFileData when the transition data is
  // read from the flex file.
  //--------------------------------------------------------------------
  void Initialize (int num_pins);
  
  //--------------------------------------------------------------------
  // Disable the copy Constructor for DNT_CellTransition object
  //--------------------------------------------------------------------
  DNT_CellTransitions(const DNT_CellTransitions& other);

  //--------------------------------------------------------------------
  // Disable operator= method for the DNT_CellTransition object
  //--------------------------------------------------------------------
  DNT_CellTransitions& operator=( const DNT_CellTransitions& other);


  //--------------------------------------------------------------------
  // Returns a pointer to the EV_IdTransitTbl object for the specified
  // pin. If the pin is not used the return value will be NULL.
  //--------------------------------------------------------------------
  EV_IdTransitTbl* GetTransTable(int pin) const;

};


#ifdef EVP_DO_DNT_CellTransitions_INLINES
//moved to DNT_CellTransition.cxx
inline int DNT_CellTransitions::GetNumPins() { return NumPins; }
inline void DNT_CellTransitions::Initialize(int num_pins) { NumPins = num_pins; PreSize(num_pins-1); DataPagedIn = TRUE; }
inline int DNT_CellTransitions::TransitionsPagedIn() { return DataPagedIn; }
inline void DNT_CellTransitions::SetPagedIn(int Set) { DataPagedIn = Set; }

#if defined(STAND_ALONE)
// The following are inlines for STAND_ALONE compile only, Caching is always 
// enabled for stand alone compile, thus we don't have to check to see if
// it is enabled to access the cache data.  This is being done to make the 
// STAND_ALONE compiler be as fast as possible.

inline EV_IdTransitTbl* DNT_CellTransitions::GetTransitionTable(int pin) const { return CacheTransitionTables[pin]; }

#endif // defined(STAND_ALONE)

#endif


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

