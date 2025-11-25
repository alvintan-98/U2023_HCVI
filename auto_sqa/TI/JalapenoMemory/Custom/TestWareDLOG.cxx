// ****************************************************************************
// * LTX FUSION VX250 Memory Test Program - V1.0
// * Suported in enVision R10.8.3.1  - released in Kfab 1/30/2002
// *
// * TI PROPRIETARY - The code whithin this file is the property of 
// * Texas Instruments, Incorporated  - Sat Jan 19 12:05:03 CST 2002
// *
// * TESTER MODEL: LTX FUSION VX250 250 MHz
// * TESTER FILE: JALA35B4/PUTFILENAMEHERE.cxx
// *
// * Functions Declared:
// * Functions called:
// * Globals used:
// * Dependencies:
// * Comments:
// *
// *
// * PLEASE BE COURTEOUS TO YOUR COLLEAGUES, please log any changes here, 
// * and add the same comments when you check the file in.  There are
// * scripts running that use these comments.  Thanks.
// *
// * Revision History:
// * SivaP       1/19/2002       Created for TI By Siva Paramanandam. 
//******************************************************************************
//
//  Module : TestWareDLOG.cxx
//  Purpose: Source file for TestWareDLOG
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include <ev_datalog.hxx>
#include <MemoryBitMap.hxx>
#include <VirtArray.hxx>
#include <ev_ns.hxx>
#include <time.h>
#include <sys/timeb.h>
#include <sys/stat.h>
#include <stdio.h>
#if defined (GCC)
#include <mtplib/ev_iostream.hxx>
#else 
#include <iostream.h>
#endif
#include <string.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <evxa/ProgramControl.hxx>
#include <expr.hxx>
#include <RedundancySupport.hxx>
#include <tm_globals.hxx> //cool bag of goodies.
#include <register_names.h>



#include "TestWareDLOG.hxx"
#include "TestWareDLOG.mid"

//OK, OK... so This is BAD programming... So shoot me. SKPY
extern evS_RedundancyContainer RedundancyInfo; 

#define FILEMASK  0666
#define SWAPHARDSOFTBINS   1

const int   FastAckRetryTime = 2;
const int   SlowAckRetryTime = 20;
const int   NumFastAckRetries = 2;
const int   NumSlowAckRetries = 360;
const int   DEBUG = 0;
const int   CHEETAH = 1;
const int   LOG_TWSTRINGS = 1;
const int   BUFSIZE = 4096;
//const int   NUMBEROFBIDS = 4;
const int   TW_BUFFER_LIMIT = 4032; //Actually 4096, but why push it?
const char *VENDOR_FILE_ENVAR = "VX250_OCR_V2TI";
const char *TEST_CONTROLLER_ENVAR = "HOST";
const char *TW_SMS_ENVAR = "VX250_CHILD_LOT";
const char *TW_SCRIBE_ENVAR = "VX250_SCRIBE_LOT";
const char* TestWareInput  = "/tmp/tester_out";
const char* TestWareOutput = "/tmp/tester_in";
const char* DieNumFile  = "/tmp/dienumber";
const char* TW_BASE_SETUP_DIR = "/testware/setup/";
const char* FLAG_SET = "TRUE";
const char* FLAG_CLEAR = "FALSE";
TestheadConnection *cxnPtr = NULL;  
ProgramControl *Program = NULL;
char Dmsg[BUFSIZE];
char WaferID[BUFSIZE];
int firstwafer = 1;
int waferstarted = 0;
int TWtimedout = 0;
int SerialNum = 0;
int xcoord; 
int ycoord; 
int PCMNumber = 0;
int CheetahFailingTests = 0;
int NUMMOSTDEAD = 17;
double PCM_V1=0.0;
double PCM_I1=0.0;
double PCM_V2=0.0;
double PCM_I2=0.0;



//------------------------------------------------------------------------------

enum EV_WaferStatus {
   EV_WAFER_START,
   EV_WAFER_END,
   EV_LOT_START,
   EV_CONTINUE,
   EV_ERROR
};

EV_WaferStatus GetWaferStatus() {
  char buff[256];
  FILE *ifp;
  char *waferstat;
  char *sites;
  char *dienum; 

  if ((ifp = fopen(DieNumFile,"r")) != NULL ) {

    fgets(buff,255,ifp);
    fclose(ifp);

    sites = strtok(buff,", :");
    int numsites = atoi(sites);
    for (int ii=0 ; ii< numsites; ii++) {
      dienum = strtok(NULL,", :");
      SerialNum = atoi(dienum);
      if (SerialNum == 1) return EV_WAFER_START;
    }

    waferstat = strtok(NULL,":");
    if (waferstat != NULL) {
      if (strstr(waferstat, "FIRST")) return EV_WAFER_START;
      else if  (strstr(waferstat, "LAST"))  return EV_WAFER_END;
      else if  (strstr(waferstat, "LOT")) return EV_LOT_START;
      else if  (strstr(waferstat, "CONT")) return EV_CONTINUE;   
    }
  }

  return EV_ERROR; 
}

boolean UpdateSpec(char * Spec, char * value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];

   sprintf(ExprToSend, "%s->%s",value,Spec);
   if (DEBUG) fprintf(stderr, "UpdateSpec: Attempting to set %s = %s\n",Spec,value);

   if (InstantExpr((const char *)Spec, EXPR_BOOLEAN, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_BOOLEAN,result,ExprToRecieve,BUFSIZE)) {
          printf("Set Spec:  %s\n\n",ExprToSend);
          return TRUE;
       }
   } else {
       if (DEBUG) printf("****WARNING:following spec is not declared: %s\n",Spec);
   }
  return FALSE;
}

double GetGlobalSpec(char * Flag, char * value) {
   char ExprToRecieve[BUFSIZE];
   double result;

   if (InstantExpr((const char *)Flag, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) {
        strcpy (value, ExprToRecieve);
        return result;
   }
   else return -1.0;
}

boolean UpdateTestFlag(char * Flag, char * value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   static char LastUpdatedFlag[BUFSIZE];

   //If we are storing same result as last time, OR results.  IE don't update if already TRUE;
      if (InstantExpr((const char *)Flag, EXPR_BOOLEAN, result,  ExprToRecieve, BUFSIZE)) 
	if(strstr(ExprToRecieve,FLAG_SET)) return TRUE;

   sprintf(ExprToSend, "%s->%s",value,Flag);
   if (DEBUG) fprintf(stderr, "UpdateTestFlag: Attempting to set %s = %s\n",Flag,value); 

   if (InstantExpr((const char *)Flag, EXPR_BOOLEAN, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_BOOLEAN,result,ExprToRecieve,BUFSIZE)) {
	  printf("Set flag:  %s\n\n",ExprToSend);
	  strcpy(LastUpdatedFlag, Flag);
       }
   } else if (DEBUG) printf("****WARNING:following test flag is not declared as a spec: %s\n",Flag);

   if (CHEETAH) {
     if (strstr(ExprToRecieve,"TRUE")) {
	CheetahFailingTests++;
        sprintf(ExprToSend, "%d->%s",CheetahFailingTests,"CheetahFailTests");
        if (!(InstantExpr((const char *)ExprToSend,EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)))
		 printf("****WARNING: \"CheetahFailTests\" flag could not be updated\n");
        if ( CheetahFailingTests > NUMMOSTDEAD ) {
           sprintf(ExprToSend, "TRUE->%s","MostDead");
           if (!(InstantExpr((const char *)ExprToSend,EXPR_BOOLEAN,result,ExprToRecieve,BUFSIZE)))
		 printf("****WARNING: \"MostDead\" flag could not be updated\n");
	}
     }
   }
  return TRUE;
}

