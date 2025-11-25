/******************************************************************************
 *             Copyright 2000, LTX Corporation, Westwood, MA
 */

static const char sccsidname   [] = "@(#) \n@(#)DDP Status Display - extm_ddp_status.cpp\n";
static const char sccsidversion[] = "@(#)\tVersion: 1.4\n";
static const char sccsiddate   [] = "@(#)\tLast Modified: 08/23/02\n@(#) ";

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#include "extm_opcodes.h"
#include "extm_tm_types.h"

#include "MSVSDefs.h"

#include "sti.h"
#include "ddp_ops.h"
#include "extm_wrappers.h"
#include "extm_ddp_wrapper.h"
#include "extm_common.h"
#include "Ddp/Ddp.h"
#include "Ddp/DdpVCDExport.h"
#include "Ddp/DdpPinList.h"
#include "SystemInit.h"

#define DEBUG_CODE( c ) c

#define DDP_DO_CHANNELS   0x0001
#define DDP_DO_RUN        0x0002
#define DDP_DO_HRAM       0x0004

#define DDP_DO_RAILS      0x0010
#define DDP_DO_TSETS      0x0020
#define DDP_DO_RELAYS     0x0040
#define DDP_DO_TMU        0x0080
#define DDP_DO_PMU        0x0100

#define DDP_CHAN_DO_SLOTS 0x0200
#define DDP_CHAN_DO_MAPS  0x0400

#define DDP_DO_HRAM_SETUP 0x0800
#define DDP_DO_WAVEFORM   0x1000
#define DDP_DO_DTMU_PAGE   0x2000

#define DDP_ALL_CHAN_INFO_MASK (DDP_DO_RAILS|DDP_DO_TSETS|DDP_DO_RELAYS|DDP_DO_TMU|DDP_DO_PMU)

static unsigned long ddp_request=0;
static int active_slots[21];
static int num_active_slots;
static int active_slots_index;

static char channel_maps[2000];
static int num_chan_maps;
static int chan_map_index;

static char hram_maps[2000];
static int num_hram_maps;
static int hram_map_index;
static int HramStart;
static int HramCount;

static char hs_at[100];
static long hs_at_offset;
static DDP_HRAM_STORAGE_MODE hs_capture;
static DDP_HRAM_STORE_TYPE hs_record;
static DDP_HRAM_DATA_MODE hs_store;
static bool hs_trigger_cycle;

static char wave_vcd_file_name[256];
static char wave_sav_file_name[256];
static bool wave_create_layout = false;
static int wave_length;
static ULONG wave_site_mask;

int extm_waveform_hram_setup()
{
  Ddp ddp;
  STISTATUS sts;

  sts = ddp.HRAMSetup (hs_capture, hs_store, hs_record);

  if (STISTATUS_OK == sts) {
    if (hs_trigger_cycle)
      sts = ddp.HRAMTriggerCycle (atoi(hs_at));
    else
      sts = ddp.HRAMTriggerVector (hs_at, hs_at_offset);
  }

  if (sts == STISTATUS_OK)
    return (EXTM_PASS);
  else
    return (EXTM_FAULT);
}
        
