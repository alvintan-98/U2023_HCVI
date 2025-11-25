/*
 *             Copyright 1985, LTX Corporation, Westwood, MA
 */
/* tc_businit.c -- contains the source code for the routine which
 *                 initializes the LBUS-EBUS-CBUS path to the TMs
 */
/*
 *  Revision History:
 *
 *  12-04-02    son     ALIGNMENT: removed TCOS-related codes
 *  07-22-02    ming    ALIGNMENT: Changed to use tc_msg.
 *  04-18-02    phu     Added CAST_OK to LWORD* pointer conversions.
 *  05-09-01    pssm    SPR LTXun16845 - increased GLBIF reset time in routine 'glbif_ebus_init'
 *  04-10-01    dlr     Modified glbif_ebus_init() for spr LTXun16358
 *  04-27-00    dlr     Disabled tc timeouts for AXMP 
 *  10-28-91    FLB     Converted code to be ANSI compliant.
 *  08-26-91    FLB     Added reset of all crates since it has been proven to be needed.
 *  08-01-91    FLB     Changed from including <ltx_std.h> to "include/ltx_std.h"
 *                          per latest standard.
 */
#include <stdio.h>

#include	<sys/types.h>
#include	<sys/stat.h>
#include	<sys/mman.h>
#include	<fcntl.h>
#include	<signal.h>
#include	<setjmp.h>

#undef	static				/* gets defined in mman.h */


#include "include/tc_businit.ph"
#include <sys/types.h>

#ifdef UNUSED_CADENCE
#ifdef LINUX_TARGET
#include "include/vme/VMEBridge.hxx"
static VMEBridge vme;
#endif
#endif // UNUSED_CADENCE

#define LBIF_MEM_CHECK   0x2DFC000
#define GLBIF_ID_REG     0xC0DEE02E
#define ID_PATTERN       0x6DB6
#define NEW_GLBIF_ID_REG 0xC0DEE02C
#define SECOND_GLBIF_ID  0x4141
#define VME_IRQ5_ENB     0xC0DE4032
#define VME_IRQ4_ENB     0xC0DE4030
#define DMA_INT_CTL      0xC0DE4048
#define EBUS_INT_CTL     0xC0DE4042

	/*	define some variables to use with Sun based TC	*/
BOOL cx_tester_flag =FALSE; /* Set if controlling Step tech CX tester*/ 
BOOL hss_device_present =FALSE; /* Set if hss board is present in the system */

 INT   vme_fd;    /* file handle to open the tcglbif or tclbif driver   */
 INT   vme32_fd;  /* file handle to open the vme32d32                 */
TEXT   *pVmeMap;         /* mmap pointer to mapped in VME space                     */
LCOUNT  pVmeOffset = 0;  /* offset to 'virtual' start of VME space, i.e. addr 0x0   */

	WORD 	glbif_flag = LBIF_YES;	/*	assume LBIF		  */
LWORD	end_tcos = 0x4C545858;	/*	the string "LTXX" */

BOOL run_ebus_tc_flag =FALSE; /* Set if controlling Step tech CX tester*/ 

                                     
static	jmp_buf	env;
static	int		saveMask;


WORD second_glbif_flag = NO;

/* To run tester without LBIF/GLBIF, need dummy_lbif, but it causes
 * problems in the simulator because the TCIF reads back lbif_regs.
 * RJN 99-11-22
 */
static LWORD dummy_lbif;

LWORD lbif_regs[MAX_LBIF_REGS];

