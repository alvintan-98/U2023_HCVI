/******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 */

static const char sccsidname   [] = "%Z% \n%Z%CX Wrapper - %M%\n";
static const char sccsidversion[] = "%Z%\tVersion: %I%\n";
static const char sccsiddate   [] = "%Z%\tLast Modified: %G%\n%Z% \n";

#include <dlfcn.h>

#include <climits>
#include <cstdio>

#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <math.h>
#include <ctype.h>

#ifndef TESTAPP_API
#define TESTAPP_API
#endif

#include "extm_tm_types.h"

#include "cx_ops.h"
#include "extm_common.h"
#include "extm_cx_wrapper.h"

#include <byteswap.h>


#include "Sba/SbaIDriver.h"
#include "Ddp/Ddp.h"
#include "Gpib/Gpib.h"
#include "SystemInit.h"
#include "TesterApi.h"
//#include "IDriver.h"
#include "StepBusIo.h"

//#include "Sba/SbaBoard.h"
#include "MeterMan/MeterMan.h"

#include "DataTransfer.h"
#include "Source/IDrivers/Inventory/InstrumentConfig.h"

#define CX_DIAG_PASS    1
#define DEBUG_CODE( c ) c

#define CX_MAX_SITES 512

static unsigned short instrument;

static SYS_TYPE SysType = SYS_ANYCX;

unsigned short ExtmID = TM_EXTM_05;
PINMAP_STRUCT    extm_pinmap;


unsigned short StartOpcode = CX_FIRST_OPCODE;
unsigned short EndOpcode   = CX_LAST_OPCODE;
static int useStiDlog=0;

DRIVER_API int CheckForDutSitePowerCycle(); // defined in InitTester.h

