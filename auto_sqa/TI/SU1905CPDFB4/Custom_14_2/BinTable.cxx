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
// * HaiT        6/03/2002       Modified the flags to 256 maximum. 
// * HaiT        7-10-2003       Comas out Hai printf statements for TTR
// *
//******************************************************************************
//
//  Module : BinTable.cxx
//  Purpose: Source file for BinTable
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
#include <Bin.hxx>


#include "BinTable.hxx"
#include "BinTable.mid"

#define DEBUG   0
#define DEBUG2  0
#define STOPONMATCH  1
#define MAXHARDBIN   256
#define MAXSOFTBIN   256
#define SWAPHARDSOFTBINS   0
#define OUTFILE   "/tmp/BinSimOutput"
#define SUPERBUFSIZE   8192            //  4096


inline boolean GetTestFlag(char * Flag, char * value) {
   double result;
   char ExprToRecieve[BUFSIZE];

   if (DEBUG2) fprintf(stderr, "UpdateTestFlag: Attempting to read test flag %s\n",Flag);

   //Only return a true if flag was read successfully. 
   if ( InstantExpr((const char *)Flag, EXPR_BOOLEAN, result,  ExprToRecieve, BUFSIZE) ) {
	  strcpy(value, ExprToRecieve);
          return TRUE;
   }
   return FALSE;
}


//------------------------------------------------------------------------------
//------------------- Member Funcs for EV_BinTableInfoArray --------------------
//------------------------------------------------------------------------------

EVO_Bin * BinTable::FindBinPtr( int32 hardbin, int32 softbin) 
{

 	if (SWAPHARDSOFTBINS) {
	  int32 temp = hardbin;
	  hardbin = softbin;
	  softbin = temp;
	}	

   	EVO_BinMap *BinMapPtr = (EVO_BinMap *) EV_CURTP->GetActiveBinMap();
	int zz =0; 
	EVO_Bin * TmpBinPtr;

   	while (BinMapPtr->GetBin(zz) != NULL ) {
	  TmpBinPtr = BinMapPtr->GetBin(zz);
	  if ((hardbin==TmpBinPtr->GetHWBin()) && (softbin==TmpBinPtr->GetSoftBinNumber())) 
		return TmpBinPtr;
	  zz++;
	} 
  return NULL;
}

EVO_Bin * BinTable::CreateNewBin( int32 hardbin, int32 softbin, int32 entryno ) 
{

 /********************************************************************************************/
 /**  THIS DOESN't work yet, but It'd sure be nice to get working someday... SivaP  02/28/01**/ 
 /**    -  Couldn'd make the AddHWBin Add the enty to BinMap.  All Else seems working.      **/ 
 /********************************************************************************************/
     
     //declare a local EVO_Bin pointer and configure to some defaults
     EVO_Bin BuildBin;
     BuildBin.PutHWBin(hardbin);
     BuildBin.PutSoftBinNumber(softbin);
     BuildBin.SetBinType(EVB_FAIL);
     BuildBin.PutXColorMapIndex(9);
     BuildBin.ResetCounts();
     

     EVO_BinMap *BinMapPtr = (EVO_BinMap *) EV_CURTP->GetActiveBinMap();
     if (entryno >=0 ) {
	if (BinMapPtr->GetBin(entryno) == NULL) {
		BinMapPtr->AddHWBin((const EVO_Bin &)BuildBin, entryno); 
		return BinMapPtr->GetBin(entryno); 
	} 
     } else {
   	EVO_BinMap *BinMapPtr = (EVO_BinMap *) EV_CURTP->GetActiveBinMap();
	int zz =0; 
	EVO_Bin * TmpBinPtr;

   	while (BinMapPtr->GetBin(zz) != NULL ) {
	  TmpBinPtr = BinMapPtr->GetBin(zz);
	  if ((hardbin==TmpBinPtr->GetHWBin()) && (softbin==TmpBinPtr->GetSoftBinNumber())) 
		return TmpBinPtr;
	  zz++;
	} 
	BinMapPtr->AddHWBin((const EVO_Bin &)BuildBin, zz);
     }
}