LWORD lbif_registers[MAX_LBIF_REGS] =
{
  0xdfc000,                    /*   LBIF_BASE          */
  0xdc0000,                    /*   CC_GLOBAL_BASE     */
  0xd80000,                    /*   MULTICAST_BASE     */
  0xd00000,                    /*   GLOBAL_BASE        */
  0xc80000,                    /*   CC_BASE            */
  0xc00000,                    /*   TM_BASE            */
  0xd00008,                    /*   CC_RESET           */
  0xdc0002,                    /*   TM_WAKE_UP         */
  0xdc000e,                    /*   CC_CLEAR_NMI       */
  0xdfc00c,                    /*   LBIF_CABLE_MASK    */
  0xdfc00e,                    /*   LBIF_GPIB_WRITE    */
  0xdfc010,                    /*   LBIF_CL_BARB_ERR   */
  0xdfc012,                    /*   LBIF_CL_TOUT_ERR   */
  0xdfc014,                    /*   LBIF_SET_EBUS_CK   */
  0xdfc016,                    /*   LBIF_CLR_EBUS_CK   */
  0xdfc018,                    /*   LBIF_VCT_INT_POL   */
  0xdfc01a,                    /*   LBIF_VCT_INT_MSK   */
  0xdfc01c,                    /*   LBIF_EEP_ENA_CLK   */
  0xdfc01e,                    /*   LBIF_EEP_DATA      */
  0xdfc020,                    /*   LBIF_EBUS_CTL_CK   */
  0xdfc022,                    /*   LBIF_EBUS_DAT_CK   */
  0xdfc000,                    /*   LBIF_TO_TC_HI      */
  0xdfc002,                    /*   LBIF_TO_TC_LO      */
  0xdfc004,                    /*   LBIF_TO_TC_CNT     */
  0xdfc006,                    /*   LBIF_TO_TM_HI      */
  0xdfc008,                    /*   LBIF_TO_TM_LO      */
  0xdfc00a,                    /*   LBIF_TO_TM_CNT     */
  0xdfc006,                    /*   TC_EEPROM_READ     	-- THE REAL LBIF_STATUS REGISTER  */
  0xdfc01c,                    /*   LBIF_DMA_WD_CNT    */
  0xdfc020,                    /*   LBIF_STATUS        */
  0xdfc022,                    /*   LBIF_EB_CABLE_ST   */
  0xdfc010,                    /*   LBIF_EBIF1_U_CTL   */
  0xdfc012,                    /*   LBIF_EBIF1_U_DAT   */
  0xdfc014,                    /*   LBIF_EBIF1_L_CTL   */
  0xdfc016,                    /*   LBIF_EBIF1_L_DAT   */
  0xdfc018,                    /*   LBIF_EBIF2_U_CTL   */
  0xdfc01a,                    /*   LBIF_EBIF2_U_DAT   */
  0xdfc01c,                    /*   LBIF_EBIF2_L_CTL   */
  0xdfc01e,                    /*   LBIF_EBIF2_L_DAT   */
  0xdfc00e,                    /*   SGPIB              */
  0xdfc006,                    /*   SGP_INTR_BASE      */
  0xdfc81a,                    /*   SGP_CONTR_REG      */
  0xdfc81e,                    /*   SGP_EN_STB         */
  0xdfc024,                    /*   GLBIF_GPIB         */
  0xdfc024,                    /*   GLBIF_COUNTERS     */
  0xdfc024,                    /*   GLBIF_PHIF         */
  0xdfc024,                    /*   GLBIF_EBUS         */
  0xdfc024,                    /*   GLBIF_LBUS         */
  0xdfc024,                    /*   GLBIF_POWER        */
  0xdfc024,                    /*   GLBIF_DMA          */
  0xdfc024,                    /*   GLBIF_SA           */
  0xdfc024                     /*   GLBIF_COOLER       */
};

