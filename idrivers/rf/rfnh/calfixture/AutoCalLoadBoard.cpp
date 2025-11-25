#include "TestExecApi.h"
#include "AutoCalLoadBoard.h"
#include "AutoRfLoadBoardRelayConfigData.h"

#include <stdlib.h>
#include <stdio.h>

#ifndef    WIN32
#include <dirent.h>   // for directory functions
#endif /* !WIN32 */

#include <time.h>     // for timer functions
#include <string.h>   // for string functions
#include <sys/types.h>  // for stat() function
#include <sys/stat.h>   // for stat() function
#include <fcntl.h>
#include <errno.h>

#ifndef    WIN32
#include <unistd.h>
#endif /* !WIN32 */

#define MAX_HIDDEV 128
#define LS_DELAY 20000

#define DIN         	0x00     // Read digital port
#define DOUT        	0x01     // Write digital port
#define DCONFIG	   	0x0D
#define VID 	 	0x09DB
#define PID 		0x0093


#define DIO_PORTA 0x01
#define DIO_PORTB 0x04
#define DIO_PORTC_LOW 0x08
#define DIO_PORTC_HI  0x02

static bool g_AutoLoadBoardIsOpen = false;
static unsigned int g_AutoLoadBoardIOConfigWordShadow = 0;
static char USBPath[256] = "/media/RF16AUTOLB/";
static unsigned int g_InsertionCnt = 0;
static unsigned int g_AutoLBSwitchCnt[24];
static time_t g_timeStamp;
static bool g_readInsertionCnt = false;
static bool g_readSwitchCnt = false;
static	char SerialNumHeader[] = "Board Serial Number:";
static	char CalDateHeader[] = "Calibration Date:";
static	char CalDueDateHeader[] = "Calibration Due Date:";
static	char TimeStampHeader[] = "Last Insertion Timestamp:";
static	char InsertionCntHeader[] = "Insertion Count:";
static char SwitchCntHeader[] ="Switch actuation Count:";

#if defined Linux

#include <asm/types.h>
#include <sys/ioctl.h>
#include <linux/hiddev.h>
static int fd = -1;
static __u8 PortCVal = 0;

static int HiddevFind(int vendor, int product)
{
  int i;
  char devname[256];
  struct hiddev_devinfo device_info;

  for(i = 0; i < MAX_HIDDEV; i++)
  {
    sprintf(devname, "/dev/usb/hiddev%d", i);     // for centos 6, loop for it under /dev/usb
    if ((fd = open(devname, O_RDONLY)) < 0) 
        continue;

    if ( ioctl(fd, HIDIOCGDEVINFO, &device_info) >= 0) 
    {
      if (vendor == device_info.vendor &&
	   product == device_info.product) 
	{
		return 1; // interface found
	}
    }
    close(fd);
    fd = -1;
  }
  return 0; //interface not found
}

static int HiddevSendOutput(__u8* vals, int num_vals, int delay)
{
  int status = 0;
  int i;
  __s8 sval;
  struct hiddev_report_info report;
  struct hiddev_usage_ref uref;

  uref.report_type = HID_REPORT_TYPE_OUTPUT;
  uref.report_id = 0;
  uref.field_index = 0;
  uref.usage_index = 0;

  status = ioctl(fd, HIDIOCGUCODE, &uref);
  if(status < 0)
    return status;

  if (vals)
  {
    for( i = 0; i < num_vals; i++)
    {
    	uref.usage_index = i;
	sval = vals[i];
	uref.value = sval;
    	status = ioctl(fd, HIDIOCSUSAGE, &uref);
	if(status < 0)
	      return status;
   }
  }

  report.report_type = HID_REPORT_TYPE_OUTPUT;
  report.report_id = 0;
  status = ioctl(fd, HIDIOCGREPORTINFO, &report);
  if (status < 0)
    return status;

  status = ioctl(fd, HIDIOCSREPORT, &report);
  if (status < 0)
    return status;

  usleep(delay);
  return status;
}
#endif


