#include "stdio.h"
#include "strings.h"

#include "include/ltx_std.h"
#include "include/gpib_cmds.h"
#include "include/gpib.h"
#include "fusion_gpib.hxx"
#include "include/gpib_global_data.ph"
#include "include/tc_delay.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_businit.ph"
#include "include/tc_timer_lib.ph"
#include "include/pr_libs.hxx"
#include "include/tc_main.ph"

#define GPIB_CMD_TIMEOUT (0.5)
extern BOOL using_sim;

static const char *debug_print_char( char x ) {
    static char buf[4];
    if( x == 9 ) {
	strcpy( buf, "\\t" );
    } else if( x == 10 ) {
	strcpy( buf, "\\n" );
    } else if( x == 13 ) {
	strcpy( buf, "\\r" );
    } else if( x < 32 || x > 124 ) {
	sprintf( buf, "\\x%02X", x );
    } else {
	buf[0] = x;
	buf[1] = '\0';
    }
    return buf;
}

void GPIB :: status()
{
  pr (P_LOG,"GPIB TYPE : %s\n", (GPIB_GLBIF == gpib_type) ? "GLBIF" : "???" );
  pr (P_LOG,"     REGS : %#010lx\n", (unsigned int) gpib_regs);
  pr (P_LOG,"     TIME_OUT : %f msec\n", timeoutInSec * 1000.0 );
}

GPIB :: GPIB()
{
  gpib_type = GPIB_GLBIF;
}




unsigned int GPIB :: set_timeout( const float timeout_msec )      //gp_timeout
{

#ifdef DEBUG
  if (debug_gpib)
    {
      pr (P_LOG,"set_timeout : was %f sec\n", timeoutInSec);
    }
#endif /** DEBUG **/

  this->timeoutInSec = (timeout_msec / 1000.0);

  if (debug_gpib)
    {
      pr (P_LOG,"set_timeout : changed to %f sec\n", timeoutInSec);
    }
  return 0;
}




void GPIB :: send_byte ( unsigned char data, int eoi )     /// gp_put_byte()
{
#ifdef DEBUG
  if ( debug_gpib )
    {
      pr (P_LOG,"GPIB::send_byte ('%c'  %s)\n", data, eoi ? "true" : "false");
    }
#endif /** DEBUG **/

  if ( eoi )
    {
      send_command (FEOI);
    }
  
  gpib_regs->port.gp_wr.out = data;

  wait_output_ready();

#ifdef DEBUG
  if ( this->isTimedOut)
    {
      pr (P_LOG,"TIMED_OUT: send_byte(0x%x) (%c)\n", data, data);
    }
#endif
}

unsigned int GPIB :: send_command ( unsigned char command )    /// gp_command()
{

  unsigned int status = GPIB_STATUS_OK;

#ifdef DEBUG
  if ( debug_gpib )
    {
      pr (P_LOG,"GPIB::send_command (0x%x)\n", command);
    }
#endif

  gpib_regs->port.gp_wr.aux_cmd = command;

  if ((GPIB_GLBIF == gpib_type) && (TCA == command))
    {
      wait_for_cic();
    }

  if ( this->isTimedOut )
    {
      status = GPIB_STATUS_BAD;

#ifdef DEBUG
      pr (P_LOG,"TIMED_OUT: send_command(0x%x)\n", command);
#endif
    }

  return ( status );

}


void GPIB :: wait_for_cic ( void )
{

  int t;

  /* initialize appropriate timer*/
  t = start_tc_timer(timeoutInSec);
  while (!(gpib_regs->port.gp_rd.addr & CIC))
    {
      if (tc_time_out(t))
        {
          this->isTimedOut = TRUE;
          break;
        }
    }
  stop_tc_timer(t);
 
}


int GPIB :: wait_output_ready ( void )    //gp_wait_output_ready
{
  int status = TRUE;
    
  int t;

  /* initialize appropriate timer*/
  t = start_tc_timer(timeoutInSec);

  /* Wait until BO true or timeout or tc_glb_err*/
  while (!(gpib_regs->port.gp_rd.status_0 & BYTE_OUTPUT_READY))
    {
      if (tc_time_out(t))
        {
          this->isTimedOut = TRUE;
          status = FALSE;
          break;
        }
      else if (evtc_is_resetting || tc_glb_err)
        {
	  hanging_tm = TM_USER_GPIB;
          status = FALSE;
          break;
        }
      
    }/*end while*/

  stop_tc_timer(t);

  return(status);
}


