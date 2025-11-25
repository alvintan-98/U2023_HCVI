#ifdef CLASS_DOC 
 
NAME
    WCM     - table of waveform control memory entries
 
BASE CLASS 
    none

SYNOPSIS 
    WCM_DATA 
            WCM_DATA (WORD index = 0, VOID *val = NULL, WORD n = 0, 
                                  BOOL shd = NO)
             ~WCM_DATA() 
            VOID        read_entry (STRM &strm, STS &sts) 
            VOID        write_entry (STRM &strm, STS &sts)
            VOID        write_acm_rec (PM_HEADER *pm_header, STRM &strm, STS &sts)
            VOID        read_data_a (STRM &strm, WORD size, STS &sts) 
            VOID        read_data_b (STRM &strm, STS &sts) 
            LCOUNT      object_file_entry (STRM &strm, WORD side, STS &sts)
            WORD        image_write(WORD &adr, WORD mux_offset, STRM &obj, WORD side, STS & sts )            VOID        dump (STRM &strm) 
            BOOL        mod() 
            VOID        clear_mod() 
            BOOL        set_shd() 
            BOOL        shd()

    WCM 
            WCM() : tbl (4096, 100, 100, SKIP_INDEX_0), hash (128)  
            WORD        use_fmt (VOID *value, WORD num, BOOL shd);
            VOID        unuse (WORD wcm_index, BOOL shd);
            WCM_DATA    *operator[] (WORD wcm_index) 
            WORD        max_index() 
            VOID        recr_wcm (STRM &strm, STS &sts);  
            VOID        dump (STRM &strm);
            BOOL        mod() 
            VOID        clear_mod() 
            INT         wca_entries() 
            INT         shd_entries() 
            VOID        modified_cnts (INT &new_wcm, INT &new_shd);
            VOID        incr_load_acm (PM_HEADER *pm_header, STRM &strm, STS &sts);
            VOID        incr_load_wcm (STRM &strm, STS &sts);
      
DESCRIPTION
    The WCM table is used to keep track of all the different combinations of 
    formats in the pattern.  Each vector in a pattern contains only a WCM index
    into the hardwares format (WCM) table.  The table contains the actual 
    format information for each pin in the pattern.  Each unique combination 
    of formats thus requires one WCM entry (WCM_DATA). 
 
    The formats are tracked with the actual WCM values as determined by the  
    define format statement and in the vector itself.  This allows multiple 
    format characters that define the same format (such as formats that differ 
    in data value only) to share the same WCM location.
 
    There is one WCM table for each pattern (cpm and dpm share the same 
    table).  Coallescing (if any) is not done in this class.

WCM_DATA METHODS 

    WCM_DATA (WORD index = 0, VOID *val = NULL, WORD n = 0, 
                          BOOL shd = NO)
 
        Creates a WCM entry with the specified values.

    ~WCM_DATA()  
 
        Deletes the value field (if present) 
 
    VOID read_entry (STRM &strm, STS &sts) 
 
        Reads the WCM_OBJ_ENTRY part of WCM_DATA 
 
    VOID write_entry (STRM &strm, STS &sts)
 
        Writes the WCM_OBJ_ENTRY part of WCM_DATA 

    VOID write_acm_rec (PM_HEADER *pm_header, STRM &strm, STS &sts)
 
        Writes the ACM record that corresponds to this WCM record. 
 
    VOID read_data_a (STRM &strm, WORD size, STS &sts) 
 
        Allocates the space for all of the data for this WCM and reads in the 
        A side of the information from the specified strm. 
 
    VOID read_data_b (STRM &strm, STS &sts) 
 
        Reads in the hardware information for the B side of the WCM.  
        read_data_a() must have been already called for this entry 
 
    LCOUNT object_file_entry (STRM &strm, WORD side, STS &sts)
 
        Writes out the WCM_OBJ_ENTRY information and the data for the 
        specified side. 
 
    WORD image_write(WORD &adr, WORD mux_offset, STRM &obj, WORD side, STS & sts )

        Writes out the address value 'adr' then the wcm data for the side 
        specified by 'side' to the stream 'obj'.  Side effect is that the 
        entry wca in the WCM_DATA class is set to the value of adr.

    WORD image_write_acm(WORD &adr, STRM &obj, STS & sts )

        Writes out the address then the ACM value for each formatter in order.
    VOID dump (STRM &strm) 
 
        dumps information about WCM_DATA to the specified strm 
 
    BOOL mod() 
 
        Returns YES if this entry has been created since the last time it was 
        written to the tester 
        
    VOID clear_mod() 
 
        Clears the modified flag (see mod()) for this wcm 
 
    BOOL set_shd() 
 
        Sets the shd flag according to the value of the shd use count.  This 
        should be done each time the entry is loaded into the tester.  This 
        allows the editor to keep track of whether or not this is currently 
        an shd entry (needed for incremental loading). Returns the result of
        the determination of SHD or not.  YES => SHD    NO => not SHD
 
    BOOL shd()
 
        Returns whether or not this entry was shd at the time of the last 
        tester load.

