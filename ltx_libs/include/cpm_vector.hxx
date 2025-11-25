#ifdef CLASS_DOC 
 
NAME
    CPM_VECT  - control pattern vector (cpm_vect.hxx)  
 
BASE CLASS 
    PAT_STMT

SYNOPSIS 
    CPM_VECT     ~CPM_VECT()
		CPM_UCODE   *cpm_ucode()    
		WORD	debug_ucode()   
		VOID	debug_uucode (WORD val) 
		WORD	label_idx()	 
		VOID	label_idx (WORD index)     
		WORD	*data_p()
		WORD	*data_a()       
		WORD	*data_b()       
		WORD	*use_set (INT &len)      
		BOOL	used (USE_MASK mask) 
		VOID	use_err (PAT_STMT *stmt, STS &sts)
		VMS20_UCODE *vms20_ucode (INT vms20_no)     
		VMS8_UCODE  *vms8_ucode (INT vms_no) 
		SPGR_UCODE  *spgr_ucode (INT spgr_no) 
		SPGS_UCODE  *spgs_ucode (INT spgs_no) 
		VOID	resize_use (S_HEAP *old_heap, INT old_size,  
					S_HEAP *new_heap, INT new_size) 
		LCOUNT      object_file_mcode (STRM &obj, STS & sts)
		LCOUNT      object_file_dsp_mcode(INT offset, INT entry_size, 
						F_STRM &obj, STS & sts) 
		VOID	recr_dsp_mcode(OBJ_STMTS_DATA &stmts_data, STS &sts)
		VOID	recr_mcode(UCODE_TYP type, 
					OBJ_STMTS_DATA &stmts_data, STS &sts)

DATA TYPES 
    CPM_UCODE       - the structure used to represent the igen microcode.  It 
		      can, in general, be loaded directly into the hardware. 
    VMS8_UCODE      - the microcode structure for the VMS8 
    VMS20_UCODE     - the microcode structure for the VMS20 
    SPGS_UCODE      - the microcode structure for the serial patten generator  
		      (send) 
    SPGR_UCODE      - the microcode structure for the serial patten generator  
		      (receive)

DESCRIPTION
    THE CPM_VECT class is used for control pattern memory pattern vectors.  It 
    stores all of the information necessary to load the vector into the 
    hardware.  This includes the data for each pin (both A and B), 
    the igen ucode, the  label index (if any), and the ucode for all present 
    vms8s, vms20s, and spgs. 
 
    The size of the data necessary to store the vector varies with the contents 
    of the vector as defined in the pattern header.  The pattern header 
    definition is thus necessary to access the data.  Access routines are 
    provided for each of the pieces of data.  These routines return pointers 
    into the data area for the vector.
 
    The pattern header definition for the current pattern is stored in a 
    global. 

    See the CPM_PAT_INFO class for more information on pattern wide data.