static int ValidateCageCx ( const int cage )
{
   if ( SysType == SYS_ANYCX )
      SysType = ::GetSysType ();

   switch ( SysType )
   {
   case SYS_UNKNOWN:
       StiTraceForEnvision ("Unknown tester type.", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
       return -1;

   case SYS_COBRA:
       if ( cage == 5440 )
           return 1;

       if ( cage >= 0 && cage <= 3 )
           return cage + 1;

       StiTraceForEnvision ("Invalid cage number (possible values are 0..3).", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
       return -1;
   case SYS_MX:
   case SYS_MX20C:
       if ( cage == 5440 )
           return 1;

       if (SysType==SYS_MX20C)
        return 1; //to emulate CX behavior (where cage parameter is ignored)

       if ( cage >= 0 && cage <= 1 )
           return cage + 1;

       StiTraceForEnvision ("Invalid cage number (possible values are 0 and 1).", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
       return -1;   
   default:
//     if ( cage == 5440 )
           return 0;

//     char buffer[256];
//     sprintf ( buffer, "%s tester does not support multiple cages.", StiInstrumentConfig::GetSysTypeString(SysType) );
//     StiTraceForEnvision (buffer, STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
//     return -1;
   }
}

bool extm_init_wrapper ( void )
{
  extm_pinmap.data=NULL;
  if ( ! InstallDriver ( EXTM_DRIVER_CX, TM_EXTM_05 ) )
    return false;
  
  ValidateDriver ( ExtmID );

    AllowNotCalibratedSystem=1;

    if ( getenv ("STIEXTM_CALIBRATION_NEEDED") != NULL )    
    {
        StiTraceForEnvision ("STIEXTM_CALIBRATION_NEEDED detected: Not calibrated system would not be allowed to run.", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
        AllowNotCalibratedSystem=0;
    }
    else 
        if ( getenv ("STIEXTM_CALIBRATION_PROMPT") != NULL )    
        {
            StiTraceForEnvision ("STIEXTM_CALIBRATION_PROMPT detected: User would be asked about not calibrated system.", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
            AllowNotCalibratedSystem=-1;
        }

  return true;
}

bool extm_reset_wrapper ( void )
{
  ValidateDriver ( ExtmID );
  return true;
}


void extm_activate_head(unsigned short head)
{
  //Stub for now until we figure out what we need to do 
  // to activate/deactivate a head
  //  printf("CX: Activate head=%x\n",head);
// lets check for power cycles
//    extm_check_power();

#ifdef OBS  //RJN
//In pmos, they eliminated activate head and the 
//extm_set/clr_tip functions were added below
//However, they send down 1 activate head after the 
//drivers are loaded to set head 1 active in all TM's.
//We can still check power, but should not turn on light
 if (head!=0)
      SbaSetTIPLed (TRUE);

  if (head==0)
      SbaSetTIPLed (FALSE);
#endif

}

//Following functions were added for PMOS to control TIP light
//because they stopped using activate head
int extm_set_tip(void)
{
    extm_check_power();
    SbaSetTIPLed(TRUE);
    return(EXTM_PASS);
}
int extm_clr_tip(void)
{
    extm_check_power();
    SbaSetTIPLed(FALSE);
    return(EXTM_PASS);
}

void extm_reinitialize_cookie(void)
{
  //Stub for now until we figure out what to do when
  // a test program is unloaded
    unsigned short tm;
    
    FaultStatus = EXTM_FAULT_STATUS_ACTIVE;
    ResetDigitalMap();

    StiDdp ddp;
    ddp.UnMap();

    SystemShutdown();
    DutSiteReset=false;
    SystemStartup();
      
    for (tm = TM_EXTM_01; tm <= TM_EXTM_10; tm++ )
        InvalidateDriver ( tm );

    tcLog(EXTM_P_FILE|EXTM_P_PRT, "Got CX Reinitialize cookie\n");
    if (extm_pinmap.data)
        {
        tcLog(EXTM_P_FILE|EXTM_P_PRT,"Reinit cookie: cx. freeing pinmap buf: %0*p\n", 2 + int(sizeof(WORD *)<<1), extm_pinmap.data);
        free((void *)extm_pinmap.data);
    extm_pinmap.data=NULL;
        }

}

extern int cx_obsolete (void);

EXTM_FPTR extm_func[] = 
{ 
  cx_trace_reg_on,      // CX_OP_TRACE_REG_ON
  cx_trace_reg_off,     // CX_OP_TRACE_REG_OFF
  cx_set_reg,           // CX_OP_SET_REG
  cx_read_reg,          // CX_OP_READ_REG
  cx_meter_init,        // CX_OP_METERINIT
  cx_meter_level,       // CX_OP_MLEVEL
  cx_meter_current,     // CX_OP_MCURRENT
  cx_meter_voltage,     // CX_OP_MVOLTAGE
  cx_init,              // CX_OP_INIT
  cx_start_diag,        // CX_OP_START_DIAG
  seq_trigger_system_line, // CX_OP_SYNCTRIGGER
  cx_sync_read,         // CX_OP_SYNCREAD
  cx_sync_reset,        // CX_OP_SYNCRESET

  cx_fault_read,        // CX_OP_READFAULT
  cx_fault_disable,     // CX_OP_DISFAULTS
  cx_fault_enable,      // CX_OP_ENFAULTS

  gpib_init,            // CX_OP_GPIBINIT
  gpib_listen,          // CX_OP_GPIBLISTEN
  gpib_clear,           // CX_OP_GPIBCLEAR
  gpib_timeout,         // CX_OP_GPIBTIMEOUT
  gpib_remote,          // CX_OP_GPIBREMOTE
  gpib_untalk,          // CX_OP_GPIBUNTALK
  gpib_trigger,         // CX_OP_GPIBTRIGGER
  gpib_poll,            // CX_OP_GPIBPOLL
  gpib_talk,            // CX_OP_GPIBTALK

  cx_set_shadow,        // CX_OP_SETSHADOW

  seq_define,           // CX_OP_SEQDEFINE
  seq_end,              // CX_OP_SEQEND
  seq_time,             // CX_OP_SEQTIME
  seq_start,            // CX_OP_SEQSTART
  seq_wait,             // CX_OP_SEQWAIT
  seq_stop,             // CX_OP_SEQSTOP
  seq_start_timer,      // CX_OP_SEQTIMER
  seq_timer_wait,       // CX_OP_SEQTIMERWAIT
  cx_obsolete,          // CX_OP_SEQTRIGGER
  cx_obsolete,          // CX_OP_SEQTRIGGERWAIT
  cx_obsolete,          // CX_OP_SEQTRIGGERCLEAR
  seq_trigger_read,     // CX_OP_SEQTRIGGERREAD
  cx_obsolete,          // CX_OP_SEQMEMORYREAD

  cx_obsolete,          // CX_OP_SEQCONNOUTPUT
  cx_obsolete,          // CX_OP_SEQCONNINPUT
  cx_obsolete,          // CX_OP_SEQDISCONNOUTPUT
  cx_obsolete,          // CX_OP_SEQDISCONNINPUT

  cx_obsolete,          // CX_OP_SEQINPUTCLEAR
  cx_obsolete,          // CX_OP_SEQMEMCLEAR

  gpib_device,          // CX_OP_GPIB_DEVICE

  lib_load,             // CX_OP_LIBLOAD
  lib_param_add,        // CX_OP_PARAM_ADD
  lib_param_get,        // CX_OP_PARAM_GET
  lib_start,            // CX_OP_LIBSTART
  lib_unload,           // CX_OP_LIBUNLOAD
  lib_param_clear,      // CX_OP_PARAM_CLEAR

  stabletimeindex,      // CX_OP_STABLETIMEINDEX

  cx_set_shadow_flag,   // CX_OP_SET_SHADOW_FLAG
  cx_clear_shadow_flag, // CX_OP_CLEAR_SHADOW_FLAG

  cx_connect_abus_cal_relays,    // CX_OP_CONNECT_ABUS_CAL_RELAYS,
  cx_disconnect_abus_cal_relays, // CX_OP_DISCONNECT_ABUS_CAL_RELAYS,
  cx_connect_abus_dut_relays,    // CX_OP_CONNECT_ABUS_DUT_RELAYS,
  cx_disconnect_abus_dut_relays, // CX_OP_DISCONNECT_ABUS_DUT_RELAYS,
  cx_connect_abus_sys_relays,    // CX_OP_CONNECT_ABUS_SYS_RELAYS,
  cx_disconnect_abus_sys_relays, // CX_OP_DISCONNECT_ABUS_SYS_RELAYS,
  cx_disconnect_abus,            // CX_OP_DISCONNECT_ABUS,
  cx_enable_local_dlog,          // CX_OP_ENABLE_LOCAL_DLOG,
  cx_disable_local_dlog,         // CX_OP_DISABLE_LOCAL_DLOG,
  cx_connect_cal_dvm,            // CX_OP_CONNECT_CAL_DVM
  cx_disconnect_cal_dvm,         // CX_OP_DISCONNECT_CAL_DVM
  cx_read_dutsite,               // CX_OP_READ_DUTSITE,
  cx_set_dutsite,                // CX_OP_SET_DUTSITE,
  cx_obsolete,                   // CX_OP_READ_BOX,
  cx_obsolete,                   // CX_OP_SET_BOX,
  cx_read_eeprom,                // CX_OP_READ_EEPROM,

  seq_connect_system_sync,       // CXSS_OP_RECEIVE
  seq_disconnect_system_sync,    // CXSS_OP_DISCONN
  seq_connect_system_cage,       // CXSS_OP_MASTER
  seq_connect_system_drive,      // CXSS_OP_DRIVE
  seq_disconnect_system_drive,   // CXSS_OP_UNDRIVE
  seq_connect_system_line,       // CXSS_OP_DRIVEN
  seq_connect_cpu_trigger,       // CXSS_OP_TCONN
  seq_disconnect_cpu_trigger,    // CXSS_OP_TDISCONN
  seq_connect_output_trigger,    // CXSS_OP_OCONN
  seq_disconnect_output_trigger, // CXSS_OP_ODISCONN
  seq_connect_input_trigger,     // CXSS_OP_ICONN
  seq_disconnect_input_trigger,  // CXSS_OP_IDISCONN
  seq_initialize_system,         // CXSS_OP_INIT
  seq_output_trigger_set,        // CXSS_OP_SETTRIGGER
  seq_output_trigger_clear,      // CXSS_OP_OUTPUTCLEAR
  seq_input_trigger_clear,       // CXSS_OP_INPUTCLEAR
  seq_input_trigger_wait,         // CXSS_OP_TRIGGERWAIT

  cx_set_pattern_path            // CX_OP_SET_PATTERN_PATH
};


/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are functions that provide maintenance support for
 ***   CX instrument
 ***    
 **************************************************************************
 **************************************************************************
 */

/* handler for obsolete opcodes */
extern BOOL IgnoreFaultStatus;

int cx_obsolete (void)
{
    StiTraceForEnvision ( "Obsolete opcode encountered. Please, recompile and execute again.", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
    FaultStatus = EXTM_FAULT_STATUS_ACTIVE; // Reenable faults so program will always stop.
    return EXTM_FAULT;
}


/* make dlog file name */

static void make_dlog_name (char *fname, char *instr, ULONG flag)
{
const char *cal_dir = "/dlog/";
const char *oper_string;
char *in_name;

        if ( flag & CX_START_CHECKER )
        oper_string = "check";
        else if ( flag & CX_START_CALIBRATION )
        oper_string = "cal";
        else if ( flag & CX_START_VERIFY )
        oper_string = "verify";
        else oper_string = "test";

// remove the entry point from the instrument string (if it is there)

    in_name = strdup (instr);
    char* l;
    strtok_r (in_name, " ", &l);

    sprintf(fname, "%s%s%s_%s_dlog.txt", tester_dir, cal_dir, in_name, oper_string);
    free (in_name);

}

int cx_start_diag (void)
{
  ULONG flag;
  UINT x, slot;
  int i;
  int boards_reset[OEM_TOTAL_HSS_SLOTS];
  USHORT passes = TRUE, pass;
  USHORT passdata[OEM_TOTAL_HSS_SLOTS];
  char * file_name = NULL;
  char dlog_fname[128];
  FILE *dlog_file;
  char * diag_name = NULL;
  VERIFY_TYPE vtype;

  //DiagDlogFlag=1;
  if (!useStiDlog)
    StiDeviceTestObject::EnableExternalDlog (TRUE);
  useStiDlog=0; //clear flag
  for ( x=0; x < OEM_TOTAL_HSS_SLOTS; x++ )
    passdata[x] = TRUE;

  flag = getLWdFrmAP();

  diag_name = get_string();                   // DIAG NAME

  if ( flag & CX_START_FILE )
    file_name=get_string();
  else
  {
    make_dlog_name (dlog_fname, diag_name, flag);
    file_name = dlog_fname;
  }
  if (useStiDlog)
  {
    dlog_file = fopen (file_name, "w");
    if (dlog_file != NULL)
    {
        StiTesterApi::SetFile (dlog_file);
    }
    else
    {
        char buffer[256];
        sprintf(buffer, "Failed to open dlog file \"%s\".", file_name);
        StiTraceForEnvision ( buffer, STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
    }
  }

  if ( flag & CX_START_CHECKER )
    vtype = CCV_CHECKER;
  else if ( flag & CX_START_CALIBRATION )
    vtype = CCV_CALIBRATION;
  else if ( flag & CX_START_VERIFY )
    vtype = CCV_VERIFY;
  else
    vtype = CCV_TEST;

  if ( flag & CX_START_FXDIAG )
    vtype = (VERIFY_TYPE)(vtype + CCV_FXDIAG);
    
  if ( flag & CX_ALL_CHANS)
  {

      pass = FALSE;

      slot  = 0;        // slot = 0 means all slots
    
      pass = (USHORT) StartDiag (diag_name, slot, vtype, extm_abort_flag);    
    
      if ( pass != CX_DIAG_PASS)
      {
          passes = FALSE;
          passdata[0] = FALSE;
      }
  }
  else
  {
    for (x=0; x < OEM_TOTAL_HSS_SLOTS; x++)
      boards_reset[x] = 0;

    for (x=0; x<num_chans; x++)
    {
      if (chan_list[x] > OEM_TOTAL_HSS_SLOTS) {
          DiagDlogFlag=0;
          return(EXTM_FAULT);
      }
      
      slot = chan_list[x];
    
      if ( boards_reset[slot] == 0 ) {
          boards_reset[slot] = 1;
          pass = FALSE;

          //If slot specified then verify correct inst. is in slot
          if ((slot > 0) && (vtype != CCV_TEST)) { 
              char boardName[128];
              TESTHEAD_SLOT_TYPE slotType;

              sprintf(boardName,"");
              if (strstr(diag_name, "Checker")!=NULL) {
                  strncpy(boardName, diag_name, strstr(diag_name, "Checker")-diag_name);
                  boardName[strstr(diag_name, "Checker")-diag_name]='\0';
              }
              if (strstr(diag_name, "Calibration")!=NULL) {
                  strncpy(boardName, diag_name, strstr(diag_name, "Calibration")-diag_name);
                  boardName[strstr(diag_name, "Calibration")-diag_name]='\0';
              }
              if (strstr(diag_name, "Verify")!=NULL) {
                  strncpy(boardName, diag_name, strstr(diag_name, "Verify")-diag_name);
                  boardName[strstr(diag_name, "Verify")-diag_name]='\0';
              }
              for (i=0; i < 127; i++) {
                  boardName[i] = tolower(boardName[i]);
              }        
              slotType=StiInstrumentConfig::BoardStringToType(boardName);
              if (GetSlotType(slot) != slotType) {
                  printf ("Slot: %d, does not contain a %s \n", slot, boardName);
                  pass = CCV_INCOMPLETE;
              }
          } 
          if (pass == FALSE) {
              pass = (USHORT) StartDiag (diag_name, slot, vtype, extm_abort_flag);    
          }
          if ( pass != CX_DIAG_PASS)
          {
            passes = FALSE;
            passdata[slot] = FALSE;
          }
      }      
    }
  }
  if (useStiDlog && (dlog_file != NULL))
  {
        fclose (dlog_file);
  }
 
  if ( flag & CX_RETURN_STATUS )
    add_data_buffer (&passes, sizeof (USHORT), false);
  else if ( flag & CX_RETURN_RESULTS )
    add_data_buffer (passdata, sizeof (USHORT) * OEM_TOTAL_HSS_SLOTS, false );
  
//  DiagDlogFlag=0;
  StiDeviceTestObject::EnableExternalDlog (FALSE);
  return(EXTM_PASS);
}

int cx_trace_reg_off (void) // CX_OP_TRACE_DDP
{
  /*STITRACE flag;
  flag = (STITRACE)*/ getLWdFrmAP();
  ::SetTraceFilter (0xFFFFFFFE);
  return (EXTM_PASS);
}

int cx_trace_reg_on (void) // CX_OP_TRACE_DDP
{
  /*STITRACE flag;
  flag = (STITRACE)*/ getLWdFrmAP();
  ::SetTraceFilter (0xFFFFFFFF);
  return (EXTM_PASS);
}

int cx_set_reg (void) // CX_OP_SET_REG
{
  //int flag;
  unsigned short offset, slot, data;
  Sba sba;

  /*flag =*/ getLWdFrmAP(); //Dummy not used
  offset=getWdFrmAP();
  slot=getWdFrmAP();
  data=getWdFrmAP();

  sba.WriteRegister (slot, offset, data);

  return (EXTM_PASS);
}

int cx_read_reg (void) // CX_OP_SET_REG
{
  int flag;
  unsigned short offset, slot;
  USHORT data;
  BOOL preRead;
  Sba sba;
  char buffer[126];

  //flag will be either 0 or CX_NO_PREREAD
  //if "no preread" in syntax

  flag = getLWdFrmAP(); 
  if ( flag & CX_NO_PREREAD )
    preRead = FALSE;
  else
    preRead = TRUE;
  offset=getWdFrmAP();
  slot=getWdFrmAP();

  sba.ReadRegister (slot, offset, &data, preRead);

  add_data_buffer ( &data, sizeof(USHORT), false );
  return (EXTM_PASS);
}

int init_cx (bool hotswitch)
{
    int init_status;
    unsigned short tm;
    init_status=1;
/*
    if (hotswitch)
        init_status=CheckForPowerCycle();
    else
    {
        init_status = -2;
        SystemShutdown();
        SystemStartup();
    }

    if (init_status == -1)
    {
      for (tm = TM_EXTM_01; tm <= TM_EXTM_10; tm++ )
        InvalidateDriver ( tm );
    }
*/
    StiTraceForEnvision ("Syntax is obsolete, and no longer supported in this release.\n", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
    return (init_status);
}

int cx_init ( void )              // CX_OP_INIT
{
  UINT flag;
  int status;

  flag = getLWdFrmAP();

  switch ( (flag&(~0x8000)) )
  {
  case 0: status = init_cx ( true ); break;
  case 1: status = init_cx ( false); break;
  case 3: status = CheckForDutSitePowerCycle (); break;
  }

  if ( flag & 0x8000 )
    add_data_buffer ( &status, sizeof (int), false );

  return (EXTM_PASS);
}

int cx_meter_init ( void )        // CX_OP_METERINIT
{
  UINT flag;
  USHORT adr,eosMode,eosChar;
  MeterMan meter;
  STISTATUS code;
  Gpib gpib;
  
  flag = getLWdFrmAP();
  adr  = getWdFrmAP();

  if(!flag)
    code = meter.BoxInit(adr);
  else{
    eosMode=getWdFrmAP();
    eosChar=getWdFrmAP();
    code=gpib.SendDeviceClear(FALSE, adr);
    if(code!=STISTATUS_OK)
      return (EXTM_FAULT);
    code=gpib.SetEosCharAndMode(adr, eosMode, eosChar);
    if(code!=STISTATUS_OK)
      return (EXTM_FAULT);
  }
  if ( code == STISTATUS_OK )
    return (EXTM_PASS);
  else
    return (EXTM_FAULT);
}

int cx_meter_level ( void )       // CX_OP_MLEVEL
{
    UINT flag;
    USHORT adr;
    MeterMan meter;
    double  result,
            freq = -1.0;
    float   level = -30.0;

    flag = getLWdFrmAP();
    adr  = getWdFrmAP();

    if ( flag & CX_URV5_FREQ )
        freq = getDblFrmAP();

    if ( flag & CX_URV5_LEVEL )
        level = getFltFrmAP();

    result = meter.MeasureDbmURV5( adr, freq, level );

    add_data_buffer (&result, sizeof(double), false);

    return EXTM_PASS;
}

int cx_meter_current ( void )     // CX_OP_MCURRENT
{
  //UINT flag;
  USHORT adr;
  double range, resol;
  MeterMan meter;
  double result;
  
  /*flag  =*/ getLWdFrmAP();
  adr   = getWdFrmAP();
  range = getDblFrmAP();
  resol = getDblFrmAP();

  result = meter.MeasureCurrentDC34401A(adr, range, resol);

  add_data_buffer (&result, sizeof(double), false);

  return (EXTM_PASS);
}

int cx_meter_voltage ( void )     // CX_OP_MVOLTAGE
{
  //UINT flag;
  USHORT adr;
  double range, resol;
  MeterMan meter;
  double result;
  
  /*flag  =*/ getLWdFrmAP();
  adr   = getWdFrmAP();
  range = getDblFrmAP();
  resol = getDblFrmAP();

  result = meter.MeasureVoltageDC34401A(adr, range, resol);

  add_data_buffer (&result, sizeof(double), false);

  return (EXTM_PASS);
}

int cx_sync_read ( void )         // CX_OP_SYNCREAD
{
  UINT flag;
  SYNCBUS_LINE sync;
  USHORT result;
  BOOL triggered;
  Sba sba;

  flag = getLWdFrmAP();

  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL; 
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
      	triggered = sba.IsSyncBusTriggered(SBASLOT, (SYNCBUS_LINE)(lines[i] - 1)); // uses SSBI write, therefore slot doesn't matter
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	sync =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	sync = (SYNCBUS_LINE) getLWdFrmAP();
	
    triggered = sba.IsSyncBusTriggered(SBASLOT, sync); // uses SSBI write, therefore slot doesn't matter
  }

  result = (triggered)?TRUE:FALSE;

  add_data_buffer (&result, sizeof (result), false);

  return (EXTM_PASS);
}

int cx_sync_reset ( void )        // CX_OP_SYNCRESET
{
  STISTATUS code;
  UINT flag;
  SYNCBUS_LINE sync;
  Sba sba;

  flag = getLWdFrmAP();
  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL; 
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
      	code = sba.ResetSyncBusTriggerDetect   (SBASLOT, (SYNCBUS_LINE)(lines[i] - 1)); // uses SSBI write, therefore slot doesn't matter
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	sync =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	sync = (SYNCBUS_LINE) getLWdFrmAP();
    code = sba.ResetSyncBusTriggerDetect   (SBASLOT, sync);
  }


  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);
  else
    return (EXTM_PASS);
}
  
int StartEmulation( int slots, EXTM_BOARD_ENTRY * boards)
{
    int i;
    char partNum[20];
    TESTHEAD_SLOT_TYPE slotType;
    for (i=0;i<slots;i++)
    {
        sprintf(partNum,"%3d-%4d",boards[i].pfx,boards[i].id);
        slotType=SlotTypeFromPartNumber(partNum);
        if (slotType!=TH_SLOT_EMPTY)
            SetRequiredBoard(boards[i].slot,slotType);      
    }
    ForceEmulation();
    SystemStartup();
    return (EXTM_PASS);
}

int cx_fault_read ()        // CX_OP_READFAULT
{
  //UINT flag;
  USHORT lf;

  /*flag =*/ getLWdFrmAP();
  lf = LastFault;

  add_data_buffer (&lf, sizeof(USHORT), false);

  return (EXTM_PASS);
}
  
int cx_fault_disable ()     // CX_OP_DISFAULTS
{
  /*UINT flag;
  flag  =*/ getLWdFrmAP();

  FaultStatus = EXTM_FAULT_STATUS_DISABLED;

  return (EXTM_PASS);
}

int cx_fault_enable ()      // CX_OP_ENFAULTS
{
  /*UINT flag;
  flag =*/ getLWdFrmAP();

  FaultStatus = EXTM_FAULT_STATUS_ACTIVE;

  return (EXTM_PASS);
}
  
#define READ_GPIB_TIMEOUT(_gpib,_address)                         \
  if (flag & CX_READ_GPIB_TIMEOUT )                               \
  {                                                               \
     USHORT timeout = (_gpib).TimeOutFlagState ( _address );      \
     add_data_buffer (&timeout, sizeof (USHORT), false);          \
  }

int gpib_init ()            // CX_OP_GPIBINIT
{
  STISTATUS code;
  //UINT flag;
  Gpib gpib;

  /*flag =*/ getLWdFrmAP();

  code = gpib.Init();

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);
  else
    return (EXTM_PASS);
}  

int gpib_device ()
{
  STISTATUS code;
  Gpib gpib;
  USHORT addr, status;
  short dstatus;

  getLWdFrmAP();  // Flag
  addr = getWdFrmAP();

  code = gpib.DeviceListening(addr, &dstatus);

  if ( code == STISTATUS_OK )
  {
    status = dstatus;
    add_data_buffer (&status, sizeof (USHORT), false);
    return (EXTM_PASS);
  }
  else
    return (EXTM_FAULT);
}
union bits_32
{
    char c[4];
    unsigned long b32;
};
union bits_dbl
{
    char c[8];
    double b64;
};

int gpib_listen()          // CX_OP_GPIBLISTEN
{
  STISTATUS code;
  UINT flag,i;
  USHORT address, bytes,elements;
  USHORT * listen,  * data_ptr,*wd_ptr=NULL;
  unsigned long * convert;
  double * dp;
  char *lc;
  Gpib gpib;
 
  union bits_32 BE,LE;
  union bits_dbl DBE,DLE;

  flag    = getLWdFrmAP();
  address = getWdFrmAP();

  //If old syntax, then bytes contains number of bytes
  //If new syntax (read binary into float or double or int), then bytes = number of elements

  if ( !(flag & (CX_LISTEN_FLOAT+CX_LISTEN_DOUBLE+CX_LISTEN_INTEGER)) ||     //if old syntax
       ( (flag & (CX_LISTEN_FLOAT+CX_LISTEN_DOUBLE+CX_LISTEN_INTEGER)) && (flag & CX_PARAM_ARRAY)) )  //New syntax and array
      elements=bytes   = getWdFrmAP();
  else
      elements=bytes=1;   ///If scalar INT or FLT or DBL, set to 1 element



  //SPR 107559
  //Data we return goes into string. First byte is Max size and 2nd is current size.
  //We were returning zero for max size. Quick fix is to return bytes for both and document
  //the fact the user should alsways request MAX_STRING size so string does not get 
  //corrupted.

  //For Floats, doubles, integers, user specifies number of elements
  if(flag & CX_LISTEN_FLOAT){
    listen = data_ptr = (USHORT *) calloc (bytes + 1, sizeof(float)); //+1 is because gpib.Listen adds null character
    bytes*=sizeof(float);
  }
  else if(flag & CX_LISTEN_DOUBLE){
    listen = data_ptr = (USHORT *) calloc (bytes + 1, sizeof(double)); 
    bytes*=sizeof(double);
  }
  else if(flag & CX_LISTEN_INTEGER){
    listen = data_ptr = (USHORT *) calloc (bytes + 1, sizeof(int)); 
    bytes*=sizeof(int);
  }
  else{
    listen = data_ptr = (USHORT *) calloc (sizeof(char) * bytes + 3, sizeof(char)); //+3 is for 1st 2 bytes of string + null  char
    if(!listen)
      return(EXTM_FAULT);
    *(USHORT *)listen++ = bytes+(bytes*256);
  }

  if(!listen)
    return(EXTM_FAULT);

  code = gpib.Listen(address, (char *)listen, bytes);
 
  if ( code != STISTATUS_OK )
  {
    free (data_ptr);
    return (EXTM_FAULT);
  }
  else
  {
    if(flag & CX_PARAM_WORD){
      wd_ptr=(USHORT *) calloc(sizeof(USHORT)* (bytes+1) , sizeof(char));
      lc=(char *)listen;
      for(i=0; i<bytes; i++)
        wd_ptr[i]=(USHORT)lc[i];
      free(data_ptr);
      add_data_buffer(wd_ptr,bytes*2);
    }
    else if( (flag & CX_LISTEN_FLOAT) || (flag & CX_LISTEN_INTEGER)){
#ifdef Linux
      if( !(flag & CX_LISTEN_LITTLE_ENDIAN)){  //Need to convert from big endian
          convert=(unsigned long *)data_ptr;
          for(i=0; i<elements; i++){
              BE.b32 =convert[i];
              LE.c[0]=BE.c[3];
              LE.c[1]=BE.c[2];
              LE.c[2]=BE.c[1];
              LE.c[3]=BE.c[0];
              convert[i]=LE.b32;
          }
      }
#else
      if(flag & CX_LISTEN_LITTLE_ENDIAN){  //Need to convert from littl endian to big
          convert=(unsigned long *)data_ptr;
          for(i=0; i<elements; i++){
              LE.b32 =convert[i];
              BE.c[0]=LE.c[3];
              BE.c[1]=LE.c[2];
              BE.c[2]=LE.c[1];
              BE.c[3]=LE.c[0];
              convert[i]=BE.b32;
          }
      }
#endif             
      add_data_buffer(data_ptr,bytes);
    }
    else if(flag & CX_LISTEN_DOUBLE){
#ifdef Linux
      if( !(flag & CX_LISTEN_LITTLE_ENDIAN)){  //Need to convert from big endian
          dp=(double *)data_ptr;
          for(i=0; i<elements; i++){
              DBE.b64 =dp[i];
              DLE.c[0]=DBE.c[7];
              DLE.c[1]=DBE.c[6];
              DLE.c[2]=DBE.c[5];
              DLE.c[3]=DBE.c[4];
              DLE.c[4]=DBE.c[3];
              DLE.c[5]=DBE.c[2];
              DLE.c[6]=DBE.c[1];
              DLE.c[7]=DBE.c[0];
              dp[i]=DLE.b64;
          }
      }
#else
      if(flag & CX_LISTEN_LITTLE_ENDIAN){  //Need to convert from littl endian to big
          dp=(double *)data_ptr;
          for(i=0; i<elements; i++){
              DLE.b64 =dp[i];
              DBE.c[0]=DLE.c[7];
              DBE.c[1]=DLE.c[6];
              DBE.c[2]=DLE.c[5];
              DBE.c[3]=DLE.c[4];
              DBE.c[4]=DLE.c[3];
              DBE.c[5]=DLE.c[2];
              DBE.c[6]=DLE.c[1];
              DBE.c[7]=DLE.c[0];
              dp[i]=DBE.b64;
          }
      }
#endif             
      add_data_buffer(data_ptr,bytes);
    }
    else
      add_data_buffer (data_ptr, bytes+2);
    READ_GPIB_TIMEOUT(gpib,address);
    return (EXTM_PASS);
  }
}  

int gpib_clear()           // CX_OP_GPIBCLEAR
{
  STISTATUS code;
  USHORT address;
  //UINT flag;
  Gpib gpib;

  /*flag  =*/ getLWdFrmAP();
  address = getWdFrmAP();

  if ( address == 0xffff )
    code = gpib.SendDeviceClear ( TRUE, address);
  else
    code = gpib.SendDeviceClear ( FALSE, address);

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);
  else
    return (EXTM_PASS);
}  

int gpib_timeout()         // CX_OP_GPIBTIMEOUT
{
  STISTATUS code;
  //UINT flag;
  USHORT address;
  double timeout;
  Gpib gpib;

  /*flag  =*/ getLWdFrmAP();
  address = getWdFrmAP();
  timeout = getDblFrmAP();

  code = gpib.SetTimeOut(address, timeout);

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);
  else
    return (EXTM_PASS);
}  

int gpib_remote()          // CX_OP_GPIBREMOTE
{
  STISTATUS code;
  BOOL flag;
  Gpib gpib;

  flag  = (BOOL) getLWdFrmAP();

  code = gpib.RemoteEnable(flag);

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);
  else
    return (EXTM_PASS);
}  

int gpib_untalk()          // CX_OP_GPIBUNTALK
{
  STISTATUS code;
  //UINT flag;
  Gpib gpib;

  /*flag  =*/ getLWdFrmAP();

  code = gpib.SetUntalkUnlisten();

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);
  else
    return (EXTM_PASS);
}  