WCM METHODS  
    WCM() : tbl (4096, 100, 100, SKIP_INDEX_0), hash (128)  
 
        Creates a WCM table.  The table is initially empty. 
 
    WORD  use_fmt (VOID *value, WORD num, BOOL shd);

        use_fmt looks up the specified formats in the table.  It returns the 
        index that corresponds to the specified formats.  Because it increments 
        the related use counts, it should not be called more than once per 
        vector without releasing the wcm index (unuse()).   
 
        The format values should contain each format value in the order it appears in 
        the vector.  The value should consist of the A format word followed by the 
        B format word for each pin. 

    VOID unuse (WORD wcm_index, BOOL shd);

        unuse decrements the use count(s) for the specified wcm index.  If the 
        count falls to zero, the table entry will be freed up for future use. 

    WCM_DATA *operator[] (WORD wcm_index) 
 
        Returns the WCM entry that corresponds to the specified index. 
 
    WORD max_index() 

        Returns the maximum allocated index in the WCM table.
 
    VOID recr_wcm (STRM &strm, STS &sts);  
 
        Recreates the WCM table by reading it from the object file specified by  
        strm.  strm should be positioned at the beginning of the WCM table. 

    VOID dump (STRM &strm);
 
        dumps the WCM table to the specified strm 
 
    BOOL mod() 
 
        Returns YES if the WCM table has been modified since the last time it was 
        loaded. 

    VOID clear_mod() 
         
        Clears out the list of modifications to the WCM.  Should be called after the 
        table is loaded into the tester 
 
    INT wca_entries() 
 
        Returns the total number of WCA entries taken up by the pattern.  This counts 
        each shd entry as two, because they require two consecutive WCA addresses 
 
    INT shd_entries() 
 
        Returns the number of shd entries in the table 
 
    VOID modified_cnts (INT &new_wcm, INT &new_shd);
 
        Calculates the number of new wcm and new shd entries in the table.  These  
        are determined with respect to the last time the table was loaded.  new_wcm 
        is the number of new entries in the table (shd or not).  new_shd is the  
        number of new entries that are shd.  This includes entries that used to be 
        non-shd and have been converted to shd since the last load. 

    VOID incr_load_acm (PM_HEADER *pm_header, STRM &strm, STS &sts);
 
        Writes out the record used to incrementally load acm to the specified strm. 
 
    VOID incr_load_wcm (STRM &strm, STS &sts);
     
        Writs out the record used to incrementally load WCM to the specified strm.

SEE ALSO 
    
KEYWORDS 
 
NOTES 
    Incremental loading of WCM is difficult because of some of the unique qualities 
    of the WCM.  Most significant is that WCM entries can change without the vectors 
    that use them also changing.  This happens when an existing WCM entry is changed 
    from non-shd to shd.  In this case, a new WCA will have to be allocated because 
    the entry now requires two consecutive WCA addresses.  Unfortunately, there may 
    still be loaded vectors that reference the original wca.  It is thus not possible 
    to remove the original entry in the WCA.  The new one must be added without  
    removing the old one. 
 
    It is also difficult for the editor to determine exactly how many new WCA locations 
    are needed to complete the incremental load.  This is because the editor does not 
    have any mechanism to keep track of the old locations it is no longer using.  Thus, 
    as each WCM is loaded, the TC must determine if a new location is needed and  
    allocate the location at that time.  A new location is needed under two conditions. 
    First, when the new WCM is past the end of the existing table.  Second, when the 
    new WCM is shd and the current WCM is not.
 
REVISION HISTORY 

    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
    03-30-94    alski   Added ALIGN_WORD to structs.
    10-15-93    Ken     Restructured set_shd() method
    10-12-93    Ken     Changed image_write method 
    03-30-93    alb     added max_index to wcm_head.dump
    03-19-93    JHP     Changed write_acm_rec() to pass the pm_header rather
                        than the size and pins.  Added max_index to WCM_HEAD
    03-22-93    Ken     Added image_write method to WCM_DATA
    03-08-92    JHP     Added class documentation for WCM_DATA.  Added several 
                        WCM_DATA methods. Added the WCM methods: recr_wcm(), 
                        dump(), mod(), clear_mod(), wca_entries(), shd_entries(),
                        modified_cnts(), incr_load_acm() and incr_load_wcm()
    11-22-91    Ken     Added shd count to wcm_object_entry
    10-21-91    EYM     Changed object_file_entry(); now, it does not need num_chans as parameter
    09-03-91    EYM     Made it possible this file to be included
                        into C and C++ code.
                        Created WCM_OBJ_ENTRY structure and included it into WCM_DATA
                        Added WCM_DATA::object_file_entry()
 
    13-Aug-91   Ken     Added Void* and size args to hash methods
    28-Jan-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC  */

