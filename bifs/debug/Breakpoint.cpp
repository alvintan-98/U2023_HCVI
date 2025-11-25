// ****************************** Unison ***************************************
// Breakpoint.cpp
// Source for breakpoint functionality
// ****************************** Unison ***************************************


#include <algorithm>
#include <map>
#include <vector>
#include <list>
#include <string>
#include <sstream>
#include <UTL_UTest.h>
#include <EVO_CTest.hxx>
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "UnisonErrors.h"
#include <UTL_UDSTaskDescription.h>
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

using namespace std;

extern int ev_i_am_utlrt;
extern int ev_i_am_evrt;
extern int ev_i_am_evtc;

const char *BreakpointOnFailStr = "OnFail";



// ***************************************************************************
//                          UTL_BreakpointListEntry
// ***************************************************************************
UTL_BreakpointListEntry::
UTL_BreakpointListEntry()
{
}

UTL_BreakpointListEntry::
UTL_BreakpointListEntry( const UTL_BreakpointListEntry &other) :
	name(other.name),
        testgroup_name(other.testgroup_name),
	block_name(other.block_name),
	ctest_name(other.ctest_name),
	flags(other.flags) {};


UTL_BreakpointListEntry::
UTL_BreakpointListEntry( const char *_name, const char *_testgroup_name, const char* _block_name,
			     const UTL_BreakpointFlags &_flags ) :
	name( _name ),
	testgroup_name( _testgroup_name ),
	block_name( _block_name),
	ctest_name(""),
	flags( _flags ) { };


UTL_BreakpointListEntry::
UTL_BreakpointListEntry( const char *_name, const char *_ctest_name, const UTL_BreakpointFlags &_flags ) :
	name( _name ),
	testgroup_name(""),
	block_name(""),
	ctest_name( _ctest_name ),
	flags( _flags ) { };


std::string UTL_BreakpointListEntry::   //SPR151590 Lidia 06.02.2014
GetName() const
{
    return name;   //SPR151590 Lidia 06.02.2014
}


std::string UTL_BreakpointListEntry:: //SPR151590 Lidia 06.02.2014
GetFullName() const
{
    std::string fullname("");
    if (ctest_name != "") {
	fullname = ctest_name;
	fullname += ".";
    }
    else {
	if (testgroup_name != "") {
	    fullname = testgroup_name;
	    fullname += ".";
	}

	if (block_name != "") {
	    fullname += block_name;
	    fullname += ".";
	}
    }
    fullname += name;
    return fullname;  //SPR151590 Lidia 06.02.2014
}


bool UTL_BreakpointListEntry::
IsSelected() const
{
    bool result = false;
    if (flags.selected)
	result = true;
    return result;
}


bool UTL_BreakpointListEntry::
IsUsed() const
{
    bool result = false;
    if (flags.used)
	result = true;
    return result;
}


bool UTL_BreakpointListEntry::
SetSelected(bool select_it)
{
    flags.selected = select_it;
    return true;
}


// ***************************************************************************
//                          UTL_BreakpointContext
// ***************************************************************************

UTL_BreakpointContext::
UTL_BreakpointContext( UTL_BreakpointSet &set ) : is_set( true ) {
#ifdef PHASE_EXEC_LIB
    if( ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt ) {
        SharedMemory::lock shmLock;
        EV_CURTP->GetBreakpointCore()->PushContext(set);
    }
#endif
}

UTL_BreakpointContext::
~UTL_BreakpointContext() {
#ifdef PHASE_EXEC_LIB
    if( (ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt) && is_set ) {
        SharedMemory::lock shmLock;
        EV_CURTP->GetBreakpointCore()->PopContext();
    }
#endif
}

// ***************************************************************************
//                           UTL_BreakpointCore
// ***************************************************************************

#ifdef PHASE_EXEC_LIB
// Used for acceleration during execution
static unsigned32            map_num = 0;   // Number in the mapping
static UTL_BreakpointMap     quick_map;     // Mapping for quick lookups
static UTL_BreakpointStack   bpStack;       // Stack of breakpoints
#endif

UTL_BreakpointCore::
UTL_BreakpointCore() :
        names( BASE_SHMINFO, 0, 256, 0 ),
        offsets( BASE_SHMINFO, 0, 32, 0 ),
        next_offset(0),
        shared_num(0),
        mode(UTL_BPM_Off),
        at_break(false),
        all_selected(BASE_SHMINFO),
        all_sets(BASE_SHMINFO)
{
    // Add the OnFail breakpoint to the BreakpointCore
    unsigned32 id = GetNamesId(BreakpointOnFailStr);
    register_global.Set( id );

}

UTL_BreakpointCore::
~UTL_BreakpointCore() {
    // Nothing to do
}

int UTL_BreakpointCore::
GetNumNames() const {
    return shared_num;
}

const char *UTL_BreakpointCore::
GetIdName( unsigned32 id ) const {
    return id < shared_num ? ((const char*) &names[ offsets[id] ]) : NULL;
}

unsigned32 UTL_BreakpointCore::
GetNamesId( const char *name ) const {
    // Use nc_this for all on demand updates.
    UTL_BreakpointCore *nc_this = const_cast<UTL_BreakpointCore*>( this );

    // Local variables
    int *offs = offsets.GetArray();
    char *strs = (char*) names.GetArray();

    if( !( ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt ) ) {

        for( unsigned32 id = 0; id < shared_num; id++ ) {
            if( strcmp( name, &strs[offs[id]] ) == 0 ) {
                return id;
            }
        }

#ifdef PHASE_EXEC_LIB
    } else {

        // Sync shared memory back to virtual if there are new entries
        while( map_num < shared_num ) {
             quick_map[ &strs[offs[map_num]] ] = map_num;
             map_num++;
        }

        // Lookup in the quick map
        UTL_BreakpointMap::const_iterator iter = quick_map.find( name );
        if( iter != quick_map.end() ) {
            return iter->second;
        }

        // Update the quick map
        quick_map[name] = map_num++;
#endif
    }

    // Resize the array
    int len = strlen(name) + 1;
    nc_this->names.PreSize( next_offset + len );
    strs = (char*) names.GetArray();

    // Add the offset in
    nc_this->offsets[shared_num] = next_offset;

    // Tack the string on the end
    strcpy( strs + next_offset, name );
    nc_this->next_offset += len;

    // Bump the counts and return the old one
    return nc_this->shared_num++;
}

