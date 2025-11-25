/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1987-1994, LTX Corporation
 *
 *
 *  TM_UTIL.H -- types and bits for generic TM's
 *  
 *  Revision:
 *  10/05/94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
 *                          struct alignment on SUNs.  Removed #ifdef apollo and
 *                          #ifdef mcc68k for IEEE_S struct, since there is no more
 *                          Whitesmith compiler, and the GNU compiler works the
 *                          same as APOLLO and MCC.
 *  11/15/91    tga     Defined INVOKE_SEQ macro for the simulator.
 *  11/15/91    SKIP    Added new types APK_RET_TYPE and CKY_RET_TYPE
 *                          to allow functions called from AP and cookie 
 *                          dispatchers to be easily distinguishable.
 *                          (ASNI TASK FORCE)
 *  11/12/91    tga     Added #ifndef BIT31; BIT31 defined in util.h also.
 *  11/11/91    tga     Added prototype ANSI version of PTPTWF and TM_DTAB.
 *  02/20/91    pk      Microtec orders bit fields the
 *                          same as apollo
 *  10-18-88    BLK     Remove PTR union put into new file called
 *                          tm_status_page.h
 *  03-10-88    DAW     Added CONT_AP & ABORT_AP definitions. 
 *  10-19-87    DB      Added PTPTWF, PTARGF.
 *  10-02-87    DST     Added I2WD typedef (MS uses it).
 *  06-18-87    DB      Add TM dispatch table entry struct.
 *  06-18-87    DAW     Add IEEE floating point masks & structure 
 *                          definitions.
 *  06-17-87    DAW     Move debug macros to tm_macros.h .
 *  06-11-87    DAW     Create file.
 */
 
#ifndef TM_UTIL_H 
#define TM_UTIL_H 

#include "include/ltx_std.h"

#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

#ifdef _LTX_CXX
extern "C" 
    {
#endif

/*-----Return type of functions called from action packets-----*/
typedef WORD    APK_RET_TYPE;
/*-----Return type of functions called as cookies-----*/
typedef WORD    CKY_RET_TYPE;

/*----- Union and Structure Definitions  -----*/


typedef union
    {
    LWORD   l ALIGN_WORD;
    struct
        {
            BITFIELD2(    /* Linux Endian issue */
                WORD    u ALIGN_WORD,
                WORD    l ALIGN_WORD
                )
        } w ALIGN_WORD;

    } L2WD;


typedef union
    {
    LCOUNT  l ALIGN_WORD;
    struct
        {
            BITFIELD2(    /* Linux Endian issue */
                WORD    u ALIGN_WORD,
                WORD    l ALIGN_WORD
                )
        } w ALIGN_WORD;

    } I2WD;


typedef union {
    FLOAT f ALIGN_WORD;
    LWORD l ALIGN_WORD;
    } FLWORD;


typedef union {
    FLOAT f ALIGN_WORD;
    WORD w[2] ALIGN_WORD;
    LWORD l ALIGN_WORD;
    } F2WORD;


typedef union {
    LWORD l ALIGN_WORD;
    struct {
        BITFIELD2(    /* Linux Endian issue */
            WORD hi ALIGN_WORD,
            WORD lo ALIGN_WORD
            )
        } w;

    } ADDR_TYPE;   


/*-----  Following for typecasting pointers to functions */
typedef WORD    (**PTPTWF)(VOID);
typedef ARG     (*PTARGF)();

/*-----  IEEE floating point number structure defs  -----*/
/* 
** Careful!  GNU, APOLLO, and MCC compilers all do bitfields 
**  left to right (MSB to LSB), but some compilers may not!
*/
typedef struct
    {
        BITFIELD3(    /* Linux Endian issue */
            unsigned    sign    : 1,
            unsigned    exp     : 8,
            unsigned    mant    : 23
            )
    }   IEEE_S;


typedef union
    {
    FLOAT   f ALIGN_WORD;
    LWORD   l ALIGN_WORD;
    IEEE_S  i_s ALIGN_WORD;
    } FLIEEE;


/* IEEE Floating Point Constants */

#define MAX_FLOAT           0x7FFFFFFF               /* See IEEE format */
#define MIN_FLOAT           0xFFFFFFFF               /* See IEEE format */

/*-----  IEEE floating point mask definitions  -----*/

#define FP_EXP_MASK      0x7F800000
#define FP_EXP_UNIT      0x00800000
#define FP_FRACT_MASK    0x007FFFFF
#define FP_HIDDEN_BIT    0x00800000
#define FP_SIGN_BIT      0x80000000


/*-----  Dispatch table entry structure  -----*/

typedef struct tm_disp_tab_entry 
    {
    WORD (*fn)( VOID ) ALIGN_WORD;
    } TM_DTAB;                                  


/*-----  Helpful defines for regester manipulation  -----*/

#define SET_WORD_REG( register_address, data ) \
            *(WORD *)register_address = data

#define SET_LWORD_REG( register_address, data ) \
            *(LWORD *)register_address = data

#ifdef SIM
#define INVOKE_SEQ( sequencer_address, data ) \
                    sequencer_address(data)
#else
#define INVOKE_SEQ( sequencer_address, data ) \
            *(WORD *)sequencer_address = data
#endif

/*-----  Function Packet exit condition definitions -----*/

#define EXIT_NORMAL     0
#define EXIT_EOAP       1
#define CONT_AP         0
#define ABORT_AP        1


#ifdef _LTX_CXX
    }
#endif

#endif /* TM_UTIL_H  */