int WriteToPgmOut(char *twstatus) {
  FILE *ofp;
 
 if ((ofp = fopen("/tmp/program_out","w")) != NULL )  {
   fprintf(ofp, "%s", twstatus);
   fclose(ofp);
 } else return 1;
 
 return 0;
}
 
boolean TestWareRead( void ) {
    char inbuffer[BUFSIZE];
    int fd;
    int read_size = 0;

    if ( (fd = open (TestWareInput, (O_RDONLY | O_NDELAY))) != -1 ) {
      read_size = (read(fd, inbuffer, BUFSIZE));
      close(fd);

      if ( read_size == 0 ) {
         if (DEBUG)  
	     cerr << "TestWareRead: Error - no ACK from TestWare. \n " << endl;
         return (FALSE);
      } else {
         if (DEBUG) 
	     cerr << "TestWareRead: Success - Recieved ACK from TestWare. \n " << endl;
         return (TRUE);
      }
    } else {
      cerr << "Failed to open Testware pipe" << TestWareInput << " for reading.\n";
      return (FALSE);
    }

} // TestWareRead */

boolean TestWareWrite() {
   int fd;

   if (LOG_TWSTRINGS) cerr << "TestWareWrite: Trying to send:\n\n " << Dmsg << endl;

   if (!waferstarted) {
	cerr << "Not sending Dmsg because we haven't sent a valid S message... Debug mode" << endl;
        memset(Dmsg,'\0',sizeof(Dmsg)); //Clear Dmsg if successful send.
	return TRUE;
   }

   if (TWtimedout) { 
	cerr << "Not sending Dmsg because Testware Timed out for this die... " << endl;
        memset(Dmsg,'\0',sizeof(Dmsg)); //Clear Dmsg if successful send.
	return TRUE;
   }

   if ((fd = open (TestWareOutput, (O_WRONLY | O_SYNC | O_APPEND), FILEMASK)) != -1)  {
     write(fd, Dmsg, strlen(Dmsg));
     close(fd);

      if(!TestWareRead()) {
	if (DEBUG) cerr << "TestWareWrite: Error - no ACK from TestWare." << endl;
	int retry = 1;
     	sleep (FastAckRetryTime);
	while (!TestWareRead())  {
	   if (DEBUG) cerr << "TestWareWrite: Error - Retry # " << retry << 
		" STILL no ACK from TestWare" << retry << "\n" << endl;
     	   if (retry < NumFastAckRetries)
		sleep (FastAckRetryTime);
	   else if (retry < NumSlowAckRetries + NumFastAckRetries) 
		sleep (SlowAckRetryTime);
	   else {
		WriteToPgmOut("NACK");
		TWtimedout = 1;
		return FALSE;
	   }
	   retry++;
	}
      }
   } else {
     cerr << "Failed to open TestWare Pipe " << TestWareOutput << " for writing.\n";
     WriteToPgmOut("NACK");
     return FALSE;
   }
   memset(Dmsg,'\0',sizeof(Dmsg)); //Clear Dmsg if successful send.
   WriteToPgmOut("ACK");
   TWtimedout = 0;
   return TRUE;
} // TestWareWrite */

boolean AddToDmsg( int X, int Y, int site, const char *formatstr, ... )
{  char buffer[BUFSIZE];
   boolean result = FALSE;

   va_list argp;
   va_start(argp, formatstr);
   int nPrinted = vsprintf(buffer, formatstr, argp);
   va_end(argp);

   if (strlen(Dmsg) == 0) 
	sprintf (Dmsg, "D PROBER=1 X=%d Y=%d SITE=%d ", X, Y, site) ;

   if ((strlen(Dmsg) + strlen(buffer)) > TW_BUFFER_LIMIT ) {
	if (!TestWareWrite()) return FALSE;
   	sprintf (Dmsg, "D PROBER=1 X=%d Y=%d SITE=%d ", X, Y, site);
   }
   strcat(Dmsg, buffer); 
   return TRUE;
} /* AddToDmsg */


static int GetScale(const float value)
// for throughput, start at 12, go down to -15?
{
    if(value == 0.0)
        return 0;

    int scale_factor = -15;
    for (scale_factor = -15; scale_factor <= 12; scale_factor += 3)
    {
        double tmp = fabs(value) * pow(10.0,scale_factor);

        // allow for rounding error when value nearly 1.0...
        if (tmp >= 0.9999994999 && tmp < 1000.0)
            break;
    }
    if (DEBUG) fprintf(stderr, "GetScale(): value = %12.10f    scale_factor = %d\n",
        value, scale_factor);

    return(scale_factor);
}

void DelPgmPtr() {
   if (cxnPtr) {
      delete cxnPtr;
      cxnPtr = NULL;
   }
   if (Program) {
      delete Program;
      Program = NULL;
   }
   return;
}

boolean GetPgmPtr(char *testerName, int head = 1) {
   DelPgmPtr();
   if (cxnPtr == NULL && Program == NULL) {
	cxnPtr =  new TestheadConnection(testerName, head);
        if (cxnPtr->getStatus() !=  EVXA::OK) {
          fprintf(stderr, "ERROR in TestheadConnection constructor:%s\n%s\n", cxnPtr->getStatusBuffer(), testerName);
	  DelPgmPtr();
          return FALSE;
        }
        Program =  new ProgramControl(*cxnPtr);
        if (Program->getStatus() !=  EVXA::OK) {
          fprintf(stderr, "ERROR in ProgramControl constructor:%s\n", Program->getStatusBuffer());
	  DelPgmPtr();
          return FALSE;
        }
   }
  return TRUE;
}
boolean EndWafer() {
  //If we ever probed a wafer.
  if (waferstarted) {
   sprintf(Dmsg, "E PROBER=1"); 
   if (!TestWareWrite()) {
      cout << "TestWareDLOG: ERROR - couldn't send a wafer end to Testware." << endl;
      return FALSE;
   }
   if (DEBUG) cout << "TestWareDLOG: Success - sent a wafer end to Testware." << endl;
   waferstarted = 0;
  }
 return TRUE;
}

int VendorScribe(char *WID) {
  FILE *infile;
  char buff[BUFSIZE];
  char *vendor;
  char ScribeFname[BUFSIZE];

  if ( getenv(VENDOR_FILE_ENVAR) == NULL) {
      fprintf  ( stderr, "VendorScribe::ERROR Can't get Environment Variable: %s\n", VENDOR_FILE_ENVAR);
      return 0;
  }

  strcpy (ScribeFname,getenv(VENDOR_FILE_ENVAR));
  if ((infile=fopen(ScribeFname, "r")) !=NULL) {
    fgets(buff,256 ,infile);
    while (!feof(infile)) {
        vendor = strtok(buff," ,");
        if (!strcmp(vendor,WID)) {
           strcpy(WID, strtok(NULL, " ,"));
           fprintf(stderr,"VendorScribe::Found a match! TI Scribe =  %s\n", WID);
           return 1;
        }
        fgets(buff,256,infile);
    }
  } else {
    fprintf(stderr, "Can't open file %s\n",ScribeFname);
    return 0;
  }
  fprintf(stderr, "Can't find Vendor Scribe in file %s\n",ScribeFname);
  return 0;
}

