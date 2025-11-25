#ifdef CLASS_DOC 
 
NAME
    CPM_UCODE  - control pattern microcode (cpm_ucode.hxx)  
 
BASE CLASS 

    struct CPM_UCODE_ENTRY   (See cpm_ucode_def.hxx)

SYNOPSIS 
    CPM_VECT     CPM_UCODE()
                VOID get_addr (COUNT offset, CPM_VECT_USE_INFO *ui, STS &sts);
                BOOL is_shd ();
                BOOL is_expr ();
                VOID get_modes (STS &sts);
                VOID get_flags (STS &sts);
                VOID get_ucode (CPM_VECT_USE_INFO *ui, STS &sts);
                VOID get_cond_name (BOOL scond, STS &sts);
                WORD get_igdat ();
                VOID print (STRM &strm, STS &sts);
                LCOUNT object_file_mcode (STRM &obj, STS & sts);
                VOID read (STRM &strm, STS &sts)
                VOID write (STRM &strm, STS &sts)

DATA TYPES 

    Nothing special

DESCRIPTION

    The CPM_UCODE class inherits the microcode structure from the CPM_UCODE_ENTRY
    structure defined in cpm_ucode_def.hxx.  See that file for details of the
    microcode structure.  This structure contains the compiled information from
    the 'code' field in a cpm vector.

METHODS 

    CPM_UCODE() 
 
        The constructor enforces the default value for the microcode.  That is it
        insures that the class is nulled, then sets the bits/fields which have 
        non-zero default values.

    VOID get_addr (COUNT offset, STS &sts)

        Get_addr calls get_lbl_expr to evaluate an expression in the address field 
        of a vector.  The argument offset is used for the cases where the stored 
        value is offset from the expression value.  For example, the load counter 
        instructions require that the actual code contain the expression value 
        minus one, so the offset value would be -1.                                                       

    VOID get_modes (STS &sts)

       Get the modes that the user wishes to set with this command it is a 
       parenthesized, comma seperated list.

    VOID get_flags (STS &sts)

       Get the flags that the user wishes to set with this command it is a 
       parenthesized, comma seperated list.

    VOID get_ucode (CPM_VECT_USE_INFO *ui, STS &sts)

       Get_ucode parses the CPM ucode section of a vector.  It fills in the microcode 
       bits, and stores addtional [non-vector] information in the use_info structure. 
       The name & type of defined labels goes in this area.

    VOID get_cond_name (BOOL scond, STS &sts)

       Parses the ucode looking for a cond name.  It gets a value for the condition 
       name, and looks up the actual codes in one of two tables selected by the 
       BOOL scond.

    VOID print (STRM &strm, STS &sts)

        Prints a hex representation of the microcode struct.  Eventually should 
        back compile the structure and print the code.

    BOOL is_shd ()

        Returns YES if the CPM microcode contains the SHD instruction, NO
        otherwise.

    BOOL is_expr ()

        Returns the state of the expr bit in the CPM_UCODE_ENTRY struct

    WORD get_igdat ()

        Returns the value of the igdat field in the CPM_UCODE_ENTRY struct

    LCOUNT object_file_mcode (STRM &obj, STS & sts)      

        Writes cpm vector microcode into stream file 'obj'.
        
    VOID read (STRM &strm, STS &sts)

        Reads a CPM_UCODE_ENTRY from the specified strm

    VOID write (STRM &strm, STS &sts)

        Writes a CPM_UCODE_ENTRY to the specified strm

NOTES 

    The struct CPM_UCODE_ENTRY is adapted from CONTROL_MICROCODE in patrn.h.  It has 
    an identical definition except that some fields were removed and the 
    expr flag was added.  We need to check to see if code outside of the editor 
    uses this definition and what needs to be done to change it.

REVISION HISTORY 

    96-03-14    Ken     Added some defines for offsets
    12-11-92    Ken     Added is_expr() and get_igdat()
    03-08-92    JHP     Added read() and write()
    02-11-92    Ken     Updated & corrected the documentation
    01-24-92    Ken     Added support for spg block labels
    12-16-91    JHP     Changed F_STRM to STRM
    09-06-91    EYM     Moved CPM_UCODE_ENTRY portion of CPM_UCODE
                        into cpm_ucode_def.hxx        
                        Added object_file_mcode() method.
    08-13-91    Ken     Added is_shd
    06-12-91    Ken     Created from cpm_vect.hxx

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef CPM_UCODEHXX 
#define CPM_UCODEHXX
 
#include <util/ltx_trans_path.h>
#include "include/cpm_ucode_def.hxx" 
#include "include/cpm_vector.hxx"

/*---------------------------------------------------------------------------------*/
/*     Put in a few defines for get addr offsets.  This allows me to use -2        */
/*     as a flag that a rpt is being compiled since only a rpt uses -2.  If        */
/*     this changes, this code won't work any more.                                */
/*---------------------------------------------------------------------------------*/
#define RPT_OFFSET -2
#define LC_OFFSET  -1
#define SM_OFFSET  -1


//
//  cpm ucode class
//
//      This structure follows the hardware with one exception. The igdat field 
//      can be either the actual data for the vector or an index into the 
//      expression table.  Expressions must be evaluated at runtime (because they
//      can contain references to labels).  To distinguish these uses of the 
//      igdat field from one another, an unused bit in the hardware definition 
//      is used as a flag.  The first bit in word 2 (expr) is this flag. 
//      The loading software utilizes the flag to determine when expressoin 
//      evaluation is necessary and sets the flag back to its default state 
//      before loading the vector. 
// 
//      We need to complete the documentation of this structure so that all 
//      bit fields are defined
//
class CPM_UCODE : public CPM_UCODE_ENTRY
    {
public:
    CPM_UCODE()
        {
        WORD   *w_ptr;

        w_ptr = (WORD *)this;

        *w_ptr++ = 0;              // Clear word 0
        *w_ptr++ = 0;              // Clear word 1
        *w_ptr++ = 0;              // Clear word 2
        *w_ptr++ = 0;              // Clear word 3
        *w_ptr++ = 0;              // Clear word 4
        smpg                 = 1;
        sdp                  = SDP_NOP;
        load_ctr1_active_low = 1;
        load_ctr2_active_low = 1;
        load_ctr3_active_low = 1;
        load_ctr4_active_low = 1;
        decr_ctr1_active_low = 1;
        igins_seq            = SEQ_SPEC_CONTINUE;
        shift                = SHIFT_NOP;
        }

    VOID get_addr (COUNT offset, struct CPM_VECT_USE_INFO *ui, STS &sts);
    VOID get_modes (STS &sts);
    VOID get_flags (STS &sts);
    VOID get_ucode (CPM_VECT_USE_INFO *ui, STS &sts);
    VOID get_cond_name (BOOL scond, STS &sts);
    WORD get_igdat ()
        {return (igdat);}
    VOID print (STRM &strm, STS &sts);
    BOOL is_shd ()
        { return (sdp == SDP_SHD);}
    BOOL is_expr ()
        { return (expr);}
    LCOUNT object_file_mcode (STRM &obj, STS & sts);
    VOID read (STRM &strm, STS &sts)
        { strm.read ((CPM_UCODE_ENTRY *)this, sizeof (CPM_UCODE_ENTRY), sts, YES); }
    VOID write (STRM &strm, STS &sts)
        { strm.write ((CPM_UCODE_ENTRY *) this, sizeof (CPM_UCODE_ENTRY), sts); }
    };

#endif

