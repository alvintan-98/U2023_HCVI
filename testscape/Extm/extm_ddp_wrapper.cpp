/******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 */

static const char sccsidname   [] = "@(#) \n@(#)DDP Wrapper - extm_ddp_wrapper.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.18\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 08/08/02\n@(#) ";

#include <stdlib.h>
#include <stdio.h>

#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <math.h>

#include "extm_opcodes.h"
#include "extm_tm_types.h"

#include "sti.h"
#include "ddp_ops.h"
#include "MSVSDefs.h"
#include "./extm_wrappers.h"
#include "extm_common.h"
#include "extm_ddp_wrapper.h"
#include "extm_cx_wrapper.h"

#include "Ddp/Ddp.h"
#include "Ddp/DdpPinList.h"
#include "Ddp/DdpDsqList.h"

#define DEBUG_CODE( c ) c

void extm_activate_head(unsigned short head)
{
  //Stub for now until we figure out what we need to do 
  // to activate/deactivate a head

  printf("DDP: Activate head=%x\n",head);
}
//Following functions were added for PMOS to control TIP light
//because they stopped using activate head
//Only CX tm uses it
int extm_set_tip(void)
{
    return(EXTM_PASS);
}
int extm_clr_tip(void)
{
    return(EXTM_PASS);
}
void extm_reinitialize_cookie(void)
{
  //Stub for now until we figure out what to do when
  // a test program is unloaded

    tcLog(EXTM_P_FILE|EXTM_P_PRT, "Got DDP Reinitialize cookie\n");
    if (extm_pinmap.data)
        {
        tcLog(EXTM_P_FILE|EXTM_P_PRT,"Reinit cookie: ddp. freeing pinmap buf: %0*p\n", 2 + int(sizeof(WORD*)<<1), extm_pinmap.data);
        free((void *)extm_pinmap.data);
	extm_pinmap.data=NULL;
        }

}

static char * TranslateDDPChans ( bool secondMap = false )
{
  static char StringChanMap1[2048];
  static char StringChanMap2[2048];
  char *StringChanMap;
  char buffer[512];
  unsigned short nchans;
  unsigned short * clist;
  int x;
  int pos = 0;

  if ( secondMap )
  {
    nchans = num_chans2;
    clist  = chan_list2;
    StringChanMap = StringChanMap2;
  }
  else
  {
    nchans = num_chans;
    clist  = chan_list;
    StringChanMap = StringChanMap1;
  }

  StringChanMap[0] = '\0';

  if ( nchans == 0 )
  {
    StiTraceForEnvision ( "Channel Map contains no channels.", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
    return StringChanMap;
  }
  else
  {
    if(clist[0]==0 || clist[0]>DDP_MAX_CHANS)
      return StringChanMap;

    if ((!secondMap && !using_pins) || (secondMap && !using_pins2))
      StringChanMap[pos++] = '~';

    StringChanMap[pos++] = '\07';
    StringChanMap[pos++] = ((nchans >> 7) & 0x7f) | 0x80;
    StringChanMap[pos++] = (nchans & 0x7f) | 0x80;
  }

  for (x = 0; x < nchans; x++)
  {
    if(clist[x]==0 || clist[x]>DDP_MAX_CHANS)
    {
      sprintf (buffer, "Channel %d is not legal DDP channel.", clist[x] );
      StringChanMap[0] = '\0';
      StiTraceForEnvision ( buffer, STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
      return StringChanMap;
    }

    StringChanMap[pos++] = ((clist[x] >> 7) & 0x7f) | 0x80;
    StringChanMap[pos++] = (clist[x] & 0x7f) | 0x80;    
  }

  return StringChanMap;
}

static SYS_TYPE SysType = SYS_ANYCX;

static int ValidateCageDdp ( const int cage )
{
   if ( SysType == SYS_ANYCX )
      SysType = StiIDriver::GetSysType ();

   switch ( SysType )
   {
   case SYS_UNKNOWN:
	   StiTraceForEnvision ("Unknown tester type.", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	   return -1;

//   case SYS_COBRA:
   default:
	   if ( cage >= 0 && cage <= 3 )
		   return cage + 1;

	   StiTraceForEnvision ("Invalid cage number (possible values are 0..3).", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	   return -1;

   //default:
	  // char buffer[256];
      // sprintf ( buffer, "%s tester does not support multiple cages.", StiInstrumentConfig::GetSysTypeString(SysType) );
	  // StiTraceForEnvision (buffer, STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	  // return -1;
   }
}



static void AddPackedData ( void * dataArray, USHORT numpins, ULONG size, DDP_PIN_TYPE type, bool unload = true )
{
  void * extmbuff;
  int csite, nsites, max_site;
  unsigned long index;

  if ( using_pins )
  {
    char * prt;
    char * dataPrt = (char*) dataArray;

    max_site = VPinMap::MaxSite();
    nsites = VPinMap::SitesEnabled();

    unsigned long bufferSize = (size + sizeof(unsigned long) ) * numpins * nsites + sizeof(unsigned long);

    extmbuff = malloc( bufferSize );
    prt = (char *) extmbuff;
    memcpy (prt, &size, sizeof (unsigned long));       prt += sizeof (unsigned long);

    for ( csite = 0; csite < max_site; csite++ )
    {
      if ( ! VPinMap::IsSiteEnabled(csite+1) ) continue;

      for ( int i = 0; i < numpins; i++ )
      {
	index = csite*numpins+i;
	memcpy ( prt, &index, sizeof (unsigned long));  prt += sizeof (unsigned long);
	memcpy ( prt, dataPrt, size );                  prt += size; dataPrt += size;
      }
    }

    add_data_buffer ( extmbuff, bufferSize );

    if ( unload )
      free ( dataArray );
  }
  else
  {
    if (type == DDP_STRING)
      nsites = VPinMap::SitesEnabled();
    else
      nsites = 1;

    add_data_buffer ( dataArray, size * numpins * nsites, unload );
  }
}  



EXTM_FPTR extm_func[] = 
{ 
    ddp_init,                 /* DDP_OP_INIT               */
    ddp_initsw,               /* DDP_OP_INITSW             */
    ddp_conn_clk,             /* DDP_OP_CONNCLK            */
    ddp_conn_output,          /* DDP_OP_CONNOUTPUT         */
    ddp_disconn_relays,       /* DDP_OP_DISCONNRELAYS      */
    ddp_disconn_output,       /* DDP_OP_DISCONNOUTPUT      */
    ddp_set_freq,             /* DDP_OP_SETFREQ            */
    ddp_set_divider,          /* DDP_OP_SETDIVIDER         */
    ddp_set_edges,            /* DDP_OP_SETEDGES           */
    ddp_set_format,           /* DDP_OP_SETFORMAT          */
    ddp_set_levels,           /* DDP_OP_SETLEVELS          */
    ddp_set_driver,           /* DDP_OP_SETDRIVER          */
    ddp_set_driver_static,    /* DDP_OP_SETDRIVER_STATIC   */
    ddp_set_driver_value,     /* DDP_OP_SETDRIVER_VALUE    */
    ddp_set_ka_vector,        /* DDP_OP_SETKA_VECTOR       */
    ddp_set_ka_tset,          /* DDP_OP_SETKA_TSET         */
    ddp_set_pattern,          /* DDP_OP_SETPATTERN         */
    ddp_set_fail_mode,        /* DDP_OP_SETFAILMODE        */
    ddp_enable_ka,            /* DDP_OP_ENABLEKA           */
    ddp_disable_ka,           /* DDP_OP_DISABLEKA          */
    ddp_start_ka,             /* DDP_OP_STARTKA            */
    ddp_start_pattern,        /* DDP_OP_STARTPATTERN       */
    ddp_abort_ka,             /* DDP_OP_ABORTKA            */
    ddp_abort_pattern,        /* DDP_OP_ABORTPATTERN       */
    ddp_load_pattern,         /* DDP_OP_LOADPATTERN        */
    ddp_unload_pattern,       /* DDP_OP_UNLOADPATTERN      */
    ddp_read_pat_status,      /* DDP_OP_READPAT_STATUS     */
    ddp_read_pat_rcode,       /* DDP_OP_READPAT_RCODE      */
    ddp_sram_define,          /* DDP_OP_SRAM_DEFINE        */
    ddp_sram_clear,           /* DDP_OP_SRAM_CLEAR         */
    ddp_sram_load,            /* DDP_OP_SRAM_LOAD          */
    ddp_sram_read,            /* DDP_OP_SRAM_READ          */
    ddp_sram_enable,          /* DDP_OP_SRAM_ENABLE        */
    ddp_chanmap,              /* DDP_OP_CHANMAP            */
    ddp_comp_hi,              /* DDP_OP_COMPHI             */
    ddp_comp_lo,              /* DDP_OP_COMPLO             */
    ddp_sync,                 /* DDP_OP_SYNC               */
    ddp_relay,                /* DDP_OP_RELAY              */
    ddp_pmu_setmeasi,         /* DDP_OP_PMUSETMEASI        */
    ddp_pmu_setmeasv,         /* DDP_OP_PMUSETMEASV        */
    ddp_pmu_measure,          /* DDP_OP_PMUMEASURE         */
    ddp_rram_define,          /* DDP_OP_RRAM_DEFINE        */
    ddp_rram_clear,           /* DDP_OP_RRAM_CLEAR         */
    ddp_rram_load,            /* DDP_OP_RRAM_LOAD          */
    ddp_rram_read,            /* DDP_OP_RRAM_READ          */
    ddp_rram_enable,          /* DDP_OP_RRAM_ENABLE        */
    ddp_rram_readstatus,      /* DDP_OP_RRAM_READSTATUS    */
    ddp_rram_wait,            /* DDP_OP_RRAM_WAIT          */
    ddp_hram_setup,           /* DDP_OP_HRAM_SETUP         */
    ddp_hram_vectortrigger,   /* DDP_OP_HRAM_VECTORTRIGGER */
    ddp_hram_cycletrigger,    /* DDP_OP_HRAM_CYCLETRIGGER  */
    ddp_hram_vectorfail,      /* DDP_OP_HRAM_VECTORFAIL    */
    ddp_hram_count,           /* DDP_OP_HRAM_COUNT         */
    ddp_hram_clrfails,        /* DDP_OP_HRAM_CLRFAILS      */
    ddp_hram_clrfailflag,     /* DDP_OP_HRAM_CLRFAILFLAG   */
    ddp_hram_disable,         /* DDP_OP_HRAM_DISABLE       */
    ddp_hram_enable,          /* DDP_OP_HRAM_ENABLE        */
    ddp_hram_gfail,           /* DDP_OP_HRAM_GFAIL         */
    ddp_hram_readfail,        /* DDP_OP_HRAM_READFAIL      */
    ddp_hram_cpuflag,         /* DDP_OP_HRAM_CPUFLAG       */
    ddp_hram_seqclr,          /* DDP_OP_HRAM_SEQCLR        */
    ddp_hram_seqread,         /* DDP_OP_HRAM_SEQREAD       */
    ddp_hram_matchpattern,    /* DDP_OP_HRAM_MATCHPATTERN  */
    ddp_aram_define,          /* DDP_OP_ARAM_DEFINE        */
    ddp_aram_clear,           /* DDP_OP_ARAM_CLEAR         */
    ddp_aram_strobe,          /* DDP_OP_ARAM_STROBE        */
    ddp_aram_enable,          /* DDP_OP_ARAM_ENABLE        */
    ddp_aram_status,          /* DDP_OP_ARAM_STATUS        */
    ddp_aram_wait,            /* DDP_OP_ARAM_WAIT          */
    ddp_aram_count,           /* DDP_OP_ARAM_COUNT         */
    ddp_aram_read,            /* DDP_OP_ARAM_READ          */
    ddp_aram_load,            /* DDP_OP_ARAM_LOAD          */
    ddp_syncbusdivider,       /* DDP_OP_SYNCBUSDIVIDER     */
    ddp_jir,                  /* DDP_OP_JIR                */
    ddp_read_pat_burst,       /* DDP_OP_READPAT_BURST      */
    ddp_verify,               /* DDP_OP_VERIFY             */
    ddp_clock_connect,        /* DDP_OP_CLKCONNECT         */
    ddp_trigger_connect,      /* DDP_OP_TRIGCONNECT        */
    ddp_syncbus_connect,      /* DDP_OP_SYNCCONNECT        */
    ddp_syncbus_disconnect,   /* DDP_OP_SYNCDISCONNECT     */
    ddp_a0_condition,         /* DDP_OP_A0COND             */
    ddp_a1_condition,         /* DDP_OP_A1COND             */
    ddp_cycle_count,          /* DDP_OP_CYCLECOUNT         */
    ddp_mod_opcode,           /* DDP_OP_MODOPCODE          */
    ddp_mod_tset,             /* DDP_OP_MODTSET            */
    ddp_mod_chandata,         /* DDP_OP_MODCHANDATA        */
    ddp_qualify,              /* DDP_OP_QUALIFY            */
    ddp_disqualify,           /* DDP_OP_DISQUALIFY         */
    ddp_set_break,            /* DDP_OP_SETBREAK           */
    ddp_clear_break,          /* DDP_OP_CLRBREAK           */
    ddp_break_enable,         /* DDP_OP_BREAKEN            */
    ddp_break_disable,        /* DDP_OP_BREAKDIS           */
    ddp_execute_step,         /* DDP_OP_EXECSTEP           */
    ddp_execute_continue,     /* DDP_OP_EXECCONT           */
    ddp_hram_readback,        /* DDP_OP_HRAMREADBACK       */
    ddp_run_debuger,          /* DDP_OP_RUNDEBUG           */
    ddp_dut_enable,           /* DDP_OP_DUTENABLE          */
    ddp_dut_disable,          /* DDP_OP_DUTDISABLE         */
    ddp_check_cal,            /* DDP_OP_CHECK_CAL          */

    dtmu_connect,             /* DTMU_OP_CONNECT           */
    dtmu_measrise,            /* DTMU_OP_MEASURERISE       */
    dtmu_measfall,            /* DTMU_OP_MEASUREFALL       */
    dtmu_setfreq,             /* DTMU_OP_SETFREQ           */
    dtmu_setpulse,            /* DTMU_OP_SETPULSE          */
    dtmu_setdelay,            /* DTMU_OP_SETDELAY          */
    dtmu_start,               /* DTMU_OP_START             */
    dtmu_readmeasure,         /* DTMU_OP_READMEASURE       */
    dtmu_readmeasurechan,     /* DTMU_OP_READMEASURECHA    */    
    ddp_hram_read_pin_data,   /* DDP_OP_HRAM_PINDATA       */

    ddp_a0_condition_clear,   /* DDP_OP_CA0COND            */
    ddp_a1_condition_clear,   /* DDP_OP_CA1COND            */

    ddp_pstart_disable,       /* DDP_OP_PSTART_DISABLE     */
    ddp_pattern_stop,         /* DDP_OP_PATTERNSTOP        */
    ddp_read_pin_fail_count,  /* DDP_OP_PINFAILCOUNT       */
    ddp_disconn_dtmu,         /* DDP_OP_DISCONNDTMU        */
    ddp_hvdp_mode,            /* DDP_OP_HVDPMODE           */
    dtmu_connect_old,         /* DTMU_OP_CONNECT_OLD       */
    ddp_select_site,          /* DDP_OP_SITESELECT         */
    ddp_set_hvdp,             /* DDP_OP_SETHVDP            */
    ddp_select_cage,          /* DDP_OP_SELECT_CAGE 	   */
    ddp_deselect_cage,        /* DDP_OP_DESELECT_CAGE 	   */
    ddp_ppmu_fm,		/* DDP_OP_PPMU_FM	    	*/
    ddp_ppmu_fnmv,      	/* DDP_OP_PPMU_FNMV		*/
    ddp_ppmu_gonogo_dis,	/* DDP_OP_PPMU_GONOGO_DIS	*/
    ddp_ppmu_gonogo_meas,	/* DDP_OP_PPMU_GONOGO_MEAS	*/  
    ddp_ppmu_force		/* DDP_OP_PPMU_FORCE		*/
   
};

unsigned short StartOpcode = DDP_FIRST_OPCODE;
unsigned short EndOpcode   = DDP_LAST_OPCODE;

unsigned short ExtmID = TM_EXTM_04;
PINMAP_STRUCT    extm_pinmap;

char default_pin[] = "1";

bool extm_reset_wrapper ( void )
{
  ValidateDriver ( ExtmID );
  return true;
}    

bool extm_init_wrapper ( void )
{
  extm_pinmap.data=NULL;
  if ( ! InstallDriver ( EXTM_DRIVER_DDP, TM_EXTM_04 ) )
    return false;

  extm_reset_wrapper ();
  return true;
}


/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are functions that interface with the Step Tech
 ***   DDP drivers
 ***    
 **************************************************************************
 **************************************************************************
 */

#define STATUS_RETURN(a) {                            \
                         STISTATUS sts = (a);         \
                         if ( sts == STISTATUS_OK )   \
                            return (EXTM_PASS);       \
                         else                         \
                            return (EXTM_FAULT);      \
                         }


int ddp_sync(void)             /*DDP_OP_SYNC*/
{
  STISTATUS code;
  UINT flag;
  Ddp ddp;

  flag=getLWdFrmAP();

  STATUS_RETURN ( ddp.SyncAllClocks() )
}

int ddp_init(void)             /*DDP_OP_INIT*/
{
  STISTATUS code;
  DDP_BOARD_TYPE flag;
  Ddp ddp;

  flag = (DDP_BOARD_TYPE) getLWdFrmAP();

  STATUS_RETURN ( ddp.Reset( flag ) )
}

int ddp_initsw(void)           /*DDP_OP_INITSW*/
{
  STISTATUS code;
  DDP_BOARD_TYPE flag;
  Ddp ddp;

  flag = (DDP_BOARD_TYPE) getLWdFrmAP();

  //  STATUS_RETURN ( ddp.Init(DDP_ALL_BOARDS_NOMAP) )
  STATUS_RETURN ( ddp.Init(DDP_ALL_BOARDS) )
}

int ddp_conn_clk(void)         /*DDP_OP_CONNCLK*/
{
    DDP_CLOCK_SET flag;
    DDP_PIN_TYPE chan_flag;
    char * pin_name=NULL;
    Ddp ddp;

    flag=(DDP_CLOCK_SET)getLWdFrmAP();
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
      pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);

    STATUS_RETURN ( ddp.ClockSelect(pin_name,flag) )
}

int ddp_conn_output(void)      /*DDP_OP_CONNOUTPUT*/
{
    DDP_PIN_STATE flag;
    DDP_PIN_TYPE chan_flag;
    char * pin_name=NULL;
    Ddp ddp;

    bool index_flag;
    UINT index=0;

    flag=(DDP_PIN_STATE)getLWdFrmAP();
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);

    index_flag=(bool)getLWdFrmAP();
    if(index_flag)
    {
      index=getLWdFrmAP();
      STATUS_RETURN ( ddp.OnePinRelayState (pin_name, index, flag) )
    }
    else
      STATUS_RETURN ( ddp.PinRelayState (pin_name, flag) )
}

int ddp_disconn_relays(void)   /*DDP_OP_DISCONNRELAYS*/
{
    UINT flag;
    Ddp ddp;

    flag=getLWdFrmAP();

    STATUS_RETURN ( ddp.ClearRelays() )
}

int ddp_disconn_output(void)   /*DDP_OP_DISCONNOUTPUT*/
{
  return ddp_conn_output();
}

int ddp_set_freq(void)         /*DDP_OP_SETFREQ*/
{
    DDP_MASTER_CLOCK_SRC src;
    double freq;
    Ddp ddp;

    src = (DDP_MASTER_CLOCK_SRC) getLWdFrmAP();

    if ( src != DDP_DISABLE_CLOCK )
      freq = getDblFrmAP();
    else
      freq = 0.0;

    STATUS_RETURN( ddp.MasterClock(src,freq) )
}

int ddp_set_divider(void)      /*DDP_OP_SETDIVIDER*/
{
    UINT flag;
    STISTATUS code;
    Ddp ddp;

    int t0, c0;
    char * TsetName;

    flag=getLWdFrmAP();
    t0=(int)getLWdFrmAP();
    c0=(int)getLWdFrmAP();
    TsetName=get_string();

    code = ddp.C0Clock (TsetName, c0);

    if ( code != STISTATUS_OK )
      return (EXTM_FAULT);

    STATUS_RETURN( ddp.T0Clock (TsetName, t0) )
}

int ddp_set_edges(void)        /*DDP_OP_SETEDGES*/
{
    DDP_TIMING_EDGE flag;
    DDP_PIN_TYPE chan_flag;
    char * pin_name=NULL;
    Ddp ddp;

    char  *TsetName=NULL;
    float StartTime, EndTime;

    flag       = (DDP_TIMING_EDGE)getLWdFrmAP();
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
      pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);

    StartTime  = getFltFrmAP();
    EndTime    = getFltFrmAP();
    TsetName   = get_string();


    STATUS_RETURN( ddp.Delays(pin_name, TsetName, flag, StartTime, EndTime) )
}