STISTATUS SetAutoCalLoadBoardConnection (RF_LOADBOARD_MODE  mode, RF16_PORT  portA, RF16_PORT  portB)
{
#if defined Linux

	unsigned int oldAutoLBIOConfigWordShadow = 0, newAutoLBIOConfigWordShadow = 0;
	oldAutoLBIOConfigWordShadow = g_AutoLoadBoardIOConfigWordShadow;

	if(portB == RF16_PORT_NONE)
	{
		g_AutoLoadBoardIOConfigWordShadow = dio24DataWords[mode][portA][RF16_PORT_NONE];
	}
	else
	{
		if(PortIsOdd(portA))
		{
			if(PortIsOdd(portB))
			{
				tester->DLogTestMessage(1, "SetAutoCalLoadBoardConnection error, both ports are odd." );
				return STISTATUS_ERROR;
			}
			else
			{
				g_AutoLoadBoardIOConfigWordShadow = dio24DataWords[mode][portA][portB];
			}
		}
		else
		{
			if(PortIsOdd(portB))
			{
				g_AutoLoadBoardIOConfigWordShadow = dio24DataWords[mode][portB][portA];
			}
			else
			{
				tester->DLogTestMessage(1, "SetAutoCalLoadBoardConnection error.  both ports are even." );
				return STISTATUS_ERROR;
			}
		}
	}
	
    __u8 cmd[3];
  
    cmd[0] = DOUT;
    cmd[1] = DIO_PORTA;
    cmd[2] = g_AutoLoadBoardIOConfigWordShadow;
    HiddevSendOutput(cmd, sizeof(cmd), LS_DELAY);

    cmd[1] = DIO_PORTB;
    cmd[2] = g_AutoLoadBoardIOConfigWordShadow >> 8;
    HiddevSendOutput(cmd, sizeof(cmd), LS_DELAY);
    
    cmd[1] = DIO_PORTC_LOW;
    PortCVal = g_AutoLoadBoardIOConfigWordShadow >> 16;
    cmd[2] = PortCVal;
    HiddevSendOutput(cmd, sizeof(cmd), LS_DELAY);
    
    cmd[1] = DIO_PORTC_HI;
    HiddevSendOutput(cmd, sizeof(cmd), LS_DELAY);
    
    LogConnection (g_AutoLoadBoardIOConfigWordShadow);

	newAutoLBIOConfigWordShadow = g_AutoLoadBoardIOConfigWordShadow;
	// Last 24bit of the "g_AutoLoadBoardIOConfigWordShadow" are significant
	// If the bit transition is from 0 to 1 (oldBit ==0 && newBit ==1) then 
	// increment the corresponding SwitchCnt by 1.
	for (int bitIndex=0; bitIndex<=22; bitIndex++) { // This for loop performs bitwise operation.
		if((!(oldAutoLBIOConfigWordShadow & 1)) && (newAutoLBIOConfigWordShadow & 1))  // If (oldIBit==0 && newBit== 1)
			g_AutoLBSwitchCnt[bitIndex] = g_AutoLBSwitchCnt[bitIndex] + 1;  // Increment the SwitchCnt[bitIndex] by 1
		oldAutoLBIOConfigWordShadow >>= 1; 
		newAutoLBIOConfigWordShadow >>= 1;
	} // End for
    return STISTATUS_OK;
#else
    return STISTATUS_ERROR;
#endif    
}