boolean BinTable::LoadBinTableFile( void ) 
{
    char buff[SUPERBUFSIZE];
    int ii,jj;




    if (DEBUG2) printf("BinTable::LoadBinTableFile()!!!\n");


       // If not already done, resolve BinTableFile to an absolute path, and store
       if (strlen(FullPath) < 3) { 
         if ((BinTableFile[0] != '\0') && (BinTableFile[0] != '/') && (BinTableFile[0] != '~')){
	   strcpy (buff, EV_CURTP -> GetDir ());
           char *ptr = strrchr (buff, '/');
           if (ptr != NULL) *(ptr + 1) = '\0';
           else buff[0] = '\0';
	   strcat (buff, BinTableFile);
           strcpy (FullPath, buff);
         } else strcpy (FullPath, BinTableFile);
       }

       //get BinTableFile critical info into a structure called rec. if file exists, 
       //check if it has changed since we successfully loaded last (TimeStamp = 0 on program load)
       struct stat rec;
       if (stat (FullPath, &rec) != 0 ) {
	EV_ASSERT1 (0,"BinTable::ERROR - Couldn't find BinTableFile: %s \n", FullPath); 
	LoadErrors++;
       } else {
         if (TimeStamp < rec.st_mtim.tv_sec) {
	
	  //Binning Table File needs to be re-read.

      	  FILE *binfile = fopen(FullPath,"r");
          char *key, *data, *NextFlag,*chrptr;
	  char result[BUFSIZE];
	  LineNo = 0;
	  NumBinEntries = 0;
	  LoadErrors = 0;
	  NumFlags = 0;

          fgets(buff,SUPERBUFSIZE-1,binfile);LineNo++;
          while (!feof(binfile)) {
            if ((buff[0] == '#') || (buff[0]=='/') || (strlen(buff)<2) || (!strstr(buff, "= "))) {   //Line is a comment Do Nothing
    		if (DEBUG) fprintf(stderr, "COMMENT    %s", buff);
            } else if (strstr(buff,"= ") && !strstr(buff,"/") && !strstr(buff,"#")) {  //Valid Line format 

    		if (DEBUG) fprintf(stderr, "VALID_LINE %s", buff);
                key = strtok(buff,"=");
                data = strtok(NULL,"=");
		for (chrptr = key; *chrptr != '\0'; chrptr++)
		      *chrptr = toupper(*chrptr);

                if (strstr(key,"FLAG")) {
                 if (NumFlags == 0) {
		   if ((NextFlag = strtok(data," \t")) != NULL) {
		     while ((NextFlag != NULL) && (NumFlags < EV_BinTableWidth ) && (NextFlag[0] != '\012')) 
		     {
		       //check if flags are valid and load into struct
		       if (GetTestFlag(NextFlag,result)) {
			  //Most important line here...
			  strcpy(FlagArray[NumFlags++],NextFlag);
		       } else {
			  char tmpstr[BUFSIZE];
			  sprintf(tmpstr, "does not exist as a global boolean spec. \nPlease add it and make sure it's set properly.");
        		  EV_WARNING4(0,"BinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - The flag \"%s\" %s", 
		    	        BinTableFile, LineNo, NextFlag, tmpstr);
			  LoadErrors++;
		       }
		       NextFlag = strtok(NULL," \t");
		     } //while
		     if (NumFlags > EV_BinTableWidth) {
		       ASSERT_BINTABLE(0,BinTableFile,LineNo,"Currently BinTable only supports 256 flags");
		       LoadErrors++;
		     }
		   } else {
                     ASSERT_BINTABLE(0,BinTableFile,LineNo,"No flags specified");
		     LoadErrors++;
	           }
	         } else {      
		  ASSERT_BINTABLE(0,BinTableFile,LineNo,"FLAG key allowed only once per BinTable File");
	 	  LoadErrors++;
		 }
	        } else if (strstr(key,"AND")) {
		 if (NumFlags != 0) {
	  	   int32 count = 0;
		   unsigned32 builddata[EV_BinTableSize]  = {0,0,0,0,0,0,0,0};
		   unsigned32 relevance[EV_BinTableSize]  = {0,0,0,0,0,0,0,0};
		   if ((NextFlag = strtok(data," \t")) != NULL) {
		     while ((NextFlag != NULL) && (count < NumFlags ) && (NextFlag[0] != '\012')) {
		       //check if flags are valid and load into struct
		       if (NextFlag[0] == 'T' || NextFlag[0] == 't') {
			 builddata[count/32] |= ((0x80000000) >> (count % 32)); 
			 relevance[count/32] |= ((0x80000000) >> (count % 32));
		       } else if (NextFlag[0] == 'F' || NextFlag[0] == 'f') {
			 //builddata[count/32] |= ((0x00000000) >> (count % 32)); //Here for readability
			 relevance[count/32] |= ((0x80000000) >> (count % 32));
		       } else if (NextFlag[0] == 'X'|| NextFlag[0] == 'x') {
			 //relevance[count/32] |= ((0x00000000) >> (count % 32)); //Here for readability
		       } else {
        		  EV_WARNING3(0, "BinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - Understanding term %d",
				BinTableFile, LineNo, count+1);
			  LoadErrors++;
		       }
		       NextFlag = strtok(NULL," \t");
		       count++;
		     } //while
                     if (NextFlag != NULL) {
		       int32 hardbin=atoi(NextFlag);
		       int32 softbin=0;
		       NextFlag = strtok(NULL," \t");	
		       if (NextFlag != NULL) softbin=atoi(NextFlag);
		       else {
			ASSERT_BINTABLE(0,BinTableFile,LineNo,"Missing softbin.  Need to end line with Hardbin and Softbin");
			LoadErrors++;
		       }

		       if (( hardbin>0 && hardbin<MAXHARDBIN ) && ( softbin>0 && softbin<MAXSOFTBIN )) {

		         EV_BinTableInfo &currentry = BinTableData[NumBinEntries++];
		 	 EVO_Bin * TmpBinPtr;

		         if ( FindBinPtr(hardbin, softbin) != NULL) {
		 	   TmpBinPtr = FindBinPtr(hardbin, softbin);
			   currentry.SetBinPtr(TmpBinPtr);
		         } else {
		  	   ASSERT_BINTABLE(0,BinTableFile,LineNo,"Couldn't Find this HardBin-Softbin Combo in BinMap\n"); 
		             LoadErrors++;
		         }

			 currentry.SetBin(hardbin,softbin);
		         if (!currentry.Load(builddata, relevance, EV_BinTableSize)) {
		           ASSERT_BINTABLE(0,BinTableFile,LineNo,"Had a problem loading data into BinTableInfo object");
			   LoadErrors++;
		         }
		       } else {
                         ASSERT_BINTABLE(0,BinTableFile,LineNo,"Expected a hardbin and sofbin (bins 1-255). Perhaps too many terms?");
			 LoadErrors++;
	               } //Didn't get bin info. Probably too many data terms
                     } else {
                       ASSERT_BINTABLE(0,BinTableFile,LineNo,"Not enough terms");
		       LoadErrors++;
		     } // Not enough data terms
		   } else {
                     ASSERT_BINTABLE(0,BinTableFile,LineNo,"No terms found");
		     LoadErrors++;
	           } //NO data terms
		 } else {
                   ASSERT_BINTABLE(0,BinTableFile,LineNo,"Received an AND key before a FLAG key");
		   LoadErrors++;
	         } //Gave me terms befor defining the flags
	        } else if (strstr(key,"OR")) {
		 if (NumFlags != 0) {
	  	   int32 count = 0;
		   unsigned32 builddata[EV_BinTableSize]  = {0,0,0,0,0,0,0};
		   unsigned32 relevance[EV_BinTableSize]  = {0,0,0,0,0,0,0};
		   int32 NumRelelevantBits = NumFlags;
	
		   if ((NextFlag = strtok(data," \t")) != NULL) {
		     while ((NextFlag != NULL) && (count < NumFlags ) && (NextFlag[0] != '\012')) {
		       //check if flags are valid and load into struct
		       if (NextFlag[0] == 'T' || NextFlag[0] == 't') {
			 builddata[count/32] |= ((0x80000000) >> (count % 32)); 
			 relevance[count/32] |= ((0x80000000) >> (count % 32));
		       } else if (NextFlag[0] == 'F' || NextFlag[0] == 'f') {
			 //builddata[count/32] |= ((0x00000000) >> (count % 32)); //Here for readability
			 relevance[count/32] |= ((0x80000000) >> (count % 32));
		       } else if (NextFlag[0] == 'X'|| NextFlag[0] == 'x') {
			 //relevance[count/32] |= ((0x00000000) >> (count % 32)); //Here for readability
			 NumRelelevantBits--;
		       } else {
        		  EV_WARNING3(0, "BinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - Understanding term %d",
				BinTableFile, LineNo, count+1);
			  LoadErrors++;
		       }
		       NextFlag = strtok(NULL," \t");
		       count++;
		     } //while
                     if (NextFlag != NULL) {
		       int32 hardbin=atoi(NextFlag);
		       int32 softbin=0;
		       NextFlag = strtok(NULL," \t");	
		       if (NextFlag != NULL) softbin=atoi(NextFlag);
		       else {
			ASSERT_BINTABLE(0,BinTableFile,LineNo,"Missing softbin.  Need to end line with Hardbin and Softbin");
			LoadErrors++;
		       }
		       //Loading the data here is a bit more complicated for the 'OR'
		       //Here we need to create one BinEntry per each relevant bit set.  
		       if (( hardbin>0 && hardbin<MAXHARDBIN ) && ( softbin>0 && softbin<MAXSOFTBIN )) {
			 
			 boolean BinPrgrammed = FALSE;		
		 	 EVO_Bin * TmpBinPtr;

		         if ( FindBinPtr(hardbin, softbin) != NULL) {
		 	   TmpBinPtr = FindBinPtr(hardbin, softbin);
			   BinPrgrammed = TRUE;
		         } else {
		  	   ASSERT_BINTABLE(0,BinTableFile,LineNo,"Couldn't Find this HardBin-Softbin Combo in BinMap\n"); 
		           LoadErrors++;
		         }
			   
        		 for ( ii=0; ii< EV_BinTableSize ;ii++) {
          		  for ( jj=0; jj< 32 ;jj++) {
			   if (relevance[ii] & (0x80000000 >> jj)) {

		             EV_BinTableInfo &currentry = BinTableData[NumBinEntries++];

		   	     unsigned32 tmp_relevance[EV_BinTableSize]  = {0,0,0,0,0,0,0,0}; //How's THAT for taking advantage of C++?
		   	     tmp_relevance[ii] = (0x80000000 >> jj);		
			     
			     currentry.SetBin(hardbin,softbin);
			     if (BinPrgrammed) currentry.SetBinPtr(TmpBinPtr);

		             if (!currentry.Load(builddata, tmp_relevance, EV_BinTableSize)) {
		               ASSERT_BINTABLE(0,BinTableFile,LineNo,"Had a problem loading data into BinTableInfo object");
			       LoadErrors++;
		             } //if error loading data
			   } //if relevance bit set
		          } //for jj
			 } //for ii
		       } else {
                         ASSERT_BINTABLE(0,BinTableFile,LineNo,"Expected a hardbin and sofbin (bins 1-255). Perhaps too many terms?");
			 LoadErrors++;
	               } //Didn't get bin info. Probably too many data terms
                     } else {
                       ASSERT_BINTABLE(0,BinTableFile,LineNo,"Not enough terms");
		       LoadErrors++;
		     } // Not enough data terms
		   } else {
                     ASSERT_BINTABLE(0,BinTableFile,LineNo,"No terms found");
		     LoadErrors++;
	           } //NO data terms
		 } else {
                   ASSERT_BINTABLE(0,BinTableFile,LineNo,"Received an AND key before a FLAG key");
		   LoadErrors++;
	         } //Gave me terms befor defining the flags
	        } else { //Can't find valid key
	         ASSERT_BINTABLE(0,BinTableFile,LineNo,"Don't recognize Key. Valid keys: \"FLAGS = \", \"AND = \", \"OR = \"");
		 LoadErrors++;
		}
            } else {  //Invalid Line Format
    	      if (DEBUG) fprintf(stderr, "BinTable::ERROR %s\n", buff);
	         ASSERT_BINTABLE(0,BinTableFile,LineNo,"Line not recognized. make sue you have a # or valid key, an \" = \", terms and hardbin, softbinbin");
		 LoadErrors++;
            }
	    
	//  Hai added 05-22-02
        //  fgets(buff,512,binfile);LineNo++;
            fgets(buff,SUPERBUFSIZE-1,binfile);LineNo++;	    
	    
          } //While

          fclose(binfile);
	} // if BinTable needs to be re-read

        //IMPORTANT: If we don't Update currently stored stamp on a successful 
        //BinTableFile load.  Else we re-load Everytime we execute test prog.
	//All the ASSERTs Above kick out of the program. Must be successful
	//If we made it this far...
        if (!LoadErrors) {
	  TimeStamp = rec.st_mtim.tv_sec;
	  return (TRUE);
	}

     } //BinTableFile exists

  return(FALSE); // Should have bugged out two lines above above...
		 // Earlier, if he hit an ASSERT

} // BinTable::LoadBinTableFile */