void GPIB :: device ( unsigned char mode, unsigned char dev )
{
  if ( mode == TALK )
    dev = ( dev & 0x1F ) | TAG ;/* Use definitions 0x40 ;*/
  else
    dev = ( dev & 0x1F ) | LAG ;/* Use definitions 0x20 ;*/
  
  send_byte ( dev, FALSE ) ;

  /* RJN- Wait .1msec after sending LISTEN address before going on, otherwise
   * we could end up taking the chip out of controller mode (sending GTS in case of talk)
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
   * I am adding the wait for the SUN_TC only. It will not effect current
   * test program execution time.
   */
  if ( LISTEN == mode )
    {
      sec_w ( 0.0001 );  
    }

#ifdef DEBUG
  if ( this->isTimedOut )
    {
      pr (P_LOG,"TIMED_OUT: GPIB::device()\n");
    }
#endif
  return ;
}


unsigned int GPIB :: trigger ( const unsigned short address )
{
  this->isTimedOut = FALSE;

  unl_unt();

  device    ( LISTEN, address ) ;

  send_byte ( GET, FALSE ) ;                             

  unl_unt();

#ifdef DEBUG
  if ( this->isTimedOut )
    {
      pr (P_LOG,"TIMED_OUT: GPIB::trigger()\n");
    }
#endif

  return 0;
}



unsigned int GPIB :: trigger ( const unsigned short *address )
{
  unl_unt();

  while ( *address != GP_EOL )
    {
      device ( LISTEN, *address++ ) ;
    }

  send_byte ( GET, FALSE ) ;                             

  unl_unt();

#ifdef DEBUG
  if ( this->isTimedOut )
    {
      pr (P_LOG,"TIMED_OUT: GPIB::trigger()\n");
    }
#endif

  return 0;
}



unsigned int GPIB :: talk( const unsigned short address, const char *data,
                            unsigned int data_length, const int eoi)
{
  unsigned int status = GPIB_STATUS_OK;

  //invalid data length
  if ( data_length < 1 )
    {
      return ( GPIB_STATUS_BAD );
    }
  
  this->isTimedOut = FALSE;

  //////  unl_unt();
  //////  device    ( LISTEN, address ) ;     // possible optimization here ....
  config_for_talk ( address );

  status = send_binary_data ( data, eoi, data_length );

  unl_unt();

#ifdef DEBUG
  if ( this->isTimedOut )
    {
      pr (P_LOG,"TIMED_OUT: GPIB::talk()\n");
    }
#endif

  return ( status );
}





unsigned int GPIB :: talk( const unsigned short *address, const char *data,
                            unsigned int data_length, const int eoi)
{
  unsigned int status = GPIB_STATUS_OK;
  

  //invalid data length
  if ( data_length < 1 )
    {
      return ( GPIB_STATUS_BAD );
    }
  
  this->isTimedOut = FALSE;

  //////unl_unt();

  //////while ( *address != GP_EOL )
  //////{
  //////      device    ( LISTEN, *address++ ) ;     // possible optimization here ....
  //////    }

  config_for_talk ( address );

  status = send_binary_data ( data, eoi, data_length );

  unl_unt();

#ifdef DEBUG
  if ( this->isTimedOut )
    {
      pr (P_LOG,"TIMED_OUT: GPIB::talk()\n");
    }
#endif

  return ( status );
}







unsigned int GPIB :: talk (const unsigned short address, const char *message, 
                            const int eoi, const char END_char )
{
  unsigned int status      = GPIB_STATUS_OK;
  unsigned int data_length = strlen ( message );


  //invalid data length
  if ( data_length < 1 )
    {
      return ( GPIB_STATUS_BAD );
    }
  
  this->isTimedOut = FALSE;

  //////  unl_unt();
  //////  device    ( LISTEN, address ) ;     // possible optimization here ....

  config_for_talk ( address );

  status = send_ascii_data ( message, eoi, END_char );

  unl_unt();

#ifdef DEBUG
  if ( this->isTimedOut )
    {
      pr (P_LOG,"TIMED_OUT: GPIB::talk()\n");
    }
#endif

  return ( status );

}


