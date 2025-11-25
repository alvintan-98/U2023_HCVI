#ifdef CLASS_DOC 
 
NAME
    INC_LOAD - manages information about modified statements in the 
		pattern to allow incremental loading 
 
BASE CLASS 
    none

SYNOPSIS 
    INC_LOAD    
            INC_LOAD()
        BOOL            recompile (PAT_STMT *s) 
        VOID            add_stmt (PAT_STMT *s) 
        VOID            del_stmt (PAT_STMT *s)
        VOID            mod_stmt (PAT_STYPE orig_type, PAT_STMT *s)
        VOID            inc_load_off () 
        BOOL            inc_load()
        BOOL            modified()

        BOOL            loaded()
        BOOL            loaded (INT igen)
        LCOUNT          cpm_addr (INT igen)
        LCOUNT          dpm_addr (INT igen)
        VOID            set_loaded(BOOL state)
        VOID            set_load_info (WORD igen_flags, LCOUNT *cpm_addr, 
					LCOUNT *dpm_addr)
        VOID            clear_mod()
        LCOUNT          cpm_mods()
        LCOUNT          dpm_mods()

DESCRIPTION
    INC_LOAD keeps track of the information required for incremental loading.   
    INC_LOAD is called when a statement is modified, deleted, added, or 
    recompiled.

    Changes are tracked by setting a flag in each vector that has been 
    modified.   When loading the pattern each vector is examined in turn.  
    Each modified vector is loaded.  INC_LOAD keeps track of the total number 
    of modified vectors so that they loader can choose intelligently between 
    normal loading and incremental loading.
 
    Other than adding or deleting vectors, there are few unsupported changes.   
    Changes to declarations are supported by tracking the statements that are  
    recompiled because of the change. Thus formats, constants etc can be 
    changed without requiring the entire pattern to be reloaded.  Since 
    changing the pattern header affects every vector, it requires a complete 
    load.

RELOADING WCM 
    Incremental loading of WCM is difficult because of some of the 
    unique qualities of the WCM.  Most significant is that WCM entries 
    can change without the vectors that use them also changing.  This 
    happens when an existing WCM entry is changed from non-shd to shd.  In 
    this case, a new WCA will have to be allocated because the entry now 
    requires two consecutive WCA addresses.  Unfortunately, there may still be 
    loaded vectors that reference the original wca.  It is thus not possible 
    to remove the original entry in the WCA.  The new one must be added 
    without removing the old one. 

    The editor keeps track of each WCM entry that has been created since the  
    last time the pattern was loaded.  During incremental load, only these  
    new entries are sent to the TC.  They are sent in the same format as are 
    WCM entries during normal loading 

    The TC must maintain a WCM table for each pattern.  This table is indexed 
    by the WCM index used by the editor to identify each WCM.  Each entry  
    contains the following values: 
 
        1) The 'real' WCM address where this entry is stored.

        2) An alternative WCM address.  This address is used when a non-shd 
           entry is changed to a shd entry during an incremental load.  Since 
           the original entry cannot be deleted, its address is kept in the 
           alternative location and the address for the shd entry is stored 
           in (1).            

        3) A flags field that tracks the following items: 
            a) Whether or not the current entry is shd 
            b) whether or not the alternative field is valid 
            c) whether or not the current entry used to be shd and was changed 
               to non-shd during an incremental load 

    The TC follows the following steps when reloading WCM. 
 
        Each WCM entry is read in and processed in turn: 
	            a)  If the entry is non-shd and replaces a non-shd entry
                    1)  Replace the current entry with the new one (re-use the 
                        same address)
                b)  If the entry is non-shd and replaces a shd entry 
                    1)  Use the first half of the shd entry for the new value 
                    2)  Set the flag to indicate that this used to be a shd
                c)  if the entry is non-shd and lies outside of the current 
                    table 
                    1)  Allocate a new non-shd entry and load it 
                d)  if the entry is shd and replaces a non-shd entry 
                    1)  Move the current wca address to the alternative 
                    2)  Allocate a shd entry and load it 
                    3)  Set the flags accordingly
                e)  if the entry is shd and replaces an shd entry 
                    1)  load the new entry in the current location 
                f)  if the entry is shd and lies outside the current table 
                    1)  Allocate a new location 
                    2)  load it 
 
        This process can be optimized in certain circumstances, such as when 
        a shd entry replaces a non-shd entry that used to be shd. 
 
    The driver must provide the following entries to support this process: 
 
        o   Allocate a shd entry (return its WCA) 
        o   Allocate a non-shd entry (return its WCA) 
        o   free shd entry (given its WCA)
        o   free non-shd entry (given its WCA) 
        o   Allocate a number of shd entries (return all WCAs) 
        o   Allocate a number of non-shd entries (return all WCAs) 
        o   load a list of shd entries (given WCA/value pairs)
        o   load a list of non-shd entries (given WCA/value pairs) 