#ifndef WCMHXX 
#define WCMHXX



typedef struct 
    {
    WORD        wcm_index ALIGN_WORD;  /* index of this entry into WCM table          */
    WORD        wca ALIGN_WORD;        /* real address in hardware (filled in by tc)  */
    LWORD       use_cnt ALIGN_WORD;    /* number of all users                         */
    LWORD       shd_use_cnt ALIGN_WORD;/* number of shd users only                    */
    } WCM_OBJ_ENTRY;





typedef struct wcm_head
    {
    WORD        num ALIGN_WORD;              /* number of bytes in each entry's hardware value    */
    WORD        num_entries ALIGN_WORD;      /* number of entires in the WCM table                */
    WORD        num_shd_entries ALIGN_WORD;  /* number of shd type entires in the WCM table       */
    WORD        max_index ALIGN_WORD;        /* maximum wcm index in the table */
    } WCM_HEAD;



                 
#if defined (_LTX_CXX) && !defined (_TC_PMGR)
 
#include <util/ltx_trans_path.h>
#include "include/tbl.hxx"
#include "include/hash.hxx"
#include "include/list.hxx"
#include "include/dp_pattern.h"

// 
//  Classes that correspond to the structures (used by the TC) above
// 
class WCM_HEAD_CXX : public WCM_HEAD 
    { 
public:
    WCM_HEAD_CXX (WORD entry_size = 0, WORD entries = 0,
                              WORD shd_entries = 0, WORD max_index_val = 0)
                    {
                    num = entry_size;
                    num_entries = entries;
                    num_shd_entries = shd_entries;
                    max_index = max_index_val;
                    } 
    LCOUNT      num_obj_entries() // number of WCM_OBJ_ENTRY elems in object file
                    { return ((num_entries - num_shd_entries) * 2); }
    VOID        read (STRM &strm, STS &sts) 
                    { strm.read ((WCM_HEAD *)this, sizeof (WCM_HEAD), sts, YES); } 
    VOID        write (STRM &strm, STS &sts) 
                    { strm.write ((WCM_HEAD *)this, sizeof (WCM_HEAD), sts); } 
    VOID        dump (STRM &strm) 
                    {  
                    strm.printf ("WCM entry hdwr size (bytes)   = %d\n", num); 
                    strm.printf ("Number of entries in table    = %d\n", num_entries); 
                    strm.printf ("Number of shd entries in table= %d\n", num_shd_entries);
                    strm.printf ("Max index value               = %d\n", max_index);
                  }
    }; 
 
class WCM_OBJ_ENTRY_CXX : public WCM_OBJ_ENTRY 
    { 
public:
    WCM_OBJ_ENTRY_CXX (WORD indx = 0, WORD wca_val = 0, LWORD ucnt = 0, 
                                   LWORD shd_ucnt = 0) 
                    { 
                    wcm_index = indx; 
                    wca = wca_val; 
                    use_cnt = ucnt; 
                    shd_use_cnt = shd_ucnt; 
                    } 
    VOID        read (STRM &strm, STS &sts) 
                    { strm.read ((WCM_OBJ_ENTRY *)this, sizeof (WCM_OBJ_ENTRY), sts, YES); } 
    VOID        write (STRM &strm, STS &sts) 
                    { strm.write ((WCM_OBJ_ENTRY *)this, sizeof (WCM_OBJ_ENTRY), sts); } 
    VOID        dump (STRM &strm) 
                    { 
                    strm.printf ("WCM index             = %d\n", wcm_index); 
                    strm.printf ("WCA                   = %d\n", wca); 
                    strm.printf ("Use count             = %d\n", use_cnt); 
                    strm.printf ("shd_use_cnt           = %d\n", shd_use_cnt); 
                    } 
    };


#define WCM_A_SIDE  0
#define WCM_B_SIDE  1

const WORD  WD_NEW      = 0x0001;   // this entry has been created since WCM was last loaded
const WORD  WD_SHD      = 0x0002;   // this entry was shd the last time it was loaded 

