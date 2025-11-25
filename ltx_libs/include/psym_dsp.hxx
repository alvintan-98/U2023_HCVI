#ifdef CLASS_DOC 
 
NAME
    PSYM_DSP  dsp symbols (psym_dsp.hxx)
 
BASE CLASS 
    PSYM_DATA

SYNOPSIS 
    PSYM_DSP            
    PSYM_DSP (UCODE_DATA *ucd, VOID *mcode, FCT_INFO *f_info, 
                          DECL *decl = NULL) : PSYM_DATA (decl)
    PSYM_DSP (UCODE_DATA *ucd, VOID *mcode, FCT_INFO *f_info , WORD ob_num,
                          PSYM *ptr, DECL *decl = NULL) : PSYM_DATA (decl)
    PSYM_DSP (const PSYM_DSP &dsp, DECL *decl = NULL) : PSYM_DATA (decl)
    ~PSYM_DSP () 
    VMS20_UCODE    *vms20_mcode()
    VMS8_UCODE     *vms8_mcode()
    FCT_INFO       *info_block()
    INPUT_BLOCK    *input_block()
    VOID            input_block(INPUT_BLOCK *ib)
    OUTPUT_BLOCK   *output_block()
    VOID            output_block(OUTPUT_BLOCK *ob)
    WORD            input_blk_no()
    VOID            input_blk_no(WORD dev)
    WORD            output_blk_no()
    VOID            output_blk_no(WORD dev)
    WORD            conflict_flags()
    VOID            conflict_flags(WORD conf)
    UCODE_DATA     *udata()
    VOID            udata(UCODE_DATA *ud)
    PSYM           *output_ptr()
    VOID            output_ptr(PSYM *ptr)
    PSYM_TYPE       psym_type() 
    TEXT           *decl_txt();
    VOID            print (STRM &strm, STS & );
    BOOL            operator== (const PSYM_DSP &psym_dsp);
    VOID            make_cadence_sym (SYMBOL *); 
    UCODE_TYP       ucode_typ()
    BOOL            cad_export() 
    VMS8_MBLOCK    *meas_block()
    VOID            meas_block(VMS8_MBLOCK *mb)
    WORD            meas_blk_no()
    VOID            meas_blk_no(WORD dev)



DATA TYPES 

    VMS20_UCODE     - the microcode structure for the VMS20 
    FUNCTION_INFO   - the structure with information about the user dsp 
                        function
    UCODE_DATA      - dsp channel
    UCODE_TYP       - microcode type
    SYMBOL          - Cadence symbol


DESCRIPTION

    PSYM_DSP class of symbol is defined in this file; it
    is used for macros defined for dsp microcode and functions.
    This is another class of PSYM type defined in psym.hxx

