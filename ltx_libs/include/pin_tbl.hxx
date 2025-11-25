#ifdef CLASS_DOC 
 
NAME
    PIN_TBL - Pin table indexed by pin number (pin_tbl.hxx)
 
BASE CLASS 

SYNOPSIS 
    PIN_DECL    PIN_DECL (WORD pin)
                 ~PIN_DECL()
                TEXT        *name()
                TEXT        *decl_txt()
                DECL        *find_decl (PAT_INFO *pc_info)

    PIN_TBL     PIN_TBL() 
                 ~PIN_TBL() 
                PIN_DECL    *operator[] (WORD pin_no)
                PIN_DECL    *decl (WORD pin_no) 
                PIN_DECL    *lookup (WORD pin_no)

DATA TYPES 

    PAT_INFO   - global pattern or module information; 
		 see pat_info.hxx for detailes.

    PPF_CODE   - hardware function class

DESCRIPTION

    PIN_TBL provides a table locally defined channels (pins) indexed by 
    the pin number. It is used indirectly by the statements that defined 
    pins.

    PIN_TBL consists of pointers to PIN_DECL structures for all of 
    the declared pins.

    PIN_DECL includes all of the declaration information about the specified 
    pin.  Includes pin number, formats asigned to the pin, channel 
    characteristics etc. 

METHODS 
    PIN_DECL 
 
        PIN_DECL PIN_DECL (WORD pin);
 
            Creates a pin declaration for 'pin' 
 
         ~PIN_DECL();
    
            Deallocates PPF_CODE objects in PIN_DECL structure

        TEXT *name(); 
 
            Returns the name of the pin (virtual function for use by DECL) 
 
        TEXT *decl_txt();
 
            Returns a short (one line) description of the pin as it is declared 
 
        DECL *find_decl (PAT_INFO *pc_info);
 
            Looks up pin in the pattern (module) specified by pc_info and 
	    returns a pointer to it, NULL if not found
    
    PIN_TBL 

        PIN_TBL() ;            

            Creates an empty pin table.

         ~PIN_TBL() ;
    
            Deallocates entries in pin table
           
        PIN_DECL *decl (WORD pin_no) ;
 
            decl() will allocate a PIN_DECL for the specified pin_no, add it to 
            the table and return it.  If the pin was already in the table, it 
            simply returns the current entry.

        PIN_DECL *lookup (WORD pin_no); 

            lookup() returns a pointer to the specified pin.  If the pin is not 
            in the table, returns NULL
 
        PIN_DECL *operator[] (WORD pin_no); 
 
            Same as lookup

SEE ALSO 

KEYWORDS 

NOTES 

REVISION HISTORY
    96-09-17    tomb    Resolve compilation messages reported by insight of
                        insure++ 3.0 (SPR 9280).
 *  96-02-05    dpt     Fixed SUN compiler warnings - SPR 7732.
    11-May-94	bsa	Fixed some indenting issues and changed the 
			comparisons for pin_no in the functions.  We go to 
			all the trouble of defining WORD as "unsigned" and 
			then we keep checking if it is greater than or equal
			to zero.  Well, it is--by definition.  And the
			gnu compiler made sure that we were warned about it.
			Every single time.  Over and over.  So, I fixed it.
			We no longer make that check and the compiler is
			much, much happier with us.
    09-16-93   ken,alb  fixed logic of next()
    07-20-93    Ken     Added ssd capability
                        Added 'next'function to pin_tbl
    06-30-91    JHP     Added inline lookup() and removed lookup_pin()
    06-19-91    EYM     Added destructors to PIN_TBL and PIN_DECL 
    06-10-91    JHP     Added lookup() routine, changed comments
    06-04-91    JHP     Changed PIN_DECL to inherit from DECL class 
                        Changed name of flags field to cflags
                        Added name() and decl_txt methods
    05-02-91    EYM     Added lookup_pin() method
    03-18-91    Ken     Created

    Copyright 1990-1994, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef PIN_TBLHXX 
#define PIN_TBLHXX

#include <util/ltx_trans_path.h>
#include "include/decl.hxx"

#define PIN_TABLE_SIZE    512

typedef enum { SSD_NO_FMT = 0, SSD_D_RZ, SSD_D_IRZ, SSD_D_RO, SSD_D_IRO, 
		SSD_D_NRZ, SSD_D_INRZ, SSD_D_CLKHI, SSD_D_CLKLO, SSD_D_HIGH, 
		SSD_D_LOW, SSD_C_DATA, SSD_C_LOGIC } SSD_FMT_TYPE;