bool UTL_BreakpointCore::
HasName( const char *name ) const {
    const int *offs = offsets.GetArray();
    const char *strs = (char*) names.GetArray();

    if( !( ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt ) ) {
        for( unsigned32 id = 0; id < shared_num; id++ ) {
            if( strcmp( name, &strs[offs[id]] ) == 0 ) {
                return true;
            }
        }
#ifdef PHASE_EXEC_LIB
    } else {
        // Sync shared memory back to virtual if there are new entries
        while( map_num < shared_num ) {
             quick_map[ &strs[offs[map_num]] ] = map_num;
             map_num++;
        }

        // Lookup in the quick map
        UTL_BreakpointMap::const_iterator iter = quick_map.find( name );
        if( iter != quick_map.end() ) {
            return true;
        }
#endif
    }
    return false;
}

bool  UTL_BreakpointCore::
IsRegisterLocal( unsigned32 id ) const
{
    bool result = false;
    if (id < (unsigned32)GetNumNames()) {
	result = register_local.IsSet( id );
    }
    return result;
}


void UTL_BreakpointCore::
RegisterBreakpoint( const char *name, bool send_update ) {
    unsigned32 id = GetNamesId(name);

    register_global.Set( id );

    // SPR 191649 - Breakpoint changes don't need to be sent out during program load as they fill up the socket buffers quite a bit
    // leading to deadlocks due to timing issues between utlmon, utlrt, and faproc.
    if (send_update && EV_CURTP->GetState() != EV_TP_LOADING) {
	EV_CURTP->Notify(EV_TP_NT_TRIG,0,0);
	EV_CURTP->EVXStateNotification(EVX_PROGRAM_BREAK_CHANGE, "Break change");
    }
}


void UTL_BreakpointCore::
RegisterLocalBreakpoint( const char *name, bool send_update ) {
    unsigned32 id = GetNamesId(name);

    register_local.Set( id );

    // SPR 191649 - Breakpoint changes don't need to be sent out during program load as they fill up the socket buffers quite a bit
    // leading to deadlocks due to timing issues between utlmon, utlrt, and faproc.
    if (send_update && EV_CURTP->GetState() != EV_TP_LOADING) {
	EV_CURTP->Notify(EV_TP_NT_TRIG,0,0);
	EV_CURTP->EVXStateNotification(EVX_PROGRAM_BREAK_CHANGE, "Break change");
    }
}


void UTL_BreakpointCore::
RegisterBreakpointSet( UTL_BreakpointSet &set ) {

    // Get the array and the length
    BaseSharedShmP<UTL_BreakpointSet> *arr = all_selected.GetArray();
    int num = all_selected.GetSize();

    // Make sure we aren't in the array already
    while( num-- > 0 ) {
        if( !arr->IsNull() && arr->dref() == &set ) {
            return;
        }
        arr++;
    }

    // Add the set to the list
    all_selected[ all_selected.FindEmpty() ] = &set;
}

void UTL_BreakpointCore::
RegisterUsedBreakpointSet( UTL_BreakpointSet &set ) {

    // Get the array and the length
    BaseSharedShmP<UTL_BreakpointSet> *arr = all_sets.GetArray();
    int num = all_sets.GetSize();

    // Make sure we aren't in the array already
    while( num-- > 0 ) {
        if( !arr->IsNull() && arr->dref() == &set ) {
            return;
        }
        arr++;
    }

    // Add the set to the list
    all_sets[ all_sets.FindEmpty() ] = &set;
}

bool UTL_BreakpointCore::
UnregisterBreakpointSet( UTL_BreakpointSet &set ) {

    // Get the array and the length
    BaseSharedShmP<UTL_BreakpointSet> *arr = all_selected.GetArray();
    int num = all_selected.GetSize();

    // Remove ourself from the array
    while( num-- > 0 ) {
        if( !arr->IsNull() && arr->dref() == &set ) {
            arr->SetNull();
            return true;
        }
        arr++;
    }

    // Noth there to unregister, return a bad status
    return false;
}

bool UTL_BreakpointCore::
UnregisterUsedBreakpointSet( UTL_BreakpointSet &set ) {

    // Get the array and the length
    BaseSharedShmP<UTL_BreakpointSet> *arr = all_sets.GetArray();
    int num = all_sets.GetSize();

    // Remove ourself from the array
    while( num-- > 0 ) {
        if( !arr->IsNull() && arr->dref() == &set ) {
            arr->SetNull();
            return true;
        }
        arr++;
    }

    // Noth there to unregister, return a bad status
    return false;
}