RELOADING EXPRESSIONS 
    Since expressions are always associated with exactly one vector (identical 
    expressions are not shared between vectors), changes to expressions will 
    only affect vectors which will also be loaded in the incremental load (ie, 
    vectors that are not modified cannot be affected by changes in the  
    expression table)

    Currently, the entire expression table is reloaded if any expressions are 
    changed.  Thus the code for incrementally loading the expression table 
    is identical to that for normal loads of the expression table. 
 
    There are no driver requirements for the expression table.

RELOADING LABELS 
    The editor keeps track of any changes to the label table.  If any changes 
    are made, the entire table is reloaded.  The same code in the TC can be  
    used for both normal and incremental loads.

    There are no driver requirements for the label table

RELOADING DATA 
    The editor will send down any changed vectors in offset/data pairs.  CPM_A, 
    CPM_B, DPM_A, and DPM_B are sent down separately.  The TC must change the 
    offset into an absolute address and pass the address and the data along 
    to the driver. 
 
    The driver must provide the following entries to support this process: 
 
        o   Load a stream cpm/dpm data 
        o   load a stream of address/data pairs 
 
RELOADING UCODE 
    The editor will send down any changed vectors in offset/ucode pairs.  CPM 
    and DPM ucode is sent separately.  The TC must change the offset to an 
    absolute address.  It also must fill in the WCA and the label/expression 
    (if any).  The result is passed on to the driver. 
 
    The driver must provide the following entries to support this process: 
 
        o   Load a stream of cpm/dpm ucode 
        o   Load a stream of address/ucode pairs.


RELOADING BLOCKS
    Measure blocks, input blocks, output blocks and spg blocks each contain a  
    boolean that marks when they have been changed (essentially when they are  
    new).  This boolean is cleared when the block is loaded into the TC.  When  
    a pattern is incrementally loaded, each of its block use lists is scanned  
    to determine if any of the blocks are new.  If any are new, the entire list  
    is loaded (just as it is when the entire pattern is loaded).  A modified 
    flag is added to the loaded data so that the TC can determine whether or 
    not the input really needs to be reloaded. Currently (April 93) the 
    modified flag is not implemented.  All blocks are assummed to be new.  
 
    The TC keeps the following information for each type of block: 
 
        1) A list of all of the block numbers used by each pattern.  This 
	   allows the TC to know which blocks can be safely unloaded when 
	   a pattern is unloaded. 
 
        2) A global table indexed by block number that contains the real 
	   address of the block, the size of the block, and the use count 
	   (number of patterns that use the block).  If the size is 0, the 
	   block is not currently loaded.

    The TC follows the following steps when reloading blocks: 
 
        1)  It processes the list of blocks currently used by the pattern and 
            decrements their use count.  It does not delete (at this time) 
	    blocks whose use count falls to zero. 
 
        2)  The new list of blocks is read in.  Each block is processed in turn: 
            a)  If the block is currently loaded 
                    1)  if the block is not the same size
                            a)  Free the current block 
                            b)  allocate a new one 
                    2) load the new block.  This includes patching in any other 
                       block references.  Note that output blocks do not have
                       to be loaded
                    3)  increment the use count 
            b) else the block is not currently loaded 
                    1)  allocate space for a new block 
                    2)  load the new block, patching any external references 
                    3)  use_count = 1 
            c)  Build a new list of block numbers used by this pattern

        3)  Process the original list of used blocks and delete any that have 
            a use count of zero (they are no longer used by this pattern) 
 
        4)  replace the original list of used blocks with the new one. 
 
        Note that the same order of loading blocks must be maintained as in 
        a normal load (eg, output blocks, input blocks, measure blocks)

        Note also that it is not necessary (I believe as of 2/16/93) to worry 
        about patching references to blocks that are loaded.  This is because 
        in order to have compiled a change to an output block, all users of
	that output block (input blocks, microcode, etc) must have also been 
        recompiled.  The changed elements will also get reloaded and their 
        addresses will be patched correctly at that time.

        Note also that loading is really not that different from incremental
        load.  This is true because blocks are shared between patterns.  Loading
        a new pattern that shares blocks with a previous one must not move a 
        block used by the previous pattern (because the reference to that block
        would no longer be correct).  This is why we check the size of the new
        block and use the same allocated space if the size is the same.

    The vms drivers must provide the following functions 
 
        o   Allocate a input/output/measure block (given the size) 
		(return the addr)
        o   Free a input/output/measure block (given the addr) 
        o   load a stream of input/measure blocks.  The stream consists of  
            blocks, where each block consists of its address, size and contents 
        o   Load a stream of ucode.  The ucode consists of the starting 
	    address, the number of vectors, and the ucode for each vector 
	    (in order) 
        o   Load a stream of addr/ucode pairs.  Just like the previous entry 
            except each ucode consists of its address followed by the ucode 
            itself 

    Incremental load is implemented as a part of auto-load.  Thus, 
    incremental loading is only possible when auto-load is enabled.