//------------------------------------------------------------------------------
void BinTable::GetFlagState( int32 *builddata, int32 size )
{   char result[BUFSIZE];
    int ii;


    for ( ii = 0 ; ii < size; ii++) 
	builddata[ii] = 0;
     
    for (ii=0; ii < NumFlags ; ii++) {
	memset(result,'\0',sizeof(result));
	if (GetTestFlag (FlagArray[ii],result)) 
	   if (strstr(result,"TRUE")) builddata[ii/32] |= ((0x80000000) >> (ii % 32)); 
	   
// Hai comas out 07-10-2003 for TTR 
        printf("Hai********: Flag   = %s  ",FlagArray[ii]);	   
        printf("             result = %s\n\n",result);	   
	   
	   
    }
}
//------------------------------------------------------------------------------

int BinTable::Execute( void )
{ 
  int32 CurrHardbin = 0; 
  int32 CurrSoftbin = 0;
  char   CurrFailBitStr[BUFSIZE];
  int32  CurrFailBitInt[EV_BinTableSize];
  int32  CurrMaskBitInt[EV_BinTableSize];

  int32 DeviceHardbin = 0; 
  int32 DeviceSoftbin = 0;

  int ii;

  if (DEBUG2) printf("BinTable::Execute()!!!\n");

  if (LoadBinTableFile()) EV_ASSERT2((!LoadErrors),"BinTable::ERROR - Couldn't read Bintable File: %s properly.  \nPlease fix %d errors, hit reset on optool, and try again.", FullPath, LoadErrors); 

  int32 DeviceFailBitInt[EV_BinTableSize];
  EVO_Flow *FlowPtr = (EVO_Flow *) EV_CURTP->GetActiveNewFlow();   // get pointer to active Flow
  ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
  ev_SiteIterator nSites (&SelectedSites);

  for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {

    if (DEBUG) {
	printf("\n---------------------------------------------------------------------\n");
	printf("--------- Debug Dump of Binning table as loaded ---------------------\n");
	printf("---------------------------------------------------------------------\n");
    }

    GetFlagState(DeviceFailBitInt, EV_BinTableSize);

    for ( ii=0; ii < NumBinEntries ; ii++) {
        EV_BinTableInfo &currentry = BinTableData[ii];
	currentry.GetBin(CurrHardbin,CurrSoftbin);

	if (DEBUG) {
          currentry.Read(CurrFailBitStr, BUFSIZE);
          currentry.Read(CurrFailBitInt, CurrMaskBitInt, EV_BinTableSize);
	
	  printf("Entry# %d : %s : Bin %d %d : %8x %8x %8x %8x \n",
		ii, CurrFailBitStr,  CurrHardbin, CurrSoftbin, CurrFailBitInt[0],
		CurrFailBitInt[1], CurrFailBitInt[2], CurrFailBitInt[3]);
	}

	if (currentry.Match(DeviceFailBitInt, EV_BinTableSize)) {
	   printf ("ACHIEVED A MATCH  Entry = %d, Hardbin = %d, Softbin = %d\n",
		ii, CurrHardbin, CurrSoftbin );

	   DeviceHardbin = CurrHardbin;
	   DeviceSoftbin = CurrSoftbin;
	   EVO_Bin * TmpBinPtr = currentry.GetBinPtr();
	   FlowPtr->PutBin(TmpBinPtr, site);
	   if (STOPONMATCH) break;
	}
    } //for NumBinEntries

    if (DEBUG) {
       FILE *outfile = fopen(OUTFILE,"a");
       if (outfile != NULL) {
         fprintf(outfile,"BINNED: Hardbin = %d SoftBin = %d\n",DeviceHardbin, DeviceSoftbin);
         fclose(outfile);
       } else {
         EV_ASSERT1(0,"BinTable::ReadSetFlagsFile - ERROR couldn't open file %s for writing",OUTFILE);
       }
    } //Write to BinSim out File

  } //For Each Site
  return DeviceHardbin;
} // BinTable::Execute */

