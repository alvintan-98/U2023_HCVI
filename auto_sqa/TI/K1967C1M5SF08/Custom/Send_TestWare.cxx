// ****************************************************************************
// * LTX FUSION VX250 Memory Test Program - V1.0
// * Suported in enVision R11.1.4.3 
// *
// * TWPDLDlog is DataLog Custom methods modified from TestWareDlog.cxx
// * Its primary usage is to maintain the Flag generation and to send data to 
// * TestWare using TI standard TWPDL expression functions.
// * The pipe to TestWare is closed, and TI TW_AC controls the wafer handling.
// *
// * PLEASE BE COURTEOUS TO YOUR COLLEAGUES, please log any changes here, 
// * and add the same comments when you check the file in.  There are
// * scripts running that use these comments.  Thanks.
// *
// * Revision History:
// * JohnM      4/06/05      Created for TI By John Mathew
//******************************************************************************
//******************************************************************************
//
//  Module : Send_TestWare.cxx
//  Purpose: Source file for Send_TestWare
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
#include <TIRedundancySupport.hxx>
#include <tm_globals.hxx> //cool bag of goodies.
#include <register_names.h>
#define FILEMASK  0666
#define SWAPHARDSOFTBINS   1
// IMPORT LIBRARIES ************************************************************

#include "Send_TestWare.hxx"
#include "Send_TestWare.mid"

const int   DEBUG = 1;
const int   BUFSIZE = 4096;

unsigned int GetGlobalSpec(char * Flag, char * value) {
   char ExprToRecieve[BUFSIZE];
   double result;

   if (InstantExpr((const char *)Flag, EXPR_ANY, result,  ExprToRecieve, BUFSIZE)) {
        strcpy (value, ExprToRecieve);
        return (unsigned int)result;
   }
   else return 1;
}

boolean Update_TWPDLDataLogRealVariable(double value, char *unit, const char *TWVar, ...) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   char buffer[BUFSIZE];
     
   va_list argp;
   va_start(argp, TWVar);
   int nPrinted = vsprintf(buffer, TWVar, argp);
   va_end(argp);


   sprintf(ExprToSend, "TWPDLDataLogRealVariable('%s','%s',%f,TWDataType:TWNominalData)",buffer, unit, value);
   if (DEBUG) fprintf(stderr, "DatalogReal Attempting to set %s \n",ExprToSend);

   if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) {
          return TRUE;
   }
   else {
          printf("\n****FAIL:TWPDL send: %s",buffer);
          return FALSE;
   }
}

boolean Update_TWPDLDataLogText (char *value,const char *TWVar, ...) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   char randomfiller [BUFSIZE];
   va_list argp;
   va_start(argp, TWVar);
   int nPrinted = vsprintf(randomfiller, TWVar, argp);
   va_end(argp);


   sprintf(ExprToSend, "TWPDLDataLogText('%s','%s',TWDataType:TWMinimumData)",randomfiller, value);
   if (DEBUG) fprintf(stderr, "DatalogText Attempting to set %s \n",ExprToSend);

   if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) {
          return TRUE;
   }
   else {
          printf("\n****FAIL:TWPDL send: %s",randomfiller);
          return FALSE;
   }
      printf("\n Debug6 JJJ \n ");

}

boolean Update_TWPDLDataLogVariable(int value, const char *TWVar, ...) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];
   char wastespace[BUFSIZE];
   
   va_list argp;
   va_start(argp, TWVar);
   int nPrinted = vsprintf(wastespace, TWVar, argp);
   va_end(argp);

   sprintf(ExprToSend, "TWPDLDataLogVariable('%s',%d,TWDataType:TWNominalData)",wastespace, value);
   if (DEBUG) fprintf(stderr, "DatalogVar Attempting to set %s \n",ExprToSend);

   if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) {
          return TRUE;
   }
   else {
          printf("\n****FAIL:TWPDL send: %s",wastespace);
          return FALSE;
   }
}

