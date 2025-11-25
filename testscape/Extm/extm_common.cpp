/*******************************************************************************
 *             Copyright 2001, StepTech Inc. Hopkinton, MA
 */

static const char sccsidname   [] = "@(#) \n@(#)Common Wrapper Functionality - extm_common.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.28\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 05/03/02\n@(#) ";

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>
#include <ctype.h>
#include <stdarg.h>
//#include <varargs.h>
#include <pthread.h>
#include "extm_common.h"
#include "evx_include/tester_resource.h"

#include "Gpib/GpibIDriver.h"

#include "mtplib/mtp_endian.hxx"
#include <byteswap.h>
//	#include "mtplib/mtp_client.hxx"
//#include "evx_include/tester_resource.h"
#include "extm_tm_types.h"

#include "extm_opcodes.h"

#include "InitTester.h"
#include "IDrivers.h"

#include "SystemInit.h"


#include "include/pr_defines.h"


        typedef struct {
                unsigned short num;
                unsigned short slot;
                unsigned short min;
                unsigned short max;
        } DDP_SINGLE_SLOT_MAP;

 ///////////////////////////////////////////////////////
////////////////////////////////////////////////

extern "C" void EnvisionSetCalibrationDir (char *);
extern "C" void EnvisionSetVarDir (char *);
extern "C" void EnvisionSetLocalVarDir (char *);
extern "C" void EnvisionSetDlogDir (char *);
extern "C" void EnvisionSetPatternDir (char *);
extern "C" void EnvisionSetInventoryDir (char *dir);
extern "C" void EnvisionSetLtxDir (char *dir);
extern "C" BOOL SystemStartup(void);
extern "C" void PreparePP(void);

static BOOL disable_debug_extm_inventory = false;

int tc_debug_flag                = 0;
unsigned short driver_debug_flag = 0; 
int head                         = 1; /* For now always use head 1 */
char ta_buff[SIZE];
char tester_name[SIZE];
char ltx_path[SIZE];
char tester_dir[SIZE];
BOOL tester_init();

unsigned int * extm_abort_flag;

AP_PTR ap_ptr;

/* Tester Access Stuff */
void      *ta_handle = NULL;
int        ta_connected;
int        (*ta_connect_to_tester)(char *, int);
void       (*ta_write_to_tester)(char *buff);
void       (*ta_read_from_tester)(char *buff);
int (*extmGetPin)(char *)=NULL;
int (*extmGetPingroupID)(char *)=NULL;
int (*extmGetPingroup)(int, unsigned short *, unsigned int)=NULL;
int (*extmGetPinlist)(char *, unsigned short *, unsigned int)=NULL;

void  write_to_tester(char *buff);
void  read_from_tester(char *buff);

unsigned short ap_tmid;

unsigned short chan_list[MAX_CHANS];
unsigned short num_chans;

unsigned short chan_list2[MAX_CHANS];
unsigned short num_chans2;

/* Start of PIN Stuff */
/*#define NUM_EXTM_DRIVERS (TM_EXTM_10 - TM_EXTM_01 + 1) */
#define AP_LWORD(src, dst)   (dst) = *src++
#define is_pinmap_null_or_err(val)  ((val) >= PINMAP_BOUND_ERR)
unsigned short   num_pins;
unsigned short   num_pins2;
unsigned int    chan_output_index[MAX_CHANS] = {0}; 	/* used only in pin related syntax */
unsigned short   site_index[MAX_CHANS] = {0};
unsigned int   active_sites = 1;
unsigned short   num_sites=1;

/* **********************************************************
   The values -1, -2 and -3 in the table below are used to signify that
   two resources must be tested for. In the case of the OVI wrapper(-1),
   we need to test for evOVI and evVI16 resources since both are
   supported by the same driver. In the case of the DSP wrapper (-2),
   we need to test for evDIG and evAWG resources. There is also one wrapper to 
   support both DDP pins and HVDP pins and so -3 is used to test for either.
   *********************************************************** */
short   extm_resource_tbl[NUM_EXTM_DRIVERS] = { -1, -2, evCXRF, -3, 0,                    
                                                         evPPVI, evDIGHS, evAWGHS, evCXHVVI, evFCS,
                                                         0, 0, 0, 0, 0,
                                                         0, 0, 0, 0, 0};

int using_pins, using_pins2;
void extm_memcpy(unsigned char *dst, unsigned char *src, signed int len);
int pin_to_ipin(unsigned short pin, unsigned short instr);
int pin_to_chan_list(unsigned short pin, unsigned short *chan_list, unsigned short *n_chans,unsigned short tmid);
//JACKs int add_chan_to_list(unsigned short chan, unsigned short *chan_list, unsigned int output_idx, unsigned short site);
int add_chan_to_list(unsigned short chan, unsigned short *chan_list, unsigned short * n_chans, unsigned int output_idx);
int pin_list_to_chan_list(unsigned short *pin_list, unsigned short *chan_list, unsigned short *n_chans,unsigned short tmid);
/* End of PIN Stuff */

char * extm_fault_buffer=NULL;
/*
 * Common section to track driver loads
 *
 */

unsigned short LoadBoardList ( const char * driverId, CHANNEL_MAP ** map )
{
  FILE * pf = NULL;
  char cfgname[512];
  unsigned short bp;
  char driverID[10];
  char string[1024];
  char buffer[64];
  unsigned short pnpb;
  unsigned short board[128];
  unsigned short bnum;
  unsigned short b,p,l;
  char dir[512];
  char* ltx_extmlib;


  ltx_extmlib=getenv ("LTX_EXTMLIB");// if LTX_EXTMLIB exists - use it to load pattertn files
  if (ltx_extmlib == 0)
      sprintf(dir,"%s/extm/cx/bin/",ltx_path);
  else
      snprintf(dir, 512, "%s/cx/bin/",ltx_extmlib);
  
  SYS_TYPE sys_type = StiIDriver::GetSysType();
  switch (sys_type) {
  case SYS_DMX:
      snprintf (cfgname, 512, "%sExtmStiDMX.cfg", dir);
      break;
  case SYS_COBRA:
      snprintf (cfgname, 512, "%sExtmStiCXE.cfg", dir);
      break;
  case SYS_AMX:
      snprintf (cfgname, 512, "%sExtmStiAMX.cfg", dir);
      break;
  case SYS_MX:
      snprintf (cfgname, 512, "%sExtmStiMX.cfg", dir);
      break;        
  case SYS_MX20C:
      snprintf (cfgname, 512, "%sExtmStiMX20C.cfg", dir);
      break;        
  default:
      sprintf (cfgname, "%sExtmSti.cfg", dir);
  }

  if ( ( pf = fopen (cfgname, "r") ) == NULL )
  {
    tcLog(EXTM_P_BTUP,"EXTM FATAL ERROR: Unable to open config file (%s).\n", cfgname);
    return 0;
  }

  while (!feof(pf))
  {
    if ( fgets (string, 1024, pf) == NULL )
    {
      tcLog(EXTM_P_BTUP,"EXTM FATAL ERROR: Unable to read config file.\n");
      fclose (pf);
      return 0;
    }

    bp = 0;

    while (driverId[bp] != '\0')
    {
      if ( toupper(string[bp]) != toupper(driverId[bp]) )
	break;

      bp++;
    }

    if ( driverId[bp] != '\0' )
      continue;

    /* Driver configuration found... */

    while (! isdigit(string[bp]))
      bp++;

    pnpb = 0;

    while ( isdigit(string[bp]) )
    {
      pnpb *= 10; pnpb += (string[bp] - '0');
      bp++;
    }

    if ( pnpb == 0 || pnpb > 64 )
    {
      tcLog(EXTM_P_BTUP,"EXTM FATAL ERROR: Unable to load \"pins per board\" value for \"%s\".\n", driverId);
      fclose (pf);
      return 0;
    }
    

    if( 0 && !disable_debug_extm_inventory )                  //      not needed any longer
       	{
        sprintf (buffer,"DEBUG: Got PNPB Number for %s - %d.\n", driverId, pnpb);
    	StiTraceForEnvision(buffer);
	}
    /* Load board list */

    bnum = 0;

    while ( true )
    {
      while (! isdigit(string[bp]))
      {
	if ( string[bp] == '\0' )
	{
	  /* Ok, let's finish this one... */

	  (*map) = (CHANNEL_MAP *) malloc (sizeof(CHANNEL_MAP) * bnum * pnpb);

	  l = 0;

	  for ( b = 0; b < bnum; b++ )
	    for ( p = 0; p < pnpb; p++ )
	    {
	      (*map)[l].slot = board[b];
	      (*map)[l].pin = p+1;
	      l++;
	    }
      fclose (pf);
	  return (l);
	}

	bp++;
      }

      board[bnum] = 0;

      while ( isdigit(string[bp]) )
      {
	board[bnum] *= 10; board[bnum] += (string[bp] - '0');
	bp++;
      }

      if ( board[bnum] == 0 || board[bnum] > 128 )
      {
	tcLog(EXTM_P_BTUP,"EXTM FATAL ERROR: Invalid board number (%d) found for \"%s\".\n", board[bnum], driverId);
	fclose (pf);
	return 0;
      }
      
      tcLog(EXTM_P_FILE,"DEBUG: Got board number %d for %s.\n", board[bnum], driverId );

      bnum++;
    }

    tcLog(EXTM_P_FILE,"***************** YOU SHOULD NOT BE HERE!!!! ***************************\n");
    fclose (pf);
    return 0;
  }

  tcLog(EXTM_P_BTUP,"EXTM FATAL ERROR: Unable to locate configuration for \"%s\".\n", driverId);
  fclose (pf);
  return 0;
}


//  int main(void)
//  {
//      return(0);
//  }

extern "C" void extm_write_dlog (double val, double hiVal, double loVal,
                                       const char * pUnits, const char * pInstrument, const char * pComment,
                                       unsigned int pTestID);


BOOL tester_init()
{    
    if ( !TesterInitFlag )
    {
	SetExtmWriteToTester(write_to_tester);
	SetExtmReadFromTester(NULL);

	if (TC_SIM == EXTM_TESTER_STATUS_HARDWARE)	  // Start system here only for real hardware mode
	    if (!SystemStartup())                          // Wait with emulation until everything is loaded.
            {
		return false;
            }
              
	TesterInitFlag = true;
    }
   return true;  // Disregard this code for unison.
}

//Following must match those in tm_data_types.h @ LTX
#define TM_FLOAT   3
#define TM_INTEGER 4
#define TM_DOUBLE  9

void (*extm_write_tv_parametric)(unsigned int type, void *pVal, void *pHiVal, void *pLoVal,
                                       char * pUnits, char * pInstrument, char * pComment,
                                       unsigned int * pTestID)=NULL;

void dlog_checker(char * buf);


extern void pr (WORD flags, const char *format, ...);  // /vobs/ltx_sys/tc/pr_libs.cxx 

//extern "C" void write_to_tester(char *buff)
 void write_to_tester(char *buff)
{
    // stdout is set to go to dataviewer BOOTUP stream.
    pr(P_BOOT, buff);  // 0x0010 is BOOTUP_MSG from pr_libs.hxx

}

void read_from_tester(char *buff)
{
    pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);

    if ((ta_read_from_tester == NULL) || (ta_connected == false))
        tcLog(EXTM_P_BTUP,"Unable to get symbol for ta_read_from_tester\n");
    else
        (*ta_read_from_tester)(buff);

    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL); 
}

void extm_set_tc_debug_flag(int flag)
{
    tc_debug_flag =flag;
}

int extm_set_driver_debug_flag(unsigned short flag)
{
    driver_debug_flag =flag; 
    return(EXTM_PASS);
}

/*
 * Data buffer processing
 */

EXTM_BUFF * data_buff = NULL ;

typedef struct databuff_t databuff;

struct databuff_t
{
  void * p_data;
  databuff * next;
};

static databuff * g_first=NULL;
static databuff * g_current=NULL;

static int state=0;

static void * default_buff;

static void  add_data (void * p_data)
{
  databuff * new_node;

  if (state==1)
  {
    if (g_current!=NULL)
    {
      g_current=NULL;
    }

    while (g_first!=NULL) 
    {
      new_node=g_first;
      g_first=g_first->next;
      free(new_node->p_data);
      delete new_node;
    }

    state=0;
  }

  new_node=new databuff;
  new_node->p_data=p_data;
  new_node->next=NULL;

  if (g_current==NULL)
  {
    g_first=new_node;
    g_current=new_node;
  }
  else
  {
    g_current->next=new_node;
    g_current=new_node;
  }
}

static void * get_pdata()
{
  void * p_data;
  if (state==0)
  {
    state=1;
    g_current=g_first;
  }

  if (g_current==NULL)
  {
    return default_buff;
  }

  p_data=g_current->p_data;
  g_current=g_current->next;

  return p_data;
}

//**********************************************************************************
//Preparses data for use with pins. Data must be combined in the groups for pins
//"size" must be specified for the memory block containing one pin data.
//**********************************************************************************

void add_pin_data ( void * buffer, unsigned int size, bool unload )
{
  void * extmbuff;

  if ( using_pins || using_pins2 )
  {
    char * prt;
    char * dataPrt = (char*) buffer;
    unsigned int bufferSize = sizeof(unsigned int) + ( (size + sizeof(unsigned int) ) * num_chans);

    extmbuff = malloc( sizeof(unsigned int) + bufferSize );
    prt = (char *) extmbuff;
    memcpy (prt, &bufferSize, sizeof (unsigned int)); prt += sizeof (unsigned int);
    memcpy (prt, &size, sizeof (unsigned int));       prt += sizeof (unsigned int);

    for ( int i = 0; i < num_chans; i++ )
    {
      memcpy ( prt, &(chan_output_index[i]), sizeof (unsigned int));  prt += sizeof (unsigned int);
      memcpy ( prt, dataPrt, size );                                  prt += size; dataPrt += size;
    }
  }
  else
  {
    unsigned int bufferSize = size * num_chans;
    extmbuff = malloc(sizeof(unsigned int) + bufferSize );
    ((unsigned int *) extmbuff)[0] = bufferSize;
    memcpy ( &(((unsigned int *)extmbuff)[1]), buffer, bufferSize );
  }

  add_data ( extmbuff );

  if ( unload )
    free ( buffer );
}  