//------------------------------------------------------------------------------
void BinTable::StartUp( void )
{
if (DEBUG2) printf("BinTable::Statrup()!!!\n");
} // BinTable::StartUp */

//------------------------------------------------------------------------------
boolean BinTable::ParamCheck( void )
{
  if (DEBUG2) printf("BinTable::ParamCheck()!!!\n");
  if ((BinTableFile != NULL) && (strlen (BinTableFile) > 0)) 
	return (( boolean )TRUE);
  EV_ASSERT0 (0,"BinTable::ERROR - Please enter a valid Argument to BinTable u-Flow event");
  return(( boolean )FALSE );  
} // BinTable::ParamCheck */

//------------------------------------------------------------------------------
void BinTable::Reset( void )
{
} // BinTable::Reset */

//------------------------------------------------------------------------------
const char* BinTable::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // BinTable::CompileDate */

//------------------------------------------------------------------------------
//------------------- Member Funcs for EV_BinTableInfo -------------------------
//------------------------------------------------------------------------------

//Constructor
EV_BinTableInfo::
EV_BinTableInfo(void) : HardBin(0), SoftBin(0)
{

  int ii;

   for ( ii=0; ii< EV_BinTableSize ;ii++) 
	Word[ii] = 0;
}

//Destructor
EV_BinTableInfo::
~EV_BinTableInfo(void) 
{
}