UTL_BreakpointList UTL_BreakpointCore::
GetList( UTL_BreakpointListType type ) const {
    UTL_BreakpointList list;

    switch (type) {
    case UTL_BPL_All:
	{
	    // Return a list of all breakpoints including registered global and registered local.
	    UTL_BreakpointList glist( GetList(UTL_BPL_Register_Global));
	    UTL_BreakpointList llist( GetList(UTL_BPL_Register_Local));
	    UTL_BreakpointList alist( GetList(UTL_BPL_Used));

	    // look for the fullname to be the same in lists.  If so delete it from the global list
	    char name1[BUFSIZ];
	    char name2[BUFSIZ];
	    char name3[BUFSIZ];
	    for(UTL_BreakpointList::iterator giter = glist.begin(); giter != glist.end(); ) {
		strcpy(name1, giter->GetFullName().c_str());	//SPR151590 Lidia 06.02.2014
		bool found_dupe = false;
		for(UTL_BreakpointList::const_iterator aiter = alist.begin(); aiter != alist.end(); aiter++) {
		    strcpy(name2, aiter->GetFullName().c_str());  //SPR151590 Lidia 06.02.2014
		    if (!strcmp(name1, name2)) {
			giter = glist.erase(giter);
			found_dupe = true;
			break;  // break from for loop.
		    }
		}
		if (found_dupe == false) {
		    giter++;
		}
	    }
	    for(UTL_BreakpointList::iterator liter = llist.begin(); liter != llist.end(); ) {
		strcpy(name3, liter->GetFullName().c_str());  //SPR151590 Lidia 06.02.2014
		bool found_dupe = false;
		for(UTL_BreakpointList::const_iterator aiter = alist.begin(); aiter != alist.end(); aiter++) {
		    strcpy(name2, aiter->GetFullName().c_str());  //SPR151590 Lidia 06.02.2014
		    if (!strcmp(name3, name2)) {
			liter = llist.erase(liter);
			found_dupe = true;
			break;
		    }
		}
		if (found_dupe == false) {
		    liter++;
		}
	    }

	    // Create the list so globals are first
	    // locals are next,
	    // and then used are after that.
	    list.splice(list.end(), glist);
	    list.splice(list.end(), llist);
	    list.splice(list.end(), alist);

	}
	break;
    case UTL_BPL_Selected:

	{
	    // Get the array and the length
	    BaseSharedShmP<UTL_BreakpointSet> *arr = all_selected.GetArray();
	    int num = all_selected.GetSize();

	    // Get all the selected breakpoints
	    while( num-- > 0 ) {
		if( !arr->IsNull() ) {
		    UTL_BreakpointList slist( arr->dref()->GetList(type) );
		    list.splice( list.end(), slist );
		}
		arr++;
	    }
	}
	break;
    case UTL_BPL_Used:
	{
	    BaseSharedShmP<UTL_BreakpointSet> *arr = all_sets.GetArray();
	    int num = all_sets.GetSize();

	    // Get all the selected breakpoints
	    while( num-- > 0 ) {
		if( !arr->IsNull() ) {
		    UTL_BreakpointList slist( arr->dref()->GetList(type) );  // use Used so test and block get filled correctly
		    list.splice( list.end(), slist );
		}
		arr++;
	    }
	}
	break;
    case UTL_BPL_Register_Global:
	{
	    // Variables for iterating
	    unsigned32 num_names = GetNumNames();
	    unsigned32 iter;

	    // Walk the breakpoints
	    for( iter = 0; iter < num_names; iter++ ) {

		// Filter based on various rules
		if( register_global.IsSet( iter ) ) {

		    // Grow the list and get a hold of the new element
		    list.resize( list.size() + 1 );
		    UTL_BreakpointListEntry &entry = list.back();

		    // Fill out the data
		    entry.name = EV_CURTP->GetBreakpointCore()->GetIdName( iter );
		    entry.flags.selected = EV_CURTP->GetBreakpoints()->IsSelected( entry.name.c_str() );
		    entry.flags.used = EV_CURTP->GetBreakpoints()->IsUsed( entry.name.c_str() );
		}
	    }
	}
	break;
    case UTL_BPL_Register_Local:
	{
	    BaseSharedShmP<UTL_BreakpointSet> *arr = all_sets.GetArray();
	    int num = all_sets.GetSize();

	    // Get all the selected breakpoints
	    while( num-- > 0 ) {
		if( !arr->IsNull() ) {
		    UTL_BreakpointList slist( arr->dref()->GetList(type) );
		    list.splice( list.end(), slist );
		}
		arr++;
	    }
	}
	break;
    case  UTL_BPL_RegisterAndUsed:
	{
	    UTL_BreakpointList glist( GetList(UTL_BPL_Register_Global));
	    UTL_BreakpointList ulist;
	    UTL_BreakpointSet *utl_bset = EV_CURTP->GetBreakpoints();
	    if(utl_bset != NULL) {
		ulist = utl_bset->GetList( UTL_BPL_Used );
	    }
	    // splice the lists together and delete duplicate names
	    char name1[BUFSIZ];
	    char name2[BUFSIZ];
	    for(UTL_BreakpointList::iterator giter = glist.begin(); giter != glist.end(); ) {
		strcpy(name1, giter->GetFullName().c_str());   //SPR151590 Lidia 06.02.2014
		bool found_dupe = false;
		for(UTL_BreakpointList::const_iterator uiter = ulist.begin(); uiter != ulist.end(); uiter++) {
		    strcpy(name2, uiter->GetFullName().c_str());   //SPR151590 Lidia 06.02.2014
		    if (!strcmp(name1, name2)) {
			giter = glist.erase(giter);
			found_dupe = true;
			break;  // break from for loop.
		    }
		}
		if (found_dupe == false) {
		    giter++;
		}
	    }
	    list.splice(list.end(), glist);
	    list.splice(list.end(), ulist);
	}
	break;
    }
    return list;
}


bool UTL_BreakpointCore::
Select( const char *full_name, bool send_update ) {

    if ((full_name == NULL) || (full_name[0] == '\0'))
	return false;
    if (strcmp (full_name, "") == 0)
	return false;

    char new_name[BUFSIZ];
    strcpy(new_name, full_name);
    strcat(new_name, ".");  // append '.' so getline will get the last part of the full name.

    // Split the string into dotted parts
    stringstream ss(new_name);
    string item;
    vector<string> elems;
    while( std::getline( ss, item, '.' ) ) {
        elems.push_back( item );
    }

    switch (elems.size()) {
    case 3: {  // test block
	UTL_UTest* utest = TR_FindTestGroupUTest(elems[0].c_str());
	if (NULL == utest) return false;

        UUT_Block *block = utest->GetBlock( elems[1].c_str() );
        if( block == NULL ) return false;

	block->AddNewBreakpoint(elems[2].c_str());
    }
	break;
    case 2: {  // test or ctest
  	UTL_UTest* utest = TR_FindTestGroupUTest(elems[0].c_str());
	if (utest != NULL) {
	    utest->AddNewBreakpoint(elems[1].c_str());
	}
	else {
	    EVO_CTest* ctest = TR_FindTestGroupCTest(elems[0].c_str());
	    if (ctest == NULL) return false;
	    ctest->AddNewBreakpoint(elems[1].c_str());
	}
    }
	break;
    case 1: {  // test program
	UTL_BreakpointSet *set = EV_CURTP->GetBreakpoints();
	if (set == NULL) return false;
	set->AddNewBreakpoint(elems[0].c_str(), true);
    }
    break;
 default:
     return false;
    }

    return true;
}


bool UTL_BreakpointCore::
Deselect( const char *name, const char *testgroup_name, const char* block_name, bool send_update )
{
    // Check pointers
    if (name == NULL) return false;

    // Get the array and the length
    BaseSharedShmP<UTL_BreakpointSet> *arr = all_selected.GetArray();
    int num = all_selected.GetSize();

    // Call Clear() on all selected breakpoints
    while( num-- > 0 ) {
        if( !arr->IsNull() ) {
            UTL_BreakpointSet *set = arr->dref();
            if( set )  {
		UTL_BreakpointParentType parent_type = set->GetParentType();
		switch (parent_type) {
		case UTL_BPT_None:
		    if( set->IsSelected(name) ) {
			set->Deselect( name, send_update );
			return true;
		    }
		    break;
		case UTL_BPT_Test:
		    if (testgroup_name == NULL) return false;
		    if( strcmp( testgroup_name, set->GetTestGroupName().c_str() ) == 0 ) {

			if( set->IsSelected(name) ) {
			    set->Deselect( name, send_update );
			    return true;
			}

			return false;
		    }
		    break;
		case UTL_BPT_TestBlock:
		    if ((testgroup_name == NULL) || (block_name == NULL)) return false;
		    if(( strcmp( testgroup_name, set->GetTestGroupName().c_str() ) == 0 ) &&
		       ( strcmp( block_name, set->GetBlockName().c_str() ) == 0 )){
			if( set->IsSelected(name) ) {
			    set->Deselect( name, send_update );
			    return true;
			}

			return false;

		    }
		    break;
        default: break;
		}
	    }
	}
        arr++;
    }
    return false;
}

