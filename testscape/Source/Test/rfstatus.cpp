#include "ViBoard.h"
#include "SystemInit.h"
#include "InstrumentConfig.h"
#include "IDrivers.h"
#include <stdio.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

static char RfPortModeTable[28][80] =
{
    "Source",
    "Source 2",
    "Hi Measure LF",
    "Hi Measure HF",
    "Lo Measure LF",
    "Lo Measure HF",
    "Hi Measure 2 LF",
    "Hi Measure 2 HF",
    "Lo Measure 2 LF",
    "Lo Measure 2 HF",
    "Lo Measure",
    "Lo Measure",
    "Lo Measure",
    "Lo Measure",
    "Noise On",
    "Noise Off",
    "Source 1 Off",
    "Source 2 Off",
    "Power Up",
    "Vector Isolate",
    "Lo Measure",
    "Lo Measure",
    "Lo Measure",
    "Lo Measure",
    "Lo Measure",
	"Error",
	"Error",
	"Error"
};


static char Rf16Modes[8][80] = 
{"Isolation", "Measure", "Source A", "Source B","Two-Tone","Source Off",
"Noise On","Noise Off"};


static char Rf16PortMode[12][80] = 
{"REFL/THRU", "PAD/THRU", "PAD/AMP", "AMP/THRU","AMP/AMP","NONE",
"NONE","NONE","NONE", "NONE", "NONE","NONE"};

static char Rf16MSBGain[11][80] = 
{"-6dB", "0dB", "6dB", "12dB","18dB", "24dB","30dB","36dB","42dB","48dB","54dB"};

static char Rf16MSBFilter[6][80] = 
{"None", "1 MHz BPF", "2.5 MHz LPF", "5 MHz LPF","10 MHz LPF", "Open"};


static char Rf16SrcMode[7][80] = 
{"SRCA", "SRCB", "NOISEA_ON", "NOISEB_ON",
"NOISEA_OFF", "NOISEB_OFF","SRC_ISO"};


static char Rf16MeasMode[11][80] = 
{"MEAS_ISO","MEASA_SCALAR","MEASB_SCALAR","MEASA_FWD","MEASA_REFL","MEASB_FWD",
"MEASB_REFL","SRCA_FWD","SRCA_REFL","SRCB_FWD,SRCB_REFL"};

static char Rf16MeasType[3][80] = 
{"Scalar", "Time", "Frequency"};

static char Rf16FreqMode[2][80] = 
{"FREQ_LOW","FREQ_HIGH"};