METHODS 
    ~CPM_VECT() 
 
	Deletes varying data area back to the patterns cpm varying data heap

    CPM_UCODE *cpm_ucode()    
 
	cpm_ucode() returns the address of the igen microcode in vector.  This 
	address can be used to fill in all of the igen data for the vector.

    WORD debug_ucode()  
 
	debug_ucode() returns the value (NOT the address) of the debug word 
	for this vector.  The debug word is set up to match the hardware. 
 
    VOID debug_ucode (WORD debug_val)

	debug_ucode() sets the debug word to the specified value.  It checks 
	for the default value and keeps track of how many vectors in the 
	pattern are not in the default state.  This allows us to inhibit 
	loading of the debug word except in patterns where some of the words 
	are set. 

    WORD label_idx() 
 
	Returns the label index for this vector.  Returns 0 if the vector does 
	not have a label.  

    VOID label_idx (WORD index)     
 
	Sets the label for this vector to index.  If index is 0, this vector 
	will have no label.

    WORD *data_p()

	Returns a pointer to the raw data area used by the vector to store its
	internals.  Should only be used in speed critical areas where other 
	methods are not applicable (currently only used when recreating 
	vectors from pattern object files)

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
 
    WORD *use_set (INT &len)      
 
	use_set() returns the address of an array of words that is the set of  
	declarattions used by the vector.  It also returns the length of the 
	array in words.  These are in the format necessary for the KSET 
	constructor. The set is a bit encoding of the declarations. The entry 
	for each  declaration contains the mask (if any) for that declaration. 
	If the mask is present in the use_set, the symbol is used by the 
	vector, otherwise it is not used by the vector. 
 
	Not all declarations utilize the use_set method to keep track of the  
	vectors that use the declaration.  Declarations that are seldomly used,  
	keep a list of declarations with each vector that uses the symbol.   
	Which method is used for each declaration can be determined from the 
	declaration.
 
	The set that is returned points into the variable data area of the 
	vector.  It is only valid as long as the vector exists. 

    VOID use_err (PAT_STMT *stmt, STS &sts)

	returns the use error of this statement.  Can only be called if a use
	error is known to exist for this statement.

    BOOL use_sym (MASK mask) 
 
	use_sym() returns YES if the symbol represented by mask is used by the 
	vector, NO otherwise.  This call assumes that mask is a valid entry 
	into the use set.  For efficiency reasons, no range checking is 
	performed.
	
    VOID add_sym (MASK mask) 
 
	add_sym() adds the symbol represented by mask to the vectors use_set.

    VMS20_UCODE *vms20_ucode (INT vms20)     
 
	vms20_ucode() returns the address of the microcode for the specified 
	vms20.  

    VMS8_UCODE *vms8_ucode (INT vms_no) 
 
	vms8_ucode() returns the address of the microcode for the specified  
	vms8.

    SPGR_UCODE *spgr_ucode (INT spgr_no) 
 
	spgr_ucode() returns the address of the microcode for the specified 
	receive serial pattern generator.

    SPGS_UCODE *spgs_ucode (INT spgs_no) 
 
	spgs_ucode() returns the address of the microcode for the specified 
	send serial pattern generator

    VOID resize_use (INT dsize, S_HEAP *old_heap, INT old_size, 
			S_HEAP *new_heap, INT new_size) 
 
	resize_use allocates a new varying data area for the vector with the 
	new size.  It is called when the size of the use set is increased.  
	The contents of the current varying data area are copied into the new 
	one and the new bytes in the use set are zeroed out 

    LCOUNT object_file_mcode (STRM &obj, STS & sts);

	Writes cpm vector microcode into stream 'obj'. 

    LCOUNT object_file_data(INT offset, INT entry_size, STRM &obj, STS & sts);

	Writes various cpm vectors data into stream obj.

    VOID	recr_dsp_mcode(OBJ_STMTS_DATA &stmts_data, STS &sts)

	Recreates the CPM vectors DSP microcodes read from an object file.

    VOID   recr_mcode(UCODE_TYP type, OBJ_STMTS_DATA &stmts_data, STS &sts)

	Recreates the CPM vectors DSP microcode read from an object file.	

NOTES 
    The struct CPM_UCODE is adapted from CONTROL_MICROCODE in patrn.h.  It has 
    an identical definition except that some fields were removed and the 
    expr flag was added.  We need to check to see if code outside of the editor 
    uses this definition and  what needs to be done to change it.

    The structures VMS8_UCODE and VMS20_ucode were adaped from the counterparts 
    in patrn.h.  These will also have to be checked for use outside of the 
    editor.

    We may want to split this file into separate files for the various 
    types of microcode (cpm, vms8, vms20, spg send and receive)  These files 
    may need to be made compatible with regular C so that they can be used 
    in the TC and possibly the driver.

