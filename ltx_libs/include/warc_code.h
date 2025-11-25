/*
 *--------------------------------------------------------------------------
 *
 *	****  Copyright (c) 1989 SKY Computers, Inc.,  ****
 *	****  27 Industrial Ave., Chelmsford Ma. 01824 ****
 >++
 *
 *   FILE: WARC_CODE.H
 *
 *   Calling Sequence:  None (this is an include file).
 *
 *   Function: To provide commonly used macros when writing C
 * 	       code for the Warrior.
 *
 *   Implementation Details:
 *
 *	1.  Define the proper structures (or data
 *	    types) for each of the environments.
 *
 *   Restrictions: None.
 *
 >**
 *   Revision Information: [S=SUN, U=Uvax, M=Masscomp]
 *  Date        By	Base Rev	Changes Made....
 *  02/02/94    rjn     Removed all string stuff and replaced definitions for
 *                      precision (SP, DP, etc..)and type (R, C, M) as indexes into 
 *                      vp_prec_table and vp_type_table respectively
 *	06/05/87   bwj	U 2.11		First created.
 *      09/11/89   bwj  S 4.12          Added Warrior types.
 *
 >--
 *--------------------------------------------------------------------------
 */

/*
#ifdef VMS
#define WINCLUDE #include 
WINCLUDE ssdef
WINCLUDE secdef
WINCLUDE descrip

$DESCRIPTOR(sp, "sp");
$DESCRIPTOR(dp, "dp");
$DESCRIPTOR(in, "in");
$DESCRIPTOR(di, "di");
$DESCRIPTOR(fr, "fr");
$DESCRIPTOR(df, "df");
$DESCRIPTOR(by, "by");
$DESCRIPTOR(mm, "mm");
$DESCRIPTOR(xx, "xx");

$DESCRIPTOR(na, "na");

$DESCRIPTOR(r, "r");
$DESCRIPTOR(c, "c");
$DESCRIPTOR(m, "m");
$DESCRIPTOR(x, "x");

#define SP &sp
#define DP &dp
#define IN &in
#define DI &di
#define FR &fr
#define DF &df
#define BY &by
#define MM &mm
#define XX &xx

#define NA &na

#define R  &r
#define C  &c
#define M  &m
#define X  &x
#undef WINCLUDE

#else
#define SP "sp"
#define DP "dp"
#define IN "in"
#define DI "di"
#define FR "fr"
#define DF "df"
#define BY "by"
#define MM "mm"
#define XX "xx"
#define QQ "qq"

#define NA "na"

#define R  "r"
#define C  "c"
#define M  "m"
#define X  "x"

#endif

*/

/* used as indexes into vp_prec_table by VP_FILL_PREC_TYPE macro */
#define SP  0
#define DP  1
#define IN  2
#define DI  3
#define FR  4
#define DF  5
#define BY  6
#define MM  7
#define XX  8

/* used as indexes into vp_type_table by VP_FILL_PREC_TYPE macro */
#define R   0
#define C   1
#define M   2
#define X   3

/*
 *  Define the Warrior board types.
 */
#define WARI_2K_SPDP	0x01	    /* ucode using 2K I/O buffers */
#define WARI_8K_SPDP    0x02	    /* ucode using 8K I/O buffers */
#define WARII_2K_SP	0x03	    /* ucode using 2K I/O buffers */
#define WARII_8K_SP	0x04	    /* ucode using 8K I/O buffers */
#define WARII_2K_SPDP	0x05	    /* ucode using 2K I/O buffers */
#define WARII_8K_SPDP	0x06	    /* ucode using 8K I/O buffers */

/* ------------------- End of Module ---------------------- */

