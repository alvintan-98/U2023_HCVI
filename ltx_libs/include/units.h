/*******************************************************************************
 *  Units.h - defines token values for numeric units
 *
 *          Copyright (c) 1986 - 1989 by LTX Corporation
 *******************************************************************************
 */
/*******************************************************************************
 *  Revision History:
 *
 *  99-08-31     gjr     Changed the ifndef around UNIT_VAL from LEX_H to LEX_DEFS_H
 *  97-04-04     jtao    Added U_DBC, U_DBM, and U_PCT to units table.
 *  24-Oct-91    DRE     Added U_UM, U_J, U_MJ, U_UJ to units table.
 *  09-12-91     FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *  04-Mar-91    JHP     Changed LAST_UNIT to correctly point to the last 
 *                       unit.  When um_s was added, LAST_UNIT was not changed
 *  31-Mar-91    JHP     Added comment requesting that changes be duplicated 
 *                       in the user file dlog_access.h
 *  28-Nov-90    AMM     Added typecasting of constants
 *  04-Dec-89    ALEX    Added velocity unit U_UM_S originally needed for laser
 *  26-Jun-89    Dick    Changed output text for lsb from lsb to LSB
 *******************************************************************************
 */

/*******************************************************************************
 *                            UNITS INFORMATION
 *                            -----------------
 *  This file is specially formatted so that tables can be built
 *  automatically from it. To add a unit to the system, only this file
 *  and the file dlog_access.h need to be modified.
 *
 *  To add a new unit, follow the format below. Each unit is defined by
 *  a symbolic name, a code value, the Cadence keyword(s) which resolve to
 *  that unit, the output text for the unit, the exponent of 10 implied by
 *  the unit, and the scale factor implied by the unit. When adding aliases
 *  for the same unit (such as "amp" and "amps" for "a"), DO NOT repeat
 *  the output text, exponent, and scale factor info.
 *
 *  Note: Cadence keywords for units MUST be in lower case! The search is
 *        case-insensitive, but input is cast to lower case for the search.
 * 
 *                      I * M * P * O * R * T * A * N * T
 *  Note: If you add or change the units in this file, please also change the 
 *        defines in dlog_access.h.  These are the defines that are distributed 
 *        to the user with the dlog access routines
 *******************************************************************************
 */

#ifndef UNITS_H
#define UNITS_H

#include "include/ltx_std.h"