class WCM_DATA : public WCM_OBJ_ENTRY
    { 
public:
    WORD        num;        // Number of elements in list * sizeof[WORD]
    WORD        *value;     // format values for this WCM in data_pins[] order
    WORD        flags;      // See Definitions Above
 
    WCM_DATA (WORD index = 0, VOID *val = NULL, WORD n = 0, BOOL shd = NO);
     ~WCM_DATA();
    VOID        read_entry (STRM &strm, STS &sts) 
                    { strm.read ((WCM_OBJ_ENTRY *)this, sizeof (WCM_OBJ_ENTRY), sts, YES); } 
    VOID        write_entry (STRM &strm, STS &sts) 
                    { strm.write ((WCM_OBJ_ENTRY *)this, sizeof (WCM_OBJ_ENTRY), sts); } 
    VOID        write_acm_rec (PM_HEADER *pm_header, STRM &strm, STS &sts);
    VOID        read_data_a (STRM &strm, WORD size, STS &sts); 
    VOID        read_data_b (STRM &strm, STS &sts); 
    LCOUNT      object_file_entry(STRM &obj, WORD side, STS &);
    WORD        image_write(WORD &adr, WORD mux_offset, STRM &obj, WORD side, STS &);
    VOID        dump (STRM &strm);
    BOOL        mod() 
                    { return (flags & WD_NEW); } 
    VOID        clear_mod() 
                    { flags &= ~WD_NEW; }                  
    BOOL        set_shd() 
                    {  
                    if (shd_use_cnt == 0)  
                        {
                        flags &= ~WD_SHD; 
                        }
                    else 
                        {
                        flags |= WD_SHD; 
                        }
                    return(shd_use_cnt > 0);
                    }
    BOOL        shd() 
                    { return (flags & WD_SHD); }
    }; 
 

class WCM_DATA_ENTRY : public LL_ENTRY 
    { 
public: 
    WCM_DATA    *wcm_data; 

    WCM_DATA_ENTRY() 
                    { wcm_data = (WCM_DATA *)NULL; }
  //compare functions from LL_ENTRY -- so entry can be found in hash table
    INT         compare (const char *) 
                    { crash (STS_ERROR, "Shouldn't be in WCM_DATA_ENTRY::compare (const char *)\n");  
                      return (-1); } 
    INT         compare (INT) 
                    { crash (STS_ERROR, "Shouldn't be in WCM_DATA_ENTRY::compare (INT)\n");  
                      return (-1); } 
    INT         compare (const LL_ENTRY *) 
                    { crash (STS_ERROR, "Shouldn't be in WCM_DATA_ENTRY::compare (LL_ENTRY *)\n");  
                      return (-1); }    
    INT         compare (VOID *vp, WORD n);
    };

DEFINE_TBL (WCM_DATA);
DEFINE_HASH (WCM_DATA_ENTRY, WCM_DATA_HASH);          
DEFINE_LIST (WCM_DATA *, WCM_DATA_LIST, NULL);

class WCM 
    { 
    WCM_DATA_TBL    tbl;                // table indexed by WCM index
    WCM_DATA_HASH   hash;               // hash table - lookup with a_fmt + b_fmt    
    BOOL            modified;           // modified since last load?
    INT             num_wca_entries;    // number of actual wca locations  
                                        // required by this pattern 
    INT             num_shd_entries;    // number of shd entries in the table
    WCM_DATA_LIST   new_list;           // list of new entries since the last time the 
                                        // WCM was loaded.  Includes brand new entries 
                                        // and entries that have changed from non-shd to 
                                        // shd (because those require more space)    

//    INT             num_new_wcm;        // number of new non-shd entries (since last load) 
//    INT             num_new_shd         // numer of new shd entries (since last load) 
                                        // includes entries that have changed from non-shd to shd

public: 
    WCM() : tbl (4096, 100, 100, SKIP_INDEX_0), hash (128)  
                    {  
                    modified = YES;  
                    num_wca_entries = 0;  
                    num_shd_entries = 0;  
                    }
    WORD        use_fmt (VOID *value, WORD num, BOOL shd);
    VOID        unuse (WORD wcm_index, BOOL shd);
    WCM_DATA    *operator[] (WORD wcm_index) 
                    { return (tbl[wcm_index]); } 
    WORD        max_index() 
                    { return (tbl.max_alloc()); } 
    VOID        recr_wcm (STRM &strm, STS &sts);  
    VOID        dump (STRM &strm);
    BOOL        mod() 
                    { return (modified); }
    VOID        clear_mod() 
                    { modified = NO; new_list.clear(); }
    INT         wca_entries() 
                    { return (num_wca_entries); } 
    INT         shd_entries() 
                    { return (num_shd_entries); }
    VOID        modified_cnts (INT &new_wcm, INT &new_shd);
    VOID        incr_load_acm (PM_HEADER *pm_header, STRM &strm, STS &sts);
    VOID        incr_load_wcm (STRM &strm, STS &sts);
//    INT         new_wcm() 
//                    { return (num_new_wcm); }
//    INT         new_shd() 
//                    { return (num_new_shd); }
    }; 

#endif /* _LTX_CXX */

#endif 
