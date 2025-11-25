/*
 *
 *  This source file is the property of LTX Corporation.
 *
 *          Copyright 1985, LTX Corporation
 *
 *
 *  gpib_fct.c - GPIB functions.
 *
 *  Revision History
 *
 *  02-12-04  son       Alignment project: removed TCOS-related codes
 *  02-04-11  phud      Fixed suspicious casts for alignment project.
 *  00-09-20  jjl       Changed gp_listen()to set/clear hold offs modes for listening SPRun12449                    
 *  11-01-00  yam       Add new command poll gpib adr
 *  10-21-92  blk       remove Wendy's change
 *  05-14-92  FLB/wendy Changed setup of gp_time to use scale down the time so that
 *                          the loops would be more accurate.
 *  12-06-91    HCM     ANSI Conversion
 *  12-17-90    AMM     Added delays between device clears, since this can not handled
 *                          at the Cadence level.
 *  09-18-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  08-16-90    AMM     Changed global variables to GPIB_DATA_SPACE structure
 *                          members.
 *
 */

#include    "include/ltx_std.h"
#include    "include/gpib.h"
#include    "include/gpib_cmds.h"
#include    "include/tc_is_mem.h"
#include    "include/tc_dbg_macros.h"
#include    "include/tc_businit.ph" 
#include    "include/tmid.h"
#include    "include/tc_delay.ph"

#include    "include/is_mem.ph" 
#include    "include/tc_setdbg.ph"
#include    "include/gpib_global_data.ph"  
#include    "include/gpib_lib.ph"
#include    "include/gpib_fct.ph"
#include    "include/tc_timer_lib.ph"
#include    "include/tc_mm.h"
#include    "include/tc_pr.h"
#include    "include/align.hxx"

extern BOOL using_sim; //global flag
/* #ifdef SUN_TCOS */
#include "fusion_gpib.hxx"

unsigned short address_list[GP_EOL];
/* #endif */

/* Binary listen buffer size (in bytes)... */
static unsigned int Gpib_mem_alloc_current_size = 0;


/*-h- BOOL gp_bin_buffer_alloc_ok( LWORD num_bytes_req )
 *
 * Alloc memory for the binary listen. Will only realloc if     
 * the current memory buffer is to small for the requested
 * number of bytes.
 *
 * Returns : TRUE     alloc/realloc is OK
 *         : FALSE    could not alloc/realloc 
 */
BOOL gp_bin_buffer_alloc_ok( LWORD num_bytes_req )
{
    TEXT   *realloc_ptr;
    BOOL    ret_val;


    if (( NULL == Gpib_Bin_Dat_Buf_Ptr ) ||
        ( Gpib_mem_alloc_current_size < num_bytes_req ))
        {
        /* Do the alloc/re-alloc...
         */
        realloc_ptr = (TEXT *) tc_realloc( Gpib_Bin_Dat_Buf_Ptr, num_bytes_req );

        if ( NULL == realloc_ptr )
            {
            /* Bad alloc/re-alloc, free previous memory to prevent leaks... 
             */
            ret_val                     = FALSE;
            Gpib_mem_alloc_current_size = 0;

            if ( NULL != Gpib_Bin_Dat_Buf_Ptr )
                {
                 tcfree( Gpib_Bin_Dat_Buf_Ptr );
                }
            }
        else
            {
            ret_val                     = TRUE;
            Gpib_mem_alloc_current_size = num_bytes_req;
            }

        Gpib_Bin_Dat_Buf_Ptr = realloc_ptr;
        }
    else
        {
        /* No change, memory size OK as is...
         */
        ret_val = TRUE;
        }

    if ( TRUE == ret_val )
        {
        /* Clear/erase previous GPIB data from the buffer...
         */
        memset ( Gpib_Bin_Dat_Buf_Ptr, '\0', Gpib_mem_alloc_current_size );
        }

    return (ret_val);
}


/********************************************************************
 *                        ENABLE GPIB                               *
 ********************************************************************
 */

/*-f- VOID gp_init ()
 *     
 *  Initialize GPIB.
 */

