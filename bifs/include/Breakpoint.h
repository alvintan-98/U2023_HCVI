#ifndef BREAKPOINT_H
#define BREAKPOINT_H

////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Eric von Bayer (bayer)
// Module:      Breakpoint.h
// Created:     July 20, 2008
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              07/20/08       Initial implementation bayer_UTL_121292
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source:   /vobs/bifs/debug/Breakpoint.cpp
// Built-as: /vobs/src/4gl/class/UTLObjects/Breakpoint.cxx
//
////////////////////////////////////////////////////////////////////////////////

#include <PrimitiveArrays.hxx>
#include <pointer_typedefs.hxx>
#include <array_typedefs.hxx>
#include <SharedString.hxx>
#include <string>
#include <vector>
#include <list>
#include <map>

// External classes
class UUT_Block;
class UTL_UTest;
class EVO_CTest;

// Classes
class UTL_BreakpointCore;
class UTL_BreakpointSet;
class UTL_BreakpointListEntry;
class UTL_BreakpointStackEntry;
class UTL_DynamicBitset;
struct UTL_BreakpointFlags;


// Enums
enum UTL_BreakpointListType {
    UTL_BPL_Selected,
    UTL_BPL_Used,
    UTL_BPL_All,
    UTL_BPL_Register_Global,
    UTL_BPL_Register_Local,
    UTL_BPL_RegisterAndUsed  	// returns the set of TestProg Used and Registered.
};

enum UTL_BreakpointMode {
    UTL_BPM_Off,
    UTL_BPM_On,
    UTL_BPM_OnFail,
    UTL_BPM_MAX
};


// ***************************************************************************
//                                UTL_DynamicBitset
// ***************************************************************************
//
// Purpose: Dynamically sized bitfield that operates in shared memory.
//

class UTL_DynamicBitset {
    public:
        UTL_DynamicBitset();
        UTL_DynamicBitset( const UTL_DynamicBitset &other );
        ~UTL_DynamicBitset();

        bool IsSet( unsigned32 num ) const;
        bool IsAnySet() const;
        void Set( unsigned32 num );
        void Clear( unsigned32 num );
        void Clear();
        void Set( unsigned32 num, bool val ) {
            if( val ) { Set(num); } else { Clear(num); }
        }

        int MaxBit() const;   // Returns the maximum bit containable with the current storage
        int NumBitsSet() const;

        UTL_DynamicBitset &operator  =( const UTL_DynamicBitset &other );
        UTL_DynamicBitset &operator |=( const UTL_DynamicBitset &other );
        UTL_DynamicBitset &operator &=( const UTL_DynamicBitset &other );

        bool operator ==( const UTL_DynamicBitset &other ) const;
        bool operator !=( const UTL_DynamicBitset &other ) const;
    private:
        IntArray   bits;

    private:
        void internal_Update();
};

// ***************************************************************************
//                              UTL_BreakpointFlags
// ***************************************************************************
//
// Purpose: Flags for the status of breakpoints
//

struct UTL_BreakpointFlags {
    bool selected:1;
    bool used:1;

    UTL_BreakpointFlags() : selected(false), used(false) { }
};

// ***************************************************************************
//                             UTL_BreakpointListEntry
// ***************************************************************************
//
// Purpose: Information returned for the UI to consume
//

struct UTL_BreakpointListEntry {
    std::string               name;
    std::string               testgroup_name;
    std::string		      block_name;
    std::string		      ctest_name;
    UTL_BreakpointFlags  flags;

    UTL_BreakpointListEntry();
    UTL_BreakpointListEntry( const UTL_BreakpointListEntry &other);
    UTL_BreakpointListEntry( const char *_name, const char *_testgroup_name, const char* _block_name,
			     const UTL_BreakpointFlags &_flags );
    UTL_BreakpointListEntry( const char *_name, const char *_ctest_name, const UTL_BreakpointFlags &_flags );