#ifdef _LTX_CXX
extern "C" {
#endif

#define U_NONE      0       /* code for no unit */

/*      symbol    code         keyword    output   baseunit output  exponent  scale factor                        */
#define U_A         1       /*-   a        {(TEXT *)"A",   (TEXT *)"A",      (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_A         1       /*-   amp                                                                            -*/
#define U_A         1       /*-   amps                                                                           -*/
#define U_F         2       /*-   f        {(TEXT *)"F",   (TEXT *)"F",      (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_H         3       /*-   h        {(TEXT *)"H",   (TEXT *)"H",      (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_S         4       /*-   s        {(TEXT *)"s",   (TEXT *)"s",      (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_S         4       /*-   sec                                                                            -*/
#define U_S         4       /*-   secs                                                                           -*/
#define U_V         5       /*-   v        {(TEXT *)"V",   (TEXT *)"V",      (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_V         5       /*-   volt                                                                           -*/
#define U_V         5       /*-   volts                                                                          -*/
#define U_DB        6       /*-   db       {(TEXT *)"dB",   (TEXT *)"dB",    (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_DG        7       /*-   dg       {(TEXT *)"deg",  (TEXT *)"deg",   (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_DG        7       /*-   deg                                                                            -*/
#define U_DG        7       /*-   dgr                                                                            -*/
#define U_FA        8       /*-   fa       {(TEXT *)"fA",   (TEXT *)"A",     (COUNT)-15,    (DOUBLE) 1.0e-15}    -*/
#define U_HZ        9       /*-   hz       {(TEXT *)"Hz",   (TEXT *)"Hz",    (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_KV        10      /*-   kv       {(TEXT *)"kV",   (TEXT *)"V",     (COUNT) 3,     (DOUBLE) 1.0e3}      -*/
#define U_MA        11      /*-   ma       {(TEXT *)"mA",   (TEXT *)"A",     (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_MF        12      /*-   mf       {(TEXT *)"mF",   (TEXT *)"F",     (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_MH        13      /*-   mh       {(TEXT *)"mH",   (TEXT *)"H",     (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_MM        14      /*-   mm       {(TEXT *)"mm",   (TEXT *)"m",     (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_MS        15      /*-   ms       {(TEXT *)"ms",   (TEXT *)"s",     (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_MV        16      /*-   mv       {(TEXT *)"mV",   (TEXT *)"V",     (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_MW        17      /*-   mw       {(TEXT *)"mW",   (TEXT *)"W",     (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_NA        18      /*-   na       {(TEXT *)"nA",   (TEXT *)"A",     (COUNT)-9,     (DOUBLE) 1.0e-9}     -*/
#define U_NF        19      /*-   nf       {(TEXT *)"nF",   (TEXT *)"F",     (COUNT)-9,     (DOUBLE) 1.0e-9}     -*/
#define U_NH        20      /*-   nh       {(TEXT *)"nH",   (TEXT *)"H",     (COUNT)-9,     (DOUBLE) 1.0e-9}     -*/
#define U_NS        21      /*-   ns       {(TEXT *)"ns",   (TEXT *)"s",     (COUNT)-9,     (DOUBLE) 1.0e-9}     -*/
#define U_NV        22      /*-   nv       {(TEXT *)"nV",   (TEXT *)"V",     (COUNT)-9,     (DOUBLE) 1.0e-9}     -*/
#define U_PA        23      /*-   pa       {(TEXT *)"pA",   (TEXT *)"A",     (COUNT)-12,    (DOUBLE) 1.0e-12}    -*/
#define U_PF        24      /*-   pf       {(TEXT *)"pF",   (TEXT *)"F",     (COUNT)-12,    (DOUBLE) 1.0e-12}    -*/
#define U_PS        25      /*-   ps       {(TEXT *)"ps",   (TEXT *)"s",     (COUNT)-12,    (DOUBLE) 1.0e-12}    -*/
#define U_UA        26      /*-   ua       {(TEXT *)"uA",   (TEXT *)"A",     (COUNT)-6,     (DOUBLE) 1.0e-6}     -*/
#define U_UF        27      /*-   uf       {(TEXT *)"uF",   (TEXT *)"F",     (COUNT)-6,     (DOUBLE) 1.0e-6}     -*/
#define U_UH        28      /*-   uh       {(TEXT *)"uH",   (TEXT *)"H",     (COUNT)-6,     (DOUBLE) 1.0e-6}     -*/
#define U_US        29      /*-   us       {(TEXT *)"us",   (TEXT *)"s",     (COUNT)-6,     (DOUBLE) 1.0e-6}     -*/
#define U_UV        30      /*-   uv       {(TEXT *)"uV",   (TEXT *)"V",     (COUNT)-6,     (DOUBLE) 1.0e-6}     -*/
#define U_UW        31      /*-   uw       {(TEXT *)"uW",   (TEXT *)"W",     (COUNT)-6,     (DOUBLE) 1.0e-6}     -*/
#define U_GHZ       32      /*-   ghz      {(TEXT *)"GHz",  (TEXT *)"Hz",    (COUNT) 9,     (DOUBLE) 1.0e9}      -*/
#define U_KHZ       33      /*-   khz      {(TEXT *)"kHz",  (TEXT *)"Hz",    (COUNT) 3,     (DOUBLE) 1.0e3}      -*/
#define U_LSB       34      /*-   lsb      {(TEXT *)"LSB",  (TEXT *)"LSB",   (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_MHZ       35      /*-   mhz      {(TEXT *)"MHz",  (TEXT *)"Hz",    (COUNT) 6,     (DOUBLE) 1.0e6}      -*/
#define U_OHM       36      /*-   ohm      {(TEXT *)"ohm",  (TEXT *)"ohm",   (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_OHM       36      /*-   ohms                                                                           -*/
#define U_PPM       37      /*-   ppm      {(TEXT *)"ppm",  (TEXT *)"ppm",   (COUNT)-6,     (DOUBLE) 1.0e-6}     -*/
#define U_RAD       38      /*-   rad      {(TEXT *)"rad",  (TEXT *)"rad",   (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_RPM       39      /*-   rpm      {(TEXT *)"rpm",  (TEXT *)"rpm",   (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_V_V       40      /*-   v_v      {(TEXT *)"V/V",  (TEXT *)"V/V",   (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_V_V       40      /*-   v/v                                                                            -*/
#define U_GOHM      41      /*-   gohm     {(TEXT *)"Gohm", (TEXT *)"ohm",   (COUNT) 9,     (DOUBLE) 1.0e9}      -*/
#define U_GOHM      41      /*-   gohms                                                                          -*/
#define U_KOHM      42      /*-   kohm     {(TEXT *)"kohm", (TEXT *)"ohm",   (COUNT) 3,     (DOUBLE) 1.0e3}      -*/
#define U_KOHM      42      /*-   kohms                                                                          -*/
#define U_MDGR      43      /*-   mdgr     {(TEXT *)"mdeg", (TEXT *)"deg",   (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_MDGR      43      /*-   mdeg                                                                           -*/
#define U_MM_S      44      /*-   mm_s     {(TEXT *)"mm/s", (TEXT *)"m/s",   (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_MM_S      44      /*-   mm/s                                                                           -*/
#define U_MM_S      44      /*-   mm_sec                                                                         -*/
#define U_MOHM      45      /*-   mohm     {(TEXT *)"Mohm", (TEXT *)"ohm",   (COUNT) 6,     (DOUBLE) 1.0e6}      -*/
#define U_MOHM      45      /*-   mohms                                                                          -*/
#define U_MRAD      46      /*-   mrad     {(TEXT *)"mrad", (TEXT *)"rad",   (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_TOHM      47      /*-   tohm     {(TEXT *)"Tohm", (TEXT *)"ohm",   (COUNT) 12,    (DOUBLE) 1.0e12}     -*/
#define U_TOHM      47      /*-   tohms                                                                          -*/
#define U_V_MS      48      /*-   v_ms     {(TEXT *)"V/ms", (TEXT *)"V/s",   (COUNT) 3,     (DOUBLE) 1.0e3}      -*/
#define U_V_MS      48      /*-   v/ms                                                                           -*/
#define U_V_MV      49      /*-   v_mv     {(TEXT *)"V/mV", (TEXT *)"V/V",   (COUNT) 3,     (DOUBLE) 1.0e3}      -*/
#define U_V_MV      49      /*-   v/mv                                                                           -*/
#define U_V_NS      50      /*-   v_ns     {(TEXT *)"V/ns", (TEXT *)"V/s",   (COUNT) 9,     (DOUBLE) 1.0e9}      -*/
#define U_V_NS      50      /*-   v/ns                                                                           -*/
#define U_V_US      51      /*-   v_us     {(TEXT *)"V/us", (TEXT *)"V/s",   (COUNT) 6,     (DOUBLE) 1.0e6}      -*/
#define U_V_US      51      /*-   v/us                                                                           -*/
#define U_V_SEC     52      /*-   v_sec    {(TEXT *)"V/s",  (TEXT *)"V/s",   (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_V_SEC     52      /*-   v/s                                                                            -*/
#define U_WATTS     53      /*-   watts    {(TEXT *)"W",    (TEXT *)"W",     (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_WATTS     53      /*-   w                                                                              -*/
#define U_UM_S      54      /*-   um_s     {(TEXT *)"um/s", (TEXT *)"m/s",   (COUNT)-6,     (DOUBLE) 1.0e-6}     -*/
#define U_UM_S      54      /*-   um_sec                                                                         -*/
#define U_UM        55      /*-   um       {(TEXT *)"um",   (TEXT *)"m",    (COUNT)-6,     (DOUBLE) 1.0e-6}     -*/
#define U_J         56      /*-   j        {(TEXT *)"j",    (TEXT *)"j",     (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_MJ        57      /*-   mj       {(TEXT *)"mj",   (TEXT *)"j",     (COUNT)-3,     (DOUBLE) 1.0e-3}     -*/
#define U_UJ        58      /*-   uj       {(TEXT *)"uj",   (TEXT *)"j",     (COUNT)-9,     (DOUBLE) 1.0e-6}     -*/
#define U_DBM       59      /*-   dbm      {(TEXT *)"dBm",  (TEXT *)"dBm",   (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_DBC       60      /*-   dbc      {(TEXT *)"dBc",  (TEXT *)"dBc",   (COUNT) 0,     (DOUBLE) 1.0}        -*/
#define U_PCT       61      /*-   pct      {(TEXT *)"pct",  (TEXT *)"pct",   (COUNT)-2,     (DOUBLE) 1.0e-2}     -*/
#define U_MILLIOHM  62      /*-   milliohm     {(TEXT *)"milliohm",   (TEXT *)"ohm",   (COUNT)-3,     (DOUBLE) 1.0e-3}      -*/
#define U_MILLIOHM  62      /*-   milliohms                                                                      -*/
			      
#define LAST_UNIT   U_MILLIOHM   
                                
/* unit info table structure */
typedef struct        /* element of unit info array declared in lex.c */
    {
    TEXT   *name;     /* unit name used for output functions */
    TEXT   *basename; /* base unit name used for IO.Scan */
    COUNT   exp;      /* exponent of ten */
    DOUBLE  scale;    /* scale factor (power of ten) */
    }
    UNIT_INFO;                   

#ifndef LEX_DEFS_H
typedef WORD UNIT_VAL;  /* unit identifier values */
#endif

#ifdef _LTX_PROTOTYPES

extern    UNIT_VAL unit_code 
    (
    const char *buff
    );
extern    DOUBLE unit_scale 
    (
    UNIT_VAL unit_val
    );
extern    TEXT *baseunit_text 
    (
    UNIT_VAL unit_val
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    UNIT_VAL unit_code ();
extern    COUNT unit_exp ();
extern    DOUBLE unit_scale ();
extern    TEXT *unit_text ();
extern    TEXT *baseunit_text ();


#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif
/***    end of units.h    ***/