METHODS 
    INC_LOAD()
 
        Initializes the incremental loading information.  Initially a 
	pattern is assumed to be unchanged since it was last loaded. 

    VOID recompile (PAT_STMT *s) 
 
        Should be called when the specified statement is recompiled.  If the 
	statement is a vector marks it as modified.  Incremental loading is 
	disabled if an unsupported statement is recompiled.

    VOID add_stmt (PAT_STMT *s) 
 
        Should be called when the specified statement is added to the 
	pattern.  Incremental loading is disabled if an unsupported statement 
	is added.  Currently vectors cannot be added (because it would 
	require the pattern to be moved around in memory) 
 
    VOID del_stmt (PAT_STMT *s)
 
        Should be called when the specified statement is deleted from the 
	pattern. Incremental loading is disabled if an unsupported statement 
	is deleted.  Currently vectors cannot be deleted (because it would 
	require the pattern to be moved around in memory) 

    VOID mod_stmt (PAT_STYPE orig_type, PAT_STMT *s)
 
        Should be called when the specified statement is modified.  
	Incremental loading is disabled if an unsupported statement is 
	modified or if the statement type is changed in an unsupported manner.

    VOID inc_load_off () 
 
        Disables incremental loading 
 
    BOOL inc_load()
 
        Returns YES if incremental loading is possible, NO otherwise 

    BOOL modified()
 
        Returns YES if the pattern has been modified, NO otherwise.

    VOID clear_mod()

        Clears the pattern modified bit.

    BOOL loaded()

        Returns YES if the pattern is currently loaded on any igen. 

    BOOL loaded (INT igen)

        Returns YES if the pattern is currently loaded on the specified igen

    LCOUNT cpm_addr (INT igen)

        Returns the load address in cpm on the specified igen.  Returns 
	garbage if the pattern is not loaded on the specified igen

    LCOUNT dpm_addr (INT igen)

        Returns the load address in dpm on the specified igen.  Returns 
	garbage if the pattern is not loaded on the specified igen

    VOID set_loaded (BOOL state)
    
        Sets the pat loaded BOOL to the state requested.

    VOID set_load_info (WORD igen_flags, LCOUNT *cpm_addr, LCOUNT *dpm_addr)

        Sets all of the load related information.  igen_flags should contain a
        flag for each igen that is loaded, cpm_addr and dpm_addr are arrays that
        contain the load address on each igen (indexed by igen number (0..1))
        Will call set_loaded() with the appropriate state.

    LCOUNT cpm_mods() / dpm_mods()
        Returns the number of vectors in the cpm/dpm area that were modified.


SEE ALSO 

KEYWORDS 

REVISION HISTORY 

  96-09-17      tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
  11-May-94	bsa	Fixed some indenting problems.
  02-10-94	alski	Un-inlined compare (VOID *, WORD) since it was giving
			the Apollo 6.9 compiler fits.
  06-24-93	JHP     Added methods and members to support tracking on which
 			igen the pattern is loaded and what its load 
			addresses are
  05-13-93	JHP	Updated loading explanation
  03-19-93	JHP	Added much more detailed explanation of 
			incremental loading
  12-11-92	Ken	Added clear_mod, loaded, set_loaded, 
			cpm_mods, & dpm_mods
  24-Feb-92	JHP	Created

Copyright 1990-1994, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef INC_LOAD_HXX 
#define INC_LOAD_HXX
 
#include <util/ltx_trans_path.h>
#include "include/ll.hxx" 
#include "include/pat_data.hxx"
#include "include/dp_pattern.h"

class PAT_STMT; 
class PAT_DATA;
class CPM_VECTOR; 
class DPM_VECTOR;
 
const INT MAX_INC_LOAD_STMTS    = 100;