bool UTL_BreakpointCore::
Deselect( const char *name, const char *ctest_name, bool send_update )
{
    // Check pointers
    if (name == NULL) return false;

    // Get the array and the length
    BaseSharedShmP<UTL_BreakpointSet> *arr = all_selected.GetArray();
    int num = all_selected.GetSize();

    // Call Clear() on all selected breakpoints
    while( num-- > 0 ) {
        if( !arr->IsNull() ) {
            UTL_BreakpointSet *set = arr->dref();
            if( set )  {
		UTL_BreakpointParentType parent_type = set->GetParentType();
		switch (parent_type) {
		case UTL_BPT_None:
		    if( set->IsSelected(name) ) {
			set->Deselect( name, send_update );
			return true;
		    }
		    break;
		case UTL_BPT_CTest:
		    if (ctest_name == NULL) return false;
		    if( strcmp( ctest_name, set->GetCTestName().c_str() ) == 0 ) {

			if( set->IsSelected(name) ) {
			    set->Deselect( name, send_update );
			    return true;
			}

			return false;
		    }
		    break;
		default:
		    return false;
		    break;
		}
	    }
	}
        arr++;
    }
    return false;
}

void UTL_BreakpointCore::
DeselectAll(bool send_update) {

    // Get the array and the length
    BaseSharedShmP<UTL_BreakpointSet> *arr = all_selected.GetArray();
    int num = all_selected.GetSize();

    // Call Clear() on all selected breakpoints
    while( num-- > 0 ) {
        if( !arr->IsNull() ) {
            UTL_BreakpointSet *set = arr->dref();

            if( set ) set->DeselectAll();
        }
        arr++;
    }

    // Zap the list as it is now empty
    all_selected.Zap();

    if( send_update ) {
        EV_CURTP->Notify(EV_TP_NT_TRIG,0,0);
        EV_CURTP->EVXStateNotification(EVX_PROGRAM_BREAK_CHANGE, "Break change");
    }
}

void UTL_BreakpointCore::
UpdateMode(UTL_BreakpointMode _mode, bool send_update) {
    mode = _mode;
    if (send_update) {
        EV_CURTP->Notify(EV_TP_NT_TRIG,0,0);
        EV_CURTP->EVXStateNotification(EVX_PROGRAM_BREAK_CHANGE, "Break change");
    }
}

void UTL_BreakpointCore::
SetMode( UTL_BreakpointMode _mode, bool send_update) {
    // synchronize with breakpoint setup in globlOption
    UDS::UTL_UDSGlobalOptions *globalOptions = EV_CURTP->GetUDSGlobalOptions();
    // When mode is On/Off, we only need to turn GlobalOption breakEnable to either true or false
    // but when it is fail, we need to turn on both fail and breakEnable to true
    if (globalOptions)
    {
        switch (_mode) {
          case UTL_BPM_OnFail:
              // Need to setBreakEnable first before setBreakOnFail
              globalOptions->SetBreakEnable(true, false); // do not broadcast update yet
              globalOptions->SetBreakOnFail(true, send_update);
              break;
          case UTL_BPM_On:
              // if mode has been switched from OnFail to On, then setOnFail to false: this will leave mode = UTL_BPM_On
              // and changed globalOption breakOnFail to false.  Otherwise, we only need to update mode only
              if (mode == UTL_BPM_OnFail)
                  globalOptions->SetBreakOnFail(false, send_update);
              else
                  globalOptions->SetBreakEnable(true, send_update);
              break;
          default:
              globalOptions->SetBreakEnable(false, send_update);
              break;
        }
    }
}



UTL_BreakpointMode UTL_BreakpointCore::
GetMode() const {
    return mode;
}

const char *UTL_BreakpointCore::
GetModeString() const {
    switch( mode ) {
        case UTL_BPM_Off:    return "Off";
        case UTL_BPM_On:     return "On";
        case UTL_BPM_OnFail: return "OnFail";
        default: return "<unknown>";
    }
}

#ifdef PHASE_EXEC_LIB

// For the UTL breakpoints
bool UTL_BreakpointCore::
Test( const char *name ) const {

    // For now we will always mark breakpoints.  This is about 1.5us vs 50ns.  If in the future
    // breakpoints are used too heavily, we can move these checks into the enabled only block.
    // The implication of this is that now the user would have to turn on breakpoints before
    // and run to see any (non registered) breakpoints in the tools.  By having this outside,
    // any run will mark breakpoints.
    if (name != NULL) {
	int id = GetNamesId( name );

	// Mark the breakpoint as used
	bool is_empty = bpStack.empty();
	if (is_empty == false) {
	    bpStack.back().used.Set( id );

	    if( mode == UTL_BPM_On ) {

		return current_state.IsSet(id);

	    } else if( mode == UTL_BPM_OnFail ) {
		if( strcmp( name, BreakpointOnFailStr ) == 0 ) {
		    return true;
		}
	    }
	}
    }
    return false;
}