VOID gp_init ( VOID )
{

    if( using_sim )
    {
        gp_regs->vm_reg.ctrl_reset = YES ;
        gp_command ( SWRST ) ;
        gp_regs->port.gp_wr.mask_0 = 0 ;
        gp_regs->port.gp_wr.mask_1 = 0 ;
        gp_command ( SWRSTC ) ;

        gp_command ( IFC ) ;
        gp_delay ( 15 ) ;
        gp_command ( IFCC ) ;
    }
    else
        gpib_bus.init_hardware ();
  return ;
}
  

/*-p-
 ********************************************************************
 *                         GPIB STATUS                              *
 ********************************************************************
 */
    
                          
/*-f- VOID gp_status ()
 *
 *  GPIB status.
 */

VOID gp_status ( VOID )
{                                     
    
    gpib_ds->gp_stat.srq_pend = NO ;
    gpib_ds->gp_st_size = sizeof(GPIB_STATUS) ;
    gpib_ds->gp_last_data = GP_STAT ;
    return ;
}
 

/*-p-
 ********************************************************************
 *                        SET GPIB TIMEOUT                          *
 ********************************************************************
 */


/*-f- VOID gp_timeout ()
 *
 *  Set waiting time for completion of byte transfer.
 */

VOID gp_timeout ( VOID )
{
    FLOAT   tv ;
                      
    tv = alignGetFloat( gp_ap );

    if ( tv < GP_MIN_TIME )
      {
        tv = GP_MIN_TIME ;
      }

    /* #ifndef SUN_TCOS */
    if( using_sim )
        {
        gpib_ds->gp_stat.timeout = tv ;
        gpib_ds->gp_time = tv ; 
	gpib_ds->gp_loops_to_wait = tc_loops_to_wait(gpib_ds->gp_time);
        gp_ap += 2 ;
        }
    /* #else */
    else
        {
        gpib_bus.set_timeout ( tv * 1000.0 );   // tv is in sec ->convert to msec b4 passing

        gpib_ds->gp_stat.timeout = tv ;

        gp_ap += 2 ;
        }
    /* #endif */ /** SUN_TCOS **/

    return ;
}


/*-p-
 ********************************************************************
 *                  SYSTEM CONTROLLER COMMANDS                      *
 ********************************************************************
 */


/*-f- VOID gp_ren ()
 *                   
 *  Remote enable.
 */

VOID gp_ren ( VOID )
{

/* #ifndef SUN_TCOS */
    if( using_sim )
        {
        gp_command ( REN ) ;
        }
    /* #else */
    else
        {
        gpib_bus.remote_enable ( TRUE );
        }
    /* #endif */

    gpib_ds->gp_stat.remote = YES ;

    return ;
}


/*-f- VOID gp_rdis () 
 *         
 *  Disable remote.
 */

VOID gp_rdis ( VOID )
{
/* #ifndef SUN_TCOS */
    if( using_sim )
        {
        gp_command ( RDIS ) ;
        }
    /* #else */
    else
        {
        gpib_bus.remote_enable ( FALSE );
        }
    /* #endif */

    gpib_ds->gp_stat.remote = NO ;

    return ;
}

/*-h- VOID gp_give ()
 *      
 *  Give control to device.
 */

VOID gp_give ( VOID )
{                               
/* #ifndef TC_SUNOS */  /* misspelling here? SUN_TCOS instead? */
    BYTE status = GPIB_STS_OK;
    BYTE ap_val;

    if( using_sim )
        {
    if (GPIB_STS_OK == status) status = gp_unl_unt_sts() ;
    
    gp_command ( LON ) ;

    ap_val = (BYTE)*gp_ap++;
    if (GPIB_STS_OK == status) gp_device ( TALK, ap_val ) ;
    
    gp_command ( TCT ) ;
        }

    /* #else */
    else
        {

    address_list[0] = *gp_ap++;
    
    gpib_bus.give( address_list[0] );
        }

    /* #endif */

    return ;
}