/*
**  
**
*/
unsigned int GPIB :: send_ascii_data ( const char *data, const int eoi, const char END_char )
{
  
  unsigned int status = GPIB_STATUS_OK;

#ifdef DEBUG
  if ( debug_gpib )
    {
      pr (P_LOG,"GPIB::send_ascii_data()\n");
    }
#endif /** DEBUG **/

  //////  send_command ( TON ) ;
  //////  send_command ( GTS ) ;

  // send all but the last character 
  while ( !(this->isTimedOut) )
    {
      if ( *data == END_char )
        {
          break;
        }

      send_byte ( *data++, FALSE );
    }
    
  // send the last charcter
  if ( FALSE == this->isTimedOut ) 
    {
      send_byte ( *data, eoi );
    }        
          
  send_command ( TONC ) ;
  send_command ( TCA ) ;

  if ( this->isTimedOut )
    {
      status = GPIB_STATUS_BAD;

#ifdef DEBUG
      pr (P_LOG,"TIMED_OUT: GPIB::send_ascii_data()\n");
#endif
    }

  return ( status );
}



/*
**
**
**
*/

unsigned int GPIB :: send_binary_data ( const char *data, const int eoi, unsigned int data_len )
{
  
  unsigned int status = GPIB_STATUS_OK;
  unsigned int index  = 0;

#ifdef DEBUG
  if ( debug_gpib )
    {
      pr (P_LOG,"GPIB::send_binary_data()\n");
    }
#endif /** DEBUG **/

  //////  send_command ( TON ) ;
  //////  send_command ( GTS ) ;

  if ( data_len == 0 )
    {
      return ( GPIB_STATUS_BAD );
    }

  // send all but the last character 
  data_len--; 
  for( index=0; (index < data_len) && !(this->isTimedOut); ++index )
    {
      send_byte ( *data++, FALSE );
    }
    
  // send the last charcter
  if ( FALSE == this->isTimedOut ) 
    {
      send_byte ( *data, eoi );
    }        
          
  send_command ( TONC ) ;
  send_command ( TCA ) ;

  if ( this->isTimedOut )
    {
      status = GPIB_STATUS_BAD;

#ifdef DEBUG
      pr (P_LOG,"TIMED_OUT: GPIB::send_binary_data()\n");
#endif
    }

  return ( status );
}