bool UTL_BreakpointCore::
Break( const char *name, const char *text ) const {
    bool skipBreak = false;

    boolean has_error = FALSE;
    // Force null string to a null
    if ((name == NULL) || (name[0] == '\0')) {
	// Give error message
	has_error = TRUE;
	char buff[BUFSIZ];
	strcpy(buff, "An un-named breakpoint has been encountered.  Breakpoints must be named.");
	UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, buff, "breakpoint", __FILE__, __LINE__);
    }

    if( (has_error == FALSE) && (Test(name)) ) {
        UTL_BreakpointCore *nc_this = const_cast<UTL_BreakpointCore*>( this );

        // Mark that we're at a breakpoint
        nc_this->at_break = true;

        // register the current breakpoint/and where it came from (if we're not a forced breakpoint)
        if( name ) {
            nc_this->current_name.strcpy( name, BASE_SHMINFO );

            for( UTL_BreakpointStack::reverse_iterator riter( bpStack.rbegin() );
                riter != bpStack.rend(); ++riter ) {

                // Look from the back of the stack for the first occurance of the breakpoint
		// If this is the OnFail Breakpoint then stop if mode is OnFail
		if(( riter->set->IsSelected(name) ) ||
		   (!strcmp(name, BreakpointOnFailStr) && (mode == UTL_BPM_OnFail))) {
            if (!stgcore::PrivacyWrappers::IsDisplayAccessAllowedInContext())
            {
                skipBreak = true;
                break; // out of for loop - we are trying to stop, but are private
            }
            
		    UTL_BreakpointParentType ptype = riter->set->GetParentType();
		    switch (ptype) {
		    case UTL_BPT_None:
			break;
		    case UTL_BPT_CTest:
			nc_this->ctest_name.strcpy( riter->set->GetCTestName().c_str(), BASE_SHMINFO );
			break;
		    case UTL_BPT_Test:
			nc_this->testgroup_name.strcpy( riter->set->GetTestGroupName().c_str(), BASE_SHMINFO );
			break;
		    case UTL_BPT_TestBlock:
			nc_this->testgroup_name.strcpy( riter->set->GetTestGroupName().c_str(), BASE_SHMINFO );
			nc_this->block_name.strcpy( riter->set->GetBlockName().c_str(), BASE_SHMINFO );
			break;
		    }
                }
            }
        }

        // Call the breakpoint
        if (!skipBreak)
            EV_BreakPoint( text );

        // Clear out the cached data
        nc_this->at_break = false;
        nc_this->ctest_name.free();
        nc_this->testgroup_name.free();
        nc_this->block_name.free();
        nc_this->current_name.free();
    }

    // Return true if we aren't in a normal run mode at the end
    return tr_sp->reset_flag != EVs_RUN_MODE;
}

void UTL_BreakpointCore::
PushContext( UTL_BreakpointSet &in_set ) {

    // Add a new node to the end
    bpStack.resize( bpStack.size() + 1 );
    UTL_BreakpointStackEntry &entry = bpStack.back();

    // Set the current breakpoint set
    entry.set = &in_set;

    // Preserve the current state
    entry.previous_state = current_state;

    // Set the current state to include the new breakpoint set
    current_state |= in_set.selected;
}

void UTL_BreakpointCore::
PopContext() {

    // Get the last node
    UTL_BreakpointStackEntry &entry = bpStack.back();

    // Push the used bits back to the entry
    bool has_any_used = entry.set->IsAnyUsed();
    entry.set->used |= entry.used;
    if ((!has_any_used) && (entry.used.IsAnySet())) {
	RegisterUsedBreakpointSet(*entry.set);
    }

        // Promote the used entries to the parent
    if(( bpStack.size() > 1 ) && ( entry.set->GetParentType() == UTL_BPT_TestBlock)) {
        // Find the test for this block
        UTL_BreakpointStack::iterator iter;
	for (iter=bpStack.begin(); iter<bpStack.end(); iter++ ) {
	    if (iter->set->GetParentType() == UTL_BPT_Test) {
		iter->used |= entry.used;
		break;
	    }
	}
    }

    if(( bpStack.size() > 1 ) && ( entry.set->GetParentType() == UTL_BPT_Test)) {
        // Find the CTest for this test if it exists
        UTL_BreakpointStack::iterator iter;
	for (iter=bpStack.begin(); iter<bpStack.end(); iter++ ) {
	    if (iter->set->GetParentType() == UTL_BPT_CTest) {
		iter->used |= entry.used;
		break;
	    }
	}
    }

    // Reset the state to the previous state
    current_state = entry.previous_state;

    // Pop the end off of the stack
    bpStack.pop_back();
}

void UTL_BreakpointCore::
EmergencyClearContextStack() {

    // Go down quick, don't set any bits
    bpStack.clear();
    current_state.Clear();

    at_break = false;
    mode = UTL_BPM_Off;
    current_name.free();
    ctest_name.free();
    testgroup_name.free();
    block_name.free();
}

#endif

bool UTL_BreakpointCore::
IsAtBreakpoint() const {
  return at_break;
}


void UTL_BreakpointCore::
DebugDump(FILE* file, unsigned int indent) const {
    fprintf(file, "%sMode = %s\n\n", ev_Indent(indent), GetModeString() );
    fprintf(file, "%sRegistered Names:\n", ev_Indent(indent) );

    // Variables for iterating
    unsigned32 num_names = GetNumNames();
    unsigned32 iter, count = 0;

    // Walk the breakpoints
    for( iter = 0; iter < num_names; ++iter ) {

        // Filter based on various rules
        if( (register_global.IsSet( iter )) || ( register_local.IsSet( iter )) ) {

            fprintf( file, "%s%s\n", ev_Indent(indent+1), EV_CURTP->GetBreakpointCore()->GetIdName( iter ) );
            ++count;
        }
    }
    if( !count ) {
        fprintf(file, "%s(no registered breakpoint names)\n", ev_Indent(indent+1) );
    }

    UTL_BreakpointList all_bp = GetList(UTL_BPL_Used);
    fprintf( file, "\n%s%-30s %-10s %-10s\n", ev_Indent(indent), "Breakpoint", "Used", "Selected");
    for(UTL_BreakpointList::const_iterator iter = all_bp.begin(); iter != all_bp.end(); iter++) {
	fprintf( file, "%s%-30s %-10d %-10d\n", ev_Indent(indent), iter->GetFullName().c_str(), iter->IsUsed(), iter->IsSelected());  //SPR151590 Lidia 06.02.2014
    }

}


// ***************************************************************************
//                              UTL_BreakpointSet
// ***************************************************************************

UTL_BreakpointSet::
    UTL_BreakpointSet() :
    BaseSharedObject(),
    parent_type(UTL_BPT_None)
{
    // Nothing to do
}

UTL_BreakpointSet::
UTL_BreakpointSet( EVO_CTest *ctest ) :
    BaseSharedObject(),
    parent_type(UTL_BPT_CTest),
    ctest_ptr(ctest )
{
    // Nothing to do
}
UTL_BreakpointSet::
UTL_BreakpointSet( UTL_UTest *test ) :
    BaseSharedObject(),
    parent_type(UTL_BPT_Test),
    test_ptr(test )
{
    // Nothing to do
}