boolean NewWafer() {
   static char TestWareDevice[16];
   static char *Fabcode, *LotNum, *Wafer, *Chksum;
   static char wafer_rotation[16];
   static char *hostnamestr = "";
   static char SmsLotNum[16];
   static char ScribeLotNum[16];
   static char TwSmsLotNum[16];
   static char TwScribeNum[16];
   char program_name[16];
   char buffer[BUFSIZE];
   FILE *wmap;
   char wmap_path[BUFSIZE];

   //If there wasn't a previous wafer, or if we just finished a lot...
   if (firstwafer && !waferstarted) {

     //Get the testware device name first.  Need it to get Rotation next.
     if (EV_CURTP->GetProgName()) strcpy(TestWareDevice, EV_CURTP->GetProgName());
     else strcpy(TestWareDevice,"XXXXXXXX");
     if (DEBUG) cout << "Current TestWareDevice" << TestWareDevice << "\n" << endl;

     //Get rotatoion.
     strcat(wmap_path, TW_BASE_SETUP_DIR);
     strcat(wmap_path, TestWareDevice);  //directory should be TestWareDevice name,
     strcat(wmap_path, "/wafer.map");    //Get the wafer.map file

     if ((wmap = fopen(wmap_path,"r")) != NULL)
     {
       fscanf(wmap, "PROG=%s\n", program_name);     //get program name
       fscanf(wmap, "FLAT=%s\n", wafer_rotation);   //get rotation
       fclose(wmap);
     } else  { 
       printf("Can't open file %s\n",wmap_path);
       //return FALSE;
       //Temporary hack because no wafer.map in EBT SKPY 12/12/00
       sprintf(wafer_rotation, "1");
     }

    //Get Tester Name in hostnamestr
    if (getenv(TEST_CONTROLLER_ENVAR)) strcpy(hostnamestr,getenv(TEST_CONTROLLER_ENVAR)); 

    if (hostnamestr != NULL && !strstr(hostnamestr,"pt")) {
       if (EV_CURTP->GetUser()) {
         strcpy(hostnamestr, EV_CURTP->GetUser());
         strcat(hostnamestr, "_sim");
       } else strcpy(hostnamestr, "skpy_sim");
    }
    if(DEBUG) printf("hostnamestr set to  %s\n",hostnamestr);

    //Experimenting with commands... SKPY 12/01/00
    if (EV_CURTP->GetPower()!=0) printf("GetPower() returned %d\n", (EV_CURTP->GetPower()) ? 1:0);
    if (EV_CURTP->GetTestMode()!=0) printf("GetTesterMode() returned %d\n", EV_CURTP->GetTestMode());

    firstwafer = 0;
   } //End if(firstwafer)

   //Many different ways to get SMS and Scribe lot numbers in Kilby --  This is an attempt
   //To handle all options cleanly and abort probing.  If we send a bad S message to testware,
   //causes prober to stop.

   /*    1) Numbers are for illustration purposes, represent valid data
	 2) you can distinguish Error A, B, or C from Testware start Message Error (testware doesn't like XXXXXXX) 
         3) Note: Asking the opertor for anything is an Automation No No...
	 4) A testware barf will stop prober avoiding 12 hours of hang until operator notices...

	 LotId	  WaferID       EnvSMS  EnvScr -> SMSLotNum   ScribeLot  NewWaferID

	 //Testware didn't pass us anything
	 XXXXXXX  D-XXXXXXX-99  NotSet  NotSet    XXXXXXX     XXXXXXX    D-XXXXXXX-99       Error Condition A
	 XXXXXXX  D-9999999-99  NotSet  NotSet    9999999     9999999    D-9999999-99	    TI Scribe No Child
	 8888888  D-9999999-99  NotSet	NotSet    8888888     9999999    D-9999999-99	    TI scribe W/ child 
	 8888888  D-XXXXXXX-99  NotSet  NotSet    8888888     8888888    D-8888888-99	    Engineering, use slotnum

	 //Testware passed us something.  If Scribe is on, Use it instead of EnvScr
	 DontCare 123456789012  NotSet  DontCare  Lookup      Lookup     D-Lookup-Lu	    Vendor Scribe No child  
	 DontCare 123456789012  8888888 DontCare  8888888     Lookup     D-Lookup-Lu	    Vendor Scribe W/ child 
	 DontCare D-9999999-99  NotSet  DontCare  9999999     9999999    D-9999999-99	    TI Scribe No child  
	 DontCare D-9999999-99  8888888 DontCare  8888888     9999999    D-9999999-99	    TI Scribe No child  

	 DontCare D-XXXXXXX-99  8888888 9999999   8888888     9999999	D-9999999-99	    Lot Control Child 
											    and Scribe use slotnum
	 DontCare D-XXXXXXX-99  8888888 NotSet    8888888     XXXXXXX   D-XXXXXXX-99 	    Error Condition B
	 DontCare D-XXXXXXX-99  NotSet  9999999   XXXXXXX     9999999   D-9999999-99	    Error Condition C


       if WaferID has no - 
		lookup()
       if WaferID has no - 
		error
		WaferId = "X-XXXXXXX-XX-F2"
	   	
	 Split WaferID into fabcode, Lotnum,  wafnum
	 
         if EnvSMS=NotSet && EnvScr=NotSet
	      if WaferID has -
	          scribeLot = WaferId
		  if LotId  
			SMSLotNum = LotId
		  else 
			SMSLotNum = ScribeLot
		  if scribeLot has XXX
			ScribeLot = SMSLotNum
         else 		
	      if WaferID has XXX
		  ScribeLot = WaferId
		  SMSLotNum = ScribeLot

		  if EnvSMS
		        SMSLotNum = EnvSMS
		  if EnvScr
			ScribeLot = EnvScr
		 
	      else if WaferID has - 
		 scribeLot = WaferId
		 if EnvSMS
                        SMSLotNum = EnvSMS
                 else 
                        SMSLotNum = ScribeLot

	      else if WaferID has 12 chars
		 scribeLot = Lookup
	         if EnvSMS
                        SMSLotNum = EnvSMS
                 else
                        SMSLotNum = ScribeLot

	      else error
		 SMSLotNum = "XXXXXXX"
		 ScribeLot = "XXXXXXX"
       end BIG else

	NewWaferID = fabcode-ScribeLot-wafnum
	LotId = SMSLotNum

*/

                        //EV_CURTP->SetWaferId(wafer_ID);

   if (EV_CURTP->GetWaferId()) strcpy(WaferID, EV_CURTP->GetWaferId());
   
   int rslt = 1;
   if ( WaferID != NULL && !strstr(WaferID, "-"))
	rslt = VendorScribe(WaferID); 

   if (rslt == 0 || WaferID == NULL || !strstr(WaferID, "-")) strcpy(WaferID,"X-XXXXXXX-XX-F2");

   
   strcpy(buffer, WaferID);
   Fabcode = strtok(buffer,"-"); //Get pointers 
   LotNum = strtok(NULL,"-");
   Wafer = strtok(NULL,"-");
   Chksum = strtok(NULL,"-");
   if (DEBUG) cout << "Pulled following out of WaferId: Fabcode =" << Fabcode <<
	      " LotNum = " << LotNum << " WaferNum = " << Wafer << " Chksum = " << 
	      Chksum << endl;

   memset(TwSmsLotNum,'\0',sizeof(TwSmsLotNum)); //Clear TwSmsLotNum 
   memset(TwScribeNum,'\0',sizeof(TwScribeNum)); //Clear TwScribeNum 
   if ( getenv(TW_SMS_ENVAR) != NULL) strcpy(TwSmsLotNum, getenv(TW_SMS_ENVAR));
   if ( getenv(TW_SCRIBE_ENVAR) != NULL) strcpy(TwScribeNum, getenv(TW_SCRIBE_ENVAR));
	
   if ( !strlen(TwScribeNum) && !strlen(TwSmsLotNum) ) { //TW env flags NOT set
     if (strstr(WaferID, "-")) {
    	strncpy(ScribeLotNum,LotNum,7);
   	if (EV_CURTP->GetLotId()) strncpy(SmsLotNum,EV_CURTP->GetLotId(),7);
   	else strncpy(SmsLotNum,LotNum,7);
   	if (DEBUG) cout << "Pulled following SmsLotNum" << SmsLotNum << endl;
       	if (strstr(ScribeLotNum,"XXX")) {
   	   cout << "\n\n****** WARNING! ******* Looks like OCR is turned OFF!" << endl;
   	   cout << "****** WARNING! ******* Using SLOT NUMBER for wafer number!" << endl;
	   strcpy(ScribeLotNum,SmsLotNum);
	}
     }	  
   } else { //TW env flags set
     cout << "\n\n****** WARNING! ******* Got Some Lot Control values. " <<endl;
     if (strstr(WaferID, "XXX")) {
	if (strlen(TwScribeNum)) strncpy (ScribeLotNum,TwScribeNum,7);
	else strncpy(ScribeLotNum,LotNum,7);

	if (strlen(TwSmsLotNum )) strncpy (SmsLotNum,TwSmsLotNum,7);
   	else strncpy(SmsLotNum,LotNum,7);

     } else if (strstr(WaferID, "-")) {
	cout << "\n\n****** WARNING! ******* using OCR for scribe number " <<endl;
	cout << "\n\n****** WARNING! ******* And Lot Control value for SMS lot number " << endl;

	strncpy(ScribeLotNum,LotNum,7);

	if  (strlen(TwSmsLotNum )) strncpy (SmsLotNum,TwSmsLotNum,7);
	else strncpy (SmsLotNum,ScribeLotNum,7);

     } else {
	cout << "\n\n****** WARNING! ******* Couldn't figure out the scribe ID ...." <<endl;

	if (strlen(TwScribeNum )) strncpy (ScribeLotNum,TwScribeNum,7);
	else strncpy(ScribeLotNum, "XXXXXXX",7);
	if (strlen(TwSmsLotNum )) strncpy (SmsLotNum,TwSmsLotNum,7);
        strncpy(SmsLotNum, "XXXXXXX",7);
     }
   } //TW env flags set



  //Get program name and wafer rotation from wafer.map file
   sprintf(WaferID, "%1s-%7s-%2s", Fabcode, ScribeLotNum, Wafer);
   if (Chksum != NULL) { 
	char buff[BUFSIZE];
	sprintf(buff,"-%2s",Chksum);
	strcat(WaferID,buff);
   }
   if (strchr(WaferID,'X') == NULL) {
      sprintf(Dmsg, "S PROBER=1 PROG=%s LOT=%s SLID=%s ROT=%s TESTER=%s", TestWareDevice, 
	  SmsLotNum ,WaferID, wafer_rotation, hostnamestr);

      if (DEBUG) cout << "Sending the following S message: \n " << Dmsg << "\n" << endl;
      waferstarted = 1;
      if (!TestWareWrite()) return FALSE; //Send the Dmsg, and bug out if error
      cout << "TestWareDLOG: Success - sent a wafer start to Testware." << endl;
   }

  //Update info for ESDA 
  EV_CURTP->SetLotId(SmsLotNum);
  EV_CURTP->SetWaferId(WaferID);

  return TRUE;
}