/*-h- VOID gp_read_state ()
 *      
 *  Read device state.
 */

VOID gp_read_state ( VOID )
{                               
    FAST STRING *str;
    WORD addr;
    
    
    /* #ifndef SUN_TCOS */
    if( using_sim )
        {
    addr = gp_regs->port.gp_rd.addr;
    gp_regs->port.gp_wr.aux_cmd = CLEAR_PAGE_IN;
    
    str = &gpib_ds->gp_buffer ;  
    strcpy( str->txt, "" ) ;     /* clear out string buffer */
    

    if( gp_regs->port.gp_rd.addr_status & TLK_STATE )
	strcpy( str->txt, "talker" ) ;     /* Test head is talker */

    else if( gp_regs->port.gp_rd.addr_status & LIS_STATE )
	strcpy( str->txt, "listener" ) ;     /* Test head is listener */

    else
	strcpy( str->txt, "controller" ) ;     /* Test head is controller in charge */
    
    str->len = str->maxlen = strlen( str->txt ) ;	

    gpib_ds->gp_last_data = GP_STR_BUF ;
        }
    /* #else */
    else
        {
    str = &gpib_ds->gp_buffer ;  

    gpib_bus.read_state ( str->txt );

    str->len = str->maxlen = strlen( str->txt ) ;
        }
    /* #endif */

    return ;
}

/*-h- VOID gp_addr ()
 *      
 *  Set GPIB address.
 */

VOID gp_addr ( VOID )
{
    WORD    addr;

    addr = *gp_ap;
     
    /* #if defined (SUN_TCOS) */
    if( !using_sim )
        {
        address_list[0] = *gp_ap;

        gpib_bus.setup_address ( address_list[0] );
        }
    /* #endif */
    
    return ;
}

/*-p-
 ********************************************************************
 *                     MULTILINE INTERFACE COMMANDS                 *
 ********************************************************************
 */


/*-f- VOID gp_dcl () 
 *
 *  Universal device clear.
 */

VOID gp_dcl ( VOID )
{
/* #ifndef SUN_TCOS */
    if( using_sim )
        {
    gp_put_byte ( DCL, FALSE ) ;
    gp_delay( 15 ) ;
        }
    /* #else */
    else
        {
    gpib_bus.device_clear();
        }
    /* #endif */

    return ;
}



/*-h- VOID gp_sdcl ()
 *                 
 *  Select device clear.
 */

VOID gp_sdcl ( VOID )
{                      
/* #ifndef SUN_TCOS */

    BYTE status = GPIB_STS_OK;
    BYTE ap_val;
    int index = 0;
    
    if( using_sim )
        {
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNL, FALSE ) ;
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNT, FALSE ) ;

    /*    if (GPIB_STS_OK == status) */
        {
        while ( *gp_ap != GP_EOL )
            {
            ap_val = (BYTE)*gp_ap++;
            if (GPIB_STS_OK == status) gp_device ( LISTEN, ap_val ) ;
            }
        gp_ap++ ;
        }

    if (GPIB_STS_OK == status) status = gp_put_byte ( SDCL, FALSE ) ;
    if (GPIB_STS_OK == status) gp_delay( 15 ) ;
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNL, FALSE ) ;
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNT, FALSE ) ;
        }

    /* #else */
    else
        {
    while ( GP_EOL != *gp_ap )
      {
        address_list[index++] = *gp_ap++;
      }
    address_list[index] = *gp_ap++;

    
    gpib_bus.device_clear( address_list );
        }

    /* #endif */
    return ;
}




/*-h- VOID gp_trig ()
 *   
 *  Trigger devices.
 */