static char Rf16BWMode[9][80] =  
{"100HZ","300HZ","1KHZ","3KHZ","10KHZ","30KHZ","100KHZ","300KHZ","USER"};
/*
void gen_sme_status(char * sd_buf)
{
		int i;
		Sme sme;
		StiSmeBox* smeBox=NULL;
		SmeHardwareStatus* hssme=NULL;
		double freq,level;

		BOOL gateOn,modulationOn;


		BOOL header=false;
		sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
		for (i=0;i<OEM_BOXES;i++)
		{
			smeBox=(StiSmeBox*)sme.GetBox(i);
			if (smeBox==NULL)
				continue;
			hssme=smeBox->GetHs();
			if (hssme==NULL /*|| !smeBox->HardwareStatusValid()/)
				continue;

			if (!header)			
			{
				sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE >");
				sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+1>SMIQ GENERATORS");
				sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");
	
				sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center bgcolor=#00FF00>Gpib addr</td>\n"); 
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Name</td>\n");
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Freq</td>\n");
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Level</td>\n");
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Gate</td>\n");
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Modulation</td>\n");			
				header=TRUE;			
			}


			sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center>%d</td>\n",hssme->address); 
			switch (hssme->address)
			{
				case 15:
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>LO</td>\n"); 
					break;

				case 11:
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>LEFT SRCA</td>\n"); 
					break;


				case 12:
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>RIGHT SRCA</td>\n"); 
					break;

				case 13:
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>LEFT SRCB</td>\n"); 
					break;

				case 14:
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>RIGHT SRCB</td>\n"); 
					break;

				default:
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>UNKNOWN</td>\n"); 
					break;
			}


			//			sme.QueryFrequency(i,&freq);

			//sme.QueryLevel(i,&level);

			//sme.QueryRfGateState(i,&gateOn);

			//sme.QueryModulation	(i, &modulationOn); //All data are shadowed




			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%e</td>\n",hssme->frequency);
			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%.1f</td>\n",hssme->level);
			if (hssme->gateOn)
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>ON</td>\n");
			else
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>OFF</td>\n");
			if (hssme->modulationOn)
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>ON</td>\n");
			else
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>OFF</td>\n");
			sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
		}
		if (header)
			sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");
		else
			sprintf(&sd_buf[strlen(sd_buf)],"No SME generators found\n");
}
*/
static void display_rf16(int slot, char * stiCalibrationDir)
{
	Rf rf;
	Rf16 rf16;
	RfHardwareStatus* hs;
	Rf16HardwareStatus* hs16;
	char filename[512];

	char * hsall;

	key_t key;
	int shmHsId;
	sprintf(filename,"%stester.oem",stiCalibrationDir);
	key=ftok(filename,1);
//	if (key!=(key_t)-1)
	shmHsId=shmget(key,sizeof(char[SLOT_SHADOW_SIZE * OEM_TOTAL_SLOTS]),0);
	if (shmHsId==-1)
		return;
	hsall=(char *)shmat(shmHsId,0,0);
	//hs=(ViHardwareStatus*)(hsall+sizeof(char[SLOT_SHADOW_SIZE * slot]));


	bool rf_present = false;

	if (slot==0){
		rf_present = true;
		hs=(RfHardwareStatus*)(hsall+sizeof(char[SLOT_SHADOW_SIZE * slot]));
	}else if (slot==100) {
		hs16=(Rf16HardwareStatus*)(hsall+sizeof(char[SLOT_SHADOW_SIZE * slot]));
	}else {
		return;
	}
	
    char sd_buf[16092];
	
    sprintf(sd_buf,"\n");
	
    char buff[1025];
    int i,x, port;
    unsigned long sze;
    char value[16];
	char max[15], cmax[15],cmin[15];
    char last_type[15],last_meas[15],last_average[15],last_sample[15];  

	if (rf_present == true){ //rf is present
		sprintf(&sd_buf[strlen(sd_buf)],"</pre><font size=-1></font>&nbsp;\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE >");
		sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>RF Status Page");
		sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");
		
		sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>\n");
		
		sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center> </td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=4 NOSAVE bgcolor=""#33FF33"" align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"MEASURE INFO</td></tr>\n");
		
		sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center width=15 >Port</td>\n");  
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Mode</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Frequency</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>(Max) Level</td>\n");
		
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Filter</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>Level</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>Avg. Count</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><center>Type</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
		
		for (x=0; x<2; x++){
			for(i=0; i<RF_ALL_PORTS / 2; i++){
				port = i*2+x;
				
				/***** get port ******/
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>Port %d</font></td>\n",port+1);
				
				/***** get mode ******/
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%s</font></td>\n",RfPortModeTable[hs->portStatus[port].m_mode]);
				
				/***** get FREQ ******/
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%f Hz</font></td>\n",hs->portStatus[port].m_frequency);
				
				/***** get level ******/
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%f dBm</font></td>\n",hs->portStatus[port].m_level);
				
				if (hs->portStatus[port].m_mode != RF_SOURCE1){
					/***** get filter ******/
					switch (hs->portStatus[port].m_measureFilter){
					case RF_NO_FILTER:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>None</font></td>\n");		
						break;
						
					case RF_25KLPF:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>25 kHz LPF</font></td>\n");		
						break;
						
					case RF_125KLPF:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>125 kHz LPF</font></td>\n");		
						break;
						
					case RF_250KLPF:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>250 kHz LPF</font></td>\n");		
						break;
						
					case RF_455KBPF:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>455 kHz LPF</font></td>\n");		
						break;
						
					case RF_DIRECT:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>Direct</font></td>\n");		
						break;
						
					case  RF_WB_NO_FILTER:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>WB None</font></td>\n");		
						break;
						
					case  RF_WB_25KLPF:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>WB 25 kHz LPF</font></td>\n");		
						break;
						
					case RF_WB_125KLPF:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>WB 125 kHz LPF</font></td>\n");		
						break;
						
					case RF_WB_250KLPF:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>WB 250 kHz LPF</font></td>\n");		
						break;
						
					case RF_WB_455KBPF:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>WB 450 kHz LPF</font></td>\n");		
						break;
						
					case RF_WB_DIRECT:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>WB Direct</font></td>\n");		
						break;
					default:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>Unknown</font></td>\n");		
						break;
					}
					
					/***** get level ******/
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%f dBm</font></td>\n",hs->portStatus[port].m_measureLevel);
					
					/***** get count ******/
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%d</font></td>\n",hs->portStatus[port].m_averageCount);
					
					/***** get measure type ******/
					switch (hs->portStatus[port].m_measureType){
					case RF_SCALAR:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>Scalar</font></td>\n");
						break;
						
					case RF_TIME:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>Time</font></td>\n");
						break;
						
					case RF_FREQ:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>Freq</font></td>\n");
						break;
						
					default:
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>Unknown</font></td>\n");
						break;
					}
				}
				sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
			}
		}
		
		sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n");
		//gen_sme_status(sd_buf);
		strcat(&sd_buf[strlen(sd_buf)],"");/*Terminate w/2 NULLS so status display knows end*/
		
		sze =strlen(sd_buf)+1;
		printf("RF Status Display Size=%d\n",sze);

	}else{ //rf16 is present

	/*************************************************************/





		sprintf(&sd_buf[strlen(sd_buf)],"</pre><font size=-1></font>&nbsp;\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%% NOSAVE align=center>");
		sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+2>RF16 Status Page");
		sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");
		
		sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>\n");
		
		sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=9 NOSAVE bgcolor=""#33FF33"" align=center></td></tr>\n");
//		sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=7 NOSAVE bgcolor=""#33FF33"" align=center>");
//		sprintf(&sd_buf[strlen(sd_buf)],"MEASURE INFO</td></tr>\n");
		
		sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center bgcolor=#00FF00>Port</td>\n");  
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Mode</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>SRCA/MEAS Level (dBm)</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>SRCA/MEAS Frequency (MHz)</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>SRCB Level (dBm)</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>SRCB Frequency (MHz)</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Scalar result (dBm)</td>\n");
		
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Measure Type</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Measure Avg Count</td>\n");
		sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");

		RF16_PORT_MEASMODE measMode;
	    RF16_SRCMODE srcMode;
	    RF16_GENMODE genMode;
		int mode;
		double freq,level,freq2,level2;

		RF16_PORT oddPort = hs16->measurePort[RF16_LEFT];
		RF16_PORT evenPort = hs16->measurePort[RF16_RIGHT];


		for(i=0; i<RF16_ALL_PORTS ; i++)
		{
			port = i;
			const Rf16PortState& portState = hs16->portState[i];

				/***** get port ******/
				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%d</font></td>\n",i+1);
				
				/***** get mode ******/
	        measMode = portState.m_measMode;
			srcMode = portState.m_srcMode;
			if (measMode == MEAS_ISO)
				mode = 0;  // isolation
			else 
				mode = 1;  // measure
		
			if (srcMode == SRC_ISO)
				mode = mode;  // isolation
			else if (srcMode < NOISEA_ON)
				mode = 2; // source
			else
				mode = 6; // noise on

			if (mode == 2)	
			{		
				genMode = hs16->genStatus[i%8];
				mode = 2 + genMode;
			}

			if (srcMode == NOISEA_OFF || srcMode == NOISEB_OFF )
			{
				mode = 7;// noise off	
			} 

			sprintf(&sd_buf[strlen(sd_buf)],"<td align=center><font size=-1>%s</font></td>\n",Rf16Modes[mode]);
			
			if (mode != 0 && mode < 5)
			{
				if (mode == 1)
				{
					level = portState.m_measLevel;
					freq = portState.m_measFreq;
					RF16_MEASTYPE measType = portState.m_measType;
					float result = portState.m_measResult;
					int count = portState.m_measAveCount;
					if (measType == RF16_SCALAR)
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%.3f</td><td align=center>%.3f</td><td></td><td></td><td align=center>%.1f</td><td align=center>%s</td><td align=center>%d</td>\n",level,freq/1000000,result,Rf16MeasType[measType],count);
					else
						sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%.3f</td><td align=center>%.3f</td><td></td><td></td><td align=center>%s</td><td></td><td></td>\n",level,freq/1000000,Rf16MeasType[measType]);
				}
				else
				if (mode == 2)
				{
					level = portState.m_srcALevel;
					freq = portState.m_srcAFreq;
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%.3f</td><td align=center>%.3f</td><td></td><td></td><td></td><td></td><td></td>\n",level,freq/1000000);
				}
				else
				if (mode == 3)
				{
					level = portState.m_srcBLevel;
					freq = portState.m_srcBFreq;
					sprintf(&sd_buf[strlen(sd_buf)],"<td></td><td></td><td align=center>%.3f</td><td align=center>%.3f</td><td></td><td></td><td></td>\n",level,freq/1000000);				

				}
				else
				if (mode == 4)
				{	
					level = portState.m_srcALevel;
					freq = portState.m_srcAFreq;
				
					level2 = portState.m_srcBLevel;
					freq2 = portState.m_srcBFreq;
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>%.3f</td><td align=center>%.3f</td><td align=center>%.3f</td><td align=center>%.3f</td><td></td><td></td><td></td>\n",level,freq/1000000,level2,freq2/1000000);				 
				}	
				else
				{
					sprintf(&sd_buf[strlen(sd_buf)],"<td></td><td></td><td></td><td></td><td></td><td></td><td></td>\n");
				}
			}
			sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
		}
		/// end of port table
		sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n\n");

			


		int slot[2] = {100,101};
		int meas_flag=0;
		
		for (RF16_SIDE side = RF16_LEFT ; side <= RF16_RIGHT; side = (RF16_SIDE)(side+1))
		{
			RF16_PORT port = hs16->measurePort[side];	
			RF16_PORTMODE mode = hs16->portState[port].m_portMode;
			RF16_MSB_GAIN gain = hs16->msbState[slot[side]].m_gain;			
			RF16_MSB_FILTER filter = hs16->msbState[slot[side]].m_filter;
			RF16_BANDWIDTH bw = hs16->portState[port].m_measBW;
			UINT pnts = hs16->digState.m_points;
			float Fs = hs16->digState.m_sampleFreq;
			float result = hs16->portState[port].m_measResult;

			if (port+1>0)
			{
				if (meas_flag==0)
				{
					meas_flag=1;
					sprintf(&sd_buf[strlen(sd_buf)],"</pre><font size=-1></font>&nbsp;\n");
					sprintf(&sd_buf[strlen(sd_buf)],"<table BORDER=10 WIDTH=95%%  align=center  NOSAVE >");

					sprintf(&sd_buf[strlen(sd_buf)],"<caption><font strong color=blue size=+1> MEASURE");
					sprintf(&sd_buf[strlen(sd_buf)],"</font></caption>\n");
		
					sprintf(&sd_buf[strlen(sd_buf)],"<tr NOSAVE>\n");
		
					sprintf(&sd_buf[strlen(sd_buf)],"<td COLSPAN=8 NOSAVE bgcolor=""#33FF33"" align=center></td></tr>\n");
		
					sprintf(&sd_buf[strlen(sd_buf)],"<tr><td align=center bgcolor=#00FF00>Measure Port</td>\n");  
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Port Mode</td>\n");
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>IF Gain</td>\n");
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>IF Filter</td>\n");
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Bandwidth</td>\n");
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Number of points</td>\n");
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Sample frequency</td>\n");
					sprintf(&sd_buf[strlen(sd_buf)],"<td align=center bgcolor=#00FF00>Scalar result (dBm)</td>\n");
					sprintf(&sd_buf[strlen(sd_buf)],"</tr>\n");
				}

				sprintf(&sd_buf[strlen(sd_buf)],"<td align=center>Port %d</td><td align=center>%s</td><td align=center>%s</td><td align=center>%s</td><td align=center>%s</td><td align=center>%d</td><td align=center>%.3f</td><td align=center>%.1f</td></tr>\n",
					port+1,Rf16PortMode[mode],Rf16MSBGain[gain],Rf16MSBFilter[filter],Rf16BWMode[bw], pnts, Fs, result );							
			}

		}
       
		/// end of measure table
		if (meas_flag)
			sprintf(&sd_buf[strlen(sd_buf)],"</table><pre>\n\n");

		//gen_sme_status(sd_buf);
		strcat(&sd_buf[strlen(sd_buf)],"");/*Terminate w/2 NULLS so status display knows end*/
		
		sze =strlen(sd_buf)+1;
		printf("RF16 Status Display Size=%d\n",sze);
		
	}
	printf("%s",sd_buf);
	shmdt(hsall);
	return;
}


main (int argc , char *argv[])
{
	char tester_name[128];
	char dir_name[256];
	int slot;
	char entry_name[128];

  if (argc<2)
  {
		printf("Not enough arguments.Aborting.\n");
		return -1;
  }

  strcpy (tester_name, argv[1]);

  if (sscanf(argv[2],"%d",&slot)==0)
  {
	  printf("Cannot read slot number. Aborting.\n");
	  return 0;
  }
  sprintf(dir_name,"/ltx/testers/%s/calfiles/",tester_name);
  display_rf16(slot,dir_name);
  return 1;
}