STISTATUS SetNoiseSourcePower (bool  noiseSourcePower)
{
#if defined Linux
	unsigned int oldAutoLBIOConfigWordShadow = 0, newAutoLBIOConfigWordShadow = 0;
	oldAutoLBIOConfigWordShadow = g_AutoLoadBoardIOConfigWordShadow;

    if(noiseSourcePower == RF_LOADBOARD_NOISE_SOURCE_POWER_ON)  // If the noise source is to be turned on then set bit 23 to a 1; otherwise, set bit 23 to a 0.
	{
		g_AutoLoadBoardIOConfigWordShadow = (g_AutoLoadBoardIOConfigWordShadow | 0x800000);
	}
	else
	{
		g_AutoLoadBoardIOConfigWordShadow = (g_AutoLoadBoardIOConfigWordShadow & 0x7FFFFF);
	}

    __u8 cmd[3];
  
    cmd[0] = DOUT;
    cmd[1] = DIO_PORTC_HI;
    PortCVal =  (PortCVal & 0x0F) | (0xf0 & g_AutoLoadBoardIOConfigWordShadow >> 16);
    cmd[2] = PortCVal;	

    HiddevSendOutput(cmd, sizeof(cmd), LS_DELAY);

    LogConnection (g_AutoLoadBoardIOConfigWordShadow);

	newAutoLBIOConfigWordShadow = g_AutoLoadBoardIOConfigWordShadow;
	oldAutoLBIOConfigWordShadow >>= 23; // Shift by 22 bits. 
	newAutoLBIOConfigWordShadow >>= 23; // Shift by 22 bits.

	// If bit 23 is incremented from 0 to 1 then increment the corresponding Switch Count (A9) by 1.
		if((!(oldAutoLBIOConfigWordShadow & 1)) && (newAutoLBIOConfigWordShadow & 1))  // If (oldIBit==0 && newBit== 1)
			g_AutoLBSwitchCnt[23] = g_AutoLBSwitchCnt[23] + 1;  // Increment switch 'A9' count by 1
    return STISTATUS_OK;
#else
	return STISTATUS_ERROR;
#endif    
}



STISTATUS OpenAutoCalLoadBoard ()
{   
#if defined Linux
//	string msg;
	char UsbPath[256];

	if(!g_AutoLoadBoardIsOpen)
	{
		bool isUsbMounted = false, isDioPresent = false;
		bool firstRun = true;
		time_t baseTime = 0; // fix: 'time_t baseTime' might be used uninitialized

		while ( (!isUsbMounted) || (!isDioPresent) )
		{
			// Check the timer if we're past the first run
			// If it is the first run, start it
			if(!firstRun)
			{
				time_t newTime = time(0);
				if(difftime(newTime, baseTime) > 120.0)
				{
					// Handle timeout - more than two minutes
					tester->DLogTestMessage(1,"Timeout waiting for USB connection and DIO card. Please try again.");
					tester->DLogTestMessage(1,"Please verify that the AutoRfLoadBoard is installed and connected to the computer via the USB cable.");
					tester->DLogTestMessage(1,"If the AutoRfLoadBard is already installed and connected to the computer via the USB cable. Then re-insert the USB cable to the computer.");
					return STISTATUS_ERROR;
				}
			}

			// Check for USB connection if not already recognized
			if(!isUsbMounted)
				isUsbMounted = FindUsbPath(UsbPath, sizeof(UsbPath));

			// Check for DIO card if not already verified
			if(!isDioPresent)
			{
	   	 		if ( !HiddevFind(VID, PID) )
				{
					if( HiddevFind(VID, 0))
						isDioPresent = true;
				}
				else
					isDioPresent = true;
			}

			// If this was our first run, prompt the user if neither is found, then start a timer (2 minutes)
			if(firstRun)
			{
				// Neither found yet - prompt user to about it
				if( (!isDioPresent) && (!isUsbMounted) )
				{
					const char *msg = "Please verify that the AutoRfLoadBoard is installed and connected\nto the computer via the USB cable.\n";
					if ( tester->PromptBox(msg, PB_YESNO) == PBR_NO )
					{
						tester->DLogTestMessage(1,"User chooses not to install AutoRfLoadBoard, aborting.");
						return STISTATUS_ERROR;
					}
					else
						tester->DLogTestMessage(1,"Please wait.  This may take over a minute.");
				}
				else if( (!isDioPresent) && (isUsbMounted) )
					tester->DLogTestMessage(1,"USB mount found, looking for DIO card.  This may take up to two minutes.");
				else if( (isDioPresent) && (!isUsbMounted) )
					tester->DLogTestMessage(1,"DIO card found, looking for USB mount.  This may take up to two minutes.");

				baseTime = time(0);
				firstRun = false;
			}
		}

		initializeDio24DataWordsArray();

		// Configure all ports to output.
		__u8 cmd[3];
		
		cmd[0] = DCONFIG;
		cmd[1] = DIO_PORTA;
		cmd[2] = 0; // out
		
		HiddevSendOutput(cmd, sizeof(cmd), LS_DELAY);
		 
		cmd[1] = DIO_PORTB;
		HiddevSendOutput(cmd, sizeof(cmd), LS_DELAY);
		
		cmd[1] = DIO_PORTC_LOW;
		HiddevSendOutput(cmd, sizeof(cmd), LS_DELAY);
		
		cmd[1] = DIO_PORTC_HI;
		HiddevSendOutput(cmd, sizeof(cmd), LS_DELAY);

		ReadLBInfoFile(); // Read LB_INFO.txt

		g_AutoLoadBoardIsOpen = true;
	}
	return STISTATUS_OK;
#else
	return STISTATUS_ERROR;
#endif
}

