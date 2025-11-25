#ifndef DPM_VECTHXX 
#define DPM_VECTHXX
 
#ifdef CLASS_DOC 
 
NAME
    DPM_VECT  - data pattern vector (dpm_vect.hxx)  
 
BASE CLASS 
    PAT_STMT

SYNOPSIS 
    DPM_VECT     ~DPM_VECT()
                DPM_UCODE   *dpm_ucode()    
                WORD        debug_ucode()   
                VOID        debug_uucode (WORD val) 
                WORD        label()         
                VOID        label (WORD index)     
                WORD        burst()         
                LWORD       *data_a()       
                LWORD       *data_b()       
                WORD        *data_p()
                WORD        *use_set (INT &len)      
                VOID        use_err (PAT_STMT *stmt, STS &sts)
                BOOL        used (USE_MASK mask) 
                VOID        resize_use (S_HEAP *old_heap, INT old_size,  
                                        S_HEAP *new_heap, INT new_size) 
                LCOUNT      object_file_data (INT offset,INT entry_size, STRM &obj, STS & sts);
                LCOUNT      object_file_mcode (STRM &obj, STS & sts);


DATA TYPES 
    DPM_UCODE       - the structure used to represent the data microcode.  It 
                      can, in general, be loaded directly into the hardware. 

DESCRIPTION
    THE DPM_VECT class is used for control pattern memory pattern vectors.  It 
    stores all of the information necessary to load the vector into the hardware.
    This includes the data for each pin (both A and B), the igen ucode, the  
    label index (if any), and the ucode for all present vms8s, vms20s, and spgs. 
 
    The size of the data necessary to store the vector varies with the contents 
    of the vector as defined in the pattern header.  The pattern header definition 
    is thus necessary to access the data.  Access routines are provided for 
    each of the pieces of data.  These routines return pointers into the data 
    area for the vector.
 
    The pattern header definition for the current pattern is stored in a global. 
    See the DPM_PAT_INFO class for more information on pattern wide data.

METHODS 
    ~DPM_VECT() 
 
        Deletes varying data area back to the patterns dpm varying data heap

    DPM_UCODE *dpm_ucode()    
 
        dpm_ucode() returns the address of the igen microcode in vector.  This 
        address can be used to fill in all of the igen data for the vector.

    WORD debug_ucode()  
 
        debug_ucode() returns the value (NOT the address) of the debug word 
        for this vector.  The debug word is set up to match the hardware. 
 
    VOID debug_ucode (WORD debug_val)

        debug_ucode() sets the debug word to the specified value.  It checks 
        for the default value and keeps track of how many vectors in the pattern 
        are not in the default state.  This allows us to inhibit loading of the 
        debug word except in patterns where some of the words are set. 

    WORD label_idx() 
 
        Returns the label index for this vector.  Returns 0 if the vector does 
        not have a label.  

    VOID label_idx (WORD index)     
 
        Sets the label for this vector to index.  If index is 0, this vector 
        will have no label.

    WORD burst() 
 
        Returns the burst count from the dpm microcode.  It returns the count of either
        an shd or a rpt instruction.

    LWORD *data_a()       
 
        data_a() returns the address of the A side of the channel data.  Each 
        pin uses one bit to represent its value. The pins are stored in the  
        order they are declared in the pattern header.  Constant pins and  
        tracking pins included here.  The channel data is stored in long words. 
        Thus, the size of this element is rounded up to the nearest LWORD. 
        (eg, 34 channels would require 2 long words of storage)

    LWORD *data_b()       
 
        data_b() returns the address of the B side of the channel data.  It has 
        the same format as does data_a(). 
 
    WORD *data_p()

        Returns the address of counted allocated memory for this instance

    WORD *use_set (INT &len)      
 
        use_set() returns the address of an array of words that is the set of  
        declarattions used by the vector.  It also returns the length of the array in 
        words.  These are in the format necessary for the KSET constructor. 
        The set is a bit encoding of the declarations. The entry for each  
        declaration contains the mask (if any) for that declaration. 
        If the mask is present in the use_set, the symbol is used by the vector, 
        otherwise it is not used by the vector. 
 
        Not all declarations utilize the use_set method to keep track of the  
        vectors that use the declaration.  Declarations that are seldomly used,  
        keep a list of declarations with each vector that uses the symbol.   
        Which method is used for each declaration can be determined from the 
        declaration.
 
        The set that is returned points into the variable data area of the 
        vector.  It is only valid as long as the vector exists. 

    VOID use_err (PAT_STMT *stmt, STS &sts) 
 
        returns the current use error.  This call can only be made if there 
        is currently a use error on the stmt.

    BOOL use_sym (MASK mask) 
 
        use_sym() returns YES if the symbol represented by mask is used by the 
        vector, NO otherwise.  This call assumes that mask is a valid entry 
        into the use set.  For efficiency reasons, no range checking is performed.
        
    VOID add_sym (MASK mask) 
 
        add_sym() adds the symbol represented by mask to the vectors use_set.

    VOID resize_use (INT dsize, S_HEAP *old_heap, INT old_size, S_HEAP *new_heap, INT new_size) 
 
        resize_use allocates a new varying data area for the vector with the 
        new size.  It is called when the size of the use set is increased.  The 
        contents of the current varying data area are copied into the new one and
        the new bytes in the use set are zeroed out 

    LCOUNT object_file_data (INT offset,INT entry_size, STRM &obj, STS & sts);
       
        Writes dpm vector data side A or B into stream 'obj'.

    LCOUNT object_file_mcode (STRM &obj, STS & sts);

        Writes dpm vector microcode into stream 'obj'.
        