unsigned int GPIB :: listen_complete( const unsigned short address, 
                                       char *buf,
                                       unsigned int buf_len, 
                                       int *eoi_flag,
                                       const ListenFlag listen_flag, 
                                       unsigned int *bytes_read,
                                       const char END_char)
{
  unsigned int status = GPIB_STATUS_OK;

  int foundEndChar = FALSE;
  unsigned int max_buffer_size;
  unsigned int local_total_bytes = 0;

  if ( debug_gpib )
    {
      pr (P_LOG,"GPIB::listen_complete (to=%f): \n", this->timeoutInSec);
    }

  max_buffer_size = buf_len;

  this->isTimedOut = FALSE;

  //////  unl_unt();
  //////
  //////  send_command ( LON ) ;
  //////    
  //////  device ( TALK, address );
  //////    
  //////  send_command ( GTS ) ;

  config_for_listen ( address );

  switch ( listen_flag )
    {
    case ListenFlagFixedSize:
      {
        if ( debug_gpib )
          {
            pr (P_LOG,"GPIB::listen_complete - FixedSize\n");
          }

        for ( ; (buf_len) && !(this->isTimedOut) && ( local_total_bytes < max_buffer_size );
             --buf_len, ++buf )
          {
            *buf = read_byte ( eoi_flag );
            
            if ( !(this->isTimedOut) )
              {
                ++(local_total_bytes);
              }

            if ( debug_gpib )
              {
                pr (P_LOG,"GPIB:listen_complete - char '%s'\n", debug_print_char( *buf ) );
              }
          }
        break;
      }

    case ListenFlagEndChar:
      {
        int found_end_char = FALSE;

        if ( debug_gpib )
          {
            pr (P_LOG,"GPIB::listen_complete - EndChar\n");
          }

        while ( !found_end_char && !(this->isTimedOut) && ( local_total_bytes < max_buffer_size ) )
          {
            *buf = read_byte ( eoi_flag );

            if ( !(this->isTimedOut) )
              {
                ++(local_total_bytes);
              }
            
            if ( *buf++ == END_char )
              {
                found_end_char = TRUE;
              }

            if ( debug_gpib )
              {
                pr (P_LOG,"GPIB:listen_complete - char '%s'\n", debug_print_char( *buf ) );
              }

          }
        break;    
      }

    case ListenFlagEOI:
    default:
      {
        *eoi_flag = FALSE;

        if ( debug_gpib )
          {
            pr (P_LOG,"GPIB::listen_complete - EOI\n");
          }

        while ( !(*eoi_flag) && !(this->isTimedOut) && ( local_total_bytes < max_buffer_size ) )    
          {
            *buf = read_byte ( eoi_flag );

            // keep track of total bytes read from gpib bus
            if ( !(this->isTimedOut) )
              {
                ++(local_total_bytes);
              }
            
            if ( debug_gpib )
              {
                pr (P_LOG,"GPIB:listen_complete - char '%s'\n", debug_print_char( *buf ) );
              }

            buf++;
          }
      }
    }

  if ( debug_gpib )
    {
      pr (P_LOG,"GPIB::listen_complete - DONE\n");
    }

  *bytes_read = local_total_bytes;

  send_command ( LONC ) ;
  send_command ( TCA ) ;

  unl_unt();

  if ( this->isTimedOut )
    {
      status = GPIB_STATUS_BAD;

#ifdef DEBUG
      pr (P_LOG,"TIMED_OUT: GPIB::listen_complete() \n");
#endif /** DEBUG **/
    }

  return ( status );
}






unsigned int GPIB :: listen( const unsigned short address, 
                              char *buf,
                              unsigned int buf_len, 
                              int *eoi_flag,
                              const ListenFlag listen_flag, 
                              unsigned int *bytes_read,
                              const char END_char)
{
  unsigned int status = GPIB_STATUS_OK;
  int foundEndChar = FALSE;
  unsigned int max_buffer_size;
  unsigned int local_total_bytes = 0;

#ifdef DEBUG
  if ( debug_gpib )
    {
      pr (P_LOG,"GPIB::listen()\n");
    }
#endif /** DEBUG **/

  max_buffer_size = buf_len;

  this->isTimedOut = FALSE;

  //////  unl_unt();
  //////
  //////  send_command ( LON ) ;
  //////    
  //////  device ( TALK, address );
  //////    
  //////  send_command ( GTS ) ;

  config_for_listen ( address );

  switch ( listen_flag )
    {
    case ListenFlagFixedSize:
      {
        if ( debug_gpib )
          {
            pr (P_LOG,"GPIB::listen() - FixedSize\n");
          }

        for ( ; (buf_len) && !(this->isTimedOut) && ( local_total_bytes < max_buffer_size );
             --buf_len, ++buf )
          {
            *buf = read_byte ( eoi_flag );
            
            if ( !(this->isTimedOut) )
              {
                ++(local_total_bytes);
              }

            if ( debug_gpib )
              {
                pr (P_LOG,"GPIB:listen() - char '%s'\n", debug_print_char( *buf ) );
              }
          }
        break;
      }

    case ListenFlagEndChar:
      {
        int found_end_char = FALSE;

        if ( debug_gpib )
          {
            pr (P_LOG,"GPIB::listen() - EndChar\n");
          }

        while ( !found_end_char && !(this->isTimedOut) && ( local_total_bytes < max_buffer_size ) )
          {
            *buf = read_byte ( eoi_flag );

            if ( !(this->isTimedOut) )
              {
                ++(local_total_bytes);
              }
            
            if ( *buf++ == END_char )
              {
                found_end_char = TRUE;
              }

            if ( debug_gpib )
              {
                pr (P_LOG,"GPIB:listen() - char '%s'\n", debug_print_char( *buf ) );
              }

          }
        break;    
      }

    case ListenFlagEOI:
    default:
      {
        *eoi_flag = FALSE;

        if ( debug_gpib )
          {
            pr (P_LOG,"GPIB::listen() - EOI\n");
          }

        while ( !(*eoi_flag) && !(this->isTimedOut) && ( local_total_bytes < max_buffer_size ) )    
          {
            *buf = read_byte ( eoi_flag );

            // keep track of total bytes read from gpib bus
            if ( !(this->isTimedOut) )
              {
                ++(local_total_bytes);
              }
            
            if ( debug_gpib )
              {
                pr (P_LOG,"GPIB:listen() - char '%s'\n", debug_print_char( *buf ) );
              }

            buf++;
          }
      }
    }

  if ( debug_gpib )
    {
      pr (P_LOG,"DONE\n");
    }

  *bytes_read = local_total_bytes;

  if ( ( ListenFlagEOI == listen_flag ) || (*eoi_flag) )
    {
      send_command ( LONC ) ;
      send_command ( TCA ) ;
    }

  //////  unl_unt();

  if ( this->isTimedOut )
    {
      status = GPIB_STATUS_BAD;

#ifdef DEBUG
      pr (P_LOG,"TIMED_OUT: GPIB::listen() \n");
#endif /** DEBUG **/
    }

  return ( status );
}