METHODS 
    PSYM_DSP (UCODE_DATA *ucd, VMS20_UCODE *mcode, FUNCTION_INFO *f_info, 
                          DECL *decl = NULL) 
                      
        Creates dsp macro symbol for ucd dsp channel, which includes mcode microcode and 
        call to dsp function with f_info info block.  Decl should be set if this 
        dsp is going to be part of a declaration.

    PSYM_DSP (UCODE_DATA *ucd, VOID *mcode, FCT_INFO *f_info , WORD ob_num,
                          PSYM *ptr, DECL *decl = NULL) : PSYM_DATA (decl)

        Creates dsp macro symbol for a dsp channel, which includes mcode microcode and 
        call to dsp function with f_info info block.  This version of the constructor
        also sets the ptr to the output block symbol, and the output block number.
        Decl should be set if this dsp is going to be part of a declaration.

    PSYM_DSP (UCODE_DATA *ucd, VOID *mcode, VMS8_MBLOCK *mbk, FCT_INFO *f_info , WORD ob_num,
                          PSYM *ptr, DECL *decl = NULL) : PSYM_DATA (decl)

        Creates dsp macro symbol for a dsp channel, which includes mcode microcode and 
        call to dsp function with f_info info block.  This version of the constructor
        also sets the ptr to the output block symbol, and the output block number.
        Decl should be set if this dsp is going to be part of a declaration.

    PSYM_DSP (UCODE_DATA *ucd, VOID *mcode, FCT_INFO *f_info , WORD ob_num,
                          PSYM *ptr, INPUT_BLOCK *ib, DECL *decl = NULL) : PSYM_DATA (decl)

        Creates dsp macro symbol for a dsp channel, which includes mcode microcode and 
        call to dsp function with f_info info block.  This version of the constructor
        also sets the ptr to the output block symbol, and the output block number, as
        well as allocating and setting the input block ptr to an input block created. 
        Decl should be set if this dsp is going to be part of a declaration.

    PSYM_DSP (const PSYM_DSP &dsp, DECL *decl = NULL) 
 
        Creates a dsp macro symbol that corresponds to dsp.  Decl should be set 
        if this dsp is going to be part of a declaration.

    ~PSYM_DSP () 

        Deletes the PSYM_DSP as well as the ucode_data and microcode classes is they
        exist.

    VMS20_UCODE    *vms20_mcode()

        Returns the microcode of the macro as a VMS20_UCODE *.

    VMS8_UCODE    *vms8_mcode()

        Returns the microcode of the macro as a VMS8_UCODE *.

    FCT_INFO   *info_block()

        Returns the pointer to info block for called dsp function

    INPUT_BLOCK    *input_block()

        Returns the pointer to the input block (if any) defined by the symbol

    VOID            input_block(INPUT_BLOCK *ib)

        Sets the pointer to the input block (if any) defined by the symbol

    OUTPUT_BLOCK   *output_block()

        Returns the pointer to the output block (if any) referenced in the define
            function instruction.

    VOID            output_block(OUTPUT_BLOCK *ob)

        Sets the pointer to the output block (if any) referenced in the define
            function instruction.

    WORD            input_blk_no()

        Returns the input block number allocated.

    VOID            input_blk_no(WORD dev)

        Sets the input block number allocated.

    WORD            output_blk_no()

        Returns the output block number allocated or referenced.

    VOID            output_blk_no(WORD dev)

        Sets the output block number allocated or referenced.

    WORD            conflict_flags()

        Returns the conflict data info used to detect collisions in the microcode
        defined in the function, and that encountered in the vector referencing
        the function.

    VOID            conflict_flags(WORD conf)

        Sets the conflict data flags to the specified value.

    UCODE_DATA     *udata()

        Returns the UCODE_DATA (see hdr_data.hxx) information about the pin
        type and (optional) number for which the function is defined.

    VOID            udata(UCODE_DATA *ud)

        Sets the UCODE_DATA (see hdr_data.hxx) information about the pin
        type and (optional) number for which the function is defined.

    PSYM           *output_ptr()

        Returns the ptr to the output block symbol (if any) referenced in the
        defintion.

    VOID            output_ptr(PSYM *ptr)

        Sets the ptr to the output block symbol (if any) referenced in the
        defintion.

    PSYM_TYPE       psym_type() 

        Returns the DSP_PTYPE type of symbol.

    TEXT           *decl_txt();

        Returns a ptr to a textual description of the defined function.

    VOID            print (STRM &strm, STS & );

        Prints a textual description of the defined function, its input
        and output blocks to stream strm.

    BOOL             operator== (const PSYM_DSP &psym_dsp)

        Allows two PSYM_DSP structures to be compared

    VOID make_cadence_sym (SYMBOL *csym) 
 
        Creates a cadence symbol that corresponds to the dsp function or 
        block.  Fills in csym with the information.

    BOOL cad_export() 
 
        Returns YES if the dsp symbol should be exported to cadence.  All 
        dsp symbols that refer to memory space in a vms are exported (a dsp 
        symbol that is simply a macro is not exported)

    UCODE_TYP ucode_typ()
 
        Returns the microcode type of the dsp symbol. Possible return values 
        are VMS8_UCODE_TYP and VMS20_UCODE_TYP) 

EXAMPLES 

SEE ALSO 

