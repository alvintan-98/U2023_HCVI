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
//  Module : SetFlags.cxx
//  Purpose: Source file for SetFlags
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <tr_typedefs.h>
#include <tm_globals.hxx>
#include <MFMid.hxx>
#include <primitives.h>
#include <expr.hxx>

#include "SetFlags.hxx"
#include "SetFlags.mid"

#define DEBUG 0
#define OUTFILE   "/tmp/BinSimOutput"
#define CHEETAH  1 

int32 CheetahFailingSRAMs = 0;

inline boolean GetTestFlag(char * Flag, char * value) {
   double result;
   char ExprToRecieve[BUFSIZE];

   //if (DEBUG) fprintf(stderr, "UpdateTestFlag: Attempting to read test flag %s\n",Flag);

   //Only return a true if flag was read successfully.
   if ( InstantExpr((const char *)Flag, EXPR_BOOLEAN, result,  ExprToRecieve, BUFSIZE) ) {
          strcpy(value, ExprToRecieve);
          return TRUE;
   }
   return FALSE;
}

inline boolean SetTestFlag(char * Flag, char * value) {
   double result;
   char ExprToSend[BUFSIZE];
   char ExprToRecieve[BUFSIZE];

   sprintf(ExprToSend, "%s->%s",value,Flag);

   if (DEBUG) fprintf(stderr, "UpdateTestFlag: Attempting to set test flag %s\n",ExprToSend);


   //Only return a true if flag was written successfully.
   if (InstantExpr((const char *)ExprToSend,EXPR_BOOLEAN,result,ExprToRecieve,BUFSIZE)) {
      strcpy(value, ExprToRecieve);
      return TRUE;
   }

   if (CHEETAH) {
     if (strstr(ExprToRecieve,"TRUE")) {
        CheetahFailingSRAMs++;
        sprintf(ExprToSend, "%d->%s",CheetahFailingSRAMs,"CheetahFailTests");
        if (!(InstantExpr((const char *)ExprToSend,EXPR_BOOLEAN,result,ExprToRecieve,BUFSIZE)))
                 printf("****WARNING: \"CheetahFailTests\" flag could not be updated\n");
        sprintf(ExprToSend, "TRUE->%s","MostDead");
        if (!(InstantExpr((const char *)ExprToSend,EXPR_BOOLEAN,result,ExprToRecieve,BUFSIZE)))
                 printf("****WARNING: \"MostDead\" flag could not be updated\n");
     }
   }

   return FALSE;
}