STISTATUS CloseAutoCalLoadBoard ()
{
	MakeBackupLbInfoFile(); // Make LB_INF_BAK.txt
	WriteLbInfoFile(); // Write LB_INFO.txt
	SyncUsbMemStkDir(); // Synchronize USBMemStick directory to save files.

	g_AutoLoadBoardIsOpen = false;

	// Check for open file handles.
    return STISTATUS_OK;
}


bool FindUsbPath(char *USBFile, int strsize)
{
	bool success = false;
#ifndef    WIN32
	DIR *usbpathp;
	struct dirent *entry;
	const char *basePath = "/media/";

	if((usbpathp = opendir(basePath)) == NULL)
	{
		tester->DLogTestMessage(1,"Cannot open /media for reading");
		return false;
	}

	while( 1 )
	{
		errno = 0;
		entry = readdir(usbpathp);
		if ( (entry == NULL) || (errno != 0) )
			break;
		// Properly mounted path begins with "RF16AUTOLB" and can be opened for reading
		if(strncmp(entry->d_name,"RF16AUTOLB",10) == 0)
		{
			DIR *rfPathp;

			// Check if it can be opened for reading - if yes, we have the path
			snprintf(USBFile, strsize, "%s%s/", basePath, entry->d_name);
			if((rfPathp = opendir(USBFile)) != NULL)
			{
				// Check if the directory has files in it - if it's empty, that's not the right path
				if(entry->d_ino == 0)
					continue;
				if( (!strcmp(entry->d_name, ".")) || (!strcmp(entry->d_name, "..")) )
					continue;

				// Found it, let's get the name and exit
				strncpy(USBPath,USBFile,sizeof(USBPath));
				success = true;
				closedir(rfPathp);
				break;
			}
		}
	}

	if(closedir(usbpathp) != 0)
	{
		tester->DLogTestMessage(1,"Error attempting to close /media.");
		return false;
	}
#endif /* !WIN32 */

	return success;
}


bool GetUsbPath(char *pathname, int strsize)
{
	bool success = true;
	if(strncpy(pathname,USBPath,strsize) == NULL)
		return false;
	return success;
}


bool PortIsOdd(RF16_PORT  port)
{
	return((port == RF16_PORT1)||(port == RF16_PORT3)||(port == RF16_PORT5)||(port == RF16_PORT7)||(port == RF16_PORT9)||(port == RF16_PORT11)||(port == RF16_PORT13)||(port == RF16_PORT15));

}

// Synchronize USB memory stick directory to save.
void SyncUsbMemStkDir()
{
	char basePath[512];
	std::string SysCmd;

	if(!GetUsbPath(basePath,sizeof(basePath))){
		tester->DLogTestMessage(1,"Cannot open /media/rf16AutoLb for synchroizing.");
		return;
	}

	// Synchronize directory to save files to USB memory stick.
	SysCmd = string("sync ") + basePath;
	system(SysCmd.c_str());
	return;
}

