/* WAVECREST, a technologies company      Edina, Minnesota
   This software is provided to WAVECREST customers on an "as is"
   basis.

   5/27/98     CLJ Removed XVT Stuff and simplified defines for
                   Operating System dependent code.
   6/12/96     SAR Created and Enhanced from dts2070.c
   6/28/94     GJL Added voltage retrieval commands
   5/13/94     GJL Debugged read_memory for c
   5/5/94      GJL Added start/stop count commands
   4/15/94     GJL Added 4 byte data retrieval and strobe window
   4/5/94      GJL Created from dts2010.c
   11/16/93    RGL Created from dts2010.c
   03/28/94    RGL Corrected int & ext cal for use with new abort method.

   The functions in the dts2070.C module are the middle-level
   interfaces to the IEEE-488 subroutine package.  The basic
   function is "command_488".  It simply sends a command to the
   DTS. There are several functions which command the DTS to
   give a response.  The simplest of them is request_and_
   obtain_ascii.  It uses command_488 to issue the command
   to the DTS and then calls ibread to obtain the response.  It
   then passes the string response back to the caller.

   The other functions use request_and_obtain_ascii to command
   the DTS and obtain the ASCII response.  These other functions
   then translate the ASCII to some kind of form (usually binary)
   and pass it back to the caller.  National Instruments Lab Windows
   uses similar, but different routines for some "c" library functions:
  */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include "gpib_wrapper.h"
#define DTS_GLOBAL
#include "CSCDts.h"
#include "climits"
#include <stdarg.h>
#include <string>
#include <sstream>
#include <iostream>

#include "CDPIN96RegDef.h"