KEYWORDS 
 
REVISION HISTORY 
                                      
    07-20-93    Ken     Added oblk_size to psym_dsp class
    04-29-93    Ken     Added Constructors with input blocks in the args
    03-08-92    JHP     Added ucode_typ()
    03-02-92    Ken     Added VMS8 Measure block support
    02-11-92    Ken     Updated & corrected the documentation
    02-05-92    Ken     Removed the alloc_i/o methods [finally!]
    10-29-91    JHP     Completed copy constructor for PSYM_DSP
    09-23-91    JHP     Added copy constructor, make_cadence_sym() and 
                        cad_export()
    09-11-91    Ken     Changed the way usage and indexes for i/o blocks
    08-15-91    Ken     Added routine to return and/or set the ucode_data ptr
    07-07-91    EYM     Added operator==()
    06-28-91    Ken     Added dealloc for iblk_entries
    06-27-91    Ken     Added 2nd constructor for psym_dsp
    06-13-91    Ken     Removed I/O blocks to io_blk_entry.hxx
    06-11-91    Ken     Added I/O blocks
    03-May-91   EYM     Created

    Copyright 1990 - 1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef PSYM_DSP_HXX 
#define PSYM_DSP_HXX
 
#include <util/ltx_trans_path.h>
#include <string.h>  
#include "include/psym.hxx"
#include "include/hdr_data.hxx"
#include "include/input_block.hxx"
#include "include/io_blocks.hxx"
#include "include/io_blk_entry.hxx"
#include "include/vms20.hxx"
#include "include/vms8.hxx"

// 
//  DSP Class 
//
//      This class contains information about dsp microcode  and
//      dsp function calls.
// 