//------------------------------------------------------------------------------
int SetFlags::ReadSetFlagsFile( int32 lineval )
{
	char FullPath[BUFSIZE];
	char buff[BUFSIZE];

         if ((SetFlagsFile[0] != '\0') && (SetFlagsFile[0] != '/') && (SetFlagsFile[0] != '~')){
           strcpy (buff, EV_CURTP -> GetDir ());
           char *ptr = strrchr (buff, '/');
           if (ptr != NULL) *(ptr + 1) = '\0';
           else buff[0] = '\0';
           strcat (buff, SetFlagsFile);
           strcpy (FullPath, buff);
         } else strcpy (FullPath, SetFlagsFile);

         struct stat rec;
         if (stat (FullPath, &rec) != 0 ) {
           EV_ASSERT1 (0,"BinTable::ERROR - Couldn't find SetFlagsFile: %s \n", FullPath);
         } else {

	 if (NumLines == 0) {
	   FILE *binfile = fopen(FullPath,"r");
           fgets(buff,BUFSIZE-1,binfile);
	   if (strstr(buff, "SET")) NumLines++;
           while (!feof(binfile)) {
             fgets(buff,BUFSIZE-1,binfile);
	     if (strstr(buff, "SET")) NumLines++;
	   }
	   //NumLines--;
	   fclose(binfile);
	 } //count number of lines


           char *key, *data, *NextFlag, *chrptr;
           char result[BUFSIZE];

	   if (lineval == 0) {
	     FILE *binfile = fopen(FullPath,"r");
             fgets(buff,BUFSIZE-1,binfile);
	     fclose(binfile);

	     FILE *outfile = fopen(OUTFILE,"w");
	     if (outfile != NULL) {
	       fprintf(outfile,"%s\n",buff);
	       fclose(outfile);
	     } else {
	       EV_ASSERT1(0,"BinTable::ReadSetFlagsFile - ERROR couldn't open file %s for writing",OUTFILE);
	     }



             key = strtok(buff,"=");
             data = strtok(NULL,"=");
             if (strstr(key,"FLAG")) {
               NumFlags = 0;
               if ((NextFlag = strtok(data," \t")) != NULL) {
                  while ((NextFlag != NULL) && (NumFlags < EV_BinTableWidth ) && (NextFlag[0] != '\012'))
		  {
		     if (GetTestFlag(NextFlag,result)) {
                        strcpy(FlagArray[NumFlags++],NextFlag);
                     } else {
                          char tmpstr[BUFSIZE];
                          sprintf(tmpstr, "does not exist as a global boolean spec. \nPlease add it and make sure it's set properly.");
                          EV_ASSERT4(0,"BinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - The flag \"%s\" %s",
                              SetFlagsFile, lineval, NextFlag, tmpstr);
                     }
                     NextFlag = strtok(NULL," \t");
                  } //while
	       } //if 
	     } else {
		ASSERT_SETFLAGS(0,SetFlagsFile,0,"FLAG key not found on first line"); 
	     }
	     return (lineval+1);
	  } else if ((lineval <= NumLines) && (lineval > 0)) {
	     char buff2[BUFSIZE] = "";
	     FILE *binfile = fopen(FullPath,"r");
             for (int ii=1;(ii <= lineval)&&(!feof(binfile)); ) {
		strcpy(buff, buff2);
		fgets(buff2,BUFSIZE-1,binfile);
	        if (strstr(buff2, "SET")) ii++;
	     }
	     fclose(binfile);

	     FILE *outfile = fopen(OUTFILE,"a");
	     if (outfile != NULL) {
	       fprintf(outfile,"%s",buff);
	       fprintf(outfile,"%s",buff2);
	       fclose(outfile);
	     } else {
	       EV_ASSERT1(0,"BinTable::ReadSetFlagsFile - ERROR couldn't open file %s for append",OUTFILE);
	     }

	     fprintf(stderr, "%s\n%s\n", buff, buff2);

             key = strtok(buff2,"=");
             data = strtok(NULL,"=");
	     if (strstr(key,"SET") && NumFlags != 0) {
                   int32 count = 0;
                   if ((NextFlag = strtok(data," \t")) != NULL) {
                     while ((NextFlag != NULL) && (count < NumFlags ) && (NextFlag[0] != '\012')) {
                       //check if flags are valid and load into struct
                       if (NextFlag[0] == 'T' || NextFlag[0] == '0') {
			 sprintf(result,"TRUE");
			 SetTestFlag(FlagArray[count],result);
			 if (strcmp(result,"TRUE")) {
                               EV_ASSERT2(0,"Could not set Flag %s in line %d", FlagArray[count], lineval);
			 }
                       } else if (NextFlag[0] == 'F' || NextFlag[0] == '1') {
			 sprintf(result,"FALSE");
			 SetTestFlag(FlagArray[count],result);
			 if (strcmp(result,"FALSE")) {
                               EV_ASSERT2(0,"Could not set Flag %s in line %d", FlagArray[count], lineval);
			 }
                       } else {
                          EV_ASSERT3(0, "BinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - Understanding term %d",
                                SetFlagsFile, lineval, count+1);
                       }
                       NextFlag = strtok(NULL," \t");
                       count++;
                     } //while
		   }
	     } else {
		ASSERT_SETFLAGS(0,SetFlagsFile,0,"SET key not found"); 
             }
		   
	     return (lineval+1);
	  }
	  else {
	    return -1;
	  }
      }
 return -1;
}

int SetFlags::Execute( void )
{  int32 reslt;      

if (CHEETAH) {
   CheetahFailingSRAMs = 0; 
}

  if (LineVal == 0) {
        reslt = ReadSetFlagsFile(LineVal);
        return(( int )reslt ); 
  } else if (LineVal <= NumLines) {
    fflush(stdout);
    fflush(stderr);
    sleep(0.5);

    if (DEBUG) {
        fprintf(stderr, "\n---------------------------------------------------------------------\n");
        fprintf(stderr, "--------- Setting the following Flags as Indicated -------------------\n");
        fprintf(stderr, "--------- in Line %d of File %s \n",LineVal,SetFlagsFile);
        fprintf(stderr, "----------------------------------------------------------------------\n");
    }
    reslt = ReadSetFlagsFile(LineVal);
    return(( int )reslt ); 

    fflush(stdout);
    fflush(stderr);
    sleep(0.5);

  } else return(-1);
} // SetFlags::Execute */

//------------------------------------------------------------------------------
void SetFlags::StartUp( void )
{
   NumLines=0;
   NumFlags=0;
} // SetFlags::StartUp */

//------------------------------------------------------------------------------
boolean SetFlags::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // SetFlags::ParamCheck */

//------------------------------------------------------------------------------
void SetFlags::Reset( void )
{
} // SetFlags::Reset */

//------------------------------------------------------------------------------
const char* SetFlags::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // SetFlags::CompileDate */