#ifdef __cplusplus
extern "C" {
#endif

char cmd_tmp[256];
char scratch[MAX_CHAR_FROM_DTS];
char temp[50];

const char *DtsFunctions[11] =
   {
   "", "TPD++", "TPD--", "TPD+-", "TPD-+",
   "TT+", "TT-", "PW+", "PW-",
   "PER", "FREQ"
   };



/* ================================================ */
/* Establish initial conditions for the IEEE package*/
/* so we can communicate with DTS.                  */
/* :SYST:HEAD OFF added to not send code charaters  */
/* on reads                                         */
/* ================================================ */
int dts2070_init_488 ( /* OVIFLAG const */ const char *dev_name )
{
  int i;

  /* Initialize the DTS gpib interface to:
     Index of GPIB Board (BrdIndx or 'gpib_board'),
     Primary GPIB addres (PAD or 'gpib_device'),
     Secondary GPIB address is 0 (SAD),
     Timeout period is 10 seconds (value #13) (TMO),
     End-of-transfer (EOT) mode is 1 (EOI) and
     EOS detection mode is 0. */
  // dts_device_no[gpib_device] = ibfind ( dev_name );
  dts_device_no[gpib_device] = ibdev(0,20,0,13,1,0x4A) ;

  if ( dts_device_no[gpib_device] < 0 )
    return DTS_ERR_NOT_FOUND;

  i = dts2070_talk_488 ( "*CLS" );
  if ( i )
    return i;

  i = dts2070_talk_488 ( "*ESE 255" );
  if ( i )
    return i;

  i = dts2070_talk_488 ( "*SRE 255" );
  if ( i )
    return i;

  i = dts2070_talk_488 ( ":SYST:LONG OFF" );
  if ( i )
    return ( i );

  i = dts2070_talk_488 ( ":SYST:HEAD OFF" );
  if ( i )
    return ( i );

  i = dts2070_request_and_obtain_asc ( (char *) "*ESR?", scratch );
  if ( i )
    return ( i );

  i = dts2070_poll_the_dts ( &poll_status[gpib_device] );
  if ( i )
    return i;
  return 0;
  }

void dts2070_close_488 ( void )
{

  /* Close the gpib interface */
  ( void ) ibonl( dts_device_no[gpib_device], 0 );
}

/* ================================================================ */
/*                                                                  */
/* talk_488 issues a command to the DTS.  It is used by every       */
/* other function accessing the IEEE-488, because they all have     */
/* to issue some IEEE-488 command.  talk_488 issues the             */
/* command and checks if there was an error.  talk also checks      */
/* this module for more information on the context of talk_488      */
/*  *OPC? operation complete                                        */
/*                                                                  */
/* ================================================================ */
int dts2070_talk_488 ( const char *cmd )     /* Command to send to the DTS       */
{
  int i;

  /* Make sure MAV is off before request. */
  poll_status[gpib_device] = 0;                     /* check for MAV bit                */
  i = dts2070_poll_the_dts ( &poll_status[gpib_device] );
  if ( i )
    return i;
  if ( poll_status[gpib_device] )
    {
    i = dts2070_command_488 ("*CLS" );
    if ( i )
      return i;
    i = dts2070_poll_while_mask_true ( SHORT_TIME, poll_status[gpib_device] );
    if ( i )
      return i;
   }

  /* Send command */
  sprintf ( cmd_tmp, "%s%s", cmd, ";*OPC?" );
  i = dts2070_command_488 ( cmd_tmp );
  if ( i )
    return i;

  /* Check for MAV bit */
  poll_status[gpib_device] = 0;
  i = dts2070_poll_until_mask_true ( LONG_TIME, ESB_BIT | MAV_BIT );
  if ( i )
    return i;

  if ( poll_status[gpib_device] & MAV_BIT )
    {
    ( void ) ibrd( dts_device_no[gpib_device], scratch,
      ( unsigned long ) ( MAX_CHAR_FROM_DTS - 1 ) );
    if ( ThreadIbsta() & IBSTA_ERROR )
      {
      if ( ThreadIbsta() & IBSTA_TIMEO )
        return DTS_ERR_TIMEOUT;
      return DTS_ERR_READ_FAIL;
      }
    }
  if ( poll_status[gpib_device] & ESB_BIT )
    {
    i = dts2070_get_esr ( &esr[gpib_device] );
    if ( i )
      return i;
    }

  return 0;
  }


/* ================================================================ */
/* request_and_obtain_ascii is used by every function that wants    */
/* to obtain some data from the DTS.  The caller always provides    */
/* the 2-character command as the first parameter and the           */
/* address of the place to store the ASCII response as the 2nd      */
/* parameter.  request_and_obtain_ascii uses dts2070_command_488    */
/* request the DTS for the data calls recvst to obtain              */
/* the response from the DTS.                                       */
/*                                                                  */
/* Note that the DTS always returns the 2-letter code for the       */
/* requested data and that request_and_obtain_ascii strips these    */
/* two characters off before returning the result to the caller.    */
/* :SYST:HEAD OFF strips code charaters so copybyte is 0            */
/* ================================================================ */
int dts2070_request_and_obtain_asc ( const char *command, char *resp )
{
  int i;

  /* Make sure MAV is off before request */
  poll_status[gpib_device] = 0;                     /* check for MAV bit                */
  i = dts2070_poll_the_dts ( &poll_status[gpib_device] );
  if ( i )
    return i;

  if ( poll_status[gpib_device] )
    {
    i = dts2070_command_488 ( "*CLS" );
    if ( i )
      return i;
    i = dts2070_poll_while_mask_true ( SHORT_TIME, poll_status[gpib_device] );
    if ( i )
      return i;
    }

  /* Send command */
  i = dts2070_command_488 ( command );
  if ( i )
    return i;

  /* Check for MAV bit */
  poll_status[gpib_device] = 0;
  i = dts2070_poll_until_mask_true ( LONG_TIME, ESB_BIT | MAV_BIT );
  if ( i )
    return i;

  if ( poll_status[gpib_device] & MAV_BIT )
    {
    ( void ) ibrd( dts_device_no[gpib_device], scratch,
      ( long ) MAX_CHAR_FROM_DTS - 1 );
    if ( ! ThreadIbcnt() )
      return DTS_ERR_READ_FAIL;
    int temp_ibcnt(ThreadIbcnt());
    for ( i = 0; ( unsigned int ) i < ( unsigned int ) temp_ibcnt - 1; i++ )
      resp[i] = scratch[i];
    resp[i] = 0;

    int temp_ibsta(ThreadIbsta());
    if ( temp_ibsta & IBSTA_ERROR )
      {
      if ( temp_ibsta & IBSTA_TIMEO )
        return DTS_ERR_TIMEOUT;
      return DTS_ERR_READ_FAIL;
      }
    }

  if ( poll_status[gpib_device] & ESB_BIT )
    {
    i = dts2070_get_esr ( &esr[gpib_device] );
    if ( i )
      return i;
    }

  return 0;
  }


/* ================================================================ */
/*                                                                  */
/* poll_the_dts retrieves the next serial poll from the DTS.  If    */
/* none is pending then the srq bit will not be set.                */
/* The status of the call (0 if success, negative if failure).      */
/*                                                                  */
/* ================================================================ */
int dts2070_poll_the_dts ( char *next_poll )/* response from the DTS       */
{

  *next_poll = 0;

  ( void ) ibrsp(dts_device_no[gpib_device], next_poll );
  if ( ThreadIbsta() & IBSTA_ERROR )           /* Don't exit for missed stati      */
    return DTS_ERR_BAD_POLL_STATUS;
  if ( ThreadIbsta() & IBSTA_TIMEO )
    return DTS_ERR_TIMEOUT;

  return 0;
  }


/* ================================================================ */
/*                                                                  */
/* command_488 issues a command to the DTS and LISTENs.             */
/* other function accessing the IEEE-488, because they all have     */
/* to issue some IEEE-488 command.  command_488 issues the          */
/* command and checks if there was an error.  See the front of      */
/* this module for more information on the context of command_488   */
/*                                                                  */
/* ================================================================ */
int dts2070_command_488 ( const char *command )
{
  ( void ) ibwrt( dts_device_no[gpib_device], const_cast<char *> (command),
    ( long ) strlen ( command ) );
  if ( ThreadIbsta() & IBSTA_ERROR )
    {
    if ( ThreadIbsta() & IBSTA_TIMEO )
      return DTS_ERR_TIMEOUT;
    return DTS_ERR_WRITE_FAIL;
    }

  return 0;
  }


/* ================================================ */
/* Get Event Status Byte                            */
/* ================================================ */
int dts2070_get_esr ( char *esrb )
{
  int i;
  long last_time, new_time;

  *esrb = 0;
  /* Make sure MAV is off before request */
  poll_status[gpib_device] = 0;                     /* check for MAV bit                */
  i = dts2070_poll_the_dts ( &poll_status[gpib_device] );
  if ( i )
    return i;


  /* Send command */
  i = dts2070_command_488 ( "*ESR?" );
  if ( i )
    return i;


  /* Wait for response or time out. */
  poll_status[gpib_device] = 0;
  last_time = time ( 0 );
  new_time = last_time;
  while ( ! ( poll_status[gpib_device] & MAV_BIT ) && new_time <= last_time + SHORT_TIME )
    {
    i = dts2070_poll_the_dts ( &poll_status[gpib_device] );
    if ( i )
      return i;
    new_time = time ( 0 );
    }

  if ( new_time > last_time + SHORT_TIME )
    return DTS_ERR_POLL_TIMEOUT;


  ( void ) ibrd( dts_device_no[gpib_device], scratch, ( long ) 20 );
  scratch[ThreadIbcnt()] = '\0';
  if ( ThreadIbsta() & IBSTA_ERROR )
    {
    if ( ThreadIbsta() & IBSTA_TIMEO )
      return DTS_ERR_TIMEOUT;
    return DTS_ERR_READ_FAIL;
    }

  *esrb = (char) atoi ( scratch );

  if ( *esrb & DDE_BIT )
    return DTS_ERR_OPER_FAIL;

  if ( *esrb & CME_BIT )
    return DTS_ERR_COMMAND_ERROR;

  if ( *esrb & EXE_BIT )
    return DTS_ERR_EXECUTION_ERROR;

  return 0;
  }


int dts2070_acquire_all ( int func, double *avg, double *std_dev,
       double *minimum, double *maximum )
{
  int i, j, ind;
  char tmpstr[MAX_CHAR_FROM_DTS];

  *avg = 0.0;
  *std_dev = 0.0;
  *minimum = 0.0;
  *maximum = 0.0;

  if ( func > 10 || func < 1 )
    return DTS_ERR_BAD_DATA;

  sprintf ( cmd_tmp, ":ACQ:ALL %s", DtsFunctions[func] );
  i = dts2070_request_and_obtain_asc ( cmd_tmp, scratch );
  if ( i == DTS_ERR_OPER_FAIL )
    return DTS_ERR_BURST_FAIL;
  if ( i )
    return i;

  ind = 0;
  for ( i = 0; i < 4; i++ )
    {
    j = 0;
    while ( scratch[ind] != ' ' && ind < MAX_CHAR_FROM_DTS - 2 )
      {
      tmpstr[j] = scratch[ind];
      j++;
      ind++;
      }
    tmpstr[j] = '\0';
    switch ( i )
      {
      case 0:
        *avg = atof ( tmpstr );
        break;
      case 1:
        *std_dev = atof ( tmpstr );
        break;
      case 2:
        *minimum = atof ( tmpstr );
        break;
      case 3:
        *maximum = atof ( tmpstr );
        break;
      default: break;
      }
    while ( scratch[ind] == ' ' )
      ind++;
    }
  return dts2070_poll_the_dts ( &poll_status[gpib_device] );
  }


int dts2070_get_ch1_max ( double *value )
{
  return dts2070_request_obtain_double ( (char *) ":CHAN1:MAX?", value );
  }


int dts2070_get_ch1_min ( double *value )
{
  return dts2070_request_obtain_double ( (char *) ":CHAN1:MIN?", value );
  }


int dts2070_get_ch2_max ( double *value )
{
  return dts2070_request_obtain_double ( (char *) ":CHAN2:MAX?", value );
  }


int dts2070_get_ch2_min ( double *value )
{
  return dts2070_request_obtain_double ((char *)  ":CHAN2:MIN?", value );
  }


/* ================================================================ */
/*                                                                  */
/* request_and_obtain_double uses dts2070_request_and_obtain_asc to */
/* obtain the ASCII version of the information from the DTS.  It    */
/* then converts it to 8-byte binary double precision number        */
/* and passes that binary data back to the caller.                  */
/*                                                                  */
/* ================================================================ */
int dts2070_request_obtain_double ( char *command, double *double_response )
{
  double temp_double;
  int i;

  *double_response = 0.0;
  i = dts2070_request_and_obtain_asc ( command, scratch );
  if ( i )
    return i;
  temp_double = atof ( scratch );

  *double_response = temp_double;      /* return the binary result         */
  return 0;
  }


int dts2070_poll_while_mask_true ( long poll_time, char mask )
{
  int i;
  long count = 0;
  long last_time, new_time;

  /* Wait for response, user-termination or time out */
  last_time = time ( 0 );
  new_time = last_time;
  poll_status[gpib_device] = mask;
  while ( ( poll_status[gpib_device] & mask ) && new_time <= ( last_time + poll_time ) )
    {
    i = dts2070_poll_the_dts ( &poll_status[gpib_device] );
    if ( i )
      return i;
    new_time = time ( 0 );
    count++;
    }

  if ( new_time > last_time + poll_time )
    return DTS_ERR_POLL_TIMEOUT;

  return 0;
  }


int dts2070_poll_until_mask_true ( long poll_time, int mask )
{
  int i;
  long count = 0;
  long last_time, new_time;

  /* Wait for response, user-termination or time out. */
  last_time = time ( 0 );
  new_time = last_time;
  poll_status[gpib_device] = 0;
  while ( ! ( poll_status[gpib_device] & mask ) && new_time <= ( last_time + poll_time ) )
    {
    i = dts2070_poll_the_dts ( &poll_status[gpib_device] );
    if ( i )
      return i;
    /* Check for user-termination every 1000 times. */
    new_time = time ( 0 );
    count++;
    }

  if ( new_time > last_time + poll_time )
    return DTS_ERR_POLL_TIMEOUT;

  return 0;
  }


/* ================================================================ */
/*                                                                  */
/* set_dts_parameter is very simple.  It concatenates the arguments */
/* and passes them to dts2070_talk_488.  This is used in instances */
/* such as setting the sample size.                                 */
/*                                                                  */
/* ================================================================ */
int dts2070_set_dts_parameter ( const char *command, const char *parameter )
{
  int i;
  char loc_scratch[80];

  strcpy ( loc_scratch, command );
  strcat ( loc_scratch, parameter );
  i = dts2070_talk_488 ( loc_scratch );
  return i;
  }


/* ================================================================ */
/*                                                                  */
/* set_sample_size                                                  */
/*                                                                  */
/* ================================================================ */
int dts2070_set_sample_size ( long no_of_samples )/* num of samples to take*/
{
  sprintf ( temp, "%ld", no_of_samples );
  return dts2070_set_dts_parameter ( ":ACQ:COUN", temp );
  }


int dts2070_activate_pulse_finder ( void )
{
  int i;

  /* clear the trigger bit */
  i = dts2070_poll_the_dts ( &poll_status[gpib_device] );
  if ( i )
    return i;
  if ( poll_status[gpib_device] & TRG_BIT )
    {
    i = dts2070_request_and_obtain_asc ((char *)  ":TER?", scratch );
    if ( i )
      return i;

    i = dts2070_poll_while_mask_true ( SHORT_TIME, TRG_BIT );
    if ( i )
      return i;
    }

  i = dts2070_command_488 (":ACQ:LEV" );
  if ( i == DTS_ERR_OPER_FAIL )
    return DTS_ERR_PULSE_FAIL;
  if ( i )
    return i;

  /* Wait for command to be processed (trigger set) */
  i = dts2070_poll_until_mask_true ( PULSE_TIME, TRG_BIT );
  if ( i == DTS_ERR_OPER_FAIL )
    return DTS_ERR_PULSE_FAIL;

  return i;
  }


int dts2070_set_start_voltage ( double voltage )
{
  if ( voltage < MIN_VOLTAGE )
    voltage = MIN_VOLTAGE;
  else if ( voltage > MAX_VOLTAGE )
    voltage = MAX_VOLTAGE;

  sprintf ( scratch, "%7.4f", voltage );
  strcpy ( cmd_tmp, ":CHANSTAR:LEV" );
  strcat ( cmd_tmp, scratch );
  return dts2070_talk_488 ( cmd_tmp );
  }


int dts2070_set_stop_voltage ( double voltage )
{
  if ( voltage < MIN_VOLTAGE )
    voltage = MIN_VOLTAGE;
  else if ( voltage > MAX_VOLTAGE )
    voltage = MAX_VOLTAGE;

  sprintf ( scratch, "%7.4f", voltage );
  strcpy ( cmd_tmp, ":CHANSTOP:LEV" );
  strcat ( cmd_tmp, scratch );
  return dts2070_talk_488 ( cmd_tmp );
  }


int dts2070_set_filter_maximum ( double maximum )
{
  sprintf ( scratch, "%15.12f", maximum );
  strcpy ( cmd_tmp, ":DISP:FILTMAX" );
  strcat ( cmd_tmp, scratch );
  return dts2070_talk_488 ( cmd_tmp ); /* talk_488 change                  */
  }


int dts2070_set_filter_minimum ( double minimum )
{
  sprintf ( scratch, "%15.12f", minimum );
  strcpy ( cmd_tmp, ":DISP:FILTMIN" );
  strcat ( cmd_tmp, scratch );
  return dts2070_talk_488 ( cmd_tmp ); /* talk_488 change                  */
  }


/* ================================================================ */
/*                                                                  */
/* dts2070_set_burst_timeout                                        */
/*                                                                  */
/* ================================================================ */
int dts2070_set_burst_timeout ( long count )/* number of 50mS ticks to wait*/
{
  sprintf ( temp, "%ld", count );
  return dts2070_set_dts_parameter ( ":SYST:TIM", temp );
  }


int dts2070_turn_filter_off ( void )
{
  return dts2070_talk_488 ( ":DISP:FILTOFF" );
  }


int dts2070_turn_filter_on ( void )
{
  return dts2070_talk_488 ( ":DISP:FILTON" );
  }


int dts2070_acquire_meas ( int func, double *avg, double *std_dev )
{
  int i;

  *avg = 0.0;
  *std_dev = 0.0;

  if ( func > 10 || func < 1 )
    return DTS_ERR_BAD_DATA;

  sprintf ( cmd_tmp, ":ACQ:MEAS %s", DtsFunctions[func] );
  i = dts2070_request_and_obtain_asc ( cmd_tmp, scratch );
  if ( i == DTS_ERR_OPER_FAIL )
    return DTS_ERR_BURST_FAIL;
  if ( i )
    return i;

  if ( sscanf ( scratch, "%lf%lf", avg, std_dev ) != 2 )
    return DTS_ERR_BAD_SCAN;

  return dts2070_poll_the_dts ( &poll_status[gpib_device] );
  }


/* Modeled after dts2070_talk_488 in terms of protocol, Ovi's attempt to create a 
MEAS:DATA command implemented to get entire set of data and not the data's statistical
analysis.*/
int dts2070_meas_data ( unsigned char* data , int *size, void (*start_pg)())     /* Command to send to the DTS       */
{
  int i;

  /* Make sure MAV is off before request. */
  poll_status[gpib_device] = 0;                     /* check for MAV bit                */
  if ( ( i = dts2070_poll_the_dts ( &poll_status[gpib_device] ) ) ) return i ;
  if ( poll_status[gpib_device] ) {
    if ( ( i = dts2070_command_488 ("*CLS" ) ) ) return i ;
    if ( ( i = dts2070_poll_while_mask_true ( SHORT_TIME, poll_status[gpib_device] ) ) ) return i;
  }

   /* clear the trigger bit */
  if ( ( i = dts2070_request_and_obtain_asc ((char *)  ":TER?", scratch ) ) ) return i ;
  if ( ( i = dts2070_poll_while_mask_true ( SHORT_TIME, TRG_BIT ) ) ) return i ;
  if ( poll_status[gpib_device] & ESB_BIT )
    if ( ( i = dts2070_get_esr ( &esr[gpib_device] ) ) ) return i ;
  dts2070_set_burst_timeout ( 1000 ); /* should be 4 seconds */
  if ( ( i = dts2070_command_488 ("*TRG" ) ) ) return i ;

  /* hard-coded delay at top of start_pg will allow DTS to get set, I should do it here and poll the DTS instead
  but I don't know how - so until I figure it out, we'll just have to wait, won't we ?
  */
  (*start_pg)() ;

  if ( ( i = dts2070_poll_until_mask_true ( LONG_TIME, TRG_BIT ) ) == DTS_ERR_OPER_FAIL ) return DTS_ERR_BURST_FAIL ;
  if ( poll_status[gpib_device] & ESB_BIT ){
    if ( ( i = dts2070_get_esr ( &esr[gpib_device] ) ) == DTS_ERR_OPER_FAIL ) return DTS_ERR_BURST_FAIL ;
    if ( i ) return i;
  }

  /* Send command */
#if DOUBLE_DATA
  sprintf ( cmd_tmp, "%s", ":MEASure:DATA?" );
#else
  sprintf ( cmd_tmp, "%s", ":MEASure:DATA4?" );
#endif
  if ( ( i = dts2070_command_488 ( cmd_tmp ) ) ) return i ;

  /* Check for MAV bit */
  poll_status[gpib_device] = 0;
  if ( ( i = dts2070_poll_until_mask_true ( LONG_TIME, ESB_BIT | MAV_BIT ) ) ) return i;
  if ( poll_status[gpib_device] & MAV_BIT ) {
    ( void ) ibrd( dts_device_no[gpib_device], data, ( unsigned long ) ( *size ) );
    if ( ThreadIbsta() & IBSTA_ERROR ) {
      if ( ThreadIbsta() & IBSTA_TIMEO ) return DTS_ERR_TIMEOUT;
      else return DTS_ERR_READ_FAIL;
    }
    *size = ThreadIbcnt() ;
  }
  if ( poll_status[gpib_device] & ESB_BIT )
    if ( ( i = dts2070_get_esr ( &esr[gpib_device] ) ) ) return i ;

  return 0;
  }

#ifdef __cplusplus
}
#endif