NOTES 
    The struct DPM_UCODE is adapted from CONTROL_MICROCODE in patrn.h.  It has 
    an identical definition except that some fields were removed and the 
    expr flag was added.  We need to check to see if code outside of the editor 
    uses this definition and  what needs to be done to change it.

    The structures VMS8_UCODE and VMS20_ucode were adaped from the counterparts 
    in patrn.h.  These will also have to be checked for use outside of the 
    editor.

    We may want to split this file into separate files for the various 
    types of microcode (dpm, vms8, vms20, spg send and receive)  These files 
    may need to be made compatible with regular C so that they can be used 
    in the TC and possibly the driver.

REVISION HISTORY 

    02-03-00    wbm     added access function to data for debugging purposes
  12-May-94	bsa	Changed label() to label_idx() to quiet the gnu
			compiler.
    02-14-94    alski   Added some love from Cupid and removed some quote chars
                        that were causing problems on the Sun.
    07-22-93    Ken     Fixed bug in construction with no use_set.
    07-10-93    JHP     changed constructor to initialize debug_ucode_d and
                        label_d to zero
    06-08-93    JHP     Added inline constructor
    04-07-93    Ken     Removed E_REF_LIST * from Use_info 
    03-02-93    Ken     Added E_REF_LIST * to Use_info for vector::use method
    01-24-92    Ken     Added support for spg block labels
    12-16-91    Ken     Added burst method 
    12-16-91    JHP     changed f_strm to strm
    10-29-91    JHP     Added use_err()
    09-23-91    JHP     changed unuse() to accept a PAT_STMT * parameter
    09-03-91    EYM     Added object_file_data() and object_file_mcode() methods to DPM_VECTOR
    07-03-91    Ken     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#include <util/ltx_trans_path.h>
#include "include/pat_data.hxx" 
#include "include/pat_info.hxx" 
#include "include/dpm_ucode.hxx"
#include "include/kset.hxx"
#include "include/symbol.h"             // To get value of MAX_TC_NAME_LEN
#include "include/cpm_ucode_def.hxx" 