int ddp_set_format(void)       /*DDP_OP_SETFORMAT*/
{
    STISTATUS code;
    DDP_FORMAT flag;
    DDP_PIN_TYPE chan_flag;
    char * pin_name=NULL;
    Ddp ddp;

    flag=(DDP_FORMAT)getLWdFrmAP();/*number of pairs in AP*/
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    STATUS_RETURN( ddp.Format(pin_name,flag) );
}

int ddp_set_levels(void)       /*DDP_OP_SETLEVELS*/
{
    STISTATUS code;
    UINT flag;
    DDP_PIN_TYPE chan_flag;
    char * pin_name=NULL;
    int i;
    Ddp ddp;

    DDP_REF fmt_flag[8];/*Max num levels*/
    float level[8];

    flag=getLWdFrmAP();/*number of pairs in AP*/
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        
        
    for(i=0; i<flag; i++)
    {
        fmt_flag[i]=(DDP_REF)getLWdFrmAP();
        level[i]=getFltFrmAP();
	code = ddp.SetRef (pin_name, fmt_flag[i], level[i]);

	if ( code == STISTATUS_ERROR )
	  return (EXTM_FAULT);
    }
    return (EXTM_PASS);
}

int ddp_set_driver(void)       /*DDP_OP_SETDRIVER*/
{
    UINT flag;
    DDP_PIN_TYPE chan_flag;
    char * pin_name=NULL;
    Ddp ddp;

    flag=getLWdFrmAP();
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    STATUS_RETURN( ddp.ClearUserPinControl(pin_name) )
}

int ddp_set_driver_static(void)       /*DDP_OP_SETDRIVER_STATIC*/
{
    DDP_PIN_VALUE flag;
    STISTATUS code;
    DDP_PIN_TYPE chan_flag;
    char * pin_name=NULL;
    Ddp ddp;

    flag=(DDP_PIN_VALUE)getLWdFrmAP();
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    if ( flag == DDP_DATA_LOW || flag == DDP_DATA_HIGH )
    {
      code = ddp.SetUserPinControl ( pin_name, DDP_DRIVER_ON );
      if ( code != STISTATUS_OK )
	return (EXTM_FAULT);
    }

    STATUS_RETURN( ddp.SetUserPinControl ( pin_name, flag ) )
}

int ddp_set_driver_value(void)       /*DDP_OP_SETDRIVER_VALUE*/
{
    STISTATUS code;
    DDP_PIN_VALUE flag;
    DDP_PIN_TYPE chan_flag;
    char * pin_name=NULL;
    Ddp ddp;

    flag=(DDP_PIN_VALUE)getLWdFrmAP();
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    if ( flag == DDP_DATA_LOW || flag == DDP_DATA_HIGH )
    {
      code = ddp.SetPatternPinControl ( pin_name, DDP_DRIVER_ON );
      if ( code != STISTATUS_OK )
	return (EXTM_FAULT);
    }

    STATUS_RETURN( ddp.SetPatternPinControl ( pin_name, flag ) )
}

int ddp_set_ka_vector(void)    /*DDP_OP_SETKA_VECTOR*/
{
    DDP_PIN_DATA flag;
    DDP_PIN_TYPE chan_flag;
    char * pin_name=NULL;
    Ddp ddp;

    flag = (DDP_PIN_DATA)getLWdFrmAP();
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    STATUS_RETURN( ddp.KeepAlive( pin_name, flag ) )
}

int ddp_set_ka_tset(void)      /*DDP_OP_SETKA_TSET*/
{
    UINT flag;
    char *TsetName;
    Ddp ddp;

    flag=getLWdFrmAP();
    TsetName=get_string();

    STATUS_RETURN( ddp.KeepAliveTset(TsetName) )
}

int ddp_set_pattern(void)      /*DDP_OP_SETPATTERN*/
{
    UINT flag;
    char * PatternName;
    Ddp ddp;

    flag=getLWdFrmAP();
    PatternName=get_string();

    STATUS_RETURN( ddp.PatternCurrent(PatternName) )
}

int ddp_set_fail_mode(void)    /*DDP_OP_SETFAILMODE*/
{
    DDP_FIRST_FAIL_MODE flag;
    Ddp ddp;

    flag=(DDP_FIRST_FAIL_MODE)getLWdFrmAP();

    STATUS_RETURN ( ddp.FirstFail(flag) )
}

int ddp_enable_ka(void)        /*DDP_OP_ENABLEKA*/
{
    DDP_PIN_TYPE chan_flag;
    UINT flag;
    char * pin_name=NULL;
    Ddp ddp;

    flag=getLWdFrmAP();
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    STATUS_RETURN( ddp.KeepAliveEnable(pin_name) )
}

int ddp_disable_ka(void)       /*DDP_OP_DISABLEKA*/
{
    DDP_PIN_TYPE chan_flag;
    UINT flag;
    char * pin_name=NULL;
    Ddp ddp;

    flag=getLWdFrmAP();
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    STATUS_RETURN( ddp.KeepAliveDisable(pin_name) )
}

int ddp_start_ka(void)         /*DDP_OP_STARTKA*/
{
    UINT flag;
    Ddp ddp;

    flag=getLWdFrmAP();

    STATUS_RETURN( ddp.ForceKeepAlive() )
}

int ddp_start_pattern(void)    /*DDP_OP_STARTPATTERN*/
{
    UINT flag;
    STISTATUS code;
    char * PatternLabel = NULL;
    bool ExtTrigger;
    SYNCBUS_LINE sync;
    Ddp ddp;

    flag=getLWdFrmAP();

    if(flag&DDP_PATSTART_LABEL)
      PatternLabel=get_string();

    if ( flag & DDP_PATSTART_EXTTRIGGER )
      ExtTrigger = true;
    else if ( flag & DDP_PATSTART_SYNCTRIGGER )
    {
      sync = (SYNCBUS_LINE) getLWdFrmAP();

      code = ddp.SetExtTrigger (sync);
      if ( code != STISTATUS_OK )
	return (EXTM_FAULT);
      
      ExtTrigger = true;
    }
    else
      ExtTrigger = false;

    if(flag&DDP_PATSTART_LABEL)
      STATUS_RETURN( ddp.BurstEnableAt ( PatternLabel, ExtTrigger ) )
    else
      STATUS_RETURN( ddp.BurstEnable ( ExtTrigger ) )
}

int ddp_abort_ka(void)         /*DDP_OP_ABORTKA*/
{
    UINT flag;
    Ddp ddp;

    flag=getLWdFrmAP();

    STATUS_RETURN( ddp.ForceIdle() )
}

int ddp_abort_pattern(void)    /*DDP_OP_ABORTPATTERN*/
{
    UINT flag;
    Ddp ddp;

    flag=getLWdFrmAP();

    STATUS_RETURN( ddp.ForceIdle() )
}

int ddp_load_pattern(void)     /*DDP_OP_LOADPATTERN*/
{
    UINT flag;
    char * PatternName;
    Ddp ddp;

    flag=getLWdFrmAP();
    PatternName=get_string();

    if ( flag )
      STATUS_RETURN( ddp.PatternLoad(PatternName, (DDP_PATTERN_LOAD_MODE)0x04) )  // DDP_PATTERN_NO_PARALLEL
    else
      STATUS_RETURN( ddp.PatternLoad(PatternName) )
}

int ddp_unload_pattern(void)   /*DDP_OP_UNLOADPATTERN*/
{
    UINT flag;
    char * PatternName;
    Ddp ddp;

    flag=getLWdFrmAP();

    if ( flag )
    {
      PatternName=get_string();
      STATUS_RETURN( ddp.PatternUnLoad(PatternName) )
    }
    else
    {
      ddp.CleanPatternList();
      return (EXTM_PASS);
    }
}

int ddp_read_pat_status(void)  /*DDP_OP_READPAT_STATUS*/
{
    UINT flag;
    USHORT status;
    Ddp ddp;

    flag=getLWdFrmAP();

    DsqList dsqList;
    dsqInstance = dsqList.DsqObj(); 
    ddp.BurstInProgress(&status);

    add_data_buffer (&status, sizeof (USHORT), false);

    return (EXTM_PASS);
}

int ddp_read_pat_burst(void)  /*DDP_OP_READPAT_BURST*/
{
    UINT flag;
    USHORT status, burst;
    Ddp ddp;

    flag=getLWdFrmAP();

    DsqList dsqList;
    dsqInstance = dsqList.DsqObj();
    burst = ddp.BurstInProgress(&status);

    add_data_buffer (&burst, sizeof (USHORT), false);

    return (EXTM_PASS);
}

int ddp_read_pat_rcode(void)   /*DDP_OP_READPAT_RCODE*/
{
    unsigned short code;
    UINT flag;
    unsigned short ddata[OEM_CAGES]; //GAA hack for multi-sequencer
    int result; //GAA hack for multi-sequencer
    Ddp ddp;

    flag=getLWdFrmAP();

    code = ddp.BurstReadCode(ddata);
    DsqList dsqList;
    result = ddata[dsqList.GetCage() - 1];

    add_data_buffer (&result, sizeof (int), false);

    return (EXTM_PASS);
}

int ddp_sram_define(void)      /*DDP_OP_SRAM_DEFINE*/
{
    DDP_PIN_TYPE chan_flag;
    STISTATUS code;
    UINT flag;
    char * pin_name=NULL;
    char * wave = NULL;
    ULONG points;
    DDP_WAVE_MODE mode;
    int nbits, x;
    USHORT unitList[MAX_DPC_BOARDS];
    Ddp ddp;
    

    flag=getLWdFrmAP();

    wave = get_string();

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
    {
      pin_name=TranslateDDPChans();
    }

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    points = getLWdFrmAP();
    mode = (DDP_WAVE_MODE)flag;

    nbits = getWdFrmAP();

    code = ddp.SendWaveformMapFor ( pin_name, wave, points, nbits, mode );

    if ( code != STISTATUS_OK )
      return (EXTM_FAULT);

    return (EXTM_PASS);
}

int ddp_sram_clear(void)       /*DDP_OP_SRAM_CLEAR*/
{
    STISTATUS code;
    UINT flag;
    char * wave = NULL;
    Ddp ddp;

    flag=getLWdFrmAP();
    wave = get_string();

    STATUS_RETURN ( ddp.SendWaveformUnmap (wave) )
}

