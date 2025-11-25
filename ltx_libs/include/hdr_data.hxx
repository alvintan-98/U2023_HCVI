/* 
 *  hdr_data.hxx  --  contains structures that are used by the define header 
 *                    statement.  These are split out of pat_data.hxx because 
 *                    they are used in many places 
 *
 *  REVISION HISTORY 
 *
 *  09-02-94    Ken     Fixed Sun Alignment problems
 *  11-May-94	bsa	Fixed some indenting issues.  Told the compiler that
 *			PIN_DATA had a virtual destructor to make it happy.
 *  07-28-93	alb	Fixed fmt_chr_ok: had logic reversed
 *  07-20-93	Ken	Added ssd capability
 *  12-11-92	Ken	Added default pin definition
 *  09-23-91	JHP	Added constructor for UCODE_DATA
 *  09-03-91	EYM	Made it possible this file to be included
 *			into C and C++ code. Created UCODE_ENTRY structure 
 *			and included it into UCODE_DATA
 *			Added UCODE_DATA::object_file_entry()
 *  08-21-91	Ken	Removed references to wcm characters [now based on 
 *			values]
 *  08-15-91	Ken	Added wcm_val1 and wcm_val2 to PIN_DATA structure
 *  07-01-91	EYM	Added operator==() to PIN_DATA & UCODE_DATA
 *  07-02-91	Ken	Added trk_data to PIN_DATA structure
 *  06-18-91	EYM	Added destructor and constructor for PIN_DATA
 *  06-18-91	EYM	Changed PPF_FCT to PPF_CODE
 *  06-13-91	Ken	Added print and print_num methods to PIN_DATA class
 *  06-11-91	Ken	Added print method to UCODE_DATA class
 *  16-May-91	EYM	Changed enum names in UCODE_TYP from .._UCODE 
 *			to .._UCODE_TYP
 *
 */ 
 
#ifndef HDR_DATA_HXX 
#define HDR_DATA_HXX         

#include <util/ltx_trans_path.h>
#include "include/f_strm.hxx"
#include "include/dp_pattern.h"
#include "include/symbol.h"
#include "include/lex.h"
#include "include/ltx2.h" 
#include "include/pin_tbl.hxx"

enum UCODE_TYP  
    { 
    CPM_UCODE_TYP = 1,	// control pattern memory microcode
    VMS8_UCODE_TYP,	// VMS 8 microcode 
    VMS20_UCODE_TYP,	// VMS 20 microcode 
    SPGS_UCODE_TYP,	// serial patern generator send microcode 
    SPGR_UCODE_TYP,	// serial pattern generator receive microcode
    SSD_VECTOR_TYP 	// ssd minor vectors
    };



typedef struct 
    {             
    UCODE_TYP	ucode ALIGN_WORD;		/* microcode type  */
    WORD	dev_num ALIGN_WORD;	/* the number of the device to use.  For 
				   example, there are up to four VMS 8s 
				   in a system */
    } UCODE_ENTRY;



#ifdef _LTX_CXX

#include "include/ll.hxx"

class PPF_CODE;