UTL_BreakpointSet::
UTL_BreakpointSet( UTL_UTest *test, UUT_Block *block ) :
    BaseSharedObject(),
    parent_type(UTL_BPT_TestBlock),
    test_ptr( test ),
    block_ptr( block )
{
    // Nothing to do
}

UTL_BreakpointSet::
UTL_BreakpointSet( const UTL_BreakpointSet &other )
{
    *this = other;
}

UTL_BreakpointSet::
~UTL_BreakpointSet() {
    EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*this);
    EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*this);
}


UTL_BreakpointSet &UTL_BreakpointSet::
operator = ( const UTL_BreakpointSet &other )
{
    selected = other.selected;
    used = other.used;
    parent_type = other.parent_type;
    ctest_ptr = other.ctest_ptr;
    test_ptr = other.test_ptr;
    block_ptr = other.block_ptr;

    if( selected.IsAnySet() ) {
        EV_CURTP->GetBreakpointCore()->RegisterBreakpointSet(*this);
    }
    if( used.IsAnySet() ) {
        EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*this);
    }

	return *this;
}


UTL_BreakpointList UTL_BreakpointSet::
GetList( UTL_BreakpointListType type ) const {

    // Get registered breakpoints from the core object if they are requested
    if (type == UTL_BPL_Register_Global) {
        return EV_CURTP->GetBreakpointCore()->GetList( type );
    }

    if (type == UTL_BPL_All) {
	UTL_BreakpointList llist = GetList(UTL_BPL_Register_Local);
	UTL_BreakpointList alist = GetList(UTL_BPL_Used);

	char name1[BUFSIZ];
	char name2[BUFSIZ];
	for(UTL_BreakpointList::iterator liter = llist.begin(); liter != llist.end(); ) {
	    strcpy(name1, liter->GetFullName().c_str());   //SPR151590 Lidia 06.02.2014
	    bool found_dupe = false;
	    for(UTL_BreakpointList::const_iterator aiter = alist.begin(); aiter != alist.end(); aiter++) {
		strcpy(name2, aiter->GetFullName().c_str());  //SPR151590 Lidia 06.02.2014
		if (!strcmp(name1, name2)) {
		    liter = llist.erase(liter);
		    found_dupe = true;
		    break;
		}
	    }
	    if (found_dupe == false) {
		liter++;
	    }
	}

	// Create the list so globals are first
	// locals are next,
	// and then used are after that.
	UTL_BreakpointList list;
	list.splice(list.end(), llist);
	list.splice(list.end(), alist);

	return list;
    }
    // List to hold all the breakpoints
    UTL_BreakpointList break_list;

    // Variables for iterating
    unsigned32 num_names = EV_CURTP->GetBreakpointCore()->GetNumNames();
    unsigned32 iter;

    // Walk the breakpoints
    for( iter = 0; iter < num_names; iter++ ) {
      // Filter based on various rules
        if( (type == UTL_BPL_Used && used.IsSet( iter ) ) ||
	    ( type == UTL_BPL_Selected && selected.IsSet( iter ) ) ||
	    (type == UTL_BPL_Register_Local && used.IsSet( iter ) && EV_CURTP->GetBreakpointCore()->IsRegisterLocal(iter)) ) {

            // Grow the list and get a hold of the new element
            break_list.resize( break_list.size() + 1 );
            UTL_BreakpointListEntry &entry = break_list.back();

            // Fill out the data
            entry.name = EV_CURTP->GetBreakpointCore()->GetIdName( iter );
            entry.flags.selected = selected.IsSet( iter );
            entry.flags.used = used.IsSet( iter );
            entry.ctest_name = GetCTestName();
            entry.testgroup_name = GetTestGroupName();
            entry.block_name = GetBlockName();
        }
    }

    // Return the list
    return break_list;
}

void UTL_BreakpointSet::
Select(const char *name, bool send_update) {

    // Get the ID based on the name
    unsigned32 id = EV_CURTP->GetBreakpointCore()->GetNamesId( name );

    // Find out the previous state
    bool had_any_set = selected.IsAnySet();
    bool had_any_used = used.IsAnySet();

    // Set both the breakpoint and the fact that it is used
    selected.Set( id );
    used.Set( id );

    // If we didn't have any set before, then register ourself
    if( !had_any_set ) {
        EV_CURTP->GetBreakpointCore()->RegisterBreakpointSet(*this);
    }
    if( !had_any_used ) {
        EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*this);
    }

    if( send_update ) {
        if( parent_type == UTL_BPT_None ) {
            EV_CURTP->Notify(EV_TP_NT_TRIG,0,0);
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_BREAK_CHANGE, "Break change");
        } else {
            EV_CURTP->Notify(EV_BREAKPOINT_CHANGE,1,0);
        }
    }
}


void UTL_BreakpointSet::
Deselect(const char *name, bool send_update) {

    bool had_any_set = selected.IsAnySet();
//  bool had_any_used = used.IsAnySet();

    selected.Clear( EV_CURTP->GetBreakpointCore()->GetNamesId( name ) );

    if( had_any_set && !selected.IsAnySet() ) {
        EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*this);
    }
//  if( had_any_used && !used.IsAnySet() ) {
//      EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*this);
//  }

    if( send_update ) {
        if( parent_type == UTL_BPT_None ) {
            EV_CURTP->Notify(EV_TP_NT_TRIG,0,0);
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_BREAK_CHANGE, "Break change");
        } else {
            EV_CURTP->Notify(EV_BREAKPOINT_CHANGE,1,0);
        }
    }
}

void UTL_BreakpointSet::
DeselectAll(bool send_update) {
    bool had_any_set = selected.IsAnySet();
    bool had_any_used = used.IsAnySet();

    selected.Clear();

    if( had_any_set ) {
        EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*this);
    }
    if( !had_any_used ) {
        EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*this);
    }

    if( send_update ) {
        if( parent_type == UTL_BPT_None ) {
            EV_CURTP->Notify(EV_TP_NT_TRIG,0,0);
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_BREAK_CHANGE, "Break change");
        } else {
            EV_CURTP->Notify(EV_BREAKPOINT_CHANGE,1,0);
        }
    }
}