int ddp_sram_load(void)        /*DDP_OP_SRAM_LOAD*/
{
    STISTATUS code;
    void * data;
    ULONG addr;
    ULONG points;
    ULONG length;
    char * wave = NULL;
    char * pin_map = NULL;
    char pin_list[2048];
    USHORT * dataArray;
    ULONG offset;
    ULONG vectors;
    int mode;
    unsigned char width;
    unsigned int count;
    UINT flag;
    Ddp ddp;
    DDP_PIN_TYPE chan_flag;
    int pin_number, valid_pins, x, p;
    bool extend_list = false;
    BOOL validated[256];

    flag=getLWdFrmAP();

    wave = get_string();

    code = ddp.SendWaveformMode ( wave, &mode, &width, &count);

    if ( code != STISTATUS_OK )
      return ( EXTM_FAULT);

    if ( flag & DDP_FLAG_FOR )
    {
      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      if(chan_flag==DDP_STRING)
      {
        strcpy (pin_list,get_string());
	//	extend_list = true;
      }
      else
      {
	strcpy (pin_list,TranslateDDPChans());
	//	if ( using_pins )
	//	  extend_list = true;
      }

      if ( pin_list[0] == '\0' )
	return (EXTM_FAULT);        

      if ( ddp.ChanMapValidate(pin_list, &pin_number, &valid_pins, validated) != STISTATUS_OK )
	return (EXTM_FAULT);

      if(chan_flag==DDP_STRING)
	num_chans = pin_number;
    }

    if ( flag & DDP_FLAG_AT )
    {
      offset = getLWdFrmAP();
      vectors = getLWdFrmAP();
    }
    else
    {
      vectors = count;
    }

    length     = getLWdFrmAP();
    data       = getVptrFrmAP();
    
    points    = length / sizeof (USHORT);
    dataArray = (USHORT *) malloc (length);
    memcpy ( dataArray, data, length );

    if ( flag & DDP_FLAG_MAP )
    {
      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      if(chan_flag==DDP_STRING)
        pin_map=get_string();
      else
	pin_map=TranslateDDPChans(false);

      if ( pin_map[0] == '\0' )
	return (EXTM_FAULT);        
    }

    if ( flag & DDP_FLAG_FOR )
    {
      // really should check for points != (vectors*((width-1)/16 + 1)) * (number_of_pincards in pin_list)
       if ( points < (vectors*((width-1)/16 + 1)) )
       {
         StiTraceForEnvision ( "Invalid array size", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	 free ( dataArray );
	 return (EXTM_FAULT);
       }
    }
    else {
       if ( points != (vectors*((width-1)/16 + 1)) )
       {
         StiTraceForEnvision ( "Invalid array size", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	 free ( dataArray );
	 return (EXTM_FAULT);
       }
    }

    if ( flag & DDP_FLAG_FOR )
    {
       if ( flag & DDP_FLAG_AT )
         code = ddp.SendLoadAtFor ( pin_list, wave, dataArray, offset, vectors, pin_map );
       else
         code = ddp.SendLoadFor ( pin_list, wave, dataArray, pin_map );
    }
    else {
       if ( flag & DDP_FLAG_AT )
         code = ddp.SendLoadAt ( wave, dataArray, offset, vectors, pin_map );
       else
         code = ddp.SendLoad ( wave, dataArray, pin_map );
    }
    free ( dataArray );
    
    if ( code == STISTATUS_OK )
      return (EXTM_PASS);
    else
      return (EXTM_FAULT);
}

int ddp_sram_read(void)        /*DDP_OP_SRAM_READ*/
{
    STISTATUS code;
    char * wave = NULL;
    char * pin_map = NULL;
    char pin_list[2048];
    USHORT * dataArray, *dArray;
    ULONG vectors;
    int mode;
    unsigned char width;
    unsigned int count;
    UINT flag;
    Ddp ddp;
    int pin_number, valid_pins, x, p;
    BOOL validated[256];
    DDP_PIN_TYPE chan_flag;
    int csite, nsites, sites, site;
    bool extend_list = false;

    flag=getLWdFrmAP();
    wave = get_string();

    if ( flag & DDP_FLAG_FOR )
    {
      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      if(chan_flag==DDP_STRING)
      {
        strcpy (pin_list,get_string());
	extend_list = true;
      }
      else
      {
	strcpy (pin_list,TranslateDDPChans());
	if ( using_pins )
	  extend_list = true;
      }

      if ( pin_list[0] == '\0' )
	return (EXTM_FAULT);        

      if ( ddp.ChanMapValidate(pin_list, &pin_number, &valid_pins, validated) != STISTATUS_OK )
	return (EXTM_FAULT);

      if(chan_flag==DDP_STRING)
	num_chans = pin_number;
    }

    csite = VPinMap::CurrentSite();
    nsites = VPinMap::SitesEnabled();

    code = ddp.SendWaveformMode ( wave, &mode, &width, &count);

    if ( code != STISTATUS_OK )
      return ( EXTM_FAULT);

    vectors = count*((width-1)/16 + 1);

    if ( flag & DDP_FLAG_MAP )
    {
      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      if(chan_flag==DDP_STRING)
        pin_map=get_string();
      else
      {
	if ( flag & DDP_FLAG_FOR )
	  pin_map=TranslateDDPChans(true);
	else
	{
	  pin_map=TranslateDDPChans(false);
	  using_pins = false;
	}
      }

      if ( pin_map[0] == '\0' )
	return (EXTM_FAULT);        
    }

    if ( flag & DDP_FLAG_FOR )
    {
      if ( extend_list )
	dArray = (USHORT *) malloc (sizeof (USHORT) * vectors * valid_pins * nsites);
      else
	dArray = (USHORT *) malloc (sizeof (USHORT) * vectors * valid_pins);

      code = ddp.SendReadFor ( pin_list, wave, dArray, pin_map );

      if ( code == STISTATUS_OK )
      {
	sites = VPinMap::MaxSite();

	if ( extend_list )
	  dataArray = (USHORT *) malloc ( sizeof (USHORT) * vectors * pin_number * nsites );
	else
	  dataArray = (USHORT *) malloc ( sizeof (USHORT) * vectors * pin_number );

	p = 0;
	for ( x = 0; x < pin_number; x++ )
	{
	  if ( validated[x] )
	  {
	    if ( extend_list )
	      for ( csite = 0; csite < nsites; csite++ )
		memcpy ( &(dataArray[vectors*(x+pin_number*(csite))]), &(dArray[vectors*(p+valid_pins*csite)]), sizeof (USHORT)*vectors );
	    else
	      memcpy ( &(dataArray[vectors * x]), &(dArray[vectors * p]), sizeof (USHORT) * vectors );
	    p++;
	  }
	  else
	  {
	    if ( extend_list )
	      for ( csite = 0; csite < nsites; csite++ )
		memset ( &(dataArray[vectors * (x+pin_number*csite)]), 0, sizeof (USHORT) * vectors );
	    else
	      memset ( &(dataArray[vectors * x]), 0, sizeof (USHORT) * vectors );
	  }
	}

	AddPackedData ( dataArray, pin_number, sizeof (USHORT) * vectors, chan_flag );
	free (dArray);
	return (EXTM_PASS);
      }
      else
      {
	free (dArray);
	return (EXTM_FAULT);
      }
    }
    else
    {
      dataArray = (USHORT *) malloc ( sizeof (USHORT) * vectors * MAX_DPC_BOARDS );
      
      code = ddp.SendRead ( wave, dataArray, pin_map );	

      if ( code == STISTATUS_OK )
      {
	add_data_buffer ( dataArray, sizeof (USHORT) * vectors * MAX_DPC_BOARDS );
	return (EXTM_PASS);
      }
      else
      {
	free ( dataArray );
	return (EXTM_FAULT);
      }
    }
}

int ddp_sram_enable(void)      /*DDP_OP_SRAM_ENABLE*/
{
    DDP_PIN_TYPE chan_flag;
    char * wave = NULL;
    char * pin_map = NULL;
    ULONG offset;
    ULONG vectors;
    UINT flag;
    DDP_SEND_TRIGGER trigger;
    Ddp ddp;

    flag=getLWdFrmAP();

    wave = get_string();

    if ( flag & DDP_FLAG_AT )
    {
      offset = getLWdFrmAP();
      vectors = getLWdFrmAP();
    }

    if ( flag & DDP_FLAG_MAP )
    {
      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      if(chan_flag==DDP_STRING)
        pin_map=get_string();
      else
      {
	pin_map=TranslateDDPChans();
      }

      if ( pin_map[0] == '\0' )
	return (EXTM_FAULT);        
    }

    trigger = (DDP_SEND_TRIGGER) getLWdFrmAP();

    if ( flag & DDP_FLAG_AT )
      STATUS_RETURN ( ddp.SendEnableAt ( wave, offset, vectors, trigger, pin_map ) )
    else
      STATUS_RETURN ( ddp.SendEnable ( wave, trigger, pin_map ) )
}

int ddp_chanmap(void)          /*DDP_OP_CHANMAP*/
{
    UINT flag;
    USHORT chan, slot, pin;
    Ddp ddp;

    flag=getLWdFrmAP();

    chan=getWdFrmAP();
    slot=getWdFrmAP();
    pin =getWdFrmAP();

    STATUS_RETURN ( ddp.MapDUTPin (chan, slot, pin) )
}

int ddp_comp_hi(void)
{
    DDP_PIN_TYPE chan_flag;
    STISTATUS code;
    UINT flag;
    char * pin_name=NULL;
    int points, x, p;
    Ddp ddp;
    USHORT * pinState;
    USHORT * state;

    BOOL valid_pins[256];
    int valnum;
    int pinnum;
    int csite, nsites;
    bool extend_list = false;

    flag=getLWdFrmAP();

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
    {
      pin_name=get_string();
      extend_list = true;
    }
    else
    {
      pin_name=TranslateDDPChans();
      if ( using_pins )
	extend_list = true;
    }

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        
    
    nsites = VPinMap::SitesEnabled();

    ddp.ChanMapValidate (pin_name, &pinnum, &valnum, valid_pins);

    if(chan_flag==DDP_STRING)
      num_chans = pinnum;

    if ( extend_list )
      pinState = (USHORT *) malloc ( sizeof(USHORT) * ((valnum*nsites-1)/16+1) );
    else
      pinState = (USHORT *) malloc ( sizeof(USHORT) * ((valnum-1)/16+1) );

    code = ddp.GetCompHigh (pin_name, pinState);

    if ( code != STISTATUS_OK )
    {
      free (pinState);
      return (EXTM_FAULT);
    }

    if ( extend_list )
      state = (USHORT *)malloc ( sizeof (USHORT) * pinnum * nsites );
    else
      state = (USHORT *)malloc ( sizeof (USHORT) * pinnum );

    p = 0;

    if ( extend_list )
    {
      for ( x=0; x < pinnum; x++ )
      {
	if ( valid_pins[x] )
	{
	  for ( csite = 0; csite < nsites; csite++ )
	    state[x+csite*pinnum] = ( pinState[((nsites*valnum)-(csite*valnum)-p-1)/16] &
				      (1 << (((nsites*valnum)-(csite*valnum)-p-1) % 16))) ? TRUE : FALSE;
	  p++;
	}
	else
	{
	  for ( csite = 0; csite < nsites; csite++ )
	    state[x+csite*pinnum] = FALSE;
	}
      }
    }
    else
    {
      for ( x=0; x < pinnum; x++ )
      {
	if ( valid_pins[x] )
	{
	  state[x] = ( pinState[(valnum-p-1)/16] & (1 << ((valnum-p-1) % 16))) ? TRUE : FALSE;
	  p++;
	}
	else
	{
	  state[x] = FALSE;
	}
      }
    }

    AddPackedData ( state, pinnum, sizeof(USHORT), chan_flag );
    free ( pinState );

    return (EXTM_PASS);
}

int ddp_comp_lo(void)
{
    DDP_PIN_TYPE chan_flag;
    STISTATUS code;
    UINT flag;
    char * pin_name=NULL;
    int points, x, p;
    Ddp ddp;
    USHORT * pinState;
    USHORT * state;
    BOOL valid_pins[256];
    int valnum;
    int pinnum;
    int csite, nsites;
    bool extend_list = false;

    flag=getLWdFrmAP();

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
    {
      pin_name=get_string();
      extend_list = true;
    }
    else
    {
      pin_name=TranslateDDPChans();
      if ( using_pins )
	extend_list = true;
    }

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        
    
    nsites = VPinMap::SitesEnabled();

    ddp.ChanMapValidate (pin_name, &pinnum, &valnum, valid_pins);

    if(chan_flag==DDP_STRING)
      num_chans = pinnum;

    if ( extend_list )
      pinState = (USHORT *) malloc ( sizeof(USHORT) * ((valnum*nsites-1)/16+1) );
    else
      pinState = (USHORT *) malloc ( sizeof(USHORT) * ((valnum-1)/16+1) );

    code = ddp.GetCompLow (pin_name, pinState);
    if ( code != STISTATUS_OK )
      return (EXTM_FAULT);

    if ( extend_list )
      state = (USHORT *)malloc ( sizeof (USHORT) * pinnum * nsites );
    else
      state = (USHORT *)malloc ( sizeof (USHORT) * pinnum );

    p = 0;

    if ( extend_list )
    {
      for ( x=0; x < pinnum; x++ )
      {
	if ( valid_pins[x] )
	{
	  for ( csite = 0; csite < nsites; csite++ )
	    state[x+csite*pinnum] = ( pinState[((nsites*valnum)-(csite*valnum)-p-1)/16] &
				      (1 << (((nsites*valnum)-(csite*valnum)-p-1) % 16))) ? TRUE : FALSE;
	  p++;
	}
	else
	{
	  for ( csite = 0; csite < nsites; csite++ )
	    state[x+csite*pinnum] = FALSE;
	}
      }
    }
    else
    {
      for ( x=0; x < pinnum; x++ )
      {
	if ( valid_pins[x] )
	{
	  state[x] = ( pinState[(valnum-p-1)/16] & (1 << ((valnum-p-1) % 16))) ? TRUE : FALSE;
	  p++;
	}
	else
	{
	  state[x] = FALSE;
	}
      }
    }

    AddPackedData ( state, pinnum, sizeof(USHORT), chan_flag );
    free ( pinState );

    return (EXTM_PASS);
}

int ddp_relay (void)
{
  ULONG flag;
  ULONG index_flag;
  int index;
  DDP_PIN_RELAY relay;
  DDP_RELAY_STATE state;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  Ddp ddp;

  flag = getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        
  
  state = (DDP_RELAY_STATE) getLWdFrmAP();
  relay = (DDP_PIN_RELAY) getLWdFrmAP();

  index_flag = getLWdFrmAP();

  if ( index_flag )
  {
    index = getLWdFrmAP();
    STATUS_RETURN ( ddp.OnePinRelay ( pin_name, index, relay, state ) )
  }
  else
    STATUS_RETURN ( ddp.PinRelay ( pin_name, relay, state ) )
}

int ddp_pmu_setmeasi ( void )
{
  ULONG flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  DDP_PMU_I_RANGE range;
  float fv;
  float imax;
  Ddp ddp;

  flag = getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  fv = getFltFrmAP();
  imax = getFltFrmAP();
  imax = fabs(imax);

  if ( imax <= (1e-5)*1.000001 )
    range = DDP_I_RANGE_10UA;
  else if ( imax <= (1e-4)*1.000001 )
    range = DDP_I_RANGE_100UA;
  else if ( imax <= (1e-3)*1.000001 )
    range = DDP_I_RANGE_1MA;
  else if ( imax <= (4e-2)*1.000001 )
    range = DDP_I_RANGE_40MA;
  else
  {
    StiTraceForEnvision ( "Illegal current range (40mA max).", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
    return (EXTM_FAULT);
  }

  STATUS_RETURN ( ddp.PMUSetMeasureI ( pin_name, range, fv ) )
}

int ddp_pmu_setmeasv ( void )
{
  ULONG flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  DDP_PMU_I_RANGE range;
  float fi;
  float imax;
  Ddp ddp;

  flag = getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  fi = getFltFrmAP();
  imax = getFltFrmAP();
  imax = fabs(imax);

  if ( imax <= (1e-5)*1.000001 )
    range = DDP_I_RANGE_10UA;
  else if ( imax <= (1e-4)*1.000001 )
    range = DDP_I_RANGE_100UA;
  else if ( imax <= (1e-3)*1.000001 )
    range = DDP_I_RANGE_1MA;
  else if ( imax <= (4e-2)*1.000001 )
    range = DDP_I_RANGE_40MA;
  else
  {
    StiTraceForEnvision ( "Illigal IRange (40mA max).", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
    return (EXTM_FAULT);
  }

  STATUS_RETURN ( ddp.PMUSetMeasureV ( pin_name, range, fi ) )
}

int ddp_pmu_measure ( void )
{
  STISTATUS code;
  ULONG flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  DDP_PMU_I_RANGE range;
  float * results;
  double * dresults;
  double * tresults;
  int x, p, i;
  Ddp ddp;
  BOOL valid_pins[256];
  int valnum;
  int pinnum, size;
  int csite, nsites, count, c;
  bool extend_list = false;

  flag = getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
  {
    pin_name=get_string();
    extend_list = true;
  }
  else
  {
    pin_name=TranslateDDPChans();
    if ( using_pins )
      extend_list = true;
  }
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  nsites = VPinMap::SitesEnabled();

  ddp.ChanMapValidate (pin_name, &pinnum, &valnum, valid_pins);
    
  if(chan_flag==DDP_STRING)
    num_chans = pinnum;

  if ( extend_list )
    size = valnum * nsites;
  else
    size = valnum;
  
    dresults = (double *) malloc ( sizeof(double) * size );
    tresults = (double *) malloc ( sizeof(double) * size );    

  if ( flag & DDP_FLAG_PMU_AV ) {
    for (i = 0; i < size; i++) 
      dresults[i] = 0.0;

    count = getIntFrmAP();
    if (count < 1) 
      count = 1;
    for (c = 0; c < count; c++) {    
      code = ddp.PMUMeasure ( pin_name, tresults );
      if ( code != STISTATUS_OK )
        return (EXTM_FAULT);
      for (i = 0; i < size; i++) 
        dresults[i] = dresults[i] + tresults[i];
    }    
    
    for (i = 0; i < size; i++) 
      dresults[i] = (dresults[i] / count);
    
  } else {
    code = ddp.PMUMeasure ( pin_name, dresults );
  }

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);

  if ( extend_list )
    results = (float *) malloc ( sizeof (float) * pinnum * nsites );
  else
    results = (float *) malloc ( sizeof (float) * pinnum );

  p = 0;

  if ( extend_list )
  {
    for ( x = 0; x < pinnum; x++ )
    {
      if (valid_pins[x])
      {
	for ( csite = 0; csite < nsites; csite++ )
	  results[x+csite*pinnum] = dresults[p+csite*valnum];
	p++;
      }
      else
      {
	for ( csite = 0; csite < nsites; csite++ )
	  results[x+csite*pinnum] = INVALID_FLOAT;
      }
    }
  }
  else
  {
    for ( x = 0; x < pinnum; x++ )
    {
      if (valid_pins[x])
      {
	results[x] = dresults[p];
	p++;
      }
      else
      {
	results[x] = INVALID_FLOAT;
      }
    }
  }

  free ( dresults );
  free ( tresults );

  AddPackedData ( results, pinnum, sizeof ( float ), chan_flag );
  
  return (EXTM_PASS);
}

int ddp_rram_define(void)      /*DDP_OP_RRAM_DEFINE*/
{
    DDP_PIN_TYPE chan_flag;
    STISTATUS code;
    UINT flag;
    char * pin_name=NULL;
    char * wave = NULL;
    ULONG points;
    DDP_WAVE_MODE mode;
    int nbits, x;
    USHORT unitList[MAX_DPC_BOARDS];
    Ddp ddp;
    

    flag=getLWdFrmAP();

    wave = get_string();

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
    {
      if ( !using_pins && (VPinMap::MaxSite() > 1) )
      {
	StiTraceForEnvision ("Pin or PinList is required when used in multi-site applications.", 
			     STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	return (EXTM_FAULT);
      }

      pin_name=TranslateDDPChans();
    }

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    points = getLWdFrmAP();
    mode = (DDP_WAVE_MODE)flag;

    nbits = getWdFrmAP();

    code = ddp.AcquireWaveformMapFor ( pin_name, wave, points, nbits, mode );

    if ( code != STISTATUS_OK )
      return (EXTM_FAULT);

    return (EXTM_PASS);
}

int ddp_rram_clear(void)       /*DDP_OP_RRAM_CLEAR*/
{
    STISTATUS code;
    UINT flag;
    char * wave = NULL;
    Ddp ddp;

    flag=getLWdFrmAP();
    wave = get_string();

    STATUS_RETURN ( ddp.AcquireWaveformUnmap (wave) )
}

int ddp_rram_load(void)        /*DDP_OP_RRAM_LOAD*/
{
    STISTATUS code;
    void * data;
    ULONG addr;
    ULONG points;
    ULONG length;
    char * wave = NULL;
    char * pin_map = NULL;
    USHORT * dataArray;
    ULONG offset;
    ULONG vectors;
    int mode;
    unsigned char width;
    unsigned int count;
    UINT flag;
    Ddp ddp;
    DDP_PIN_TYPE chan_flag;

    flag=getLWdFrmAP();

    wave = get_string();

    code = ddp.AcquireWaveformMode ( wave, &mode, &width, &count);

    if ( code != STISTATUS_OK )
      return ( EXTM_FAULT);

    vectors = count*((width-1)/16 + 1);

    length     = getLWdFrmAP();
    data       = getVptrFrmAP();
    
    points    = length / sizeof (USHORT);
    dataArray = (USHORT *) malloc (length);
    memcpy ( dataArray, data, length );

    if ( flag & DDP_FLAG_MAP )
    {
      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      if(chan_flag==DDP_STRING)
        pin_map=get_string();
      else
	pin_map=TranslateDDPChans(false);

      if ( pin_map[0] == '\0' )
	return (EXTM_FAULT);        
    }

    if ( points != vectors )
    {
      StiTraceForEnvision ( "Invalid array size", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
      free ( dataArray );
      return (EXTM_FAULT);
    }

    code = ddp.AcquireLoad ( wave, dataArray, pin_map );

    free ( dataArray );
    
    if ( code == STISTATUS_OK )
      return (EXTM_PASS);
    else
      return (EXTM_FAULT);
}

int ddp_rram_read(void)        /*DDP_OP_RRAM_READ*/
{
  STISTATUS code;
  char * wave = NULL;
  char * pin_map = NULL;
  char pin_list[2048];
  USHORT * dataArray, *dArray;
  ULONG offset, vectors;
  int mode;
  unsigned char width;
  unsigned int count;
  UINT flag;
  Ddp ddp;
  int pin_number, valid_pins, x, p;
  BOOL validated[256];
  DDP_PIN_TYPE chan_flag;
  int nsites, csite, sites, site;
  bool extend_list = false;

  flag=getLWdFrmAP();
  wave = get_string();

  if ( flag & DDP_FLAG_FOR )
  {
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
    {
      strcpy (pin_list,get_string());
      extend_list = true;
    }
    else
    {
      strcpy (pin_list,TranslateDDPChans());
      if ( using_pins )
	extend_list = true;
    }

    if ( pin_list[0] == '\0' )
      return (EXTM_FAULT);        

    if ( ddp.ChanMapValidate(pin_list, &pin_number, &valid_pins, validated) != STISTATUS_OK )
      return (EXTM_FAULT);      

    if(chan_flag==DDP_STRING)
      num_chans = pin_number;
  }

  csite = VPinMap::CurrentSite();
  nsites = VPinMap::SitesEnabled();
 
  code = ddp.AcquireWaveformMode ( wave, &mode, &width, &count);

  if ( code != STISTATUS_OK )
    return ( EXTM_FAULT);

  if ( flag & DDP_FLAG_AT )
  {
    offset = getLWdFrmAP();
    count = getLWdFrmAP();
  }

  vectors = count*((width-1)/16 + 1);

  if ( flag & DDP_FLAG_MAP )
  {
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
      pin_map=get_string();
    else
    {
      if ( flag & DDP_FLAG_FOR )
	pin_map=TranslateDDPChans(true);
      else
      {
	pin_map=TranslateDDPChans(false);
	using_pins = false;
      }
    }

    if ( pin_map[0] == '\0' )
      return (EXTM_FAULT);        
  }


  if ( flag & DDP_FLAG_FOR )
  {
    if ( extend_list )
      dArray = (USHORT *) malloc (sizeof (USHORT) * vectors * valid_pins * nsites);
    else
      dArray = (USHORT *) malloc (sizeof (USHORT) * vectors * valid_pins);

    if ( flag & DDP_FLAG_AT )
      code = ddp.AcquireReadAtFor ( pin_list, wave, dArray, offset, count, pin_map );
    else
      code = ddp.AcquireReadFor ( pin_list, wave, dArray, pin_map );
   
    if ( code == STISTATUS_OK )
    {
      sites = VPinMap::MaxSite();

      if ( extend_list )
	dataArray = (USHORT *) malloc ( sizeof (USHORT) * vectors * pin_number * nsites );
      else
	dataArray = (USHORT *) malloc ( sizeof (USHORT) * vectors * pin_number );

      p = 0;
      for ( x = 0; x < pin_number; x++ )
      {
	if ( validated[x] )
	{
	  if ( extend_list )
	    for ( csite = 0; csite < nsites; csite++ )
	      memcpy ( &(dataArray[vectors*(x+pin_number*csite)]), &(dArray[vectors*(p+valid_pins*csite)]), sizeof (USHORT)*vectors );
	  else
	    memcpy ( &(dataArray[vectors * x]), &(dArray[vectors * p]), sizeof (USHORT) * vectors );
	  p++;
	}
	else
	{
	  if (extend_list)
	    for ( csite = 0; csite < nsites; csite++ )
	      memset ( &(dataArray[vectors * (x+pin_number*csite)]), 0, sizeof (USHORT) * vectors );
	  else
	    memset ( &(dataArray[vectors * x]), 0, sizeof (USHORT) * vectors );
	}
      }

      AddPackedData ( dataArray, pin_number, sizeof (USHORT) * vectors, chan_flag );
      free (dArray);
      return (EXTM_PASS);
    }
    else
    {
      free (dArray);
      return (EXTM_FAULT);
    }
  }
  else
  {
    dataArray = (USHORT *) malloc ( sizeof (USHORT) * vectors * MAX_DPC_BOARDS );
      
    if ( flag & DDP_FLAG_AT )
      code = ddp.AcquireReadAt ( wave, dataArray, offset, count, pin_map );
    else
      code = ddp.AcquireRead ( wave, dataArray, pin_map );

    if ( code == STISTATUS_OK )
    {
      add_data_buffer ( dataArray, sizeof (USHORT) * vectors * MAX_DPC_BOARDS );
      return (EXTM_PASS);
    }
    else
    {
      free ( dataArray );
      return (EXTM_FAULT);
    }
  }
}

int ddp_rram_enable(void)      /*DDP_OP_RRAM_ENABLE*/
{
    DDP_PIN_TYPE chan_flag;
    char * wave = NULL;
    char * pin_map = NULL;
    ULONG offset;
    ULONG vectors;
    UINT flag;
    DDP_SEND_TRIGGER trigger;
    Ddp ddp;

    flag=getLWdFrmAP();

    wave = get_string();

    if ( flag & DDP_FLAG_AT )
    {
      offset = getLWdFrmAP();
      vectors = getLWdFrmAP();
    }

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_map=get_string();
    else
    {
      pin_map=TranslateDDPChans();
    }

    if ( pin_map[0] == '\0' )
      return (EXTM_FAULT);        

    if ( flag & DDP_FLAG_AT )
      STATUS_RETURN ( ddp.AcquireEnableAt ( wave, offset, vectors, pin_map ) )
    else
      STATUS_RETURN ( ddp.AcquireEnable ( wave, pin_map ) )
}

int ddp_rram_readstatus(void)      /*DDP_OP_RRAM_READSTATUS*/
{
    STISTATUS code;
    char * wave = NULL;
    char * pin_map = NULL;
    UINT flag;
    Ddp ddp;

    flag=getLWdFrmAP();

    wave = get_string();

    if ( flag & DDP_FLAG_FOR )
    {
      char * pin_list = NULL;
      DDP_PIN_TYPE chan_flag;
      bool extend_list = false;
      int pin_number, valid_pins, x, p;
      BOOL validated[256];
      int nsites, csite, sites, site;
      BOOL * status;
      USHORT * result;

      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      
      if(chan_flag==DDP_STRING)
      {
	pin_list = get_string();
	extend_list = true;
      }
      else
      {
	pin_list = TranslateDDPChans();
	if ( using_pins )
	  extend_list = true;
      }

      if ( pin_list[0] == '\0' )
	return (EXTM_FAULT);        
      
      if ( ddp.ChanMapValidate(pin_list, &pin_number, &valid_pins, validated) != STISTATUS_OK )
	return (EXTM_FAULT);      

      if(chan_flag==DDP_STRING)
	num_chans = pin_number;
      
      nsites = VPinMap::SitesEnabled();
      sites = VPinMap::MaxSite();

      if ( extend_list )
	status = (BOOL *) malloc (sizeof (BOOL) * valid_pins * nsites);
      else
	status = (BOOL *) malloc (sizeof (BOOL) * valid_pins);
     
      code = ddp.AcquireInProgressFor (wave, pin_list, status);

      if ( code == STISTATUS_OK )
      {
	if ( extend_list )
	  result = (USHORT *) malloc ( sizeof (USHORT) * pin_number * nsites );
	else
	  result = (USHORT *) malloc ( sizeof (USHORT) * pin_number );

	p = 0;
	for ( x = 0; x < pin_number; x++ )
	{
	  if ( validated[x] )
	  {
	    if ( extend_list )
	      for ( csite = 0; csite < nsites; csite++ )
		result[x+pin_number*csite] = status[p+valid_pins*csite];
	    else
	      result[x] = status[p];
	    p++;
	  }
	  else
	  {
	    if (extend_list)
	      for ( csite = 0; csite < nsites; csite++ )
		result[x+pin_number*csite] = FALSE;
	    else
	      result[x] = FALSE;
	  }
	}

	AddPackedData ( result, pin_number, sizeof (USHORT), chan_flag );
	free (status);
	return (EXTM_PASS);
      }
      else
      {
	free (status);
	return (EXTM_FAULT);
      }
    }
    else
    {
      BOOL status;
      USHORT rstatus;

      code = ddp.AcquireInProgress (wave, &status);

      if ( code == STISTATUS_OK )
      {
	rstatus = ( status ) ? TRUE : FALSE;
	add_data_buffer ( &rstatus, sizeof (USHORT), false );
	return (EXTM_PASS);
      }
      else
	return (EXTM_FAULT);
    }
}

int ddp_rram_wait(void)      /*DDP_OP_RRAM_WAIT*/
{
    STISTATUS code;
    char * wave = NULL;
    char * pin_map = NULL;
    USHORT rstatus;
    float timeout;
    UINT flag;
    BOOL status;
    Ddp ddp;

    flag=getLWdFrmAP();

    wave = get_string();

    if ( flag & DDP_FLAG_FOR )
    {
      char * pin_list = NULL;
      DDP_PIN_TYPE chan_flag;
      bool extend_list = false;
      int pin_number, valid_pins, x, p;
      BOOL validated[256];
      int nsites, csite, sites, site;
      BOOL * status;
      USHORT * result;

      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      
      if(chan_flag==DDP_STRING)
      {
	pin_list = get_string();
	extend_list = true;
      }
      else
      {
	pin_list = TranslateDDPChans();
	if ( using_pins )
	  extend_list = true;
      }

      if ( pin_list[0] == '\0' )
	return (EXTM_FAULT);        
      
      timeout = getFltFrmAP();

      if ( ddp.ChanMapValidate(pin_list, &pin_number, &valid_pins, validated) != STISTATUS_OK )
	return (EXTM_FAULT);      

      if(chan_flag==DDP_STRING)
	num_chans = pin_number;
      
      nsites = VPinMap::SitesEnabled();
      sites = VPinMap::MaxSite();

      if ( extend_list )
	status = (BOOL *) malloc (sizeof (BOOL) * valid_pins * nsites);
      else
	status = (BOOL *) malloc (sizeof (BOOL) * valid_pins);
     
      code = ddp.AcquireWaitFor ( wave, pin_list, timeout, status );

      if ( code == STISTATUS_OK )
      {
	if ( extend_list )
	  result = (USHORT *) malloc ( sizeof (USHORT) * pin_number * nsites );
	else
	  result = (USHORT *) malloc ( sizeof (USHORT) * pin_number );

	p = 0;
	for ( x = 0; x < pin_number; x++ )
	{
	  if ( validated[x] )
	  {
	    if ( extend_list )
	      for ( csite = 0; csite < nsites; csite++ )
		result[x+pin_number*csite] = status[p+valid_pins*csite];
	    else
	      result[x] = status[p];
	    p++;
	  }
	  else
	  {
	    if (extend_list)
	      for ( csite = 0; csite < nsites; csite++ )
		result[x+pin_number*csite] = FALSE;
	    else
	      result[x] = FALSE;
	  }
	}

	AddPackedData ( result, pin_number, sizeof (USHORT), chan_flag );
	free (status);
	return (EXTM_PASS);
      }
      else
      {
	free (status);
	return (EXTM_FAULT);
      }
    }
    else
    {
      BOOL status;
      USHORT rstatus;

      timeout = getFltFrmAP();

      code = ddp.AcquireWait ( wave, timeout, &status );

      if ( code == STISTATUS_OK )
      {
	rstatus = ( status ) ? TRUE : FALSE;
	add_data_buffer ( &rstatus, sizeof (USHORT), false );
	return (EXTM_PASS);
      }
      else
	return (EXTM_FAULT);
    }
}


int ddp_hram_setup ( void )
{
    UINT flag;
    DDP_HRAM_STORAGE_MODE mode;
    DDP_HRAM_DATA_MODE  data;
    DDP_HRAM_STORE_TYPE type;
    Ddp ddp;

    flag =                         getLWdFrmAP();
    mode = (DDP_HRAM_STORAGE_MODE) getLWdFrmAP();
    data = (DDP_HRAM_DATA_MODE)    getLWdFrmAP();
    type = (DDP_HRAM_STORE_TYPE)   getLWdFrmAP();

    STATUS_RETURN( ddp.HRAMSetup (mode, data, type) )
}

int ddp_hram_vectortrigger ( void )
{
    static char nullvector[] = "1";
    UINT flag;
    char * vector = NULL;
    int offset = 0;
    Ddp ddp;

    flag=getLWdFrmAP();

    if ( flag & DDP_HRAM_VECTORID )
      vector = get_string();
    else
      vector = nullvector;

    if ( flag & DDP_HRAM_OFFSET )
      offset = getIntFrmAP();

    STATUS_RETURN( ddp.HRAMTriggerVector ( vector, offset ) )
}

int ddp_hram_cycletrigger ( void )
{
    UINT flag;
    int cycle;
    Ddp ddp;

    flag=getLWdFrmAP();
    cycle = getWdFrmAP();

    STATUS_RETURN( ddp.HRAMTriggerCycle (cycle) )
}

int ddp_hram_vectorfail ( void )
{
    UINT flag;
    Ddp ddp;

    flag=getLWdFrmAP();

    if ( flag & DDP_FLAG_WORD )
    {
      USHORT fails = ddp.HRAMNumberFailures();
      add_data_buffer (&fails, sizeof(USHORT), false);
    }
    else
    {
      ULONG fails = ddp.HRAMNumberFailures();
      add_data_buffer (&fails, sizeof(ULONG), false);
    }

    return (EXTM_PASS);
}

int ddp_hram_count ( void )
{
    UINT flag;
    USHORT count;
    Ddp ddp;

    flag=getLWdFrmAP();

    count = ddp.HRAMCounter();

    add_data_buffer (&count, sizeof(USHORT), false);

    return (EXTM_PASS);
}

int ddp_hram_clrfails ( void )
{
    UINT flag;
    Ddp ddp;

    flag=getLWdFrmAP();

    STATUS_RETURN( ddp.ClearFails() )
}

int ddp_hram_clrfailflag ( void )
{
    UINT flag;
    Ddp ddp;
    char * pin_name=NULL;
    DDP_PIN_TYPE chan_flag;

    flag=getLWdFrmAP();

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
      pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);

    STATUS_RETURN( ddp.ClearAFR (pin_name) )
}

int ddp_hram_disable ( void )
{
    UINT flag;
    Ddp ddp;
    char * pin_name=NULL;
    DDP_PIN_TYPE chan_flag;

    flag=getLWdFrmAP();

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
      pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);

    STATUS_RETURN( ddp.MaskChannels ( pin_name ) )
}

int ddp_hram_enable ( void )
{
    UINT flag;
    Ddp ddp;
    char * pin_name=NULL;
    DDP_PIN_TYPE chan_flag;

    flag=getLWdFrmAP();

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
      pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);

    STATUS_RETURN( ddp.UnMaskChannels ( pin_name ) )
}

int ddp_hram_gfail ( void )
{
    UINT flag;
    USHORT gfail;
    Ddp ddp;

    flag=getLWdFrmAP();

    gfail = ddp.ReadAFL();

    add_data_buffer (&gfail, sizeof(USHORT), false);

    return (EXTM_PASS);
}

int ddp_hram_readfail ( void )
{
    STISTATUS code;
    UINT flag, p;
    USHORT * AFRState;
    USHORT * result;
    USHORT x;
    Ddp ddp;
    char * pin_name=NULL;
    DDP_PIN_TYPE chan_flag;
    BOOL valid_pins[256];
    int valnum;
    int pinnum;
    int csite, nsites;
    bool extend_list = false;
    
    flag=getLWdFrmAP();

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
    {
      pin_name=get_string();
      extend_list = true;
    }
    else
    {
      pin_name=TranslateDDPChans();
      if ( using_pins )
	extend_list = true;
    }

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);

    nsites = VPinMap::SitesEnabled();

    ddp.ChanMapValidate (pin_name, &pinnum, &valnum, valid_pins);

    if(chan_flag==DDP_STRING)
      num_chans = pinnum;

    if ( extend_list ) 
      AFRState = (USHORT *) malloc ( sizeof(USHORT) * ((valnum*nsites-1)/16+1) );
    else
      AFRState = (USHORT *) malloc ( sizeof(USHORT) * ((valnum-1)/16+1) );

    code = ddp.ReadAFR ( pin_name, AFRState );

    if ( code != STISTATUS_OK )
    {
      free (AFRState);
      return (EXTM_FAULT);
    }

    if ( extend_list ) {
	// multi-site mode
	if (flag == DDP_FAIL_SUMMARY)
            // return summary only 
	    result = (USHORT *) malloc (sizeof(USHORT) * pinnum * nsites);
	else
	    // return data for all pins
	    result = (USHORT *) malloc (sizeof(USHORT) * pinnum * nsites);
    }
    else {
	// single site or physical pin list
	if (flag == DDP_FAIL_SUMMARY)
            // return summary only 
	    result = (USHORT *) malloc (sizeof(USHORT));
	else
	    // return data for all pins
	    result = (USHORT *) malloc (sizeof(USHORT) * pinnum);
    }

    p = 0;

    if (flag == DDP_FAIL_SUMMARY) {
	if ( extend_list ) {
	    for ( csite = 0; csite < nsites; csite++ )
		result[csite] = FALSE;

	    for (x=0; x < pinnum; x++) {
		if ( valid_pins[x] ) {
		    for ( csite = 0; csite < nsites; csite++ )
			result[csite] = result[csite] || ((AFRState[((nsites*valnum)-(csite*valnum)-p-1)/16] &
				       (1 << (((nsites*valnum)-(csite*valnum)-p-1) % 16))) ? TRUE : FALSE);
		    p++;
		}
	    }
	}
	else
	{
	    result[0] = FALSE;
	    for (x=0; x<pinnum; x++) {
		if ( valid_pins[x] ){
		    result[0] = result[0] || ((AFRState[(valnum-p-1)/16] & 
					       (1 << ((valnum-p-1) % 16)) ) ? TRUE : FALSE);
		    p++;
		}
	    }
	}
    }
    else {
	if ( extend_list )
	{
	    for (x=0; x<pinnum; x++)
	    {
		if ( valid_pins[x] )
		{
		    for ( csite = 0; csite < nsites; csite++ )
			result[x+csite*pinnum] = ( AFRState[((nsites*valnum)-(csite*valnum)-p-1)/16] &
				       (1 << (((nsites*valnum)-(csite*valnum)-p-1) % 16))) ? TRUE : FALSE;
		    p++;
		}
		else
		{
		    for ( csite = 0; csite < nsites; csite++ )
			result[x+csite*pinnum] = FALSE;
		}
	    }
	}
	else
	{
	    for (x=0; x<pinnum; x++)
		if ( valid_pins[x] )
		{
		    result[x] = ( AFRState[(valnum-p-1)/16] & (1 << ((valnum-p-1) % 16)) ) ? TRUE : FALSE;
		    p++;
		}
		else
		    result[x] = FALSE;
    }
    }

    if (flag == DDP_FAIL_SUMMARY) 
	AddPackedData (result, 1, sizeof(USHORT), chan_flag);
    else
	AddPackedData (result, pinnum, sizeof(USHORT), chan_flag);
    free (AFRState);

    return (EXTM_PASS);
}

int ddp_hram_cpuflag ( void )
{
    UINT flag;
    DDP_CPU_FLAG cpu;
    Ddp ddp;

    flag=getLWdFrmAP();
    cpu = (DDP_CPU_FLAG) getLWdFrmAP();

    STATUS_RETURN( ddp.SetCPUFlag ( cpu ) )
}

int ddp_hram_seqclr ( void )
{
    DDP_SEQ_FLAG flag;
    Ddp ddp;

    flag= (DDP_SEQ_FLAG) getLWdFrmAP();

    STATUS_RETURN( ddp.ClearSeqFlag ( flag ) )
}

int ddp_hram_seqread ( void )
{
    DDP_SEQ_FLAG flag;
    USHORT status;
    Ddp ddp;

    flag= (DDP_SEQ_FLAG) getLWdFrmAP();

    if ( flag == DDP_SEQ_FLAG_ALL )
    {
      status = ddp.ReadSeqFlag ( DDP_SEQ_FLAG_S1 );
      add_data_buffer ( &status, sizeof(USHORT), false );
      status = ddp.ReadSeqFlag ( DDP_SEQ_FLAG_S2 );
      add_data_buffer ( &status, sizeof(USHORT), false );
    }
    else
    {
      status = ddp.ReadSeqFlag ( flag );
      add_data_buffer ( &status, sizeof(USHORT), false );
    }

    return (EXTM_PASS);
}

int ddp_hram_matchpattern ( void )
{
    UINT flag;
    char * match = NULL;
    Ddp ddp;

    flag=getLWdFrmAP();
    match = get_string();

    STATUS_RETURN( ddp.SerialDUTMatch( match ) )
}

int ddp_aram_define(void)      /*DDP_OP_ARAM_DEFINE*/
{
    DDP_PIN_TYPE chan_flag;
    STISTATUS code;
    UINT flag;
    char * pin_name=NULL;
    char * wave = NULL;
    ULONG points;
    DDP_WAVE_MODE mode;
    int nbits, x;
    USHORT unitList[MAX_DPC_BOARDS];
    Ddp ddp;
    
    flag=getLWdFrmAP();

    wave = get_string();

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
    {
      pin_name=TranslateDDPChans();
    }

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    points = getLWdFrmAP();

    code = ddp.AsyncReceiveWaveformMapFor ( pin_name, wave, points );
    if ( code != STISTATUS_OK )
      return (EXTM_FAULT);

    return (EXTM_PASS);
}

int ddp_aram_strobe(void)      /*DDP_OP_ARAM_STROBE*/
{
    DDP_PIN_TYPE chan_flag;
    UINT flag;
    char * pin_name=NULL;
    char * wave = NULL;
    DDP_ASYNC_STROBE strobe;
    Ddp ddp;
    
    flag=getLWdFrmAP();

    wave = get_string();

    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
        pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    strobe = (DDP_ASYNC_STROBE) getLWdFrmAP();

    STATUS_RETURN( ddp.AsyncReceiveStrobe ( wave, pin_name, strobe ) )
}

int ddp_aram_clear(void)       /*DDP_OP_ARAM_CLEAR*/
{
    STISTATUS code;
    UINT flag;
    char * wave = NULL;
    Ddp ddp;

    flag=getLWdFrmAP();
    wave = get_string();

    STATUS_RETURN ( ddp.AsyncReceiveWaveformUnmap (wave) )
}

int ddp_aram_load(void)        /*DDP_OP_ARAM_LOAD*/
{
    STISTATUS code;
    void * data;
    ULONG addr;
    ULONG points;
    ULONG length;
    char * wave = NULL;
    char * pin_map = NULL;
    USHORT * dataArray;
    ULONG offset;
    ULONG vectors;
    unsigned int count;
    UINT flag;
    Ddp ddp;
    DDP_PIN_TYPE chan_flag;

    flag=getLWdFrmAP();

    wave = get_string();

    code = ddp.AsyncReceiveWaveformMode ( wave, &count );

    if ( code != STISTATUS_OK )
      return ( EXTM_FAULT);

    vectors = count;

    length     = getLWdFrmAP();
    data       = getVptrFrmAP();
    
    points    = length / sizeof (USHORT);
    dataArray = (USHORT *) malloc (length);
    memcpy ( dataArray, data, length );

    if ( flag & DDP_FLAG_MAP )
    {
      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      if(chan_flag==DDP_STRING)
        pin_map=get_string();
      else
	pin_map=TranslateDDPChans(false);

      if ( pin_map[0] == '\0' )
	return (EXTM_FAULT);        
    }

    if ( points != vectors )
    {
      StiTraceForEnvision ( "Invalid array size", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
      free ( dataArray );
      return (EXTM_FAULT);
    }

    code = ddp.AsyncReceiveLoad ( wave, dataArray, pin_map );

    free ( dataArray );
    
    if ( code == STISTATUS_OK )
      return (EXTM_PASS);
    else
      return (EXTM_FAULT);
}

int ddp_aram_read(void)        /*DDP_OP_ARAM_READ*/
{
  STISTATUS code;
  char * wave = NULL;
  char * pin_map = NULL;
  char pin_list[2048];
  USHORT * dataArray, *dArray;
  ULONG offset, vectors;
  int mode;
  unsigned char width;
  unsigned int count;
  UINT flag;
  Ddp ddp;
  int pin_number, valid_pins, x, p;
  BOOL validated[256];
  DDP_PIN_TYPE chan_flag;
  int nsites, csite, sites, site;
  bool extend_list = false;

  flag=getLWdFrmAP();
  wave = get_string();

  if ( flag & DDP_FLAG_FOR )
  {
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
    {
      strcpy (pin_list,get_string());
      extend_list = true;
    }
    else
    {
      strcpy (pin_list,TranslateDDPChans());
      if ( using_pins )
	extend_list = true;
    }

    if ( pin_list[0] == '\0' )
      return (EXTM_FAULT);        

    if ( ddp.ChanMapValidate(pin_list, &pin_number, &valid_pins, validated) != STISTATUS_OK )
      return (EXTM_FAULT);      

    if(chan_flag==DDP_STRING)
      num_chans = pin_number;
  }

  csite = VPinMap::CurrentSite();
  nsites = VPinMap::SitesEnabled();

  code = ddp.AsyncReceiveWaveformMode ( wave, &count);

  if ( code != STISTATUS_OK )
    return ( EXTM_FAULT);

  if ( flag & DDP_FLAG_AT )
  {
    offset = getLWdFrmAP();
    count = getLWdFrmAP();
  }

  vectors = count;

  if ( flag & DDP_FLAG_MAP )
  {
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
      pin_map=get_string();
    else
    {
      if ( flag & DDP_FLAG_FOR )
	pin_map=TranslateDDPChans(true);
      else
      {
	pin_map=TranslateDDPChans(false);
	using_pins = false;
      }
    }

    if ( pin_map[0] == '\0' )
      return (EXTM_FAULT);        
  }

  if ( flag & DDP_FLAG_FOR )
  {
    if ( extend_list )
      dArray = (USHORT *) malloc (sizeof (USHORT) * vectors * valid_pins * nsites);
    else
      dArray = (USHORT *) malloc (sizeof (USHORT) * vectors * valid_pins);

    if ( flag & DDP_FLAG_AT )
      code = ddp.AsyncReceiveReadAtFor ( pin_list, wave, dArray, offset, vectors, pin_map );
    else
      code = ddp.AsyncReceiveReadFor ( pin_list, wave, dArray, pin_map );
   
    if ( code == STISTATUS_OK )
    {
      sites = VPinMap::MaxSite();

      if ( extend_list )
	dataArray = (USHORT *) malloc ( sizeof (USHORT) * vectors * pin_number * nsites );
      else
	dataArray = (USHORT *) malloc ( sizeof (USHORT) * vectors * pin_number );

      p = 0;
      for ( x = 0; x < pin_number; x++ )
      {
	if ( validated[x] )
	{
	  if ( extend_list )
	    for ( csite = 0; csite < nsites; csite++ )
	      memcpy ( &(dataArray[vectors*(x+pin_number*csite)]), &(dArray[vectors*(p+valid_pins*csite)]), sizeof (USHORT)*vectors );
	  else
	    memcpy ( &(dataArray[vectors * x]), &(dArray[vectors * p]), sizeof (USHORT) * vectors );
	  p++;
	}
	else
	{
	  if ( extend_list )
	    for ( csite = 0; csite < nsites; csite++ )
	      memset ( &(dataArray[vectors * (x+pin_number*csite)]), 0, sizeof (USHORT) * vectors );
	  else
	    memset ( &(dataArray[vectors * x]), 0, sizeof (USHORT) * vectors );
	}
      }

      AddPackedData ( dataArray, pin_number, sizeof (USHORT) * vectors, chan_flag );
      free (dArray);
      return (EXTM_PASS);
    }
    else
    {
      free (dArray);
      return (EXTM_FAULT);
    }
  }
  else
  {
    dataArray = (USHORT *) malloc ( sizeof (USHORT) * vectors * MAX_DPC_BOARDS );
      
    if ( flag & DDP_FLAG_AT )
      code = ddp.AsyncReceiveReadAt ( wave, dataArray, offset, vectors, pin_map );
    else
      code = ddp.AsyncReceiveRead ( wave, dataArray, pin_map );

    if ( code == STISTATUS_OK )
    {
      add_data_buffer ( dataArray, sizeof (USHORT) * vectors * MAX_DPC_BOARDS );
      return (EXTM_PASS);
    }
    else
    {
      free ( dataArray );
      return (EXTM_FAULT);
    }
  }
}

int ddp_aram_enable(void)      /*DDP_OP_ARAM_ENABLE*/
{
    char * wave = NULL;
    char * pin_map = NULL;
    ULONG offset;
    ULONG vectors;
    UINT flag;
    DDP_ASYNC_TRIGGER trigger;
    Ddp ddp;
	DDP_PIN_TYPE chan_flag;

    flag=getLWdFrmAP();

    wave = get_string();

    trigger = (DDP_ASYNC_TRIGGER) getLWdFrmAP();

    if ( trigger == DDP_ASYNC_TRIG_DUT )
	{
		chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
		if (chan_flag==DDP_STRING)
      pin_map = get_string();
		else
			pin_map=TranslateDDPChans(false);

	    if ( pin_map[0] == '\0' )
		  return (EXTM_FAULT);        

	}
    STATUS_RETURN ( ddp.AsyncReceiveEnable ( wave, pin_map, trigger ) )
}

int ddp_aram_status(void)      /*DDP_OP_ARAM_STATUS*/
{
    STISTATUS code;
    char * wave = NULL;
    char * pin_map = NULL;
    UINT flag;
    Ddp ddp;

    flag=getLWdFrmAP();

    wave = get_string();

    if ( flag & DDP_FLAG_FOR )
    {
      char * pin_list = NULL;
      DDP_PIN_TYPE chan_flag;
      bool extend_list = false;
      int pin_number, valid_pins, x, p;
      BOOL validated[256];
      int nsites, csite, sites, site;
      BOOL * status;
      USHORT * result;

      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      
      if(chan_flag==DDP_STRING)
      {
	pin_list = get_string();
	extend_list = true;
      }
      else
      {
	pin_list = TranslateDDPChans();
	if ( using_pins )
	  extend_list = true;
      }

      if ( pin_list[0] == '\0' )
	return (EXTM_FAULT);        
      
      if ( ddp.ChanMapValidate(pin_list, &pin_number, &valid_pins, validated) != STISTATUS_OK )
	return (EXTM_FAULT);      

      if(chan_flag==DDP_STRING)
	num_chans = pin_number;
      
      nsites = VPinMap::SitesEnabled();
      sites = VPinMap::MaxSite();

      if ( extend_list )
	status = (BOOL *) malloc (sizeof (BOOL) * valid_pins * nsites);
      else
	status = (BOOL *) malloc (sizeof (BOOL) * valid_pins);
     
      code = ddp.AsyncReceiveInProgressFor (wave, pin_list, status);

      if ( code == STISTATUS_OK )
      {
	if ( extend_list )
	  result = (USHORT *) malloc ( sizeof (USHORT) * pin_number * nsites );
	else
	  result = (USHORT *) malloc ( sizeof (USHORT) * pin_number );

	p = 0;
	for ( x = 0; x < pin_number; x++ )
	{
	  if ( validated[x] )
	  {
	    if ( extend_list )
	      for ( csite = 0; csite < nsites; csite++ )
		result[x+pin_number*csite] = status[p+valid_pins*csite];
	    else
	      result[x] = status[p];
	    p++;
	  }
	  else
	  {
	    if (extend_list)
	      for ( csite = 0; csite < nsites; csite++ )
		result[x+pin_number*csite] = FALSE;
	    else
	      result[x] = FALSE;
	  }
	}

	AddPackedData ( result, pin_number, sizeof (USHORT), chan_flag );
	free (status);
	return (EXTM_PASS);
      }
      else
      {
	free (status);
	return (EXTM_FAULT);
      }
    }
    else
    {
      BOOL status;
      USHORT rstatus;

      code = ddp.AsyncReceiveInProgress (wave, &status);

      if ( code == STISTATUS_OK )
      {
	rstatus = ( status ) ? TRUE : FALSE;
	add_data_buffer ( &rstatus, sizeof (USHORT), false );
	return (EXTM_PASS);
      }
      else
	return (EXTM_FAULT);
    }
}

int ddp_aram_count(void)      /*DDP_OP_ARAM_COUNT*/
{
    STISTATUS code;
    char * wave = NULL;
    char * pin_map = NULL;
    ULONG * result;
    int * dresult;
    UINT flag;
    int pin_number, valid_pins;
    int sites, site, csite, nsites;
    BOOL validated[256];
    DDP_PIN_TYPE chan_flag;
    Ddp ddp;
    bool extend_list = false;

    flag=getLWdFrmAP();
    wave = get_string();

    if ( flag & DDP_FLAG_FOR )
    {
      int x, p = 0;

      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      if(chan_flag==DDP_STRING)
      {
        pin_map=get_string();
	extend_list = true;
      }
      else
      {
	pin_map=TranslateDDPChans();
	if ( using_pins )
	  extend_list = true;
      }

      if ( pin_map[0] == '\0' )
	return (EXTM_FAULT);        

      if ( ddp.ChanMapValidate(pin_map, &pin_number, &valid_pins, validated) != STISTATUS_OK )
	return (EXTM_FAULT);

      if(chan_flag==DDP_STRING)
	num_chans = pin_number;

      if ( extend_list )
      {
	nsites = VPinMap::SitesEnabled();
	sites = VPinMap::MaxSite();
	dresult = (int *) malloc (sizeof(int) * valid_pins * nsites);
	result = (ULONG *) malloc (sizeof(ULONG) * pin_number * nsites);
      }
      else
      {
	dresult = (int *) malloc (sizeof(int) * valid_pins);
	result = (ULONG *) malloc (sizeof(ULONG) * pin_number);
      }	

      code = ddp.AsyncReceiveCountFor ( pin_map, wave, dresult );

      if ( extend_list )
      {
	for (x=0; x<pin_number; x++)
	{
	  if ( validated[x] )
	  {
	    for ( csite = 0; csite < nsites; csite++ )
	      result[x+csite*pin_number] = dresult[p+csite*valid_pins];
	    p++;
	  }
	  else
	  {
	    for ( csite = 0; csite < nsites; csite++ )
	      result[x+csite*pin_number] = 0;
	  }
	}
      }
      else
      {
	for (x=0; x<pin_number; x++)
	  if ( validated[x] )
	  {
	    result[x] = dresult[p];
	    p++;
	  }
	  else
	    result[x] = FALSE;
      }

      AddPackedData( result, pin_number, sizeof (ULONG), chan_flag );
      free (dresult);
    }
    else
    {
      dresult = (int *) malloc (sizeof(int) * MAX_DPC_BOARDS);
      result = (ULONG *) malloc (sizeof(ULONG));

      code = ddp.AsyncReceiveCount ( wave, dresult );

      if ( code != STISTATUS_OK )
	return (EXTM_FAULT);

      result[0] = dresult[0];

      add_data_buffer ( result, sizeof (ULONG) );
      free (dresult);
    }

    return (EXTM_PASS);
}

int ddp_aram_wait(void)      /*DDP_OP_ARAM_WAIT*/
{
    STISTATUS code;
    char * wave = NULL;
    char * pin_map = NULL;
    USHORT rstatus;
    float timeout;
    UINT flag;
    BOOL status;
    Ddp ddp;

    flag=getLWdFrmAP();

    wave = get_string();

    if ( flag & DDP_FLAG_FOR )
    {
      char * pin_list = NULL;
      DDP_PIN_TYPE chan_flag;
      bool extend_list = false;
      int pin_number, valid_pins, x, p;
      BOOL validated[256];
      int nsites, csite, sites, site;
      BOOL * status;
      USHORT * result;

      chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
      
      if(chan_flag==DDP_STRING)
      {
	pin_list = get_string();
	extend_list = true;
      }
      else
      {
	pin_list = TranslateDDPChans();
	if ( using_pins )
	  extend_list = true;
      }

      if ( pin_list[0] == '\0' )
	return (EXTM_FAULT);        
      
      timeout = getFltFrmAP();

      if ( ddp.ChanMapValidate(pin_list, &pin_number, &valid_pins, validated) != STISTATUS_OK )
	return (EXTM_FAULT);      

      if(chan_flag==DDP_STRING)
	num_chans = pin_number;
      
      nsites = VPinMap::SitesEnabled();
      sites = VPinMap::MaxSite();

      if ( extend_list )
	status = (BOOL *) malloc (sizeof (BOOL) * valid_pins * nsites);
      else
	status = (BOOL *) malloc (sizeof (BOOL) * valid_pins);
     
      code = ddp.AsyncReceiveWaitFor ( wave, pin_list, timeout, status );

      if ( code == STISTATUS_OK )
      {
	if ( extend_list )
	  result = (USHORT *) malloc ( sizeof (USHORT) * pin_number * nsites );
	else
	  result = (USHORT *) malloc ( sizeof (USHORT) * pin_number );

	p = 0;
	for ( x = 0; x < pin_number; x++ )
	{
	  if ( validated[x] )
	  {
	    if ( extend_list )
	      for ( csite = 0; csite <= nsites; csite++ )
		result[x+pin_number*csite] = status[p+valid_pins*csite];
	    else
	      result[x] = status[p];
	    p++;
	  }
	  else
	  {
	    if (extend_list)
	      for ( csite = 0; csite < nsites; csite++ )
		result[x+pin_number*csite] = FALSE;
	    else
	      result[x] = FALSE;
	  }
	}

	AddPackedData ( result, pin_number, sizeof (USHORT), chan_flag );
	free (status);
	return (EXTM_PASS);
      }
      else
      {
	free (status);
	return (EXTM_FAULT);
      }
    }
    else
    {
      BOOL status;
      USHORT rstatus;

      timeout = getFltFrmAP();

      code = ddp.AsyncReceiveWait ( wave, timeout, &status );

      if ( code == STISTATUS_OK )
      {
	rstatus = ( status ) ? TRUE : FALSE;
	add_data_buffer ( &rstatus, sizeof (USHORT), false );
	return (EXTM_PASS);
      }
      else
	return (EXTM_FAULT);
    }
}


//-------------------------------------------------------------------
DDP_TMU_ARM_SRC armSrc;

//-------------------------------------------------------------------

// THE FOLLOWING CODE is used and maintained for backward compatibility only 
static enum
{
  DTMU_ARM_PATTERN,
  DTMU_ARM_SOFTWARE,
  DTMU_ARM_CHANNEL,
  DTMU_NOT_ARMED
} dtmu_arm_status = DTMU_NOT_ARMED;

#define GET_ARM_SRC(arm) {                                                                                            \
                            if ( dtmu_arm_status == DTMU_NOT_ARMED )                                                  \
			    {                                                                                         \
			      (arm) = DDP_TMU_PROG_ARM;                                                               \
			    } else                                                                                    \
        		      (arm) = (dtmu_arm_status == DTMU_ARM_PATTERN) ? DDP_TMU_PATTERN_ARM :                   \
			            (dtmu_arm_status == DTMU_ARM_SOFTWARE) ? DDP_TMU_PROG_ARM : DDP_TMU_CHANNEL_ARM;  \
                         }


// END OF old code


int dtmu_connect(void)               /* DTMU_OP_CONNECT           */
{
  UINT flag;
  DDP_PIN_TYPE chan_flag;
  STISTATUS code;
  char * pin_name=NULL;
  DDP_TMU_SLOPE slope;
  DDP_TMU_COMP  comp;
  Ddp ddp;
    
  flag=getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        
  
  comp  = (DDP_TMU_COMP) getLWdFrmAP();
  slope = (DDP_TMU_SLOPE)getLWdFrmAP();
  
  code = ddp.TMUArmChannel(pin_name, slope, comp, FALSE);

  dtmu_arm_status = DTMU_NOT_ARMED; // indicates that new syntax is used

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);
  
  return (EXTM_PASS);
}