boolean EV_BinTableInfo::
SetBin(int32 hardbin, int32 softbin) {
   if (( hardbin>0 && hardbin<MAXHARDBIN ) && ( softbin>0 && softbin<MAXSOFTBIN )) {
	HardBin = hardbin;
	SoftBin = softbin;
   	return TRUE;
   }
   return FALSE;
}

// Call with no args if all you want is HardBin
int32 EV_BinTableInfo::
GetBin() {
   return HardBin;
}

// Pass in references if you want both
void EV_BinTableInfo::
GetBin(int32 &hardbin, int32 &softbin) {
   hardbin = HardBin;
   softbin = SoftBin;
}

boolean EV_BinTableInfo::
Load(unsigned32 *intarray, unsigned32 *maskarray, int32 size) {

   int ii;

   if (size > EV_BinTableSize  || size < 1) return FALSE;

   for ( ii=0; ii< EV_BinTableSize ;ii++) 
	Word[ii] = Mask[ii] = 0;

   for (ii=0; ii<size ;ii++) {
	Word[ii] = intarray[ii];
	Mask[ii] = maskarray[ii];
   }
   return TRUE;
}

void EV_BinTableInfo::
Read(char * outstr, int32 strsize) {

   int ii,jj;

   if (strsize < ((EV_BinTableWidth) + 2)) strcpy(outstr,"");
   else {
        char *ptr = outstr;
        for ( ii=0; ii< EV_BinTableSize ;ii++) {
          for ( jj=0; jj< 32 ;jj++) {
	   if (!(Mask[ii] & (0x80000000 >> jj)))
		*ptr='X';
	   else if (Word[ii] & (0x80000000 >> jj))
		*ptr='T';
	   else *ptr='F';
	   ptr++;
	  }
	 *ptr = ' ';
	 ptr++;
        }
	*ptr = '\0';
   }
}
	  