int extm_waveform_show(const char* file_name, bool createLayout = true, const char *layoutFile = NULL, 
		       int waveLength = 1024, ULONG siteMask = 1)
{
    const char viewerPath[] = "%s/cx/tools/wv/gtkwave";
    const char fileListPath[] = "/tmp/.cxwave_files";
    const char viewerName[] = "gtkwave";
    char *extm_dir = NULL;
    char inv_dir[256] = "";
    char *viewerEnvPath;
    char viewerFileName[256] = "";
    char vcdFileName[256] = "";
    char savFileName[256] = "";
    bool haveLayout;
    
    const char defaultFileName[] = "/tmp/ddp_waveform.svcd";

    pid_t viewerPID;

    char *fileExtPos;
  
    if (file_name) {
	strncpy(vcdFileName, file_name, 250);
	vcdFileName[250]='\0';
	if (!strstr(vcdFileName, ".svcd")) {
	    strcat(vcdFileName, ".svcd");
	}
    }
    else {
	strcpy(vcdFileName, defaultFileName);
    }
  
    FILE *aFile;
    FILE *lFile;
    
    bool vcdExists = true;
    bool savExists = true;
    
    char msg[100];
    aFile = fopen (vcdFileName, "r");
    if (aFile == NULL)
	vcdExists = false;
    else
	fclose(aFile);

    aFile = fopen (vcdFileName, "w");
    if (aFile == NULL) {
	sprintf(msg, "Can not write to waveform data file %s", vcdFileName);
	StiTraceForEnvision (msg , STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	return (EXTM_FAULT);
  }
    else
    fclose(aFile);

    if (layoutFile && layoutFile[0])
	strcpy(savFileName, layoutFile);
    else {
	if (createLayout) {
	    strcpy(savFileName, vcdFileName);
	    fileExtPos = strstr(savFileName, ".svcd");
	    strcpy(fileExtPos, ".sav");
	}
	else
	    savFileName[0]='\0';
    }
    
    if (createLayout) {
	aFile = fopen (savFileName, "r");
	if (aFile == NULL)
	    savExists = false;
	else
	    fclose(aFile);
    }

    if (0 == siteMask) {
	// let's find the first enabled site
	for (int i = 1; i <= VPinMap::MaxSite(); i++) {
	    if (VPinMap::IsSiteEnabled(i)) {
		siteMask = 1 << (i-1);
		break;
	    }
	}
    }

    if (STISTATUS_OK == DdpPrintVCDWaveforms(waveLength, siteMask, vcdFileName, createLayout, savFileName)) {
	if (access(vcdFileName, R_OK)) {
	    // .vcd file was not created, or have permission issues
	    char msg[100];
	    sprintf(msg, "Can not access waveform data (file %s)", vcdFileName);
	    StiTraceForEnvision (msg , STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	    return (EXTM_FAULT);
	}

	if (!vcdExists) // vcd file did not exist, we have just created it
	    chmod(vcdFileName, S_IWUSR | S_IWGRP | S_IWOTH | S_IRUSR | S_IRGRP | S_IROTH);
	
	haveLayout = savFileName[0] && !access(savFileName, R_OK);
	
	if (haveLayout && !savExists)
	    chmod(savFileName, S_IWUSR | S_IWGRP | S_IWOTH | S_IRUSR | S_IRGRP | S_IROTH);

	aFile = fopen (fileListPath, "w");
	if (aFile != NULL) {
	    fprintf(aFile, "%s\n", vcdFileName);
	    if (haveLayout) 
		fprintf(aFile, "%s\n", savFileName);
	    else
		fprintf(aFile, "%s\n", "");

	    //	    EnvisionGetInventoryDir(inv_dir);
	    //	    fprintf(aFile, "%s\n", inv_dir);
	    fclose(aFile);
	    chmod(fileListPath, S_IRWXU | S_IRWXG | S_IRWXO);
      
	    return (EXTM_PASS);
	}
	else {
	    StiTraceForEnvision ("Can not create waveviewer launch file." , STITRACE_WRAPPER_DDP, STITRACE_STATUS_ERROR );
	    return (EXTM_FAULT);
	}
    }
    else
	return (EXTM_FAULT);
}

int strpos(char * buff, char c)
{
  int i,count=0,done=0;

  while(!done)
    {
      if(buff[count]==c)
	return(count);
      else if(buff[count]=='\0')
	return(-1);
      else
        count++;
    }
    return -1;
}

int read_site_list(char *buff, ULONG& site_mask)
{
    int start_offset = 0;
    bool is_quoted = false;
    bool done = false;
    char *stop_char;
    ULONG site1, site2;
    ULONG local_site_mask = 0;

    while(buff[start_offset] && isspace(buff[start_offset]) && start_offset++);

    if (!buff[start_offset])
	return start_offset;

    if (buff[start_offset] == '\"') {
	start_offset++;
	is_quoted = true;
    }

    while (!done) {
	site1 = strtoul(&buff[start_offset], &stop_char, 10);
	if (site1 && site1 <= MAX_SITES) {
	    local_site_mask |= (1 << (site1-1));
	}

	switch (*stop_char) {
	case ',': 
	    start_offset += stop_char - (&buff[start_offset]);
	    start_offset++;
	    site1 = 0;
	    break;

	case '.':
	    start_offset += stop_char - (&buff[start_offset]);
	    start_offset++;
	    if (buff[start_offset] == '.') {
		while(buff[start_offset] && buff[start_offset] == '.' && start_offset++);

		site2 = strtoul(&buff[start_offset], &stop_char, 10);
		if (site2) {
		    if (site2>site1) {
			for (ULONG i = site1+1; i <= site2 && i<=MAX_SITES; i++)
			    local_site_mask |= (1 << (i-1));
		    }
		    site1 = 0;
		    site2 = 0;
		}
		else {
		    done = true;
		}		
	    }
	    else
		site1 = 0;
	    break;

	case '\"':
	    start_offset += stop_char - (&buff[start_offset]);
	    if (is_quoted)
		start_offset++;
	    done = true;
	    break;

	default: 
	    start_offset += stop_char - (&buff[start_offset]);
	    done = true;
	}

    }

    if (local_site_mask > 0)
	site_mask = local_site_mask;
    return start_offset;
}

void extm_init_status(void)
{
}

int extm_get_status_args(void)
{
  char arg_buff[1000];
  char file_name_buff[1000];
  int ab_indx;
  int i, pos, s, q;
  BOOL done=0, finished=0;
  unsigned short temp;

  /* Fill argument buffer from action packet*/
  for(ab_indx=0; ab_indx<1000 && done==0; ab_indx+=2)
      {
      temp=getWdFrmAP();
      *((unsigned short *)&arg_buff[ab_indx])=temp;
      if(!(temp&0xff00) || !(temp&0xff))
	  done=1;
      }
    tcLog(EXTM_P_FILE|EXTM_P_PRT,"args=%s\n",arg_buff);

    /*Set up for start of argument buffer*/
    ab_indx=0;

    while(!finished)
    {
        while(1)/*Find next arg (-arg) or end of arg_buff)*/
	{
	  if(arg_buff[ab_indx]=='-')
	    {ab_indx++;break;}
	  else if(arg_buff[ab_indx]=='\0')
	    {finished=1;break;}
          else
	    ab_indx++;
	}
	if(finished)/* All done*/
	  continue;
        else if(!strncmp(&arg_buff[ab_indx],"run",3))
        {
	    ab_indx+=3;
	    ddp_request|=DDP_DO_RUN;
	    finished=1;
        }
        else if(!strncmp(&arg_buff[ab_indx],"hram",4))
        {
	    ab_indx+=4;
	    ddp_request|=DDP_DO_HRAM;
	    HramStart=0;
	    HramCount=1;
	    hram_map_index=0;
	    num_hram_maps=0;
        }
        else if(!strncmp(&arg_buff[ab_indx],"ch",2))
	{
	    ab_indx+=2;

	    /*Set all slots to inactive (-1)*/
	    /* They will get filled in with "slot" parameter*/

            for(i=0;i<21;i++)
                active_slots[i]=-1;

	    /*Initialize number of channel maps to zero */
	    /*and buffer index to start of buffer*/

            chan_map_index=0;
            num_chan_maps=0;

	    /* Turn on DO_CHANNELS flag */
	    /* Turn off all other channel related request flags*/
	    /* They will be set later on when arguments are processed */

	    ddp_request|=DDP_DO_CHANNELS;
	    ddp_request&=~(DDP_ALL_CHAN_INFO_MASK);

	    /* Reset slot/map flags */
	      ddp_request&=~(DDP_CHAN_DO_SLOTS | DDP_CHAN_DO_MAPS);

	    /*Index into active_slots array*/
            active_slots_index=0;
	    num_active_slots=0;

	}
        else if(!strncmp(&arg_buff[ab_indx],"slot",4))
        {
  	    ab_indx+=4;
	    done=0;
	    while(!done)
            {
	        if(arg_buff[ab_indx]=='"')/*Get pin map*/
	        {
		    ab_indx++;
		    /*Find terminating quote*/
		    pos=strpos(&arg_buff[ab_indx],'"');
		    if(pos!=-1 && pos!=0)
		    {
		        /*Cannot mix channels and maps, so if SLOTS
		         * allready detected, skip over any maps*/
		        if(ddp_request & DDP_CHAN_DO_MAPS)
			    ab_indx+=pos;
                        else
                        {
			    ddp_request|=DDP_CHAN_DO_MAPS;
			    if (isdigit(arg_buff[ab_indx]))
			      channel_maps[chan_map_index++]='~';
                            strncpy(&channel_maps[chan_map_index],&arg_buff[ab_indx],pos);
		            ab_indx+=pos;
		            num_chan_maps++;
		            chan_map_index+=pos;
		            channel_maps[chan_map_index++]='\0';
		        }
		    }
		}
	        else if(isdigit(arg_buff[ab_indx]))/*Get slot number*/
                {
                    active_slots[active_slots_index] = arg_buff[ab_indx++] -'0';
                    while(isdigit(arg_buff[ab_indx++]))
	            {
	                active_slots[active_slots_index]*=10;
	                active_slots[active_slots_index]+=arg_buff[ab_indx-1]-'0';
	            }
		    /* If allready doing maps, throw slot info away*/
		    if(ddp_request & DDP_CHAN_DO_MAPS)
		        active_slots[active_slots_index]=-1;
                    else
                    {
	                active_slots_index++;
			num_active_slots++;
			ddp_request|=DDP_CHAN_DO_SLOTS;
		    }
	        }
	        else if( (arg_buff[ab_indx]=='-') || (arg_buff[ab_indx]=='\0'))/*End of -slot arg*/
	            done=1;
	        else/*Skip over all other chars*/
                    ab_indx++;
	    }
	    if(!(ddp_request & (DDP_CHAN_DO_SLOTS|DDP_CHAN_DO_MAPS)))/*no maps or slots means do all slots*/
	    {
	      q = 0;

	      for ( s = 0; s < OEM_TESTHEAD_SLOTS; s++ )
	      {
		if ( ( GetBoardType (s) == TH_SLOT_DPC ) || ( GetBoardType (s) == TH_SLOT_DPC2) )
		{
		  active_slots[q] = s;
		  q++;
		}
	      }

	      active_slots[q]=-1;
	      num_active_slots=q;
            }
        }
        else if(!strncmp(&arg_buff[ab_indx],"rails",5))
        {
	    ab_indx+=5;
	    if(ddp_request&DDP_DO_CHANNELS)
	        ddp_request|=DDP_DO_RAILS;
	    /*If channels have not been requested, ignore */
        }
        else if(!strncmp(&arg_buff[ab_indx],"relays",6))
        {
	    ab_indx+=6;
	    if(ddp_request&DDP_DO_CHANNELS)
  	        ddp_request|=DDP_DO_RELAYS;
	    /*If channels have not been requested, ignore */
        }
        else if(!strncmp(&arg_buff[ab_indx],"tsets",5))
        {
	    ab_indx+=5;
	    if(ddp_request&DDP_DO_CHANNELS)
	        ddp_request|=DDP_DO_TSETS;
	    /*If channels have not been requested, ignore */
        }
        else if(!strncmp(&arg_buff[ab_indx],"dtmu_page",9))
        {
	    ab_indx+=9;
	    ddp_request|=DDP_DO_DTMU_PAGE;
	    /*If channels have not been requested, ignore */
        }
        else if(!strncmp(&arg_buff[ab_indx],"tmu",3))
        {
	    ab_indx+=3;
	    if(ddp_request&DDP_DO_CHANNELS)
    	        ddp_request|=DDP_DO_TMU;
	    /*If channels have not been requested, ignore */
        }
        else if(!strncmp(&arg_buff[ab_indx],"pmu",3))
        {
	    ab_indx+=3;
	    if(ddp_request&DDP_DO_CHANNELS)
	        ddp_request|=DDP_DO_PMU;
	    /*If channels have not been requested, ignore */
        }
        else if(!strncmp(&arg_buff[ab_indx],"map",3))
        {
	    /*If HRAM has not been specified, lets just get out of here*/
	    if(!(ddp_request & DDP_DO_HRAM))
	        finished=1;
            else
            {
	        ab_indx+=3;
	        done=0;
	        while(!done)
                {
	            pos=strpos(&arg_buff[ab_indx],'"');
                    if(pos==-1)
		        done=1;
	            ab_indx+=pos+1;
	            pos=strpos(&arg_buff[ab_indx],'"');
	            if(pos!=-1 && pos!=0)
	            {
        	        if (isdigit(arg_buff[ab_indx]))
		          hram_maps[hram_map_index++]='~';
                        strncpy(&hram_maps[hram_map_index],&arg_buff[ab_indx],pos);
	                ab_indx+=pos;
	                num_hram_maps++;
	                hram_map_index+=pos;
	                hram_maps[hram_map_index++]='\0';
	            }
	        }
	    }
        }
        else if(!strncmp(&arg_buff[ab_indx],"start",5))
        {
	    /*If HRAM has not been specified, lets just get out of here*/
	    if(!(ddp_request & DDP_DO_HRAM))
	        finished=1;
            else
            {
		ab_indx+=5;
	        done=0;
	        HramStart=0;
	        while(!done)
	        {
		    if(isdigit(arg_buff[ab_indx]))
		    {
		        HramStart=strtol(&arg_buff[ab_indx],NULL,0);
		        done=1;
		        while(isdigit(arg_buff[ab_indx++]));
		        ab_indx--;
		    }
		    else if(arg_buff[ab_indx]=='\0')
		    {
		        done=1;
		        finished=1;
		    }
                    else if(arg_buff[ab_indx]=='-')
		        done=1;
                    else
		        ab_indx++;
	        }
	    }
        }
        else if(!strncmp(&arg_buff[ab_indx],"count",5))
        {
	    /*If HRAM has not been specified, lets just get out of here*/
	    if(!(ddp_request & DDP_DO_HRAM))
	        finished=1;
            else
            {
	        ab_indx+=5;
	        done=0;
	        HramCount=0;
	        while(!done)
	        {
		    if(isdigit(arg_buff[ab_indx]))
		    {
		        HramCount=strtol(&arg_buff[ab_indx],NULL,0);
		        done=1;
		        while(isdigit(arg_buff[ab_indx++]));
		        ab_indx--;
		    }
		    else if(arg_buff[ab_indx]=='\0')
		    {
		        done=1;
		        finished=1;
		    }
                    else if(arg_buff[ab_indx]=='-')
		        done=1;
                    else
		        ab_indx++;
	        }
            }
        }
	else if(!strncmp(&arg_buff[ab_indx],"nrun",4))
	{
	    ab_indx+=4;
	    ddp_request&=~DDP_DO_RUN;
        }
	else if(!strncmp(&arg_buff[ab_indx],"nhram",5))
        {
	    ab_indx+=5;
	    ddp_request&=~DDP_DO_HRAM;
        }
	else if(!strncmp(&arg_buff[ab_indx],"ndtmu_page",10))
        {
	    ab_indx+=10;
	    ddp_request&=~DDP_DO_DTMU_PAGE;
        }
	else if(!strncmp(&arg_buff[ab_indx],"nchannel",8))
	{
	    ab_indx+=8;
	    ddp_request&=~(DDP_ALL_CHAN_INFO_MASK|DDP_DO_CHANNELS);
        }
	else if(!strncmp(&arg_buff[ab_indx],"delete",6))
        {
	    ab_indx+=6;
	    ddp_request=0;
        }
	else if(!strncmp(&arg_buff[ab_indx],"setup_hram",10))
        {
	    ab_indx+=10;
	    ddp_request |= DDP_DO_HRAM_SETUP;
        }
	else if(!strncmp(&arg_buff[ab_indx],"hs_t_c",6))
	{
	    ab_indx+=6;
            hs_trigger_cycle = true;
	}
	else if(!strncmp(&arg_buff[ab_indx],"hs_t_v",6))
	{
	    ab_indx+=6;
            hs_trigger_cycle = false;
	}
	else if(!strncmp(&arg_buff[ab_indx],"hsat",4))
	{
	    ab_indx+=4;
	    while(arg_buff[ab_indx] && isspace(arg_buff[ab_indx]) && ab_indx++);

	    if (arg_buff[ab_indx]) {
	      pos=ab_indx+1;
	      while(arg_buff[pos] && !isspace(arg_buff[pos]) && pos++);
	      strncpy(hs_at,&arg_buff[ab_indx],pos-ab_indx);
	      hs_at[pos-ab_indx]='\0';

	      pos=strpos(hs_at,':');
	      if(pos!=-1) {
                hs_at[pos]='\0';
		hs_at_offset = strtol(&hs_at[++pos], NULL, 10);
	      } else
		hs_at_offset = 0;
	    }
	}
	else if(!strncmp(&arg_buff[ab_indx],"hs_s_c",6))
	{
	    ab_indx+=6;
	    hs_store = DDP_HRAM_STORE_CYCLES;
	}
	else if(!strncmp(&arg_buff[ab_indx],"hs_s_v",6))
	{
	    ab_indx+=6;
	      hs_store = DDP_HRAM_STORE_VECTORS;
	}
	else if(!strncmp(&arg_buff[ab_indx],"hs_r_a",6))
	{
	    ab_indx+=6;
	    hs_record = DDP_HRAM_STORE_ALL;
	}
	else if(!strncmp(&arg_buff[ab_indx],"hs_r_f",6))
	{
	    ab_indx+=6;
	    hs_record = DDP_HRAM_STORE_FAIL;
	}
	else if(!strncmp(&arg_buff[ab_indx],"hs_c_f",6))
	{
	    ab_indx+=6;
	    hs_capture = DDP_HRAM_FIRST;
	}
	else if(!strncmp(&arg_buff[ab_indx],"hs_c_l",6))
	{
	    ab_indx+=6;
	    hs_capture = DDP_HRAM_LAST;
	}
	else if(!strncmp(&arg_buff[ab_indx],"show_waveform",13))
        {
	    ab_indx+=13;
	    while(arg_buff[ab_indx] && isspace(arg_buff[ab_indx]) && ab_indx++);

	    if (arg_buff[ab_indx]) {
	      pos=ab_indx+1;
	      while(arg_buff[pos] && !isspace(arg_buff[pos]) && pos++);
	      strncpy(wave_vcd_file_name,&arg_buff[ab_indx],pos-ab_indx);
	      wave_vcd_file_name[pos-ab_indx] = '\0';
	      ddp_request |= DDP_DO_WAVEFORM;
	    }
        }
	else if(!strncmp(&arg_buff[ab_indx],"layout_fn",9))
        {
	    ab_indx+=9;
	    while(arg_buff[ab_indx] && isspace(arg_buff[ab_indx]) && ab_indx++);

	    if (arg_buff[ab_indx]) {
	      pos=ab_indx+1;
	      while(arg_buff[pos] && !isspace(arg_buff[pos]) && pos++);
	      strncpy(wave_sav_file_name,&arg_buff[ab_indx],pos-ab_indx);
	      wave_sav_file_name[pos-ab_indx] = '\0';
	    }
        }
	else if(!strncmp(&arg_buff[ab_indx],"do_layout",9))
        {
	    ab_indx+=9;
	    wave_create_layout = true;
        }
	else if(!strncmp(&arg_buff[ab_indx],"no_layout",9))
        {
	    ab_indx+=9;
	    wave_create_layout = false;
        }
	else if(!strncmp(&arg_buff[ab_indx],"wave_len",8))
        {
	    ab_indx+=8;

	    while(arg_buff[ab_indx] && isspace(arg_buff[ab_indx]) && ab_indx++);
	    if(isdigit(arg_buff[ab_indx])) {
	        wave_length=strtol(&arg_buff[ab_indx],NULL,0);

	        while(isdigit(arg_buff[ab_indx++]));
	        ab_indx--;
	    }
	    else
	        wave_length = 1024;
        }
	else if(!strncmp(&arg_buff[ab_indx],"sites",5))
        {
	    ab_indx+=5;
	    
	    ab_indx+=read_site_list(&arg_buff[ab_indx], wave_site_mask);
        }
    }
    
    tcLog(EXTM_P_FILE|EXTM_P_PRT,"DDP STATUS PAGE \n");
    tcLog(EXTM_P_FILE|EXTM_P_PRT,"    Flags=%lx\n",ddp_request);

    if(ddp_request&DDP_CHAN_DO_SLOTS)
        tcLog(EXTM_P_FILE|EXTM_P_PRT,"    Slots 1=%d, 2=%d, 3=%d, 4=%d, 5=%d\n",
                   active_slots[0], active_slots[1],active_slots[2], active_slots[3],active_slots[4]); 

    if(ddp_request&DDP_CHAN_DO_MAPS)
      {
	chan_map_index=0;
	tcLog(EXTM_P_FILE|EXTM_P_PRT,"    Channel Maps\n");
	for(i=0; i<num_chan_maps; i++)
	  {
	    tcLog(EXTM_P_FILE|EXTM_P_PRT,"  %s\n",&channel_maps[chan_map_index]);
	    chan_map_index+=strlen(&channel_maps[chan_map_index])+1;
	  }
      }
    if(ddp_request&DDP_DO_HRAM)
    {
        tcLog(EXTM_P_FILE|EXTM_P_PRT,"    HramStart=%d HramCount=%d\n",HramStart,HramCount);
        if(num_hram_maps)
        {
	    hram_map_index=0;
	    tcLog(EXTM_P_FILE|EXTM_P_PRT,"    HRAM Maps\n");
	    for(i=0; i<num_hram_maps; i++)
	    {
	        tcLog(EXTM_P_FILE|EXTM_P_PRT,"      %s\n",&hram_maps[hram_map_index]);
	        hram_map_index+=strlen(&hram_maps[hram_map_index])+1;
	    }
	}
    }

    if (ddp_request & DDP_DO_HRAM_SETUP) {
      ddp_request&=~DDP_DO_HRAM_SETUP;
      return (extm_waveform_hram_setup());
    }

    if (ddp_request & DDP_DO_WAVEFORM) {
      ddp_request&=~DDP_DO_WAVEFORM;
      return (extm_waveform_show(wave_vcd_file_name, wave_create_layout, wave_sav_file_name, wave_length, wave_site_mask));
    }

    return(EXTM_PASS);
}

int extm_gen_status(void)
{
    STISTATUS sts=STISTATUS_OK;
    int i,j,limit;
    unsigned long size;
    char * sd_buf;
    char * temp;
    Ddp ddp;
	unsigned short mask = 0x0;
	
    int len = 500000;
    temp=sd_buf=(char *)malloc(len);
    strcpy(temp,"");
	
    if(ddp_request & DDP_DO_CHANNELS) {

		limit=num_chan_maps;
		chan_map_index=0;
        
		for(i=0; i<limit; i++) {
			if((ddp_request&DDP_ALL_CHAN_INFO_MASK)==DDP_ALL_CHAN_INFO_MASK){
				mask=mask|DDP_DUMP_ALL;
			}else {
                if(ddp_request & DDP_DO_RAILS)	mask=mask|DDP_DUMP_REF;
				if(ddp_request & DDP_DO_TSETS)	mask=mask|DDP_DUMP_TIME;
				if(ddp_request & DDP_DO_RELAYS)	mask=mask|DDP_DUMP_RELAY;
				if(ddp_request & DDP_DO_TMU)	mask=mask|DDP_DUMP_TMU;
				if(ddp_request & DDP_DO_PMU)	mask=mask|DDP_DUMP_PMU;
			}
			
			sts=ddp.PrintChannelMap(&channel_maps[chan_map_index],mask,temp,&temp,len - strlen(sd_buf));

            if(ddp_request & DDP_CHAN_DO_MAPS && (sts==STISTATUS_OK))
				chan_map_index+=strlen(&channel_maps[chan_map_index])+1;
		}
    }

    if(sts!=STISTATUS_OK)
       sprintf(temp, "ERROR: channel map %s is either invalid or is not populated with ddp pin card\n",&channel_maps[chan_map_index]);
	
    if(ddp_request&DDP_DO_RUN){
		ddp.PrintRunTimeStatus(temp,&temp,len - strlen(sd_buf));
    }
    
    sts=STISTATUS_OK;
	
    if(ddp_request&DDP_DO_DTMU_PAGE){
		ddp.PrintTMUStatus(temp,&temp,len - strlen(sd_buf));
    }
    
    sts=STISTATUS_OK;
	
    if(ddp_request&DDP_DO_HRAM) {
		hram_map_index=0;
		for(i=0; i<num_hram_maps; i++)
		{
			sts= ddp.PrintHRAMDump(&hram_maps[hram_map_index],HramStart,HramCount,temp,&temp,len - strlen(sd_buf));
			if(sts!=STISTATUS_OK){
				sprintf(temp,"ERROR: hram map %s is invalid\n",&hram_maps[hram_map_index]);
				break;
			}
			hram_map_index+=strlen(&hram_maps[hram_map_index])+1;
		}
    }
    strcat(temp,"");/*Add null terminator*/
    size =strlen(sd_buf)+1;
    if(size<4)
		strcpy(sd_buf,"</pre><pre>");
    size =strlen(sd_buf)+1;
	
    tcLog(EXTM_P_FILE|EXTM_P_PRT,"DDP sd_buf=%lx temp=%lx  Size=%d\n",(unsigned long)sd_buf,(unsigned long)temp,size);
    add_data_buffer(sd_buf, size, false);
    free(sd_buf);
    return(EXTM_PASS);
}


