/* 
 *  tc_tmethod.h -- Structure declarations for tc_tmethod.c
 *
 *  Revision History:
 *     00-02-29  bobg  Created. 
 */

#ifndef TC_TMETHOD_H
#define TC_TMETHOD_H

#include "include/ltx_std.h"

/* Data structures needed to handle classes.
 *
 * Structure of clstab, which handles class flags and master instances:
 *
 *    An array of CLSTAB_ENTRYs whose:
 *
 *       "master" field gives location of CLSTAB_ENTRY's class master.
 *       Field is either: (1) An offset when load_tp() loads clstab;
 *                        (2) A ptr after load_tp() converts offset to ptr.
 *                            This ptr is used by the TC when constructing a
 *                            class or destructing all instances of a class.
 *
 *       "size" field gives the size of the class master.
 *       "flags" field tells whether class has DINIT data or a new master.
 *
 *       Entry 0 does not contain information for a class, instead it contains
 *       information about the "original_masters" block (see "Layout of class 
 *       masters" below).
 *
 *          "master" field points to original_masters block, which is set 
 *          in either:
 *             (1) In load_tp() at program load;
 *             (2) In tc_add_tmethod_module() when a new test method is added
 *                 to the program.
 *
 *          "size" field gives the size of original_masters block.
 *          "flags" field is not used for entry 0.
 *
 *
 * Class masters:
 *    These contain the information needed to construct an instance of a class.
 *    They contain header information and initialization information (if any 
 *    class data has an initial value).  If no class data needs to be
 *    initialized, then it will be initialized to 0.  
 *
 *    Class masters have the same header as class instances -- see comments
 *    in definition of "struct class_hdr" below.
 *
 * Layout of class masters:
 *    In load_tp(), when a program is loaded, a single block called 
 *    "original_masters" is allocated for all class masters.
 *    This is done so that at production time, tcalloc() is called just twice 
 *    no matter how many classes a program has.  The first call allocates
 *    space for clstab, the second allocates space for original_masters.
 *
 *    Incremental compiling can cause the creation of a master instance whose 
 *    space lies outside the original_masters block.  This happens in 
 *    make_new_master(), which is called from either:
 *      (1) tc_add_tmethod_module(), which adds a new test method module, or
 *      (2) tc_tmethod_change(), which changes a test method module's master 
 *          entry.
 *
 * Structure of instance table, which handles instance indexes and addresses:
 *
 *    The instance table consists of two parts:
 *       (1) The "instance_table", declared in load_tp.c, contains the header 
 *           information needed to handle the table of instance headers.  Its 
 *           "ptr" field points to the table of instance headers.
 *       (2) The instance headers have two fields:  "class_num" which is the
 *           class number or mod_id of the instance, and "instance" which 
 *           points to the instance.  The class_num entry is used to support 
 *           the EXV_TMETHOD_DESTRUCT_ALL message, which requests that every 
 *           instance of a particular class be destructed.
 *
 *    The instance index is the index of an instance header in the table.  
 *    Outside the internal instance table code, the caller only deals with an 
 *    instance's index.  When an EVX_TMETHOD_CONSTRUCT message is sent, a new
 *    instance is built and the reply contains the new instance's index.  This
 *    index is used whenever an MTP_PROC_CALL message is sent to execute a
 *    test method on behalf of this instance.  Then mtp_proc_call() uses this
 *    index to lookup the instance header that contains the instance's address.
 *
 *    By using an index, the user has a single index that is always valid, 
 *    even though the instance's address may change through a call to the 
 *    internal function tc_tmethod_enlarge().
 */

#define INSTANCE_TBL_INCREMENT  128        /* Size increment for instance_tbl */

typedef struct clstab_entry  CLSTAB_ENTRY;
typedef struct class_hdr     CLASS_HDR;
typedef struct instance_hdr  INSTANCE_HDR;
typedef struct instance_tbl  INSTANCE_TBL;


struct clstab_entry
    { 
    union 
        {
        LWORD     offset;                  /* Master's offset (set in led)    */
        CLASS_HDR *ptr;                    /* Ptr to master (set in TC)       */
        } master;                         
    LWORD size ALIGN_WORD;                 /* Size of master entry            */
    LWORD flags ALIGN_WORD;                /* Class header flags (see below)  */
    };

struct instance_tbl
    { 
    INSTANCE_HDR *ptr ALIGN_WORD;          /* Ptr to instance header table    */
    LWORD n_entries ALIGN_WORD;            /* Max number entries in table     */
    LWORD next_index ALIGN_WORD;           /* Next free index in table        */
    };

struct instance_hdr
    { 
    LWORD class_num ALIGN_WORD;            /* Class number (mod_id)           */
    CLASS_HDR *instance ALIGN_WORD;        /* Points to instance              */
    };

struct class_hdr
    { 
    LWORD entry_size ALIGN_WORD;           /* Total size of entry             */
    LWORD header_class_data_size ALIGN_WORD; /* Size of header and class data */
    LWORD all_but_args_size ALIGN_WORD;    /* Size of header, class data, patch info */
    LWORD ref_arg_offset ALIGN_WORD;       /* Offset of reference arg data    */
    };

/* Class header flags */
#define CLASS_HAS_DINIT   0x00000001       /* Has a DINIT record              */
#define CLASS_NEW_MASTER  0x00000002       /* Class using a new master rather */
                                           /* than the original one.          */
#endif 
