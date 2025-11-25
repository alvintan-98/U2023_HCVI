/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIBinTable.cpp                   ***/
/***                    Description:TIBinTable source file           ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include "TIBinTable.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h> 

//cac #define DEBUG   0
#define DEBUG2  0
#define STOPONMATCH  1
#define MAXHARDBIN   1024
#define MAXSOFTBIN   1024
#define SWAPHARDSOFTBINS   0
#define OUTFILE   "/tmp/BinSimOutput"
#define SUPERBUFSIZE   8192            //  4096



BasicVar GetTestFlag(const char * Flag) 
{   
  Object obj = Object :: Find(Flag);
  if (obj.Valid()) {  //found parameter
      if (obj.GetType() == OBJ_PARAM) {					      
  	  Parameter myparam = obj; 
          Expression myexpr = myparam.GetExpression(PARAM_SELECTED);
          BasicVar myvar = myexpr.GetValue();
          return myvar;		 
      }
      else {
        return UTL_VOID;
      }
  }   
  else {
     return UTL_VOID;
  }
}

Bin TIBinTable_Class::FindBinPtr( int hardbin, int softbin) 
{
  if (SWAPHARDSOFTBINS) {
    int temp = hardbin;
    hardbin = softbin;
    softbin = temp;
  }	  

  BinMap BinMapPtr = TestProg.GetActiveBinMap();
  int zz =0; 
  Bin TmpBinPtr;

  while (BinMapPtr.GetBin(zz).Valid() ) {
    TmpBinPtr = BinMapPtr.GetBin(zz);
    if ((hardbin==TmpBinPtr.GetBinNumber()) && (softbin==TmpBinPtr.GetSoftBinNumber())) 
  	  return (TmpBinPtr);
    zz++;
  } 
  return UTL_VOID;
}

bool TIBinTable_Class::LoadBinTableFile( void ) 
{
    char buff[SUPERBUFSIZE];
    if (DEBUG2) printf("TIBinTable::LoadBinTableFile()!!!\n");


       // If not already done, resolve BinTableFile to an absolute path, and store
       if (strlen(FullPath) < 3) { 
         if ((BinTableFile[0] != '\0') && (BinTableFile[0] != '/') && (BinTableFile[0] != '~')){
	   strcpy (buff, TestProg.GetDirectory());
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
         sprintf(ErrStr, "TIBinTable::ERROR - Couldn't find BinTableFile: %s \n", FullPath);
         ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
	 LoadErrors++;
       } else {
         if (TimeStamp < rec.st_mtim.tv_sec) {
	
	  //Binning Table File needs to be re-read.

      	  FILE *binfile = fopen(FullPath,"r");
          char *key, *data, *NextFlag,*chrptr;
	  BasicVar result;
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
		       if ((result = GetTestFlag(NextFlag))!= UTL_VOID) {
			  //Most important line here...
			  strcpy(FlagArray[NumFlags++],NextFlag);
		       } else {
			  char tmpstr[BUFSIZE];
			  sprintf(tmpstr, "does not exist as a global boolean spec. \nPlease add it and make sure it's set properly.");
        		  sprintf(ErrStr, "TIBinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - The flag \"%s\"%s",(const char*)BinTableFile, LineNo, NextFlag, tmpstr);
                          ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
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
	  	   int count = 0;
		   unsigned int builddata[EV_BinTableSize]  = {0,0,0,0,0,0,0,0};
		   unsigned int relevance[EV_BinTableSize]  = {0,0,0,0,0,0,0,0};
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
		          sprintf(ErrStr, "TIBinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - Understanding term %d",(const char*)BinTableFile, LineNo, count+1);
                          ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
			  LoadErrors++;
		       }
		       NextFlag = strtok(NULL," \t");
		       count++;
		     } //while
                     if (NextFlag != NULL) {
		       int hardbin=atoi(NextFlag);
		       int softbin=0;
		       NextFlag = strtok(NULL," \t");	
		       if (NextFlag != NULL) softbin=atoi(NextFlag);
		       else {
			ASSERT_BINTABLE(0,BinTableFile,LineNo,"Missing softbin.  Need to end line with Hardbin and Softbin");
			LoadErrors++;
		       }

		       if (( hardbin>0 && hardbin<MAXHARDBIN ) && ( softbin>0 && softbin<MAXSOFTBIN )) {

		         //EV_BinTableInfo &currentry = BinTableData[NumBinEntries++];
			 EV_BinTableInfo currentry = BinTableData[NumBinEntries++];
		 	 Bin TmpBinPtr;

		         if ( FindBinPtr(hardbin, softbin) != UTL_VOID) {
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
	  	   int count = 0;
		   unsigned int builddata[EV_BinTableSize]  = {0,0,0,0,0,0,0};
		   unsigned int relevance[EV_BinTableSize]  = {0,0,0,0,0,0,0};
		   int NumRelelevantBits = NumFlags;
	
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
			  sprintf(ErrStr, "TIBinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - Understanding term %d",(const char*)BinTableFile, LineNo, count+1);
                          ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, ACTIVE_SITES, UTL_VOID);
			  LoadErrors++;
		       }
		       NextFlag = strtok(NULL," \t");
		       count++;
		     } //while
                     if (NextFlag != NULL) {
		       int hardbin=atoi(NextFlag);
		       int softbin=0;
		       NextFlag = strtok(NULL," \t");	
		       if (NextFlag != NULL) softbin=atoi(NextFlag);
		       else {
			ASSERT_BINTABLE(0,BinTableFile,LineNo,"Missing softbin.  Need to end line with Hardbin and Softbin");
			LoadErrors++;
		       }
		       //Loading the data here is a bit more complicated for the 'OR'
		       //Here we need to create one BinEntry per each relevant bit set.  
		       if (( hardbin>0 && hardbin<MAXHARDBIN ) && ( softbin>0 && softbin<MAXSOFTBIN )) {
			 
			 bool BinPrgrammed = false;		
		 	 Bin TmpBinPtr;

		         if ( FindBinPtr(hardbin, softbin) != UTL_VOID) {
		 	   TmpBinPtr = FindBinPtr(hardbin, softbin);
			   BinPrgrammed = true;
		         } else {
		  	   ASSERT_BINTABLE(0,BinTableFile,LineNo,"Couldn't Find this HardBin-Softbin Combo in BinMap\n"); 
		           LoadErrors++;
		         }
			   
        		 for (int ii=0; ii< EV_BinTableSize ;ii++) {
          		  for (int jj=0; jj< 32 ;jj++) {
			   if (relevance[ii] & (0x80000000 >> jj)) {

		             //EV_BinTableInfo &currentry = BinTableData[NumBinEntries++];
		             EV_BinTableInfo currentry = BinTableData[NumBinEntries++];

		   	     unsigned int tmp_relevance[EV_BinTableSize]  = {0,0,0,0,0,0,0,0}; //How's THAT for taking advantage of C++?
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
    	      if (DEBUG) fprintf(stderr, "TIBinTable::ERROR %s\n", buff);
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
	  return (true);
	}

     } //BinTableFile exists

  return(false); // Should have bugged out two lines above above...
		 // Earlier, if he hit an ASSERT

} // TIBinTable::LoadBinTableFile */