unsigned int GPIB :: initialize ( void )
{

  // initialize private member vars.
  this->isTimedOut   = FALSE;
  this->timeoutInSec = GPIB_DEFAULT_TIMEOUT;

  gpib_ds->gp_time          = GPIB_DEFAULT_TIMEOUT ;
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

  if (GPIB_GLBIF == this->gpib_type)	            
    {
      this->gpib_regs = (using_sim ? (GPIB_REGS *)GLBIF_GPIB0_BASE_SIM : (GPIB_REGS *)GLBIF_GPIB0_BASE_SUN_TCOS) ;	            
    }

  // initialize the hardware
  this->init_hardware();

  return 0;
}



unsigned char  GPIB :: read_byte ( int *eoi )
{

  VOLATILE unsigned char status;
  unsigned char          data = 0;

  int t;

  t = start_tc_timer(this->timeoutInSec);

  *eoi = FALSE;

  for ( status = this->gpib_regs->port.gp_rd.status_0;
        !(status & (BYTE_INPUT_READY | END_OF_STRING));
        status = this->gpib_regs->port.gp_rd.status_0)
    {
      if (tc_time_out(t))
        {
          this->isTimedOut = TRUE;
          break;
        }
      else if (evtc_is_resetting || tc_glb_err)
        {
	  hanging_tm = TM_USER_GPIB;
          break;
        }
    }
    
  if (status & BYTE_INPUT_READY || status & END_OF_STRING)
    {
      if(status & END_OF_STRING)
        {
          *eoi = TRUE;
        }
      data = this->gpib_regs->port.gp_rd.in;
    }
  
  stop_tc_timer(t);
  
#ifdef DEBUG    
  if(debug_gpib && this->isTimedOut)  
    {
      pr (P_LOG,"GPIB::read_byte - TIMEOUT\n");
    }
#endif    

  return(data);

}





// select device clear
unsigned int  GPIB :: device_clear ( unsigned short address )
{

  unsigned int status = GPIB_STATUS_OK;

  float save_timeout = this->timeoutInSec;

  this->timeoutInSec = (GPIB_CMD_TIMEOUT > save_timeout) ? GPIB_CMD_TIMEOUT : save_timeout;
  this->isTimedOut   = FALSE;

  unl_unt();

  device ( LISTEN, address );

  send_byte ( SDCL, FALSE ) ;

  tc_ms_delay( 15 ) ;

  unl_unt();

  this->timeoutInSec = save_timeout;

  if ( this->isTimedOut )
    {
      status = GPIB_STATUS_BAD;
    }

  return ( status );
}