int dtmu_measrise(void)              /* DTMU_OP_MEASURERISE       */
{
  UINT flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  double maxTime;
  Ddp ddp;
    
  flag=getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  maxTime = getDblFrmAP();
  armSrc = (DDP_TMU_ARM_SRC)getLWdFrmAP();
  if (flag & DTMU_ARM_DEFAULT) 
    GET_ARM_SRC(armSrc)
  
  STATUS_RETURN( ddp.TMURising(armSrc, pin_name, maxTime) )
}

int dtmu_measfall(void)              /* DTMU_OP_MEASUREFALL       */
{
  UINT flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  double maxTime;
  Ddp ddp;
    
  flag=getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  maxTime = getDblFrmAP();
  armSrc = (DDP_TMU_ARM_SRC)getLWdFrmAP();
  if (flag & DTMU_ARM_DEFAULT) 
    GET_ARM_SRC(armSrc)

  STATUS_RETURN( ddp.TMUFalling(armSrc, pin_name, maxTime) )
}

int dtmu_setfreq(void)               /* DTMU_OP_SETFREQ           */
{
  UINT flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  DDP_TMU_SLOPE slope = DDP_TMU_RISING;
  DDP_TMU_COMP  comp = DDP_TMU_COMP_HIGH;
  double maxTime;
  double maxFreq;
  BOOL busConnect = FALSE;
  Ddp ddp;
    
  flag=getLWdFrmAP();

  if (flag & DTMU_SET_TMUBUS) {
    pin_name = default_pin;
    busConnect = TRUE;
  }
  else {
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
      pin_name=get_string();
    else
      pin_name=TranslateDDPChans();
  
    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    comp  = (DDP_TMU_COMP) getLWdFrmAP();
    slope = (DDP_TMU_SLOPE)getLWdFrmAP();
    busConnect = FALSE;
  }


  maxFreq = getDblFrmAP();
  maxTime = getDblFrmAP();
  armSrc = (DDP_TMU_ARM_SRC)getLWdFrmAP();
  if (flag & DTMU_ARM_DEFAULT) 
    GET_ARM_SRC(armSrc)

  STATUS_RETURN( ddp.TMUFrequency(armSrc, pin_name, slope, maxTime, comp, maxFreq, TRUE, busConnect) )
}