boolean EV_BinTableInfo::
Read(int * intarray, int * maskarray, int32 size) {

   int ii;

   if (size > EV_BinTableSize  || size < 1) return FALSE;
   else for ( ii=0; ii<size ;ii++) {
	intarray[ii] = Word[ii];
	maskarray[ii] = Mask[ii];
   }
   return TRUE;
}

//This whole object is set up so this loop can be tight!
//This loop executes for each entry in Bintable.  Bug out
//As soon as you can!

boolean EV_BinTableInfo::
Match(int * intarray, int32 size) {  

   int ii;

   if (size > EV_BinTableSize  || size < 1) return FALSE;
   for (int ii=0; ii< size ;ii++) 
      if ((intarray[ii] & Mask[ii]) != (Word[ii] & Mask[ii])) return FALSE;
 return TRUE;
}	

EVO_Bin * EV_BinTableInfo::
GetBinPtr() {  
   if (BinPtr != NULL) 
	return (BinPtr);
   return (NULL);
}	

boolean EV_BinTableInfo::
SetBinPtr(EVO_Bin * binptr) {  
   if (binptr != NULL) {
	BinPtr = binptr;
	return (TRUE);
   }
   return (FALSE);
}	

//------------------------------------------------------------------------------
//------------------- Member Funcs for EV_BinTableInfoArray --------------------
//------------------------------------------------------------------------------