boolean Update_TWPDLDataLogPrint() {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];

   sprintf(ExprToSend, "TWPDLDataLogPrint()");
   if (DEBUG) fprintf(stderr, "In Print Routine Attempting to set %s \n",ExprToSend);

   if (InstantExpr((const char *)ExprToSend,EXPR_ANY,result,ExprToRecieve,BUFSIZE)) {
          return TRUE;
   }
   else {
          printf("\n****FAIL:TWPDL send: %s\n",ExprToSend);
          return FALSE;
   }
}
boolean SendBitCounts (){
//********************************************************************************************************
//************************** Hard code to send EFA content to testware ***********************************
//********************************************************************************************************
        unsigned int EFAvalue;
        char specs1[BUFSIZE]; 
        char mystring[10];
        
	// PRE-EFUSE BLOWN for Normal READ

	EFAvalue = GetGlobalSpec("EFA_pre_row0",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row0"); }
 
	EFAvalue = GetGlobalSpec("EFA_pre_row1",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row1"); }

	EFAvalue = GetGlobalSpec("EFA_pre_row2",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row2"); }

        EFAvalue = GetGlobalSpec("EFA_pre_row3",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row3"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_row4",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row4"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_row5",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row5"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_row6",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row6"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_row7",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row7"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_row8",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row8"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_row9",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row9"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_row10",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row10"); }  
         
 	EFAvalue = GetGlobalSpec("EFA_pre_row11",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row11"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row12",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row12"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row13",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row13"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row14",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row14"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row15",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row15"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row16",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row16"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row17",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row17"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row18",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row18"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row19",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row19"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row20",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row20"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row21",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row21"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row22",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row22"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row23",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row23"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row24",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row24"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row25",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row25"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row26",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row26"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row27",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row27"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row28",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row28"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row29",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row29"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row30",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row30"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row31",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row31"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row32",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row32"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row33",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row33"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row34",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row34"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row35",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row35"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row36",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row36"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row37",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row37"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row38",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row38"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row39",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row39"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row40",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row40"); }   

  	EFAvalue = GetGlobalSpec("EFA_pre_row41",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row41"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row42",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row42"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row43",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row43"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row44",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row44"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row45",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row45"); }   
 
 	EFAvalue = GetGlobalSpec("EFA_pre_row46",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row46"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row47",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row47"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row48",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row48"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row49",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row49"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row50",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row50"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row51",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row51"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row52",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row52"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row53",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row53"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row54",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row54"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row55",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row55"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row56",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row56"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row57",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row57"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row58",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row58"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row59",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row59"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row60",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row60"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row61",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row61"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row62",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row62"); }   

 	EFAvalue = GetGlobalSpec("EFA_pre_row63",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_row63"); } 
	
	// PRE-EFUSE BLOWN for READ_1A

	EFAvalue = GetGlobalSpec("EFA_pre_1A_row0",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row0"); }
 
	EFAvalue = GetGlobalSpec("EFA_pre_1A_row1",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row1"); }

	EFAvalue = GetGlobalSpec("EFA_pre_1A_row2",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row2"); }

        EFAvalue = GetGlobalSpec("EFA_pre_1A_row3",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row3"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row4",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row4"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row5",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row5"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row6",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row6"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row7",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row7"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row8",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row8"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row9",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row9"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row10",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row10"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row11",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row11"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row12",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row12"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row13",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row13"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row14",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row14"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row15",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row15"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row16",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row16"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row17",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row17"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row18",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row18"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row19",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row19"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row20",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row20"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row21",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row21"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row22",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row22"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row23",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row23"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row24",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row24"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row25",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row25"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row26",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row26"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row27",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row27"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row28",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row28"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row29",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row29"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row30",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row30"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row31",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row31"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row32",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row32"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row33",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row33"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row34",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row34"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row35",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row35"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row36",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row36"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row37",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row37"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row38",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row38"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row39",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row39"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row40",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row40"); }

  	EFAvalue = GetGlobalSpec("EFA_pre_1A_row41",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row41"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row42",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row42"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row43",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row43"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row44",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row44"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row45",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row45"); }
 
 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row46",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row46"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row47",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row47"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row48",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row48"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row49",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row49"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row50",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row50"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row51",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row51"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row52",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row52"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row53",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row53"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row54",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row54"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row55",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row55"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row56",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row56"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row57",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row57"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row58",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row58"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row59",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row59"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row60",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row60"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row61",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row61"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row62",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row62"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1A_row63",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1A_row63"); }
	
	// PRE-EFUSE BLOWN for READ_1B

	EFAvalue = GetGlobalSpec("EFA_pre_1B_row0",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row0"); }
 
	EFAvalue = GetGlobalSpec("EFA_pre_1B_row1",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row1"); }

	EFAvalue = GetGlobalSpec("EFA_pre_1B_row2",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row2"); }

        EFAvalue = GetGlobalSpec("EFA_pre_1B_row3",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row3"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row4",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row4"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row5",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row5"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row6",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row6"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row7",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row7"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row8",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row8"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row9",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row9"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row10",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row10"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row11",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row11"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row12",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row12"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row13",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row13"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row14",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row14"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row15",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row15"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row16",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row16"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row17",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row17"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row18",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row18"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row19",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row19"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row20",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row20"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row21",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row21"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row22",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row22"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row23",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row23"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row24",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row24"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row25",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row25"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row26",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row26"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row27",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row27"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row28",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row28"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row29",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row29"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row30",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row30"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row31",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row31"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row32",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row32"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row33",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row33"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row34",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row34"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row35",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row35"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row36",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row36"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row37",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row37"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row38",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row38"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row39",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row39"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row40",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row40"); }

  	EFAvalue = GetGlobalSpec("EFA_pre_1B_row41",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row41"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row42",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row42"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row43",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row43"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row44",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row44"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row45",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row45"); }
 
 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row46",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row46"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row47",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row47"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row48",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row48"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row49",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row49"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row50",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row50"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row51",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row51"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row52",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row52"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row53",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row53"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row54",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row54"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row55",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row55"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row56",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row56"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row57",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row57"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row58",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row58"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row59",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row59"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row60",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row60"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row61",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row61"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row62",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row62"); }

 	EFAvalue = GetGlobalSpec("EFA_pre_1B_row63",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_pre_1B_row63"); }
		
	// POST-EFUSE BLOWN for Normal READ

	EFAvalue = GetGlobalSpec("EFA_post_row0",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row0"); }

	EFAvalue = GetGlobalSpec("EFA_post_row1",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row1"); }

	EFAvalue = GetGlobalSpec("EFA_post_row2",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row2"); }

        EFAvalue = GetGlobalSpec("EFA_post_row3",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row3"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row4",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row4"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row5",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row5"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row6",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row6"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row7",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row7"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row8",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row8"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row9",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row9"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row10",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row10"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row11",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row11"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row12",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row12"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row13",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row13"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row14",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row14"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row15",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row15"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row16",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row16"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row17",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row17"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row18",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row18"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row19",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row19"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row20",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row20"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row21",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row21"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row22",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row22"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row23",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row23"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row24",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row24"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row25",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row25"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row26",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row26"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row27",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row27"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row28",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row28"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row29",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row29"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row30",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row30"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row31",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row31"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row32",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row32"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row33",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row33"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row34",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row34"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row35",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row35"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row36",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row36"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row37",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row37"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row38",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row38"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row39",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row39"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row40",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row40"); }

  	EFAvalue = GetGlobalSpec("EFA_post_row41",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row41"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row42",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row42"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row43",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row43"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row44",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row44"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row45",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row45"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row46",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row46"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row47",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row47"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row48",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row48"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row49",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row49"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row50",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row50"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row51",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row51"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row52",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row52"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row53",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row53"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row54",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row54"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row55",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row55"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row56",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row56"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row57",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row57"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row58",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row58"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row59",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row59"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row60",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row60"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row61",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row61"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row62",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row62"); }

 	EFAvalue = GetGlobalSpec("EFA_post_row63",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_row63"); }
	
	// POST-EFUSE BLOWN for READ_1A

	EFAvalue = GetGlobalSpec("EFA_post_1A_row0",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row0"); }

	EFAvalue = GetGlobalSpec("EFA_post_1A_row1",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row1"); }

	EFAvalue = GetGlobalSpec("EFA_post_1A_row2",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row2"); }

        EFAvalue = GetGlobalSpec("EFA_post_1A_row3",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row3"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row4",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row4"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row5",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row5"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row6",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row6"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row7",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row7"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row8",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row8"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row9",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row9"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row10",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row10"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row11",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row11"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row12",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row12"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row13",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row13"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row14",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row14"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row15",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row15"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row16",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row16"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row17",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row17"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row18",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row18"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row19",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row19"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row20",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row20"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row21",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row21"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row22",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row22"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row23",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row23"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row24",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row24"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row25",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row25"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row26",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row26"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row27",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row27"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row28",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row28"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row29",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row29"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row30",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row30"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row31",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row31"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row32",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row32"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row33",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row33"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row34",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row34"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row35",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row35"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row36",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row36"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row37",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row37"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row38",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row38"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row39",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row39"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row40",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row40"); }

  	EFAvalue = GetGlobalSpec("EFA_post_1A_row41",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row41"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row42",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row42"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row43",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row43"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row44",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row44"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row45",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row45"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row46",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row46"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row47",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row47"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row48",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row48"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row49",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row49"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row50",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row50"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row51",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row51"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row52",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row52"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row53",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row53"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row54",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row54"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row55",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row55"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row56",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row56"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row57",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row57"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row58",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row58"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row59",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row59"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row60",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row60"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row61",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row61"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row62",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row62"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1A_row63",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1A_row63"); }
	
	// POST-EFUSE BLOWN for READ_1B

	EFAvalue = GetGlobalSpec("EFA_post_1B_row0",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row0"); }

	EFAvalue = GetGlobalSpec("EFA_post_1B_row1",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row1"); }

	EFAvalue = GetGlobalSpec("EFA_post_1B_row2",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row2"); }

        EFAvalue = GetGlobalSpec("EFA_post_1B_row3",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row3"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row4",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row4"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row5",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row5"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row6",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row6"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row7",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row7"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row8",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row8"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row9",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row9"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row10",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row10"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row11",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row11"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row12",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row12"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row13",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row13"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row14",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row14"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row15",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row15"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row16",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row16"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row17",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row17"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row18",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row18"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row19",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row19"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row20",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row20"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row21",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row21"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row22",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row22"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row23",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row23"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row24",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row24"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row25",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row25"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row26",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row26"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row27",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row27"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row28",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row28"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row29",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row29"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row30",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row30"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row31",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row31"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row32",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row32"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row33",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row33"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row34",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row34"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row35",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row35"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row36",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row36"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row37",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row37"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row38",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row38"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row39",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row39"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row40",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row40"); }

  	EFAvalue = GetGlobalSpec("EFA_post_1B_row41",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row41"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row42",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row42"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row43",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row43"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row44",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row44"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row45",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row45"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row46",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row46"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row47",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row47"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row48",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row48"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row49",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row49"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row50",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row50"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row51",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row51"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row52",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row52"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row53",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row53"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row54",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row54"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row55",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row55"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row56",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row56"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row57",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row57"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row58",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row58"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row59",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row59"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row60",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row60"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row61",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row61"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row62",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row62"); }

 	EFAvalue = GetGlobalSpec("EFA_post_1B_row63",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_post_1B_row63"); }
   
 	// DESIRE TO BLOW

	EFAvalue = GetGlobalSpec("EFA_desire_row0",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row0"); }

	EFAvalue = GetGlobalSpec("EFA_desire_row1",specs1);
	sprintf(mystring,"%x",EFAvalue);
 	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row1"); }

	EFAvalue = GetGlobalSpec("EFA_desire_row2",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row2"); }

        EFAvalue = GetGlobalSpec("EFA_desire_row3",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row3"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row4",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row4"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row5",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row5"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row6",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row6"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row7",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row7"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row8",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row8"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row9",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row9"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row10",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row10"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row11",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row11"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row12",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row12"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row13",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row13"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row14",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row14"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row15",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row15"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row16",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row16"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row17",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row17"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row18",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row18"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row19",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row19"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row20",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row20"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row21",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row21"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row22",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row22"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row23",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row23"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row24",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row24"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row25",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row25"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row26",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row26"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row27",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row27"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row28",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row28"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row29",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row29"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row30",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row30"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row31",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row31"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row32",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row32"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row33",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row33"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row34",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row34"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row35",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row35"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row36",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row36"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row37",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row37"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row38",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row38"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row39",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row39"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row40",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row40"); }

  	EFAvalue = GetGlobalSpec("EFA_desire_row41",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row41"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row42",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row42"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row43",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row43"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row44",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row44"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row45",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row45"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row46",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row46"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row47",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row47"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row48",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row48"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row49",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row49"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row50",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row50"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row51",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row51"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row52",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row52"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row53",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row53"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row54",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row54"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row55",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row55"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row56",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row56"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row57",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row57"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row58",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row58"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row59",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row59"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row60",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row60"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row61",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row61"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row62",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row62"); }

 	EFAvalue = GetGlobalSpec("EFA_desire_row63",specs1);
	sprintf(mystring,"%x",EFAvalue);
	if ( EFAvalue >= 0 ){ Update_TWPDLDataLogText(mystring, "EFA_desire_row63"); }

        return TRUE;
}

//------------------------------------------------------------------------------
boolean Send_TestWare::Execute( void )
{
   SendBitCounts();

   return(( boolean )TRUE ); 
} // Send_TestWare::Execute */

//------------------------------------------------------------------------------
void Send_TestWare::StartUp( void )
{
} // Send_TestWare::StartUp */

//------------------------------------------------------------------------------
boolean Send_TestWare::ParamCheck( void )
{
   return(( boolean )TRUE );  
} // Send_TestWare::ParamCheck */

//------------------------------------------------------------------------------
void Send_TestWare::Reset( void )
{
} // Send_TestWare::Reset */

//------------------------------------------------------------------------------
const char* Send_TestWare::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Send_TestWare::CompileDate */

