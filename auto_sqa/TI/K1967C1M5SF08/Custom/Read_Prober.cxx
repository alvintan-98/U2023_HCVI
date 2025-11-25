//******************************************************************************
//
//  Module : Read_Prober.cxx
//  Purpose: Source file for Read_Prober
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "Read_Prober.hxx"
#include "Read_Prober.mid"
#include <tm_globals.hxx>
#include <etic/EVe_TestPatterns.hxx>
#include <etic/EVe_PinTypeMix.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <MFMid.hxx>
#include "TIRedundancySupport.hxx"


#include <etic/EVe_ExecutePatterns.hxx>
#include <evxa/ProgramControl.hxx>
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


#define BUFSIZE  256
#define TOKENS                  " |'`\n\r\t,"
#define DEBUG 0



boolean UpdateGSpec(char * Spec, int value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];

   sprintf(ExprToSend, "%d->%s",value,Spec);
   if (DEBUG) fprintf(stderr, "  UpdateSpec: Attempting to set %s = %d\n",Spec,value);

   if (InstantExpr((const char *)Spec, EXPR_INTEGER, result,  ExprToRecieve, BUFSIZE)) {
       if (InstantExpr((const char *)ExprToSend,EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)) {
       
          printf("Set Spec:  %s\n\n",ExprToSend);
          return TRUE;
       }
   } else {
       if (DEBUG) printf("****WARNING:following spec is not declared: %s\n",Spec);
   }
  return FALSE;
}


void ReadProberSetting(){

char buffer[BUFSIZE];
char WaferID[BUFSIZE];
int32 bitpos =0;
int32 tmp;
int xcoord;
int ycoord;
int xcoord_mod;
int ycoord_mod;
static char *Fabcode, *LotNum, *Wafer;        // , *Chksum; 
// int fablot,wafer,x,y,FabProcess,fabcode;   /* variables x, y are defined but not used */
int fablot,wafer,FabProcess,fabcode;


/* added the EVt_Connected so that the program will not crash - JOHN 10/21/04 */ 


if (EVt_CONNECTED_TO_TESTER) {
  if (EV_CURTP->GetWaferId() != NULL )  {
               strcpy(WaferID, EV_CURTP->GetWaferId());
               printf("\n the value of Getwafer ID == : %s \n", WaferID);
  } else {
            strcpy(WaferID,"D-88888888-88-F8");
            printf("\n PROBER IS NOT CONNECTED or Communicating: SET DEFAULT VALUES\n");
 }
}
else {
   
	 strcpy(WaferID,"D-9999999-99-F9");
}

	 strstr(WaferID, "-");
         strcpy(buffer, WaferID);
	 Fabcode = strtok(buffer,"-"); //Get pointers 
	 LotNum = strtok(NULL,"-");
	 Wafer = strtok(NULL,"-");
	 // Chksum = strtok(NULL,"-");
         fabcode = atoi(Fabcode);
         fablot = atoi(LotNum);
	 wafer = atoi(Wafer);
//	 FabProcess =0;                      // atoi(Chksum);
//	 int32 repair=1;
//	 int32 Validbit=1;
   	 xcoord = EV_CURTP->GetWaferXCoord();
   	 ycoord = EV_CURTP->GetWaferYCoord();

// printf("\n Fabcode = %d\n LotNum = %d\n Wafer = %d\n Wafer Row= %d\n Wafer Col = %d\n",fabcode,fablot,wafer,xcoord,ycoord); 

   if ( xcoord == 10 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 1 ;}
   if ( xcoord == 10 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 1 ;}
   if ( xcoord == 10 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 1 ;}
   if ( xcoord == 10 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 1 ;}
   if ( xcoord == 10 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 1 ;}
   
   if ( xcoord == 9 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 2 ;}
   if ( xcoord == 9 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 2 ;}
   
   if ( xcoord == 8 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 3 ;}
   if ( xcoord == 8 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 3 ;}
   
   if ( xcoord == 7 && ycoord == 1 ) { xcoord_mod = 1; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 4 ;}
   if ( xcoord == 7 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 4 ;}
   
   if ( xcoord == 6 && ycoord == 9 ) { xcoord_mod = 9; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 5 ;}
   if ( xcoord == 6 && ycoord == 1 ) { xcoord_mod = 1; ycoord_mod = 5 ;}
   
   if ( xcoord == 5 && ycoord == 1 ) { xcoord_mod = 1; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 6 ;}
   if ( xcoord == 5 && ycoord == 9 ) { xcoord_mod = 9; ycoord_mod = 6 ;}
   
   if ( xcoord == 4 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 7 ;}
   if ( xcoord == 4 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 7 ;}
   
   if ( xcoord == 3 && ycoord == 2 ) { xcoord_mod = 2; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 8 ;}
   if ( xcoord == 3 && ycoord == 8 ) { xcoord_mod = 8; ycoord_mod = 8 ;}
   
   if ( xcoord == 2 && ycoord == 7 ) { xcoord_mod = 7; ycoord_mod = 9 ;}
   if ( xcoord == 2 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 9 ;}
   if ( xcoord == 2 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 9 ;}
   if ( xcoord == 2 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 9 ;}
   if ( xcoord == 2 && ycoord == 3 ) { xcoord_mod = 3; ycoord_mod = 9 ;}
   
   if ( xcoord == 1 && ycoord == 4 ) { xcoord_mod = 4; ycoord_mod = 10 ;}
   if ( xcoord == 1 && ycoord == 5 ) { xcoord_mod = 5; ycoord_mod = 10 ;}
   if ( xcoord == 1 && ycoord == 6 ) { xcoord_mod = 6; ycoord_mod = 10 ;}

// Just added these 4 lines and defined these 4 names in SPEC tool as SCALAR.
// Now we can keep track of lot,wafer,x,y in the microflow 
   UpdateGSpec("CurrentLot",fablot);
   UpdateGSpec("CurrentWafer",wafer); 
   UpdateGSpec("CurrentXcoord",xcoord_mod); 
   UpdateGSpec("CurrentYcoord",ycoord_mod); 
   printf("\n Fabcode = %d\n LotNum = %d\n Wafer = %d\n Wafer Row= %d\n Wafer Col = %d\n Wafer Row After= %d\n Wafer Col After= %d\n",fabcode,fablot,wafer,xcoord,ycoord,xcoord_mod,ycoord_mod );
   
}

//------------------------------------------------------------------------------
boolean Read_Prober::Execute( void )
{

   ReadProberSetting();
   return(( boolean )FALSE ); // default return.  Need to be replaced by programmer

} // Read_Prober::Execute */

//------------------------------------------------------------------------------
void Read_Prober::StartUp( void )
{
} // Read_Prober::StartUp */

//------------------------------------------------------------------------------
boolean Read_Prober::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Read_Prober::ParamCheck */

//------------------------------------------------------------------------------
void Read_Prober::Reset( void )
{
} // Read_Prober::Reset */

//------------------------------------------------------------------------------
const char* Read_Prober::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Read_Prober::CompileDate */