class INC_LOAD_INFO : public LL_ENTRY
    {
    PAT_STMT    *stmt;          // modified statement 
    PAT_DATA    *pdata;         // original data of statement (before  
                                // modification)
public: 
    	INC_LOAD_INFO () 
		{ stmt = (PAT_STMT *)NULL; pdata = (PAT_DATA *)NULL; }
    	INC_LOAD_INFO (PAT_STMT *s);
    virtual 	~INC_LOAD_INFO() 
		{ delete (pdata); }        
    INC_LOAD_INFO *next() 
		{ return ((INC_LOAD_INFO *) LL_ENTRY::next()); } 
    INT	compare (const LL_ENTRY *entry); 
    INT compare (INT ) 
		{ return (-1); } 
    INT compare (const char *) 
		{ return (-1); } 
    INT compare (VOID *, WORD);
    };

 
// create a linked list
DEFINE_LL (INC_LOAD_INFO);
 
class INC_LOAD : public INC_LOAD_INFO_LL 
    { 
    BOOL	pat_loaded;     // YES if pattern is currently loaded
    BOOL	pat_mod;        // YES if pattern has been modified, 
				//  NO if it has not
    BOOL	inc_load_ok;    // YES if incremental loading is possible, 
				//  NO otherwise
    LCOUNT	cpm_mod_vects;  // number of modified cpm vectors 
    LCOUNT	dpm_mod_vects;  // number of modified dpm vectors

    LCOUNT 	cpm_ld_addr[MAX_IGENS];     // cpm load address for each igen 
    LCOUNT	dpm_ld_addr[MAX_IGENS];     // dpm load address for each igen
    WORD	igens;                      // flags that indicate on which igen
                                            // this pattern is loaded (bit 1 is 
                                            // igen 1, bit 2 igen 2 and so on)

    BOOL	recompile_ok (PAT_STYPE stype);
    BOOL	add_ok (PAT_STYPE stype);
    BOOL	del_ok (PAT_STYPE stype);

public:
    INC_LOAD() 
        { 
        pat_loaded = NO; 
        inc_load_ok = YES; 
        cpm_mod_vects = dpm_mod_vects = 0;
        igens = 0;
        }
    BOOL    recompile (PAT_STMT *s); 
    VOID    add_stmt (PAT_STMT *s); 
    VOID    del_stmt (PAT_STMT *s);
    VOID    mod_stmt (PAT_STYPE orig_type, PAT_STMT *s);
    VOID    inc_load_off (); 
    BOOL    inc_load()
                { return (inc_load_ok); }
    BOOL    modified()
                { return (pat_mod); }
    BOOL    loaded()
                { return (pat_loaded); }
    BOOL    loaded (INT igen)
                { return (igens & (1 << igen)); }
    LCOUNT  cpm_addr (INT igen)
                { return (cpm_ld_addr[igen]); }
    LCOUNT  dpm_addr (INT igen)
                { return (dpm_ld_addr[igen]); }
    VOID    set_loaded(BOOL state)
                { 
                pat_loaded = state;
                if (pat_loaded)
                    inc_load_ok = YES;      // Once it's loaded incr is ok again
                }
    VOID    set_load_info (WORD igen_flags, LCOUNT *cpm_addr, LCOUNT *dpm_addr)
                { 
                igens = igen_flags;
                memcpy (cpm_ld_addr, cpm_addr, sizeof (cpm_ld_addr));
                memcpy (dpm_ld_addr, dpm_addr, sizeof (dpm_ld_addr));
                set_loaded (igens);
                }
    VOID    clear_mod()
                { pat_mod = NO; }
    LCOUNT  cpm_mods()
                { return (cpm_mod_vects); }
    LCOUNT  dpm_mods()
                { return (dpm_mod_vects); }

    };
 
// 
// Class used to create a list of modified vectors 
// 

class VECT_INFO : public LL_ENTRY 
    { 
    LWORD       offset;         // offset of this vector in the pattern 
    PAT_DATA    *pdata;         // vector information 
public: 
    VECT_INFO (LWORD vect_offset, PAT_DATA *pat_data) 
                    { offset = vect_offset; pdata = pat_data; } 
    VECT_INFO   *next() 
                    { return ((VECT_INFO *) LL_ENTRY::next()); } 
    CPM_VECTOR  *cpm_vect() 
                    { return ((CPM_VECTOR *)pdata); } 
    DPM_VECTOR  *dpm_vect() 
                    { return ((DPM_VECTOR *)pdata); } 
    LWORD       vect_offset() 
                    { return (offset); }
    };
 
DEFINE_LL (VECT_INFO);

#endif