// select device clear
unsigned int  GPIB :: device_clear ( unsigned short *address )
{

  unsigned int status = GPIB_STATUS_OK;
  float save_timeout = this->timeoutInSec;

  this->timeoutInSec = (GPIB_CMD_TIMEOUT > save_timeout) ? GPIB_CMD_TIMEOUT : save_timeout;
  this->isTimedOut   = FALSE;

  unl_unt();

  while ( *address != GP_EOL )
    {
      device ( LISTEN, *address++ );
    }
  address++;

  send_byte ( SDCL, FALSE ) ;

  tc_ms_delay( 15 ) ;

  unl_unt();

  this->timeoutInSec = save_timeout;

  if ( this->isTimedOut )
    {
      status = GPIB_STATUS_BAD;
    }

  return ( status );
}



// universal device clear
unsigned int  GPIB :: device_clear ( )
{

  unsigned int status = GPIB_STATUS_OK;

  float save_timeout = this->timeoutInSec;

  this->timeoutInSec = (GPIB_CMD_TIMEOUT > save_timeout) ? GPIB_CMD_TIMEOUT : save_timeout;
  this->isTimedOut   = FALSE;

  send_byte ( DCL, FALSE ) ;

  tc_ms_delay( 15 ) ;

  this->timeoutInSec = save_timeout;

  if ( this->isTimedOut )
    {
      status = GPIB_STATUS_BAD;
    }

  return ( status );
}




// Remote enable/disable
unsigned int  GPIB :: remote_enable ( const int remote )
{

  unsigned int status = GPIB_STATUS_OK;

  this->isTimedOut = FALSE;

  if ( remote )
    {
      send_command ( REN ) ;
    }
  else
    {
      send_command ( RDIS ) ;
    }

  this->isRemoteEnabled = remote;

  if ( this->isTimedOut )
    {
      status = GPIB_STATUS_BAD;
    }

  return ( status );
}


unsigned int GPIB :: unl_unt ( void )
{
  send_byte ( UNL, FALSE ) ;
  send_byte ( UNT, FALSE ) ;

  return 0;
}


unsigned int GPIB :: read_state ( char *buf )
{

//  addr = gp_regs->port.gp_rd.addr;
  gpib_regs->port.gp_wr.aux_cmd = CLEAR_PAGE_IN;
    
//  str = &gpib_ds->gp_buffer ;  
  strcpy( buf, "" ) ;     /* clear out string buffer */
    

  if( gpib_regs->port.gp_rd.addr_status & TLK_STATE )
  strcpy( buf, "talker" ) ;     /* Test head is talker */

  else if( gpib_regs->port.gp_rd.addr_status & LIS_STATE )
  strcpy( buf, "listener" ) ;     /* Test head is listener */

  else
  strcpy( buf, "controller" ) ;     /* Test head is controller in charge */
    
//  str->len = str->maxlen = strlen( str->txt ) ;	

  gpib_ds->gp_last_data = GP_STR_BUF ;

  return 0;
}




unsigned int GPIB :: give ( const unsigned short address )
{
  unl_unt() ;
  
  send_command ( LON ) ;
  
  device ( TALK, address ) ;
  
  send_command ( TCT ) ; 

  return 0;
}



unsigned int GPIB :: init_hardware ( void )
{

  if (GPIB_GLBIF == this->gpib_type)	            
    {
      gp_regs->port.gp_wr.aux_cmd     = SWRST;
      gp_regs->port.gp_wr.mask_0      = 0 ;
      gp_regs->port.gp_wr.mask_1      = 0 ;
      gp_regs->port.gp_wr.aux_cmd     = CHIP_RESET;    /*send chip reset local pon*/
      gp_regs->port.gp_wr.aux_cmd     = SW7210;        /*put the chip in 7210 mode*/
      gp_regs->port.gp_wr.serial_poll = PAGE_IN_7210_AUXMR; /*page in the auxmr*/
      gp_regs->port.gp_wr.aux_cmd     = MICR;
      gp_regs->port.gp_wr.serial_poll = SW9914;        /*put chip back in 9914 mode*/
      gp_regs->port.gp_wr.aux_cmd     = PAGE_IN_ACCR;  /*page the accr reg into adsr*/
      gp_regs->port.gp_wr.addr_status = CLOCK_FREQ;    /*set to 20MHz operation*/
      gp_regs->port.gp_wr.addr_status = 0xa5;          /*LWC and ATCT*/
      gp_regs->port.gp_wr.addr_status = 0xe0;          /*DMAE USTD*/
      gp_regs->port.gp_wr.aux_cmd     = CLEAR_PAGE_IN;
      gp_regs->port.gp_wr.addr        = 0;             /*write gpib addr*/
      gp_regs->port.gp_wr.mask_0      = 0x0;           /*clear all interrupt enables*/
      gp_regs->port.gp_wr.aux_cmd     = VSTDL;
      gp_regs->port.gp_wr.aux_cmd     = DAI;
      gp_regs->port.gp_wr.aux_cmd     = SWRSTC;
      gp_regs->port.gp_wr.aux_cmd     = REN;
    }

  send_command ( IFC ) ;
  tc_ms_delay ( 15 ) ;
  send_command ( IFCC ) ;
  
  return 0;
}