VOID gp_trig ( VOID )
{
/* #ifndef SUN_TCOS */

    BYTE status = GPIB_STS_OK;
    BYTE ap_val;
    int index = 0;

    if( using_sim )
        {
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNL, FALSE ) ;
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNT, FALSE ) ;

    while ( *gp_ap != GP_EOL )
        {
        ap_val = (BYTE)*gp_ap++;
        if (GPIB_STS_OK == status) gp_device ( LISTEN, ap_val ) ;
        }
    gp_ap++ ;

    if (GPIB_STS_OK == status) status = gp_put_byte ( GET, FALSE ) ;                             
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNL, FALSE ) ;
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNT, FALSE ) ;
        }

    /* #else */
    else
        {

    while ( GP_EOL != *gp_ap )
      {
        address_list[index++] = *gp_ap++;
      }
    address_list[index] = *gp_ap++;

    gpib_bus.trigger ( address_list );
        }

    /* #endif */

    return ;
}


/*-h- BYTE gp_unl_unt_sts ()
 *     
 *  Unlisten / untalk.
 */

BYTE gp_unl_unt_sts ( VOID ) 
{
    BYTE status = GPIB_STS_OK;

    /* #ifndef SUN_TCOS */
    if( using_sim )
        {
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNL, FALSE ) ;
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNT, FALSE ) ;
        }

    /* #else */
    else
        {
    gpib_bus.unl_unt();
        }
    /* #endif */

    return(status) ;
}


/*-h- VOID gp_unl_unt ()
 *     
 *  Unlisten / untalk.
 */

VOID gp_unl_unt ( VOID ) 
{

/* #ifndef SUN_TCOS */
    BYTE status = GPIB_STS_OK;

    if( using_sim )
        {
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNL, FALSE ) ;
    if (GPIB_STS_OK == status) status = gp_put_byte ( UNT, FALSE ) ;
        }

    /* #else */
    else
        {
    gpib_bus.unl_unt();
        }
    /* #endif */

    return ;
}


/*-p-
 *********************************************************************
 *                       DATA TRANSFER FUNCTIONS                     *
 *********************************************************************
 */


/*-f- VOID gp_talk () 
 *     
 *  Talk to device(s).
 *
 *SYN:USR: gpib talk to adr <wexpr> with binary data ...
 *SYN:USR:
 *SYN:USR:     ... |<farray>| [upto <lexpr> bytes] |[end]|
 *SYN:USR:         |<larray>|         
 *SYN:USR:         |<warray>|  
 *SYN:USR:
 *SYN:USR:
 */