int dtmu_setpulse(void)              /* DTMU_OP_SETPULSE          */
{
  UINT flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  DDP_TMU_SLOPE slope1, slope2;
  DDP_TMU_COMP  comp = DDP_TMU_COMP_HIGH;
  double maxTime;
  double holdoff;
  Ddp ddp;
    
  flag=getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  comp  = (DDP_TMU_COMP) getLWdFrmAP();

  if ( flag & DTMU_MEAS_POS )
  {
    slope1 = DDP_TMU_RISING;
    slope2 = DDP_TMU_FALLING;
  }
  else
  {
    slope1 = DDP_TMU_FALLING;
    slope2 = DDP_TMU_RISING;
  }    

  maxTime = getDblFrmAP();
  holdoff = getDblFrmAP();
  armSrc = (DDP_TMU_ARM_SRC)getLWdFrmAP();
  if (flag & DTMU_ARM_DEFAULT) 
    GET_ARM_SRC(armSrc)

  STATUS_RETURN( ddp.TMUPulse(armSrc, pin_name, slope1, slope2, comp, comp, holdoff, maxTime, TRUE))
}

int dtmu_setdelay(void)              /* DTMU_OP_SETDELAY          */
{
  UINT flag;
  DDP_PIN_TYPE chan_flag1, chan_flag2;
  char * pin_name1=NULL;
  char * pin_name2=NULL;
  DDP_TMU_SLOPE slope1=DDP_TMU_RISING, slope2=DDP_TMU_FALLING;
  DDP_TMU_COMP  comp1=DDP_TMU_COMP_HIGH, comp2=DDP_TMU_COMP_LOW;
  BOOL busConnectStart = FALSE, busConnectStop = FALSE;
  double maxTime;
  double holdoff;

  static char StringChanMap[2048];
  char buffer[512];
  int x;

  Ddp ddp;
    
  StringChanMap[0] = '\0';

  flag=getLWdFrmAP();

  if (flag & DTMU_SET_TMUBUS) {
    busConnectStart = TRUE;
    pin_name1=default_pin;
  }
  else {
    busConnectStart = FALSE;
    chan_flag1=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag1==DDP_STRING)
      pin_name1=get_string();
    else
      pin_name1=TranslateDDPChans();
  
    if ( pin_name1[0] == '\0' )
      return (EXTM_FAULT);        

    comp1  = (DDP_TMU_COMP) getLWdFrmAP();
    slope1 = (DDP_TMU_SLOPE)getLWdFrmAP();
  }

  if (flag & DTMU_SET_TMUBUS2) {
    busConnectStop = TRUE;
    pin_name2=default_pin;
  }
  else {
    busConnectStop = FALSE;
    chan_flag2=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag2==DDP_STRING)
      pin_name2=get_string();
    else {
/* removed by GAA
      if ( num_chans2 == 0 ) {
	StiTraceForEnvision ( "Channel Map contains no channels.", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	return (EXTM_FAULT);
      }
      else {
	if(chan_list2[0]==0 || chan_list2[0]>DDP_MAX_CHANS)
	  return (EXTM_FAULT);
	
	sprintf ( StringChanMap, "%d", chan_list2[0] );
      }

      for (x = 1; x < num_chans2; x++) {
	if (chan_list2[x]==0 || chan_list2[x]>DDP_MAX_CHANS) {
	  sprintf (buffer, "Channel %d is not legal DDP channel.", chan_list2[x] );
	  StiTraceForEnvision ( buffer, STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	  return (EXTM_FAULT);
	}

	sprintf ( StringChanMap, "%s, %d", StringChanMap, chan_list2[x] );
      }
end remover by GAA*/	
//      pin_name2 = StringChanMap;
      pin_name2=TranslateDDPChans(true);
    }  

  if ( pin_name2[0] == '\0' )
    return (EXTM_FAULT);        

  comp2  = (DDP_TMU_COMP) getLWdFrmAP();
  slope2 = (DDP_TMU_SLOPE)getLWdFrmAP();
  }

  maxTime = getDblFrmAP();
  holdoff = getDblFrmAP();
  armSrc = (DDP_TMU_ARM_SRC)getLWdFrmAP();
  if (flag & DTMU_ARM_DEFAULT) 
    GET_ARM_SRC(armSrc)

  STATUS_RETURN( ddp.TMUDelay(armSrc, pin_name1, slope1, pin_name2, slope2, comp1, comp2, holdoff, maxTime, TRUE, busConnectStart, busConnectStop) )
}