boolean BuildDieID (char* dieidstr){
   double result;
   char ExprToRecieve[BUFSIZE];
   int fablot,wafer,x,y,bin,fabcode;




        if ((InstantExpr("LotID",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)))
	{
  	  if (DEBUG) printf("Pulling LotID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	  fablot = (int) (result / 1);
          if ((InstantExpr("WaferID",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
  	    if (DEBUG) printf("Pulling WaferID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	    wafer = atoi(ExprToRecieve);
          }
          if ((InstantExpr("xID",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
  	    if (DEBUG) printf("Pulling xID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	    x = atoi(ExprToRecieve);
          }
          if ((InstantExpr("yID",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
  	    if (DEBUG) printf("Pulling yID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	    y = atoi(ExprToRecieve);
          }
          if ((InstantExpr("BinID",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
  	    if (DEBUG) printf("Pulling BinID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	    bin = atoi(ExprToRecieve);
          }
          if ((InstantExpr("FabCodeID",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
            if (DEBUG) printf("Pulling FabCodeID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
            fabcode = atoi(ExprToRecieve);
          }
	} else {
		 printf("****ERROR: \"DieID\" flags could not be read\n");
		return FALSE;
        }


        sprintf(dieidstr,"%7.7d:%2.2d:%2.2d:%2.2d:%1.1d",fablot,wafer,x,y,bin);
   return TRUE;
}
boolean SendBitCounts (){
   double result;
   char ExprToRecieve[BUFSIZE];
   int bitcnt;
   int site = 1;
	//Vdoujour bitcounts
        if ((InstantExpr("bitcnt_L2cache_bitmap",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " L2CACHE_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_L2cache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_L2tag_bitmap",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " L2TAG_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_L2tag_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_Dcache_bitmap",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " DCACHE_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_Dcache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_Icache_bitmap",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " ICACHE_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_Icache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
	//Vmin bitcounts
        if ((InstantExpr("bitcnt_Icache_Vmin",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " L2CACHE_VMIN_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_L2cache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_Dcache_Vmin",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " L2TAG_VMIN_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_L2tag_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_L2tag_Vmin",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " DCACHE_VMIN_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_Dcache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_L2cache_Vmin",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " ICACHE_VMIN_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_Icache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
	//Vnom bitcounts
        if ((InstantExpr("bitcnt_Icache_Vnom",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " L2CACHE_VNOM_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_L2cache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_Dcache_Vnom",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " L2TAG_VNOM_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_L2tag_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_L2tag_Vnom",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " DCACHE_VNOM_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_Dcache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_L2cache_Vnom",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " ICACHE_VNOM_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_Icache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
	//Vmax bitcounts
        if ((InstantExpr("bitcnt_Icache_Vmax",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " L2CACHE_VMAX_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_L2cache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_Dcache_Vmax",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " L2TAG_VMAX_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_L2tag_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_L2tag_Vmax",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " DCACHE_VMAX_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_Dcache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}
        if ((InstantExpr("bitcnt_L2cache_Vmax",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {
		bitcnt = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " ICACHE_VMAX_BITCNT=%d",bitcnt); 
  	        if (DEBUG) printf("Pulling bitcnt_Icache_bitmap got result = %f, and ExprToRecieve = %s\n",
			result,ExprToRecieve);
	   }
	}

   return TRUE;
}
boolean CheckForAlarms() {
   int              result;

   //Get the actual enumeration for this register using expression processor.
#if defined(VX4)
   result = 0;
#else
   result = read_int((reg_names)ABSTATUS, "ETIC_simulation", __FILE__, __LINE__);
#endif
   result &= 0x0000003f;
   if (result) {
        printf ("\n********************************************************************\n");
        printf ("CheckForAlarms::The following Supplies have hit thier clamp limits: ");
        if (result & 0x00000001) printf("DUTP0 ");
        if (result & 0x00000002) printf("DUTP1 ");
        if (result & 0x00000004) printf("DUTP2 ");
        if (result & 0x00000008) printf("DUTP3 ");
        if (result & 0x00000010) printf("CPMU0 ");
        if (result & 0x00000020) printf("CPMU1 ");
        printf ("\n********************************************************************\n");

        return TRUE;
   }
   return FALSE;
}



//------------------------------------------------------------------------------
void TestWareDLOG::Setup( EV_SetupDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::Setup()!!!" << endl;
   memset(Dmsg,'\0',sizeof(Dmsg)); //Clear Dmsg 
   firstwafer = 1;
   waferstarted = 0;
} // TestWareDLOG::Setup */

//------------------------------------------------------------------------------
void TestWareDLOG::ExecStart(EV_ExecStartDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::ExecStart()!!!" << endl;
} // TestWareDLOG::ExecStart */

//------------------------------------------------------------------------------
void TestWareDLOG::ExecEnd(EV_ExecEndDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::ExecEnd()!!!" << endl;
} // TestWareDLOG::ExecEnd */

//------------------------------------------------------------------------------
void TestWareDLOG::StartOfTest( EV_TestDlog&, FILE*, boolean, void* )
{
   cout << "TestWareDLOG::StartOfTest()!!!" << endl;

   EV_WaferStatus stat = GetWaferStatus();
   if (stat != EV_ERROR) { 
     switch (stat) {
	case EV_WAFER_START: NewWafer();
			     break;
	case EV_WAFER_END:   EndWafer();
			     break;
	case EV_LOT_START:   firstwafer=1;
			     waferstarted=0;
       			     NewWafer(); 
			     break;
	case EV_CONTINUE:    
	default:	     break; 
     } 
   } else cout << "ERROR: had a problem with /tmp/dienumberfile" << endl;

   if (getenv(VENDOR_FILE_ENVAR) != NULL)
      fprintf ( stderr, "TITSKD::pulled following from %s envar: %s\n",
      VENDOR_FILE_ENVAR, getenv(VENDOR_FILE_ENVAR));
   else fprintf ( stderr, "TITSKD::ERROR Can't get Environment Variable: %s\n",
      VENDOR_FILE_ENVAR);

   xcoord = EV_CURTP->GetWaferXCoord();
   ycoord = EV_CURTP->GetWaferYCoord();
   EV_CURTP->SetCurSerial(SerialNum);

   cout << "-----------------------------------------------" <<
    "------------------------------------------ " << endl;
   cout << "--------------------------------  Testing Die Number " << SerialNum << 
   " -------------------------------- " << endl;
   cout << "-----------------------------------------------" <<
    "------------------------------------------ " << endl;

   memset(Dmsg,'\0',sizeof(Dmsg)); //Clear Dmsg 
   TWtimedout = 0; //Clear TW timed out flag in case this is a restart of prober 
   
   if (CHEETAH) {
	PCMNumber = 0;
 	CheetahFailingTests = 0;
   }

} // TestWareDLOG::StartOfTest */

//------------------------------------------------------------------------------
void TestWareDLOG::EndOfTest( EV_EndOfTestDlog&, FILE*, boolean, void* )
{  
   //At the end of the test, send a bin number for all selected sites.

   cout << "TestWareDLOG::EndOfTest()!!!" << endl;
   EVO_Flow *FlowPtr = (EVO_Flow *) EV_CURTP->GetActiveNewFlow();   // get pointer to active Flow
   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   int rownum = 0; int colnum = 0;
   char DieIDStr[BUFSIZE];


   int numberbid = RedundancyInfo.LargestDefined();
   for (int BId = 0; BId < numberbid ; BId++) {
     evS_VMRedContArray &RDC = RedundancyInfo[BId];
     for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
        evS_VMRedContSite &SiteRedunInfo = RDC[site -1];
	int32 numreps = SiteRedunInfo.Largest_assigned();
        EV_RedunSolType type; int32 value;
	for (int ii = 0 ; ii< numreps ; ii++) {
	   SiteRedunInfo.GetSoln(ii,type,value);
	   if (value > -1) {
	      if (type==EVM_RowSoln) 
		AddToDmsg(xcoord, ycoord, site, " ROW%d=%d",rownum++,value); 
	      else if (type==EVM_ColSoln) 
		AddToDmsg(xcoord, ycoord, site, " COL%d=%d",colnum++,value); 
           } //if value
	}//for Numreps
	//Delete the repair info after use.
	SiteRedunInfo.ZapSolns();
      } //For Site
    } //For BId
		
   if (CHEETAH) {
	BuildDieID(DieIDStr);
        SendBitCounts();
	printf("DieIDStr returned the following value: %s\n",DieIDStr);
	
   }

   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	const EVO_Bin *BinPtr = FlowPtr->GetBin(site);          // get the last bin/site
	float testime = (FlowPtr->GetLastExecTimeExpr()->GetValue(site)); //elapsed time (test time)
	if (BinPtr != NULL) {
	   AddToDmsg(xcoord, ycoord, site, " FUSEID=%s BIN=%d SOFTBIN=%d TTIME=%f ",DieIDStr, 
		BinPtr->GetHWBin(),BinPtr->GetSoftBinNumber(),testime);  
	} else {
	   AddToDmsg(xcoord, ycoord, site, " FUSEID=%s BIN=%d SOFTBIN=%d ",DieIDStr,0,0,0); 
	}
	//Force a Send of whatever id in Dmsg.
   	if (!TestWareWrite()) 
           cout << "TestWareDLOG: ERROR - couldn't send die ending Dmsg to Testware." << endl;
	if (BinPtr != NULL) {
   	  cout << "-----------------------------------------------" <<
    	  "------------------------------------------ " << endl;
          cout << "----  Binned: DieNumber = " << SerialNum << " Site = " << site 
	  << " SoftBin = " <<  BinPtr->GetSoftBinNumber()  << " Bin = " <<  BinPtr->GetHWBin()
	  << " TestTime = " << testime << " Secs" << " ---- " << endl;
   	  cout << "-----------------------------------------------" <<
    	  "------------------------------------------ " << endl;
	}
   } //For Site

} // TestWareDLOG::EndOfTest */

//------------------------------------------------------------------------------
void TestWareDLOG::Reset( EV_ResetDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::Reset()!!!" << endl;
   EndWafer();
} // TestWareDLOG::Reset */

//------------------------------------------------------------------------------
void TestWareDLOG::Summary( EV_SummaryDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::Summary()!!!" << endl;
   EndWafer();
} // TestWareDLOG::Summary */

//------------------------------------------------------------------------------
void TestWareDLOG::Wafer( EV_WaferDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::Wafer()!!!" << endl;
   memset(Dmsg,'\0',sizeof(Dmsg)); 				    //Clear Dmsg 
   NewWafer();
} // TestWareDLOG::Wafer */

//------------------------------------------------------------------------------
void TestWareDLOG::Characterize( EV_CharacterizeDlog& dlog, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::Characterize()!!!" << endl;
   int numresults = dlog.GetuFlowCharRows();
   //int col = dlog.GetTestColumnNumber();

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);

   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      for (int32 row = 0; row < numresults; row++) {
	      AddToDmsg(xcoord, ycoord, site, " %s=%f", dlog.GetuFlowComment(row), 
		dlog.GetData(row,0));
      }
   }
} // TestWareDLOG::Characterize */

//------------------------------------------------------------------------------
void TestWareDLOG::Release( EV_ReleaseDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::Release()!!!" << endl;
} // TestWareDLOG::Release */

//------------------------------------------------------------------------------
void TestWareDLOG::TestVoltagePMU( EV_VoltagePMUDlog& dlog, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestVoltagePMU()!!!" << endl;
  
   int numresults = dlog.GetResultSize();
   int  PinIndex = 0;
   int  FailFlag = 0;

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   char *charptr;
   char TestFlag[BUFSIZE];
   char value[BUFSIZE];
   memset(value,'\0',sizeof(value)); //Since we have to 'strcat' value below
   static char LastUpdated[BUFSIZE];
   char storage[BUFSIZE];
   boolean DoPCM = FALSE;
   double PCMresistance;

   sprintf(TestFlag, "%s_%s",EV_NS(dlog.GetTestObject()),EV_NS(dlog.GetTestColTitle()));

   FailFlag = 0;
   if (CHEETAH && (strstr(TestFlag,"PCM"))) {
        if (PCMNumber == 31) PCMNumber = 56;
        sprintf(TestFlag, "PCM%d",PCMNumber);

        if ((PCM_V1 == 0.0 && PCM_I1 == 0.0 )) {
           PCM_V1 = dlog.GetValue(0);
           PCM_I1 = GetGlobalSpec("ipcm_Force1",storage);
           if ( !dlog.GetAttr(PinIndex)) FailFlag++;
           numresults = 0;
        } else {
           PCM_V2 = dlog.GetValue(0);
           PCM_I2 = GetGlobalSpec("ipcm_Force2",storage);
           if ((PCM_V1 < 1.5)&&(PCM_V2 < 1.5)) {
                PCMresistance = ((PCM_V2-PCM_V1) / (PCM_I2-PCM_I1));
                if (PCMNumber >=56 && PCMNumber <=58) PCMresistance = (PCMresistance /250);
                if (PCMNumber >=59 && PCMNumber <=61) PCMresistance = (PCMresistance /500);
           } else {
                PCMresistance = 100000.0;
           }
           PCM_V1 = PCM_V2 = PCM_I1 = PCM_I2 = 0.0;
           AddToDmsg(xcoord, ycoord, 0, " %s=%f", TestFlag, PCMresistance);
           PCMNumber++;
           if ( !dlog.GetAttr(PinIndex)) FailFlag++;
           numresults = 0;
        }
    }

   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      for (PinIndex = 0; PinIndex < numresults; PinIndex++) {
	 if ( !dlog.GetAttr(PinIndex)) FailFlag++;  
	 //For Test Time Sake, only log if we get fails .
	 if ( strstr(TestFlag,"RCNTY") || numresults<2 || !dlog.GetAttr(PinIndex)) {
	  const char * Pinname = EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex)));
          //If the pinname does not make the param unique, the minorID will!! 
	  if (!strstr(LastUpdated, TestFlag)) 
	      AddToDmsg(xcoord, ycoord, site, " %s=%f", TestFlag, 
		dlog.GetValue(PinIndex));
   	  else if (!strstr(LastUpdated, Pinname)) 
	      AddToDmsg(xcoord, ycoord, site, " %s_%s=%f", TestFlag, Pinname, 
		dlog.GetValue(PinIndex)); 
	  else
	      AddToDmsg(xcoord, ycoord, site, " %s_%s_%d=%f", TestFlag, Pinname,
		(dlog.GetTestId().GetMinorIdInt()), dlog.GetValue(PinIndex));

	  sprintf(LastUpdated, "%s_%s",TestFlag,Pinname);
	 }
      }
      //Build Multi-Site value & print results to screen
      if (FailFlag) {
	strcat(value, FLAG_SET); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site << 
        " FAILED " << FailFlag <<  " Pin(s) " << endl;
      } else {
	strcat(value, FLAG_CLEAR); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site << 
        " PASSED " << endl;
      }
   }


   //Remove trailing comma and send. 
   if (charptr = strrchr(value,','))  *charptr = '\0';  

   if (CHEETAH && (strstr(TestFlag,"PCM"))) {
         sprintf(TestFlag, "PCM_Mod_PCM_tests");
   }

   UpdateTestFlag(TestFlag,value);

} // TestWareDLOG::TestVoltagePMU */

//------------------------------------------------------------------------------
void TestWareDLOG::TestVoltageADC( EV_VoltageAdcDlog& dlog, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestVoltageADC()!!!" << endl;

   int numresults = dlog.GetResultSize();
   int  PinIndex = 0;
   int  FailFlag = 0;

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   char *charptr;
   char TestFlag[BUFSIZE];
   char value[BUFSIZE];
   memset(value,'\0',sizeof(value)); //Since we have to 'strcat' value below
   static char LastUpdated[BUFSIZE];

   sprintf(TestFlag, "%s_%s",EV_NS(dlog.GetTestObject()),EV_NS(dlog.GetTestColTitle()));
   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      FailFlag = 0;
      for (PinIndex = 0; PinIndex < numresults; PinIndex++) {
	 if ( !dlog.GetAttr(PinIndex)) FailFlag++;  
	 //For Test Time Sake, only log the Failing pins.
	 if ( numresults<2 || !dlog.GetAttr(PinIndex)) {
	  const char * Pinname = EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex)));
          //If the pinname does not make the param unique, the minorID will!! 
	  if (!strstr(LastUpdated, TestFlag) )
	      AddToDmsg(xcoord, ycoord, site, " %s=%f", TestFlag, 
		dlog.GetValue(PinIndex));
   	  else if (!strstr(LastUpdated, Pinname)) 
	      AddToDmsg(xcoord, ycoord, site, " %s_%s=%f", TestFlag, Pinname, 
		dlog.GetValue(PinIndex)); 
	  else
	      AddToDmsg(xcoord, ycoord, site, " %s_%s_%d=%f", TestFlag, Pinname,
		(dlog.GetTestId().GetMinorIdInt()), dlog.GetValue(PinIndex));

	  sprintf(LastUpdated, "%s_%s",TestFlag,Pinname);
	 }
      }
      //Build Multi-Site value & print results to screen
      if (FailFlag) {
        strcat(value, FLAG_SET); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " FAILED " << FailFlag <<  " Pin(s) " << endl;
      } else {
        strcat(value, FLAG_CLEAR); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " PASSED " << endl;
      }
 
   }

   //Remove trailing comma and send. 
   if (charptr = strrchr(value,','))  *charptr = '\0';  
   UpdateTestFlag(TestFlag,value);

} // TestWareDLOG::TestVoltageADC */

//------------------------------------------------------------------------------
void TestWareDLOG::TestCurrentPMU( EV_CurrentPMUDlog& dlog, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestCurrentPMU()!!!" << endl;

   int numresults = dlog.GetResultSize();
   int  PinIndex = 0;
   int  FailFlag = 0;

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   char *charptr;
   char TestFlag[BUFSIZE];
   char value[BUFSIZE];
   memset(value,'\0',sizeof(value)); //Since we have to 'strcat' value below
   static char LastUpdated[BUFSIZE];

   sprintf(TestFlag, "%s_%s",EV_NS(dlog.GetTestObject()),EV_NS(dlog.GetTestColTitle()));

   if (CHEETAH) {
      if (strstr(TestFlag,"PCM")) sprintf(TestFlag, "PCM%d",PCMNumber++);
   }

   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      FailFlag = 0;
      for (PinIndex = 0; PinIndex < numresults; PinIndex++) {
	 if ( !dlog.GetAttr(PinIndex)) FailFlag++;  
	 //For Test Time Sake, only log the Failing pins.
	 if ( numresults<2 || !dlog.GetAttr(PinIndex)) {
	  const char * Pinname = EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex)));
          //If the pinname does not make the param unique, the minorID will!! 
	  if (!strstr(LastUpdated, TestFlag) )
	      AddToDmsg(xcoord, ycoord, site, " %s=%f", TestFlag, 
		dlog.GetValue(PinIndex));
   	  else if (!strstr(LastUpdated, Pinname)) 
	      AddToDmsg(xcoord, ycoord, site, " %s_%s=%f", TestFlag, Pinname, 
		dlog.GetValue(PinIndex)); 
	  else
	      AddToDmsg(xcoord, ycoord, site, " %s_%s_%d=%f", TestFlag, Pinname,
		(dlog.GetTestId().GetMinorIdInt()), dlog.GetValue(PinIndex));

	  sprintf(LastUpdated, "%s_%s",TestFlag,Pinname);
	 }
      }
      //Build Multi-Site value & print results to screen
      if (FailFlag) {
        strcat(value, FLAG_SET); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " FAILED " << FailFlag <<  " Pin(s) " << endl;
      } else {
        strcat(value, FLAG_CLEAR); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " PASSED " << endl;
      }
   }

   //Remove trailing comma and send. 
   if (charptr = strrchr(value,','))  *charptr = '\0';  

   if (CHEETAH) {
      if (strstr(TestFlag,"PCM")) sprintf(TestFlag, "PCM_Mod_PCM_tests");
   }

   UpdateTestFlag(TestFlag,value);

} // TestWareDLOG::TestCurrentPMU */

//------------------------------------------------------------------------------
void TestWareDLOG::TestCurrentPS( EV_CurrentPSDlog& dlog, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestCurrentPS()!!!" << endl;

   int numresults = dlog.GetResultSize();
   int  PinIndex = 0;
   int  FailFlag = 0;

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   char *charptr;
   char TestFlag[BUFSIZE];
   char value[BUFSIZE];
   memset(value,'\0',sizeof(value)); //Since we have to 'strcat' value below
   static char LastUpdated[BUFSIZE];

   sprintf(TestFlag, "%s_%s",EV_NS(dlog.GetTestObject()),EV_NS(dlog.GetTestColTitle()));
   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      FailFlag = 0;
      for (PinIndex = 0; PinIndex < numresults; PinIndex++) {
	 if ( !dlog.GetAttr(PinIndex)) FailFlag++;  
	 //For Test Time Sake, only log the Failing pins.
	 if ( numresults<2 || !dlog.GetAttr(PinIndex)) {
	  const char * Pinname = EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex)));
          //If the pinname does not make the param unique, the minorID will!! 
	  if (!strstr(LastUpdated, TestFlag) )
	      AddToDmsg(xcoord, ycoord, site, " %s=%f", TestFlag, 
		dlog.GetValue(PinIndex));
   	  else if (!strstr(LastUpdated, Pinname)) 
	      AddToDmsg(xcoord, ycoord, site, " %s_%s=%f", TestFlag, Pinname, 
		dlog.GetValue(PinIndex)); 
	  else
	      AddToDmsg(xcoord, ycoord, site, " %s_%s_%d=%f", TestFlag, Pinname,
		(dlog.GetTestId().GetMinorIdInt()), dlog.GetValue(PinIndex));

	  sprintf(LastUpdated, "%s_%s",TestFlag,Pinname);
	 }
      }
      //Build Multi-Site value & print results to screen
      if (FailFlag) {
        strcat(value, FLAG_SET); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " FAILED " << FailFlag <<  " Pin(s) " << endl;
      } else {
        strcat(value, FLAG_CLEAR); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " PASSED " << endl;
      }
   }

   //Remove trailing comma and send. 
   if (charptr = strrchr(value,','))  *charptr = '\0';  
   UpdateTestFlag(TestFlag,value);

} // TestWareDLOG::TestCurrentPS */

//------------------------------------------------------------------------------
void TestWareDLOG::TestCurrentPSPattern( EV_CurPSPatDlog& dlog, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestCurrentPSPattern()!!!" << endl;

   int numresults = dlog.GetResultSize();
   int  PinIndex = 0;
   int  FailFlag = 0;

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   char *charptr;
   char TestFlag[BUFSIZE];
   char value[BUFSIZE];
   memset(value,'\0',sizeof(value)); //Since we have to 'strcat' value below
   static char LastUpdated[BUFSIZE];

   sprintf(TestFlag, "%s_%s",EV_NS(dlog.GetTestObject()),EV_NS(dlog.GetTestColTitle()));
   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      FailFlag = 0;
      for (PinIndex = 0; PinIndex < numresults; PinIndex++) {
	 if ( !dlog.GetAttr(PinIndex)) FailFlag++;  
	 //For Test Time Sake, only log the Failing pins.
	 if ( numresults<2 || !dlog.GetAttr(PinIndex)) {
	  const char * Pinname = EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex)));
          //If the pinname does not make the param unique, the minorID will!! 
	  if (!strstr(LastUpdated, TestFlag) )
	      AddToDmsg(xcoord, ycoord, site, " %s=%f", TestFlag, 
		dlog.GetValue(PinIndex));
   	  else if (!strstr(LastUpdated, Pinname)) 
	      AddToDmsg(xcoord, ycoord, site, " %s_%s=%f", TestFlag, Pinname, 
		dlog.GetValue(PinIndex)); 
	  else
	      AddToDmsg(xcoord, ycoord, site, " %s_%s_%d=%f", TestFlag, Pinname,
		(dlog.GetTestId().GetMinorIdInt()), dlog.GetValue(PinIndex));

	  sprintf(LastUpdated, "%s_%s",TestFlag,Pinname);
	 }
      }
      //Build Multi-Site value & print results to screen
      if (FailFlag) {
        strcat(value, FLAG_SET); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " FAILED " << FailFlag <<  " Pin(s) " << endl;
      } else {
        strcat(value, FLAG_CLEAR); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " PASSED " << endl;
      }
   }

   //Remove trailing comma and send. 
   if (charptr = strrchr(value,','))  *charptr = '\0';  
   UpdateTestFlag(TestFlag,value);

} // TestWareDLOG::TestCurrentPSPattern */

//------------------------------------------------------------------------------
void TestWareDLOG::TestPatterns( EV_PatsDlog& dlog, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestPatterns()!!!" << endl;

   int  FailFlag = 0;
   char * charptr;

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   char PatSequence[BUFSIZE]="";
   char TestObject[BUFSIZE]="";
   char *suffix;
   char PatName[BUFSIZE]="";
   char TestFlag[BUFSIZE]="";
   char TWDataFlag[BUFSIZE]="";
   char value[BUFSIZE]="";
   memset(value,'\0',sizeof(value)); //Since we have to 'strcat' value below

   sprintf(TestObject, "%s",EV_NS(dlog.GetTestObject()));
   suffix = strchr(TestObject,'_');

   strcpy(PatSequence, evc_RunTime::GetPatternSequenceName());
   strcpy(PatName, dlog.GetDpmAddr());
   if (PatName[0] == '\0' || strcmp(PatName, "Not used") == 0) {
     strcpy(PatName, dlog.GetCpmAddr());
     if (PatName[0] == '\0' || strcmp(PatName, "Not used") == 0) {
	fprintf(stderr, "TestWareDLOG: Error - Could not get the pattern name.\n");
	strcpy(PatName, "UNKNOWNpatt");
     }
   }
   //Need to rename patterns and remove this _ram_lp dependence. SKPY
   if ((charptr = strstr(PatName, "_ram_")) != NULL) *charptr = '\0';  // terminate cheetah pattern name
   else if ((charptr = strstr(PatName, " + ")) != NULL) *charptr = '\0';  // terminate pattern name
	
   //Leave the _dp on for Testware, but strip it to OR with other 6n flag
   sprintf(TWDataFlag, "%s",EV_NS(PatName));
   if (suffix != NULL) strcat(TWDataFlag,suffix);
   if ((charptr = strstr(PatName, "_dp")) != NULL) *charptr = '\0';
   sprintf(TestFlag, "%s",EV_NS(PatName));

   
   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      FailFlag = dlog.GetResult() ? 0:1;
      AddToDmsg(xcoord, ycoord, site, " %s=%d", TWDataFlag, FailFlag);

      //Build Multi-Site value & print results to screen
      if (FailFlag) {
        strcat(value, FLAG_SET); strcat(value,",");
        cout << "--- Pattern " << TWDataFlag << " --- Site " << site <<
        " FAILED " << endl;
      } else {
        strcat(value, FLAG_CLEAR); strcat(value,",");
        cout << "--- Pattern " << TWDataFlag << " --- Site " << site <<
        " PASSED " << endl;
      }
   }

   //Remove trailing comma and send. 
   if (charptr = strrchr(value,','))  *charptr = '\0';  
   UpdateTestFlag(TestFlag,value);

   if (CheckForAlarms()) UpdateSpec("OverLoadFlag","TRUE");
} // TestWareDLOG::TestPatterns */

//------------------------------------------------------------------------------
void TestWareDLOG::TestPins( EV_PinsDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestPins()!!!" << endl;
} // TestWareDLOG::TestPins */

//------------------------------------------------------------------------------
void TestWareDLOG::TestPinsSeq( EV_PSeqDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestPinsSeq()!!!" << endl;
} // TestWareDLOG::TestPinsSeq */

//------------------------------------------------------------------------------
void TestWareDLOG::TestPinsType( EV_PinsTypeDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestPinsType()!!!" << endl;
} // TestWareDLOG::TestPinsType */

//------------------------------------------------------------------------------
void TestWareDLOG::TestFloat( EV_FloatDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestFloat()!!!" << endl;
} // TestWareDLOG::TestFloat */

//------------------------------------------------------------------------------
void TestWareDLOG::TestInt( EV_IntDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestInt()!!!" << endl;
} // TestWareDLOG::TestInt */

//------------------------------------------------------------------------------
void TestWareDLOG::TestCapacitance( EV_CapacitanceDlog& dlog, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestCapacitance()!!!" << endl;

   int numresults = dlog.GetResultSize();
   int  PinIndex = 0;
   int  FailFlag = 0;

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   char *charptr;
   char TestFlag[BUFSIZE];
   char value[BUFSIZE];
   memset(value,'\0',sizeof(value)); //Since we have to 'strcat' value below
   static char LastUpdated[BUFSIZE];

   sprintf(TestFlag, "%s_%s",EV_NS(dlog.GetTestObject()),EV_NS(dlog.GetTestColTitle()));
   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      FailFlag = 0;
      for (PinIndex = 0; PinIndex < numresults; PinIndex++) {
	 if ( !dlog.GetAttr(PinIndex)) FailFlag++;  
	 //For Test Time Sake, only log the Failing pins.
	 if ( numresults<2 || !dlog.GetAttr(PinIndex)) {
	  const char * Pinname = EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex)));
          //If the pinname does not make the param unique, the minorID will!! 
	  if (!strstr(LastUpdated, TestFlag) )
	      AddToDmsg(xcoord, ycoord, site, " %s=%f", TestFlag, 
		dlog.GetValue(PinIndex));
   	  else if (!strstr(LastUpdated, Pinname)) 
	      AddToDmsg(xcoord, ycoord, site, " %s_%s=%f", TestFlag, Pinname, 
		dlog.GetValue(PinIndex)); 
	  else
	      AddToDmsg(xcoord, ycoord, site, " %s_%s_%d=%f", TestFlag, Pinname,
		(dlog.GetTestId().GetMinorIdInt()), dlog.GetValue(PinIndex));

	  sprintf(LastUpdated, "%s_%s",TestFlag,Pinname);
	 }
      }
      //Build Multi-Site value & print results to screen
      if (FailFlag) {
        strcat(value, FLAG_SET); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " FAILED " << FailFlag <<  " Pin(s) " << endl;
      } else {
        strcat(value, FLAG_CLEAR); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " PASSED " << endl;
      }
   }

   //Remove trailing comma and send. 
   if (charptr = strrchr(value,','))  *charptr = '\0';  
   UpdateTestFlag(TestFlag,value);

} // TestWareDLOG::TestCapacitance */