    std::string GetName() const;  //SPR151590 Lidia 06.02.2014
    std::string GetFullName() const;  //SPR151590 Lidia 06.02.2014
    bool IsSelected() const;
    bool IsUsed() const;
    bool SetSelected(bool select_it);
};

typedef std::list<UTL_BreakpointListEntry> UTL_BreakpointList;

enum UTL_BreakpointParentType {
    UTL_BPT_None,
    UTL_BPT_CTest,
    UTL_BPT_Test,
    UTL_BPT_TestBlock
};

// ***************************************************************************
//                                UTL_BreakpointSet
// ***************************************************************************
//
// Purpose: Container for breakpoints on a TestProg, Test, or Test Block
//

class UTL_BreakpointSet : public BaseSharedObject {
    public:
        UTL_BreakpointSet();
        UTL_BreakpointSet( const UTL_BreakpointSet &other );
        ~UTL_BreakpointSet();
	UTL_BreakpointSet& operator = ( const UTL_BreakpointSet &other);

        // Each parent type should be defined here with a separate constructor,
        // there should be an entry in the UTL_BreakpointParentType enum, and
        // GetParentName should contain a case for handling it.  Currently
        // there's only the one.
	UTL_BreakpointSet( EVO_CTest* ctest );
	UTL_BreakpointSet( UTL_UTest* test );
	UTL_BreakpointSet( UTL_UTest* test, UUT_Block *block );

        UTL_BreakpointList GetList( UTL_BreakpointListType type ) const;

        void Select(const char *name, bool send_update = true);
        void Deselect(const char *name, bool send_update = true);
        void DeselectAll(bool send_update = true);
	void SetFromBreakpointList(const UTL_BreakpointList &bplist);  // Set this Set from the given list

        bool IsSelected(const char *name) const;
        bool IsUsed(const char *name) const;

        bool IsAnySelected() const;
        bool IsAnyUsed() const;
	bool AddNewBreakpoint(const char *name, bool set_selected);  // Add the breakpoint so this set.
	bool AddBreakpointSet(const UTL_BreakpointSet& bpset, bool set_selected = false); // add bpset to this set creating a superset.
	bool ClearBreakpointSet();  // Clear used and selected bits.

        // Return the test and  block's name
	UTL_BreakpointParentType GetParentType() const;
        std::string GetCTestName() const;
        std::string GetTestGroupName() const;
	std::string GetBlockName() const;
	std::string GetFullParentName() const;

        const char* GetToolString() const;
        void DebugDump(FILE* file, unsigned int indent) const;

    private:
        UTL_DynamicBitset           selected;
        UTL_DynamicBitset           used;

        UTL_BreakpointParentType    	parent_type;
        EVO_CTestPtr       		ctest_ptr;
        UTL_UTestPtr       		test_ptr;
	UUT_BlockPtr                block_ptr;


        friend class UTL_BreakpointCore;
        friend class UTL_BreakpointContext;
};

// ***************************************************************************
//                           UTL_BreakpointStackEntry
// ***************************************************************************
//
// Purpose: Stack of currently active UTL_BreakpointSets and information
//          to return to the previous state.
//

struct UTL_BreakpointStackEntry {
    UTL_BreakpointSet  *set;
    UTL_DynamicBitset   used;
    UTL_DynamicBitset   previous_state;
};

typedef std::vector<UTL_BreakpointStackEntry> UTL_BreakpointStack;

// ***************************************************************************
//                             UTL_BreakpointCore
// ***************************************************************************
//
// Purpose: Top level module that contains the global list of breakpoints and
//          the overall mode.  This also maintains the list of what is selected
//          so that the tools can present a global list for the whole system.
//

typedef std::map<std::string,unsigned32> UTL_BreakpointMap;

class UTL_BreakpointCore : public BaseSharedObject {
    public:
        UTL_BreakpointCore();
        ~UTL_BreakpointCore();

