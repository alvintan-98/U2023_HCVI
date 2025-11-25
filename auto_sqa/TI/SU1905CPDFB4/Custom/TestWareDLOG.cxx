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
// * HaiT        6/03/2002       Customized for Jaguar
// * mjf         6/06/2003       Added section to handle bootbus patterns
// * HaiT        7/10/2003       Comas out all Hai2 , Hai5 & Hai3_note printf statements for TTR
// *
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
#include <iostream.h>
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
char progrev[BUFSIZE];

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
       
          ////////////////////////////////////////////////////////////
	  //  Hai1_note : printf statement will display on DataView. // 
	  ////////////////////////////////////////////////////////////       
          printf("Hai1 Set Spec:  %s\n\n",ExprToSend);
          return TRUE;
       }
   } else {
       if (DEBUG) printf("****WARNING:following spec is not declared: %s\n",Spec);
   }
  return FALSE;
}

double GetGlobalSpec(char * Flag, char * value) {
   char ExprToRecieve[BUFSIZE];
   char tempstorage[BUFSIZE];
   double result;

   if (InstantExpr((const char *)Flag, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) {
        strcpy (value, ExprToRecieve);
        return result;
   }
   else return -1.0;
}

int32 GetBitCount(char * Flag, int value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   int site = 1;
       if (InstantExpr((const char *)Flag, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) {
        return result;
   }
}

long GetEFAdata(char * Flag) {
    double result;
    char ExprToSend[BUFSIZE];
    char ExprToRecieve[BUFSIZE];
    int site = 1;
        if (InstantExpr((const char *)Flag, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) {
        return result;
 
     }
}

boolean UpdateTestFlag(char * Flag, char * value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   static char LastUpdatedFlag[BUFSIZE];
   char tempstorage[BUFSIZE];

   if (DEBUG) fprintf(stderr, "UpdateTestFlag: Attempting (1) to set %s = %s\n",Flag,value); 
 
   //If we are storing same result as last time, OR results.  IE don't update if already TRUE;
      if (InstantExpr((const char *)Flag, EXPR_BOOLEAN, result,  ExprToRecieve, BUFSIZE)) 
	if(strstr(ExprToRecieve,FLAG_SET)) return TRUE;

   sprintf(ExprToSend, "%s->%s",value,Flag);
   if (DEBUG) fprintf(stderr, "UpdateTestFlag: Attempting (2) to set %s = %s\n",Flag,value); 

   if (InstantExpr((const char *)Flag, EXPR_BOOLEAN, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_BOOLEAN,result,ExprToRecieve,BUFSIZE)) {
           ////////////////////////////////////////////////////////////
	   //  2_note : printf statement will display on DataView. // 
	   ////////////////////////////////////////////////////////////
// Hai comas out 0n 07-10-2003 for TTR
//        printf("Hai2 Set flag:  %s\n\n",ExprToSend);                                              
 	  strcpy(LastUpdatedFlag, Flag);
       }
   } else if (DEBUG) printf("****WARNING:following test flag is not declared as a spec: %s\n",Flag);

//   if (CHEETAH) {
//     if (strstr(ExprToRecieve,"TRUE")) {
//	CheetahFailingTests++;
//        sprintf(ExprToSend, "%d->%s",CheetahFailingTests,"CheetahFailTests");
//        if (!(InstantExpr((const char *)ExprToSend,EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)))
//		 printf("****WARNING: \"CheetahFailTests\" flag could not be updated\n");
//        if ( CheetahFailingTests > NUMMOSTDEAD ) {
//           sprintf(ExprToSend, "TRUE->%s","MostDead");
//           if (!(InstantExpr((const char *)ExprToSend,EXPR_BOOLEAN,result,ExprToRecieve,BUFSIZE)))
//		 printf("****WARNING: \"MostDead\" flag could not be updated\n");
//	}
//     }
//   }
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
   int fd;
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

int scale_factor;

    if(value == 0.0)
        return 0;

    for ( scale_factor = -15; scale_factor <= 12; scale_factor += 3)
    {
        double tmp = fabs(value) * pow(10,scale_factor);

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
  char *vendor,*scribe;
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
   static char *SerialNumStr;
   char program_name[16];
   char buffer[BUFSIZE];
   char *tok, *temp; 
   FILE *wmap;
   char wmap_path[BUFSIZE];

   //If there wasn't a previous wafer, or if we just finished a lot...
   if (firstwafer && !waferstarted) {

     //Get the testware device name first.  Need it to get Rotation next.
     if (EV_CURTP->GetProgName()) strcpy(TestWareDevice, EV_CURTP->GetProgName());
     else strcpy(TestWareDevice,"XXXXXXXX");
     if (DEBUG) cout << "Current TestWareDevice" << TestWareDevice << "\n" << endl;

     //Get rotatoion.
     *wmap_path = NULL;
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
    if (EV_CURTP->GetPower()!=NULL) printf("GetPower() returned %d\n", (EV_CURTP->GetPower()) ? 1:0);
    if (EV_CURTP->GetTestMode()!=NULL) printf("GetTesterType() returned %d\n", EV_CURTP->GetTestMode());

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
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   static char LastUpdatedFlag[BUFSIZE];
   char tempstorage[BUFSIZE];
   int fablot,wafer,x,y,bin,fabcode;
   int procid;

        if ((InstantExpr("LotID",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)))
	{
  	  if (DEBUG) printf("Pulling LotID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	  fablot = (result / 1);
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
	  // Hai added 11-05-02
          if ((InstantExpr("Process_ID",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
            if (DEBUG) printf("Pulling Process ID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
            procid = atoi(ExprToRecieve);
 
          }
	  	  
	} else {
		 printf("****ERROR: \"DieID\" flags could not be read\n");
		return FALSE;
        }


        sprintf(dieidstr,"%7.7d:%2.2d:%2.2d:%2.2d:%1.1d:%2.2d",fablot,wafer,x,y,bin,procid);
     // sprintf(dieidstr,"%2.2d:%7.7d:%2.2d:%2.2d:%2.2d:%1.1d",procid,fablot,wafer,x,y,bin);

    return TRUE;
}

boolean BuildEfuseID (char* dieidstr){
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   static char LastUpdatedFlag[BUFSIZE];
   char tempstorage[BUFSIZE];
   int fablot,wafer,x,y,bin,fabcode;
   int procid;

        if ((InstantExpr("Lot_SID",EXPR_ANY,result,ExprToRecieve,BUFSIZE)))
	{
  	  if (DEBUG) printf("Pulling LotID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	  fablot = atoi(ExprToRecieve);
          if ((InstantExpr("Wafer_SID",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
  	    if (DEBUG) printf("Pulling WaferID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	    wafer = atoi(ExprToRecieve);
          }
          if ((InstantExpr("Col_SID",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
  	    if (DEBUG) printf("Pulling xID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	    x = atoi(ExprToRecieve);
          }
          if ((InstantExpr("Row_SID",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
  	    if (DEBUG) printf("Pulling yID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	    y = atoi(ExprToRecieve);
          }

	  
//        Hai changed BinID to REPAIR_SID on 04-12-2004	  
//        if ((InstantExpr("BinID",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
          if ((InstantExpr("REPAIR_SID",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
  	    if (DEBUG) printf("Pulling BinID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
	    bin = atoi(ExprToRecieve);
          }
	  
	  
          if ((InstantExpr("FabCodeID",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
            if (DEBUG) printf("Pulling FabCodeID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
            fabcode = atoi(ExprToRecieve);
          }
	  // Hai added 11-05-02
          if ((InstantExpr("FAB_PROC_SID",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
            if (DEBUG) printf("Pulling Process ID got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
            procid = atoi(ExprToRecieve);
 
          }
	  	  
	} else {
		 printf("****ERROR: \"DieID\" flags could not be read\n");
		return FALSE;
        }


        sprintf(dieidstr,"%7.7d:%2.2d:%2.2d:%2.2d:%1.1d:%2.2d",fablot,wafer,x,y,bin,procid);
     // sprintf(dieidstr,"%2.2d:%7.7d:%2.2d:%2.2d:%2.2d:%1.1d",procid,fablot,wafer,x,y,bin);

    return TRUE;
}

// Hai added 11-14-02
boolean BuildPrgmID (char* prgmidstr){
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   static char LastUpdatedFlag[BUFSIZE];
   char tempstorage[BUFSIZE];
   int prgmref , prgmdesignpass;

        if ((InstantExpr("PRGM_REF",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)))
	{
  	  if (DEBUG) printf("Pulling Program ref got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
 	      prgmref = atoi(ExprToRecieve); 
  
          if ((InstantExpr("PRGM_DESIGN_PASS",EXPR_INTEGER,result,ExprToRecieve,BUFSIZE))) {
  	    if (DEBUG) printf("Pulling Design Version got result = %f, and ExprToRecieve = %s\n",result,ExprToRecieve);
 	      prgmdesignpass = atoi(ExprToRecieve); 

          }
  	} else {
		 printf("****ERROR: \"PrgmID\" flags could not be read\n");
		return FALSE;
        }

        sprintf(prgmidstr,"%1.1d.%1.1d",prgmdesignpass , prgmref);
 
    return TRUE;
}

// Hai added Jan 10 2004 .   Hard code to send many flags
boolean SendFuseSuccess (){

   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   int site = 1;
   int32 golden_value;
   int32 actual_value;
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("GoldenSuccess",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " GoldenFuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("ActualSuccess",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " ActualFuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_Dcache_0_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_Dcache_0_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_Dcache_0_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_Dcache_0_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_Dcache_1_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_Dcache_1_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_Dcache_1_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_Dcache_1_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_Icache_0_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_Icache_0_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_Icache_0_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_Icache_0_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_Icache_1_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_Icache_1_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_Icache_1_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_Icache_1_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_L2data_0_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_L2data_0_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_L2data_0_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_L2data_0_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_L2data_1_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_L2data_1_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_L2data_1_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_L2data_1_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_L2tag_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_L2tag_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_L2tag_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_L2tag_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_L3tag_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_L3tag_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_L3tag_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_L3tag_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_T11_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_T11_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_T11_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_T11_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_T12_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_T12_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_T12_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_T12_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_T13_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_T13_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_T13_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_T13_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_T21_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_T21_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_T21_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_T21_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_T22_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_T22_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_T22_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_T22_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Golden_T23_FuseToBlow",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		golden_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Golden_T23_FuseToBlow = %d",golden_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("Actual_T23_FuseBlown",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " Actual_T23_FuseBlown = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
      if (DEBUG) printf("PN_note : SendFuseSuccess is called \n\n");
        if ((InstantExpr("VPP_High_Time",EXPR_ANY,result,ExprToRecieve,BUFSIZE))) {
	   if (!strstr(ExprToRecieve,"e+")) {	   
		actual_value = atoi(ExprToRecieve);
		AddToDmsg(xcoord, ycoord, site, " VPP_High_Time = %d",actual_value); 
	   }
	}
      //--------------------------------------------------------------------------------
    return TRUE;

}

boolean SendBitCounts (){
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   int32 bitcnt=999999;
   int32 specvalue=0;	
   int site = 1;
   
   ////////////////////////////////////////////////////////////
   //  Hai3_note : bitcount will display on DataView.         // 
   ////////////////////////////////////////////////////////////
// Hai comas out on 07-10-2003 for TTR
// printf("Hai3_note : SendBitCounts is called \n\n");   

        //**************************** example I$ ********************************
	bitcnt = GetBitCount("bitcnt_Icache_core0_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_ICACHE_CORE0_VNOM = %d",bitcnt); } 		
	bitcnt = GetBitCount("bitcnt_Icache_core0_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_ICACHE_CORE0_POST_VNOM = %d",bitcnt); } 		
 	//*********************************************************************	
	
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Icache_core1_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_ICACHE_CORE1_VNOM = %d",bitcnt); } 	
	bitcnt = GetBitCount("bitcnt_Icache_core1_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_ICACHE_CORE1_POST_VNOM = %d",bitcnt); } 	
 	//*********************************************************************
		
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Icache_core0_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_ICACHE_CORE0_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
		
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Icache_core1_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_ICACHE_CORE1_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
	
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Icache_core0_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_ICACHE_CORE0_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	
	
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Icache_core1_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_ICACHE_CORE1_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Icache_core0_bitmap", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_ICACHE_CORE0_BITMAP = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Icache_core1_bitmap", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_ICACHE_CORE1_BITMAP = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example D$ ********************************
	bitcnt = GetBitCount("bitcnt_Dcache_core0_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_DCACHE_CORE0_VNOM = %d",bitcnt); } 	
	bitcnt = GetBitCount("bitcnt_Dcache_core0_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_DCACHE_CORE0_POST_VNOM = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Dcache_core1_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_DCACHE_CORE1_VNOM = %d",bitcnt); } 	
	bitcnt = GetBitCount("bitcnt_Dcache_core1_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_DCACHE_CORE1_POST_VNOM = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Dcache_core0_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_DCACHE_CORE0_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
	
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Dcache_core1_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_DCACHE_CORE1_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Dcache_core0_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_DCACHE_CORE0_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Dcache_core1_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_DCACHE_CORE1_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Dcache_core0_bitmap", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_DCACHE_CORE0_BITMAP = %d",bitcnt); } 	
 	//*********************************************************************	
	
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_Dcache_core1_bitmap", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_DCACHE_CORE1_BITMAP = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example L2DATA ********************************
	bitcnt = GetBitCount("bitcnt_L2dt_core0_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2DT_CORE0_VNOM = %d",bitcnt); } 	
	bitcnt = GetBitCount("bitcnt_L2dt_core0_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2DT_CORE0_POST_VNOM = %d",bitcnt); } 	
 	//*********************************************************************	
		
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L2dt_core1_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2DT_CORE1_VNOM = %d",bitcnt); } 	
	bitcnt = GetBitCount("bitcnt_L2dt_core1_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2DT_CORE1_POST_VNOM = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L2dt_core0_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2DT_CORE0_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
	
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L2dt_core1_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2DT_CORE1_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L2dt_core0_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2DT_CORE0_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	
	
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L2dt_core1_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2DT_CORE1_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L2dt_core0_bitmap", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2DT_CORE0_BITMAP = %d",bitcnt); } 	
 	//*********************************************************************	
	
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L2dt_core1_bitmap", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2DT_CORE1_BITMAP = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example L2TAG / L3TAG ********************************
	bitcnt = GetBitCount("bitcnt_L2tag_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2TAG_VNOM = %d",bitcnt); } 	
	bitcnt = GetBitCount("bitcnt_L2tag_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2TAG_POST_VNOM = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L3tag_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_VNOM = %d",bitcnt); } 	
  	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L2tag_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2TAG_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
	
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L3tag_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L2tag_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2TAG_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L3tag_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L2tag_bitmap", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L2TAG_BITMAP = %d",bitcnt); } 	
 	//*********************************************************************	
	
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_L3tag_bitmap", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_BITMAP = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example T11 ********************************
	bitcnt = GetBitCount("bitcnt_T512_11_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_11_VNOM = %d",bitcnt); } 
	bitcnt = GetBitCount("bitcnt_T512_11_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_11_POST_VNOM = %d",bitcnt); } 		
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_11_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_11_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
 
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_11_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_11_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example T12 ********************************
	bitcnt = GetBitCount("bitcnt_T512_12_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_12_VNOM = %d",bitcnt); }
	bitcnt = GetBitCount("bitcnt_T512_12_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_12_POST_VNOM = %d",bitcnt); } 	 	
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_12_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_12_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
 
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_12_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_12_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example T13 ********************************
	bitcnt = GetBitCount("bitcnt_T512_13_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_13_VNOM = %d",bitcnt); } 
	bitcnt = GetBitCount("bitcnt_T512_13_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_13_POST_VNOM = %d",bitcnt); } 
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_13_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_13_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
 
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_13_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_13_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example T21 ********************************
	bitcnt = GetBitCount("bitcnt_T512_21_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_21_VNOM = %d",bitcnt); } 
	bitcnt = GetBitCount("bitcnt_T512_21_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_21_POST_VNOM = %d",bitcnt); } 
	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_21_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_21_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
 
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_21_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_21_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example T22 ********************************
	bitcnt = GetBitCount("bitcnt_T512_22_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_22_VNOM = %d",bitcnt); } 
	bitcnt = GetBitCount("bitcnt_T512_22_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_22_POST_VNOM = %d",bitcnt); } 
	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_22_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_22_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
 
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_22_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_22_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example T23 ********************************
	bitcnt = GetBitCount("bitcnt_T512_23_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_23_VNOM = %d",bitcnt); }
	bitcnt = GetBitCount("bitcnt_T512_23_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_23_POST_VNOM = %d",bitcnt); }
 	//*********************************************************************	

 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_23_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_23_VMIN = %d",bitcnt); } 	
 	//*********************************************************************	
 
 	//**************************** example ********************************
	bitcnt = GetBitCount("bitcnt_T512_23_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_T512_23_VMAX = %d",bitcnt); } 	
 	//*********************************************************************	

 	//**************************** example L3TAG WAY 0-3 ********************************
	bitcnt = GetBitCount("bitcnt_L3tag_way0_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY0_VNOM = %d",bitcnt); } 	
	bitcnt = GetBitCount("bitcnt_L3tag_way0_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY0_POST_VNOM = %d",bitcnt); } 	
 	
	bitcnt = GetBitCount("bitcnt_L3tag_way1_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY1_VNOM = %d",bitcnt); } 	
	bitcnt = GetBitCount("bitcnt_L3tag_way1_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY1_POST_VNOM = %d",bitcnt); } 	
 	
	bitcnt = GetBitCount("bitcnt_L3tag_way2_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY2_VNOM = %d",bitcnt); } 	
	bitcnt = GetBitCount("bitcnt_L3tag_way2_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY2_POST_VNOM = %d",bitcnt); } 	
 	
	bitcnt = GetBitCount("bitcnt_L3tag_way3_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY3_VNOM = %d",bitcnt); } 	
	bitcnt = GetBitCount("bitcnt_L3tag_way3_post_Vnom", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY3_POST_VNOM = %d",bitcnt); } 	
 	
	bitcnt = GetBitCount("bitcnt_L3tag_way0_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY0_VMIN = %d",bitcnt); } 	
	
	bitcnt = GetBitCount("bitcnt_L3tag_way1_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY1_VMIN = %d",bitcnt); } 	
	
	bitcnt = GetBitCount("bitcnt_L3tag_way2_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY2_VMIN = %d",bitcnt); } 	
	
	bitcnt = GetBitCount("bitcnt_L3tag_way3_Vmin", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY3_VMIN = %d",bitcnt); } 	
	
	bitcnt = GetBitCount("bitcnt_L3tag_way0_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY0_VMAX = %d",bitcnt); } 	
	
	bitcnt = GetBitCount("bitcnt_L3tag_way1_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY1_VMAX = %d",bitcnt); } 	
	
	bitcnt = GetBitCount("bitcnt_L3tag_way2_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY2_VMAX = %d",bitcnt); } 	
	
	bitcnt = GetBitCount("bitcnt_L3tag_way3_Vmax", specvalue);
	if ( bitcnt >= 0 ){ AddToDmsg(xcoord, ycoord, site, " BITCNT_L3TAG_WAY3_VMAX = %d",bitcnt); } 	
	
	//********************************************************************************************************
	//************************** Hard code to send EFA content to testware ***********************************
	//********************************************************************************************************
        unsigned int EFAvalue;
        char specs1[BUFSIZE]; 
        char mystring[10];
        
	// PRE-EFUSE BLOWN

	EFAvalue = GetGlobalSpec("EFA_pre_row0",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row0 = %s",mystring); }
 	
	EFAvalue = GetGlobalSpec("EFA_pre_row1",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row1 = %s",mystring); }

	EFAvalue = GetGlobalSpec("EFA_pre_row2",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row2 = %s",mystring); } 	

        EFAvalue = GetGlobalSpec("EFA_pre_row3",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row3 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row4",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row4 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row5",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row5 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row6",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row6 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row7",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row7 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row8",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row8 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row9",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row9 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row10",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row10 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row11",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row11 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row12",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row12 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row13",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row13 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row14",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row14 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row15",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row15 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row16",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row16 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row17",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row17 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row18",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row18 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row19",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row19 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row20",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row20 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row21",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row21 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row22",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row22 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row23",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row23 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row24",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row24 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row25",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row25 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row26",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row26 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row27",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row27 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row28",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row28 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row29",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row29 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row30",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row30 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row31",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row31 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row32",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row32 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row33",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row33 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row34",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row34 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row35",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row35 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row36",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row36 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row37",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row37 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row38",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row38 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row39",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row39 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row40",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row40 = %s",mystring); } 	

  	EFAvalue = GetGlobalSpec("EFA_pre_row41",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row41 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row42",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row42 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row43",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row43 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row44",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row44 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row45",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row45 = %s",mystring); } 	
 
 	EFAvalue = GetGlobalSpec("EFA_pre_row46",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row46 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row47",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row47 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row48",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row48 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row49",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row49 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row50",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row50 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row51",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row51 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row52",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row52 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row53",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row53 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row54",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row54 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row55",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row55 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row56",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row56 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row57",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row57 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row58",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row58 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row59",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row59 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row60",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row60 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row61",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row61 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row62",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row62 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_pre_row63",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_pre_row63 = %s",mystring); } 
	
	// POST-EFUSE BLOWN

	EFAvalue = GetGlobalSpec("EFA_post_row0",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row0 = %s",mystring); }

	EFAvalue = GetGlobalSpec("EFA_post_row1",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row1 = %s",mystring); }

	EFAvalue = GetGlobalSpec("EFA_post_row2",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row2 = %s",mystring); } 	

        EFAvalue = GetGlobalSpec("EFA_post_row3",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row3 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row4",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row4 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row5",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row5 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row6",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row6 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row7",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row7 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row8",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row8 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row9",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row9 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row10",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row10 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row11",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row11 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row12",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row12 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row13",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row13 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row14",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row14 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row15",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row15 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row16",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row16 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row17",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row17 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row18",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row18 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row19",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row19 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row20",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row20 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row21",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row21 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row22",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row22 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row23",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row23 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row24",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row24 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row25",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row25 = %s",mystring); }

 	EFAvalue = GetGlobalSpec("EFA_post_row26",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row26 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row27",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row27 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row28",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row28 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row29",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row29 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row30",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row30 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row31",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row31 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row32",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row32 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row33",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row33 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row34",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row34 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row35",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row35 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row36",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row36 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row37",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row37 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row38",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row38 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row39",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row39 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row40",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row40 = %s",mystring); } 	

  	EFAvalue = GetGlobalSpec("EFA_post_row41",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row41 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row42",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row42 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row43",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row43 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row44",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row44 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row45",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row45 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row46",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row46 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row47",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row47 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row48",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row48 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row49",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row49 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row50",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row50 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row51",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row51 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row52",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row52 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row53",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row53 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row54",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row54 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row55",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row55 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row56",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row56 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row57",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row57 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row58",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row58 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row59",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row59 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row60",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row60 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row61",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row61 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row62",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row62 = %s",mystring); } 	

 	EFAvalue = GetGlobalSpec("EFA_post_row63",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ AddToDmsg(xcoord, ycoord, site, " EFA_post_row63 = %s",mystring); } 

	//********************************************************************************************************
	//*********** Hard code to send all repair flags to testware on April 20 2004 ****************************
	//********************************************************************************************************
        int Bool_rep_data;
        char storage_hai[BUFSIZE];
	
	// Send Repair Flags to Testware for ICACHE
	//-----------------------------------------
	
        GetGlobalSpec("icanom_0",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icanom_0", Bool_rep_data);

        GetGlobalSpec("icanom_0_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icanom_0_post", Bool_rep_data);
	   
        GetGlobalSpec("icanom_1",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icanom_1", Bool_rep_data);
 
        GetGlobalSpec("icanom_1_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icanom_1_post", Bool_rep_data);
	 
        GetGlobalSpec("icarep_0",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icarep_0", Bool_rep_data);

        GetGlobalSpec("icarep_0_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icarep_0_post", Bool_rep_data);
	   
        GetGlobalSpec("icarep_1",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icarep_1", Bool_rep_data);
 
        GetGlobalSpec("icarep_1_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icarep_1_post", Bool_rep_data);

        GetGlobalSpec("icanorep_0",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icanorep_0", Bool_rep_data);

        GetGlobalSpec("icanorep_0_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icanorep_0_post", Bool_rep_data);
	   
        GetGlobalSpec("icanorep_1",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icanorep_1", Bool_rep_data);
 
        GetGlobalSpec("icanorep_1_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "icanorep_1_post", Bool_rep_data);

	// Send Repair Flags to Testware for DCACHE
	//-----------------------------------------
	
        GetGlobalSpec("dcanom_0",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcanom_0", Bool_rep_data);

        GetGlobalSpec("dcanom_0_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcanom_0_post", Bool_rep_data);
	   
        GetGlobalSpec("dcanom_1",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcanom_1", Bool_rep_data);
 
        GetGlobalSpec("dcanom_1_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcanom_1_post", Bool_rep_data);
  
        GetGlobalSpec("dcarep_0",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcarep_0", Bool_rep_data);

        GetGlobalSpec("dcarep_0_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcarep_0_post", Bool_rep_data);
	   
        GetGlobalSpec("dcarep_1",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcarep_1", Bool_rep_data);
 
        GetGlobalSpec("dcarep_1_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcarep_1_post", Bool_rep_data);
  
        GetGlobalSpec("dcanorep_0",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcanorep_0", Bool_rep_data);

        GetGlobalSpec("dcanorep_0_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcanorep_0_post", Bool_rep_data);
	   
        GetGlobalSpec("dcanorep_1",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcanorep_1", Bool_rep_data);
 
        GetGlobalSpec("dcanorep_1_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "dcanorep_1_post", Bool_rep_data);

 	// Send Repair Flags to Testware for L2DATA
	//-----------------------------------------
	
        GetGlobalSpec("l2dtnom_0",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtnom_0", Bool_rep_data);

        GetGlobalSpec("l2dtnom_0_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtnom_0_post", Bool_rep_data);
	   
        GetGlobalSpec("l2dtnom_1",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtnom_1", Bool_rep_data);
 
        GetGlobalSpec("l2dtnom_1_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtnom_1_post", Bool_rep_data);
  
        GetGlobalSpec("l2dtrep_0",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtrep_0", Bool_rep_data);

        GetGlobalSpec("l2dtrep_0_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtrep_0_post", Bool_rep_data);
	   
        GetGlobalSpec("l2dtrep_1",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtrep_1", Bool_rep_data);
 
        GetGlobalSpec("l2dtrep_1_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtrep_1_post", Bool_rep_data);
  
        GetGlobalSpec("l2dtnorep_0",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtnorep_0", Bool_rep_data);

        GetGlobalSpec("l2dtnorep_0_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtnorep_0_post", Bool_rep_data);
	   
        GetGlobalSpec("l2dtnorep_1",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtnorep_1", Bool_rep_data);
 
        GetGlobalSpec("l2dtnorep_1_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2dtnorep_1_post", Bool_rep_data);

 	// Send Repair Flags to Testware for L2TAG
	//-----------------------------------------
	
        GetGlobalSpec("l2tanom",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2tanom", Bool_rep_data);

        GetGlobalSpec("l2tanom_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2tanom_post", Bool_rep_data);
   
        GetGlobalSpec("l2tarep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2tarep", Bool_rep_data);

        GetGlobalSpec("l2tarep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2tarep_post", Bool_rep_data);
   
        GetGlobalSpec("l2tanorep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2tanorep", Bool_rep_data);

        GetGlobalSpec("l2tanorep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l2tanorep_post", Bool_rep_data);
	   
 	// Send Repair Flags to Testware for L3TAG
	//-----------------------------------------
	
        GetGlobalSpec("l3tanom",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l3tanom", Bool_rep_data);

        GetGlobalSpec("l3tanom_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l3tanom_post", Bool_rep_data);
   
        GetGlobalSpec("l3tarep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l3tarep", Bool_rep_data);

        GetGlobalSpec("l3tarep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l3tarep_post", Bool_rep_data);
   
        GetGlobalSpec("l3tanorep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l3tanorep", Bool_rep_data);

        GetGlobalSpec("l3tanorep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "l3tanorep_post", Bool_rep_data);
 
  	// Send Repair Flags to Testware for T512_11
	//------------------------------------------
	
        GetGlobalSpec("t512_11nom",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_11nom", Bool_rep_data);

        GetGlobalSpec("t512_11nom_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_11nom_post", Bool_rep_data);
   
        GetGlobalSpec("t512_11rep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_11rep", Bool_rep_data);

        GetGlobalSpec("t512_11rep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_11rep_post", Bool_rep_data);
   
        GetGlobalSpec("t512_11norep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_11norep", Bool_rep_data);

        GetGlobalSpec("t512_11norep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_11norep_post", Bool_rep_data);
 
  	// Send Repair Flags to Testware for T512_12
	//------------------------------------------
	
        GetGlobalSpec("t512_12nom",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_12nom", Bool_rep_data);

        GetGlobalSpec("t512_12nom_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_12nom_post", Bool_rep_data);
   
        GetGlobalSpec("t512_12rep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_12rep", Bool_rep_data);

        GetGlobalSpec("t512_12rep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_12rep_post", Bool_rep_data);
   
        GetGlobalSpec("t512_12norep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_12norep", Bool_rep_data);

        GetGlobalSpec("t512_12norep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_12norep_post", Bool_rep_data);

  	// Send Repair Flags to Testware for T512_13
	//------------------------------------------
	
        GetGlobalSpec("t512_13nom",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_13nom", Bool_rep_data);

        GetGlobalSpec("t512_13nom_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_13nom_post", Bool_rep_data);
   
        GetGlobalSpec("t512_13rep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_13rep", Bool_rep_data);

        GetGlobalSpec("t512_13rep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_13rep_post", Bool_rep_data);
   
        GetGlobalSpec("t512_13norep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_13norep", Bool_rep_data);

        GetGlobalSpec("t512_13norep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_13norep_post", Bool_rep_data);
 	
  	// Send Repair Flags to Testware for T512_21
	//------------------------------------------
	
        GetGlobalSpec("t512_21nom",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_21nom", Bool_rep_data);

        GetGlobalSpec("t512_21nom_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_21nom_post", Bool_rep_data);
   
        GetGlobalSpec("t512_21rep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_21rep", Bool_rep_data);

        GetGlobalSpec("t512_21rep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_21rep_post", Bool_rep_data);
   
        GetGlobalSpec("t512_21norep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_21norep", Bool_rep_data);

        GetGlobalSpec("t512_21norep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_21norep_post", Bool_rep_data);
 		
  	// Send Repair Flags to Testware for T512_22
	//------------------------------------------
	
        GetGlobalSpec("t512_22nom",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_22nom", Bool_rep_data);

        GetGlobalSpec("t512_22nom_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_22nom_post", Bool_rep_data);
   
        GetGlobalSpec("t512_22rep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_22rep", Bool_rep_data);

        GetGlobalSpec("t512_22rep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_22rep_post", Bool_rep_data);
   
        GetGlobalSpec("t512_22norep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_22norep", Bool_rep_data);

        GetGlobalSpec("t512_22norep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_22norep_post", Bool_rep_data);
		
  	// Send Repair Flags to Testware for T512_23
	//------------------------------------------
	
        GetGlobalSpec("t512_23nom",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_23nom", Bool_rep_data);

        GetGlobalSpec("t512_23nom_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_23nom_post", Bool_rep_data);
   
        GetGlobalSpec("t512_23rep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_23rep", Bool_rep_data);

        GetGlobalSpec("t512_23rep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_23rep_post", Bool_rep_data);
   
        GetGlobalSpec("t512_23norep",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_23norep", Bool_rep_data);

        GetGlobalSpec("t512_23norep_post",storage_hai);
        if (strcmp(storage_hai,"TRUE") == 0) { Bool_rep_data = 1; }
        else                                 { Bool_rep_data = 0; }
        AddToDmsg(xcoord, ycoord, 0, " %s=%d", "t512_23norep_post", Bool_rep_data);
 			
 	//*********************************************************************	
 
   return TRUE;
}

//
//boolean CheckForAlarms() {
//   int              result;
//
//   //Get the actual enumeration for this register using expression processor.
//   result = read_int((reg_names)ABSTATUS, "ETIC_simulation", __FILE__, __LINE__);
//   result &= 0x0000003f;
//   if (result) {
//        printf ("\n********************************************************************\n");
//        printf ("CheckForAlarms::The following Supplies have hit thier clamp limits: ");
//        if (result & 0x00000001) printf("DUTP0 ");
//        if (result & 0x00000002) printf("DUTP1 ");
//        if (result & 0x00000004) printf("DUTP2 ");
//        if (result & 0x00000008) printf("DUTP3 ");
//        if (result & 0x00000010) printf("CPMU0 ");
//        if (result & 0x00000020) printf("CPMU1 ");
//        printf ("\n********************************************************************\n");
//
//        return TRUE;
//   }
//   return FALSE;
//}
//


//------------------------------------------------------------------------------
void TestWareDLOG::Setup( EV_SetupDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::Setup()!!!" << endl;
   memset(Dmsg,'\0',sizeof(Dmsg)); //Clear Dmsg 
   firstwafer = 1;
   waferstarted = 0;
} // TestWareDLOG::Setup */

//------------------------------------------------------------------------------
void TestWareDLOG::ExecStart(EV_ExecStartDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::ExecStart()!!!" << endl;
} // TestWareDLOG::ExecStart */

//------------------------------------------------------------------------------
void TestWareDLOG::ExecEnd(EV_ExecEndDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::ExecEnd()!!!" << endl;
} // TestWareDLOG::ExecEnd */

//------------------------------------------------------------------------------
void TestWareDLOG::StartOfTest( EV_TestDlog& dlog, FILE* fout, boolean immediate, void* ptr )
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
   
        //////////////////////////////////////////////////////////////////////////
        //  Hai4_note : To make when PCMNumber is reset and display on DataView. // 
        //////////////////////////////////////////////////////////////////////////
	printf("Hai4_note : StartOfTest is executed and PCMNumber=0. \n\n");                                
   
	PCMNumber = 0;
 	CheetahFailingTests = 0;
   }

} // TestWareDLOG::StartOfTest */

//------------------------------------------------------------------------------
void TestWareDLOG::EndOfTest( EV_EndOfTestDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{  
        //////////////////////////////////////////////////////////////////////////
        //  Hai5_note : EndOfTest is called and display on DataView. // 
        //////////////////////////////////////////////////////////////////////////
// Hai comas out 07-10-2003 for TTR
//	printf("Hai5_note : EndOfTest is executed. \n\n");                              


   //At the end of the test, send a bin number for all selected sites.

   cout << "TestWareDLOG::EndOfTest()!!!" << endl;
   EVO_Flow *FlowPtr = (EVO_Flow *) EV_CURTP->GetActiveNewFlow();   // get pointer to active Flow
   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   int rownum = 0; int colnum = 0;
   char DieIDStr[BUFSIZE];
   // Hai added 11-14-02
   char PrgmIDStr[BUFSIZE];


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
	// BuildDieID(DieIDStr);
	BuildEfuseID(DieIDStr);
        SendBitCounts();
	SendFuseSuccess();   // Hai add Jan 10 2004
	printf("DieIDStr returned the following value: %s\n",DieIDStr);
	
	// Hai added 11-14-02
	BuildPrgmID(PrgmIDStr);
 	printf("PrgmIDStr returned the following value: %s\n",PrgmIDStr);	
   }

   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
	const EVO_Bin *BinPtr = FlowPtr->GetBin(site);          // get the last bin/site
	float testime = (FlowPtr->GetLastExecTimeExpr()->GetValue(site)); //elapsed time (test time)
	if (BinPtr != NULL) {
	   AddToDmsg(xcoord, ycoord, site, " FUSEID=%s BIN=%d SOFTBIN=%d TTIME=%f PGREV=%s ",DieIDStr, 
		BinPtr->GetHWBin(),BinPtr->GetSoftBinNumber(),testime , PrgmIDStr);  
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
void TestWareDLOG::Reset( EV_ResetDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::Reset()!!!" << endl;
   EndWafer();
} // TestWareDLOG::Reset */

//------------------------------------------------------------------------------
void TestWareDLOG::Summary( EV_SummaryDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::Summary()!!!" << endl;
   EndWafer();
} // TestWareDLOG::Summary */

//------------------------------------------------------------------------------
void TestWareDLOG::Wafer( EV_WaferDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::Wafer()!!!" << endl;
   memset(Dmsg,'\0',sizeof(Dmsg)); 				    //Clear Dmsg 
   NewWafer();
} // TestWareDLOG::Wafer */

//------------------------------------------------------------------------------
void TestWareDLOG::Characterize( EV_CharacterizeDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::Characterize()!!!" << endl;
   int numresults = dlog.GetuFlowCharRows();
   //int col = dlog.GetTestColumnNumber();

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   char TestFlag[BUFSIZE];

   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      for (int32 row = 0; row < numresults; row++) {
	      AddToDmsg(xcoord, ycoord, site, " %s=%f", dlog.GetuFlowComment(row), 
		dlog.GetData(row,0));
      }
   }
} // TestWareDLOG::Characterize */

//------------------------------------------------------------------------------
void TestWareDLOG::Release( EV_ReleaseDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::Release()!!!" << endl;
} // TestWareDLOG::Release */

//------------------------------------------------------------------------------
void TestWareDLOG::TestVoltagePMU( EV_VoltagePMUDlog& dlog, FILE* fout, boolean immediate, void* ptr )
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
//        if (PCMNumber == 31) PCMNumber = 56;     Hai comas out 05/09/02 for Jaguar
        sprintf(TestFlag, "PCM%d",PCMNumber);

        if ((PCM_V1 == 0.0 && PCM_I1 == 0.0 )) {
           PCM_V1 = dlog.GetValue(0);
           PCM_I1 = GetGlobalSpec("ipcm_Force1",storage);
           if ( !dlog.GetAttr(PinIndex)) FailFlag++;
           numresults = 0;
           
//           printf("Hai_1. \n\n");                              
                    
        } else {
           PCM_V2 = dlog.GetValue(0);
           PCM_I2 = GetGlobalSpec("ipcm_Force2",storage);
           
//           printf("Hai_2. \n\n");                              
                      
           if ((PCM_V1 < 1.5)&&(PCM_V2 < 1.5)) {
                PCMresistance = ((PCM_V2-PCM_V1) / (PCM_I2-PCM_I1));
//              if (PCMNumber >=56 && PCMNumber <=58) PCMresistance = (PCMresistance /250);    Hai comas-out 05/09/02 and add in the line below
//              if (PCMNumber >=59 && PCMNumber <=61) PCMresistance = (PCMresistance /500);

//              PCMresistance = (PCMresistance /200);    // For Jaguar
                PCMresistance = (PCMresistance /10);     // For Panther
		
                
//           printf("Hai_3. \n\n");                              
                                             

           } else {
                PCMresistance = 100000.0;
                
//           printf("Hai_4. \n\n");                              
                
           }
           PCM_V1 = PCM_V2 = PCM_I1 = PCM_I2 = 0.0;
           AddToDmsg(xcoord, ycoord, 0, " %s=%f", TestFlag, PCMresistance);
           PCMNumber++;
           if ( !dlog.GetAttr(PinIndex)) FailFlag++;
           numresults = 0;
           
//           printf("Hai_5. \n\n");                              
           
           
           
        }
    }

//           printf("Hai_6. \n\n");                              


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
void TestWareDLOG::TestVoltageADC( EV_VoltageAdcDlog& dlog, FILE* fout, boolean immediate, void* ptr )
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
void TestWareDLOG::TestCurrentPMU( EV_CurrentPMUDlog& dlog, FILE* fout, boolean immediate, void* ptr )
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
      
      // Remember +1 because PCM number has been increased by 1   -----   Hai added 04-08-2004 for 2 pin mode
      if (PCMNumber == 129) sprintf(TestFlag, "PCM29_30ns");
      if (PCMNumber == 130) sprintf(TestFlag, "PCM29_300ns");      
      if (PCMNumber == 131) sprintf(TestFlag, "PCM92_30ns");
      if (PCMNumber == 132) sprintf(TestFlag, "PCM92_300ns");      
      if (PCMNumber == 133) sprintf(TestFlag, "PCM93_30ns");
      if (PCMNumber == 134) sprintf(TestFlag, "PCM93_300ns");      
      if (PCMNumber == 135) sprintf(TestFlag, "PCM94_30ns");
      if (PCMNumber == 136) sprintf(TestFlag, "PCM94_300ns");      
      if (PCMNumber == 137) sprintf(TestFlag, "PCM95_30ns");
      if (PCMNumber == 138) sprintf(TestFlag, "PCM95_300ns");      
      if (PCMNumber == 139) sprintf(TestFlag, "PCM96_30ns");
      if (PCMNumber == 140) sprintf(TestFlag, "PCM96_300ns");      
      if (PCMNumber == 141) sprintf(TestFlag, "PCM122_30ns");
      if (PCMNumber == 142) sprintf(TestFlag, "PCM122_300ns");      
      if (PCMNumber == 143) sprintf(TestFlag, "PCM123_30ns");
      if (PCMNumber == 144) sprintf(TestFlag, "PCM123_300ns");      
      if (PCMNumber == 145) sprintf(TestFlag, "PCM124_30ns");
      if (PCMNumber == 146) sprintf(TestFlag, "PCM124_300ns");      
      if (PCMNumber == 147) sprintf(TestFlag, "PCM125_30ns");
      if (PCMNumber == 148) sprintf(TestFlag, "PCM125_300ns");      
      if (PCMNumber == 149) sprintf(TestFlag, "PCM126_30ns");
      if (PCMNumber == 150) sprintf(TestFlag, "PCM126_300ns");      
      if (PCMNumber == 151) sprintf(TestFlag, "PCM127_30ns");
      if (PCMNumber == 152) sprintf(TestFlag, "PCM127_300ns");      
      // 2 pin mode
      if (PCMNumber == 153) sprintf(TestFlag, "PCM97_000mV");
      if (PCMNumber == 154) sprintf(TestFlag, "PCM97_050mV");      
      if (PCMNumber == 155) sprintf(TestFlag, "PCM97_100mV");
      if (PCMNumber == 156) sprintf(TestFlag, "PCM97_150mV");      
      if (PCMNumber == 157) sprintf(TestFlag, "PCM97_200mV");
      if (PCMNumber == 158) sprintf(TestFlag, "PCM97_250mV");      
      if (PCMNumber == 159) sprintf(TestFlag, "PCM97_300mV");
      // 2 pin mode
      if (PCMNumber == 160) sprintf(TestFlag, "PCM98_1100mV");
      if (PCMNumber == 161) sprintf(TestFlag, "PCM98_1050mV");      
      if (PCMNumber == 162) sprintf(TestFlag, "PCM98_1000mV");
      if (PCMNumber == 163) sprintf(TestFlag, "PCM98_0950mV");      
      if (PCMNumber == 164) sprintf(TestFlag, "PCM98_0900mV");
      if (PCMNumber == 165) sprintf(TestFlag, "PCM98_0850mV");      
      if (PCMNumber == 166) sprintf(TestFlag, "PCM98_0800mV");
      // 2 pin mode
      if (PCMNumber == 167) sprintf(TestFlag, "PCM99_1100mV");
      if (PCMNumber == 168) sprintf(TestFlag, "PCM99_1050mV");      
      if (PCMNumber == 169) sprintf(TestFlag, "PCM99_1000mV");
      if (PCMNumber == 170) sprintf(TestFlag, "PCM99_0950mV");      
      if (PCMNumber == 171) sprintf(TestFlag, "PCM99_0900mV");
      if (PCMNumber == 172) sprintf(TestFlag, "PCM99_0850mV");      
      if (PCMNumber == 173) sprintf(TestFlag, "PCM99_0800mV");
      // 2 pin mode
      if (PCMNumber == 174) sprintf(TestFlag, "PCM100_000mV");
      if (PCMNumber == 175) sprintf(TestFlag, "PCM100_050mV");      
      if (PCMNumber == 176) sprintf(TestFlag, "PCM100_100mV");
      if (PCMNumber == 177) sprintf(TestFlag, "PCM100_150mV");      
      if (PCMNumber == 178) sprintf(TestFlag, "PCM100_200mV");
      if (PCMNumber == 179) sprintf(TestFlag, "PCM100_250mV");      
      if (PCMNumber == 180) sprintf(TestFlag, "PCM100_300mV");
      // 2 pin mode
      if (PCMNumber == 181) sprintf(TestFlag, "PCM101_1100mV");
      if (PCMNumber == 182) sprintf(TestFlag, "PCM101_1050mV");      
      if (PCMNumber == 183) sprintf(TestFlag, "PCM101_1000mV");
      if (PCMNumber == 184) sprintf(TestFlag, "PCM101_0950mV");      
      if (PCMNumber == 185) sprintf(TestFlag, "PCM101_0900mV");
      if (PCMNumber == 186) sprintf(TestFlag, "PCM101_0850mV");      
      if (PCMNumber == 187) sprintf(TestFlag, "PCM101_0800mV");
      // 2 pin mode
      if (PCMNumber == 188) sprintf(TestFlag, "PCM102_000mV");
      if (PCMNumber == 189) sprintf(TestFlag, "PCM102_050mV");      
      if (PCMNumber == 190) sprintf(TestFlag, "PCM102_100mV");
      if (PCMNumber == 191) sprintf(TestFlag, "PCM102_150mV");      
      if (PCMNumber == 192) sprintf(TestFlag, "PCM102_200mV");
      if (PCMNumber == 193) sprintf(TestFlag, "PCM102_250mV");      
      if (PCMNumber == 194) sprintf(TestFlag, "PCM102_300mV");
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
void TestWareDLOG::TestCurrentPS( EV_CurrentPSDlog& dlog, FILE* fout, boolean immediate, void* ptr )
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
void TestWareDLOG::TestCurrentPSPattern( EV_CurPSPatDlog& dlog, FILE* fout, boolean immediate, void* ptr )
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
void TestWareDLOG::TestPatterns( EV_PatsDlog& dlog, FILE* fout, boolean immediate, void* ptr )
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
   
   // suffix will be the remaining characters of TestObject from the '-'
   suffix = strchr(TestObject,'_');

   strcpy(PatSequence, evc_RunTime::GetPatternSequenceName());
   strcpy(PatName, dlog.GetDpmAddr());
   
   
   
   ////////////////////////////////////////////////////////////
   //  Hai6_note : printf statement will display on DataView. // 
   ////////////////////////////////////////////////////////////       
//   printf("Hai6--- inline test object name :  %s\n\n",TestObject); 
//   printf("Hai6--- inline sequence name    :  %s\n\n",PatSequence);     
//   printf("Hai6--- inline pattern name     :  %s\n\n",PatName);   
      
      
      
   if (PatName[0] == '\0' || strcmp(PatName, "Not used") == 0) {
     strcpy(PatName, dlog.GetCpmAddr());
     
//     printf("Hai6--- inline pattern name     :  %s\n\n",PatName);   
    
     if (PatName[0] == '\0' || strcmp(PatName, "Not used") == 0) {
	fprintf(stderr, "TestWareDLOG: Error - Could not get the pattern name.\n");
	strcpy(PatName, "UNKNOWNpatt");
     }
   }
   if ((charptr = strstr(PatName, "S06E665")) != NULL) {
     // Inside this if statement is code to handle bootbus patterns
     sprintf(TWDataFlag, "%s", "bootbus");
     sprintf(TestFlag,   "%s", "bootbus");

     if (suffix != NULL) strcat(TWDataFlag,suffix);
     if (suffix != NULL) strcat(TestFlag,suffix);
   }
   else if ((charptr = strstr(PatName, "jtag_")) != NULL) {
     charptr = strstr(PatName, " ");
     *charptr = '\0';  // terminate pattern_name before the space

     sprintf(TWDataFlag, "%s_flag", PatName);
     sprintf(TestFlag, "%s_flag", PatName);
   }
   else if ((charptr = strstr(PatName, "_mt_")) != NULL) {
     sprintf(TWDataFlag, "mt_flag");
     sprintf(TestFlag,   "mt_flag");
   }
   else if ((charptr = strstr(PatName, "_scancheck_")) != NULL) {
     sprintf(TWDataFlag, "scancheck_flag");
     sprintf(TestFlag,   "scancheck_flag");
   }
   else if ((charptr = strstr(PatName, "ni_rt_")) != NULL) {
     sprintf(TWDataFlag, "tims_flag");
     sprintf(TestFlag,   "tims_flag");
   }
   else {  // Normal non-bootbus patterns
     
     //Need to rename patterns and remove this _ram_lp dependence. SKPY
     if ((charptr = strstr(PatName, "_ram_")) != NULL) *charptr = '\0';  // terminate cheetah pattern name
     else if ((charptr = strstr(PatName, " + ")) != NULL) *charptr = '\0';  // terminate pattern name
	
     //Leave the _dp on for Testware, but strip it to OR with other 6n flag
     sprintf(TWDataFlag, "%s",EV_NS(PatName));
     if (suffix != NULL) strcat(TWDataFlag,suffix);
     // Drop the remaining characters of PatName at '_dp'
     //   if ((charptr = strstr(PatName, "_dp")) != NULL) *charptr = '\0';
     sprintf(TestFlag, "%s",EV_NS(PatName));
   }
   
   ////////////////////////////////////////////////////////////
   //  Hai6_note : printf statement will display on DataView. // 
   ////////////////////////////////////////////////////////////       
//   printf("Hai6--- inline TWDataFlag  name :  %s\n\n",TWDataFlag); 
//   printf("Hai6--- inline TestFlag name    :  %s\n\n",TestFlag);     
    
   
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

  // if (CheckForAlarms()) UpdateSpec("OverLoadFlag","TRUE");
} // TestWareDLOG::TestPatterns */

//------------------------------------------------------------------------------
void TestWareDLOG::TestPins( EV_PinsDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::TestPins()!!!" << endl;
} // TestWareDLOG::TestPins */

//------------------------------------------------------------------------------
void TestWareDLOG::TestPinsSeq( EV_PSeqDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::TestPinsSeq()!!!" << endl;
} // TestWareDLOG::TestPinsSeq */

//------------------------------------------------------------------------------
void TestWareDLOG::TestPinsType( EV_PinsTypeDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::TestPinsType()!!!" << endl;
} // TestWareDLOG::TestPinsType */

//------------------------------------------------------------------------------
void TestWareDLOG::TestFloat( EV_FloatDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::TestFloat()!!!" << endl;
} // TestWareDLOG::TestFloat */

//------------------------------------------------------------------------------
void TestWareDLOG::TestInt( EV_IntDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::TestInt()!!!" << endl;
} // TestWareDLOG::TestInt */

//------------------------------------------------------------------------------
void TestWareDLOG::TestCapacitance( EV_CapacitanceDlog& dlog, FILE* fout, boolean immediate, void* ptr )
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
void TestWareDLOG::TestLinearity( EV_LinearityDlog& dlog, FILE* fout, boolean immediate, void* ptr )
{
   if (DEBUG) cout << "TestWareDLOG::TestLinearity()!!!" << endl;
} // TestWareDLOG::TestLinearity */

//------------------------------------------------------------------------------
void TestWareDLOG::TestFrequency( EV_FrequencyDlog& dlog, FILE* fout, boolean immediate, void* ptr )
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
void TestWareDLOG::TestRedundancy(EV_RedundancyDlog&dlog, FILE* fout, boolean immediate, void* ptr)
{
   if (DEBUG) cout << "TestWareDLOG::TestRedundancy()!!!" << endl;
   
   int  FailFlag = 0;
   char * charptr;

   ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
   ev_SiteIterator nSites (&SelectedSites);
   char PatSequence[BUFSIZE]="";
   char TestObject[BUFSIZE]="";
   char TestColTitle[BUFSIZE]="";
   char *suffix;
   char PatName[BUFSIZE]="";
   char TestFlag[BUFSIZE]="";
   char TWDataFlag[BUFSIZE]="";
   char value[BUFSIZE]="";
   memset(value,'\0',sizeof(value)); //Since we have to 'strcat' value below

   sprintf(TestObject, "%s",EV_NS(dlog.GetTestObject()));
   
//   printf("Hai9--- Test object name :  %s\n\n",TestObject); 
   
   strcat(TestObject, "_APG6N");
      
   sprintf(TestFlag, "%s",EV_NS(TestObject));
   
//--------------------------------------------------------------------------
//   printf("Hai9--- Test object name :  %s\n\n",TestObject); 
//   printf("Hai9--- TestFlag name    :  %s\n\n",TestFlag);     

   sprintf(TestColTitle, "%s",EV_NS(dlog.GetTestColTitle()));
//   printf("Hai9--- Test col title name :  %s\n\n",TestColTitle); 
   if (strstr(TestColTitle, "ClearRedundancyBM")) return ;

//--------------------------------------------------------------------------
 
// Note : Assume all pattrens are memory pattern (APG using CPM or CPM only)
//   strcpy(PatName, dlog.GetCpmAddr());
  
//     if (PatName[0] == '\0' || strcmp(PatName, "Not used") == 0) {
//	fprintf(stderr, "TestWareDLOG: Error - Could not get the pattern name.\n");
//	strcpy(PatName, "UNKNOWNpatt");
//     }
   
   for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {
      FailFlag = dlog.GetResult() ? 0:1;
      
//      printf("Hai9--- FailFlag         :  %d\n\n",FailFlag);     

      AddToDmsg(xcoord, ycoord, site, " %s=%d", TestFlag, FailFlag);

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
   
} // TestWareDLOG::TestRedundancy */

//------------------------------------------------------------------------------
const char* TestWareDLOG::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TestWareDLOG::CompileDate */