struct DPM_VECT_USE_INFO
    {
    TEXT        label[MAX_TC_NAME_LEN + 1];     // Name of symbol defined by igen ucode (if any)
    WORD        wcm_list[(MAX_PINS * 2) + 1];   // list of fmt values for wcm calculation
    WORD        byte_size;                      // Actual list size in bytes
    LAB_TYPE    type;                           // Type of label defined (if any)
    PSYM       *spg_sym;                        // Symbol of spg block if referenced
//KPB     E_REF_LIST     *expr;                       // Ptr to Expression struct
    };



// 
// complete dpm vector
//
class DPM_VECTOR : public PAT_DATA { 
    DPM_UCODE       dpm_ucode_d;            // control pattern microcode data
    WORD            debug_ucode_d;          // debug word of DPM ucode data
    WORD            label_d;                // label index (0 if no label declared) data
    WORD            *data;                  // pointer to varying data
public:
        DPM_VECTOR(INT data_sz);
        DPM_VECTOR (INT data_sz, WORD *use_set, INT use_set_len)
                        {
                        label_d = 0;
                        debug_ucode_d = 0;
                        LWORD bytes = data_sz * sizeof (WORD);
                        data = (WORD *) pc_info->dpm_vd_heap().malloc (bytes);
                        memset (data, 0, (INT) bytes);
                        if (use_set)
                            memcpy (data + pc_info->dpm_offset_use(), use_set + 1, use_set_len);
                        debug_ucode_d = label_d = 0;
                        }
         ~DPM_VECTOR();
    PAT_STYPE       stype() { return (DPM_VECTOR_STMT); };
    VOID            print (STRM &strm, STS &);      
    VOID            parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID            use (VOID *&use_info, STS &sts);
    VOID            unuse (PAT_STMT *);
//    BOOL          operator==(PAT_DATA &pdata);

    DPM_UCODE       *dpm_ucode()            // returns address of dpm ucode 
                        { return (&dpm_ucode_d); }

    WORD            debug_ucode()           // returns dpm debug ucode 
                        { return (debug_ucode_d); }

    VOID            debug_ucode (WORD val)  // sets debug ucode to val
                        { debug_ucode_d = val; }
                                            
    WORD            label_idx()                 // returns label index (0 is no label) 
                        { return (label_d); }

    VOID            label_idx (WORD index)      // sets label to index 
                        { label_d = index; }
                                            
    WORD            burst()                 // returns label index (0 is no label) 
                        {
                        if (dpm_ucode_d.burst || dpm_ucode_d.dpa_shd)
                            return (dpm_ucode_d.burst_count);
                        else   
                            return (0);
                        }

    WORD            *data_a()               // returns address of channel data (A side) 
                        { return (data + pc_info->dpm_data_a_offset()); }

    WORD            *data_b()               // returns address of channel data (B side) 
                        { return (data + pc_info->dpm_data_b_offset()); }

    WORD            *data_p()   // return address of allocated memory
                        { return (data); }

    WORD            *use_set (INT &len);    // returns address of use set 
 
    VOID            use_err (PAT_STMT *stmt, STS &sts); 

//    BOOL            use_sym (MASK mask);  // returns if mask is in use_set
                                            
//    VOID            add_sym (MASK mask);  // adds mask to symbols used
                                            

    VOID            resize_use (INT dsize, S_HEAP *old_heap, INT old_size,  
                                S_HEAP *new_heap, INT new_size);

    VOID            print_data_a (STRM &strm, STS &);      
    VOID            print_data_b (STRM &strm, STS &);      
    LCOUNT          object_file_data (INT offset,INT entry_size, STRM &obj, STS & sts);
    LCOUNT          object_file_mcode (STRM &obj, STS & sts);

    }; 
extern   VOID    get_dpm_data(DPM_VECTOR *v, DPM_VECT_USE_INFO *ui, STS &sts);
extern    VOID            get_dpm_ucode (DPM_VECTOR *vect, VOID *&use_info, STS &sts);
extern    PSYM_CONST     *pat_get_expr(STS &sts);

#endif