class PIN_DATA : public LL_ENTRY 
    { 
public: 
    WORD        pin_no;     // pin number 
    WORD        flags;      // pin data flags (see below) 
    TEXT        const_fmt1; // the format for a constant pin 
    TEXT        const_fmt2; // the 2nd format for a constant dual pin 
    WORD        ref_pin;    // the pin number of a reference pin 
    WORD        cols;       // the number of data bits required (2 = dual pin)
    WORD        trk_data;   // Data value of this pin if referenced by another
    WORD        wcm_val1;   // The wcm value for this pin
    WORD        wcm_val2;   // The 2nd wcm value for this pin if dual
    WORD        ssd_rec_off;// Offset if required into the record data
    WORD        ssd_rec_bit;// Bit pattern to use if this is a ssd record chan
    PPF_CODE    *ppf_a;     // tristate function for A side
    PPF_CODE    *ppf_b;     // tristate function for B side

    PIN_DATA(WORD p_num, WORD flg, TEXT con_f1, TEXT con_f2,
                         WORD ref, WORD bits, WORD wcm_v1, WORD wcm_v2,
                         PPF_CODE *side_a , PPF_CODE *side_b);
    virtual  ~PIN_DATA();

    VOID        print(STRM &strm, STS &);
    VOID        print(STRM &strm = strm_stdout)
        { STS sts(STS_DIE); print(strm, sts); } 
    VOID        print_num(STRM &strm, STS &);
    VOID        print_num(STRM &strm = strm_stdout)
        { STS sts(STS_DIE); print_num(strm, sts); }
    BOOL        operator==(const PIN_DATA &pin_data);
    BOOL        fmt_chr_ok(TEXT c)
                    {
                    BOOL    ok;
                    if (flags & SSD_DRV)
                        ok =  ((c == '0') || (c == '1'));
                    else if (flags & SSD_CMP)    
                        ok =  ((c == 'h') || (c == 'H') || (c == 'l') ||
                                (c == 'L') || (c == 'x') || (c == 'X') || 
                                (c == 'z') || (c == 'Z'));
                    else if (flags & SSD_REC)
                        ok =  ((c == 'r') || (c == 'R') || (c == '-'));
                    // It's not an SSD pin
                    else 
                       ok = ( (const_fmt1 == 0) || (const_fmt1 == c));
                    return (ok);
                    }   
    BOOL    ssd_pin()
        { return ((flags & SSD_BITS) != 0); }
    BOOL    ssd_drv_pin()
        { return ((flags & SSD_DRV) != 0); }
    BOOL    ssd_cmp_pin()
        { return ((flags & SSD_CMP) != 0); }
    BOOL    ssd_rec_pin()
        { return ((flags & SSD_REC) != 0); }
    }; 
 
// NOTE: The definition of these flag bits are split between pin_tbl.hxx and hdr_data.hxx
//       YOU MUST PUT YOUR DEFINTIONS INTO  B O T H  FILES.  In one of the files the
//       definition will be commented out, but it needs to be there as a place holder.             

const WORD CONST_PIN    = 0x0001;       // pin is constant 
const WORD REF_PIN      = 0x0002;       // pin tracks the reference pin 
const WORD DUAL_PIN     = 0x0004;       // pin requires two data bits
// const WORD MUXED_ON    = 0x0008;  [defined in pin_tbl.hxx ]     // pin is muxed 
// const WORD XTAL_ON     = 0x0010;  [defined in pin_tbl.hxx ]     // pin is in crysrtal clocking mode
const WORD DEFAULT_PIN  = 0x0020;        // pin was created as a default
// const WORD SSD_DRV    = 0x0040;  [defined in pin_tbl.hxx ]     // pin is a SSDP configured for drive
// const WORD SSD_CMP    = 0x0080;  [defined in pin_tbl.hxx ]     // pin is a SSDP configured for compare
// const WORD SSD_REC    = 0x0100;  [defined in pin_tbl.hxx ]     // pin is a SSDP configured for record

DEFINE_LL (PIN_DATA);

class UCODE_DATA : public LL_ENTRY , public UCODE_ENTRY
    { 
public: 
    UCODE_DATA(UCODE_TYP mcode, WORD d_no){ucode = mcode; dev_num = d_no;}
    UCODE_DATA (const UCODE_DATA &ud) : LL_ENTRY() 
                    { ucode = ud.ucode; dev_num = ud.dev_num; }
    VOID        print(STRM &strm, STS &);
    VOID        print(STRM &strm = strm_stdout) { STS sts(STS_DIE); print(strm, sts); }
    TEXT        *txt(STS &);
    BOOL        operator==(const UCODE_DATA & ucode_data);
    COUNT       object_file_entry(STRM &obj, STS &);
    };
 
DEFINE_LL (UCODE_DATA); 

#endif /* _LTX_CXX */      

#endif
