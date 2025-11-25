/*
 *  cspi_cmon.h
 *
 *  Copied from CSPI's cmon.h
 *
 *  Revision History:
 *
 *  09/22/94    rjn Created
 *
*/

#ifndef CSPI_CMON_PH
#define CSPI_CMON_PH

#define MASK32	 0x1ffffff
#define MASK64	 0x3ffffff
#define GREEN_LED  0X1F    /* SET and Cleared by SC3 */
#define YELLOW_LED 0X1E    /* SET and Cleared by SC3 */
#define RED_LED    0X1D    /* SET and Cleared by SC3 */

#define VME_CSR_OFFSET  0x26
#define VME_HSIG_CLEAR  0x27
#define VME_HSIG_ENABLE 0x3c
#define BITFIELD        0
#define DATAFIELD       5
/*
#define SET_CSR(bit)    ((uint_16) ((1 << DATAFIELD) | (bit << BITFIELD)))
#define CLEAR_CSR(bit)  ((uint_16) ((0 << DATAFIELD) | (bit << BITFIELD)))
*/
#define SET_CSR(bit)    ((unsigned short) ((1 << DATAFIELD) | (bit << BITFIELD)))
#define CLEAR_CSR(bit)  ((unsigned short) ((0 << DATAFIELD) | (bit << BITFIELD)))


#define ENABLE_HGLOBAL  0xf
#define ENABLE_HI0      0x8
#define INTFLAG_HI0     0x1

#define MAXVSB	16
#define MAXSC	48




/***********************************************\
*	 SC3 macros and structures		*
\***********************************************/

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

/* address modifiers */

#define A32      0x8
#define A16      0x28
#define A24      0x38
 
#define PRIV     0x04
#define NON_PRIV 0x00

/* SC3 csr definition - 128 bytes. */
 
 
#define SC4_CSR_OFFSET    0x01f80000     /* 31.5MB  */
#define SC4_IOCON_OFFSET  0x00001000  /* 4KB */
#define CS_INT_ENABLE csr.lower
#define CS_INT_FLAG   csr.lower
#define CS_XL_FLAG    csr.upper
#define BOARD_TYPE_MASK 0x7
#define SC3             0x03
#define SC4             0x04
#define CS_IDENT      ident.lower
/*****************************************************************************\
* SC4's VP installed register.  Identifies which vector processors are        *
* installed on the board and their type (XL or non XL).                       *
\*****************************************************************************/
#define VP0             0x00      /* VP0 identifier   */
#define VP1             0x01      /* VP1 identifier   */
#define VP2             0x02      /* VP2 identifier   */
#define VP3             0x03      /* VP3 identifier   */

#define VP_PRESENT_MSK(vp)  ( 1 << (2*vp) )
#define VP_XL_MSK(vp)       ( 1 << (2*vp +1) )


 
 
 
 
#define SET_IPL(ipl) (1<<ipl)
#define NOT_SC2XL              0X1C    /* set by hardware configuration */
#define TWO_PROCESSORS         0X16
#define DATA_WINA_VALID       0x5   /* Data window A valid flag     - bit 5  */
#define DATA_WINB_VALID       0x6   /* Data window B valid flag     - bit 6  */
#define VME_IOCON_WIN_VALID   0x20  /* IO control window valid bit  - bit 16 */
#define DATA_VME                 4         /* shift data 4 places for VME CSR */

  /* Macros for setting/clearing the CSR bits.  The argument bit is one
   * of the bit definitions (0-F) above. */
 
#define SET_VME(bit)    ((1 << DATA_VME ) | bit )
#define CLEAR_VME(bit)  ((0 << DATA_VME ) | bit )
 
   /* Create the bit mask for a particular interrupt flag */
 
#define CSR_MASK(bit)    ( (unsigned long) ( 1 << bit ) )
 
/* Macros to define board type
+----------------------------------------------------------------+
| processor type | CSPI board type | independent |  slaves       |
+----------------------------------------------------------------+
31             24| 23            16|15          8|7             0
*/

#define SC1_BOARD       0x00000100
#define SC2_BOARD       0x00000100
#define SC2XL_BOARD     0x00000101
#define SC3_BOARD       0x01010100
#define SC3XL_BOARD     0x01010101
#define SC3TC_BOARD     0x01020101
#define SC4_BOARD       0x00100100
#define SC4XL_BOARD     0x00100101



#endif /* CSPI_CMON_PH */

