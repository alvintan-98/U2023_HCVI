/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 *  include/cctm_conv.h  -- Conversion macros for crate/tm enable numbers
 *  
 *  assumes:
 *          include/head_util.h     -- for MAX_HEAD_NUM
 *
 *  Revision History:
 *
 *  98-05-19    ll      Added conditional compiling #ifndef CCTM_CONV_H
 *  96-10-22    gjr     Added  Head_To_TH_CC(hd) macro
 *  05-22-89    FLB     Definitions for MAX_CRATE_NUM, and TC_CRATE_NUM
 *                          moved from pwrup.h where MAX_CRATE_NUM was 15.
 *                          TH_CC_BASE was TH_BASE_NUM in pwrup.h where it was 15.
 *  05-18-89    FLB     Originated file while implementing MUXed Heads.
 */
/*
 *  A cctm (crate controller/tm enable) contains only the C (crate number) and 
 *  T (tm enable number) bits of the TM's base address shifted down into a single 
 *  word which yields the following format:
 *  
 *              0000 00CC CCCC TTTT
 *              
 *  Since there are 6 bits available to identify a crate the legal range of
 *  crate numbers is 0 through 63.  Note that 0 has been reserved to identify
 *  the TC's crate.
 *  
 *  Prior to 05-18-89 the test heads were identified as crates 16 and 17.  This
 *  is inflexible since there is no means of converting these numbers into TM
 *  base addresses for head-resident TMs, and it unnecessarily reserves real
 *  crate numbers for test heads.  Additionally, in order to properly determine
 *  the base address of a head-resident TM, three pieces of data are needed:
 *  head_number, clock_line, and enable_line.  The ranges for these are 0..7
 *  for the clock and enable lines, and 1..MAX_HEAD_NUM for head_number.  If a CCTM
 *  were to be created using the original scheme, then 4 bits would be available to
 *  encode a required 6 bits of information (clock_line and enable_line).
 *  In order to overcome this, a second encoding scheme is being added for TH_CCTM's
 *  which has the following format:
 *  
 *              100C CCCC 0KKK EEE0
 *              
 *  This has the advantage of having the HEAD NUMBER, CLOCK LINE and ENABLE LINE
 *  all encoded in the TH_CCTM.  The HEAD NUMBER will be encoded in what is considered
 *  the CRATE NUMBER making the range of crate numbers for TH CRATES 0x81 .. 0x9F
 *  for the system currently under design which allows for a maximum of 16 heads.
 *  The enable line number is left shifted one in order to optimize the code which
 *  will be required in the TC to convert this number into a base address.  Only the
 *  upper 8 bits will need to be masked off and the appropriate value added to what is
 *  left.  The methods of doing this are private to the TC and are being placed in
 *  rrt_conv.h at this time.
 */
 
 
#ifndef CCTM_CONV_H
#define CCTM_CONV_H

#define  MAX_CRATE_NUM  63  
#define  TC_CRATE_NUM    0

#define TH_CCTM_SHIFT    8
#define REAL_CCTM_SHIFT  4

                            /* Note that TH_CC_BASE must be greater than 
                             * MAX_CRATE_NUM while being small enough to prevent
                             * TH_CCTM_MASK from overflowing a word since a cctm
                             * is considered to be a word.
                             */
#define TH_CC_BASE      0x80
#define TH_CCTM_MASK    (TH_CC_BASE << TH_CCTM_SHIFT)

#define Is_TH_CCTM(cctm)            ( (cctm & TH_CCTM_MASK) ? YES : NO )
#define Is_TH_Crate(cc)             ( cc == TH_CC_HEAD_1 )

/* Pseudo crates - non-eepromed component 'crate' abstractions which hold drivers, 
 *                 gpib instruments, etc.  Used in inventory.
 */
    /* Note: This only look at a crate from synchro's point of view, if it's not
       synchro mainframe crate, it thinks it's pseudo, even for digital crates,
       extm crates.

       Another macro Is_Fusion_Pseudo_Crate is defined in pwrup_types.h, which test
       if a crate is really "pseudo"
    */
#define Is_Pseudo_Crate(cc)         ( (MAX_CRATE_NUM < (cc)) && \
                                      ( (cc) <= TH_CC_BASE ) )
#define Is_Real_Crate(cc)           ( (0 <= (cc)) && ((cc) <= MAX_CRATE_NUM) )
#define Is_Legal_Crate(cc)          ( Is_Real_Crate(cc) || Is_TH_Crate(cc) )

#define TH_CC_To_Head(cc)           ( (cc) - TH_CC_BASE )
#define TH_CC_HEAD_1                ( 1 + TH_CC_BASE )
    
#define CCTM_To_Crate(cctm)         ( Is_TH_CCTM(cctm)                              \
                                        ? TH_CCTM_To_CC(cctm)                       \
                                        : CCTM_To_CC(cctm)                          \
                                    )
#define TH_CCTM_To_CC(th_cctm)      ( ((th_cctm) & 0xffff) >> TH_CCTM_SHIFT )
#define CCTM_To_CC(cctm)            ( ((cctm) & 0x3ff) >> REAL_CCTM_SHIFT )

#define Built_CCTM(crate,tm_en)     ( Is_TH_Crate(crate)                            \
                                        ? (((crate) << TH_CCTM_SHIFT) | (tm_en))    \
                                        : (((crate) << REAL_CCTM_SHIFT) | (tm_en))  \
                                    )
#define TH_TM_Enable(cctm)          ( (cctm) & ( ~((~0) << TH_CCTM_SHIFT) ) )
#define CCTM_To_TM_EN(cctm)         ( (cctm) & ( ~((~0) << REAL_CCTM_SHIFT) ) )

#endif /* CCTM_CONV_H */