int gpib_trigger()         // CX_OP_GPIBTRIGGER
{
  STISTATUS code;
  UINT flag;
  USHORT address;
  Gpib gpib;

  flag  = getLWdFrmAP();
  address = getWdFrmAP();

  code = gpib.SendTrigger(address);

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);
  else
  {
    READ_GPIB_TIMEOUT(gpib,address);
    return (EXTM_PASS);
  }
}  

int gpib_poll ()            // CX_OP_GPIBPOLL
{
  STISTATUS code;
  UINT flag;
  USHORT address, poll=0;
  char p[1];
  Gpib gpib;

  flag  = getLWdFrmAP();
  address = getWdFrmAP();

  if(flag & CXPOLL_EXISTENCE){
    code = gpib.PollStatusRegister(address, p);
    if(code == STISTATUS_OK)
      poll=1;
    add_data_buffer (&poll, sizeof (USHORT), false);
    return (EXTM_PASS);
  }

  code = gpib.PollStatusRegister(address, p);

  poll = p[0];

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);
  else
  {
    add_data_buffer (&poll, sizeof (USHORT), false);
    READ_GPIB_TIMEOUT(gpib,address);
    return (EXTM_PASS);
  }
}  

int gpib_talk ()             // CX_OP_GPIBTALK
{
  STISTATUS code;
  UINT flag;
  void * data;
  USHORT address;
  char * talk = NULL;
  ULONG addr;
  //ULONG points;
  ULONG length;
  Gpib gpib;
  void * dataArray;

  flag  = getLWdFrmAP();
  address = getWdFrmAP();

  if ( flag & CX_GPIB_BIN )
  {
    length     = getLWdFrmAP();
    data       = getVptrFrmAP();
    
    //points    = length / sizeof (USHORT);
    dataArray = malloc (length);
    memcpy ( dataArray, data, length );

    if ( flag & CX_GPIB_NOEOI )
      code = gpib.TalkNoEoi ( address, (char *)dataArray, length );
    else
      code = gpib.Talk( address, (char *)dataArray, length );

    free ( dataArray );
  }
  else
  {
    talk = get_string();

    if ( flag & CX_GPIB_NOEOI )
      code = gpib.TalkNoEoi(address, talk);
    else
      code = gpib.Talk(address, talk);
  }

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);
  else
    return (EXTM_PASS);
}  