// This function reads 'LB_INFO.txt' file from USB memory stick.
// It also logs Load-Board info such as the SN#, CalDate, CalDueDate, Insertion Time-Stamp 
//  and Insertion Counts to the dataviewer.
// The file fromat has to match with the specification in order to read correctly.
void ReadLBInfoFile()
{
	#if defined Linux
		int BitIndex;
		char Path[512], basePath[512], MountPath[512], timeStamp[512] = "";
		char buf[1024];
		char SrNum[16], CalDate[16], CalDueDate[16], Str1[16];
		char SrNumInfo[512], CalDateInfo[512], CalDueDateInfo[512], 
			 TimeStampInfo[512], InsCntInfo[512];
		bool readSerialNum = false;
		bool readCalDate = false;
		bool readCalDueDate = false;
		bool readTimeStamp = false;
		struct stat sbuf;
		
		if(!GetUsbPath(basePath,sizeof(basePath))){
			tester->DLogTestMessage(1,"Cannot open /media/rf16AutoLb for reading.");
			return;
		}

		snprintf(MountPath, sizeof(MountPath), "/dev/nrpz0"); 
		stat(MountPath, &sbuf); 
		g_timeStamp = sbuf.st_ctime;
	
		snprintf(Path, sizeof(Path), "%sLB_INFO.txt", basePath);
		FILE *f = fopen( Path, "r" );
		if ( !f ) { 
			tester->DLogTestMessage(1,"Cannot open LB_INFO.txt for reading.");
			return;
		}
	
		assert( f );
		rewind( f );

		g_readInsertionCnt = false;
		g_readSwitchCnt = false;

		while ( !feof( f ) ){ // Skip lines untill it find a title: "Switch actuation Count:"
			fgets(buf, sizeof(buf), f);
			if(strncmp(buf, SerialNumHeader, strlen(SerialNumHeader))==0){ // Read "Board Serial Number:"
				if(sscanf(buf, "%15s %15s %15s %15s %*s",Str1, Str1, Str1, SrNum)==4){
					snprintf(SrNumInfo, sizeof(SrNumInfo), "AutoCal %s",  buf);
					tester->DLogTestMessage(1, SrNumInfo);
					tester->DLogInfo (SrNumInfo); 
					readSerialNum = true;
				}
			} // end if(SerialNumHeader)
	
			if(strncmp(buf, CalDateHeader, strlen(CalDateHeader))==0){ // Read "Calibration Date:"
				if(sscanf(buf, "%15s %15s %15s %*s",Str1, Str1, CalDate)==3) {
					snprintf(CalDateInfo, sizeof(CalDateInfo), "AutoCal %s",  buf);
					tester->DLogTestMessage(1, CalDateInfo);
					tester->DLogInfo (CalDateInfo); 
					readCalDate = true;
				}
			} // end if(CalDateHeader)
	
			if(strncmp(buf, CalDueDateHeader, strlen(CalDueDateHeader))==0){ // Read "Calibration Due Date:"
				if(sscanf(buf, "%15s %15s %15s %15s %*s",Str1, Str1, Str1, CalDueDate)==4){
					snprintf(CalDueDateInfo, sizeof(CalDueDateInfo), "AutoCal %s",  buf);
					tester->DLogTestMessage(1, CalDueDateInfo);
					tester->DLogInfo (CalDueDateInfo);
					readCalDueDate = true;
				}
			} // end if(CalDueDateHeader)
	
			if(strncmp(buf, TimeStampHeader, strlen(TimeStampHeader))==0){ // Read "Last Insertion Timestamp:"
				fgets(timeStamp, sizeof(timeStamp), f); // read the time-stamp of the last mount.
				readTimeStamp = true;
			}
	
			if(strncmp(buf, InsertionCntHeader, strlen(InsertionCntHeader))==0){ // Read "Insertion Count:"
				g_readInsertionCnt = true;
				fgets(buf, sizeof(buf), f); // read insertion counts from file.
				if(!(sscanf(buf, "%u", &g_InsertionCnt)==1)){ //SPR 161389
					g_readInsertionCnt = false;
				}
			} // end if(InsertionCntHeader)

			if(strncmp(buf, SwitchCntHeader, strlen(SwitchCntHeader))==0){ // Read "Switch actuation Count:"
				g_readSwitchCnt = true;
				for(BitIndex=0; BitIndex<=23; BitIndex++){
					fgets(buf, sizeof(buf), f); 
					if(!(sscanf(buf, "%15s %u", Str1, &g_AutoLBSwitchCnt[BitIndex])==2))  //SPR 161389
						g_readSwitchCnt = false;
				} // end For (bitIndex = 0 to 23)
			} // end if(SwitchCntHeader)
		} // end while

		fclose( f );
//		char tb[32];
//		char tb1[32];
		char * newTimeStamp = ctime(&g_timeStamp);
		
		if(newTimeStamp != 0 && timeStamp != 0 && strncmp(timeStamp, newTimeStamp, strlen(newTimeStamp))!=0) {
			g_InsertionCnt = g_InsertionCnt+1; // increment insertion count if two time-stamp are different.
		}

		if(!readSerialNum)
			tester->DLogTestMessage(1,"Cannot to read 'Board Serial Number: SN' Please check LB_INFO.txt file.");
		if(!readCalDate)
			tester->DLogTestMessage(1,"Cannot to read 'Calibration Date: DATE' Please check LB_INFO.txt file.");
		if(!readCalDueDate)
			tester->DLogTestMessage(1,"Cannot to read 'Calibration Due Date: DATE' Please check LB_INFO.txt file.");
		if(!readTimeStamp)
			tester->DLogTestMessage(1,"Cannot to read 'Last Insertion Timestamp:' Please check LB_INFO.txt file.");

		char * autoCalInsertStamp = ctime(&g_timeStamp);
		
		if (autoCalInsertStamp == 0)
		snprintf (TimeStampInfo, sizeof(TimeStampInfo), "AutoCal Insertion Time-Stamp: %s", "(null)\n");
		else
		snprintf (TimeStampInfo, sizeof(TimeStampInfo), "AutoCal Insertion Time-Stamp: %s", autoCalInsertStamp);
		
//		snprintf (TimeStampInfo, sizeof(TimeStampInfo), "AutoCal Insertion Time-Stamp: %s", ctime_r(&g_timeStamp, tb));
		tester->DLogTestMessage(1,TimeStampInfo);
		tester->DLogInfo (TimeStampInfo);

		if(!g_readInsertionCnt){
			tester->DLogTestMessage(1,"Cannot to read 'Insertion Count:' Please check LB_INFO.txt file.");
		}
		else{
			snprintf (InsCntInfo, sizeof(InsCntInfo), "AutoCal Insertion Counts: %d", g_InsertionCnt);
			tester->DLogTestMessage(1,InsCntInfo);
			tester->DLogInfo (InsCntInfo);
		}

		if(!g_readSwitchCnt){
			tester->DLogTestMessage(1,"Cannot to read 'Switch actuation Count:' Please check LB_INFO.txt file.");
			for(BitIndex=0; BitIndex<=23; BitIndex++)
				g_AutoLBSwitchCnt[BitIndex] = 0;
		}
	
		return;
	#endif
}