int dtmu_start(void)                 /* DTMU_OP_START             */
{
  UINT flag;
  Ddp ddp;
    
  flag=getLWdFrmAP();

  STATUS_RETURN( ddp.TMUArm () )
}

int dtmu_readmeasure(void)           /* DTMU_OP_READMEASURE       */
{
  STISTATUS code;
  float timeout;
  double result;
  float retval;
  UINT flag;
  USHORT ecode = 0;
  USHORT estatus = 0;
  Ddp ddp;
    
  flag=getLWdFrmAP();
  timeout = getFltFrmAP();

  code = ddp.TMUMeasure (&result, timeout);

  if ( code != STISTATUS_OK )
  {
    ddp.TMULastError (&ecode);
    result = 0.0;
    estatus = 1;
  }

  retval = result;
  add_data_buffer ( &retval, sizeof (float), false );

  if ( flag & DTMU_MEAS_ERROR )
    add_data_buffer (&estatus, sizeof (USHORT), false );

  if ( flag & DTMU_MEAS_ERROR_CODE )
    add_data_buffer (&ecode, sizeof (USHORT), false );

  return (EXTM_PASS);
}

int dtmu_readmeasurechan(void)           /* DTMU_OP_READMEASURECHAN       */
{
  STISTATUS code;
  float timeout;
  char * pin_name=NULL;
  UINT flag;
  double *result = NULL;  
  USHORT *ecode = NULL;
  STISTATUS estatus;
  float * results;
  USHORT *ecodes;
  USHORT status = 0;
  Ddp ddp;
  int x, p, valnum, pinnum, csite, nsites;
  BOOL valid_pins[256];
  bool extend_list = false;
  DDP_PIN_TYPE chan_flag;
  
    
  flag=getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING) {
    pin_name=get_string();
    extend_list = true;
  } else {
    pin_name=TranslateDDPChans();
    if ( using_pins )
      extend_list = true;
  }
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  nsites = VPinMap::SitesEnabled();
  
  ddp.ChanMapValidate (pin_name, &pinnum, &valnum, valid_pins);
    
  if(chan_flag==DDP_STRING)
    num_chans = pinnum;

  if ( extend_list ) {
    result =  (double *) malloc ( sizeof(double) * valnum * nsites );
    ecode =   (USHORT *) malloc ( sizeof(USHORT) * valnum * nsites );
	memset(result, 0, sizeof(double) * valnum * nsites);
	memset(ecode, 0, sizeof(USHORT) * valnum * nsites);
  } else {
    result =  (double *) malloc ( sizeof(double) * valnum );
    ecode =   (USHORT *) malloc ( sizeof(USHORT) * valnum );
    memset(result, 0, sizeof(double) * valnum );
    memset(ecode, 0, sizeof(USHORT) * valnum );
  }

  timeout = getFltFrmAP();
         
  estatus = ddp.TMUMeasureChannel (pin_name, result, timeout);

  if ( estatus != STISTATUS_OK ) {
    ddp.TMULastChannelError (pin_name, ecode);
    status = 1;
  }
  
  if ( extend_list ) {
    results = (float * ) malloc ( sizeof (float) * pinnum * nsites );
    ecodes =  (USHORT *) malloc ( sizeof(USHORT) * pinnum * nsites );
  } else {
    results = (float * ) malloc ( sizeof (float) * pinnum );
    ecodes =  (USHORT *) malloc ( sizeof(USHORT) * pinnum );
  }

  p = 0;
  if ( extend_list ) {
    for ( x = 0; x < pinnum; x++ ) {
      if (valid_pins[x]) {
	for ( csite = 0; csite < nsites; csite++ ) {
	  results[x+csite*pinnum] = result[p+csite*valnum];
	  ecodes [x+csite*pinnum] = ecode [p+csite*valnum];
	}
	p++;
      } else {
	for ( csite = 0; csite < nsites; csite++ ) {
	  results[x+csite*pinnum] = INVALID_FLOAT;
	  ecodes [x+csite*pinnum] = 0;//INVALID_FLOAT;
	}
      }
    }
  } else {
    for ( x = 0; x < pinnum; x++ ) {
      if (valid_pins[x]) {
	results[x] = result[p];
	ecodes [x] = ecode [p];	
	p++;
      } else {
	results[x] = INVALID_FLOAT;
	ecodes [x] = 0;//INVALID_FLOAT;
      }
    }
  }

  free ( result );
  free ( ecode );
  
  AddPackedData ( results, pinnum, sizeof ( float ), chan_flag );

  if ( flag & DTMU_MEAS_ERROR )
    add_data_buffer (&status, sizeof (USHORT), false );

  if ( flag & DTMU_MEAS_ERROR_CODE )
    AddPackedData ( ecodes, pinnum, sizeof ( USHORT ), chan_flag );
  else
	  free (ecodes);

  return (EXTM_PASS);
}

