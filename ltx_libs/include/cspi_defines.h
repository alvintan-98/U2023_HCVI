/*  cspi_types.h    Contains type definitions for cspi_vp board.   
 *  
 *  CONFIDENTIAL and PROPRIETARY INFORMATION
 *  OF LTX CORPORATION, LTX PARK, WESTWOOD MA. 02090
 *
 *  Revision History:
 *  05/11/94    rjn     Created
 */

#ifndef CSPI_DEFINES_PH
#define CSPI_DEFINES_PH


#define MAXSC	48
#define MAXVSB	16
#define VP_ADD_FLOAT 1
#define SC_NUM 0
#define CM_BASE 0xffff0000
#define MASK32	 0x1ffffff
#define EXEC_BASE 0xfff82000
#define SC3_BOARD       0x01010100
#define   XLDEFFCB_K   128

#define HID_DEFAULT 0      /* Default host identification */

/* Direction of the DMA */
#define SC_TO_VME 0x00000000
#define SC_TO_HOST 0x00000000
#define VME_TO_SC 0x00000040
#define HOST_TO_SC 0x00000040
#define DIRECTION_BIT 0x00000040

/* sizes for A and B data windows */

#define WIN_64K          0x1
#define WIN_128K         0x2
#define WIN_256K         0x4
#define WIN_512K         0x8
#define WIN_1MB         0x10
#define WIN_2MB         0x20
#define WIN_4MB         0x40
#define WIN_8MB         0x80
#define WIN_16MB       0x100
#define WIN_32MB       0x200
#define WIN_64MB       0x400
#define WIN_128MB      0x800
#define WIN_256MB     0x1000

/* ************************************************************ */
/*                                                              */
/* IOBUFF_COUNT is the HARDWIRED number of elements in the      */
/* iobuff_info array. If the size of the array changes than     */
/* THIS MUST CHANGE                                             */
/*                                                              */
/* ************************************************************ */

#define IOBUFF_COUNT 4

  /* Macros for setting/clearing the CSR bits.  The argument bit is one
   * of the bit definitions (0-F) above. */
 
   /* Create the bit mask for a particular interrupt flag */
 
#define CSR_MASK(bit)    ( (unsigned long) ( 1 << bit ) )

/* SC3 csr definition - 128 bytes. */
  

#define SET_IPL(ipl) (1<<ipl)

 
#define SC4_CSR_OFFSET    0x01f80000     /* 31.5MB  */
#define CS_INT_FLAG   csr.lower

#define CLEAR_VME(bit)  ((0 << DATA_VME ) | bit )
#define SET_VME(bit)    ((1 << DATA_VME ) | bit )


#define DATA_WINA_VALID       0x5   /* Data window A valid flag     - bit 5  */
#define DATA_WINB_VALID       0x6   /* Data window B valid flag     - bit 6  */

#define A32      0x8

#define SC3_VME_ADDR    0xde000000

#endif /* CSPI_DEFINES_PH */