VOID gp_talk ( VOID )
{                                 
/* #ifndef SUN_TCOS */
    BYTE status = GPIB_STS_OK;
    BYTE ap_val;
    FAST STRING *str = NULL;
    FAST LWORD  n ;
    BOOL        eoi ;
    WORD        index     = 0 ;
    LWORD       data_len  = 0 ;
    TEXT        *data_ptr = NULL ;
    BOOL        str_flag  = TRUE;
    WORD        flag;

    if( using_sim )
        {
    if (GPIB_STS_OK == status) status = gp_unl_unt_sts();

    while ( *gp_ap != GP_EOL )
        {
        ap_val = (BYTE)*gp_ap++;
        if (GPIB_STS_OK == status) gp_device ( LISTEN, ap_val ) ;
        }
    gp_ap++ ;/* incr past GP_EOL */
        }
    /* #else */
    else
        {

    while ( *gp_ap != GP_EOL )
      {
        address_list[index++] = (unsigned short) *gp_ap++;
      }
    address_list[index] = *gp_ap++;
        }
    
    /* #endif */

    /* #ifdef SUN_TCOS */
    /* RJN- Wait .1msec after sending LISTEN address before going on, otherwise
     * we could end up taking the chip out of controller mode (see GTS below)
     * while the LISTEN address was on the bus.
     *
     * I would like to poll the BO bit in ISR0 waiting until it was sent,
     * but that would reset the BO bit in the process. Then when gp_put_byte
     * was called from gp_send_string, it would time out because it would find
     * BO reset.
     *
     * I'm "guessing" that .1 ms is enough time to send a character.
     *
     * Apparently this was not a problem in the TC, but since we are
     * having intermittent problems that seem to be timing related in the SUN_TC,
     * I am adding the wait for the SUN_TC only. I will not effect current
     * test program execution time.
     */
//    sec_w(.0001);
    /* #endif */

    /* #ifndef SUN_TCOS */
    if( using_sim )
        {
    gp_command ( TON ) ;
    gp_command ( GTS ) ;
    
    gp_send_string (status) ;
    
    gp_command ( TCA ) ;
    gp_command ( TONC ) ;

    if (GPIB_STS_OK == status) gp_unl_unt();
        }

    /* #else */
    else
        {

    flag = *gp_ap++;

    if ( GP_BIN_TALK == flag )
      {
        flag     = *gp_ap++;
        str_flag = FALSE;
      }

    /* Passed by reference --- REFERENCE (1) */
    if ( flag )
      {
        if ( TRUE == str_flag )
          {
            /* string talk... */
            str    = (STRING *)alignGetLong( (unsigned int *)gp_ap );
            gp_ap += 2 ;
          }
        else
          {
            /* binary talk... */
            data_len = alignGetLong ( (unsigned int *)gp_ap );
            gp_ap   += 2;

            data_ptr = (TEXT *)alignGetLong( (unsigned int *)gp_ap );
            gp_ap   += 2;
          }
      }

    /* Passed in action packet --- IMMEDIATE (0) */
    else
      {
        if ( TRUE == str_flag )
          {
            /* string talk... */
            str    = (STRING *)gp_ap ;
            gp_ap += ( str->maxlen + 1 ) / 2 + 1 ;
          }
        else
          {
            /* binary talk... */
            data_len = alignGetLong ( (unsigned int *)gp_ap );
            gp_ap   += 2;

            data_ptr = (TEXT *)gp_ap;
            gp_ap   += data_len;
          }
      }

    /* With END */
    eoi = ( *gp_ap++ ) ? TRUE : FALSE;

    if ( 0 && debug_gpib )
      {
        int index=0;

        pr (P_LOG, "gpib address : " );
        while ( address_list[index] != GP_EOL )
          {
            pr (P_LOG,"%d ", address_list[index++]);
          }
        pr (P_LOG,"\n");
        pr (P_LOG,"gpib data     : %s\n", str->txt);
        pr (P_LOG,"gpib data len : %d\n", str->len);
      }

    if ( TRUE == str_flag )
      {
        gpib_bus.talk ( address_list, str->txt, str->len, eoi );
      }
    else
      {
        gpib_bus.talk ( address_list, data_ptr, data_len, eoi );
      }
        }
    /* #endif */

    return ;
}
            

/*-h- VOID gp_listen ()
 *      
 *  Listen to device.
 *
 *SYN:USR:
 *SYN:USR: gpib listen to adr <wexpr> with binary data ...
 *SYN:USR:
 *SYN:USR:     ... for <lexpr> bytes into |<farray>| unlisten |on |
 *SYN:USR:                                |<larray>|          |off|
 *SYN:USR:                                |<warray>|  
 *SYN:USR:
 *SYN:USR:
 *SYN:USR: gpib listen to adr <wexpr> with binary data ...
 *SYN:USR:
 *SYN:USR:     ... until |char <strvar>| into |<farray>| unlisten |on |
 *SYN:USR:               |end          |      |<larray>|          |off|
 *SYN:USR:                                    |<warray>|  
 *SYN:USR: 
 *SYN:USR: 
 */