//******************************************************************************
// Adds buffer directly to the stack from which LED reads data.
// "size" must be specified for the whole buffer.
//******************************************************************************

void add_data_buffer ( void * buffer, unsigned int size, bool unload )
{
  void * extmbuff;

  extmbuff = malloc(sizeof(unsigned int) + size);
  ((unsigned int *) extmbuff)[0] = size;
  memcpy ( &(((unsigned int *)extmbuff)[1]), buffer, size );
  
  add_data ( extmbuff );

  if ( unload )
    free ( buffer );
}  

void init_data_buff(void)
{
    default_buff = malloc(sizeof(unsigned int) + sizeof(double));
    ((unsigned int *) default_buff)[0] = sizeof(double);
    memset (&(((unsigned int *)default_buff)[1]),0,sizeof(double));
}

EXTM_BUFF *get_data(void)
{
    return((EXTM_BUFF *)(get_pdata()));
}



/**************************************************************************
 **************************************************************************
 **************************************************************************
 ***   Following are for processing function packets that deal with
 ***    Channel/Pin Lists
 **************************************************************************
 **************************************************************************
 */

/**************************************************************************
 *       void get_chan() get_chan2()
 *
 *  Wrapper to process a chan number.
 *  Updates chan_list and chan_list2 respectivly
 *
 *          [EXTM_CHAN_SET]
 *  ap_ptr->[channel number]
 *****************************************************************************/
int get_chan()
{
    chan_list[0] =getWdFrmAP();
    num_chans =1;
    return(EXTM_PASS); 
}
int  get_chan2()
{
    chan_list2[0] =getWdFrmAP();
    num_chans2 =1; 
    return(EXTM_PASS); 
}

/**************************************************************************
 *       int get_set() get_set2()
 *
 *  Wrapper to process a "set" ([1..3,5,8,9..18,etc]) of chan numbers.
 *  Updates chan_list and chan_list2 respectively
 *
 *          [EXTM_CHAN_SET]
 *  ap_ptr->[set_length (num bits)]
 *          [16 bits for highest channels]
 *          [      .                     ]
 *          [16 bits for lowest channels ]
 *****************************************************************************/

