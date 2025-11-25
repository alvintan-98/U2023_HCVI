#ifdef CLASS_DOC 
 
NAME
    DPM_UCODE  - data pattern microcode (dpm_ucode.hxx)  
 
BASE CLASS 
    struct DPM_UCODE_ENTRY  (see dpm_ucode_def.hxx)

SYNOPSIS 
    DPM_VECT     DPM_UCODE()
                VOID get_dp_addr (COUNT offset, STS &sts);
                VOID get_modes (STS &sts);
                VOID get_flags (STS &sts);
                VOID get_ucode (VOID *use_info, STS &sts);
                VOID get_cond_name (BOOL scond, STS &sts);
                VOID print (STRM &strm, STS &sts);
                LCOUNT object_file_mcode (STRM &obj, STS & sts);
                VOID read (STRM &strm, STS &sts) 
                VOID write (STRM &strm, STS &sts)

DATA TYPES 

    Nothing special

DESCRIPTION

    The DPM_UCODE class inherits the microcode structure from the DPM_UCODE_ENTRY
    structure defined in dpm_ucode_def.hxx.  See that file for details of the
    microcode structure.  This structure contains the compiled information from
    the 'code' field in a dpm vector.

METHODS 
    DPM_UCODE() 
 
        The constructor enforces the default value for the microcode.  That is it
        insures that the class is nulled, then sets the bits/fields which have 
        non-zero default values.

    VOID get_dp_addr (COUNT offset, STS &sts)

        Get_dp_addr calls get_lbl_expr to evaluate an expression in the address field 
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

    VOID get_ucode (VOID *use_info, STS &sts)

       Get_ucode parses the DPM ucode section of a vector.  It fills in the microcode 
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

        Returns YES if the dpm vector contains an SHD instruction, NO otherwise.

    LCOUNT object_file_mcode (STRM &obj, STS & sts)

        Writes dpm vector microcode into stream file 'obj'.

    VOID read (STRM &strm, STS &sts)  
 
        Reads a DPM_UCODE_ENTRY from the specified strm 
 
    VOID write (STRM &strm, STS &sts) 
 
        Writes a DPM_UCODE_ENTRY to the specified strm 
        
NOTES 

    The struct DPM_UCODE is adapted from DATA_MICROCODE in patrn.h.  It has 
    an identical definition except that some fields were removed and the 
    expr flag was added.  We need to check to see if code outside of the editor 
    uses this definition and  what needs to be done to change it.

REVISION HISTORY 

    96-04-16    Ken     SPR 8658 - Removed ui from get_dp_addr arguments
    01-26-96    dano    Changed parameter in get_ucode from VOID *& to VOID *
    04-07-93    Ken     Changed the initialization in the constructor since expr_offset 
                          is gone
    03-09-92    JHP     Added read() and write()
    02-11-92    Ken     Updated & corrected the documentation
    01-24-92    Ken     Added support for spg block labels
    12-16-91    JHP     Changed F_STRM to STRM
    09-06-91    EYM     Moved DPM_UCODE_ENTRY portion of DPM_UCODE
                        into dpm_ucode_def.hxx
                        Added object_file_mcode() method
    07-03-91    Ken     Created 

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef DPM_UCODEHXX 
#define DPM_UCODEHXX

#include <util/ltx_trans_path.h>
#include "include/dpm_ucode_def.hxx"  

//
//  dpm ucode class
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
class DPM_UCODE : public DPM_UCODE_ENTRY
    {
public:
    DPM_UCODE()
        {
        label_ref = 0;
        reg_file = 0;
        timeset = 0;
        dpa_shd = 0;
        burst = 0;
        burst_count = 0;
        wca = 0; 
        }

    VOID get_dp_addr (COUNT offset, STS &sts);
    VOID get_modes (STS &sts);
    VOID get_flags (STS &sts);
    VOID get_ucode (VOID *use_info, STS &sts);
    VOID get_cond_name (BOOL scond, STS &sts);
    VOID print (STRM &strm, STS &sts);
    BOOL is_shd ()
        { return (dpa_shd);}
    LCOUNT object_file_mcode (STRM &obj, STS & sts);
    VOID read (STRM &strm, STS &sts) 
        { strm.read ((DPM_UCODE_ENTRY *)this, sizeof (DPM_UCODE_ENTRY), sts, YES); } 
    VOID write (STRM &strm, STS &sts) 
        { strm.write ((DPM_UCODE_ENTRY *) this, sizeof (DPM_UCODE_ENTRY), sts); } 
    };

#endif
