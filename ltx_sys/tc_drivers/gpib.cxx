/*
 *
 *  This source file is the property of LTX Corporation.
 *
 *           Copyright 1985, LTX Corporation
 *
 *  gpib.c - user gpib main file
 *
 *  Revision History :  (Most Recent First)
 *
 *  12-04-02 son        Alignment project: removed TCOS-related codes
 *  11-01-00 yam        Add new commands poll gpib adr
 *  08-12-99 cheil      Now using constant GPIB_DEFAULT_TIMEOUT to 
 *                      set gpib default timeout.
 *  05-14-92 FLB/wendy  Modified routine gpib to clear gpib_ds->gp_tout so that
 *                          this flag will now control the entire action packet
 *                          rather than each individual byte transfer.
 *  12-06-91    HCM     ANSI Conversion
 *  09-18-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  08-15-90    AMM     Changed ltx_std.h to new standard, added rrt.h to list
 *                      Removed globals and place into data space structure
 *                      Created gpib_init function, made dummy cookie handler gpib_ckdisp_dummy()
 *                      Modified functions to use data space variables
 */

#include  <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include	<sys/mman.h>
#include <fcntl.h>
#include "tcvme/tc_ioctl.h"

#ifdef LINUX_TARGET
#include <sys/ioctl.h> 
#endif

#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tm_types.h"
#include "include/gpib_cmds.h"
#include "include/gpib.h"
#include "include/rrt.h"
#include "include/status.h"
#include "include/tc_sts.h"
#include "include/tc_is_mem.h"
#include "include/tc_dbg_macros.h"
#include "include/tmid.h"
#include "include/tc_businit.ph"
#include "include/tc_delay.ph"

#include "include/is_mem.ph"
#include "include/tc_mm.h"
#include "include/tc_setdbg.ph"
#include "include/gpib_fct.ph" 
#include "include/gpib_global_data.ph"
#include "include/gpib.ph"
#include "include/tc_pr.h"

extern BOOL using_sim;
/* #ifdef SUN_TCOS */

//  #define LTX_static static /*static is defined in ltx_std.h as static and
//                                following files with something different.
//                                So gpib.c uses LTX_static*/
//  #undef static


//  #include <sys/types.h>
//  #include <sys/stat.h>
//  #include	<sys/mman.h>
//  #include <fcntl.h>
//  #include "tcvme/tc_ioctl.h"
//#else
#define LTX_static static /* Use ltx_std.h definition*/
//#endif

extern "C"
{
    typedef VOID (*GPIB_FPTR)(VOID);
}

/* static FUNCTIONS */

	VOID gpib_ckdisp_dummy(WORD cookie, DEV_ENT *dev);
	VOID gpib_apdisp(WORD *op, DEV_ENT *dev);
	LWORD *gp_read(DEV_ENT *dev);
LTX_static GPIB_FPTR gpib_func[] = 
    { 
        (GPIB_FPTR)NULL,
        (GPIB_FPTR)NULL,
        gp_dcl ,                /* 02 */
        gp_sdcl ,               /* 03 */
        gp_ren ,                /* 04 */
        gp_rdis ,               /* 05 */
        gp_trig ,               /* 06 */
        gp_unl_unt ,            /* 07 */
        gp_talk ,               /* 08 */
        gp_listen ,             /* 09 */
        gp_init ,               /* 0A */
        gp_timeout ,            /* 0B */
        gp_status ,             /* 0C */
	gp_read_state ,         /* 0D */
        gp_give ,               /* 0E */
	gp_addr ,               /* 0F */
        gp_poll                 /* 10 */
    } ;

// #ifdef SUN_TCOS
    int gpib_fd =0;  /* File handle to open A16D16 address space
                             when VME gpib board is in the system*/
    caddr_t gpib_map=NULL;
// #endif

#include "fusion_gpib.hxx"
GPIB gpib_bus;

/*-h- VOID gpib_init ( dev )
 *
 *      DEV_ENT *dev     - points to device entry of gpib to initialize
 *      
 *  Initialization routine of gpib driver.  Sets up dataspace,
 *  sets up device entry table and executes gp_init
 *  
 */