void UTL_BreakpointSet::
SetFromBreakpointList(const UTL_BreakpointList &bplist)
{
    bool had_any_set = selected.IsAnySet();
//  bool had_any_used = used.IsAnySet();

    for(UTL_BreakpointList::const_iterator iter = bplist.begin(); iter != bplist.end(); iter++) {
	const unsigned32 bpid = EV_CURTP->GetBreakpointCore()->GetNamesId(iter->name.c_str());
	if (selected.IsSet(bpid) || used.IsSet(bpid)) {
	    // if we're here then this Set knows about this breakpoint
	    selected.Set(bpid, iter->flags.selected);
	    // used.Set(bpid, iter->flags.used);  dont do this until explicitly told to.
	}
    }
    // If we didn't have any set before, then register ourself
    bool any_set = selected.IsAnySet();
    if ((!had_any_set) && (any_set)) {
        EV_CURTP->GetBreakpointCore()->RegisterBreakpointSet(*this);
    }
    else if ((had_any_set) && (!any_set)) {
        EV_CURTP->GetBreakpointCore()->UnregisterBreakpointSet(*this);
    }
//  bool any_used = used.IsAnySet();
//  if ((!had_any_used) && (any_used)) {
//      EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*this);
//  }
//  else if ((had_any_used) && (!any_used)) {
//      EV_CURTP->GetBreakpointCore()->UnregisterUsedBreakpointSet(*this);
//  }
}

bool UTL_BreakpointSet::
IsSelected(const char *name) const {
    return EV_CURTP->GetBreakpointCore()->HasName(name) && selected.IsSet( EV_CURTP->GetBreakpointCore()->GetNamesId( name ) );
}

bool UTL_BreakpointSet::
IsUsed(const char *name) const {
    return EV_CURTP->GetBreakpointCore()->HasName(name) && used.IsSet( EV_CURTP->GetBreakpointCore()->GetNamesId( name ) );
}

bool UTL_BreakpointSet::
IsAnySelected() const {
    return selected.IsAnySet();
}

bool UTL_BreakpointSet::
IsAnyUsed() const {
    return used.IsAnySet();
}

bool UTL_BreakpointSet::
AddNewBreakpoint(const char *name, bool set_selected) {
    // Add the breakpoint to the core and then mark the breakpoint as used and selected.
    // If the breakpoint already exists then mark it used and selected for this set.
    if (set_selected) {
	Select (name);  // Select does what is needed.
    }
    else {
	bool had_any_used = used.IsAnySet();
	// Get the ID based on the name
	unsigned32 id = EV_CURTP->GetBreakpointCore()->GetNamesId( name );
	used.Set( id );
	if( !had_any_used ) {
	    EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*this);
	}
    }

    return true;
}

bool UTL_BreakpointSet::
AddBreakpointSet(const UTL_BreakpointSet& bpset, bool set_selected)
{
    // create a superset by adding bpset to this set.
    // only add used if set.  Do not change selected unless told to.  The superset must get
    // explicitly selected.

    bool had_any_used = used.IsAnySet();
    used |= bpset.used;
    if( !had_any_used) {
        EV_CURTP->GetBreakpointCore()->RegisterUsedBreakpointSet(*this);
    }
    if (true == set_selected) {
	selected |= bpset.selected;
    }

	return true;
}

// clear the used and select bits for this set.
bool UTL_BreakpointSet::
ClearBreakpointSet()
{
    selected.Clear();
    used.Clear();
    return true;
}



std::string UTL_BlockBreakpointName( const UUT_BlockPtr &ptr )
{
    const UUT_Block *bptr = ptr.dref();
    if( bptr != NULL ) {
	const char *title = bptr->GetTitle();
	if( title ) {
            std::string name(title);
	    return name;
	} else {
	    std::string name("NONAME");
	    return name;
	}
    }
    return "";
}


std::string UTL_BreakpointSet::
GetBlockName() const {
    switch( parent_type ) {
    case UTL_BPT_TestBlock:
	return UTL_BlockBreakpointName( block_ptr );
	break;
    default:
	return std::string("");
    }
}


std::string UTL_CTestBreakpointName( const EVO_CTestPtr &ptr )
{
    const EVO_CTest *fptr = ptr.dref();
    if( fptr != NULL ) {
	const char *fname = fptr->GetDisplayName();
	if( fname ) {
	    std::string name(fname);
	    return name;
	} else {
	    std::string name("NONAME");
	    return name;
	}
    }
    return "";
}

std::string UTL_TestGroupBreakpointName( const UTL_UTestPtr &ptr )
{
    const UTL_UTest *fptr = ptr.dref();
    if( fptr != NULL ) {
	const char *fname = fptr->GetDisplayName();
	if( fname ) {
	    std::string name(fname);
	    return name;
	} else {
	    std::string name("NONAME");
	    return name;
	}
    }
    return "";
}

std::string UTL_BreakpointSet::
GetTestGroupName() const {
    switch( parent_type ) {
    case UTL_BPT_TestBlock:
    case  UTL_BPT_Test:
	return UTL_TestGroupBreakpointName( test_ptr );
	break;
    default:
	return std::string("");
    }
}

std::string UTL_BreakpointSet::
GetCTestName() const {
    switch( parent_type ) {
    case  UTL_BPT_CTest:
	return UTL_CTestBreakpointName( ctest_ptr );
	break;
    default:
	return std::string("");
    }
}

std::string UTL_BreakpointSet::
GetFullParentName() const {
    switch( parent_type ) {
    case UTL_BPT_CTest:
	return GetCTestName();
	break;
    case UTL_BPT_Test:
	return GetTestGroupName();
	break;
    case UTL_BPT_TestBlock:
	{
	    std::string name = GetTestGroupName();
	    name += ".";
	    name += GetBlockName();
	    return name;
	}
	break;
    default:
	return std::string("");
    }

}


const char* UTL_BreakpointSet::
GetToolString() const {
    if( !selected.IsAnySet() ) {
        return "None";
    } else if( used == selected ) {
        return "All";
    } else {
        return "Some";
    }
}


UTL_BreakpointParentType  UTL_BreakpointSet::
GetParentType() const
{
    return parent_type;
}