VOID gp_listen ( VOID )
{                               
    int  bin_unlisten_flag = TRUE;
    BYTE ap_val;

    /* #ifndef SUN_TCOS */

    if( using_sim )
        {
    BYTE status = GPIB_STS_OK;

    if (GPIB_STS_OK == status) status = gp_unl_unt_sts();

    gp_command ( HDFA ); /* set a holdoff mode */
    gp_command ( RHDF ); /* release any pre-existing holdoff */
    gp_command ( LON ) ;
    
    ap_val = (BYTE)*gp_ap++;
    if (GPIB_STS_OK == status) gp_device ( TALK, ap_val ) ;
    
    gp_command ( GTS ) ;
    
    bin_unlisten_flag = gp_get_string (status) ;
    
    gp_command ( TCA ) ;
    gp_command ( LONC ) ;
    gp_command ( HDFAC ); /* clear the holdoff mode */  
    
    

  if (FALSE != bin_unlisten_flag)
      {
      if (GPIB_STS_OK == status) status = gp_unl_unt_sts();  
      }

  gpib_ds->gp_last_data = GP_STR_BUF ;
  return;
        }

    /* #else */

  unsigned short address = *gp_ap++;
  unsigned int  byte_count  = MAX_STR_LEN;
  unsigned int  total_bytes_read = 0;
  STRING         *str;
  STRING         *search;
  ListenFlag     listen_flag = ListenFlagEOI;
  char           eos_char = '\0';
  int            eoi_flag;
  int            status;
  int            bin_flag = FALSE;
  char           *bin_data_ptr;
  unsigned int  *lw_ptr;


  str = &gpib_ds->gp_buffer;
  memset ( str->txt, '\0', MAX_STR_LEN );
  str->len = str->maxlen = 0;

  switch ( *gp_ap ++ )
    {
    case DEFAULT:
    case EOI_FLAG:
      listen_flag = ListenFlagEOI;
      bin_flag = FALSE;
      break;

    case EOS_CHARACTER:
      listen_flag = ListenFlagEndChar; 
      search = (STRING *)gp_ap ;
      gp_ap += 2 ;
      eos_char = search->txt[0] ;
      bin_flag = FALSE;
      break;

    case COUNT_BYTES:
      listen_flag = ListenFlagFixedSize; 
      byte_count = *gp_ap++;
      bin_flag = FALSE;
      break;

    case BIN_EOI_FLAG:
      listen_flag       = ListenFlagEOI;
      byte_count        = alignGetLong ( (unsigned int *)gp_ap );
      gp_ap            += 2 ;
      bin_unlisten_flag = *gp_ap++;
      bin_flag          = TRUE;
      break;

    case BIN_EOS_CHARACTER:
      listen_flag       = ListenFlagEndChar; 
      search            = (STRING *)gp_ap ;
      gp_ap            += 2;
      eos_char          = search->txt[0];

      byte_count        = alignGetLong ( (unsigned int *)gp_ap );
      gp_ap            += 2 ;
      bin_unlisten_flag = *gp_ap++;
      bin_flag          = TRUE;
      break;

    case BIN_COUNT_BYTES:
      listen_flag       = ListenFlagFixedSize; 
      byte_count        = alignGetLong ( (unsigned int *)gp_ap );
      gp_ap            += 2 ;
      bin_unlisten_flag = *gp_ap++;
      bin_flag          = TRUE;
      break;

    default:
      listen_flag       = ListenFlagEOI;
      bin_flag          = FALSE;
      bin_unlisten_flag = TRUE;
    }

//  gp_command ( HDFA ); /* set a holdoff mode */
//  gp_command ( RHDF ); /* release any pre-existing holdoff */

  if ( 0 && debug_gpib )
    {
      pr (P_LOG,"address : %d\n", address);
      pr (P_LOG,"byte count : %ld\n", byte_count);
      pr (P_LOG,"listen_flag : %d\n", listen_flag);
      pr (P_LOG,"eos_char : '%c'\n", eos_char);
    }

  if ( TRUE == bin_flag )
      {
      if ( TRUE == gp_bin_buffer_alloc_ok(byte_count) )
          {
          /* LED requires the data in buffer to be in the format: 
           * LWORD length, TEXT data1, TEXT data2, ... , TEXT data_end
           */ 
          bin_data_ptr = Gpib_Bin_Dat_Buf_Ptr + sizeof(LWORD);
          lw_ptr       = (LWORD *) Gpib_Bin_Dat_Buf_Ptr;

          gpib_ds->gp_last_data = GP_BIN_BUF;

          if (FALSE == bin_unlisten_flag)
              {
              status = gpib_bus.listen( address, 
                                        bin_data_ptr, 
                                        byte_count,  
                                        &eoi_flag, 
                                        listen_flag, 
                                        &total_bytes_read,
                                        eos_char ); 
              }
          else
              {
              status = gpib_bus.listen_complete( address, 
                                                 bin_data_ptr, 
                                                 byte_count,  
                                                 &eoi_flag, 
                                                 listen_flag, 
                                                 &total_bytes_read,
                                                 eos_char ); 
              }

          *lw_ptr = total_bytes_read;
          }
      else
          {
          /*  Use string buffer to indicate the error (zero length, no data)...
           */   
          gpib_ds->gp_last_data = GP_STR_BUF;
          }
      }
  else
      {
      status = gpib_bus.listen_complete ( address, str->txt, byte_count,  
                                          &eoi_flag, listen_flag, &total_bytes_read, eos_char ); 

      gpib_ds->gp_last_data = GP_STR_BUF;
      str->len = str->maxlen = total_bytes_read;
      }  

  if ( debug_gpib )
    {
      //      pr (P_LOG,"the string green: '%s'\n", str->txt);
      pr (P_LOG,"total bytes read : %ld\n", total_bytes_read);
      //      pr (P_LOG,"eoi flag : %s\n", (eoi_flag) ? "true" : "false");
      //      pr (P_LOG,"status : %s\n", (status) ? "GPIB_STATUS_BAD" : "GPIB_STATUS_OK");
    }

//  gp_command ( HDFAC ); /* clear the holdoff mode */  

  /* #endif *//** SUN_TCOS **/


  return ;
}