//Constructor
EV_BinTableInfoArray::
EV_BinTableInfoArray () : Arr (NULL, 8)
{
}

//Copy Constructor
EV_BinTableInfoArray::
EV_BinTableInfoArray (const EV_BinTableInfoArray &other) : Arr (NULL, 8)
{
    int num = other.Arr.LargestDefined () + 1;
    EV_BinTableInfo **obti = (EV_BinTableInfo **) other.Arr.GetArray ();
    EV_BinTableInfo **bti = (EV_BinTableInfo **) Arr.GetArray ();
    Arr.PreSize (num);

   int ii;

    for ( ii = 0; ii < num; ii++) {
        if (obti[ii] != NULL)
            bti[ii] = new EV_BinTableInfo (*(obti[ii]));
    }
}

//Destructor
EV_BinTableInfoArray::
~EV_BinTableInfoArray ()
{
    int num = Arr.LargestDefined () + 1;
    EV_BinTableInfo **bti = (EV_BinTableInfo **) Arr.GetArray ();

int ii;

    for ( ii = 0; ii < num; ii++) {
        if (bti[ii] != NULL) {
            delete (bti[ii]);
            bti[ii] = NULL;
        }
    }
}

//Overloaded OPerator '=' Zaps *this EV_BinTableInfoArray, then
// re-allocates and copies the elements of *other into *this.

EV_BinTableInfoArray &EV_BinTableInfoArray::
operator = (const EV_BinTableInfoArray &other)
{
    Arr.Zap ();
    int num = other.Arr.LargestDefined () + 1;
    EV_BinTableInfo **obti = (EV_BinTableInfo **) other.Arr.GetArray ();
    EV_BinTableInfo **bti = (EV_BinTableInfo **) Arr.GetArray ();
    Arr.PreSize (num);

int ii;

    for ( ii = 0; ii < num; ii++) {
        if (obti[ii] != NULL)
            bti[ii] = new EV_BinTableInfo (*(obti[ii]));
    }
    return *this;
}

//Overloaded OPerator '[]' references a particular EV_BinTableInfoArray element
//If element doesn't exist, Allocate memory for one.

EV_BinTableInfo &EV_BinTableInfoArray::
operator [] (int index)
{
    Arr.PreSize (index);
    EV_BinTableInfo **bti = (EV_BinTableInfo **) Arr.GetArray ();
    if (bti[index] == NULL)
        bti[index] = new EV_BinTableInfo ();
    return *(bti[index]);
}