        // Services for BreakpointSets to deal with the breakpoint names
        int GetNumNames() const;
        const char *GetIdName( unsigned32 id ) const;
        unsigned32 GetNamesId( const char *name ) const;
        bool HasName( const char *name ) const;
	bool IsRegisterLocal( unsigned32 id ) const;

        // Service for breakpoint registration
        void RegisterBreakpoint( const char *name, bool send_update = true );
	void RegisterLocalBreakpoint( const char *name, bool send_update = true );

        // Services for BreakpointSets to register as being selected
        void RegisterBreakpointSet( UTL_BreakpointSet &set );
        bool UnregisterBreakpointSet( UTL_BreakpointSet &set );

        // Services for BreakpointSets to register as being used.  Used to hold parent objects.
        void RegisterUsedBreakpointSet( UTL_BreakpointSet &set );
        bool UnregisterUsedBreakpointSet( UTL_BreakpointSet &set );

        // Get a list of the breakpoints
        UTL_BreakpointList GetList( UTL_BreakpointListType type ) const;

        // Select a breakpoint
        bool Select( const char *full_name, bool send_update = true );

        // Deselect a breakpoint
        bool Deselect( const char *name, const char *testgroup_name, const char* block_name, bool send_update = true );
        bool Deselect( const char *name, const char *ctest_name, bool send_update = true );

        // Deselect all the breakpoints in the system
        void DeselectAll( bool send_update = true );

        // Top level breakpoint mode switches
        void SetMode( UTL_BreakpointMode mode, bool send_update = true );
        UTL_BreakpointMode GetMode() const;
        const char *GetModeString() const;

#ifdef PHASE_EXEC_LIB
        // Services for the UTL breakpoints
        bool Test( const char *name ) const;
        bool Break( const char *name, const char *text ) const;

        // Stack services
        void PushContext( UTL_BreakpointSet &set );
        void PopContext();
#endif

        // API for tools to find out where we are
        bool IsAtBreakpoint() const;


        // Emergency removal of all contexts
        void EmergencyClearContextStack();

        // Get a debug dump (done from TestProg)
        void DebugDump(FILE* file, unsigned int indent) const;

        friend class UDS::UTL_UDSGlobalOptions;

    private:
        ByteArray                 names;          // Array of null terminated names
        IntArray                  offsets;        // Array of offsets for strings
        unsigned32                next_offset;    // Offset in the array for the next breakpoint
        unsigned32                shared_num;     // Number of names in the arrays
        UTL_DynamicBitset         current_state;  // Current aggregate state
        UTL_DynamicBitset         register_global;     // Registered global bits
        UTL_DynamicBitset         register_local;     // Registered local bits
        UTL_BreakpointMode        mode;           // Mode for breakpoints
        sm_chrptr                 current_name;   // Name of the current breakpoint
        sm_chrptr                 ctest_name;    // concurrent test name (of the Set)
        sm_chrptr                 testgroup_name;    // testgroup name (of the Set)
        sm_chrptr                 block_name;    // block name (of the Set)
        bool			at_break;       // Flag to tell the system it is at the breakpoint

        UTL_BreakpointSetArray  all_selected;   // All breakpoint sets with selected breakpoints
	UTL_BreakpointSetArray	 all_sets;  // All breakpoint sets

    private:
        // Make sure these functions don't get autogenerated
        UTL_BreakpointCore( const UTL_BreakpointCore & );
        UTL_BreakpointCore &operator=( const UTL_BreakpointCore & );

        // THis function will be called from UTL_UDSGlobalOption to update the mode
        void UpdateMode(UTL_BreakpointMode _mode, bool send_update = true);

};

// ***************************************************************************
//                             UTL_BreakpointContext
// ***************************************************************************
//
// Purpose: Push a UTL_Breakpoint set into context and pop it when the class
//          goes out of scope.
//

class UTL_BreakpointContext {
    private:
        bool is_set;

        UTL_BreakpointContext();

    public:
        UTL_BreakpointContext( UTL_BreakpointSet &set );
        ~UTL_BreakpointContext();
};

#endif /* BREAKPOINT_H */