int get_set ()
{
  unsigned short set_length, chan_list_index,x, mask, num_wds, chan_num;

  /* +1 is in case we are not divisible by 16 */
  /* set_data[0] corresponds to lowest 16 channels */
  /* lsb applies to chan 1, msb to chan 16 */
  unsigned short set_data[(MAX_CHANS/(sizeof(unsigned short)*8)) +1];

  set_length = getWdFrmAP();

  if((set_length == 0) || (set_length > MAX_CHANS))
  {
    StiTraceForEnvision("COMMUNICATION ERROR: Unable to retrieve SET.",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
    return(EXTM_FAULT);
  }
  else
  {
    /* get words from action packet. set_length is in bits.
     * sizeof returns num_bytes, times 8 converts to num bits in unsigned
     * short. If a remainder, add in extra word.
     */

    num_wds = set_length/(sizeof(unsigned short)*8) +
      ((set_length % (sizeof(unsigned short)*8)) ?1:0);
    for(x=num_wds; x; x--) 
      set_data[x-1] =getWdFrmAP();
  }

  /* Now convert bits in set_data array into channel numbers
   * and store in chan_list array
   */

  chan_num        = 1;
  num_chans       = 0; 
  
  for(x=0; x<num_wds; x++)
  {
    if ( !set_data[x] )
    {
      chan_num+=0x10;
      continue;
    }

    for(mask=1; mask; mask <<=1, chan_num++)
    {
      if ( !set_data[x] )
      {
	chan_num = (chan_num&0xf) ? ( (chan_num&0xfff0)+0x11 ) : chan_num + 1; // Skip the rest of the channels.
	break;
      }

      if(set_data[x]&mask)
      {
	chan_list[num_chans++] =chan_num;
	set_data[x] &= ~mask;
      }
    }
  }

  return(EXTM_PASS);
}

int get_set2 ()
{
  unsigned short set_length, x, mask, num_wds, chan_num;

  /* +1 is in case we are not divisible by 16 */
  /* set_data[0] corresponds to lowest 16 channels */
  /* lsb applies to chan 1, msb to chan 16 */
  unsigned short set_data[(MAX_CHANS/(sizeof(unsigned short)*8)) +1];

  set_length = getWdFrmAP();

  if((set_length == 0) || (set_length > MAX_CHANS))
  {
    StiTraceForEnvision("COMMUNICATION ERROR: Unable to retrieve SET.",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
    return(EXTM_FAULT);
  }
  else
  {
    /* get words from action packet. set_length is in bits.
     * sizeof returns num_bytes, times 8 converts to num bits in unsigned
     * short. If a remainder, add in extra word.
     */
    num_wds = set_length/(sizeof(unsigned short)*8) +
      ((set_length % (sizeof(unsigned short)*8)) ?1:0);
    for(x=num_wds; x; x--) 
      set_data[x-1] =getWdFrmAP();
  }
  /* Now convert bits in set_data array into channel numbers
   * and store in chan_list2 array
   */
  chan_num    = 1;
  num_chans2  = 0; 
  for(x=0; x<num_wds; x++)
  {
    if ( !set_data[x] )
    {
      chan_num+=0x10;
      continue;
    }

    for(mask=1; mask; mask <<=1, chan_num++)
    {
      if ( !set_data[x] )
      {
	chan_num = (chan_num&0xf) ? ( (chan_num&0xfff0)+0x11 ) : chan_num +1; // Skip the rest of the channels.
	break;
      }

      if(set_data[x]&mask)
      {
	chan_list2[num_chans2++] =chan_num;
	set_data[x] &= ~mask;
      }
    }
  }

  return(EXTM_PASS);
}

/***********************************************************************
 * int get_list_c() get_list_c2()
 *
 *  Wrapper to process a list (<:1..2,3,4,5..18:>)of chan numbers passed as
 * constants.  Updates chan_list and chan_list2 respectively
 *
 ..............................................................................
 :                                                                            :
 :             [EXTM_CHAN_LIST_C]                                    :
 :  ap_ptr  -> [<word>] no_lements                                              
 :             [<word>] elem #1                                             :
 :             [<word>]   .   
 :             [<word>] elem #n     
 :............................................................................:
 *
 ******************************************************************************/

int get_list_c ()
    {
    unsigned short x;

    
    num_chans = getWdFrmAP();

    if((num_chans == 0) || (num_chans > MAX_CHANS))
        return(EXTM_FAULT);
    else
        {           
        for(x=0; x < num_chans; x++)
            {        
            chan_list[x] = getWdFrmAP();
            if((chan_list[x] <=0) || (chan_list[x] >MAX_CHANS))
                return(EXTM_FAULT);
            }
        }


    return(EXTM_PASS);
    }
    

int get_list_c2()
    {
    unsigned short x;

    
    num_chans2 = getWdFrmAP();

    if((num_chans2 == 0) || (num_chans2 > MAX_CHANS))
        return(EXTM_FAULT);
    else
        {           
        for(x=0; x < num_chans2; x++)
            {        
            chan_list2[x] = getWdFrmAP();
            if((chan_list2[x] <=0) || (chan_list2[x] >MAX_CHANS))
                return(EXTM_FAULT);
            }
        }


    return(EXTM_PASS);
    }
    
/***************************************************************************
 *   int get_list_v()  get_list_v2()
 *
 *  Wrapper to process a list of chan numbers passed as VD data.
 *  Updates chan_list and chan_list2 respectively
 *
 ..............................................................................
 :                                                                            :
 :             [EXTM_CHAN_LIST_V  ]                                                 :
 :  ap_ptr  -> [1/2 ptr to VD Data       ]                                                 :
 :             [1/2 ptr to VD Data       ]                                                 :
 :
 :   VD_DATA   [1/2 FLAG  ] 
 :             [1/2 FLAG (all zeros)       ]
 :             [num elements ]
 :             [element #1       ]
 :             [         .       ]
 :             [element #n       ]
 :............................................................................:
 *
 *****************************************************************************/

int get_list_v ()
    {
    int x;
    unsigned short * ptr;
    unsigned short flag;
    
    ptr  = (unsigned short *)getVptrFrmAP();
    //    flag =*ptr++;

    //    if(flag != 0x8000)/*Should always indicate VD_BY_VALUE */
    //    return(EXTM_FAULT);
    //    flag =*ptr++;/*throw this half away*/

    num_chans =*ptr++; 
    
    if((num_chans == 0) || (num_chans > MAX_CHANS))
        return(EXTM_FAULT);
    else
        {           
        for(x=0; x < num_chans; x++)
            {        
            chan_list[x] = *ptr++;
            if((chan_list[x] <=0) || (chan_list[x] >MAX_CHANS))
                return(EXTM_FAULT);
            }
        }


    return(EXTM_PASS);
    }

int get_list_v2()
    {
    int x;
    unsigned short * ptr;
    unsigned short flag;
    
    ptr  = (unsigned short *)getVptrFrmAP();
    // flag =*ptr++;

    // if(flag != 0x8000)/*Should always indicate VD_BY_VALUE */
    //    return(EXTM_FAULT);
    // flag =*ptr++;/*throw this half away*/

    num_chans2 =*ptr++; 
    
    if((num_chans2 == 0) || (num_chans2 > MAX_CHANS))
        return(EXTM_FAULT);
    else
        {           
        for(x=0; x < num_chans2; x++)
            {        
            chan_list2[x] = *ptr++;
            if((chan_list2[x] <=0) || (chan_list2[x] >MAX_CHANS))
                return(EXTM_FAULT);
            }
        }


    return(EXTM_PASS);
    }


/****************************************************************
 ****************************************************************
 ***************************************************************
 * Following functions are used to get data from an action packet.
 * An action packet does not have data fields aligned on natural boundry.
 * For example, a float or unsigned int, could reside at an address
 * that is divisible by 2.
 *
 * This will result in a "crash" when run on a SUN.
 *
 * Therefore, all fetches from an action packet must be done as 16-bit
 * accesses and then two words combined to create a 32-bit entity.
 *
 * This is done throught the FOUR_BYTE union which allow
 * stuffing the two 16-bit words into a word array, and then treating the same
 * four memory locations as a float or pointer, etc..
 *
 * Doubles are handled in a like manner with the EIGHT_BYTE union.
 *************************************************************
 ****************************************************************/

/* Get Void pointer from AP */
void * getVptrFrmAP()
{
    FOUR_BYTE fb;

    fb.w[0] = *ap_ptr.wptr++; 
    fb.w[1] = *ap_ptr.wptr++;
    return(fb.adr);
}

/* Get unsigned short from AP */
unsigned short getWdFrmAP()
{

    return(*ap_ptr.wptr++);
}

/* Get unsigned int from AP */
unsigned int getLWdFrmAP()
{
    FOUR_BYTE fb;

    fb.w[0] = *ap_ptr.wptr++; 
    fb.w[1] = *ap_ptr.wptr++;
    return(fb.lw);
}

int getIntFrmAP()
{
    FOUR_BYTE fb;

    fb.w[0] = *ap_ptr.wptr++; 
    fb.w[1] = *ap_ptr.wptr++;
    return(fb.i);
}

/* Get Float from AP */
float getFltFrmAP()
{
    FOUR_BYTE fb;

    fb.w[0] = *ap_ptr.wptr++; 
    fb.w[1] = *ap_ptr.wptr++;
    return(fb.f);
}

/* Get double from AP */
double getDblFrmAP()
{
    EIGHT_BYTE eb;

    eb.w[0] = *ap_ptr.wptr++; 
    eb.w[1] = *ap_ptr.wptr++;
    eb.w[2] = *ap_ptr.wptr++; 
    eb.w[3] = *ap_ptr.wptr++;
    return(eb.d);
}
/*
 *   PIN processing code starts here
 */

/**************************************************************************
 *       void get_pin(unsigned short tmid)
 *
 *  Wrapper to process a pin number.
 *  Updates chan_list
 *
 *          [EXTM_PIN]
 *  ap_ptr->[channel number]
 *****************************************************************************/
int get_pin(void)
{
    int in_pin;
    int status;

    in_pin = getWdFrmAP();
    status = pin_to_chan_list(in_pin, chan_list, &num_chans, ExtmID);

    using_pins=1;
    return(status);
}

int get_pin2(void)
{
    int in_pin;
    int status;

    in_pin = getWdFrmAP();
    status = pin_to_chan_list(in_pin, chan_list2, &num_chans2, ExtmID);

    using_pins2=1;
    return(status);
}

/* int  get_pinlist_c(unsigned short tmid)
** 
*/
int get_pinlist_c(void)
    {
    unsigned short    *ptr;
    unsigned short    *pin_list;
    int status;
    
    ptr  = (unsigned short *)getVptrFrmAP();

    num_pins = *ptr++; 
            
    pin_list = ptr;

    /* convert pin list to channel list */
    status = pin_list_to_chan_list(pin_list, chan_list, &num_chans,ExtmID);

    using_pins=1;
    return(status);
    }

int get_pinlist2_c(void)
    {
    unsigned short    *ptr;
    unsigned short    *pin_list;
    int status;
    
    ptr  = (unsigned short *)getVptrFrmAP();

    num_pins = *ptr++;     
        
    pin_list = ptr;
    
    /* convert pin list to channel list */
    status = pin_list_to_chan_list(pin_list, chan_list2, &num_chans2,ExtmID);

    using_pins2=1;
    return(status);
    }

/***************************************************************************
 *   int get_list_v(unsigned short tmid)
 *
 *  Wrapper to process a list of chan numbers passed as VD data.
 *  Updates chan_list.
 *
 ..............................................................................
 :                                                                            :
 :             [EXTM_PIN_LIST_V  ]                                                 :
 :  ap_ptr  -> [1/2 ptr to VD Data       ]                                                 :
 :             [1/2 ptr to VD Data       ]                                                 :
 :
 :   VD_DATA   [1/2 FLAG  ] 
 :             [1/2 FLAG (all zeros)       ]
 :             [num elements ]
 :             [element #1       ]
 :             [         .       ]
 :             [element #n       ]
 :............................................................................:
 *
 *****************************************************************************/

int get_pinlist_v (void)
    {
    unsigned short    *ptr;
    unsigned short    *pin_list;
    int status;
    
    ptr  = (unsigned short *)getVptrFrmAP();

    num_pins = *ptr++; 
    
        
    pin_list = ptr;
    
    /* convert pin list to channel list */
    status = pin_list_to_chan_list(pin_list, chan_list, &num_chans,ExtmID);

    /* See if this is for us */
    using_pins=1;
    return(status);
    }

int get_pinlist2_v (void)
    {
    unsigned short    *ptr;
    unsigned short    *pin_list;
    int status;
    
    ptr  = (unsigned short *)getVptrFrmAP();

    num_pins = *ptr++; 
    
    pin_list = ptr;
    
    /* convert pin list to channel list */
    status = pin_list_to_chan_list(pin_list, chan_list2, &num_chans2,ExtmID);

    /* See if this is for us */
    using_pins2=1;
    return(status);
    }

#define IS_ACTIVE_SITE(site)  (active_sites & (1<<((site)-1)))

/* int extm_load_pinmap(void)
** 
** load pinmap data for cur head from TC into global pinmap struct
*/
int extm_load_pinmap(void)
    {
    PINMAP_STRUCT *pinmap_ptr  = &extm_pinmap;
    unsigned int          n_pins;
    unsigned int          n_instrs;
    unsigned int          n_sites;
    unsigned int          n_pin_groups;
    //unsigned int          first_pin_group;
    unsigned int          size_words; /* size_words = size in WORDs */
    unsigned int          size_data;  /* size_data = size in BYTEs*/
    unsigned int          site_num;
    unsigned int          ipin;
    unsigned int          pin;
    unsigned short         chan[16], bd_chan[16];//maximum of 16 sites;
    static bool firstRun = true;
    //    int                     s, slt, slot[16];

    int ii, zz;

    Ddp ddp;

    n_pins   = (unsigned int)getWdFrmAP();
    n_instrs = (unsigned int)getWdFrmAP();
    num_sites=n_sites  = (unsigned int)getWdFrmAP();
    n_pin_groups = (unsigned int)getWdFrmAP();//Aren't used
    /*first_pin_group =*/ (unsigned int)getWdFrmAP();//Aren't used

    //    if(tc_debug_flag)
        tcLog(EXTM_P_FILE,"extm_load_pinmap n_pins = %d, n_instrs = %d, n_sites = %d, n_pin_groups = %d\n\nInst: ", n_pins, n_instrs, n_sites, n_pin_groups);
    size_words = (n_pins * n_instrs) + (n_pins * n_sites) + n_pins;
    size_data  = size_words * sizeof(unsigned short);

    if (pinmap_ptr->data)
        {
        tcLog(EXTM_P_FILE,": New pinmap received, freeing pinmap buf: %p\n", pinmap_ptr->data);
        free((void *)pinmap_ptr->data);
	pinmap_ptr->data=NULL;
        }

    /* alloc mem for new pinmap arrays */
    pinmap_ptr->data = (unsigned short *)malloc(size_data);
    if (!(pinmap_ptr->data))
        {
        tcLog(EXTM_P_BTUP,"Error allocating memory for pinmap data buffer");
        return(EXTM_FAULT);
        }

    /* copy data to our data buffer */
    extm_memcpy((unsigned char*)pinmap_ptr->data, (unsigned char*)ap_ptr.wptr, size_data);

    /* increment apk ptr past data */
    ap_ptr.wptr += size_words; 

    /* set up all PINMAP_STRUCT fields */
    pinmap_ptr->n_pins   = n_pins;
    pinmap_ptr->n_instrs = n_instrs;
    pinmap_ptr->n_sites  = n_sites;

    pinmap_ptr->pin_instr_to_ipin_array = pinmap_ptr->data;
    pinmap_ptr->ipin_site_to_chan_array = pinmap_ptr->pin_instr_to_ipin_array + 
                                          n_pins * n_instrs;
    pinmap_ptr->pin_info_vector = pinmap_ptr->ipin_site_to_chan_array +  
                                  n_pins * n_sites;
    pinmap_ptr->pin_activate_vector   = (unsigned short *)NULL; /* unused in TM's */
    pinmap_ptr->pin_deactivate_vector = (unsigned short *)NULL; /* unused in TM's */

    if(tc_debug_flag)
        {
        tcLog(EXTM_P_FILE,"\n");
        for (ii = 0; ii < (int)n_pins; ii++)
            {
            tcLog(EXTM_P_FILE,"%4d: ", ii);
            for (zz = 0; zz < ev_MaxResourceType; zz++)
		tcLog(EXTM_P_FILE," %5d", pinmap_ptr->pin_instr_to_ipin_array[(ii * ev_MaxResourceType) + zz]);
	    fprintf (stdout, "\n");
            }
	tcLog(EXTM_P_FILE,"\n\nSite: ");
	for (zz = 0; zz < (int)n_sites; zz++)
            {
	    tcLog(EXTM_P_FILE,"%5d", zz + 1);
            }
	tcLog(EXTM_P_FILE,"\n");
	for (ii = 0; ii < (int)n_pins; ii++)
            {
	    tcLog(EXTM_P_FILE,"%4d: ", ii);
	    for (zz = 0; zz < (int)n_sites; zz++)
		tcLog(EXTM_P_FILE," %4d", pinmap_ptr->ipin_site_to_chan_array[(ii * n_sites) + zz]);
	    tcLog(EXTM_P_FILE,"\n");
            }
        }

    /* Need to set up DDP multisite mapping. 
     *   -Assumption is that pattern virtual channels are equal to 
     *     DDP physical channels.
     *   -.chanmap definitions in pattern are for site 1
     *   -Site 1 in pinpap matches site 1 definition in .chanmap
     *
     * Then we map remaining channels for each site
     */
    if(ExtmID==TM_EXTM_04)
    {
      ResetDigitalMap ();
      if (!ExtmMapDigitalPins ( pinmap_ptr, n_pins, n_instrs, n_sites, false ) )
	return (EXTM_FAULT);
      ExtmMapDigitalPins ( pinmap_ptr, n_pins, n_instrs, n_sites, true );
    }           // Digital mapping


  return(EXTM_PASS);
}

/* void extm_memcpy(unsigned char *dst, unsigned char *src, long len)
**
 */
void extm_memcpy(unsigned char *dst, unsigned char *src, signed int len)
    {
    unsigned int *l_dst;
    unsigned int *l_src;

    if ( (static_cast<unsigned int>(len) & 3) || (reinterpret_cast<uintptr_t>(dst) & 3) ||
         (reinterpret_cast<uintptr_t>(src) & 3) ) /* if anything is not lword */
        {
        if (dst > src)
            {
            src += (len - sizeof(unsigned char));
            dst += (len - sizeof(unsigned char));
            while (len > 0)
                {
                *dst-- = *src--;
                --len;
                }
            }
        else
            {
            while (len > 0)
                {
                *dst++ = *src++;
                --len;
                }
            }
        }
    else /* must be unsigned intS */
        {
        l_dst = (unsigned int*)dst;
        l_src = (unsigned int*)src;
        len /= sizeof(unsigned int);

        if (l_dst > l_src)
            {
            l_src += (len - 1);
            l_dst += (len - 1);
            while (len > 0)
                {
                *l_dst-- = *l_src--;
                --len;
                }
            }
        else
            {
            while (len > 0)
                {
                *l_dst++ = *l_src++;
                --len;
                }
            }
        }
    }

/*-h- intpin_to_ipin(unsigned short pin, unsigned short instr)
**
*/
int pin_to_ipin(unsigned short pin, unsigned short instr)
    {
    PINMAP_STRUCT *pinmap_ptr  = &extm_pinmap;
    unsigned short ipin;

    if(tc_debug_flag)
        tcLog(EXTM_P_FILE,"converting -- pin: %d (instr: %d)\n", pin, instr);

    if (!pinmap_ptr->data)
        {
        StiTraceForEnvision(" Error: no pinmap available",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
        return -1;
        }

    if (pin >= pinmap_ptr->n_pins || instr >= pinmap_ptr->n_instrs)
        {
        StiTraceForEnvision(" Error: converting pin to ipin",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
        return -1;
        }

    ipin = (pinmap_ptr->pin_instr_to_ipin_array + pinmap_ptr->n_instrs * pin)[instr];
    if(tc_debug_flag) 
        tcLog(EXTM_P_FILE,"  ==>  ipin: %d\n", ipin);
    
    return ipin;
    }

/* int ipin_to_chan(unsigned short ipin, unsigned int site)
**
*/
int ipin_to_chan(unsigned short ipin, unsigned int site)
    {
    PINMAP_STRUCT *pinmap_ptr  = &extm_pinmap;
    unsigned short chan;

    if(tc_debug_flag)
        tcLog(EXTM_P_FILE ,"converting -- ipin: %d (site: %d)\n", ipin, site);

    if (!pinmap_ptr->data)
        {
        StiTraceForEnvision("Error: no pinmap available",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
        return -1;
        }

    if ((ipin >= pinmap_ptr->n_pins) || (site < 1))
        {
        StiTraceForEnvision(" Error: converting ipin to chan",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
        return -1;
        }

    chan = (pinmap_ptr->ipin_site_to_chan_array + pinmap_ptr->n_sites * ipin)[site - 1];

    if(tc_debug_flag)
        tcLog(EXTM_P_FILE,"  ==>  chan: %d\n", chan);

    return chan;
    }

/* 
**
*/
int pin_to_chan_list(unsigned short pin, unsigned short *chan_list, unsigned short *n_chans, unsigned short tmid)
    {
    unsigned short ipin, chan;
    unsigned int site;
    PINMAP_STRUCT *pinmap_ptr  = &extm_pinmap;
    unsigned short res;

    res=tmid-TM_EXTM_01;
    if(tc_debug_flag)
        tcLog(EXTM_P_FILE,"single pin: %d\n", pin);

    *n_chans = 0;

    if(extm_resource_tbl[res]<0)
      {
	switch(extm_resource_tbl[res])
	  {
	  case -1:
            ipin = pin_to_ipin(pin, evOVI);
	    if(is_pinmap_null_or_err(ipin))
	      {
                  ipin = pin_to_ipin(pin, evVI16);
                  if(is_pinmap_null_or_err(ipin))
                  {
                      ipin = pin_to_ipin(pin, evVI16B);
                      if(is_pinmap_null_or_err(ipin))
                          ipin=pin_to_ipin(pin,evOVICBIT);
                  }
	      }
	    break;
	  case -2:
            ipin = pin_to_ipin(pin, evAWG);
	    if(is_pinmap_null_or_err(ipin))
                ipin = pin_to_ipin(pin, evDIG);
	    break;
	  case -3:
            ipin = pin_to_ipin(pin, evDDP);
	    if(is_pinmap_null_or_err(ipin))
                ipin = pin_to_ipin(pin, evCXHVDP);
	    break;
	  default:
            StiTraceForEnvision(" Error: converting pin to ipin",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
            return (EXTM_FAULT);
	    break;
	  }
      }
    else
        ipin = pin_to_ipin(pin, extm_resource_tbl[res]);
    if(tc_debug_flag)
        tcLog(EXTM_P_FILE,"  ipin: %d\n", ipin);

    if (is_pinmap_null_or_err(ipin))
        {
        StiTraceForEnvision(" Error: converting pin to chan list",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
        return (EXTM_FAULT);
        }
    if(tmid==TM_EXTM_04) /* Only get site 1 pin*/
      {
      chan = ipin_to_chan(ipin, 1);
      if(tc_debug_flag)
          tcLog(EXTM_P_FILE,"chan: %d\n", chan);
      if (is_pinmap_null_or_err(chan))
          {
          StiTraceForEnvision(" Error: converting pin to chan list",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
          *n_chans = 0;
          return (EXTM_FAULT);
          }
      else
          {
          if(tc_debug_flag)
              tcLog(EXTM_P_FILE,"adding chan %d to chan list\n", chan);
          add_chan_to_list(chan, chan_list, n_chans,0);
	  return(EXTM_PASS);
          }
      }

    for (site = 1; site <= EXTM_MAX_SITES; site++)
        {
        if (IS_ACTIVE_SITE(site))
            {
            if(tc_debug_flag)
                tcLog(EXTM_P_FILE,"site %d...\n", site);
            chan = ipin_to_chan(ipin, site);
            if(tc_debug_flag)
                tcLog(EXTM_P_FILE,"chan: %d\n", chan);
            if (is_pinmap_null_or_err(chan))
                {
                StiTraceForEnvision(" Error: converting pin to chan list",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
                *n_chans = 0;
                return (EXTM_FAULT);
                }
            else
                {
                if(tc_debug_flag)
                    tcLog(EXTM_P_FILE,"adding chan %d to chan list\n", chan);
                add_chan_to_list(chan, chan_list, n_chans,site-1);
                }
            }
        else
	  {
	    if(tc_debug_flag)
               tcLog(EXTM_P_FILE,"site not active\n");
	  }
        }

    return (EXTM_PASS);
    }

int get_num_sites(void)
{
	int sites = 0;
    
	for (int site = 1; site <= EXTM_MAX_SITES; site++)
        if (IS_ACTIVE_SITE(site)) sites++;

	return sites;
}

/* 
**
*/
int pin_list_to_chan_list(unsigned short *pin_list, unsigned short *chan_list, unsigned short *n_chans,unsigned short tmid)
    {
    unsigned short chan;
    unsigned short site;
    unsigned short pin_ct;
    unsigned short ipin_list[MAX_CHANS] = {0};
    unsigned short ii;
    PINMAP_STRUCT *pinmap_ptr  = &extm_pinmap;
    unsigned short res;

    res=tmid-TM_EXTM_01;
    *n_chans = 0;
    pin_ct = num_pins;

    /* first create ipin list */
    for(ii = 0; ii < pin_ct; ii++)
	{
        if(extm_resource_tbl[res]<0)
          {
	    switch(extm_resource_tbl[res])
	      {
	      case -1:
                ipin_list[ii] = pin_to_ipin(pin_list[ii], evOVI);
	        if(ipin_list[ii] >= PINMAP_BOUND_ERR)
		  {
                    ipin_list[ii] = pin_to_ipin(pin_list[ii], evVI16);
	            if(ipin_list[ii] >= PINMAP_BOUND_ERR)
                    {
                        ipin_list[ii] = pin_to_ipin(pin_list[ii], evVI16B);
                        if(ipin_list[ii] >= PINMAP_BOUND_ERR)
                            ipin_list[ii] = pin_to_ipin(pin_list[ii], evOVICBIT);
                    }
		  }
	        break;
	      case -2:
                ipin_list[ii] = pin_to_ipin(pin_list[ii], evAWG);
	        if(ipin_list[ii] >= PINMAP_BOUND_ERR)
                    ipin_list[ii] = pin_to_ipin(pin_list[ii], evDIG);
         	break;
	      case -3:
                ipin_list[ii] = pin_to_ipin(pin_list[ii], evDDP);
	        if(ipin_list[ii] >= PINMAP_BOUND_ERR)
                    ipin_list[ii] = pin_to_ipin(pin_list[ii], evCXHVDP);
	        break;
	      default:
                tcLog(EXTM_P_FILE,"Error converting pin to ipin!  Exiting.\n");
        StiTraceForEnvision("",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
                return (EXTM_FAULT);
	        break;
	      }
          }
        else
            ipin_list[ii] = pin_to_ipin(pin_list[ii], extm_resource_tbl[tmid - TM_EXTM_01]);

	if( is_pinmap_null_or_err(ipin_list[ii]))
	    {
            StiTraceForEnvision(" Error: converting pin_list to chan_list",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
	    return(EXTM_FAULT);
	    }
	}

    if(tmid==TM_EXTM_04)
      {
      for(ii = 0; ii < pin_ct; ii++ )
	  {
	  chan = ipin_to_chan(ipin_list[ii], 1);
          if(tc_debug_flag)
              tcLog(EXTM_P_FILE,"chan: %d\n", chan);
	  if( is_pinmap_null_or_err(chan))
	      {
              StiTraceForEnvision(" Error: converting pin_list to chan_list",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
              *n_chans = 0;
	      return(FALSE);
	      }
	  else
	      {
              if(tc_debug_flag)
                  tcLog(EXTM_P_FILE,"adding chan %d to chan list\n", chan);
      	      add_chan_to_list(chan, chan_list, n_chans,ii);
              }
	  }
      return(EXTM_PASS);
      }
    /* convert ipins into channels for each site */
    for(site = 1; site <= EXTM_MAX_SITES; site++)
	{
        if(tc_debug_flag)
            tcLog(EXTM_P_FILE,"site %d...", site);

	if( IS_ACTIVE_SITE(site) )
	    {
	    for(ii = 0; ii < pin_ct; ii++ )
		{
		chan = ipin_to_chan(ipin_list[ii], site);
                if(tc_debug_flag)
                    tcLog(EXTM_P_FILE,"chan: %d\n", chan);
		if( is_pinmap_null_or_err(chan))
		    {
                    StiTraceForEnvision(" Error: converting pin_list to chan_list",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
                    *n_chans = 0;
		    return(FALSE);
		    }
		else
		    {
                    if(tc_debug_flag)
                        tcLog(EXTM_P_FILE,"adding chan %d to chan list\n", chan);
		    add_chan_to_list(chan, chan_list, n_chans,(((site-1) * pin_ct) + ii));
                    }
		}
	    }
	
        else
	  {
	    if(tc_debug_flag)
            tcLog(EXTM_P_FILE,"not active\n");
	  }
        }
    return (EXTM_PASS);
    }

/* 
**
*/
int add_chan_to_list(unsigned short chan, unsigned short *chan_list, unsigned short *n_chans ,unsigned int output_idx)
    {
    unsigned short idx;

    for (idx = 0; idx < *n_chans; idx++)
        {
        if (chan_list[idx] == chan)
            {
			if(tc_debug_flag)
            tcLog(EXTM_P_FILE,"  chan %d already found on list\n", chan);
            return EXTM_PASS;  /* chan already on list, bail out */
            }
        }

    if (*n_chans < MAX_CHANS)  /* if space avail in list */
        {
        if(tc_debug_flag)
            tcLog(EXTM_P_FILE,"  adding chan %d as list[%d]\n", chan, *n_chans);
        chan_list[*n_chans] = chan;  /* add chan to list */
        chan_output_index[*n_chans] = output_idx;
        (*n_chans)++;
        return EXTM_PASS;
        }
    else
        {
        tcLog(EXTM_P_BTUP ,"  Error: list too small to add another chan!!!\n"); 
        return EXTM_FAULT;
        }
    }

/* set_active_sites(void)
**
** load active site data for cur head from TC into global active_sites struct
*/
void set_active_sites(void)
{
  short site;
  Ddp ddp;

  active_sites  = getLWdFrmAP();
    
  for(site=1; site<=num_sites; site++)
  {
    if (IS_ACTIVE_SITE(site))
      ddp.EnableSite(site);
  }
    
  for(site=1; site<=num_sites; site++)
  {
    if(!IS_ACTIVE_SITE(site))
      ddp.DisableSite(site);
  }
    
  return;
}



//******************************************************
//************END ROB'S CODE
//**********************************************************
/*-h- VOID pr (WORD flags, TEXT *format, ...)
 *
 *      WORD    flags       - print flags
 *      TEXT    *format     - print format string
 *      ...                 - optional print args
 *
 *      Pr prints to various output based on flags.  Flags may
 *		be or'd together.  Choices are:
 *
 *          P_PRT   - printf
 *          P_FILE  - log file
 *
 */

short extm_strpos 
    (
    const char *ps,
    const char *pp
    )
    {
    short ns, np;
    char *p, *q, *s;

    np = strlen (pp); 
    ns = strlen (ps);

    if (!np)
        return (0);
    for (s = (char *) ps; s - ps + np <= ns; ++s)
        if (*s == *pp)
            {
            for (q = s, p = (char *) pp; p - pp < np; ++p, ++q)
                if (*q != *p)
                    break;
            if (np <= p - pp)
                return (s - ps);
            }
    return (ns); 
    }  
char  *extm_strstr(const char *src, const char *tok)
    {
    int pos;
    /*if the src or tok is NULL, return NULL*/
    if (src == NULL || tok == NULL)    return NULL;

    /*find the first occurance position of tok in src*/
    pos = extm_strpos(src, tok);
    /*if pos = strlen(src), not found, return NULL*/
    if (pos == strlen(src))    return NULL;
    /*otherwise return the pointer to the position, note when pos = 0, it
    either means tok = "" or found at the beggining*/
    return (char *) src+pos;
    }


unsigned int extm_str_count(const char *src, const char *tok)
    {
    unsigned int num = 0;
    const char *temp = src;
    
    while ((temp = extm_strstr(temp, tok)) != NULL)
        {
        num++;
        temp = temp + strlen(tok);
        }
    return num;
    }
 
void (*extm_write_tcLog)(unsigned int, char *,...)=NULL;

void tcLog (unsigned int flags, const char *format, ...)
    { 

    char string[2048] = "";
    
    va_list     fap;
    unsigned int       fa[8];
    int index = 0;
    int i, num_arg=0;;
    char * ptr;

    for(ptr=(char *) format; *ptr; ptr++)
      {
	if(*ptr=='%')
	  num_arg++;
      }


    num_arg = num_arg  - 2*extm_str_count(format, "%%");
    if (num_arg > 8)    num_arg = 8; /*limit to 8 arguments*/

    va_start (fap, format);
    while (index < num_arg) 
        fa[index++] = va_arg(fap, unsigned int);
    for (; index < 8; index++)
        fa[index] = 0;
    va_end (fap);
 
    sprintf(string, format, fa[0], fa[1], fa[2], fa[3], fa[4], fa[5], fa[6], fa[7]);
	
    if(extm_write_tcLog==NULL)
      printf(string);
    else
      extm_write_tcLog(flags,string);



	}




static char string_buf[4][200];
static int sb_indx=0;

/* If the string was a constant, AP looks like:
 *   
 *     ap->   LWORD      0
 *            WORD       each byte contains length of string
 *                         i.e 0x0404  means 4 bytes
 *            CHAR       First Char of string
 *             .
 *             .
 *            CHAR       Last Char of string
 *            EXTM_EOAP  End of AP
 *
 * If string was a variable, AP looks like:
 *
 *    ap->    LWORD      Length of string
 *            PTR        pointer to string variable
 *            EXTM_EOAP  End of AP
 *
 */
char * get_string(void)
{
    char * buf;
    unsigned short /*maxlen,*/ len;
    unsigned char * ptr;

    ptr=(unsigned char *)getVptrFrmAP();
    if(ptr==NULL)
      { /*Constant in ap*/
        /* Get maxlen and len from ap */
        /*maxlen = * */ ap_ptr.bptr++;
        len = *ap_ptr.bptr++; 
        memcpy (&string_buf[sb_indx], ap_ptr.bptr, len );
        string_buf[sb_indx][len]='\0';
        ap_ptr.bptr += len;
        if(len&1)
	  ap_ptr.bptr++;
      }
    else
      {
        /* Get maxlen and len from ap */
        /*maxlen = * */ ptr++;
        len = *ptr++;
        memcpy(&string_buf[sb_indx], (char *)ptr, len); 
        string_buf[sb_indx][len]='\0';
      }

    buf=string_buf[sb_indx++];
//ma    printf("String=%s \n",buf);
    if(sb_indx==4)
      sb_indx=0;
    return(buf);
}

/***************************************************************************
 ***                                                                     ***
 ***                  General Diagnostics Dispatcher                     ***
 ***                                                                     ***
 ***************************************************************************/

int get_th_pwr(void)
{
/*	return values:
 *	-1 - TH was power-cycled 
 *  0 - TH is off 
 *  1 - TH is on and NOT power-cycled
 */
  int value;
  if (TC_SIM!=EXTM_TESTER_STATUS_HARDWARE)
    value=1;
  else
  {
	extm_check_power();
    value=DetectTHPowerCycle();
  }
//  printf("get_th_pwr called: %d returned\n",value);
  add_data_buffer(&value, sizeof(UINT),false);
  return(EXTM_PASS);
}

/* If we don't check for power off first, we get the last
 * state the DUT power was in when we powered the TH down.
 */
int get_dut_pwr(void)
{
/*	return values:
 *	-2 - DUT site was power-cycled
 *	-1 - TH was power-cycled 
 *  0 - TH or DUT is off 
 *  1 - DUT is on and NOT power-cycled
 *
 */
	int value;
	if (TC_SIM!=EXTM_TESTER_STATUS_HARDWARE)
	  value=1;
	else
	{
	  extm_check_power();
	  value=DetectTHPowerCycle(); //checking TH first
	  if (value==1)
	  {
		value=DetectDutPowerCycle();
		if (value==-1)
			value=-2; 
		if (value==1 && DutSiteReset==true)
		{
			DutSiteReset=false;
			value=-2;
		}
	  }
	}
//  printf("get_dut_pwr called: %d returned\n",value);
  add_data_buffer(&value, sizeof(UINT),false);
  return(EXTM_PASS);
}

int get_dut_pwr_for_env(void)
{
/*	return values:
 *  -1 - TH was power-cycled
 *  0 - TH or DUT is off 
 *  1 - DUT is on
 *
 */
	int value;
	if (TC_SIM!=EXTM_TESTER_STATUS_HARDWARE)
	  value=1;
	else   
	{
	 extm_check_power();
	  value=DetectTHPowerCycle(); //checking TH first
	  if (value==1)
	  {
		value=DetectDutPowerCycle();
		if (value==-1)
			value=1; 
	  }
	}

  add_data_buffer(&value, sizeof(UINT),false);
  return(EXTM_PASS);
}

/*************************************************************
 * extm_dut_eeprom_read_processAction ()
 *
 * This function processes the action packet sent by the function
 * dut_eeprom_read_eefct 
 * (defined in /vobs/ltx_sys/tc/fce/eefct_fg.cxx)
 *
 * History:
 *   July 30, 2008 - Albert Lee      - created
 *************************************************************/
int extm_dut_eeprom_read_processAction(void)
{
    StiFlashHeader eeProm, empty_eeProm;
    Sba sba;

    unsigned short *data;

    int i;
    UINT eeAddress = INV_EEPROM_DUT_MAIN;
    WORD mainOrAux = 0, readLength = 0, startAddress = 0;

    mainOrAux = getWdFrmAP();
    readLength = getWdFrmAP();
    startAddress = getWdFrmAP();

    data = (WORD *)malloc(sizeof(WORD) * readLength);
    memset (data, 0, sizeof(WORD) * readLength);

    if (mainOrAux == 1)
       eeAddress = INV_EEPROM_DUT_MAIN;
    else if (mainOrAux == 2)
    {
       eeAddress = INV_EEPROM_DUT_AUX;
    }

    ::ReadBlockEEProm (0, eeAddress, startAddress, (char*)data, readLength, 0);
    
    add_data_buffer (data, (readLength * sizeof (unsigned short)), false);

    /*********************************************************************/
    /* Since the user can read any length of data, the checksum could be */
    /* useless, so always return EXTM_PASS                               */
    /*********************************************************************/
    return(EXTM_PASS);
}

/*************************************************************
 * extm_dut_eeprom_write_processAction ()
 *
 * This function processes the action packet sent by the function
 * dut_eeprom_write_eefct 
 * (defined in /vobs/ltx_sys/tc/fce/eefct_fg.cxx)
 *
 * History:
 *   July 30, 2008 - Albert Lee      - created
 *************************************************************/
int extm_dut_eeprom_write_processAction(void)
{
    StiFlashHeader eeProm, empty_eeProm;
    Sba sba;
    WORD *returnData;
    WORD *writeData;
    int i;

    unsigned short data[1]={0};
    int status = 0;
    UINT eeAddress = INV_EEPROM_DUT_MAIN;
    WORD mainOrAux = 0, writeLength = 0, startAddress = 0;

    mainOrAux = getWdFrmAP();
    writeLength = getWdFrmAP();
    startAddress = getWdFrmAP();

    // add one element if using checksum
    writeData = (WORD *)malloc((writeLength) * sizeof(WORD));
    returnData = (WORD *)malloc((writeLength) * sizeof(WORD));

    for (i=0 ; i<writeLength ; i++)
    {
       writeData[i] = getWdFrmAP();
    }

    if (mainOrAux == 1)
       eeAddress = INV_EEPROM_DUT_MAIN;
    else if (mainOrAux == 2)
    {
       eeAddress = INV_EEPROM_DUT_AUX;
    }

    if (startAddress < (eeProm.GetHeaderSize() * sizeof (unsigned short)))
    {
       data[0] = 0x5555;
       add_data_buffer (data, 2, false);
       return(EXTM_PASS);
    }

    /*********************************************************************/
    /* Write the data, then read it back to make sure information was    */
    /* written ok.                                                       */
    /*********************************************************************/
    //  We do not have checksum so we don't have to add 1
    ::WriteBlockEEProm (0, eeAddress, startAddress, (char *)writeData, writeLength, 0);
    ::ReadBlockEEProm (0, eeAddress,  startAddress, (char *)returnData, writeLength, 0);
    
    status |= strncmp ((char*)writeData, (char *)returnData, writeLength * sizeof (WORD));

    data[0] = status;

    add_data_buffer (data, 2, false);

    return(EXTM_PASS);
}

/*************************************************************
 * pullStringsOffStack (char *parameter, WORD length) 
 *
 *    parameter - starting location of where to put the data
 *
 *    length    - the number of WORDS to pull off the stack
 *
 * This function is a utility function to pull data off the stack
 * and put it at location "parameter".
 *
 * History:
 *   July 30, 2008 - Albert Lee      - created
 *************************************************************/
void pullStringsOffStack (char *parameter, WORD length)
{
   WORD i;

   parameter[length] = 0;

   for (i=0 ; i<length ; i++)
   {
      parameter[i] = getWdFrmAP();
   }
}

/*************************************************************
 * extm_dut_eeprom_write_header_processAction ()
 *
 * This function processes the action packet sent by the function
 * dut_eeprom_write_header_eefct 
 * (defined in /vobs/ltx_sys/tc/fce/eefct_fg.cxx)
 *
 * History:
 *   July 30, 2008 - Albert Lee      - created
 *************************************************************/
int extm_dut_eeprom_write_header_processAction(void)
{
    StiFlashHeader eeProm, readBack_eeProm;
    Sba sba;
    char * returnData;
    int i, readLength, eeAdress; 
    char companyName[STRINGSIZE+1], partNumber[STRINGSIZE+1], boardVersion[VERSIONSIZE+1], boardRevision[VERSIONSIZE+1], serialNumber[STRINGSIZE+1], timeStamp[STAMPSIZE-VERSIONSIZE+1], serialAlpha[VERSIONSIZE+1];

    char readBack_companyName[STRINGSIZE+1], readBack_partNumber[STRINGSIZE+1], readBack_boardVersion[VERSIONSIZE+1], readBack_boardRevision[VERSIONSIZE+1], readBack_serialNumber[STRINGSIZE+1], readBack_timeStamp[STAMPSIZE-VERSIONSIZE+1], readBack_serialAlpha[VERSIONSIZE+1];

    unsigned short data[1]={1};
    int status = 0;
    WORD mainOrAux = 0, writeData = 0, startAddress = 0;

    mainOrAux = getWdFrmAP();

    /*****************************************************************/
    /* Pull the strings off the stack, set them in the header, and   */
    /* write the header.  Read the header information back to see if */
    /* it was written correctly                                      */
    /*****************************************************************/
    pullStringsOffStack (companyName, STRINGSIZE);
    pullStringsOffStack (partNumber, STRINGSIZE);
    pullStringsOffStack (boardVersion, VERSIONSIZE);
    pullStringsOffStack (boardRevision, VERSIONSIZE);
    pullStringsOffStack (serialNumber, STRINGSIZE);
    pullStringsOffStack (timeStamp, STAMPSIZE-VERSIONSIZE);
    pullStringsOffStack (serialAlpha, VERSIONSIZE);

    UINT eeAddress = INV_EEPROM_DUT_MAIN;
    if (mainOrAux == 2)
    {
       eeAddress = INV_EEPROM_DUT_AUX;
    }

    /**********************/
    /* Initialize strings */
    /**********************/
    readBack_companyName[STRINGSIZE] = 0;
    readBack_partNumber[STRINGSIZE] = 0;
    readBack_boardVersion[VERSIONSIZE] = 0;
    readBack_boardRevision[VERSIONSIZE] = 0;
    readBack_serialNumber[STRINGSIZE] = 0;
    readBack_timeStamp[STAMPSIZE-VERSIONSIZE] = 0;
    readBack_serialAlpha[VERSIONSIZE] = 0;


#if 0
/*****   DEBUG  */
    printf ("This is companyName: %s|\n", companyName);
    printf ("This is partNumber: %s|\n", partNumber);
    printf ("This is boardVersion: %s|\n", boardVersion);
    printf ("This is boardRevision: %s|\n", boardRevision);
    printf ("This is serialNumber: %s|\n", serialNumber);
    printf ("This is timeStamp: %s|\n", timeStamp);
    printf ("This is serialAlpha: %s|\n", serialAlpha);

#endif

    eeProm.SetCompany(companyName);
    eeProm.SetPartNumber(partNumber);
    eeProm.SetBoardVersion(boardVersion);
    eeProm.SetBoardRevision(boardRevision);
    eeProm.SetSerialNumber(serialNumber);
    eeProm.SetTimeStamp(timeStamp);
    eeProm.SetSerialAlpha(serialAlpha);

    sba.WriteEEPromHeader(0, eeProm, eeAddress, 0);
    sba.ReadEEPromHeader(0, readBack_eeProm, eeAddress, 0);
    
    strcpy (readBack_companyName, readBack_eeProm.GetCompany());
    strcpy (readBack_partNumber, readBack_eeProm.GetPartNumber());
    strcpy (readBack_boardVersion, readBack_eeProm.GetBoardVersion());
    strcpy (readBack_boardRevision, readBack_eeProm.GetBoardRevision());
    strcpy (readBack_serialNumber, readBack_eeProm.GetSerialNumber());
    strcpy (readBack_timeStamp, readBack_eeProm.GetTimeStamp());
    strcpy (readBack_serialAlpha, readBack_eeProm.GetSerialAlpha());

    readBack_companyName[STRINGSIZE] = 0;
    readBack_partNumber[STRINGSIZE] = 0;
    readBack_boardVersion[VERSIONSIZE] = 0;
    readBack_boardRevision[VERSIONSIZE] = 0;
    readBack_serialNumber[STRINGSIZE] = 0;
    readBack_timeStamp[STAMPSIZE-VERSIONSIZE] = 0;
    readBack_serialAlpha[VERSIONSIZE] = 0;

#if 0
/*****   DEBUG  */
    printf ("This is readBack_companyName: %s|\n", readBack_companyName);
    printf ("This is readBack_partNumber: %s|\n", readBack_partNumber);
    printf ("This is readBack_boardVersion: %s|\n", readBack_boardVersion);
    printf ("This is readBack_boardRevision: %s|\n", readBack_boardRevision);
    printf ("This is readBack_serialNumber: %s|\n", readBack_serialNumber);
    printf ("This is readBack_timeStamp: %s|\n", readBack_timeStamp);
    printf ("This is readBack_serialAlpha: %s|\n", readBack_serialAlpha);

#endif
    status |= strcmp(readBack_companyName, companyName);
    status |= strcmp(readBack_partNumber, partNumber);
    status |= strcmp(readBack_boardVersion, boardVersion);
    status |= strcmp(readBack_boardRevision, boardRevision);
    status |= strcmp(readBack_serialNumber, serialNumber);
    status |= strcmp(readBack_timeStamp, timeStamp);
    status |= strcmp(readBack_serialAlpha, serialAlpha);

    data[0] = status;

    add_data_buffer (data, 2, false);

    return(EXTM_PASS);
}

int get_dut_eeprom1(void)
{
    StiFlashHeader eeProm, empty_eeProm;;
    Sba sba;
    char* l;
    char * ptr;
    unsigned short data[16]={0};
    int i, len; 
    unsigned int ser_num, date;
    char buf[3];
	STISTATUS status;

	status = sba.ReadEEPromHeader(0, eeProm, INV_EEPROM_DUT_MAIN);
    
	if(status != STISTATUS_OK) {
      data[0]=65535;
      data[4]=0;
    } else {
        data[0]=0;
		len = 0;
	        ptr = strtok_r ((char * )eeProm.GetPartNumber(), " ", &l );
		if (ptr) len=strlen(ptr);				
		for (i=0;i<len;i++) { /* skip over prefix */
	    	if ('\n' == ptr[i]) break;	
	// for cx/ex parts throw away prefix "xyz-", for HF compatibility start part number
	// from the first charater
		if (ptr[i] == '-')
			data[0] = 0;
		else if (isdigit(ptr[i]) ) {
	        	data[0] *=10;
	        	data[0] += (unsigned short)ptr[i] - (unsigned short)'0';
	    	}
		}
	
		data[1]=0;
		len = 0;
        ptr = strtok_r ((char * )eeProm.GetBoardRevision(), " ", &l );
		if (ptr) len=strlen(ptr);
		if(len) {
			//printf("len=%d data=%d %d\n",len,ptr[0],ptr[1]);
	    	if ('\n' != ptr[0])
	        	data[1] = (unsigned short)ptr[0]<<8;
	    	if ((len>1) && ('\n' != ptr[1]))
	        	data[1] |= ((unsigned short)ptr[1])& 0xff;
            else
                data[1]&=0xff00;
			SWAP_2_BYTES( data[1]);
		}

		ser_num=0;
		len = 0;
		ptr = strtok_r ((char * )eeProm.GetSerialNumber(), " ", &l );
		if (ptr) len=strlen(ptr);
		for (i=0;i<len;i++) { /* Get Serial Number */
	    	if ('\n' == ptr[i]) break;
	    	if (isdigit(ptr[i]) ) {
	        	ser_num *= 10;
	        	ser_num += (unsigned int)ptr[i] - (unsigned int)'0';
	    	}
        }
		data[2] = (unsigned short)((ser_num>>16) & 0xffff);
		data[3] = (unsigned short) (ser_num & 0xffff);

		data[4]=0;
		len = 0;
		ptr = strtok_r ( (char * )eeProm.GetBoardVersion(), " ", &l );
		if (ptr) len=strlen(ptr);
		for (i=0;i<len;i++) {
		    if ('\n' == ptr[i]) break;
		    if (isdigit(ptr[i])) {
		        data[4] *= 10;
				data[4] += (unsigned short)ptr[i] - (unsigned short)'0';
	    	}
		}
	
		data[6]=0;
		len = 0;
		ptr = strtok_r ( (char * )eeProm.GetSerialAlpha(), " ", &l );
		if (ptr) len=strlen(ptr);
		for (i=0;i<len;i++) {
		    if ('\n' == ptr[i]) break;
			data[6] += (unsigned short)ptr[i];
		}
	
		date=0;
		len = 0;
		ptr = strtok_r ( (char*)eeProm.GetTimeStamp(), " ", &l);
		if (ptr) len=strlen(ptr);			
		for (i=0;i<len;i++) {
		    if ('\n' == ptr[i]) break;
		    if (isdigit(ptr[i])) {
        		date *= 10;
				date += (unsigned short)ptr[i] - (unsigned short)'0';
	   		}
		}
				
		data[8] = (unsigned short)((date>>16) & 0xffff);
		data[9] = (unsigned short) (date & 0xffff);

    }

    //printf("Part Number=%d\n",data[0]);
    strncpy(buf,(char *)&data[1],2);
    strcat(buf,"");    
    //printf("  Rev=%s\n",buf);
    //printf("  Serial num=%d\n",ser_num);
    //printf("  Var=%d\n",data[4]);
    add_data_buffer (data, 20, false);
	
	return(EXTM_PASS);
}

int get_dut_eeprom2(void)
{
    StiFlashHeader eeProm, empty_eeProm;;
    Sba sba;
    char* l;
    char * ptr;
    unsigned short data[16]={0};
    int i, len;
    unsigned int ser_num, date;
    char buf[3];

	
    if(sba.ReadEEPromHeader(0, eeProm, INV_EEPROM_DUT_AUX) !=STISTATUS_OK) {
		data[0]=65535;
      	data[4]=0;
    } else {
        data[0]=0;
		len = 0;
        ptr = strtok_r ((char * )eeProm.GetPartNumber(), " ", &l );
		if (ptr) len=strlen(ptr);
		for (i=0;i<len;i++) { /* skip over prefix */
			if ('\n' == ptr[i]) break;
	// for cx/ex parts throw away prefix "xyz-", for HF compatibility start part number
	// from the first charater
			if (ptr[i] == '-')
				data[0] = 0;
			else if (isdigit(ptr[i]) ) {
				data[0] *=10;
				data[0] += (unsigned short)ptr[i] - (unsigned short)'0';
	    	}
		}
	
		data[1]=0;
		len = 0;
        ptr = strtok_r ((char * )eeProm.GetBoardRevision(), " ", &l );
		if (ptr) len=strlen(ptr);
		if(len) {
	  		//printf("len=%d data=%d %d\n",len,ptr[0],ptr[1]);
	    	if ('\n' != ptr[0])
	        	data[1] = (unsigned short)ptr[0]<<8;
	    	if ((len>1) && ('\n' != ptr[1]))
	        	data[1] |= ((unsigned short)ptr[1])& 0xff;
            else
                data[1]&=0xff00;
			SWAP_2_BYTES( data[1]);

		}

		ser_num=0;
		len = 0;
		ptr = strtok_r ((char * )eeProm.GetSerialNumber(), " ", &l );
		if (ptr) len=strlen(ptr);
		for (i=0;i<len;i++) { /* Get Serial Number */
	    	if ('\n' == ptr[i]) break;
	    	if (isdigit(ptr[i]) )  {
		        ser_num *= 10;
	    	    ser_num += (unsigned int)ptr[i] - (unsigned int)'0';
	    	}
        }

		data[2] = (unsigned short)((ser_num>>16) & 0xffff);
		data[3] = (unsigned short) (ser_num & 0xffff);

		data[4]=0;
		len = 0;
		ptr = strtok_r ( (char * )eeProm.GetBoardVersion(), " ", &l );
		if (ptr) len=strlen(ptr);
		for (i=0;i<len;i++) {
		    if ('\n' == ptr[i]) break;
		    if (isdigit(ptr[i])) {
	        	data[4] *= 10;
				data[4] += (unsigned short)ptr[i] - (unsigned short)'0';
	    	}
		}
		
		data[6]=0;
		len = 0;
		ptr = strtok_r ( (char * )eeProm.GetSerialAlpha(), " ", &l );
		if (ptr) len=strlen(ptr);
		for (i=0;i<len;i++) {
		    if ('\n' == ptr[i]) break;
			data[6] += (unsigned short)ptr[i];
		}

		date=0;
		len = 0;
		ptr = strtok_r ( (char*)eeProm.GetTimeStamp(), " ", &l);
		if (ptr) len=strlen(ptr);			
		for (i=0;i<len;i++) {
		    if ('\n' == ptr[i]) break;
		    if (isdigit(ptr[i])) {
	        	date *= 10;
				date += (unsigned short)ptr[i] - (unsigned short)'0';
	    	}
		}
		data[8] = (unsigned short)((date>>16) & 0xffff);
		data[9] = (unsigned short) (date & 0xffff);
    }

    //printf("Part Number=%d\n",data[0]);
    strncpy(buf,(char *)&data[1],2);
    strcat(buf,"");    
    //printf("  Rev=%s\n",buf);
    //printf("  Serial num=%d\n",ser_num);
    //printf("  Var=%d\n",data[4]);
    add_data_buffer (data, 20, false);
	
 	return(EXTM_PASS);
}

int extm_check_power(void)
{

//////////
// return values of CheckForPowerCycle() and CheckForDutSitePowerCycle()
//	
//	-1 - on AND power-cycled
//	0 - off
//	1 - on and NOT power-cycled
//////////

 if (TC_SIM==EXTM_TESTER_STATUS_HARDWARE)
 {
  switch (DetectTHPowerCycle())
  {
  case -1:
	THPowerStatus=EXTM_POWER_CYCLED;
	break;
  case 0:
	THPowerStatus=EXTM_POWER_OFF;
	break;
  case 1:

	  //you can't recover from power-cycle condition

	/*

	if (THPowerStatus==EXTM_POWER_ON)
		THPowerStatus=EXTM_POWER_ON;

	*/
	break;
  default:
	  //it shouldn't be executed
	tcLog(EXTM_P_BTUP,"CX: Check Power: Check for power cycle - unexpected value.\n",head);
	THPowerStatus=EXTM_POWER_ON;
  }

  switch (DetectDutPowerCycle())
  {
  case -1:
	InitDutSite();
    DutSiteReset = true;
    DutSitePowerStatus=EXTM_POWER_ON;
//	DutSitePowerStatus=EXTM_POWER_CYCLED;
	break;
  case 0:
	DutSitePowerStatus=EXTM_POWER_OFF;
	break;
  case 1:
	DutSitePowerStatus=EXTM_POWER_ON;
	break;
  default:
	  //it shouldn't be executed
	tcLog(EXTM_P_BTUP,"CX: Check Power: Check for DutSite power cycle - unexpected value.\n",head);
	DutSitePowerStatus=EXTM_POWER_ON;
  }
 }
 return(EXTM_PASS);
}

static int do_global_opcodes(unsigned short);
static void do_cookies(void);
int extm_dummy()
{
  return(EXTM_PASS);
}
static EXTM_FPTR extm_sys_func[]=
{
    extm_gen_status,           /*EXTM_STATUS*/
    get_chan,                  /*EXTM_CHAN_WORD*/
    get_set,                   /*EXTM_CHAN_SET*/
    get_list_c,                /*EXTM_CHAN_LIST_C*/
    get_list_v,                /*EXTM_CHAN_LIST_V*/
    get_chan2,                 /*EXTM_CHAN_WORD_TWO*/
    get_set2,                  /*EXTM_CHAN_SET_TWO*/
    get_list_c2,               /*EXTM_CHAN_LIST_C_TWO*/
    get_list_v2,               /*EXTM_CHAN_LIST_V_TWO*/
    get_pin,                   /*EXTM_PIN==*/
    get_pinlist_c,             /*EXTM_PIN_LIST_C==++TMID*/
    get_pinlist_v,             /*EXTM_PIN_LIST_V==++*/
    get_pin2,                  /*EXTM_PIN_TWO==++*/
    get_pinlist2_c,            /*EXTM_PIN_LIST_C_TWO==++*/
    get_pinlist2_v,            /*EXTM_PIN_LIST_V_TWO==++*/
    extm_get_status_args,      /*EXTM_SWITCHES*/
    extm_get_inventory,        /*EXTM_GET_INVENTORY*/
    extm_gen_user_config,      /*EXTM_SEND_USER_CONFIG*/
    get_dut_pwr,               /*EXTM_READ_POWER_1*/
    get_th_pwr,                /*EXTM_READ_POWER_2*/
    get_dut_eeprom1,           /*EXTM_EXTM_READ_DUT_EEPROM_1*/
    get_dut_eeprom2,            /*EXTM_EXTM_READ_DUT_EEPROM_2*/
    extm_dummy,            /*EXTM_LOAD_PINNAME*/
    get_dut_pwr_for_env,        /*EXTM_READ_POWER_3*/
    extm_check_power,            /*EXTM_CHECK_POWER_OK*/
    extm_set_tip,	       /*EXTM_SET_TIP*/
    extm_clr_tip,	       /*EXTM_CLR_TIP*/
    extm_dut_eeprom_read_processAction,   /* EXTM_DUT_EEPROM_READ_PROCESS_ACTION */
    extm_dut_eeprom_write_processAction,   /* EXTM_DUT_EEPROM_WRITE_PROCESS_ACTION */
    extm_dut_eeprom_write_header_processAction,   /* EXTM_DUT_EEPROM_WRITE_HEADER_PROCESS_ACTION */
};

bool PredispStatus ()
{
  static bool bypassStatus = true;
 
  if (THPowerStatus==EXTM_POWER_CYCLED)
  {
    StiTraceForEnvision(" TH power was cycled.",STITRACE_INVENTORY,STITRACE_STATUS_ERROR);
    StiTraceForEnvision(" Restart tester required.",STITRACE_INVENTORY,STITRACE_STATUS_ERROR);
    return true;
  }

  if (THPowerStatus==EXTM_POWER_OFF)
  {
    StiTraceForEnvision(" TH power is OFF.",STITRACE_INVENTORY,STITRACE_STATUS_ERROR);
    StiTraceForEnvision(" Turn TH power on and restart tester.",STITRACE_INVENTORY,STITRACE_STATUS_ERROR);
    return true;
  }

  if (DutSitePowerStatus==EXTM_POWER_OFF)
  {
    StiTraceForEnvision(" DUT power is OFF.",STITRACE_INVENTORY,STITRACE_STATUS_ERROR);
    StiTraceForEnvision(" Turn DUT power on and proceed.",STITRACE_INVENTORY,STITRACE_STATUS_ERROR);
    return true;
  }

  if (DutSitePowerStatus==EXTM_POWER_CYCLED)
  {		
    InitDutSite();
    DutSiteReset = true;
    DutSitePowerStatus=EXTM_POWER_ON;
  }

  return false;
}

void PredispPower ()
{
  if (DutSitePowerStatus==EXTM_POWER_CYCLED)
  {		
    InitDutSite();
    DutSiteReset = true;
    DutSitePowerStatus=EXTM_POWER_ON;
  }
}

/**********************************************************************
 * int apdisp()
 *
 * This is function called by EXTM Tc driver to process an Action Packet.
 *
 * It receives a pointer to the first word in the packet which always contains
 * the length of the action packet (in 16-bit words).
 *
 * The action packet then contains one or more "function Packet opcos"
 * possibly followed by parameters.
 *
 * Typically, the first function packet will contain a chan, or list of
 * channels to which the AP applies. The second function packet typically
 * contains the actual function that is to be performed on those channels.
 *
 * The last function packet will contain an EOAP opcode (0x0001) and is used to
 * indicate the end of the packet.
 *
 * The global pointer, ap_ptr is initialized with the AP location when the
 * function is called and is used by all functions that take data out of the AP
 * so that it always points to the next piece in the AP.
 ******************************************************************/

extern "C" int apdisp(unsigned short * ap, unsigned short tmid)
{
    int sts =EXTM_PASS; 

    unsigned short /*ap_len,*/ cookie;
    unsigned short opcode;
    int i;

//---    printf ("DEBUG: Entering APDisp for EXTM%02d.\n", ExtmID-TM_EXTM_01+1);

    ap_tmid     = tmid; 
    ap_ptr.wptr = ap;
    /*ap_len    =*/ getWdFrmAP();
    opcode      = getWdFrmAP();
    using_pins = 0;
    using_pins2 = 0;

    if ( ! IsDriverValid ( ExtmID ) )
		if ( extm_reset_wrapper () == false )
		{
			StiTraceForEnvision("Unable to reinitialize the wrapper.",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
			StiTraceForEnvision("Restart tester required.",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
			return (EXTM_FAULT);
		}


    while( (sts==EXTM_PASS) && (opcode!=EXTM_EOAP) )
    {
        if(opcode<TM_MAX_GLOBAL_OP)
            sts=do_global_opcodes(opcode);
	else if(opcode < EXTM_LAST_OPCODE )
	{
			PredispPower(); // doing DutSiteReset flag ionit for th_pwr_sts
            sts=(*extm_sys_func[opcode-(EXTM_FIRST_OPCODE)])();
	}
        else if ( ( opcode>=StartOpcode ) && ( opcode < EndOpcode ) )
	{
		if ( PredispStatus () ) //power-cycle fault
			return (EXTM_FAULT);

	  sts=(*extm_func[opcode - StartOpcode] )();

	  LastFault = sts;

	  if ( sts == EXTM_FAULT )
	  {
	    if ( FaultStatus != EXTM_FAULT_STATUS_ACTIVE )
	      return (EXTM_PASS);
	  }
        }
        else
	{
	  tcLog(EXTM_P_BTUP,
			  "  Extm/extm_common.cpp   >>>>>>  No such opcode (%d) <%d - %d> found in this EXTM(%02d).\n", opcode, StartOpcode, EndOpcode, ExtmID-TM_EXTM_01+1);
	  StiTraceForEnvision("Unable to locate dispatcher for specified opcode.",STITRACE_WRAPPER_CX,STITRACE_STATUS_ERROR);
	  return(EXTM_FAULT);
	}

        opcode      = getWdFrmAP();
    }

    return (sts);
}

int do_global_opcodes(unsigned short opcode)
{
  int sts=EXTM_PASS;
  unsigned short head;

    switch(opcode)
    {
      case EXTM_EXEC_COOKIE:
        do_cookies();
        break;
      case EXTM_SET_ACTIVE_HEAD:
        head=getWdFrmAP();
	extm_activate_head(head);
        break;
      case EXTM_BAD_OPCODE:
      case EXTM_ASSIGN_HEAD:
      case EXTM_RPT_STS_BIG:
      case EXTM_RPT_STS_HUGE:
      case EXTM_LOAD_CODE:
      case EXTM_EXEC_CODE:
      case EXTM_SET_LINE_FREQ:
      case EXTM_SET_CTRL_NO:
      case EXTM_ALARM_CLEAR:
      case EXTM_ALARM_READ:
      case EXTM_ALARM_ENABLE:
      case EXTM_ALARM_DISABLE:
      case EXTM_ALARM_IGNORE:
      case EXTM_ALARM_UPGRADE:
      case EXTM_FAULT_DNGRADE:
      case EXTM_ALARM_SET:
      case EXTM_EV_CLEAR:
      case EXTM_EV_LIST_CLEAR:
      case EXTM_EV_PREPARE_TO:
      case EXTM_MX_CONN_LINE:
      case EXTM_MX_DSCON_LINE:
      case EXTM_MX_CONN_PIN:
      case EXTM_MX_DSCON_PIN:
      case EXTM_STORE_AP:
      case EXTM_STORE_STATE:
      case EXTM_RESTORE_STATE:
      case EXTM_XEQ_STORED_AP:
      case EXTM_SET_DEBUG_FLAG:
      case EXTM_ALLOT_SS:
      case EXTM_ALLOT_MEM:
      case EXTM_ALLOT_PINS:
      case EXTM_CONFIGURATION:
      case EXTM_CHAN_CONFIG:
      case EXTM_VALIDATE_CONFIG:
      case EXTM_IU_INVENTORY_FUNCTIONS:
      case EXTM_BASELINE_FUNCTIONS:
//ma        printf("Unsupported Global Opcode=%d\n",opcode);
        break;

      case EXTM_LOAD_PINMAP:
        extm_load_pinmap();
        break;
      case EXTM_ACTIVE_SITES:
        set_active_sites();
        break;
      default:
//ma        printf("AT do_global_opcodes default\n");
        sts=EXTM_FAULT;
        break;
        
    }
    return(sts);
}

void do_cookies(void)
{
    unsigned short cookie;

    cookie= getWdFrmAP();
    switch(cookie)
    {
      case EXTM_CK_REINITIALIZE:            /* reinitialize */
        extm_reinitialize_cookie();
	break;
      case EXTM_CK_BAD_COOKIE:      /* ill_opcode */
      case EXTM_CK_RPT_ROM_VERS:    /* rpt_rom_vers */
      case EXTM_CK_RPT_DRVR_VERS:   /* rpt_drvr_vers */
      case EXTM_CK_RPT_BLD_DATE:    /* rpt_bld_date */
      case EXTM_CK_EXIT_DRIVER:     /* exit_driver */
      case EXTM_CK_EV_RAM_CLEAR:    /* clr_events */
      case EXTM_CK_EV_ENABLE:       /* enb_event */
      case EXTM_CK_EV_DISABLE:      /* dis_event */
      case EXTM_CK_GATE_ON: /* gate_on */
      case EXTM_CK_GATE_OFF:/* gate_off */
      case EXTM_CK_TM_RD_ALARMS:    /* tm_rd_alarms */
      case EXTM_CK_ALARM_OPEN_ACK:  /* nop_opcode */
      case EXTM_CK_ALARM_CLOSE_ACK: /* nop_opcode */
      case EXTM_CK_FAIL_CLEAR:      /* nop_opcode */
      case EXTM_CK_RESTORE_TH_STATE:/* th_restore_state */
      case EXTM_CK_CLEAR_ALARMS:    /* clear_software_alarms */
      case EXTM_CK_RD_ALARMS_CHANNELS:      /* return alarms with offending channels */
      case EXTM_CK_CLR_ALL_ALARM_FLT:       /* clear_all_alarm_fault */
      case EXTM_CK_LAST_GLB_CKY:    /* nop_opcode */
      case EXTM_CK_MAX_GLB_CKY:     /* nop_opcode */
//ma        printf("Received cookie %d\n",cookie);
        break;
      default:
//ma        printf("Received Unknown cookie %d\n",cookie);
        break;
    }

}


WRAPPER_PTRS * wrapper_ptr;

extern "C" WRAPPER_PTRS * wrapper_init ( unsigned short tmid, 
					 char *extm_path, 
					 char *tester, 
					 unsigned int * abort_flag, 
					 unsigned short sim )
{
  if ( ExtmID != tmid )
  {
    tcLog(EXTM_P_BTUP,"EXTM FATAL ERROR: Invalid wrapper location. Expected: EXTM%2d, actual: EXTM%2d.\n", ExtmID, tmid );
    return NULL;
  }

  if ( TC_SIM == EXTM_TESTER_STATUS_NOT_READY )
  {
    if ( sim )
      TC_SIM = EXTM_TESTER_STATUS_EMULATOR;
    else
      TC_SIM = EXTM_TESTER_STATUS_HARDWARE;
  }
  else
  {
    if ( ! ( ( sim && TC_SIM == EXTM_TESTER_STATUS_EMULATOR ) || ( (!sim) && TC_SIM == EXTM_TESTER_STATUS_HARDWARE ) ) )
    {
      tcLog(EXTM_P_BTUP,"EXTM FATAL ERROR: Simulator flag doesn't match with other wrappers.\n");
      return NULL;
    }
  }
  strcpy(ltx_path, extm_path);
  tcLog(EXTM_P_FILE/*|EXTM_P_PRT*/,"        In extm_init; ltx_path = %s\n", ltx_path);

  strcpy(tester_name, tester);
  sprintf(tester_dir, "%s%s%s", ltx_path, "/testers/", tester_name);
  tcLog(EXTM_P_FILE ,"        In extm_init; tester_dir = %s\n", tester_dir);
  if ( !tester_init() )
      { 
      tcLog(EXTM_P_BTUP,"EXTM FATAL ERROR: No tester hardware was detected:\n");
      return NULL;
      }

  if (TC_SIM != EXTM_TESTER_STATUS_EMULATOR ) //emulator starts all wrappers later
  {
	if ( extm_init_wrapper () == false )
	    return NULL;
        else
            IncrementTMCount();
  }
  else
        IncrementTMCount();

  extm_abort_flag = abort_flag;

  wrapper_ptr = new WRAPPER_PTRS;

  wrapper_ptr->apdisp            = &apdisp;
  wrapper_ptr->get_data          = get_data;
  wrapper_ptr->init_data_buffer  = init_data_buff;
  wrapper_ptr->init_status       = extm_init_status; 
  return(wrapper_ptr);
}

/******************************************************************
  *    int  extm_gen_user_config(void)
  *
  * Function to parse EXTM_SEND_USER_CONFIG Action Packet call
  *
  ****************************************************************/

int extm_gen_user_config (void)
{
  int sts = EXTM_PASS;
  unsigned short  i;
  unsigned int num_boards=0,size;
  EXTM_BOARD_ENTRY  *board_info_array = NULL;
      
  num_boards = getLWdFrmAP();
      
  board_info_array = (EXTM_BOARD_ENTRY *)calloc ( num_boards, sizeof( EXTM_BOARD_ENTRY ) );

	//unsigned short dummy;
	//unsigned int ldummy;

  for (i=0; i<num_boards; i++)
  {
    board_info_array[i].crate=getWdFrmAP();
    board_info_array[i].slot=getWdFrmAP();
    board_info_array[i].pfx=getWdFrmAP();
    board_info_array[i].id=getWdFrmAP();
    board_info_array[i].var=getWdFrmAP();
    board_info_array[i].rev=getWdFrmAP(); 
	/*dummy =*/ getWdFrmAP(); //bank
	/*dummy =*/ getWdFrmAP(); //spare
    board_info_array[i].snum=getLWdFrmAP();
	/*ldummy =*/ getLWdFrmAP(); //hss
	/*ldummy =*/ getLWdFrmAP(); //hss offset
	/*ldummy =*/ getLWdFrmAP(); //spare 1
	/*ldummy =*/ getLWdFrmAP(); //spare 2
	/*ldummy =*/ getLWdFrmAP(); //spare 3
	/*ldummy =*/ getLWdFrmAP(); //spare 4
  }

  if ( TC_SIM == EXTM_TESTER_STATUS_EMULATOR )
  {
    sts = LoadEmulationList ( num_boards, board_info_array );
	if ( extm_init_wrapper () == false )
	{
		tcLog(EXTM_P_BTUP,"EXTM ERROR: Wrapper Initialization failed.\n");
                free (board_info_array);
	    return (EXTM_FAULT);
	}
  }
  
  free (board_info_array);

  if ( ! ConfigDriver (ExtmID) )
    return (EXTM_FAULT);

  return (sts);
}

/******************************************************************
 *    int  extm_get_inventory(void)
 *
 * Function to parse EXTM_GET_INVENTORY Action Packet call
 *
 ****************************************************************/

static void parse_eeprom_into_board_array(EXTM_BOARD_ENTRY&  board_array, StiFlashHeader& eeProm)
{
  const char *ptr;
  unsigned short  i,digits;
  char* l;

//	board_array.crate=CX_TESTHEAD;
//	board_array.slot=slot;
		
	ptr = strtok_r ( (char * )eeProm.GetBoardVersion(), " ", &l );
	if (ptr!=NULL)
		digits=strlen(ptr);
	else
		digits=0;
	board_array.var=0;
	for (i=0;i<digits;i++) /* Get 2-digit Version */
	{
	    if ('\n' == ptr[i]) break;
	    if (isdigit(ptr[i])) 
	    {
			board_array.var *= 10;
			board_array.var += (unsigned short)ptr[i] - (unsigned short)'0';
		 }
	}
	ptr = strtok_r ((char * )eeProm.GetPartNumber(), " ", &l );
	if (ptr!=NULL)
		digits=strlen(ptr);
	else
		digits=0;
	board_array.pfx=0;
	board_array.id=0;
	if (digits >=3)
	{
		for (i=0;i<3;i++) /* Get 3-digit prefix */
		{
		    if ('\n' == ptr[i]) break;
			if (isdigit(ptr[i]) )
			{
				board_array.pfx *= 10;
				board_array.pfx += (unsigned short)ptr[i] - (unsigned short)'0';
			}
		}
	}
	for (i=4;i<digits;i++) /*Get 4-digit ID */
	  {		
	    if ('\n' == ptr[i]) break;
	    if (isdigit(ptr[i]) ) 
	    {
			board_array.id *= 10;
			board_array.id += (unsigned short)ptr[i] - (unsigned short)'0';
		}
      }	
	ptr = strtok_r ((char * )eeProm.GetBoardRevision(), " ", &l );
	if (ptr!=NULL)
		digits=strlen(ptr);
	else
		digits=0;
	board_array.rev=0;
	for (i=0;i<digits;i++) /* Get 2 Character Rev */
	  {
	    if ('\n' == ptr[i]) break;
	    board_array.rev = (unsigned short)ptr[i]<<8;
	    board_array.rev |= (unsigned short)ptr[i+1];
		SWAP_2_BYTES(  board_array.rev);
	    i++;
	  }
	ptr = strtok_r ((char * )eeProm.GetSerialNumber(), " ", &l );
	if (ptr!=NULL)
		digits=strlen(ptr);
	else
		digits=0;
	board_array.snum=0;
	for (i=0;i<digits;i++) /* Get Serial Number */
	  {
	    if ('\n' == ptr[i]) break;
	    if (isdigit(ptr[i]) ) 
	      {
		board_array.snum *= 10;
		board_array.snum += (unsigned int)ptr[i] - (unsigned int)'0';
	      }
	  }
}

int extm_get_inventory (void)
{
	int sts = EXTM_PASS;
	unsigned short  i,digits;
	unsigned short  CX_CRATE=100,CX_TESTHEAD=101;
	unsigned int num_boards=0;
	EXTM_BOARD_ENTRY  *board_info_array = NULL;
	unsigned int * board_info = NULL;
	bool SIM=FALSE;
    char* l;

	UINT slot;
	const char *ptr;
	StiFlashHeader eeProm;
	StiFlashHeader empty_eeProm;
	StiFlashHeader flash;
	BOX_TYPE boxType ;
	TESTHEAD_SLOT_TYPE slotType;
	Sba sba;
	STEPREG boardId=0;
	/*char ovi_inv_buff[SIZE]; */


	board_info = (unsigned int *)malloc ( EXTM_MAX_BOARD_COUNT * sizeof( EXTM_BOARD_ENTRY ) + sizeof (unsigned int));
	board_info_array = (EXTM_BOARD_ENTRY *) &(board_info[1]);

	if (ExtmID != TM_EXTM_01)
	{
		board_info [0] = 0;
		add_data_buffer ( board_info, 0 * sizeof(EXTM_BOARD_ENTRY) + sizeof (unsigned int) );
		return (sts);
	}


	// Need local probe of hardware to fill board_info_array 
	// Crate 100 is CX_CRATE, Crate 101 is CX_TESTHEAD

	/* This is how we write to the dataviewer */
	/*sprintf(ovi_inv_buff, "TC_SIM %d\n",TC_SIM);
	write_to_tester(ovi_inv_buff);*/

	//if (TC_SIM) /* Sim switch passed from wrapper_init */
	//		SIM=TRUE;

	if (! StiIDriver::OemTesterPresent ())  
	{
		//sprintf(ovi_inv_buff, "TC_SIM %d, says we should be a tester,but
		//OEMTesterPresent is FALSE\n",TC_SIM);
		//write_to_tester(ovi_inv_buff);
		SIM=TRUE;
	}

	//	if (!SIM) /* Check all slots if a real tester */
	{
		for (slot = 0 ; slot < OEM_TOTAL_HSS_SLOTS ; slot++) 
		{
			slotType=GetBoardType(slot);

			if (slotType != TH_SLOT_EMPTY) /* We have a board lets read eeProm */
			{
				eeProm = empty_eeProm;
			
				if (SIM)
					eeProm=*(GetEmulatorBoardEEProm(slot));
				
				if (SIM || (sba.ReadEEPromHeader(slot, eeProm) == STISTATUS_OK)) 
				{
					board_info_array[num_boards].crate=CX_TESTHEAD;
					board_info_array[num_boards].slot=slot;

					parse_eeprom_into_board_array(board_info_array[num_boards], eeProm);

					num_boards++; 
				} /* End TH_SLOT INFO */
			} /* End if sba.eeprom OK */
			// If FX digital is present - lets check for FACFX
			const int firstTmbdSlot = 17;
			if (slot == firstTmbdSlot && slotType==TH_SLOT_TMBDFX && !SIM)
			{
				StiTmbdfx* tmbdfx = (StiTmbdfx*)GetIDriverPointer(TH_SLOT_TMBDFX);
				if (tmbdfx)
					if (tmbdfx->IsFacPresent(slot))
						if (tmbdfx->ReadRiderEEPromHeader(slot, eeProm,  TMBD_RIDER_FAC)== STISTATUS_OK)
						{
							board_info_array[num_boards].crate=68;
							board_info_array[num_boards].slot=slot;
							parse_eeprom_into_board_array(board_info_array[num_boards], eeProm);
							num_boards++;
						}
			}
		}
	}

        if (!SIM)
        {
           char charStatusNotUsed;
           short isThere = 0;

           const short* addr_list = get_instrument_gpib_addr_list();
           /* Do a serial poll on all GPIB devices found.  The serial poll will clear any SRQs on that device */
           for (int i=0 ; addr_list[i] != GPIB_ADDR_END ; i++)
           {
              int addr = addr_list[i];
              GpibDeviceListening (addr, &isThere);
              if (isThere)
                 GpibPollStatusRegister (addr, &charStatusNotUsed);

           }
        }

	/* Start BOX Inventory */	
	//if (!SIM) /*We have a TESTER  Check for all Boxes*/
	{
		for (slot = 0 ; slot < OEM_BOXES ; slot++)
		{
			boxType = GetBoxType(slot);

			switch (boxType)
			{
			case BOX_UNUSED1:
			case BOX_UNUSED2:
			case BOX_UNUSED3:
				if ( SIM )
					flash = *(GetEmulatorBoxFlash(slot));
				else
					if ( sba.ReadBoxFlashHeader(slot, flash) != STISTATUS_OK )
						break;	// boxType = BOX_EMPTY

				board_info_array[num_boards].crate=CX_CRATE;
				board_info_array[num_boards].slot=slot;
				board_info_array[num_boards].var=0;
				board_info_array[num_boards].pfx=0;
				board_info_array[num_boards].id=0;
				board_info_array[num_boards].rev=0;
				board_info_array[num_boards].snum=0;
				
				ptr = strtok_r ( (char * )flash.GetBoardVersion(), " ", &l );

				if (ptr!=NULL)
					digits=strlen(ptr);
				else
					digits=0;
				
				for (i=0;i<digits;i++) /* Get 2-digit Version */
				{
					if ('\n' == ptr[i]) break;
					if (isdigit(ptr[i])) 
					{
						board_info_array[num_boards].var *= 10;
						board_info_array[num_boards].var += (unsigned short)ptr[i] - (unsigned short)'0';
					}
				}
				
				ptr = strtok_r ((char * )flash.GetPartNumber(), " ", &l );

				if (ptr!=NULL)
					digits=strlen(ptr);
				else
					digits=0;

				for (i=0;i<3;i++) /* Get 3-digit prefix */
				{
					if ('\n' == ptr[i]) break;
					if (isdigit(ptr[i]) )
					{
						board_info_array[num_boards].pfx *= 10;
						board_info_array[num_boards].pfx += (unsigned short)ptr[i] - (unsigned short)'0';
					}
				}

				for (i=4;i<digits;i++) /*Get 4-digit ID */
				{
					if ('\n' == ptr[i]) break;
					if (isdigit(ptr[i]) ) 
					{
						board_info_array[num_boards].id *= 10;
						board_info_array[num_boards].id += (unsigned short)ptr[i] - (unsigned short)'0';
					}
				}

				ptr = strtok_r ((char * )flash.GetBoardRevision(), " ", &l );

				if (ptr!=NULL)
					digits=strlen(ptr);
				else
					digits=0;

				for (i=0;i<digits;i++) /* Get 2 Character Rev */
				{
					if ('\n' == ptr[i]) break;

				    board_info_array[num_boards].rev = (unsigned short)ptr[i]<<8;
					board_info_array[num_boards].rev |= (unsigned short)ptr[i+1];
					SWAP_2_BYTES(  board_info_array[num_boards].rev);

					i++;
				}

				ptr = strtok_r ((char * )flash.GetSerialNumber(), " ", &l );

				if (ptr!=NULL)
					digits=strlen(ptr);
				else
					digits=0;

				for (i=0;i<digits;i++) /* Get Serial Number */
				{
					if ('\n' == ptr[i]) break;
					if (isdigit(ptr[i]) ) 
					{
						board_info_array[num_boards].snum *= 10;
						board_info_array[num_boards].snum += (unsigned int)ptr[i] - (unsigned int)'0';
					}
				}
					
				num_boards++;
				break;

			case BOX_EMPTY:
			default:
				break;
				
			} /*End Case */
		} /*End for loop OEM_BOXES */
                
        // instantiate meter man for slot 24 - HP3458A
        StiMeterMan *pMeterManDriver = (StiMeterMan *) GetIDriverPointer(BOX_METERMAN);
        if( pMeterManDriver->FindDevice(24) == STISTATUS_OK) { // found HP3458A
                pMeterManDriver->BoxInit(24);
                if (pMeterManDriver->Is3458A(24) ) {
                        board_info_array[num_boards].crate=CX_CRATE;
                        board_info_array[num_boards].slot=24;
                        board_info_array[num_boards].rev=0x4141;
                        board_info_array[num_boards].snum=123456;
                        board_info_array[num_boards].pfx = 874;
                        board_info_array[num_boards].id = 5193;
                        board_info_array[num_boards].var = 0;
                        num_boards++;
                }
        }

	}	// End SIM	



	if ( sts == EXTM_PASS )    /* Send info back to TC */
	{
	/* Send back size of AP in bytes */   

		board_info [0] = num_boards;
		add_data_buffer ( board_info, num_boards * sizeof(EXTM_BOARD_ENTRY) + sizeof (unsigned int) );

	} else
		free (board_info_array);

	return (sts);
}




void dlog_checker(char * buf)
{
   char * ptr=NULL, **ptrptr;
   char  * ptr2;
   char* l;
   char* l1;
   unsigned int vTNum;
   unsigned int ulvMeas, ulvMax, ulvMin;
   double vMeas=0.0, vMin=0.0, vMax=0.0;
   int values=1;
   char *pTNum=NULL, *pName=NULL,*pMeas=NULL, *pUnits=NULL, *pFail=NULL,
        *pMin=NULL, *pMax=NULL, *pComment=NULL;
   int fail=0,hex_units=0;
   char temp[200];

   unsigned int type;

    ptrptr=&ptr;


    printf("--------------------------------------------------------------------------------------------------\n");
    printf("BUFF=%s\n",buf);
    /*If line doesn't start with number, don't dlog*/
    vTNum=strtoul(buf,ptrptr,10);
    if(!vTNum && (buf==ptr))
    {
        if (ta_write_to_tester && ta_connected)
            (*ta_write_to_tester)(buf);
        return;
    }
//Get Test Id
    pTNum=strtok_r(buf," \t", &l);

    if(!pTNum)
      {printf("2=%s\n",buf); return;}
    vTNum=strtoul(pTNum,ptrptr,10);
    {
      if(!vTNum && (pTNum==ptr))
        {printf("3=%s\n",buf);return;}
    }
    printf("Test num=%u ",vTNum);
//Get Test Name
    pName=strtok_r(NULL,"\t", &l);
    if(!pName)
      {printf("4=%s\n",buf); return;}

    printf("Test Name=%s ",pName);
//Get vMeas
    pMeas=strtok_r(NULL," \t", &l);
    if(!pMeas)
      {printf("5=%s\n",buf); return;}
    if(*pMeas=='*')
    {
	while(*pMeas++ == '*');
        /*Skip to F or vMin*/
        values=0;
        pFail=strtok_r(pMeas," \t", &l1);
        if(!pFail)
	  {printf("6=%s\n",buf);return;}
        if(*pFail=='F')
	{
            fail=1;
            pMin=strtok_r(NULL,"\t ", &l1);
	    if (!pMin)
	      {printf("7=%s\n",buf);return;}
        }
        else
            pMin=pFail;
        while(*pMin++ =='*');
        pMax=strtok_r(pMin,"\t ", &l1);
        if(!pMax)
	  {printf("8=%s\n",buf);return;}
        while(*pMax++=='*');
        pComment=strtok_r(pMax,"\t", &l1);
        if(!pComment)
	  {printf("9=%s\n",buf);return;}
	printf("NO VAL: meas=%s min=%s max=%s \n       comment=%s",pMeas,pMin,pMax,pComment);
    }
    else
    {
        //Get units
        pUnits=strtok_r(NULL,"\t", &l);
        if(!pUnits)
	  {printf("10=%s\n",buf);return;}
        pFail=strtok_r(NULL,"\t ", &l);
        if(!pFail)
	  {printf("11=%s\n",buf);return;}
 
        //See if F is there and also get vMin

        if(*pFail=='F')
	  {fail=1;pMin=strtok_r(NULL,"\t ", &l);if(!pMin) {printf("%s\n",buf);return;}}
        else
           pMin=pFail;

        //Get vMax
        pMax=strtok_r(NULL,"\t ", &l);
        if(!pMax)
	  {printf("12=%s\n",buf);return;}
        //Get comment
        pComment=strtok_r(NULL,"\t", &l);
        if(!pComment)
	  {printf("13=%s\n",buf);return;}
	printf("YES VAL: units=%s meas=%s min=%s max=%s \n       comment=%s",pUnits,pMeas,pMin,pMax,pComment);
    }

//===============================================================
//PROCESS DATA
//================================================================

//----Get Test number
    if(!pTNum)
      vTNum=0;
    vTNum=strtoul(pTNum,ptrptr,10);

//----Get vMeas
    if(!pMeas)
    {
        printf("Error with pMeas, send to dataviewer\n");
        //return;
    }
    if(!values)
    {
        if(fail)
        {
            vMeas=1;
            vMin=0;
            vMax=0;
        }
        else
        {
            vMeas=1;
            vMin=0;
            vMax=2;
        }
    }
    else if(!pUnits || !pMeas || !pMin || !pMax)
    {
        printf("Error with pointer, send to dataviewer\n");
        //return;
    }
    else
    {
        if(!strcmp(pUnits,"HEX16"))
        {
            hex_units=1;
            vMeas=strtoul(pMeas,ptrptr,16);
            if(!vMeas &&(pMeas==ptr))
	    {
                printf("Error with pMeas hex value, send to dataviewer\n");
                //return;
	    }
            vMin=strtoul(pMin,ptrptr,16);
            if(!vMin &&(pMin==ptr))
	    {
                if(fail)
                    vMin=vMeas+1;
                else
                    vMin=vMeas-1;
	    }
            vMax=strtoul(pMax,ptrptr,16);
            if(!vMax &&(pMax==ptr))
	    {
                if(fail)
                    vMax=vMeas-1;
                else
                    vMax=vMeas+1;
	    }
        }
        else if(!strcmp(pUnits,"INT"))
        {
            hex_units=2;
            vMeas=strtoul(pMeas,ptrptr,10);
            if(!vMeas &&(pMeas==ptr))
	    {
                printf("Error with pMeas hex value, send to dataviewer\n");
                //return;
	    }
            printf("In INT; pMeas=%s VMeas=%f ",pMeas, vMeas);  //SPR 161389
            vMin=strtoul(pMin,ptrptr,10);
            if(!vMin &&(pMin==ptr))
	    {
                if(fail)
                    vMin=vMeas+1;
                else
                    vMin=vMeas-1;
	    }
            printf(" pMin=%s VMin=%f ",pMin, vMin);   //SPR 161389
            vMax=strtoul(pMax,ptrptr,10);
            printf(" pMax=%s VMax=%f ",pMax, vMax);   //SPR 161389
            if(!vMax &&(pMax==ptr))
	    {
                if(fail)
                    vMax=vMeas-1;
                else
                    vMax=vMeas+1;
	    }
        }
        else
	{
            vMeas=strtod(pMeas,NULL);
            vMin=strtod(pMin,NULL);
            vMax=strtod(pMax,NULL);
        }
    }
    if(pUnits)
    {
        strcpy(temp,"=");
        strcat(temp,pUnits);
        ptr=temp;
    }
    else
      ptr=NULL;

    if(pName)
      {
	ptr2=strstr(pName,"         ");
        if(ptr2)
	  *ptr2='\0';
      }
    if(pComment)
      {
	ptr2=strstr(pComment,"         ");
        if(ptr2)
	  *ptr2='\0';
      }

    if(!hex_units && values)
      {
        type=TM_DOUBLE;
        (*extm_write_tv_parametric)(type,&vMeas, &vMax, &vMin, ptr, pName,pComment,&vTNum);
      }
    else
      {
      type=TM_INTEGER;
      ulvMeas=(unsigned int)vMeas;
      ulvMin=(unsigned int)vMin;
      ulvMax=(unsigned int)vMax;      
    (*extm_write_tv_parametric)(type,&ulvMeas, &ulvMax, &ulvMin, ptr, pName,pComment,&vTNum);
      }

 
}

static unsigned int convert_to_long(double value)
{
	double epsilon = 0.005;
	if (value<0)
		epsilon=-0.005;
	return (unsigned int)(value+epsilon);
}

extern "C" void extm_write_dlog (double val, double hiVal, double loVal,
                                       const char * pUnits, const char * pInstrument, const char * pComment,
                                       unsigned int pTestID)
{
   unsigned int ulvMeas, ulvMax, ulvMin;
   unsigned int type = TM_DOUBLE;	// Incase pUnits is null.
   double epsilon = 0.005;
   char temp[200];
   char * ptr=NULL;
   if (!extm_write_tv_parametric)
	   return;
	pthread_setcanceltype(PTHREAD_CANCEL_DEFERRED, NULL);
   if (pUnits!=NULL)
   {
	   if(!strcmp(pUnits,"HEX16"))
	   {
		   ulvMeas = convert_to_long(val);
           ulvMax = convert_to_long(hiVal);
		   ulvMin = convert_to_long(loVal);
		   type=TM_INTEGER;
	   }
	   else if(!strcmp(pUnits,"HEX32"))
	   {
		   ulvMeas = convert_to_long(val);
           ulvMax = convert_to_long(hiVal);
		   ulvMin = convert_to_long(loVal);
		   type=TM_INTEGER;
	   }
	   else if(!strcmp(pUnits,"INT"))
	   {
		   ulvMeas = convert_to_long(val);
           ulvMax = convert_to_long(hiVal);
		   ulvMin = convert_to_long(loVal);
		   type=TM_INTEGER;
	   }
	   else if(!strcmp(pUnits,"BOOL"))
	   {
		   ulvMeas = convert_to_long(val);
           ulvMax = convert_to_long(hiVal);
		   ulvMin = convert_to_long(loVal);
		   type=TM_INTEGER;
	   }
	   else
		   type=TM_DOUBLE;

      strcpy(temp,"=");
      strcat(temp,pUnits);
      ptr=temp;
   }
    else
      ptr=NULL;
	
   if (type==TM_INTEGER)
	   ptr=NULL;

	if (type==TM_DOUBLE)
        (*extm_write_tv_parametric)(type,&val, &hiVal, &loVal, ptr, (char *)pInstrument,(char *)pComment,&pTestID);  
	if (type==TM_INTEGER)
		(*extm_write_tv_parametric)(type,&ulvMeas, &ulvMax, &ulvMin, ptr, (char *)pInstrument,(char *)pComment,&pTestID);  
	pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL); 
}


/* instrument GPIB addresses */
static const short instrument_gpib_addr_list[] =
{
    GPIB_ADDR_SMA_1,
    GPIB_ADDR_SMA_2, /* GPIB_ADDR_RF_URV5_METER */
    GPIB_ADDR_RF_SMIQ_SMATE_1,
    GPIB_ADDR_RF_SMIQ_SMATE_2,
    GPIB_ADDR_RF_SMIQ_SMATE_3,
    GPIB_ADDR_RF_SMIQ_SMATE_4,
    GPIB_ADDR_RF_SMIQ_SMATE_5,
    GPIB_ADDR_LOW_JITTER_GEN,
    GPIB_ADDR_DVM_3458A,
    GPIB_ADDR_DVM_DC34401A,
    GPIB_ADDR_NRVD_PWR_METER,
    GPIB_ADDR_END
};

const short* get_instrument_gpib_addr_list()
{
    return instrument_gpib_addr_list;
}

size_t get_instrument_gpib_addr_list_size()
{
    return sizeof(instrument_gpib_addr_list)/sizeof(instrument_gpib_addr_list[0])-1;
}