int cx_set_shadow ()             // CX_OP_SETSHADOW
{
  //UINT flag;
  ULONG mode;

  /*flag  =*/ getLWdFrmAP();
  mode  = getLWdFrmAP();

  ::SetDiagnosticFlags ( mode );

  return (EXTM_PASS);
}

int seq_define ( void )
{
  //UINT flag;
  char * seqname = NULL;

  /*flag  =*/ getLWdFrmAP();
  seqname = get_string();

  if (seqname == NULL)
  {
    StiTraceForEnvision ("Cannot read sequencer name.", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
    return (EXTM_FAULT);
  }

  IDriver::StartSequenceRecording (seqname);

  return (EXTM_PASS);
}

int seq_end          ( void )
{
  UINT flag;
  ULONG addr;

  flag  = getLWdFrmAP();
  
  addr = IDriver::EndSequenceRecording();

  if ( flag )
    add_data_buffer ( &addr, sizeof (ULONG), false );

  return (EXTM_PASS);
}

int seq_time         ( void )
{
  //UINT flag;
  double time;

  /*flag  =*/ getLWdFrmAP();
  time  = getDblFrmAP();

  IDriver::SequenceWait(time);

  return (EXTM_PASS);
}

int seq_start        ( void )
{
  UINT flag;
  char * seqname = NULL;
  ULONG addr;
  bool  success;

  flag  = getLWdFrmAP();

  if ( flag )
  {
    seqname = get_string();

    if (seqname == NULL)
    {
      StiTraceForEnvision ("Cannot read sequencer name.", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
      return (EXTM_FAULT);
    }

    success = IDriver::StartSequence ( seqname );

    if ( !success )
    {
      StiTraceForEnvision ("Cannot find specified sequence.", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
      return (EXTM_FAULT);
    }

  }
  else
  {
    addr  = getLWdFrmAP();
    success = IDriver::StartSequence ( addr );

    if ( !success )
    {
      StiTraceForEnvision ("Cannot find specified sequence.", STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );
      return (EXTM_FAULT);
    }
  }
  
  return (EXTM_PASS);
}

int seq_wait         ( void )
{
  UINT flag;
  double timeout;
  UINT rstatus;
  USHORT status;

  flag  = getLWdFrmAP();

  if ( flag & CX_SEQ_TIMEOUT )
  {
    timeout = getDblFrmAP();
    rstatus = IDriver::WaitForSequencer(timeout);
  }
  else
  {
    rstatus = IDriver::WaitForSequencer();
  }

  if ( flag & CX_SEQ_STATUS )
  {
    if ( flag & CX_SEQ_RINT )
      add_data_buffer ( &rstatus, sizeof (UINT), false );
    else
    {
      status = rstatus;
      add_data_buffer ( &status, sizeof (USHORT), false );
    }
  }

  return (EXTM_PASS);
}

int seq_stop         ( void )
{
  /*UINT flag;
  flag  =*/ getLWdFrmAP();

  IDriver::AbortSequence();

  return (EXTM_PASS);
}

int seq_start_timer  ( void )
{
  UINT flag;
  double time;

  flag  = getLWdFrmAP();
  time  = getDblFrmAP();

  IDriver::StartSequenceTimer ((SEQUENCER_TIMER)flag, time);

  return (EXTM_PASS);
}

int seq_timer_wait   ( void )
{
  UINT flag;

  flag  = getLWdFrmAP();

  IDriver::WaitForSequenceTimer ((SEQUENCER_TIMER)flag);

  return (EXTM_PASS);
}


int seq_trigger_read ( void )
{
  //UINT flag;
  USHORT trigger;

  /*flag  =*/ getLWdFrmAP();

  trigger = IDriver::ReadSequenceExternalTrigger ();

  add_data_buffer ( &trigger, sizeof (USHORT), false );

  return (EXTM_PASS);
}

extern int FindStableTimeIndex (unsigned short *, int, int, int, int, unsigned short);

int stabletimeindex ( void )
{
  getLWdFrmAP();   // Flag

  ULONG length     = getLWdFrmAP();
  void *  data       = getVptrFrmAP();
    
  ULONG points    = length / sizeof (USHORT);
  USHORT * dataArray = (USHORT *) malloc (length);
  memcpy ( dataArray, data, length );

  ULONG nwords = getLWdFrmAP();
  ULONG ncbits = getLWdFrmAP();
  ULONG lvalid = getLWdFrmAP();
  ULONG uvalid = getLWdFrmAP();
  USHORT fbit = getWdFrmAP();

  ULONG result = FindStableTimeIndex (dataArray, nwords, ncbits, lvalid, uvalid, fbit);

  add_data_buffer (&result, sizeof(ULONG), false);

  return (EXTM_PASS);
}

static void * LibHandle = NULL;

int lib_load ( void )
{
  char * libname = NULL;

  getLWdFrmAP();     // Flag

  libname = get_string();
  if (!libname)
    return EXTM_FAULT;

  if (LibHandle)
  {
    StiTraceForEnvision("External Library already loaded.", STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
    return EXTM_FAULT;
  }
    
  LibHandle = dlopen(libname, RTLD_NOW);

  if( !LibHandle )
  {
    char buffer[512];
    sprintf(buffer, "dlopen failed to open %s file, error: %s.", libname, dlerror());
    StiTraceForEnvision(buffer, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
    return EXTM_FAULT;
  }
  
  return EXTM_PASS;
}

int lib_unload ( void )
{
  getLWdFrmAP();   // Flag

  if (!LibHandle)
  {
    StiTraceForEnvision("External Library is not loaded.", STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
    return EXTM_FAULT;
  }
  
  dlclose(LibHandle);

  LibHandle = NULL;

  return EXTM_PASS;
}

int lib_param_add ( void )
{
  ULONG flag = getLWdFrmAP();
  void * data;
  ULONG size, esize;
  BOOL sign = FALSE, integer = FALSE; 

  USHORT wdGet;
  ULONG lwdGet;
  int intGet;
  float fltGet;
  double dblGet;
  char * str;

  switch (flag)
  {
  case (CX_PARAM_BOOL):
  case (CX_PARAM_WORD):
    size = esize = sizeof(USHORT);
    wdGet = getWdFrmAP();
    data = malloc (sizeof(USHORT));
    memcpy (data, &wdGet, size);
    break;

  case (CX_PARAM_LONG):
    size = esize = sizeof(ULONG);
    lwdGet = getLWdFrmAP();
    data = malloc (sizeof(ULONG));
    memcpy (data, &lwdGet, size);
    break;

  case (CX_PARAM_INTEGER):
    size = esize = sizeof(int);
    intGet = getIntFrmAP();
    data = malloc (sizeof(int));
    memcpy (data, &intGet, size);
    break;

  case (CX_PARAM_FLOAT):
    size = esize = sizeof(float);
    fltGet = getFltFrmAP();
    data = malloc (sizeof(float));
    memcpy (data, &fltGet, size);
    break;

  case (CX_PARAM_DOUBLE):
    size = esize = sizeof(double);
    dblGet = getDblFrmAP();
    data = malloc (sizeof(double));
    memcpy (data, &dblGet, size);
    break;

  case (CX_PARAM_STRING):
    str = get_string();
    if ( str == NULL )
      return EXTM_FAULT;

    size = strlen(str) + 1;
    esize = sizeof(char);
    data = malloc (size);
    memcpy (data, str, size);
    break;

  case (CX_PARAM_WORD|CX_PARAM_ARRAY):
  case (CX_PARAM_BOOL|CX_PARAM_ARRAY):
    esize = sizeof (USHORT);
    break;

  case (CX_PARAM_LONG|CX_PARAM_ARRAY):
    esize = sizeof (ULONG);
    break;

  case (CX_PARAM_INTEGER|CX_PARAM_ARRAY):
    esize = sizeof (int);
    break;

  case (CX_PARAM_FLOAT|CX_PARAM_ARRAY):
    esize = sizeof (float);
    break;

  case (CX_PARAM_DOUBLE|CX_PARAM_ARRAY):
    esize = sizeof (double);
    break;

  default:
    return EXTM_FAULT;
  }

  if ( flag & CX_PARAM_ARRAY )
  {
    ULONG length = getLWdFrmAP();
    void * pdata = getVptrFrmAP();
    
    data = malloc ( length );
    memcpy ( data, pdata, length );

    size = length;
  }

  ULONG type;

  type = (esize & 0xf);

  if ( flag & (CX_PARAM_WORD|CX_PARAM_LONG|CX_PARAM_INTEGER) )
    type |= DT_INTEGER;
  else if ( flag & (CX_PARAM_FLOAT|CX_PARAM_DOUBLE) )
    type |= DT_FLOAT;

  if ( flag & (CX_PARAM_WORD|CX_PARAM_LONG) )
    type |= DT_UNSIGNED;
  else if ( flag & (CX_PARAM_INTEGER|CX_PARAM_FLOAT|CX_PARAM_DOUBLE) )
    type |= DT_SIGNED;
 
  DataTransfer::Push (type, size, data);

  return EXTM_PASS;
}

int lib_param_get ( void )
{
  void * data;
  ULONG size, type;
  
  getLWdFrmAP();    // Flag

  data = DataTransfer::Pop (&type, &size);

  if ( data == NULL )
    return (EXTM_FAULT);

  add_data_buffer (data, size);

  return EXTM_PASS;
}

int lib_param_clear ( void )
{
  getLWdFrmAP();    // Flag

  DataTransfer::Clc();

  return EXTM_PASS;
}

int lib_start ( void )
{
  char * FuncName = NULL;
  STISTATUS (*fptr)(void);
  STISTATUS stat;

  getLWdFrmAP();   // Flag

  FuncName = get_string();

  if (!FuncName)
    return EXTM_FAULT;

  if (!LibHandle)
  {
    StiTraceForEnvision("External Library is not loaded.", STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
    return EXTM_FAULT;
  }

  fptr = (STISTATUS (*)( void ))dlsym(LibHandle,FuncName);

  if (!fptr)
  {
    StiTraceForEnvision("Function is not defined in the external library.", STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
    return EXTM_FAULT;
  }
    
  stat = (*fptr)();

  if ( stat != STISTATUS_OK)
    return (EXTM_FAULT);
  
  return EXTM_PASS;
}

int cx_set_shadow_flag ( void )   // CX_OP_SET_SHADOW_FLAG
{
  UINT flag;
  UINT diagnostic_flags;
  UINT value;

  flag  = getLWdFrmAP();
  value = getLWdFrmAP();
  
  if (flag == CX_SET_SHADOW_VALUE)
      diagnostic_flags = value;
  else
  {
      diagnostic_flags = ::GetDiagnosticFlags ();
      diagnostic_flags |= value;
  }
  ::SetDiagnosticFlags (diagnostic_flags);

  return (EXTM_PASS);
}

int cx_clear_shadow_flag ( void )  // CX_OP_CLEAR_SHADOW_FLAG
{
  //UINT flag;
  UINT diagnostic_flags;
  UINT value;

  /*flag  =*/ getLWdFrmAP();
  value = getLWdFrmAP();

  diagnostic_flags = ::GetDiagnosticFlags ();
  diagnostic_flags &= (~value);
  ::SetDiagnosticFlags (diagnostic_flags);

  return (EXTM_PASS);

}

int cx_connect_abus_cal_relays ( void )    //CX_OP_CONNECT_ABUS_RELAYS,
{
  //UINT flag;
  STISTATUS stat;
  ABUS_LINE abusLine;
  CAL_BUS_LINE calLine;
  SINGLE_CAGE cage;

  /*flag  =*/ getLWdFrmAP();
  abusLine = ABUS_LINE(getLWdFrmAP());
  calLine = CAL_BUS_LINE(getLWdFrmAP());
  cage = (SINGLE_CAGE) (getWdFrmAP() + 1);

  stat = Sba::ConnectAnalogToCal (cage, abusLine, calLine);
  if (STISTATUS_OK == stat)
      return (EXTM_PASS);
  else
      return (EXTM_FAULT);
}

int cx_disconnect_abus_cal_relays ( void ) //CX_OP_DISCONNECT_ABUS_RELAYS,
{
  //UINT flag;
  STISTATUS stat;
  ABUS_LINE abusLine;
  CAL_BUS_LINE calLine;
  SINGLE_CAGE cage;

  /*flag  =*/ getLWdFrmAP();
  abusLine = ABUS_LINE(getLWdFrmAP());
  calLine = CAL_BUS_LINE(getLWdFrmAP());
  cage = (SINGLE_CAGE) (getWdFrmAP() + 1);

  stat = Sba::DisconnectAnalogToCal (cage, abusLine, calLine);

  if (STISTATUS_OK == stat)
      return (EXTM_PASS);
  else
      return (EXTM_FAULT);
}

int cx_connect_abus_dut_relays ( void )    //CX_OP_CONNECT_ABUS_DUT_RELAYS,
{
  //UINT flag;
  STISTATUS stat;
  ABUS_LINE abusLine;
  MULTI_CAGE cage;

  /*flag  =*/ getLWdFrmAP();
  abusLine = ABUS_LINE(getLWdFrmAP());
  cage = (MULTI_CAGE) getWdFrmAP();

  stat = Sba::ConnectDutAnalog (cage, abusLine);
  if (STISTATUS_OK == stat)
      return (EXTM_PASS);
  else
      return (EXTM_FAULT);
}

int cx_disconnect_abus_dut_relays ( void ) //CX_OP_DISCONNECT_ABUS_DUT_RELAYS,
{
  //UINT flag;
  STISTATUS stat;
  ABUS_LINE abusLine;
  MULTI_CAGE cage;

  /*flag  =*/ getLWdFrmAP();
  abusLine = ABUS_LINE(getLWdFrmAP());
  cage = (MULTI_CAGE) getWdFrmAP();

  stat = Sba::DisconnectDutAnalog (cage, abusLine);
  if (STISTATUS_OK == stat)
      return (EXTM_PASS);
  else
      return (EXTM_FAULT);
}

int cx_connect_abus_sys_relays ( void )    //CX_OP_CONNECT_ABUS_SYS_RELAYS,
{
  //UINT flag;
  STISTATUS stat;
  ABUS_LINE abusLine;
  MULTI_CAGE cage;

  /*flag  =*/ getLWdFrmAP();
  abusLine = ABUS_LINE(getLWdFrmAP());
  cage = (MULTI_CAGE) getWdFrmAP();

  stat = Sba::ConnectSysAnalog (cage, abusLine);
  if (STISTATUS_OK == stat)
      return (EXTM_PASS);
  else
      return (EXTM_FAULT);
}

int cx_disconnect_abus_sys_relays ( void ) //CX_OP_DISCONNECT_ABUS_SYS_RELAYS,
{
  //UINT flag;
  STISTATUS stat;
  ABUS_LINE abusLine;
  MULTI_CAGE cage;

  /*flag  =*/ getLWdFrmAP();
  abusLine = ABUS_LINE(getLWdFrmAP());
  cage = (MULTI_CAGE) getWdFrmAP();

  stat = Sba::DisconnectSysAnalog (cage, abusLine);
  if (STISTATUS_OK == stat)
      return (EXTM_PASS);
  else
      return (EXTM_FAULT);
}

int cx_disconnect_abus (void )         //CX_OP_DISCONNECT_ABUS,
{
  //UINT flag;
  STISTATUS stat;
  UINT slot, line;

  /*flag  =*/ getLWdFrmAP();

  for (slot = SBASLOT ; slot < OEM_TOTAL_SLOTS ; slot += OEM_TESTHEAD_SLOTS)
  {
      if (Sba::IsSba(slot))
      {
          stat = Sba::DisconnectAnalogToCal (slot, ABUS_LINE_1, CAL_FORCE_HIGH);
          stat = Sba::DisconnectAnalogToCal (slot, ABUS_LINE_1, CAL_FORCE_LOW);
          stat = Sba::DisconnectAnalogToCal (slot, ABUS_LINE_2, CAL_SENSE_HIGH);
          stat = Sba::DisconnectAnalogToCal (slot, ABUS_LINE_2, CAL_SENSE_LOW);
          stat = Sba::DisconnectAnalogToCal (slot, ABUS_LINE_3, CAL_FORCE_HIGH);
          stat = Sba::DisconnectAnalogToCal (slot, ABUS_LINE_4, CAL_SENSE_HIGH);
      }
  }
//  for (line = ABUS_LINE_1 ; line <= ABUS_LINE_4 ; line++)
//  { 
//      stat = Sba::DisconnectSysAnalog ((ABUS_LINE) line);
//      stat = Sba::DisconnectDutAnalog ((ABUS_LINE) line);
//  }
  stat = Sba::DisconnectDVM();

  if (STISTATUS_OK == stat)
      return (EXTM_PASS);
  else
      return (EXTM_FAULT);
}

int   cx_enable_local_dlog  ( void )
{
  getLWdFrmAP();   // Flag
  useStiDlog=1;
  return (EXTM_PASS);
}

int   cx_disable_local_dlog  ( void )
{
  getLWdFrmAP();   // Flag
  useStiDlog=0;
  return (EXTM_PASS);
}

int cx_connect_cal_dvm (void)
{
  UINT flag;
  STISTATUS stat;

  UINT slot;

  flag  = getLWdFrmAP();

  USHORT cage =  getWdFrmAP ();
  slot = SbaSlotFromCage((SINGLE_CAGE)(cage+1));

  Sba::DisconnectDVM();

  if (CX_CONN_CAL_I & flag)
      stat = Sba::ConnectDVMCurrent(slot);

  if (CX_CONN_CAL_V & flag)
      stat = Sba::ConnectDVMVoltage(slot);

  if (STISTATUS_OK == stat)
      return (EXTM_PASS);
  else
      return (EXTM_FAULT);
}

int cx_disconnect_cal_dvm (void)
{
  //UINT flag;
  STISTATUS stat;

  /*flag  =*/ getLWdFrmAP();
  
  stat = Sba::DisconnectDVM();

  if (STISTATUS_OK == stat)
      return (EXTM_PASS);
  else
      return (EXTM_FAULT);

}


int cx_read_dutsite (void)
{
   UINT flag;
   unsigned short reg;
   int cage;
   USHORT data = 0;
   BOOL preRead;
   //BOOL status;

   flag  = getLWdFrmAP();
   if ( flag & CX_NO_PREREAD )
      preRead = FALSE;
   else
      preRead = TRUE;
   cage=getWdFrmAP();
   reg=getWdFrmAP();

   if ( ( cage = ValidateCageCx ( cage ) ) == -1 )
       return EXTM_FAULT;

   if ( cage == CAGE_0 )
      /*status =*/ Sba::ReadDutBusRegister (reg, &data, preRead);
   else
      /*status =*/ Sba::ReadDutBusRegister (SbaSlotFromCage((SINGLE_CAGE)cage), reg, &data, preRead);

// 
// the returned value of status is not consistent between the real tester
// and emulation, so to avoid the potential problems we do not check the status
//
   add_data_buffer ( &data, sizeof(USHORT), false );

   return (EXTM_PASS);
}

int cx_set_dutsite (void)
{
   //UINT flag;
   //BOOL stat;
   unsigned short reg, data;
   int cage;

   /*flag  =*/ getLWdFrmAP();
   cage=getWdFrmAP();
   reg=getWdFrmAP();
   data=getWdFrmAP();

   if ( ( cage = ValidateCageCx ( cage ) ) == -1 )
       return EXTM_FAULT;

   if ( cage == CAGE_0 )
      /*stat =*/ Sba::WriteDutBusRegister(reg,data);
   else 
      /*stat =*/ Sba::WriteDutBusRegister(SbaSlotFromCage((SINGLE_CAGE)cage),reg,data);

// 
// the returned value of status is not consistent between the real tester
// and emulation, so to avoid the potential problems we do not check the status
//
   return (EXTM_PASS);
}

extern	BOOL get_cx_idee ( short crate, short slot, unsigned short *eePromData );

int  cx_read_eeprom (void)
{
  //UINT flag;
  unsigned short crate, slot;
  USHORT data[ 17 ];
  
  /*flag	=*/	getLWdFrmAP();
  crate	=	getWdFrmAP();
  slot 	=	getWdFrmAP();

  get_cx_idee( crate, slot, data );

  add_data_buffer ( data, sizeof( data ), false );

  return (EXTM_PASS);

}

BOOL get_cx_idee ( short crate, short slot, unsigned short *eePromData )
{
    StiFlashHeader eeProm, empty_eeProm;;
    Sba sba;
    char * ptr;
    int idx, len; 
    unsigned long ser_num, date;
    char buf[3];

	STISTATUS status = STISTATUS_OK;
	bool SIM = FALSE;

	if (! ::OemTesterPresent ())  
	{
		SIM = TRUE;
	}

	memset( eePromData, 0, sizeof( USHORT ) * 17 );

    //	char buffer[256];
    //	sprintf ( buffer, "  called get_cx_idee( %d, %d, %p ) : SIM %d\n", crate, slot, eePromData, SIM );
    //	StiTraceForEnvision (buffer, STITRACE_WRAPPER_CX, STITRACE_STATUS_ERROR );

	TESTHEAD_SLOT_TYPE slotType = GetBoardType(slot);

	if (slotType == TH_SLOT_EMPTY) /* We have a board lets read eeProm */
	{
		eePromData[0] = 65535;
		eePromData[4] = 0;
	}
	else
	{
		eeProm = empty_eeProm;

		if (SIM)
		{
			eeProm = *(GetEmulatorBoardEEProm(slot));
		}
		else
		{
			status = sba.ReadEEPromHeader( slot, eeProm, INV_EEPROM_BASE );
		}
    
		if(status != STISTATUS_OK) 
		{
		  eePromData[0]=65535;
		  eePromData[4]=0;
		} 
		else 
		{
			eePromData[ 0 ] = slot;

			//
			////////////////////////////////////////////////////////
			//	extract Board Part Number
			////////////////////////////////////////////////////////
			//
			eePromData[ 1 ] = 0;
			len = 0;
            char* l;
	        ptr = strtok_r ( (char * )eeProm.GetPartNumber(), " ", &l );
			if ( ptr ) len = strlen( ptr );				
			for ( idx = 0; idx < len; idx++ )	 /* skip over prefix */
			{
				if ('\n' == ptr[ idx ]) break;	

				// for cx/ex parts throw away prefix "xyz-", for HF compatibility start part number
				// from the first character
				if (ptr[ idx ] == '-')
				{
					eePromData[ 1 ] = 0;
				}
				else if (isdigit(ptr[ idx ]) )
				{
					eePromData[ 1 ] *= 10;
					eePromData[ 1 ] += (unsigned short)ptr[ idx ] - (unsigned short)'0';
				}
			}
	
			//
			////////////////////////////////////////////////////////
			//	extract Board Revision
			////////////////////////////////////////////////////////
			//
			eePromData[ 2 ] = 0;
			len = 0;
			ptr = strtok_r ( (char * )eeProm.GetBoardRevision(), " ", &l );
			if ( ptr ) len = strlen( ptr );
			if ( len ) 
			{
				if ('\n' != ptr[ 0 ])
				{
					eePromData[ 2 ] = (unsigned short)ptr[ 0 ] << 8;
				}
				if ( ( len > 1 ) && ('\n' != ptr[ 1 ] ) )
				{
					eePromData[ 2 ] |= ((unsigned short)ptr[ 1 ]) & 0xff;
				}
				else
				{
					eePromData[ 2 ] &= 0xff00;
				}
				// 	SWAP_2_BYTES( eePromData[ 1 ]);
			}

			//
			////////////////////////////////////////////////////////
			//	extract Board Serial Number
			////////////////////////////////////////////////////////
			//
			ser_num = 0;
			len = 0;
			ptr = strtok_r ( (char * )eeProm.GetSerialNumber(), " ", &l );
			if ( ptr ) len = strlen(ptr);
			for ( idx = 0; idx < len; idx++ ) /* Get Serial Number */
			{
				if ( '\n' == ptr[ idx ] ) break;
				if ( isdigit( ptr[ idx ] ) ) 
				{
					ser_num *= 10;
					ser_num += (unsigned long)ptr[ idx ] - (unsigned long)'0';
				}
			}
			eePromData[ 3 ] = (unsigned short)( ( ser_num >> 16 ) & 0xffff );
			eePromData[ 4 ] = (unsigned short)  ( ser_num & 0xffff );

			//
			////////////////////////////////////////////////////////
			//	extract Board Version
			////////////////////////////////////////////////////////
			//
			eePromData[ 5 ] = 0;
			len = 0;
			ptr = strtok_r ( (char * )eeProm.GetBoardVersion(), " ", &l );
			if ( ptr ) len = strlen( ptr );
			for ( idx = 0; idx < len; idx++ ) 
			{
				if ( '\n' == ptr[ idx ] ) break;
				if ( isdigit( ptr[ idx ] ) ) 
				{
					eePromData[ 5 ] *= 10;
					eePromData[ 5 ] += (unsigned short)ptr[ idx ] - (unsigned short)'0';
				}
			}
			eePromData[ 5 ] <<= 8;	//	Cadence is going to shift it 8 bits to the right so adjust

#if 0
			eePromData[6]=0;
			len = 0;
			ptr = strtok ( (char * )eeProm.GetSerialAlpha(), " " );
			if (ptr) len=strlen(ptr);
			for ( idx = 0; idx < len; idx++ ) {
				if ('\n' == ptr[ idx ]) break;
				eePromData[6] += (unsigned short)ptr[ idx ];
			}
	
			date=0;
			len = 0;
			ptr = strtok ( (char*)eeProm.GetTimeStamp(), " ");
			if (ptr) len=strlen(ptr);			
			for ( idx = 0; idx < len; idx++ ) {
				if ('\n' == ptr[ idx ]) break;
				if (isdigit(ptr[ idx ])) {
					date *= 10;
					date += (unsigned short)ptr[ idx ] - (unsigned short)'0';
				}
			}
				
			eePromData[8] = (unsigned short)(( date >> 16 ) & 0xffff );
			eePromData[9] = (unsigned short) ( date & 0xffff );
#endif

		}
    }

    //printf("Part Number=%d\n",data[0]);
    strncpy(buf,(char *)&eePromData[1],2);
    strcat(buf,"");    
    //printf("  Rev=%s\n",buf);
    //printf("  Serial num=%d\n",ser_num);
    //printf("  Var=%d\n",eePromData[4]);
    // add_data_buffer (eePromData, 20, false);
	
	return (EXTM_PASS);
}






/*
 * SSBI/SSBA Support
 * SBI/SBA Support
 *
 ************************************************************************************/

const char CXSS_SBI_TRIGGER_ERROR[]   = "SBI/SBA harware doesn't support sync line trigger.";
const char CXSS_SSBI_TRIGGER_ERROR[]  = "SSBI/SSBA harware doesn't support external trigger lines.";
const char CXSS_SBI_INVALID_TRIGGER[] = "SBI/SBA unspecified/invalid trigger lines.";
const char CXSS_NOT_SSBI_ERROR[]      = "SSBI/SSBA boards not detected.";
const char CXSS_NOT_SYNCTABLE_ERROR[] = "Not supported if SyncTable object is entry object.";


// <=== 01 ===>
//
// connect cx system sync|1..8| to drive [ cage|0..3| ]    -- SSBI/SSBA Only
//  
// This statement will cause the specified line(s) of the specified cage(s)
//      SyncBus to connect to receive the specified system SyncBus line. If
//      the cage clause is omitted, the connection is made for all cages. If
//      nothing is set to drive the line, it will revert to being driven by
//      the SSBI.

int seq_connect_system_sync ( void ) // OPCODE: SSCX_OP_RECEIVE
{
  int status      = (int)STISTATUS_OK;
  UINT flag             =                getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  Sba sba;

  int fl = 1;

  if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
  {
  	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
  }
  else	
  {
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
  }

  USHORT cage           =                getWdFrmAP();


  if ( Sba::IsSsba(1) ) // SSBI/SSBA
  {

    for ( int i = 0; i <= 3; i++ )
      if ( cage & ( 1 << i ) )
        // cage is 0x1 for cage0, 0x2 for cage1, 0x4 for cage2, 0x8 for cage3, 0xff for all cages
        if (Sba::IsSsba(SbaSlotFromCage((SINGLE_CAGE)(i+1))))
        {
            fl = 0;
        //  status |= sba.SysSyncBusSlaveEnable(SbaSlotFromCage((SINGLE_CAGE)(i+1)), SyncLine);
            status |= sba.DriveBPSyncBusLine   (SbaSlotFromCage((SINGLE_CAGE)(i+1)), SyncLine);
            status |= sba.ReceiveSysSyncBusLine(SbaSlotFromCage((SINGLE_CAGE)(i+1)), SyncLine);
        }

    if ( status || fl)
      {
          StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
          return EXTM_FAULT;
      }


    return EXTM_PASS;
  }

  StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
  return EXTM_FAULT;
}

// <=== 02 ===>
//
// disconnect cx system sync|1..8| [from cage|0..3|]    -- SSBI/SSBA Only
//
// This statement will disconnect the specified line(s) of the specified cage(s)
//      SyncBus from the system SyncBus. System or cage lines not driven as a
//      result of this syntax will revert to being driven by their defaults. If
//      the cage clause is omitted, the line is disconnected from all cages.
    
int seq_disconnect_system_sync ( void ) // OPCODE: CXSS_OP_DISCONN
{
  int status      = STISTATUS_OK;
  UINT flag             =                getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  Sba sba;

  if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
  {
  	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
  }
  else	
  {
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
  }

  USHORT cage           =                getWdFrmAP ();

  int fl = 1;

  if ( Sba::IsSsba(1) ) // SSBI/SSBA
  {
     for ( int i = 0; i <= 3; i++ )
         if ( cage & ( 1 << i ) )
            if (Sba::IsSsba(SbaSlotFromCage((SINGLE_CAGE)(i+1))))
            {
                fl =0;
            //   status |= sba.SysSyncBusMasterDisable(SbaSlotFromCage((SINGLE_CAGE)(i+1)), SyncLine);
                status |= sba.DisableSysSyncBusLine  (SbaSlotFromCage((SINGLE_CAGE)(i+1)), SyncLine);
             }
    
    if ( status || fl)
    {
        StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        return EXTM_FAULT;
    }
     return EXTM_PASS;
  }

  StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
  return EXTM_FAULT;
}

// <=== 03 ===>
//
// connect cx cage|0..3| sync|1..8| to drive system sync|1..8|   -- SSBI/SSBA Only
//
// This statement will cause the specified line of the specified cage SyncBus to connect
//      to drive the specified system SyncBus line(s). Anything else driving the line will
//      first be disconnected. It is important to note that there is a cross point switch
//      on the output of the cage SyncBus line that allows it to be connected to any of the
//      eight system SyncBus lines.  The SSBA introduces 4 pipeline states to the clock trigger
//      pair. By using different sync lines as allowed by this syntax, cross cage triggering
//      can be done at the same pipeline level.

int seq_connect_system_cage ( void ) // OPCODE: CXSS_OP_MASTER
{
  int status      = (int) STISTATUS_OK;
  UINT flag             =                getLWdFrmAP();
  USHORT cage           =                getWdFrmAP ();
  SYNCBUS_LINE SyncLine;
  SYNCBUS_LINE SysSync;
  Sba sba;
    int fl =1;

  if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
  {
  	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
  	SysSync =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
  }
  else	
  {
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
      	SysSync = (SYNCBUS_LINE) getLWdFrmAP();
  }

  if ( Sba::IsSsba(1) ) // SSBI/SSBA
  {
     for ( int i = 0; i <= 3; i++ )
         if ( cage & ( 1 << i ) )
            if (Sba::IsSsba(SbaSlotFromCage((SINGLE_CAGE)(i+1))))
            {
                fl = 0;
            //  status |= sba.SysSyncBusMasterEnable(SbaSlotFromCage((SINGLE_CAGE)(i+1)), SyncLine, SysSync);
                status |= sba.ReceiveBPSyncBusLine  (SbaSlotFromCage((SINGLE_CAGE)(i+1)),SyncLine); 
                status |= sba.ReceiveSysSyncBusLine(SbaSlotFromCage((SINGLE_CAGE)(i+1)), SysSync);
                status |= sba.DriveSysSyncBusLine   (SbaSlotFromCage((SINGLE_CAGE)(i+1)), SysSync, SyncLine);
            }
    if ( status || fl)
    {
        StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        return EXTM_FAULT;
    }
    else
    	//sba.CPUTriggerDisableSysSyncBusLine  (SysSync);
        //SPR: 115449
        sba.SsbiSysSyncBusSlaveEnable(1,SysSync);
     return EXTM_PASS;
  }

  StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
  return EXTM_FAULT;
}

// <=== 04 ===>
//
// initialize cx sync   -- Both SBI/SBA and SSBI/SSBA
//
// This statement, with no options, will revert the System SyncBus and all Backplane SyncBus
//      connections to their default state.  Upon initialization the SSBAs will be configured
//      to drive all 8 lines of a cage as Master. The master source is the System Sync Bus Lines.
//      In addition the SSBI will be configured to drive all 8 system lines as Master. The master
//      source is the system SyncBus CPU trigger register on the SSBI board.

int seq_initialize_system ( void ) // OPCODE: CXSS_OP_INIT
{
    // This function is not supported if SyncTable exists as an entry object
    // as this function will reset the syncbus connection that is done by SyncTable object.
    if (evm_is_sync_table_obj ()) {
	StiTraceForEnvision(CXSS_NOT_SYNCTABLE_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
	return EXTM_FAULT;
    }

    int status = (int) STISTATUS_OK;
    UINT flag  = getLWdFrmAP();
    Sba sba;

    sba.SyncBusInit(SBASLOT);

    int i;
    for (i=1;i<OEM_CAGES;i++) {
	if (Sba::IsSsba(SbaSlotForCageSlot(i*OEM_TESTHEAD_SLOTS)))
	    sba.SyncBusInit(SbaSlotForCageSlot(i*OEM_TESTHEAD_SLOTS)); 
    }

    return EXTM_PASS;
}

// <=== 05 ===>
//
// connect cx [cage|0..3|] dut line to | drive            | system sync|1..8|  -- SSBI/SSBA Only
//                                     | drive with clock | 
//
// This syntax selects which system SyncBus line is driven by the dut clock and trigger line.
//      There is one dut clock and trigger line available per cage of tester. If the cage clause
//      is omitted, then the cage 0 dut line will be used as the default. When using the dut
//      site as the master of a sync line, the clauses "drive", or "drive with clock" have to
//      be inserted in the command line.   If the "drive" option is used, the dut drives just
//      the trigger input line of the SyncBus. If "drive with clock" is used, the dut must drive
//      both the clock and trigger lines.  When using "drive", the trigger signal will be
//      demetastabilized to the system 33Mhz clock.  The "drive with clock" syntax allow the
//      sync bus line to run at the connecting applications clock frequency and trigger
//      according to that frequency.

int seq_connect_system_drive ( void ) // OPCODE: CXSS_OP_DRIVE
{
  int status      = (int) STISTATUS_OK;
  UINT flag             =                getLWdFrmAP();
  USHORT cage           =                getWdFrmAP ();
  SYNCBUS_LINE SyncLine;
  Sba sba;
  int fl =1;


  if (flag &  CX_MEAS_SYNCBUS_STRING)
  {
	StiTraceForEnvision("Syncref syntax is not supported in this statement", STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        return EXTM_FAULT;
  } 
  else if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
  else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();


  SBA_DUT_RECEIVE_MODE drive = ( flag & CXSS_DRIVE_CLOCK ) ? SBA_DUT_TRIGGER_CLK : SBA_DUT_TRIGGER_ONLY;

  if ( Sba::IsSsba(1) ) // SSBI/SSBA
  {
     for ( int i = 0; i <= 3; i++ )
         if ( cage & ( 1 << i ) )
            if (Sba::IsSsba(SbaSlotFromCage((SINGLE_CAGE)(i+1))))
            {
                fl = 0;
            // status |= sba.DutSiteSysSyncBusMasterEnable(SbaSlotFromCage((SINGLE_CAGE)(i+1)), SyncLine, drive);
                status |= sba.DutSiteDriveSysSyncBusLine   (SbaSlotFromCage((SINGLE_CAGE)(i+1)), SyncLine, drive);
            }
     if ( status || fl)
     {
        StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        return EXTM_FAULT;
     }
    
     return EXTM_PASS;
  }

  StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
  return EXTM_FAULT;
}

// <=== 06 ===>
//
// disconnect cx [cage|0..3|] dut line from system sync|1..8|   -- SSBI/SSBA Only
//
// This syntax disconnects the dut line from the system syncbus line.

int seq_disconnect_system_drive ( void ) // OPCODE: CXSS_OP_UNDRIVE
{
  int status      = (int) STISTATUS_OK;
  UINT flag             =                getLWdFrmAP();
  USHORT cage           =                getWdFrmAP ();
  SYNCBUS_LINE SyncLine;
  Sba sba;
  int fl =1;

  if (flag &  CX_MEAS_SYNCBUS_STRING)
  {
	StiTraceForEnvision("Syncref syntax is not supported in this statement", STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        return EXTM_FAULT;
  } 
  else if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
  else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();


  SBA_DUT_RECEIVE_MODE drive = ( flag & CXSS_DRIVE_CLOCK ) ? SBA_DUT_TRIGGER_CLK : SBA_DUT_TRIGGER_ONLY;

  if ( Sba::IsSsba(1) ) // SSBI/SSBA
  {
     for ( int i = 0; i <= 3; i++ )
         if ( cage & ( 1 << i ) )
            if (Sba::IsSsba(SbaSlotFromCage((SINGLE_CAGE)(i+1))))
            {
                fl =0;
            //  status |= sba.DutSiteSysSyncBusMasterDisable(SbaSlotFromCage((SINGLE_CAGE)(i+1)), SyncLine);
                status |= sba.DutSiteDisableSysSyncBusLine  (SbaSlotFromCage((SINGLE_CAGE)(i+1)), SyncLine);
             }

     if ( status || fl)
     {
         StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
         return EXTM_FAULT;
     }
     return EXTM_PASS;
  }

  StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
  return EXTM_FAULT;
}

// <=== 07 ===>
//
// connect cx system sync|1..8| to drive dut line    -- SSBI/SSBA Only
//
// This syntax selects which system SyncBus line is driving the dut clock and trigger line.
//      When using the dut Site as a slave to a system SyncBus line, both clock and trigger
//      lines will be connected to the system SyncBus line chosen. The clock and trigger
//      connections may not be made separately. A dut to system SyncBus connection may be
//      made separately for each cage. If the cage selection is omitted, all cages are
//      connected the same.

int seq_connect_system_line ( void ) // OPCODE: CXSS_OP_DRIVEN
{
  int status      = (int) STISTATUS_OK;
  UINT flag             =                getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  
  if (flag &  CX_MEAS_SYNCBUS_STRING)
  {
	StiTraceForEnvision("Syncref syntax is not supported in this statement", STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        return EXTM_FAULT;
  } 
  else if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
  else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
  
  USHORT cage           =                getWdFrmAP ();
  UINT slot = SBASLOT;
  
  
  
  if (cage == 0x0002)
      slot = SbaSlotFromCage(CAGE_2);
  if (cage == 0x0004)
      slot = SbaSlotFromCage(CAGE_3);
  if (cage == 0x0008)
      slot = SbaSlotFromCage(CAGE_4);
  Sba sba;

  if ( Sba::IsSsba(SBASLOT) ) // SSBI/SSBA
  {
     status |= sba.DutSiteReceiveSysSyncBusLine(slot, SyncLine);
    
     if ( status )
     {
         StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
         return EXTM_FAULT;
     }

     return EXTM_PASS;
  }

  StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
  return EXTM_FAULT;
}

// <=== 08 ===>
//
// connect cx cpu trigger to sync|1..8|    -- SSBI/SSBA Only
//
// In a CX with SSBI/SSBA hardware, this will connect the cpu trigger signal on the SSBI to
//      the System SyncBus.

int seq_connect_cpu_trigger ( void ) // OPCODE: CXSS_OP_TCONN
{
  int status      = (int) STISTATUS_OK;
  UINT flag             =                getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  Sba sba;

  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL; 
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
      	sba.CPUTriggerDriveSysSyncBusLine   ((SYNCBUS_LINE)(lines[i] - 1));
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
    if ( Sba::IsSsba(1) ) // SSBI/SSBA
    {
	sba.CPUTriggerDriveSysSyncBusLine   (SyncLine);
    }
    else
    {
	StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);    
     	return EXTM_FAULT;
    }
  }

  return EXTM_PASS;
}

// <=== 09 ===>
//
// disconnect cx cpu trigger from sync|1..8|    -- SSBI/SSBA Only
//
// In a CX with SSBI/SSBA hardware, this will disconnect the cpu trigger
//      signal on the SSBI from the System SyncBus.

int seq_disconnect_cpu_trigger ( void ) // OPCODE: CXSS_OP_TDISCONN
{
  int status      = (int) STISTATUS_OK;
  UINT flag             =                getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  Sba sba;

  if (!Sba::IsSsba(1) ) // SSBI/SSBA
  {
   StiTraceForEnvision(CXSS_NOT_SSBI_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
   return EXTM_FAULT; 
  }

  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL; 
      syncref =*/ get_string();

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
      	sba.CPUTriggerDisableSysSyncBusLine   ((SYNCBUS_LINE)(lines[i] - 1));
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();

    sba.CPUTriggerDisableSysSyncBusLine   (SyncLine);
  }

  return EXTM_PASS;
}

// <=== 10 ===>
//
// generate cx sync|1..8| trigger    -- Both SBI/SBA and SSBI/SSBA
//
// This command will generate a sync bus trigger on any of the SyncBus lines
//      specified. 
//
// In a CX with SBI/SBA hardware, this statement generates an SBA trigger
//      using the SBA. 
// In a CX with SSBI/SSBA hardware, this statement will generate a trigger
//      signal from the SSBI onto the System SyncBus Line specified.
//
// Note: the default reset state of the System SyncBus has the SSBI connected
//      to the System SyncBus as master of all System SyncBus Lines and the
//      SSBA connecting all System SyncBus Lines connected directly to the local
//      cage Backplane SyncBus Lines.

int seq_trigger_system_line ( void ) // OPCODE: CX_OP_SYNCTRIGGER
{
  int status      = (int) STISTATUS_OK;
  UINT flag             =                getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  Sba sba;

  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL; 
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
	
      BOOL triggers[8]; // to prevent generation of more then one trigger on the same line
      for (int i=0;i<8;i++)
      		triggers[i] = FALSE;
		
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8 && !triggers[lines[i]-1])      
	{
	      	sba.GenerateSysSyncBusCPUTrigger  ((SYNCBUS_LINE)(lines[i] - 1));
		triggers[lines[i-1]] = TRUE;
	}
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
    if ( Sba::IsSsba(1) ) // SSBI/SSBA
    {
	sba.GenerateSysSyncBusCPUTrigger  (SyncLine);
    }
    else
    {
     	sba.SyncBusCPUTrigger(SBASLOT, SyncLine);
    }
  }

 
  return EXTM_PASS;
}

// <=== 11 ===>
//
// set cx seq[uencer] output | trigger|1..2|      |    -- SBI/SBA Only
//                           | trigger sync|1..8| |    -- SSBI/SSBA Only
//
// This command will sets the given output trigger of the sequencer to a high.
//
// In a CX with SBI/SBA hardware, there are only two triggers (trigger1 or trigger2),
//      the output triggers can be connected to the SyncBus via the SBA.
// In a CX with SSBI/SSBA hardware, a trigger signal can be generated on any system
//      SyncBus Line, the output triggers can be connected to the System SyncBus via
//      the SSBI

int seq_output_trigger_set  ( void )    // OPCODE: CXSS_OP_SETTRIGGER
{
  UINT flag;

  flag  = getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  Sba sba;
  
  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      if ( (flag & CXSS_TRIGGER) == 0 )
     {
       StiTraceForEnvision(CXSS_SSBI_TRIGGER_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
       return EXTM_FAULT;
     }
     
      /*const char* syncref = NULL; 
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
      	IDriver::SetSequenceExternalTrigger  ((SYNCBUS_LINE)(lines[i] - 1));
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
    if ( Sba::IsSsba(1) ) // SSBI/SSBA
    { 
       if ( (flag & CXSS_TRIGGER) == 0 )
       {
        StiTraceForEnvision(CXSS_SSBI_TRIGGER_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
        return EXTM_FAULT;
       }
	IDriver::SetSequenceExternalTrigger   (SyncLine);
    }
    else
    {
     SEQUENCER_TRIGGER SBATrigger;
     if ( flag & CXSS_TRIGGER_1 ) SBATrigger = SEQ_TRIGGER_1;
     else if ( flag & CXSS_TRIGGER_2 ) SBATrigger = SEQ_TRIGGER_2;
     else
     {
       StiTraceForEnvision(CXSS_SBI_TRIGGER_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
       return EXTM_FAULT;
     }
     
     IDriver::SetSequenceExternalTrigger (SBATrigger);
    }
  }

  return (EXTM_PASS);
}

// <=== 12 ===>
//
// clear cx seq[uencer] output | trigger|1..2|      |  -- SBI/SBA Only
//                             | trigger sync|1..8| |  -- SSBI/SSBA Only
//
// This command will clear the given output trigger of the sequencer to a low.
//
// In a CX with SBI/SBA hardware, there are only two triggers (trigger1 or trigger2),
//      the output triggers can be connected to the SyncBus via the SBA.
// In a CX with SSBI/SSBA hardware, a trigger signal can be generated on any system
//      SyncBus Line, the output triggers can be connected to the System SyncBus via
//      the SSBI.

int seq_output_trigger_clear( void ) // OPCODE: CXSS_OP_OUTPUTCLEAR
{
  UINT flag;

  flag  = getLWdFrmAP();

  SYNCBUS_LINE SyncLine;
  Sba sba;
  
  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL; 
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
	IDriver::ResetSequenceExternalTrigger ((SYNCBUS_LINE)(lines[i] - 1));
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
    if ( Sba::IsSsba(1) ) // SSBI/SSBA
    {
	IDriver::ResetSequenceExternalTrigger (SyncLine);
    }
    else
    {
     SEQUENCER_TRIGGER SBATrigger;
     if ( flag & CXSS_TRIGGER_1 ) SBATrigger = SEQ_TRIGGER_1;
     else if ( flag & CXSS_TRIGGER_2 ) SBATrigger = SEQ_TRIGGER_2;
     else
     {
       StiTraceForEnvision(CXSS_SBI_TRIGGER_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
       return EXTM_FAULT;
     }
     
     IDriver::ResetSequenceExternalTrigger (SBATrigger);
    }
  }

  return (EXTM_PASS);
}

// <=== 13 ===>
//
// wait for cx seq[uencer] input | trigger|1..2|      | timeout <double>   -- SBI/SBA Only  
//                               | trigger sync|1..8| |                    -- SSBI/SSBA Only
//
// Waits until an input trigger signal is received.  Enables the timeout timer,
//      which is typically used to catch an infinite external wait for triggers.
//      If the timeout occurs the sequence is aborted. The input trigger can be
//      received from the SyncBus via the SBA.  The input trigger is latched and
//      must be cleared to be able to receive the next input trigger.
//
// In a CX with SBI/SBA hardware, there are only two triggers (trigger1 or trigger2),
//      the input triggers can be received from the SyncBus via the SBA.
// In a CX with SSBI/SSBA hardware, a input trigger signal can be received from any
//      System SyncBus line, the input triggers can be received from the System SyncBus
//      via the SSBI

int seq_input_trigger_wait ( void ) // OPCODE: CXSS_OP_TRIGGERWAIT
{
  UINT flag;
  double timeout;

  flag  = getLWdFrmAP();
  
  SYNCBUS_LINE SyncLine;
  Sba sba;
  
  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL; 
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

     if ( (flag & CXSS_TRIGGER) == 0 )
     {
       StiTraceForEnvision(CXSS_SSBI_TRIGGER_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
       return EXTM_FAULT;
     }


      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      
      timeout = getDblFrmAP();    
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
      	IDriver::WaitForExternalTrigger ((SYNCBUS_LINE)(lines[i] - 1), timeout); // TODO - check status to avoid multiple timeouts

      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
	
    timeout = getDblFrmAP();
     	
    if ( Sba::IsSsba(1) ) // SSBI/SSBA
    {
     if ( (flag & CXSS_TRIGGER) == 0 )
     {
       StiTraceForEnvision(CXSS_SSBI_TRIGGER_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
       return EXTM_FAULT;
     }
     
      IDriver::WaitForExternalTrigger (SyncLine, timeout);	
    }
    else
    {
     SEQUENCER_TRIGGER SBATrigger;
     if ( flag & CXSS_TRIGGER_1 ) SBATrigger = SEQ_TRIGGER_1;
     else if ( flag & CXSS_TRIGGER_2 ) SBATrigger = SEQ_TRIGGER_2;
     else
     {
       StiTraceForEnvision(CXSS_SBI_TRIGGER_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
       return EXTM_FAULT;
     }
   
     IDriver::WaitForExternalTrigger (SBATrigger, timeout);    }
  }  

  return (EXTM_PASS);
}

// <=== 14 ===>
//
// clear cx seq[uencer] input | trigger|1..2|      |    SBI/SBA Only
//                            | trigger sync|1..8| |    SSBI/SSBA Only
//
// Resets the given input trigger latches to be able to receive the next input trigger.
//
// In a CX with SBI/SBA hardware, there are only two triggers (trigger1 or trigger2),
//      the input triggers can be received from the SyncBus via the SBA.
// In a CX with SSBI/SSBA hardware, a input trigger signal can be received from any
//      System SyncBus line, the input triggers can be received from the System SyncBus
//      via the SSBI
//
// This can be used outside of a sequence to make sure that the input trigger is cleared
//      before starting a sequence

int seq_input_trigger_clear( void ) // OPCODE: CXSS_OP_INPUTCLEAR
{
  UINT flag;
  Sba sba;

  flag  = getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  
  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL; 
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

     if ( (flag & CXSS_TRIGGER) == 0 )
     {
       StiTraceForEnvision(CXSS_SSBI_TRIGGER_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
       return EXTM_FAULT;
     }


      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
      	sba.ResetSeqTrigger   (SBASLOT, (SYNCBUS_LINE)(lines[i] - 1));
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
    if ( Sba::IsSsba(1) ) // SSBI/SSBA
    {
        if ( (flag & CXSS_TRIGGER) == 0 )
	     {
	       StiTraceForEnvision(CXSS_SSBI_TRIGGER_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
	       return EXTM_FAULT;
	     }
 
    
        // sba.SsbiSysSyncBusMasterEnable (SBASLOT, SyncLine, SBA_SS_CPU);
	sba.ResetSeqTrigger   (SBASLOT, SyncLine);
    }
    else
    {
     SBA_TRIGGER SBATrigger;
     if ( flag & CXSS_TRIGGER_1 ) SBATrigger = SBA_TRIGGER_1;
     else if ( flag & CXSS_TRIGGER_2 ) SBATrigger = SBA_TRIGGER_2;
     else
     {
       StiTraceForEnvision(CXSS_SBI_TRIGGER_ERROR, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
       return EXTM_FAULT;
     }
     
     sba.ResetSeqTrigger (SBASLOT, SBATrigger);
    }
  }

  return (EXTM_PASS);
}

// <=== 15 ===>
//
// connect cx output | trigger|1..2| | to sync|1..8|   -- SBI/SBA Only
//                   | trigger       |                 -- SSBI/SSBA Only
//
// In a CX with SBI/SBA hardware this will connect the specified sequencer
//      output trigger to the programmed SyncBus line via the SBA. This will
//      make the SBA the master of the SyncBus line and no other instrument
//      can be the programmed as a master of that line. Any other instrument
//      can be a slave of that SyncBus line and receive the trigger from the
//      sequencer.
// In a CX with SSBI/SSBA hardware this will connect the sequencer output
//      trigger of the programmed System SyncBus line via the SSBI. This will
//      make the SSBI the master of the System SyncBus line and no SSBA can
//      be programmed as a master of that System SyncBus line. An SSBA must
//      be programmed to drive the Backplane SyncBus Line so as any other
//      instrument can be a slave of that SyncBus line and receive the trigger
//      from the sequencer.

int seq_connect_output_trigger ( void ) // OPCODE: CXSS_OP_OCONN
{
  UINT flag             =                getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  Sba sba;

  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL; 
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
      	sba.SeqTriggerDriveSysSyncBusLine   ((SYNCBUS_LINE)(lines[i] - 1));
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
    if ( Sba::IsSsba(1) ) // SSBI/SSBA
    {
	sba.SeqTriggerDriveSysSyncBusLine   (SyncLine);
    }
    else
    {
     SBA_TRIGGER SBATrigger;
     if ( flag & CXSS_TRIGGER_1 ) SBATrigger = SBA_TRIGGER_1;
     else if ( flag & CXSS_TRIGGER_2 ) SBATrigger = SBA_TRIGGER_2;
     else
     {
      StiTraceForEnvision(CXSS_SBI_INVALID_TRIGGER, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
      return EXTM_FAULT;
     }
      
     sba.SyncBusTriggerSelect (SBASLOT, SyncLine, SBATrigger);
     sba.SyncBusMasterEnable  (SBASLOT, SyncLine, SBA_SS_TRIGGER);    
    }
  }

  return (EXTM_PASS);
}

// <=== 16 ===>
//
// disconnect cx output | trigger|1..2| | from sync|1..8|   -- SBI/SBA Only
//                      | trigger       |                   -- SSBI/SSBA Only
//
// In a CX with SBI/SBA hardware this will disconnect the specified sequencer output trigger
//      from the programmed SyncBus line.
// In a CX with SSBI/SSBA hardware this will disconnect the sequencer output trigger of the
//      programmed System SyncBus line via the SSBI. 

int seq_disconnect_output_trigger ( void ) // OPCODE: CXSS_OP_ODISCONN
{
  UINT flag             =                getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  Sba sba;

  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL; 
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
      	sba.SeqTriggerDisableSysSyncBusLine   ((SYNCBUS_LINE)(lines[i] - 1));
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
    if ( Sba::IsSsba(1) ) // SSBI/SSBA
    {
        // sba.SsbiSysSyncBusMasterEnable (SBASLOT, SyncLine, SBA_SS_CPU);
	sba.SeqTriggerDisableSysSyncBusLine   (SyncLine);
    }
    else
    {
     	sba.SyncBusMasterEnable  (SBASLOT, SyncLine, SBA_SS_CPU);
    }
  }

  return (EXTM_PASS);
}

// <=== 17 ===>
//
// connect cx input | trigger|1..2| | to sync|1..8|    -- SBI/SBA Only
//                  | trigger       |                  -- SSBI/SSBA Only
//
// In a CX with SBI/SBA hardware this will connect the specified sequencer input trigger
//      to the programmed SyncBus line via the SBA. This will make the SBA a slave of the
//      SyncBus line and the sequencer will listen to the instrument that is programmed as
//      a master of that SyncBus line.
// In a CX with SSBI/SSBA hardware this will connect the sequencer input trigger of the
//      programmed System SyncBus line via the SSBI. This will make the SSBI a slave of
//      the System SyncBus line An SSBA must be programmed to drive the System SyncBus Line
//      so the instrument who is programmed as a master can drive the Backplane SyncBus
//      trigger to the sequencer on the SSBI via the SSBA and the System SyncBus.

int seq_connect_input_trigger   ( void ) // OPCODE: CXSS_OP_ICONN
{
  UINT flag             =                getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  
  Sba sba;
  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*const char* syncref = NULL;   
      syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
        StiTraceForEnvision("Invalid syncref", STITRACE_INVENTORY, STITRACE_STATUS_ERROR);	
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if ((lines[i]-1) >= SYNCBUS_LINE_1 && (lines[i]-1) <= SYNCBUS_LINE_8)      
      	sba.SeqTriggerReceiveSysSyncBusLine   ((SYNCBUS_LINE)(lines[i] - 1));
	
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
    if ( Sba::IsSsba(1) ) // SSBI/SSBA
    {
        // sba.SsbiSysSyncBusMasterEnable (SBASLOT, SyncLine, SBA_SS_CPU);
	sba.SeqTriggerReceiveSysSyncBusLine (SyncLine);
    }
    else
    {
     SBA_TRIGGER SBATrigger;
     if ( flag & CXSS_TRIGGER_1 ) SBATrigger = SBA_TRIGGER_1;
     else if ( flag & CXSS_TRIGGER_2 ) SBATrigger = SBA_TRIGGER_2;
     else
     {
       StiTraceForEnvision(CXSS_SBI_INVALID_TRIGGER, STITRACE_INVENTORY, STITRACE_STATUS_ERROR);
       return EXTM_FAULT;
     }
     
     sba.SyncBusSlaveEnable    (SBASLOT, SyncLine);
     sba.SeqTriggerDriveSelect (SBASLOT, SBATrigger, SyncLine);
    }
  }

  return (EXTM_PASS);
}



// <=== 18 ===>
//
// disconnect cx input | trigger|1..2| | from sync|1..8|    -- SBI/SBA Only
//                     | trigger       |                    -- SSBI/SSBA Only
//
// In a CX with SBI/SBA hardware this will disconnect the specified sequencer input trigger
//      from the programmed SyncBus line.
// In a CX with SSBI/SSBA hardware this will disconnect the sequencer input trigger of the
//      programmed System SyncBus line via the SSBI. 


int seq_disconnect_input_trigger   ( void ) // OPCODE: CXSS_OP_IDISCONN
{
  UINT flag             =                getLWdFrmAP();
  SYNCBUS_LINE SyncLine;
  //const char* syncref = NULL; 
  Sba sba;
  
  if (flag &  CX_MEAS_SYNCBUS_STRING)         // string
  {
      /*syncref =*/ get_string();
      if ( !Sba::IsSsba(1) ) // SSBI/SSBA
	      return EXTM_FAULT;

      int sites = CX_MAX_SITES;
      int* lines = (int*)malloc(sizeof(int)*sites);
      int result = 0;	//	evm_get_syncref_system_lines_for_active_sites(syncref, lines, sites);
      if (!result)
      {
      	free(lines);
        StiTraceForEnvision("Invalid syncref", STITRACE_INVENTORY, STITRACE_STATUS_ERROR);	
	return EXTM_FAULT; // syncref doesn't exist;     
      }
      // lines[1] = site1, lines[2] = site2, ..., lines[16] = site16
      for (int i = 1; i <= sites; i++)
	if (lines[i] != TR_NO_INT)
        	sba.SeqTriggerDisableSysSyncBusLine   ((SYNCBUS_LINE)(lines[i] - 1));
      free(lines);
  }
  else
  {
    if (flag &  CX_MEAS_SYNCBUS_NUMBER)         // number
   	SyncLine =  (SYNCBUS_LINE) (getWdFrmAP() - 1);
    else	
      	SyncLine = (SYNCBUS_LINE) getLWdFrmAP();
    if ( Sba::IsSsba(1) ) // SSBI/SSBA
    {
        // sba.SsbiSysSyncBusMasterEnable (SBASLOT, SyncLine, SBA_SS_CPU);
	sba.SeqTriggerDisableSysSyncBusLine   (SyncLine);
    }
    else
    {
     	sba.SyncBusMasterEnable  (SBASLOT, SyncLine, SBA_SS_CPU);
    }
  }

  return (EXTM_PASS);
}

int cx_set_pattern_path ( void ) // CX_OP_SET_PATTERN_PATH
{
    //UINT flag;
    char * patternDir;

    /*flag =*/ getLWdFrmAP();
    patternDir = get_string();

    EnvisionSetPatternDir(patternDir);
    return (EXTM_PASS);
}
