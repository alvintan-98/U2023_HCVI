/*
 */

/***************************************************************
This file is not used in the build.  If changes are made to this 
file then this file must be copied to $ms/include.  jcp
**************************************************************/

/*  This enVision GLBIF driver will map only the registers that
    affect the PHIF, timer, board ID, and GPIB.
    */

#define GLBIF_VME_BASE_ADDRESS  0xC0DE0000
#define GLBIF_MAX_MMAPSIZE      0x1FFFF            /* only PHIF, timers, and GPIB */

#ifdef __STDC__
#define GLBIFIOC_ESIG      _IO  ('E', 1)                /* enable signal on intr */
#define GLBIFIOC_DSIG      _IO  ('E', 2)                /* disable signal on intr */
#define GLBIFIOC_RVEC      _IOR ('E', 3, int)           /* get interrupt vector  */
#else
#define GLBIFIOC_ESIG      _IO  (E, 1)                  /* enable signal on intr */
#define GLBIFIOC_DSIG      _IO  (E, 2)                  /* disable signal on intr */
#define GLBIFIOC_RVEC      _IOR (E, 3, int)             /* get interrupt vector  */
#endif /* __STDC__ */