REVISION HISTORY 

  11-May-94	bsa	Fixed some indenting problems and renamed the
			class variable "label" to "cpm_vect_label" so
			the gnu compiler would not be upset.  Changed
			label() to label_idx() to quiet the gnu compiler.
    02-11-94    alski   Removed quote chars that cause a problem on the Sun.
    07-22-93    Ken     Fixed bug in construction with no use_set.
    07-20-93    Ken     Added ssd capability
    07-10-93    JHP     changed constructor to initialize debug_ucode_d and
			label_d to 0
    06-08-93    JHP     Added data_p() method.  Changed the constructor to be
			inline to optimize reading from object files.
    03-02-93    Ken     Added R_REF_LIST * to Use_info for vector::use method
    03-02-92    Ken     Added del_chrs method
    01-24-92    Ken     Added support for "define spgr/s block" statements
    12-16-91    JHP     changed f_strm to strm
    10-29-91    JHP     Added use_err()
    09-23-91    JHP     add PAT_STMT * parameter to unuse()
    09-03-91    EYM     Added object_file_...()  methods to CPM_VECTOR
    08-15-91    Ken     Added size of wcm list to CPM_VECT_USE_INFO struct
    06-12-91    Ken     Removed CPM_UCODE into cpm_ucode.hxx
    06-11-91    Ken     Changed CPM_UCODE into a class with constructor
    04-Jun-91   JHP     changed use_set() to alos return the length of the set 
			Added resize_use() and a destructor
    23-May-91   Ken     Removed VMS20, VMS8 & SPG from file into their own
			    distinct hxx.  VMS20.HXX, VMS8.HXX & SPG.HXX
    14-May-91   JHP     Added destructor
    30-Apr-91   Ken     Conditionally define PI,
			Add label type to use_info struct
    26-Apr-91   JHP     Changed definition of CPM_VECT::print to accept  
			STRM and STS arguments 
    02-Jan-91   JHP     Created

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */

#ifndef CPM_VECTHXX 
#define CPM_VECTHXX
 
#include <util/ltx_trans_path.h>
#include "include/pat_data.hxx" 
#include "include/pat_info.hxx" 
#include "include/cpm_ucode.hxx"
#include "include/vms20.hxx"
#include "include/vms8.hxx"
#include "include/spg.hxx"
#include "include/kset.hxx"
#include "include/symbol.h"	     // To get value of MAX_TC_NAME_LEN

			     
typedef struct obj_stmts_data OBJ_STMTS_DATA;

struct CPM_VECT_USE_INFO
    {
    TEXT	cpm_vect_label[MAX_TC_NAME_LEN+1];	// Name of symbol defined by 
						//	igen ucode (if any)
    WORD	wcm_list[(MAX_PINS * 2) + 1];	// list of fmt values for 
						//	wcm calculation
    WORD	byte_size;			// Actual list size in bytes
    LAB_TYPE	type;				// Type of label defined 
						//	(if any)
    PSYM	*spg_sym;			// Symbol of spg block if 
						//	referenced
    E_REF_LIST	*expr;				// Ptr to Expression struct
    };

// 
// complete cpm vector
//