/*-h- VOID gp_poll ()
 *      
 *  Poll the device.
 */

VOID gp_poll ( VOID )
    {
    
    BOOL  flag ;
    unsigned char  r_v  ;
    unsigned short addr;

    
    /* #ifndef SUN_TCOS */
    if( using_sim )
        {
        /* TEXT  r_v  ; */
        /* WORD  addr ; */

    addr = *gp_ap++ ;

    /* ---------------- Initialization ----------------
       Send UNL and UNT                                    */
    gp_unl_unt ();

    /* ----------------    Send SPE    ----------------
       Controller     talker
       Device         listner                              */
    gp_command  ( TON ) ;           /* Set Talk Only       */
    gp_device   ( LISTEN, addr ) ;    
    /* Controller [SPE] --> Devic                          */
    gp_put_byte ( SPE, FALSE ) ;    /* Serial Poll Eanble  */
    /* Controller Goes active form TON                     */
    gp_command  ( TONC ) ;          /* Clear Talk Only     */

    /* --------------Get Status Register----------------
       Controller     listener
       Device         talker                               */
    gp_command  ( LON ) ;           /* Set Listen Only     */
    gp_device   ( TALK, addr ) ; 
    gp_command  ( GTS ) ;           /* Go To Stanby        */
    /* r_v = (WORD)gp_get_byte                             */
    r_v = (WORD) gp_get_byte( &flag ) ;
    /* Controller goes to active from LON                  */
    gp_command  ( TCA ) ;           /* Talk Controll Async */
    gp_command  ( LONC ) ;          /* Clear Listen Only   */

    /* ----------------    Send SPD    ----------------
       Controller     talker
       Device         listner                              */
    gp_command  ( TON ) ;           /* Set Talk Only       */
    gp_device   ( LISTEN, addr ) ;
    /* Controller [SPD] --> Device */
    gp_put_byte ( SPD, FALSE ) ;    /* Serial Poll Disable */
    /* Controller Goes active form TON */
    gp_command ( TONC ) ;           /* Clear Talk Only     */

    /* ----------------Closing Session ----------------    */
    /* Send UNL and UNT                                    */
    gp_unl_unt ();
        }

    /* #else */
    else
        {

    addr = (unsigned short) (*gp_ap++) ;

    gpib_bus.serial_poll ( addr, &r_v );
        }

    /* #endif */

    /* ------------------------------------------------    */
    /* Return the status register value to led             */
    gpib_ds->gp_last_data = GP_WORD_BUF;
    gpib_ds->gp_word_size = sizeof( WORD ) ;
    gpib_ds->gp_word_buffer = (WORD) r_v ;

    }