void UTL_BreakpointSet::
DebugDump(FILE* file, unsigned int indent) const {

  // Display the list of breakpoints actually set
  fprintf(file, "%sParent Full Name:  %s\n", ev_Indent(indent), GetFullParentName().c_str() );

  fprintf(file, "%sSet:  %-4s", ev_Indent(indent), GetToolString() );
  if( selected.IsAnySet() ) {
      fprintf(file, " (" );
      int max = selected.MaxBit();
      bool first = true;
      for( int iter = 0; iter < max; iter++ ) {
          if( selected.IsSet(iter) ) {
              fprintf(file, ( first ? "%s" : "|%s" ), EV_CURTP->GetBreakpointCore()->GetIdName(iter) );
              first = false;
          }
      }
      fprintf(file, ")[%d/%d]", selected.NumBitsSet(), used.NumBitsSet() );
  }

  // Display the list of breakpoints actually that are used (checked) during this context
  if (used.NumBitsSet() <= 0) {
      fprintf(file, "\n%sUsed:  %-4s\n", ev_Indent(indent), "None" );
  }
  else {
      fprintf(file, "\n%sUsed: (", ev_Indent(indent));
      int max = used.MaxBit();
      bool first = true;
      for( int iter = 0; iter < max; iter++ ) {
	  if( used.IsSet(iter) ) {
	      fprintf(file, ( first ? "%s" : "|%s" ), EV_CURTP->GetBreakpointCore()->GetIdName(iter) );
	      first = false;
	  }
      }
      fprintf(file, ")[%d]\n", used.NumBitsSet() );
  }
}


// ***************************************************************************
//                                UTL_DynamicBitset
// ***************************************************************************

UTL_DynamicBitset::
UTL_DynamicBitset() : bits( BASE_SHMINFO, 0 ) {
    // Nothing to do
}

UTL_DynamicBitset::
UTL_DynamicBitset( const UTL_DynamicBitset &other ) : bits( other.bits, BASE_SHMINFO )  {
    // Nothing to do
}

UTL_DynamicBitset::
~UTL_DynamicBitset() {
    // Nothing to do-
}

// This needs to be immensely fast
bool UTL_DynamicBitset::
IsSet( unsigned32 num ) const {

    if( num >= (unsigned32)(bits.GetSize() << 5) ) return false;

    return ( bits[ num >> 5 ] & ( 1 << ( num & 0x1F ) ) ) ? true : false;
}

// This needs to be immensely fast
bool UTL_DynamicBitset::
IsAnySet() const {
//    return NumBitsSet() != 0;
// This is now slow till we figure out why the size is varying
    return bits.GetSize() != 0;
}

void UTL_DynamicBitset::
Set( unsigned32 num ) {

    bits[ num >> 5 ] |= ( 1 << ( num & 0x1F ) );
}

void UTL_DynamicBitset::
Clear( unsigned32 num ) {

    // We don't resize for clears as all extra bits are assumed
    // to be clear anyways.
    if( num >= (unsigned32)(bits.GetSize() << 5) ) return;

    // Clear the bit
    bits[ num >> 5 ] &= ~( 1 << ( num & 0x1F ) );

    // Update the internals
    internal_Update();
}

void UTL_DynamicBitset::
Clear() {
    bits.Memory_Destroy();
}

int UTL_DynamicBitset::
MaxBit() const {
    return ( bits.GetSize() << 5 ) - 1;
}

int UTL_DynamicBitset::
NumBitsSet() const {
    unsigned32 *ptr = (unsigned32*) bits.GetArray();
    unsigned32 *end = ptr + bits.GetSize();

    int num = 0;
    unsigned int val;

    while( ptr < end ) {
        val = *ptr;
        while( val ) {
            if( val & 0x1 ) {
                num++;
            }
            val >>= 1;
        }
        ptr++;
    }

    return num;
}

void UTL_DynamicBitset::
internal_Update() {
    unsigned32 *ptr = (unsigned32*) bits.GetArray();
    unsigned32 *end = ptr + bits.GetSize();

    bool has_bits = false;

    while( ptr < end ) {
        if( *ptr++ ) {
            has_bits = true;
            break;
        }
    }

    if( !has_bits ) Clear();
}

UTL_DynamicBitset &UTL_DynamicBitset::
operator =( const UTL_DynamicBitset &other ) {
    bits = other.bits;
    return *this;
}

UTL_DynamicBitset &UTL_DynamicBitset::
operator |=( const UTL_DynamicBitset &other ) {

    // Get the lengths
    unsigned32 len = bits.GetSize();
    unsigned32 olen = other.bits.GetSize();

    // Grow our bitstring
    if( len == 0 ) {
        return (*this = other);
    } else if( len < olen ) {
        bits.PreSize( olen );
        len = olen;
    }

    // Calculate the beginning/ending pointers
    unsigned32 *ptr = (unsigned32*) bits.GetArray();
    unsigned32 *end = ptr + min( len, olen );
    unsigned32 *optr = (unsigned32*) other.bits.GetArray();


    // Or all the bits together, the remainder will stay the same
    while( ptr < end ) {
        *ptr++ |= *optr++;
    }

    return *this;
}

UTL_DynamicBitset &UTL_DynamicBitset::
operator &=( const UTL_DynamicBitset &other ) {

    // Calculate the beginning/ending pointers
    unsigned32 *ptr = (unsigned32*) bits.GetArray();
    unsigned32 *end = ptr + min( bits.GetSize(), other.bits.GetSize() );
    unsigned32 *tend = ptr + bits.GetSize();
    unsigned32 *optr = (unsigned32*) other.bits.GetArray();

    // Default to no bits set
    bool has_bits = false;

    // And the bitstreams together
    while( ptr < end ) {
        if( *ptr++ &= *optr++ ) has_bits = true;
    }

    // Set the remaining bits to 0 as anding with 0 will result in 0
    while( ptr < tend ) {
        *ptr++ = 0;
    }

    // If we have no bits, nuke the array
    if( !has_bits ) {
        Clear();
    }

    return *this;
}

bool UTL_DynamicBitset::
operator ==( const UTL_DynamicBitset &other ) const {
    // Get the lengths
    unsigned32 len = bits.GetSize();
    unsigned32 olen = other.bits.GetSize();

    // Calculate the beginning/ending pointers
    unsigned32 *ptr = (unsigned32*) bits.GetArray();
    unsigned32 *optr = (unsigned32*) other.bits.GetArray();
    unsigned32 *end = ptr + min( len, olen );
    unsigned32 *tend1 = ptr + len;
    unsigned32 *tend2 = optr + olen;

    // Xor all the bits together, the remainder will stay the same
    while( ptr < end ) {
        if( *ptr++ != *optr++ ) return false;
    }

    // The remaining bits will stay the same, detect any set bits
    while( ptr < tend1 ) {
        if( *ptr++ != 0 ) return false;
    }

    // The remaining bits will stay the same, detect any set bits
    while( optr < tend2 ) {
        if( *optr++ != 0 ) return false;
    }

    return true;
}

bool UTL_DynamicBitset::
operator !=( const UTL_DynamicBitset &other ) const {
    return !( *this == other );
}