int ddp_syncbusdivider ( void )
{
  UINT flag;
  int divider;
  Ddp ddp;

  flag    = getLWdFrmAP();
  divider = getIntFrmAP();

  if ( flag & DDP_CLOCK_A0 )
    STATUS_RETURN( ddp.A0Clock(divider) )
  else
    STATUS_RETURN( ddp.A1Clock(divider) )
}

int ddp_jir ( void )
{
  UINT flag;
  char * label = NULL;
  Ddp ddp;

  flag    = getLWdFrmAP();
  label   = get_string();

  STATUS_RETURN( ddp.SetJumpIndirectReg(label) )
}

int ddp_verify ( void )
{
  UINT flag;
  char * pin_name = NULL;
  int pin_number, valid_pins;
  BOOL validated[256];
  DDP_PIN_TYPE chan_flag;
  Ddp ddp;
  int nsites;

  flag=getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  if ( ddp.ChanMapValidate(pin_name, &pin_number, &valid_pins, validated) != STISTATUS_OK )
    return (EXTM_FAULT);

  nsites = VPinMap::SitesEnabled();

  if ( pin_number/nsites != valid_pins )
  {
    StiTraceForEnvision ( "Invalid (non-mapped) pins detected.", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
    return (EXTM_FAULT);
  }
  else
    return (EXTM_PASS);
}

int ddp_clock_connect ( void )        /* DDP_OP_CLKCONNECT         */
{
  UINT flag;
  char * pin_name = NULL;
  DDP_PIN_TYPE chan_flag;
  SYNCBUS_LINE sync;
  Ddp ddp;
  BOOL clockInvert;

  flag=getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  sync = (SYNCBUS_LINE) getLWdFrmAP();

  clockInvert = flag & DDP_CLOCK_SYNC_INVERT;

  STATUS_RETURN( ddp.SyncBusMasterEnable(sync, DDP_CHANNEL_CLOCK, NULL, pin_name, FALSE, clockInvert) )
}

int ddp_trigger_connect ( void )      /* DDP_OP_TRIGCONNECT        */
{
  UINT flag;
  char * pin_name = NULL;
  DDP_PIN_TYPE chan_flag;
  SYNCBUS_LINE sync;
  Ddp ddp;
  BOOL trigInvert;

  flag=getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  sync = (SYNCBUS_LINE) getLWdFrmAP();

  trigInvert = flag & DDP_CLOCK_SYNC_INVERT;

  if ( flag & DDP_CLOCK_SYNC_WITH_T0)
    STATUS_RETURN( ddp.SyncBusMasterEnable(sync, DDP_CHANNEL, pin_name, NULL, trigInvert) )
  else    
    STATUS_RETURN( ddp.SyncBusMasterEnable(sync, DDP_CHANNEL_TRIGG, pin_name, NULL, trigInvert) )
}

int ddp_syncbus_connect ( void )      /* DDP_OP_SYNCCONNECT        */
{
  UINT flag;
  SYNCBUS_LINE sync;
  DDP_SYNCBUS_MASTER_MODE mode;
  Ddp ddp;

  flag=getLWdFrmAP();

  mode = (DDP_SYNCBUS_MASTER_MODE) getLWdFrmAP();
  sync = (SYNCBUS_LINE) getLWdFrmAP();

  STATUS_RETURN( ddp.SyncBusMasterEnable(sync, mode, NULL, NULL) )
}

int ddp_syncbus_disconnect ( void )    /* DDP_OP_SYNCDISCONNECT     */
{
  UINT flag;
  SYNCBUS_LINE sync;
  Ddp ddp;

  flag=getLWdFrmAP();
  sync = (SYNCBUS_LINE) getLWdFrmAP();

  STATUS_RETURN( ddp.SyncBusMasterDisable(sync) )
}

int ddp_a0_condition ( void )        /* DDP_OP_A0COND            */
{
  UINT flag;
  SYNCBUS_LINE sync;
  Ddp ddp;

  flag=getLWdFrmAP();
  sync = (SYNCBUS_LINE) getLWdFrmAP();

  STATUS_RETURN( ddp.SetA0Flag ( sync ) )
}

int ddp_a1_condition ( void )        /* DDP_OP_A1COND            */
{
  UINT flag;
  SYNCBUS_LINE sync;
  Ddp ddp;

  flag=getLWdFrmAP();
  sync = (SYNCBUS_LINE) getLWdFrmAP();

  STATUS_RETURN( ddp.SetA1Flag ( sync ) )
}

int ddp_a0_condition_clear ( void )  /* DDP_OP_CA0COND            */
{
  UINT flag;
  Ddp ddp;

  flag=getLWdFrmAP();

  STATUS_RETURN( ddp.SetA0Flag ( SYNCBUS_LINE_DISABLED ) )
}

int ddp_a1_condition_clear ( void )  /* DDP_OP_CA1COND            */
{
  UINT flag;
  Ddp ddp;

  flag=getLWdFrmAP();

  STATUS_RETURN( ddp.SetA1Flag ( SYNCBUS_LINE_DISABLED ) )
}

int ddp_cycle_count ( void )         /* DDP_OP_CYCLECOUNT         */
{
  STISTATUS code;
  UINT flag;
  ULONG count;
  Ddp ddp;

  flag = getLWdFrmAP();

  code = ddp.CycleCount (&count);

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);

  add_data_buffer ( &count, sizeof (ULONG), false );

  return (EXTM_PASS);
}

int ddp_mod_opcode ( void )          /* DDP_OP_MODOPCODE          */
{
  UINT flag;
  ULONG offset;
  char * vector = NULL;
  char * OpCode = NULL;
  Ddp ddp;

  flag = getLWdFrmAP();

  OpCode = get_string();
  vector = get_string();

  if ( flag & DDP_FLAG_AT )
  {
    offset = getLWdFrmAP();
    STATUS_RETURN( ddp.ModOpCodeAt (vector, OpCode, offset) )
  }
  else
  {
    STATUS_RETURN( ddp.ModOpCode (vector, OpCode ) )
  }
}

int ddp_mod_tset ( void )            /* DDP_OP_MODTSET            */
{
  UINT flag;
  ULONG offset;
  char * vector = NULL;
  char * tset = NULL;
  Ddp ddp;

  flag = getLWdFrmAP();

  tset   = get_string();
  vector = get_string();

  if ( flag & DDP_FLAG_AT )
  {
    offset = getLWdFrmAP();
    STATUS_RETURN( ddp.ModTsetAt (vector, tset, offset) )
  }
  else
  {
    STATUS_RETURN( ddp.ModTset (vector, tset ) )
  }
}

int ddp_mod_chandata ( void )        /* DDP_OP_MODCHANDATA        */
{
  UINT flag;
  ULONG offset;
  char * vector = NULL;
  char * data = NULL;
  char * pin_name = NULL;
  DDP_PIN_TYPE chan_flag;
  Ddp ddp;

  flag=getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  data   = get_string();
  vector = get_string();

  if ( flag & DDP_FLAG_AT )
  {
    offset = getLWdFrmAP();
    STATUS_RETURN( ddp.ModChannelDataAt (vector, pin_name, data, offset) )
  }
  else
  {
    STATUS_RETURN( ddp.ModChannelData (vector, pin_name, data ) )
  }
}

int ddp_qualify ( void )             /* DDP_OP_QUALIFY            */
{
  UINT flag;
  ULONG offset;
  ULONG size;
  char * vector = NULL;
  Ddp ddp;

  flag = getLWdFrmAP();

  vector = get_string();

  if ( flag & DDP_FLAG_AT )
    offset = getLWdFrmAP();
  else
    offset = 0;

  if ( flag & DDP_FLAG_MAP )
  {
    size = getLWdFrmAP();
    STATUS_RETURN( ddp.QualifyWindow ( vector, offset, size ) )
  }
  else
  {
    if ( flag & DDP_FLAG_AT )
    {
      STATUS_RETURN( ddp.QualifyAt ( vector, offset ) )
    }
    else
    {
      STATUS_RETURN( ddp.Qualify ( vector ) )
    }
  }
}


int ddp_disqualify ( void )          /* DDP_OP_DISQUALIFY         */
{
  UINT flag;
  ULONG offset;
  ULONG size;
  char * vector = NULL;
  Ddp ddp;

  flag = getLWdFrmAP();

  vector = get_string();

  if ( flag & DDP_FLAG_AT )
    offset = getLWdFrmAP();
  else
    offset = 0;

  if ( flag & DDP_FLAG_MAP )
  {
    size = getLWdFrmAP();
    STATUS_RETURN( ddp.DisqualifyWindow ( vector, offset, size ) )
  }
  else
  {
    if ( flag & DDP_FLAG_AT )
    {
      STATUS_RETURN( ddp.DisqualifyAt ( vector, offset ) )
    }
    else
    {
      STATUS_RETURN( ddp.Disqualify ( vector ) )
    }
  }
}


int ddp_set_break ( void )           /* DDP_OP_SETBREAK           */
{
  UINT flag;
  ULONG offset;
  char * vector = NULL;
  Ddp ddp;

  flag = getLWdFrmAP();

  vector = get_string();

  if ( flag & DDP_FLAG_AT )
  {
    offset = getLWdFrmAP();
    STATUS_RETURN( ddp.SetBreakAt (vector, DDP_BREAK, offset) )
  }
  else
  {
    STATUS_RETURN( ddp.SetBreak (vector, DDP_BREAK ) )
  }
}

int ddp_clear_break ( void )         /* DDP_OP_CLRBREAK           */
{
  UINT flag;
  ULONG offset;
  char * vector = NULL;
  Ddp ddp;

  flag = getLWdFrmAP();

  vector = get_string();

  if ( flag & DDP_FLAG_AT )
  {
    offset = getLWdFrmAP();
    STATUS_RETURN( ddp.SetBreakAt (vector, DDP_NO_BREAK, offset) )
  }
  else
  {
    STATUS_RETURN( ddp.SetBreak (vector, DDP_NO_BREAK ) )
  }
}

int ddp_break_enable ( void )        /* DDP_OP_BREAKEN            */
{
  UINT flag;
  Ddp ddp;

  flag = getLWdFrmAP();

  STATUS_RETURN( ddp.BreakEnable () )
}

int ddp_break_disable ( void )       /* DDP_OP_BREAKDIS           */
{
  UINT flag;
  Ddp ddp;

  flag = getLWdFrmAP();

  STATUS_RETURN( ddp.BreakDisable () )
}

int ddp_execute_step ( void )        /* DDP_OP_EXECSTEP           */
{
  UINT flag;
  Ddp ddp;

  flag = getLWdFrmAP();

  STATUS_RETURN( ddp.SingleStep () )
}

int ddp_execute_continue ( void )    /* DDP_OP_EXECCONT           */
{
  UINT flag;
  Ddp ddp;

  flag = getLWdFrmAP();

  STATUS_RETURN( ddp.PatternContinue () )
}

int ddp_hram_readback ( void )       /* DDP_OP_HRAMREADBACK       */
{
  ULONG flag, x, p;
  USHORT loc;
  int vector;
  int * pvector = &vector;
  int count;
  int * pcount = &count;
  ULONG vect, cnt;
  BOOL data[256];
  BOOL * pdata = data;
  USHORT * USData;

  char * pin_name = NULL;
  int pinnum, valnum;
  BOOL pin_verify[256];
  
  STISTATUS code;
  Ddp ddp;
  DDP_PIN_TYPE chan_flag;

  flag = getLWdFrmAP();

  loc = getWdFrmAP();

  if ( flag & DDP_HRAM_MAP )
  {
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
      pin_name=get_string();
    else
      pin_name=TranslateDDPChans();
    
    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    ddp.ChanMapValidate (pin_name, &pinnum, &valnum, pin_verify);
    num_chans = pinnum;
  }
  else
    pdata = NULL;

  if ( (flag & DDP_HRAM_OFFSET) == 0 )
    pvector = NULL;

  if ( (flag & DDP_HRAM_COUNT) == 0 )
    pcount = NULL;

  code = ddp.HRAM(loc, pvector, pcount, pin_name, pdata);

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);

  if ( flag & DDP_HRAM_OFFSET )
  {
    vect = vector;
    add_data_buffer ( &vect, sizeof (ULONG), false );
  }

  if ( flag & DDP_HRAM_COUNT )
  {
    cnt = count;
    add_data_buffer ( &cnt, sizeof (ULONG), false );
  }

  if ( flag & DDP_HRAM_MAP )
  {
    p = 0;
    
    int sites = VPinMap::MaxSite();
    int nsites = VPinMap::SitesEnabled();
    int csite, s;

    USData = (USHORT *) malloc ( sizeof(BOOL) * pinnum * nsites );

    for ( x = 0; x < pinnum; x++ )
    {
      if (pin_verify[x])
      {
	csite = 0;
	for ( s = 1; s <= sites; s++ )
	{
	  if ( !VPinMap::IsSiteEnabled(s) ) continue;

	  USData[x+csite*pinnum] = data[p+(s-1)*valnum];
	  csite++;
	}
	p++;
      }
      else
      {
	csite = 0;
	for ( s = 1; s <= sites; s++ )
	{
	  if ( !VPinMap::IsSiteEnabled(s) ) continue;

	  USData[x+csite*pinnum] = TRUE;
	  csite++;
	}
      }
    }

    AddPackedData ( USData, pinnum, sizeof (USHORT), chan_flag );
  }
	
  return (EXTM_PASS);
}