// NOTE: The definition of these flag bits are split between pin_tbl.hxx 
//	and hdr_data.hxx 
//	YOU MUST PUT YOUR DEFINTIONS INTO  B O T H  FILES.  
//	In one of the files the definition will be commented out, 
//	but it needs to be there as a place holder.             
//
//        C F L A G S    D E F I N I T I O N
//
//const WORD CONST_PIN	= 0x0001;	[defined in HDR_DATA.HXX ]  // pin is constant 
//const WORD REF_PIN	= 0x0002;	[defined in HDR_DATA.HXX ]  // pin tracks the reference pin 
//const WORD DUAL_PIN	= 0x0004;      [defined in HDR_DATA.HXX ] // pin requires two data bits
const WORD MUXED_ON	= 0x0008;       // pin is muxed 
const WORD XTAL_ON	= 0x0010;       // pin is in crystal clocking mode
//const WORD DEFAULT_PIN= 0x0020;      [defined in HDR_DATA.HXX ]  // pin was created as a default
const WORD SSD_DRV	= 0x0040;       // pin is a SSD configured for drive
const WORD SSD_CMP	= 0x0080;       // pin is a SSD configured for compare
const WORD SSD_REC	= 0x0100;       // pin is a SSD configured for record
 
const WORD SSD_BITS	= 0x01C0;       //(SSD_DRV | SSD_CMP | SSD_REC);
const WORD SSD_CLR_FLAGS= 0xFE3F;     // ~(SSD_DRV | SSD_CMP | SSD_REC);
 
class PPF_CODE;

class PIN_DECL : public DECL
    { 
public: 
    WORD            pin_no;         // pin number 
    WORD            cflags;         // pin data flags (see below) 
    TEXT            const_fmt1;     // the format for a constant pin 
    TEXT            const_fmt2;     // the 2nd format for a constant dual pin 
    WORD            cols;           // the number of data bits required 
				    //	(2 = dual pin)
    PPF_CODE        *ppf_a;         // tristate function for A side
    PPF_CODE        *ppf_b;         // tristate function for B side
    SSD_FMT_TYPE    ssd_fmt;        // format type specified in def chan
 
    PIN_DECL(WORD pin_n)
        {
        pin_no = pin_n;
        cflags = 0;
        const_fmt1 = 0;
        const_fmt2 = 0;
        cols = 1;
        ppf_a = (PPF_CODE *)NULL;
        ppf_b = (PPF_CODE *)NULL;
        ssd_fmt = SSD_NO_FMT;
        }
    ~PIN_DECL();
     
    TEXT    *name(); 
    TEXT    *decl_txt();
    DECL    *find_decl (PAT_INFO *pc_info);
    DECL    *find_import_decl(PMOD_BUFF *mbuff);
    BOOL    ssd_pin()
        { return ((cflags & SSD_BITS) != 0); }
    }; 


class PIN_TBL
    { 
    PIN_DECL    *arr[PIN_TABLE_SIZE];          // table of PIN_DECLs 
public: 
    PIN_TBL();
     ~PIN_TBL() 
        {
        PIN_DECL **p = arr;
        for (INT i = PIN_TABLE_SIZE; --i >= 0; ) 
            {
            delete(*p);
            *p++ = (PIN_DECL *)NULL; 
            }
        }

    PIN_DECL    *operator[] (WORD pin_no)
                    {  
                    return ((pin_no < PIN_TABLE_SIZE) ? arr[pin_no] : (PIN_DECL *)NULL);  
                    } 
    PIN_DECL    *lookup (WORD pin_no)
                    {  
                    return ((pin_no < PIN_TABLE_SIZE) ? arr[pin_no] : (PIN_DECL *)NULL);  
                    } 
    PIN_DECL    *next (WORD pin_no)
                    {
                    while ((pin_no < PIN_TABLE_SIZE) && (arr[pin_no] == 0))  
                        pin_no++;

                    return ((pin_no >= PIN_TABLE_SIZE) ? (PIN_DECL *)NULL: arr[pin_no]);
                    }
    PIN_DECL    *decl (WORD pin_no);   
    }; 
 
 
 
 
#endif // PIN_TBL