LWORD glbif_registers[MAX_LBIF_REGS] =
{
  0xc0dfc000,                    /*   LBIF_BASE          */
  0xc0dc0000,                    /*   CC_GLOBAL_BASE     */
  0xc0d80000,                    /*   MULTICAST_BASE     */
  0xc0d00000,                    /*   GLOBAL_BASE        */
  0xc0c80000,                    /*   CC_BASE            */
  0xc0c00000,                    /*   TM_BASE            */
  0xc0d00008,                    /*   CC_RESET           */
  0xc0dc0002,                    /*   TM_WAKE_UP         */
  0xc0dc000e,                    /*   CC_CLEAR_NMI       */
  0xc0de4018,                    /*   LBIF_CABLE_MASK    */
  0xc0de4024,                    /*   LBIF_GPIB_WRITE    */
  0xc0de4024,                    /*   LBIF_CL_BARB_ERR   */
  0xc0de4024,                    /*   LBIF_CL_TOUT_ERR   */
  0xc0dee042,                    /*   LBIF_SET_EBUS_CK   */
  0xc0dee046,                    /*   LBIF_CLR_EBUS_CK   */
  0xc0de4026,                    /*   LBIF_VCT_INT_POL   */
  0xc0de401a,                    /*   LBIF_VCT_INT_MSK   */
  0xc0de400c,                    /*   LBIF_EEP_ENA_CLK   */
  0xc0de402c,                    /*   LBIF_EEP_DATA      */
  0xc0dee03e,                    /*   LBIF_EBUS_CTL_CK   */
  0xc0dee03a,                    /*   LBIF_EBUS_DAT_CK   */
  0xc0de4024,                    /*   LBIF_TO_TC_HI      */
  0xc0de4024,                    /*   LBIF_TO_TC_LO      */
  0xc0de4024,                    /*   LBIF_TO_TC_CNT     */
  0xc0de402c,                    /*   LBIF_TO_TM_HI      */
  0xc0de4024,                    /*   LBIF_TO_TM_LO      */
  0xc0de4024,                    /*   LBIF_TO_TM_CNT     */
  0xc0de402c,                    /*   TC_EEPROM_READ     */
  0xc0de4024,                    /*   LBIF_DMA_WD_CNT    */
  0xc0de4024,                    /*   LBIF_STATUS        */
  0xc0de4032,                    /*   LBIF_EB_CABLE_ST   */
  0xc0dec010,                    /*   LBIF_EBIF1_U_CTL   */
  0xc0dec012,                    /*   LBIF_EBIF1_U_DAT   */
  0xc0dec014,                    /*   LBIF_EBIF1_L_CTL   */
  0xc0dec016,                    /*   LBIF_EBIF1_L_DAT   */
  0xc0de4024,                    /*   LBIF_EBIF2_U_CTL   */
  0xc0de4024,                    /*   LBIF_EBIF2_U_DAT   */
  0xc0de4024,                    /*   LBIF_EBIF2_L_CTL   */
  0xc0de4024,                    /*   LBIF_EBIF2_L_DAT   */
  0xc0de4024,                    /*   SGPIB              */
  0xc0de402c,                    /*   SGP_INTR_BASE      */
  0xc0de4024,                    /*   SGP_CONTR_REG      */
  0xc0de4024,                    /*   SGP_EN_STB         */
  0xc0de4012,                    /*   GLBIF_GPIB         */
  0xc0de4014,                    /*   GLBIF_COUNTERS     */
  0xc0de4016,                    /*   GLBIF_PHIF         */
  0xc0de4018,                    /*   GLBIF_EBUS         */
  0xc0de401a,                    /*   GLBIF_LBUS         */
  0xc0de401c,                    /*   GLBIF_POWER        */
  0xc0de402a,                    /*   GLBIF_DMA          */
  0xc0de4000,                    /*   GLBIF_SA           */
  0xc0de4002                     /*   GLBIF_COOLER       */
};

#ifdef UNUSED_CADENCE
/*-f- VOID ebus_init ()
 *
 *    Ebus_init performs the necessary tasks to set up the pathway
 *    between the TC and the TMs.
 */
VOID ebus_init ( VOID )
    {
	switch(glbif_flag)
		{
		default:
		case NO_LBIF: /*NO LBIF CARD FOUND*/
			pr (P_LOG,"**WARNING** glbif_flag is %d\n",glbif_flag);
			break;
		case LBIF_YES: /* LBIF*/
			lbif_ebus_init();
			break;
		case GLBIF_YES: /* GLBIF */
		   glbif_ebus_init();
			break;
		}
    }
#endif // UNUSED_CADENCE