//------------------------------------------------------------------------------
void TIBinTable_Class::GetFlagState( int *builddata, int size )
{   
    BasicVar result;

    for (int ii = 0 ; ii < size; ii++) 
	builddata[ii] = 0;
     
    for (int ii=0; ii < NumFlags ; ii++) {
	if ((result = GetTestFlag(FlagArray[ii]))!= UTL_VOID) 
	   if (strstr(result.GetStringS(),"TRUE")) builddata[ii/32] |= ((0x80000000) >> (ii % 32)); 
	   
// Hai comas out 07-10-2003 for TTR 
        printf("Hai********: Flag   = %s  ",FlagArray[ii]);	   
        printf("             result = %s\n\n",(const char*)result.GetStringS());	   
	   
	   
    }
}
//------------------------------------------------------------------------------

int TIBinTable_Class::Execute( void )
{
  int CurrHardbin = 0; 
  int CurrSoftbin = 0;
  char CurrFailBitStr[BUFSIZE];
  int  CurrFailBitInt[EV_BinTableSize];
  int  CurrMaskBitInt[EV_BinTableSize];

  int DeviceHardbin = 0; 
  int DeviceSoftbin = 0;
  
  if (DEBUG2) printf("TIBinTable::Execute()!!!\n");
  
  if (LoadBinTableFile()){
    if(!LoadErrors){
      sprintf(ErrStr, "TIBinTable::ERROR - Couldn't read Bintable File: %s properly.  \nPlease fix %d errors, hit reset on optool, and try again.", FullPath, LoadErrors);
      ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
    }
  }
  int DeviceFailBitInt[EV_BinTableSize];
  Flow FlowPtr = TestProg.GetActiveFlow();
  Sites save_sites = ActiveSites;
  SiteIter site_iter = SelectedSites.Begin();
  SITE site;
  
  for (site_iter.Begin(); !site_iter.End(); site_iter++) 
  {  
    site = site_iter.GetValue();
    if (DEBUG) {
	printf("\n---------------------------------------------------------------------\n");
	printf("--------- Debug Dump of Binning table as loaded ---------------------\n");
	printf("---------------------------------------------------------------------\n");
    }
    GetFlagState(DeviceFailBitInt, EV_BinTableSize);
    
    for (int ii=0; ii < NumBinEntries ; ii++) 
    {
      //EV_BinTableInfo &currentry = BinTableData[ii];
      EV_BinTableInfo currentry = BinTableData[ii];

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
       Bin TmpBinPtr = currentry.GetBinPtr();
       RunTime.SetActiveSites(site);
       DLOG.Value(FloatM(0), FloatM(1), FloatM(1), UTL_VOID, UTL_VOID, TmpBinPtr.GetName(), UTL_VOID, UTL_VOID, ER_PASS, false);
       //FlowPtr.PutBin(TmpBinPtr, site); 
       if (STOPONMATCH) break;
      }
    } //for NumBinEntries
    
    if (DEBUG) {
       FILE *outfile = fopen(OUTFILE,"a");
       if (outfile != NULL) {
         fprintf(outfile,"BINNED: Hardbin = %d SoftBin = %d\n",DeviceHardbin, DeviceSoftbin);
         fclose(outfile);
       } 
       else {
         sprintf(ErrStr, "TIBinTable::ReadSetFlagsFile - ERROR couldn't open file %s for writing",OUTFILE);
         ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
       }
    } //Write to BinSim out File

  }//For Each Site
  RunTime.SetActiveSites(save_sites);
  return DeviceHardbin;
 
}// TIBinTable::Execute */