// Create a copy of LB_INFO.txt file, called LB_INFO_BAK.txt and
// save it to the USB memory stick.
void MakeBackupLbInfoFile()
{
	#if defined Linux
		char basePath[512], Path1[512], Path2[512],buf[1024];
		std::string buffer, SysCmd;
	
		if(!GetUsbPath(basePath,sizeof(basePath))){
			tester->DLogTestMessage(1,"Cannot open /media/rf16AutoLb for writing.");
			return;
		}
	
		snprintf(Path1, sizeof(Path1), "%sLB_INFO.txt", basePath);
		std::ifstream infile (Path1);
		if(!infile.is_open()){
			tester->DLogTestMessage(1,"Cannot open LB_INFO.txt file for reading.");
			return;
		}
	
		snprintf(Path2, sizeof(Path2), "%sLB_INFO_BAK.txt", basePath);
		FILE *f = fopen( Path2, "w" );
		if ( !f ){
			tester->DLogTestMessage(1,"Cannot open LB_INFO_BAK.txt for writing.");
			return;
		}
	
		assert( f );
		rewind( f );
	
		// This loop also performs dos2unix conversion on each line.
		while(!infile.eof()){ // Copy LB_INFO file to LB_INFO_BAK file. 
			std::getline(infile, buffer, '\n');
			if (buffer[buffer.length() - 1] == '\r') 
					buffer.replace(buffer.length() - 1, 1, ""); // remove 'cr' 
			snprintf(buf, sizeof(buf), "%s\n", buffer.c_str());
			fwrite(buf, 1, strlen(buf), f);
		}
	
		fclose( f );
		infile.close();

		return;
	#endif
}