//------------------------------------------------------------------------------
void TestWareDLOG::TestLinearity( EV_LinearityDlog&, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestLinearity()!!!" << endl;
} // TestWareDLOG::TestLinearity */

//------------------------------------------------------------------------------
void TestWareDLOG::TestFrequency( EV_FrequencyDlog& dlog, FILE*, boolean, void* )
{
   if (DEBUG) cout << "TestWareDLOG::TestFrequency()!!!" << endl;

   int numresults = dlog.GetResultSize();
   int  PinIndex = 0;
   int  FailFlag = 0;

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   char *charptr;
   char TestFlag[BUFSIZE];
   char value[BUFSIZE];
   memset(value,'\0',sizeof(value)); //Since we have to 'strcat' value below
   static char LastUpdated[BUFSIZE];

   sprintf(TestFlag, "%s_%s",EV_NS(dlog.GetTestObject()),EV_NS(dlog.GetTestColTitle()));
   if (CHEETAH) {
      if (strstr(TestFlag,"PCM")) sprintf(TestFlag, "PCM%d",PCMNumber++);
   }
   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      FailFlag = 0;
      for (PinIndex = 0; PinIndex < numresults; PinIndex++) {
	 if ( !dlog.GetAttr(PinIndex)) FailFlag++;  
	 //For Test Time Sake, only log the Failing pins.
	 if ( numresults<2 || !dlog.GetAttr(PinIndex)) {
	  const char * Pinname = EV_NS(evR_get_pin_name(dlog.GetPins(PinIndex)));
          //If the pinname does not make the param unique, the minorID will!! 
	  if (!strstr(LastUpdated, TestFlag) )
	      AddToDmsg(xcoord, ycoord, site, " %s=%f", TestFlag, 
		dlog.GetValue(PinIndex)/1000);
   	  else if (!strstr(LastUpdated, Pinname)) 
	      AddToDmsg(xcoord, ycoord, site, " %s_%s=%f", TestFlag, Pinname, 
		dlog.GetValue(PinIndex)/1000); 
	  else
	      AddToDmsg(xcoord, ycoord, site, " %s_%s_%d=%f", TestFlag, Pinname,
		(dlog.GetTestId().GetMinorIdInt()), dlog.GetValue(PinIndex)/1000);

	  sprintf(LastUpdated, "%s_%s",TestFlag,Pinname);
	 }
      }
      //Build Multi-Site value & print results to screen
      if (FailFlag) {
        strcat(value, FLAG_SET); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " FAILED " << FailFlag <<  " Pin(s) " << endl;
      } else {
        strcat(value, FLAG_CLEAR); strcat(value,",");
        cout << "--- " << TestFlag << " --- Site " << site <<
        " PASSED " << endl;
      }
   }

   if (CHEETAH) {
      if (strstr(TestFlag,"PCM")) sprintf(TestFlag, "PCM_Mod_PCM_tests");
   }

   //Remove trailing comma and send. 
   if (charptr = strrchr(value,','))  *charptr = '\0';  
   UpdateTestFlag(TestFlag,value);

} // TestWareDLOG::TestFrequency */