VOID gpib_init (DEV_ENT *dev)
    {
    BOOL tmid_ok = TRUE;
    //#ifdef SUN_TCOS
    BOOL found_it=NO;
    INT temp;
    //#endif    
#ifdef DEBUG_ON    
    if( debug_gpib )
        pr (P_LOG, ">>> %s initialization at base %lx <<<\n", 
				tmid_to_tmname( dev->tmid ), (LWORD)dev->base.bptr ) ;
#endif    


    //#if defined  SUN_TCOS
    if( !using_sim )
        {
    if (glbif_flag != GLBIF_YES)
        {
        /* This means we have an LBIF and are using the Motorola VME GPIB Card.
           Need to open up A16 address space in tc driver and map it into gpib_map
           so we can get at the VME GPIB Card.
           */
          
        gpib_fd = open("/dev/tc0", O_RDWR);
        if(gpib_fd == -1)
            {
            perror("From gpib_init: Open of /dev/tc0 failed.");
            }
        else
            {
            ioctl(gpib_fd,TCIOC_GET_DEVICE_TYPE, &temp);
            if(temp == IS_A16)
                found_it=TRUE;
            }
        if(found_it==NO)
            {
            gpib_fd = open("/dev/tc1", O_RDWR);
            if(gpib_fd == -1)
                {
                perror("Open of /dev/tc1 failed.");
                dev->flt_code = TC_GPIB_BAD_OPEN ;
                tmid_ok = FALSE;
                }
            else
                {
                ioctl(gpib_fd,TCIOC_GET_DEVICE_TYPE, &temp);            
                if(temp == IS_A16)
                    found_it=TRUE;
                }
            }
        if(found_it == YES)
            {
        	gpib_map = (char *) mmap( (caddr_t)0, 0x10000, PROT_WRITE | PROT_READ, MAP_SHARED, gpib_fd, 0x000000 );
#ifdef DEBUG_ON                
                pr(P_LOG, "gpib_map=%lx\n",(LWORD)gpib_map);
#endif                
        	if ( MAP_FAILED == gpib_map )
                {
        	    perror( "Map failed. " );
                dev->flt_code = TC_GPIB_BAD_OPEN ;
                tmid_ok = FALSE;
                }
            /* Add in the offset to the A16 address space for the GPIB Card.
               dev->base.bptr is set by TCIF from load tc_tm in
               sys_pwr_up file. Only want low 16 address bits
               */
            //???(LWORD)dev->base.bptr=((LWORD)dev->base.bptr & (LWORD) 0xffff) + (LWORD)gpib_map;
            dev->base.bptr=(WORD *)(((LWORD)dev->base.bptr & (LWORD) 0xffff) + (LWORD)gpib_map);

            if (!is_mem( &(((GPIB_REGS *)(dev->base.bptr))->port.gp_rd.status_0), WORD_RD))
                {
                tmid_ok = FALSE;
                dev->flt_code = TC_TM_NOT_PRESENT ;
#ifdef DEBUG_ON                
                if( debug_gpib )
                    pr (P_LOG,"    %s missing!\n", tmid_to_tmname(dev->tmid) ) ;
#endif                
                }
            else
                {
#ifdef DEBUG_ON                
                if( debug_gpib )
                    pr (P_LOG,"    %s exists.\n", tmid_to_tmname(dev->tmid) ) ;
#endif                
                }
            }
        }
        }
    //#endif
          

    if (tmid_ok == TRUE)
        {
            /***** allocate gpib data space *****/

        if( ! dev->data_space )  /* if not already allocated, do */
            {
            dev->data_space = (BYTE *)tcalloc ( sizeof (GPIB_DATA_SPACE), 1 ) ;
            }
    
        if( ! dev->data_space )  /* is there a data space now? */
            {
            dev->flt_code = TC_OUT_OF_MEMORY ;

            if( !using_sim )
                return;
            //#if ! defined( SUN_TCOS )
            dev->base.bptr = NULL;
            return;
            }
        //else  /* simulator must allocate mem for hardware registers */
        if( using_sim )
            {
            dev->base.bptr = (WORD *) tcalloc (sizeof(GPIB_REGS), 1);
#ifdef DEBUG_ON            
            if( debug_gpib )
                pr (P_LOG," %s sim base struct allocated at 0x%lx\n", 
                       tmid_to_tmname( dev->tmid ), (LWORD)dev->base.bptr);
#endif            
            //}
            if (! dev->base.bptr)
                {
                dev->flt_code = TC_OUT_OF_MEMORY ;
                return;
            //#endif
                }
            }
        //else
            {
            dev->ckdisp           = gpib_ckdisp_dummy ;  /* init rest of dev */
            dev->apdisp           = gpib_apdisp;
            dev->get_data         = gp_read ;
            dev->flt_code         = STS_OK ;

                /* setup ap globals needed by gp_init */
            gpib_ds = (GPIB_DATA_SPACE *) (dev->data_space) ;

            //#if defined (SUN_TCOS)
            if( !using_sim )
                {
	        if (glbif_flag == GLBIF_YES)	            
                gp_regs = (using_sim ? (GPIB_REGS *)GLBIF_GPIB0_BASE_SIM : (GPIB_REGS *)GLBIF_GPIB0_BASE_SUN_TCOS);	            
	        else
                gp_regs = (GPIB_REGS *) (dev->base.bptr) ;
                }
            else
                {
                //#endif
                gp_regs = (GPIB_REGS *) (dev->base.bptr) ;
                }
            gp_dev  = dev ;
            gp_ap   = NULL ;

            /* init data space variables             */
            /*     Why isn't this done in gp_init??? */
            gpib_ds->gp_time          = GPIB_DEFAULT_TIMEOUT ;
	        gpib_ds->gp_loops_to_wait = tc_loops_to_wait(gpib_ds->gp_time);
            gpib_ds->gp_tout          = NO ;
            gpib_ds->gp_last_data     = 0 ;
            gpib_ds->gp_buf_size      = 0 ;
            gpib_ds->gp_buffer.maxlen = 0 ;
            gpib_ds->gp_buffer.len    = 0 ;
            gpib_ds->gp_buffer.txt[0] = EOS ;
            gpib_ds->gp_st_size       = sizeof(GPIB_STATUS) ;
            gpib_ds->gp_stat.remote   = NO ;
            gpib_ds->gp_stat.timeout  = gpib_ds->gp_time ;
            gpib_ds->gp_stat.srq_pend = NO ;

            //#if defined (SUN_TCOS)
            if( !using_sim )
                gpib_bus.initialize();
            //#else
            else
                gp_init() ;  /* Call init cmd */
            //#endif
            }
        }
    }