//Unison Function
IntS TIBinTable(StringS BinTableFile)
{
  
  if ((BinTableFile == UTL_VOID) || (strlen (BinTableFile) < 0))
  { 
    sprintf(ErrStr, "TIBinTable::ERROR - Please enter a valid Argument to TIBinTable Function");
    ERR.ReportError(ERR_GENERIC_CRITICAL, ErrStr, UTL_VOID, NO_SITES, UTL_VOID);
  }

  TIBinTable_Class TIBinTable_Obj(BinTableFile);
  int ret_val = TIBinTable_Obj.Execute();


  return ret_val;
}

//Constructor
TIBinTable_Class::TIBinTable_Class( StringS TableFile )
{   
   TimeStamp = NumBinEntries = LineNo = LoadErrors = NumFlags = 0;
   BinTableFile = TableFile;
   strcpy(FullPath,"");
} 

//Destructor
TIBinTable_Class::~TIBinTable_Class( void )
{
} 

//------------------------------------------------------------------------------
//------------------- Member Funcs for EV_BinTableInfo -------------------------
//------------------------------------------------------------------------------

//Constructor
EV_BinTableInfo::
EV_BinTableInfo(void) : HardBin(0), SoftBin(0)
{
   for (int ii=0; ii< EV_BinTableSize ;ii++) 
	Word[ii] = 0;
}
//Destructor
EV_BinTableInfo::
~EV_BinTableInfo(void) 
{
}