class PSYM_DSP : public PSYM_DATA 
    {          
    UCODE_DATA      *ucode_data;                // Pointer to ucode_data structure which contains
                                                //  the type of pin, and the pin number.

    VOID            *microcode;                 // Pointer to microcode structure for either VMS20
                                                //  or VMS8 

    WORD            conflict_data;              // flags to determine possible code conflicts

    FCT_INFO        *finfo;                     // pointer to info block for dsp function

    INPUT_BLOCK     *iblk;                      // pointer to the input block created

    VMS8_MBLOCK     *mblk;                      // pointer to the measure block created (vms8 only)

    WORD            mblk_no;                     // Measure block number (vms8 only)

    WORD            iblk_no;                     // Input block number

    OUTPUT_BLOCK    *oblk;                      // pointer to the output block created

    WORD            oblk_no;                    // Output block number

    PSYM            *oblk_ptr;                  // ptr to output block symbol if "into" used
public:                       

    PSYM_DSP (UCODE_DATA *ucd, VOID *mcode, FCT_INFO *f_info, 
                          DECL *decl = NULL) : PSYM_DATA (decl)
                    { 
                    ucode_data = ucd;
                    microcode = mcode;
                    finfo     = f_info;
                    iblk = 0; 
                    iblk_no = 0; 
                    mblk = 0; 
                    mblk_no = 0; 
                    oblk_no = 0; 
                    oblk = 0; 
                    oblk_ptr = 0;
                    }
    PSYM_DSP (UCODE_DATA *ucd, VOID *mcode, FCT_INFO *f_info , WORD ob_num,
                          PSYM *ptr, DECL *decl = NULL) : PSYM_DATA (decl)
                    { 
                    ucode_data = ucd;
                    microcode = mcode;
                    finfo     = f_info;
                    iblk = 0; 
                    iblk_no = 0; 
                    mblk = 0; 
                    mblk_no = 0; 
                    oblk_no = ob_num; 
                    oblk = 0; 
                    oblk_ptr = ptr;
                    }
    PSYM_DSP (UCODE_DATA *ucd, VOID *mcode, FCT_INFO *f_info , WORD ob_num,
                          PSYM *ptr, INPUT_BLOCK *ib, DECL *decl = NULL) : PSYM_DATA (decl)
                    { 
                    ucode_data = ucd;
                    microcode = mcode;
                    finfo     = f_info;
                    iblk = ib; 
                    iblk_no = 0; 
                    mblk = 0; 
                    mblk_no = 0; 
                    oblk_no = ob_num; 
                    oblk = 0; 
                    oblk_ptr = ptr;
                    }
    PSYM_DSP (UCODE_DATA *ucd, VOID *mcode, VMS8_MBLOCK *mbk, FCT_INFO *f_info , WORD ob_num,
                          PSYM *ptr, DECL *decl = NULL) : PSYM_DATA (decl)
                    { 
                    ucode_data = ucd;
                    microcode = mcode;
                    finfo     = f_info;
                    iblk = 0; 
                    iblk_no = 0; 
                    mblk = mbk; 
                    mblk_no = 0; 
                    oblk_no = ob_num; 
                    oblk = 0; 
                    oblk_ptr = ptr;
                    }
    PSYM_DSP (UCODE_DATA *ucd, VOID *mcode, VMS8_MBLOCK *mbk, FCT_INFO *f_info ,
            WORD ob_num, PSYM *ptr, INPUT_BLOCK *ib, DECL *decl = NULL) : PSYM_DATA (decl)
                    { 
                    ucode_data = ucd;
                    microcode = mcode;
                    finfo     = f_info;
                    iblk = ib; 
                    iblk_no = 0; 
                    mblk = mbk; 
                    mblk_no = 0; 
                    oblk_no = ob_num; 
                    oblk = 0; 
                    oblk_ptr = ptr;
                    }
    PSYM_DSP (const PSYM_DSP &, DECL *decl = NULL);

    ~PSYM_DSP () 
                    { 
                    if (ucode_data)
                        delete ucode_data;
                    if (microcode)
                        free(microcode);
                    }
    VMS20_UCODE *vms20_mcode()
                        { return((VMS20_UCODE *)microcode); }
    VMS8_UCODE *vms8_mcode()
                        { return((VMS8_UCODE *)microcode); }
    FCT_INFO   *info_block()
                        { return(finfo); }

    INPUT_BLOCK *input_block()
                        { return (iblk); }
    VOID         input_block(INPUT_BLOCK *ib)
                        { iblk = ib; }

    VMS8_MBLOCK *meas_block()
                        { return (mblk); }
    VOID         meas_block(VMS8_MBLOCK *mb)
                        { mblk = mb; }

    OUTPUT_BLOCK *output_block()
                        { return (oblk); }
    VOID         output_block(OUTPUT_BLOCK *ob)
                        { oblk = ob; }

    WORD         input_blk_no()
                        {return (iblk_no);}
    VOID         input_blk_no(WORD dev)
                        { iblk_no = dev;}

    WORD         meas_blk_no()
                        {return (mblk_no);}
    VOID         meas_blk_no(WORD dev)
                        { mblk_no = dev;}

    WORD         output_blk_no()
                        {return (oblk_no);}
    VOID         output_blk_no(WORD dev)
                        { oblk_no = dev;}

    WORD         conflict_flags()
                        {return (conflict_data);}
    VOID         conflict_flags(WORD conf)
                        { conflict_data = conf;}

    UCODE_DATA   *udata()
                        {return (ucode_data);}
    VOID         udata(UCODE_DATA *ud)
                        { ucode_data = ud;}

    PSYM        *output_ptr()
                        {return (oblk_ptr);}
    VOID         output_ptr(PSYM *ptr)
                        { oblk_ptr = ptr;}

    PSYM_TYPE        psym_type() 
                        { return (DSP_PTYPE); }
    TEXT        *decl_txt();
    VOID        print (STRM &strm, STS &);
    BOOL        operator== (const PSYM_DSP &psym_dsp);
    VOID        make_cadence_sym (SYMBOL *); 
    BOOL        cad_export() 
                    { return (iblk || oblk); }
    UCODE_TYP   ucode_typ() 
                    { return (ucode_data->ucode); }
    LWORD       oblk_size();
    };            


#endif // PSYM_DSP_HXX