int ddp_run_debuger ( void )
{
  ULONG flag;

  flag = getLWdFrmAP();

  return (EXTM_PASS);
}

int ddp_dut_enable ( void )
{
  ULONG flag;
  Ddp ddp;

  flag = getLWdFrmAP();

  STATUS_RETURN ( ddp.SetDutSite ( TRUE ) )
}

int ddp_dut_disable ( void )
{
  ULONG flag;
  Ddp ddp;

  flag = getLWdFrmAP();

  STATUS_RETURN ( ddp.SetDutSite ( FALSE ) )
}

int ddp_hram_read_pin_data ( void )   /* DDP_OP_HRAM_PINDATA       */
{
  ULONG flag;
  ULONG offset, count;
  USHORT * data;
  USHORT * drData;
  char * pin_name = NULL;
  int pinnum, valnum;
  int i, p, c;
  BOOL valid_pins[256];
  DDP_PIN_TYPE chan_flag;
  Ddp ddp;
  int sites, nsite, csite, s;
  bool extend_list = false;

  flag=getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
  {
    pin_name=get_string();
    extend_list = true;
  }
  else
  {
    pin_name=TranslateDDPChans();
    if ( using_pins )
      extend_list = true;
  }

  if ( pin_name == NULL )
    return (EXTM_FAULT);

  sites = VPinMap::MaxSite();
  nsite = VPinMap::SitesEnabled();

  ddp.ChanMapValidate (pin_name, &pinnum, &valnum, valid_pins);

  if(chan_flag==DDP_STRING)
    num_chans = pinnum;

  if ( !pinnum )
  {
    StiTraceForEnvision ( "Channel Map contains no channels.", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
    return (EXTM_FAULT);
  }

  offset = getLWdFrmAP();
  count  = getLWdFrmAP();

  if ( extend_list )
  {
    data = (USHORT *) malloc ( sizeof (USHORT) * pinnum * count * nsite);
    drData = (USHORT *) malloc ( sizeof (USHORT) * count * sites * ( ( ( valnum - 1 ) / 4 ) + 1 ) );
  }
  else
  {
    data = (USHORT *) malloc ( sizeof (USHORT) * pinnum * count );
    drData = (USHORT *) malloc ( sizeof (USHORT) * count * ( ( ( valnum - 1 ) / 4 ) + 1 ) );
  }

  ddp.HRAMReadPinData ( pin_name, drData, offset, count );

  p = 0;

  if ( extend_list )
  {
    for ( i = 0; i < pinnum; i++ )
    {
      if ( valid_pins[i] )
      {
	for ( c = 0; c < count; c++ )
	{
	  csite = 0;
	  for ( s = 1; s <= sites; s++ )
	  {
	    if ( !VPinMap::IsSiteEnabled(s) ) continue;
	    
	    data[i*count+c+count*csite*pinnum] = 
	      ( (drData[((((valnum-1)/4)+1)*c)+(p/4)+(s-1)*(((valnum-1)/4)+1)*count]) >> (4 * (p%4)) ) & 0xf;

	    csite++;
	  }
	}
	p++;
      }
      else
      {
	for ( c = 0; c < count; c++ )
	{
	  csite = 0;
	  for ( s = 1; s <= sites; s++ )
	  {
	    if ( !VPinMap::IsSiteEnabled(s) ) continue;
	
	    data[i*count+c+count*csite*pinnum] = (USHORT) -1;
	    csite++;
	  }
	}
      }
    }
  }
  else
  {
    for ( i = 0; i < pinnum; i++ )
    {
      if ( valid_pins[i] )
      {
	for ( c = 0; c < count; c++ )
	{
	  data[i*count+c] = ( (drData[((((valnum-1)/4)+1)*c)+(p/4)]) >> (4 * (p%4)) ) & 0xf;
	}
	p++;
      }
      else
      {
	for ( c = 0; c < count; c++ )
	{
	  data[i*count+c] = (USHORT) -1;
	}
      }
    }
  }

  free ( drData );

  AddPackedData ( data, pinnum, sizeof (USHORT) * count, chan_flag );

  return (EXTM_PASS);
}

int ddp_pstart_disable        ( void )  /* DDP_OP_PSTART_DISABLE    */
{
  UINT flag;
  Ddp ddp;

  flag=getLWdFrmAP();

  STATUS_RETURN( ddp.SyncBusSlaveDisable ( SYNCBUS_LINE_DISABLED ) )
}

int ddp_pattern_stop        ( void )   /* DDP_OP_PATTERNSTOP       */
{
  STISTATUS code;
  UINT flag;
  float timeout;
  BOOL status;
  USHORT rstatus;
  Ddp ddp;

  flag=getLWdFrmAP();
  timeout=getFltFrmAP();
  
  code = ddp.BurstWait (timeout, &status);

  if (code != STISTATUS_OK)
    return (EXTM_FAULT);

  if ( flag & DDP_FLAG_TIMEOUT )
  {
    rstatus = status;
    add_data_buffer (&rstatus, sizeof (USHORT), false);
  }

  return (EXTM_PASS);
}

int ddp_read_pin_fail_count ( void )      /* DDP_OP_PINFAILCOUNT */
{
  STISTATUS code;
  UINT flag;
  ULONG * dresult, *result;
  char * pin_name=NULL;
  BOOL valid_pins[256];
  int valnum;
  int pinnum;
  DDP_PIN_TYPE chan_flag;
  Ddp ddp;
  int nsites, csite, p, i;
  bool extend_list = false;

  flag=getLWdFrmAP();
  
  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
  {
    pin_name=get_string();
    extend_list = true;
  }
  else
  {
    pin_name=TranslateDDPChans();
    if ( using_pins )
      extend_list = true;
  }
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);
  
  nsites = VPinMap::SitesEnabled();

  code = ddp.ChanMapValidate (pin_name, &pinnum, &valnum, valid_pins);

  if(chan_flag==DDP_STRING)
    num_chans = pinnum;

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);

  if ( extend_list )
  {
    dresult = (ULONG *) malloc (sizeof(ULONG)*valnum*nsites);
    result = (ULONG *) malloc (sizeof(ULONG)*pinnum*nsites);
  }
  else
  {
    dresult = (ULONG *) malloc (sizeof(ULONG)*valnum);
    result = (ULONG *) malloc (sizeof(ULONG)*pinnum);
  }

  code = ddp.ReadFailCounter ( pin_name, dresult );
  
  if ( code != STISTATUS_OK ){
    free (result);
    free (dresult);
    return (EXTM_FAULT);
  }
  
  p = 0;

  if ( extend_list )
  {
    for ( i=0; i<pinnum; i++ )
    {
      if ( valid_pins[i] )
      {
	for ( csite = 0; csite < nsites; csite++ )
	  result[i+csite*pinnum] = dresult[p+valnum*csite];
	p++;
      }
      else
      {
	for ( csite = 0; csite < nsites; csite++ )
	  result[i+csite*pinnum] = (ULONG) -1;
      }
    }
  }
  else
  {
    for ( i=0; i<pinnum; i++ )
    {
      if ( valid_pins[i] )
      {
	result[i] = dresult[p];
	p++;
      }
      else
      {
	result[i] = (ULONG) -1;
      }
    }
  }

  AddPackedData (result, pinnum, sizeof(ULONG), chan_flag );
  free ( dresult );

  return (EXTM_PASS);
}

int ddp_disconn_dtmu ( void ) /* DDP_OP_DISCONNDTMU */
{
  STISTATUS code;
  UINT flag;
  Ddp ddp;

  flag = getLWdFrmAP();

  code = ddp.TMUArmChannel("", DDP_TMU_RISING, DDP_TMU_COMP_HIGH, TRUE);
  
  return (code == STISTATUS_OK ? EXTM_PASS:EXTM_FAULT);
}

int ddp_check_cal (void)
{
  USHORT status;
  Ddp ddp;

  getLWdFrmAP(); // flag
  status = ( ddp.GetCalibrationState()==CCV_PASSED);
  add_data_buffer (&status, sizeof (USHORT), false);
  return(EXTM_PASS);
}

int ddp_hvdp_mode ( void )
{
  HVDP_MODE mode;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  Ddp ddp;

  mode = (HVDP_MODE) getLWdFrmAP();          // Flag

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();

  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);

  STATUS_RETURN( ddp.SetHVDPMode (pin_name, mode) )
}

int dtmu_connect_old(void)               /* DTMU_OP_CONNECT_OLD           */
{
  UINT flag;
  DDP_PIN_TYPE chan_flag;
  STISTATUS code;
  char * pin_name=NULL;
  DDP_TMU_SLOPE slope;
  DDP_TMU_COMP  comp;
  Ddp ddp;
    
  flag=getLWdFrmAP();

  if ( flag & DTMU_CONN_SWARM )
    dtmu_arm_status = DTMU_ARM_SOFTWARE;
  else if ( flag & DTMU_CONN_PATTERN )
    dtmu_arm_status = DTMU_ARM_PATTERN;
  else
  {
    chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
    if(chan_flag==DDP_STRING)
      pin_name=get_string();
    else
      pin_name=TranslateDDPChans();

    if ( pin_name[0] == '\0' )
      return (EXTM_FAULT);        

    comp  = (DDP_TMU_COMP) getLWdFrmAP();
    slope = (DDP_TMU_SLOPE)getLWdFrmAP();

    code = ddp.TMUArmChannel(pin_name, slope, comp);

    if ( code != STISTATUS_OK )
      return (EXTM_FAULT);

    dtmu_arm_status = DTMU_ARM_CHANNEL;
  }

  return (EXTM_PASS);
}

int ddp_select_site ( void )
{
  Ddp ddp;

  getLWdFrmAP();           // Flag
  USHORT site = getWdFrmAP();

  STATUS_RETURN( ddp.SelectSite(site) )
}

int ddp_set_hvdp ( void )
{
  BOOL value;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  Ddp ddp;

  value = (BOOL) getLWdFrmAP();          // Flag

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();

  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);

  STATUS_RETURN( ddp.SetHVDP (pin_name, value) )
}

int ddp_select_cage()          /* DDP_OP_SELECT_CAGE */
{
    UINT flag;
    int cage;
    Ddp ddp;

    flag = getLWdFrmAP();
    cage = getWdFrmAP();

	if ( ( cage = ValidateCageDdp (cage) ) == -1 )
		return EXTM_FAULT;

    STATUS_RETURN( ddp.SelectCage(cage));
}

int ddp_deselect_cage()          /* DDP_OP_DESELECT_CAGE */
{
    UINT flag;
    int cage;
    Ddp ddp;

    flag = getLWdFrmAP();
    cage = getWdFrmAP();

	if ( ( cage = ValidateCageDdp (cage) ) == -1 )
		return EXTM_FAULT;

    STATUS_RETURN( ddp.DeselectCage(cage));
}

int ddp_ppmu_fm()
{
  ULONG flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  DDP_PPMU_I_RANGE range = PPMU_I_RANGE_UNDEF;
  float fv;
  float imax;
  Ddp ddp;

  flag = getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  //read forced value
  fv = getFltFrmAP();
  
  //read range (if it was specified)
  if (flag & PPMU_I_RANGE) {
    imax = getFltFrmAP();
    imax = fabs(imax);

    if ( imax <= (1e-6)*2.000001 )
      range = PPMU_I_RANGE_2UA;
    if ( imax <= (1e-5)*2.000001 )
      range = PPMU_I_RANGE_20UA;
    else if ( imax <= (1e-4)*2.000001 )
      range = PPMU_I_RANGE_200UA;
    else if ( imax <= (1e-3)*2.000001 )
      range = PPMU_I_RANGE_2MA;
    else if ( imax <= (1e-2)*2.500001 )
      range = PPMU_I_RANGE_25MA;
    else {
      StiTraceForEnvision ( "Illegal current range (25mA max).", STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
      return (EXTM_FAULT);
    }      
  }
  
  if ( flag & PPMU_FI ) {
    if ( flag & PPMU_MI ) 
      STATUS_RETURN ( ddp.PPMUSetIMeasureI ( pin_name, range, fv ) );
    if ( flag & PPMU_MV ) 
      STATUS_RETURN ( ddp.PPMUSetIMeasureV ( pin_name, range, fv ) );         
  }
  
  if ( flag & PPMU_FV ) {
    if ( flag & PPMU_MI ) 
      STATUS_RETURN ( ddp.PPMUSetVMeasureI ( pin_name, range, fv ) );   
    if ( flag & PPMU_MV ) 
      STATUS_RETURN ( ddp.PPMUSetVMeasureV ( pin_name, fv ) );    
  }
 
  return 0;
}
		
int ddp_ppmu_fnmv()
{
  ULONG flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  Ddp ddp;

  flag = getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  STATUS_RETURN ( ddp.PPMUSetNMeasureV(pin_name) );
}

int ddp_ppmu_gonogo_dis()
{
  ULONG flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  Ddp ddp;

  flag = getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  STATUS_RETURN( ddp.PPMUGoNoGoEnable(pin_name, FALSE));
}

int ddp_ppmu_gonogo_meas()
{
   STISTATUS code;
  ULONG flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  DDP_PMU_I_RANGE range;
  int * results;
  int * dresults;
  int x, p;
  Ddp ddp;
  BOOL valid_pins[256];
  int valnum;
  int pinnum;
  int csite, nsites;
  bool extend_list = false;

  flag = getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
  {
    pin_name=get_string();
    extend_list = true;
  }
  else
  {
    pin_name=TranslateDDPChans();
    if ( using_pins )
      extend_list = true;
  }
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  nsites = VPinMap::SitesEnabled();

  ddp.ChanMapValidate (pin_name, &pinnum, &valnum, valid_pins);
    
  if(chan_flag==DDP_STRING)
    num_chans = pinnum;

  if ( extend_list )
    dresults = (int *) malloc ( sizeof(int) * valnum * nsites );
  else
    dresults = (int *) malloc ( sizeof(int) * valnum );

  code = ddp.GetPPMUGuardState ( pin_name, (DDP_PPMU_STATE *) dresults );

  if ( code != STISTATUS_OK )
    return (EXTM_FAULT);

  if ( extend_list )
    results = (int *) malloc ( sizeof (int) * pinnum * nsites );
  else
    results = (int *) malloc ( sizeof (int) * pinnum );

  p = 0;

  if ( extend_list )
  {
    for ( x = 0; x < pinnum; x++ )
    {
      if (valid_pins[x])
      {
	for ( csite = 0; csite < nsites; csite++ )
	  results[x+csite*pinnum] = dresults[p+csite*valnum];
	p++;
      }
      else
      {
	for ( csite = 0; csite < nsites; csite++ )
	  results[x+csite*pinnum] = 0;
      }
    }
  }
  else
  {
    for ( x = 0; x < pinnum; x++ )
    {
      if (valid_pins[x])
      {
	results[x] = dresults[p];
	p++;
      }
      else
      {
	results[x] = 0;
      }
    }
  }

  free ( dresults );

  AddPackedData ( results, pinnum, sizeof ( int ), chan_flag );
  
  return (EXTM_PASS);
}

int ddp_ppmu_force()
{
  ULONG flag;
  DDP_PIN_TYPE chan_flag;
  char * pin_name=NULL;
  Ddp ddp;

  flag = getLWdFrmAP();

  chan_flag=(DDP_PIN_TYPE)getLWdFrmAP();
  if(chan_flag==DDP_STRING)
    pin_name=get_string();
  else
    pin_name=TranslateDDPChans();
  
  if ( pin_name[0] == '\0' )
    return (EXTM_FAULT);        

  if (flag & PPMU_FORCE_I) {
      STATUS_RETURN( ddp.PPMUForce(pin_name, PPMU_FORCE_CURRENT));
  } else {
     STATUS_RETURN( ddp.PPMUForce(pin_name, PPMU_FORCE_VOLTAGE));
     }
}