bool EV_BinTableInfo::
SetBin(int hardbin, int softbin) {
   if (( hardbin>0 && hardbin<MAXHARDBIN ) && ( softbin>0 && softbin<MAXSOFTBIN )) {
	HardBin = hardbin;
	SoftBin = softbin;
   	return true;
   }
   return false;
}

// Call with no args if all you want is HardBin
int EV_BinTableInfo::
GetBin() {
   return HardBin;
}

// Pass in references if you want both
void EV_BinTableInfo::
GetBin(int &hardbin, int &softbin) {
   hardbin = HardBin;
   softbin = SoftBin;
}

bool EV_BinTableInfo::
Load(unsigned int *intarray, unsigned int *maskarray, int size) {
   if (size > EV_BinTableSize  || size < 1) return false;

   for (int ii=0; ii< EV_BinTableSize ;ii++) 
	Word[ii] = Mask[ii] = 0;

   for (int ii=0; ii<size ;ii++) {
	Word[ii] = intarray[ii];
	Mask[ii] = maskarray[ii];
   }
   return true;
}

void EV_BinTableInfo::
Read(char * outstr, int strsize) {
   if (strsize < ((EV_BinTableWidth) + 2)) strcpy(outstr,"");
   else {
        char *ptr = outstr;
        for (int ii=0; ii< EV_BinTableSize ;ii++) {
          for (int jj=0; jj< 32 ;jj++) {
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

bool EV_BinTableInfo::
Read(int * intarray, int * maskarray, int size) {
   if (size > EV_BinTableSize  || size < 1) return false;
   else for (int ii=0; ii<size ;ii++) {
	intarray[ii] = Word[ii];
	maskarray[ii] = Mask[ii];
   }
   return true;
}

//This whole object is set up so this loop can be tight!
//This loop executes for each entry in Bintable.  Bug out
//As soon as you can!

bool EV_BinTableInfo::
Match(int * intarray, int size) {  
   if (size > EV_BinTableSize  || size < 1) return false;
   for (int ii=0; ii< size ;ii++) 
      if ((intarray[ii] & Mask[ii]) != (Word[ii] & Mask[ii])) return false;
   return true;
}

Bin EV_BinTableInfo::
GetBinPtr() {  
   if (BinPtr != UTL_VOID) 
	return (BinPtr);
   return (UTL_VOID);
}

bool EV_BinTableInfo::
SetBinPtr(Bin binptr) {  
   if (binptr != UTL_VOID) {
	BinPtr = binptr;
	return (true);
   }
   return (false);
}	

//------------------------------------------------------------------------------
//------------------- Member Funcs for EV_BinTableInfoArray --------------------
//------------------------------------------------------------------------------

//Constructor
EV_BinTableInfoArray::
EV_BinTableInfoArray () : Arr(8)
{ }

//Copy Constructor
EV_BinTableInfoArray::
EV_BinTableInfoArray (const EV_BinTableInfoArray &other) : Arr(8) 
{
    Arr = other.Arr;
}

//Destructor
EV_BinTableInfoArray::
~EV_BinTableInfoArray ()
{
   Arr.erase(Arr.begin(), Arr.end());
}

//Overloaded OPerator '=' Zaps *this EV_BinTableInfoArray, then
// re-allocates and copies the elements of *other into *this.

EV_BinTableInfoArray &EV_BinTableInfoArray::
operator = (const EV_BinTableInfoArray &other)
{
    Arr = other.Arr;
    return *this;
}

//Overloaded OPerator '[]' references a particular EV_BinTableInfoArray element
//If element doesn't exist, Allocate memory for one.

EV_BinTableInfo EV_BinTableInfoArray::
operator [] (int index)
{
  if(index >= Arr.size())
     //Arr.push_back(EV_BinTableInfo());
     Arr.resize(index + 1, EV_BinTableInfo() );
  return (Arr.at(index));
}