/*-h- VOID gpib_ckdisp_dummy ( cookie, dev )
 *
 *      WORD    cookie   - cookie value
 *      DEV_ENT *dev     - points to device entry
 *      
 *  This routine is a temporary routine until global
 *  opcodes are implemented.  Its sole function is
 *  to alert the operator of the cookie value and the 
 *  device that was called.
 *
 */
	VOID gpib_ckdisp_dummy(WORD cookie, DEV_ENT *dev)
    {
#ifdef DEBUG_ON    
    if( debug_gpib ) 
        pr (P_LOG, "%s ignoring cookie 0x%04x", tmid_to_tmname (dev->tmid), cookie ) ;
#endif    
    }


/*-h- VOID gpib_apdisp ( op, dev )
 *
 *      WORD    *op      - points to action packet
 *      DEV_ENT *dev     - points to device entry
 *       
 *  Main dispatch routine of the gpib driver.  The opcode in the
 *  action packet indexes into the function pointer array
 *  containing the addresses of the gpib functions.
 *  
 *  The timeout is cleared upon entry so that when a timeout occurs, the remainder
 *  of the requested functions will automatically timeout also.
 */

	VOID gpib_apdisp(WORD *op, DEV_ENT *dev)
    {
    FAST WORD length;
    FAST WORD opcode;
    FAST WORD hd_idx_off;

    hd_idx_off = 0;/* used to adjust the index into gpib_func for "head" related cmds
                    * we could have just defined the gpib_func array to be larger 
                    * with the correct initialization instead
                    * this however was the developers original intent
                    */

    /* setup ap globals needed by gp_init */
    gpib_ds = (GPIB_DATA_SPACE *) (dev->data_space) ;
    gp_ap   = op ;    
    gp_dev  = dev ;
    length  = *gp_ap++ ;           
    gpib_ds->gp_tout = NO ;

    /* setup correct register addressing */
    //#if defined( SUN_TCOS )
    if( !using_sim )
        {
        if (glbif_flag == GLBIF_YES)
        {
        if ( *gp_ap > GP_MAX_SHARED_CMD )
            {
            hd_idx_off = GP_HEAD_CMD_CONV;
            
            gp_regs = (using_sim ? (GPIB_REGS *)GLBIF_GPIB1_BASE_SIM : (GPIB_REGS *)GLBIF_GPIB1_BASE_SUN_TCOS) ;
            }	  
        else
          {
            gp_regs = (using_sim ? (GPIB_REGS *)GLBIF_GPIB0_BASE_SIM : (GPIB_REGS *)GLBIF_GPIB0_BASE_SUN_TCOS) ;
          }

	}
        else
            gp_regs = (GPIB_REGS *) (dev->base.bptr) ;
        }
    //#endif
    else
        gp_regs = (GPIB_REGS *) (dev->base.bptr) ;
    
    /* Make sure that the port that gpib_bus uses is gp_regs->port
     * this is neccessary because the gp_init() still uses gp_regs - SPR:95470.
     * for PMOS, gp_init code was taken out by spr LTXun24142 - this code is
     * for "initialize gpib" cadence statement and should have not been taken out.
     * Note: SHOULDN'T use two different pointers (i.e. gp_regs and gpib_regs).
     * This caused the problem described in the above spr - when using user port
     * the gp_regs points to user port whereas gpib_regs still points to system port.
     */
    gpib_bus.set_regs(gp_regs) ;

#ifdef DEBUG_ON    
     if( debug_gpib )
        pr (P_LOG,"> gpib dispatching for tm %s\n", tmid_to_tmname (dev->tmid)) ;
#endif 

    while ( *gp_ap != GP_EOP )
        {
#ifdef DEBUG_ON        
         if( debug_gpib )
            pr (P_LOG,"> gpib: actual opcode %04x\n", *gp_ap) ;
#endif  

        if ( (opcode = *gp_ap++) > GP_MAX_OPCODE )
            return ;
        /* make sure that we don't go out of array bounds in the simulator for "head"
         * related cmds.  this is taken care of earlier for the tester
         */
        //#if ! defined( SUN_TCOS )
        if( using_sim )
            {
            if ( opcode > GP_MAX_SHARED_CMD )
                hd_idx_off = GP_HEAD_CMD_CONV;
            }
        //#endif

#ifdef DEBUG_ON        
         if( debug_gpib )
            pr (P_LOG,"> gpib: converted opcode %04x\n",(opcode - hd_idx_off) ) ;
#endif

        ( *gpib_func[(opcode - hd_idx_off)] )() ;
        
        }
    }
       

/*-h- LWORD *gp_read ()
 *
 *  Entry point for TC to read data from the user GPIB driver.
 *  Returns pointer to data length and data.
 */
	LWORD *gp_read(DEV_ENT *dev)
    {
    GPIB_DATA_SPACE *gpib_ds = (GPIB_DATA_SPACE *) (dev->data_space) ;

    if ( gpib_ds->gp_last_data == GP_STR_BUF )
        {
        gpib_ds->gp_buf_size = gpib_ds->gp_buffer.maxlen + 2 ;
        return ( &(gpib_ds->gp_buf_size) ) ;
        }
    else if ( gpib_ds->gp_last_data == GP_WORD_BUF )
        {
        return ( &(gpib_ds->gp_word_size ) ) ;        
        }
    else if ( gpib_ds->gp_last_data == GP_BIN_BUF )
        {
        return ( (LWORD *) Gpib_Bin_Dat_Buf_Ptr ) ;        
        }
    else
        return ( &(gpib_ds->gp_st_size) ) ;
    }