// Rewrite LB_INFO.txt file and save it to the USB memory stick.
void WriteLbInfoFile()
{
	#if defined Linux
		char basePath[512], Path1[512], Path2[512],buf[1024];
		std::string buffer, SysCmd, SyncDir;
		int BitIndex, index;
		bool         writeTimeStamp = false;
		bool         writeInsertionCnt = false; 
		bool         writeSwitchCnt = false;

		// Dlog Switch counts....
		tester->DLogTestMessage(1,"Switch Actuation Count:");
		snprintf (buf, sizeof(buf), "S1: %d", g_AutoLBSwitchCnt[0]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "S2_1: %d, S2_2: %d, S2_3: %d", g_AutoLBSwitchCnt[1], g_AutoLBSwitchCnt[2], g_AutoLBSwitchCnt[3]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "S2_4: %d, S2_5: %d, S2_6: %d", g_AutoLBSwitchCnt[4], g_AutoLBSwitchCnt[5], g_AutoLBSwitchCnt[6]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "S3_1: %d, S3_2: %d, S3_3: %d", g_AutoLBSwitchCnt[7], g_AutoLBSwitchCnt[8], g_AutoLBSwitchCnt[9]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "S3_4: %d, S3_5: %d, S3_6: %d", g_AutoLBSwitchCnt[10], g_AutoLBSwitchCnt[11], g_AutoLBSwitchCnt[12]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "S4: %d", g_AutoLBSwitchCnt[13]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "S5: %d", g_AutoLBSwitchCnt[14]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "S6: %d", g_AutoLBSwitchCnt[15]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "S7_1/S8_1: %d, S7_2/S8_2: %d, S7_3/S8_3: %d", g_AutoLBSwitchCnt[16], g_AutoLBSwitchCnt[17], g_AutoLBSwitchCnt[18]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "S7_4/S8_4: %d, S7_5/S8_5: %d, S7_6/S8_6: %d", g_AutoLBSwitchCnt[19], g_AutoLBSwitchCnt[20], g_AutoLBSwitchCnt[21]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "S9: %d", g_AutoLBSwitchCnt[22]);
		tester->DLogTestMessage(1, buf);
		snprintf (buf, sizeof(buf), "A9: %d", g_AutoLBSwitchCnt[23]);
		tester->DLogTestMessage(1, buf);

		if(!GetUsbPath(basePath,sizeof(basePath))){
			tester->DLogTestMessage(1,"Cannot open /media/rf16AutoLb for writing.");
			return;
		}

		snprintf(Path1, sizeof(Path1), "%sLB_INFO_BAK.txt", basePath);
		std::ifstream infile (Path1);
		if(!infile.is_open()){
			tester->DLogTestMessage(1,"Cannot open LB_INFO_BAK.txt file for reading.");
			return;
		}
		
		snprintf(Path2, sizeof(Path2), "%sLB_INFO.txt", basePath);
		FILE *f = fopen( Path2, "w" );
		if ( !f ){
			tester->DLogTestMessage(1,"Cannot open LB_INFO.txt for writing.");
			return;
		}
	
		assert( f );
		rewind( f );
	
		while(!infile.eof()){ // Copy and update LB_INFO_TEMP file. 
			std::getline(infile, buffer, '\n');
			snprintf(buf, sizeof(buf), "%s\n", buffer.c_str());
			fwrite(buf, 1, strlen(buf), f);
			
			if(strncmp(buf, TimeStampHeader, strlen(TimeStampHeader))==0){
				std::getline(infile, buffer, '\n');
				
				char *timeStampStr = ctime(&g_timeStamp);
				if (timeStampStr == 0)
					snprintf(buf, sizeof(buf), "%s", "(null)\n");
				else
					snprintf(buf, sizeof(buf), "%s", timeStampStr); // Update Insertion Time-Stamp.
//                char tb[32];
//				snprintf(buf, sizeof(buf), "%s", ctime_r(&g_timeStamp, tb)); // Update Insertion Time-Stamp.
				fwrite(buf, 1, strlen(buf), f);
				writeTimeStamp = true;
			}
            
			if(strncmp(buf, InsertionCntHeader, strlen(InsertionCntHeader))==0){
				if(g_readInsertionCnt){
					std::getline(infile, buffer, '\n');
					snprintf (buf, sizeof(buf), "%d\n", g_InsertionCnt); // Update insertion count number.
					fwrite(buf, 1, strlen(buf), f);
					writeInsertionCnt = true;
				}
			}

			if(strncmp(buf, SwitchCntHeader, strlen(SwitchCntHeader))==0){
				if(g_readSwitchCnt){
					std::getline(infile, buffer, '\n');
					snprintf (buf, sizeof(buf), "S1:\t%d\n", g_AutoLBSwitchCnt[0]); 
					fwrite(buf, 1, strlen(buf), f);
					index = 1;
					for(BitIndex=1; BitIndex<=6; BitIndex++){
						std::getline(infile, buffer, '\n');
						snprintf (buf, sizeof(buf), "S2_%d:\t%d\n",index, g_AutoLBSwitchCnt[BitIndex]);
						fwrite(buf, 1, strlen(buf), f);
						index++;
					}
					index = 1;
					for(BitIndex=7; BitIndex<=12; BitIndex++){
						std::getline(infile, buffer, '\n');
						snprintf (buf, sizeof(buf), "S3_%d:\t%d\n",index, g_AutoLBSwitchCnt[BitIndex]);
						fwrite(buf, 1, strlen(buf), f);
						index++;
					}
					std::getline(infile, buffer, '\n');
					snprintf (buf, sizeof(buf), "S4:\t%d\n", g_AutoLBSwitchCnt[13]);
					fwrite(buf, 1, strlen(buf), f);
					std::getline(infile, buffer, '\n');
					snprintf (buf, sizeof(buf), "S5:\t%d\n", g_AutoLBSwitchCnt[14]);
					fwrite(buf, 1, strlen(buf), f);
					std::getline(infile, buffer, '\n');
					snprintf (buf, sizeof(buf), "S6:\t%d\n", g_AutoLBSwitchCnt[15]);
					fwrite(buf, 1, strlen(buf), f);
					index = 1;
					for(BitIndex=16; BitIndex<=21; BitIndex++){ // S7 and S8 both use the same bits
						std::getline(infile, buffer, '\n');
						snprintf (buf, sizeof(buf), "S7_%d:\t%d\n",index, g_AutoLBSwitchCnt[BitIndex]);
						fwrite(buf, 1, strlen(buf), f);
						index++;
					}
					index = 1;
					for(BitIndex=16; BitIndex<=21; BitIndex++){ // S7 and S8 both use the same bits
						std::getline(infile, buffer, '\n');
						snprintf (buf, sizeof(buf), "S8_%d:\t%d\n",index, g_AutoLBSwitchCnt[BitIndex]);
						fwrite(buf, 1, strlen(buf), f);
						index++;
					}
					std::getline(infile, buffer, '\n');
					snprintf (buf, sizeof(buf), "S9:\t%d\n", g_AutoLBSwitchCnt[22]);
					fwrite(buf, 1, strlen(buf), f);
					std::getline(infile, buffer, '\n');
					snprintf (buf, sizeof(buf), "A9:\t%d\n", g_AutoLBSwitchCnt[23]);
					fwrite(buf, 1, strlen(buf), f);
					writeSwitchCnt = true;
				} // end if(g_readSwitchCnt)
			} // end if(SwitchCntHeader)
		}// while (!eof)

		fclose( f );
		infile.close();

		if(!writeTimeStamp)
			tester->DLogTestMessage(1,"Cannot write 'Last Insertion Timestamp:' Please check LB_INFO.txt file.");
		if(!writeInsertionCnt)
			tester->DLogTestMessage(1,"Cannot write 'Insertion Count:' Please check LB_INFO.txt file.");
		if(!writeSwitchCnt)
			tester->DLogTestMessage(1,"Cannot write 'Switch actuation Count:' Please check LB_INFO.txt file.");

        return;
	#endif
}