//------------------------------------------------------------------------------
void TestWareDLOG::ProgramLoad( void )
{
   if (DEBUG) cout << "TestWareDLOG::ProgramLoad()!!!" << endl;
   firstwafer = 1;
   waferstarted=0;

   //create /tmp/dienumber and hard code to trigger a run of NewWafer() on next 
   //Test Start by default (for engingeering) 
   char buff[BUFSIZE];
   sprintf(buff, "echo \"1 , 1:FIRST\" > %s\n", DieNumFile);
   system(buff);

} // TestWareDLOG::ProgramLoad */

//------------------------------------------------------------------------------
void TestWareDLOG::ProgramUnLoad( void )
{
   if (DEBUG) cout << "TestWareDLOG::ProgramUnLoad()!!!" << endl;
   EndWafer();
} // TestWareDLOG::ProgramUnLoad */

//------------------------------------------------------------------------------
void TestWareDLOG::ProcessStart( void )
{
   if (DEBUG) cout << "TestWareDLOG::ProcessStart()!!!" << endl;

} // TestWareDLOG::ProcessStart */

//------------------------------------------------------------------------------
void TestWareDLOG::ProcessEnd( void )
{
   if (DEBUG) cout << "TestWareDLOG::ProcessEnd()!!!" << endl;
} // TestWareDLOG::ProcessEnd */

//------------------------------------------------------------------------------
void TestWareDLOG::ResetRecover( void )
{
   if (DEBUG) cout << "TestWareDLOG::ResetRecover()!!!" << endl;
} // TestWareDLOG::ResetRecover */

//------------------------------------------------------------------------------
void TestWareDLOG::TestRedundancy(EV_RedundancyDlog&, FILE*, boolean, void*)
{
   if (DEBUG) cout << "TestWareDLOG::TestRedundancy()!!!" << endl;

} // TestWareDLOG::TestRedundancy */

//------------------------------------------------------------------------------
const char* TestWareDLOG::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TestWareDLOG::CompileDate */