unsigned int GPIB :: setup_address ( const unsigned short address )
{
  gp_regs->port.gp_wr.addr = address; /*write gpib addr*/
  this->init_hardware();

  return 0;
}


unsigned int GPIB :: serial_poll ( const unsigned short address, unsigned char *spb )
{
  unsigned int status = GPIB_STATUS_OK;

  int   eoi_flag;
  float save_timeout = this->timeoutInSec;

#ifdef DEBUG
  if ( debug_gpib )
    {
      pr (P_LOG,"GPIB::serial_poll()");
    }
#endif /** DEBUG **/

  this->timeoutInSec = (GPIB_CMD_TIMEOUT > save_timeout) ? GPIB_CMD_TIMEOUT : save_timeout;
  this->isTimedOut   = FALSE;

  send_byte (UNL, FALSE);		
  send_byte (UNT, FALSE);		
  send_byte (SPE, FALSE);		
  send_command (LON);
  device (TALK, address);
  send_command (GTS);
  *spb = read_byte (&eoi_flag);
  send_command(LONC);
  send_command(TCA);
  send_byte (SPD, FALSE);		
  send_byte (UNL, FALSE);		
  send_byte (UNT, FALSE);		

  this->timeoutInSec = save_timeout;

  if ( this->isTimedOut )
    {
      status = GPIB_STATUS_BAD;

#ifdef DEBUG
      pr (P_LOG,"TIMED_OUT: GPIB::serial_poll(0x%x)\n", *spb);
#endif
    }

  return ( status );

}



void  GPIB :: config_for_talk   ( const unsigned short address  )
{

  // see if we are in the middle of incremental read
  if( gpib_regs->port.gp_rd.addr_status & LIS_STATE )
    {
      this->init_hardware();
    }

  // take control asynchronously
  send_command ( TCA ) ;

  // unlisten and untalk
  unl_unt();
  
  // configure addressed device to Listen
  device    ( LISTEN, address ) ;     // possible optimization here ....

  // configure controller board to Talk Only Mode
  send_command ( TON ) ;

  // configure controller board to Go To Standby
  send_command ( GTS ) ;
}

void  GPIB :: config_for_talk   ( const unsigned short *address  )
{

  // see if we are in the middle of incremental read
  if( gpib_regs->port.gp_rd.addr_status & LIS_STATE )
    {
      this->init_hardware();
    }

  // take control asynchronously
  send_command ( TCA ) ;

  // unlisten and untalk
  unl_unt();

  // configure addressed devices to Listen
  while ( *address != GP_EOL )
    {
      device    ( LISTEN, *address++ ) ;     // possible optimization here ....
    }
  
  // configure controller board to Talk Only Mode
  send_command ( TON ) ;

  // configure controller board to Go To Standby
  send_command ( GTS ) ;
}



void  GPIB :: config_for_listen ( const unsigned short address  )
{
  // if    not already configure for listen
  // then  configure it for listen
  if ( ! ( gpib_regs->port.gp_rd.addr_status & LIS_STATE ) )
    {
      send_command ( TCA ) ;

      // unlisten and untalk
      unl_unt();

      // configure controller board to Listen Only mode
      send_command ( LON ) ;       

      // configure addressed device to talk
      device ( TALK, address );
    
      // configure controller board to Go To Standby
      send_command ( GTS ) ;
    }
  else
    {
      if ( debug_gpib )
        {
          pr (P_LOG,"GPIB::config_for_listen() : skipping hw setup !!!\n");
        }
    }

}