class CPM_VECTOR : public PAT_DATA 
    { 
    CPM_UCODE	cpm_ucode_d;	// control pattern microcode data
    WORD	debug_ucode_d;	// debug word of CPM ucode data
    WORD	label_d;	// label index (0 if no label declared) data
    WORD	*data;		// pointer to varying data

public:
        CPM_VECTOR(INT data_sz)
			{
			if (data_sz)
			    {
			    LWORD bytes = data_sz * sizeof (WORD);
			    data = (WORD *) 
					pc_info->cpm_vd_heap().malloc (bytes);
			    memset (data, 0, (INT) bytes);
			    }
			else
			    data = NULL;
			debug_ucode_d = label_d = 0;
			}
        CPM_VECTOR (INT data_sz, WORD *use_set, INT use_set_len)
			{
			LWORD bytes = data_sz * sizeof (WORD);
			data = (WORD *) pc_info->cpm_vd_heap().malloc (bytes);
			memset (data, 0, (INT) bytes);
			if (use_set)
			    memcpy (data + pc_info->cpm_offset_use(), 
					use_set + 1, use_set_len);
			debug_ucode_d = label_d = 0;
			}
         ~CPM_VECTOR();
    PAT_STYPE       stype() { return (CPM_VECTOR_STMT); };
    VOID	    print (STRM &strm, STS &);      
    VOID	    parse (PAT_STYPE clev, VOID *&use_info, STS &sts);
    VOID	    use (VOID *&use_info, STS &sts);
    VOID	    unuse (PAT_STMT *);

    CPM_UCODE       *cpm_ucode()	    // returns address of cpm ucode 
			{ return (&cpm_ucode_d); }

    WORD	    debug_ucode()	   // returns cpm debug ucode 
			{ return (debug_ucode_d); }

    VOID	    debug_ucode (WORD val)  // sets debug ucode to val
			{ debug_ucode_d = val; }
					    
    WORD	    label_idx()		 // returns label index (0 is no label) 
			{ return (label_d); }

    VOID	    label_idx (WORD index)      // sets label to index 
			{ label_d = index; }
					    
    WORD	    *data_p()
			{ return (data); }

    WORD	    *data_a()	     // returns address of channel data (A side)
			{ return (data + pc_info->cpm_data_a_offset()); }

    WORD	    *data_b()	     // returns address of channel data (B side)
			{ return (data + pc_info->cpm_data_b_offset()); }

    WORD	    *ssd_drv()	       // returns address of SSD drv data 
			{ return (data + pc_info->ssd_drv_offset()); }

    WORD	    *ssd_cmp()	       // returns address of SSD cmp data 
			{ return (data + pc_info->ssd_cmp_offset()); }

    WORD	    *ssd_rec()	       // returns address of SSD rec data 
			{ return (data + pc_info->ssd_rec_offset()); }

    WORD	    *use_set (INT &len);    // returns address of use set 

    VOID	    use_err (PAT_STMT *stmt, STS &sts);

    // returns address of specified vms20 ucode 
    VMS20_UCODE     *vms20_ucode (INT vms20_no)     
			{ return ((VMS20_UCODE *)(data + 
					pc_info->vms20_offset(vms20_no))); }
					    
    // returns address of specified vms8 ucode     
    VMS8_UCODE      *vms8_ucode (INT vms8_no)
			{ return ((VMS8_UCODE *)(data + 
					pc_info->vms8_offset(vms8_no))); }
					    
    // returns address of specified spgr ucode     
    SPGR_UCODE      *spgr_ucode (INT spgr_no)
			{ return ((SPGR_UCODE *)(data + 
				pc_info->spgr_offset(spgr_no))); }
					    
    // returns address of specified spgs ucode
    SPGS_UCODE      *spgs_ucode (INT spgs_no)
			{return ((SPGS_UCODE *)(data + 
				pc_info->spgs_offset(spgs_no))); }
					    
    VOID	    resize_use (INT dsize, S_HEAP *old_heap, INT old_size,  
				S_HEAP *new_heap, INT new_size);

    VOID	    print_data_a (STRM &strm, STS &);      
    VOID	    print_data_b (STRM &strm, STS &);      
    VOID	    print_data_ssd (STRM &strm, INT index, STS &);      
    LCOUNT	    object_file_data (INT offset, INT entry_size, 
					STRM &obj, STS & sts);
    LCOUNT	    object_file_mcode (STRM &obj, STS & sts);
    VOID	    recr_dsp_mcode(OBJ_STMTS_DATA &stmts_data, STS &sts);
    VOID	    recr_mcode(UCODE_TYP type, OBJ_STMTS_DATA &stmts_data, 
					STS &sts);
    VOID	    del_chrs ( TEXT *txt, WORD skip, WORD del);
    VOID	    parse_ssd_vector (UCODE_DATA_LL *cd_ll, 
				CPM_VECT_USE_INFO *v_use_info, STS &sts);
    VOID	    parse_std_vector (UCODE_DATA_LL *cd_ll, 
				CPM_VECT_USE_INFO *v_use_info, STS &sts);
    }; 

extern    PSYM_CONST *pat_get_expr(STS &sts);
extern   VOID	get_cpm_data(CPM_VECTOR *v, 
					CPM_VECT_USE_INFO *ui, STS &sts);
extern   VOID	get_ssd_data(CPM_VECTOR *v, 
					INT cntr, STS &sts);
extern    VOID	get_cpm_ucode (CPM_VECTOR *vect, 
					VOID *&use_info, STS &sts);
extern    VOID	get_vms8_ucode(VMS8_UCODE *microcode, 
					COUNT dsp_no, VOID *&use_info, 
					STS &sts);
extern    VOID	get_spgs_ucode(SPGS_UCODE *microcode, 
					COUNT spg_no, VOID *&use_info, 
					STS &sts);
extern    VOID	get_spgr_ucode(SPGR_UCODE *microcode, 
					COUNT spg_no, VOID *&use_info, 
					STS &sts);
#endif

