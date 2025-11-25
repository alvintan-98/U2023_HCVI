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
//  Module : OutputESDABitmap.cxx
//  Purpose: Source file for OutputESDABitmap
//
//  When       Who    What
//  ----       ----   ----
//  10/05/01   SivaP  Created for R10.8.x support.
//  11/10/01   SivaP  Debugged for Jalapeno Release.
//  03/02/02   SivaP  Added input param to control method of execution IE create 
//		      Global Bitmap in memory, or Create and save to file.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "OutputESDABitmap.hxx"
#include "OutputESDABitmap.mid"
#include <ev_datalog.hxx>
#include <MemoryBitMap.hxx>
#include <VirtArray.hxx>
#include <time.h>
#include <sys/timeb.h>
#include <sys/stat.h>

#define DEBUG 0

int CurrDieNum = 0;
const char *DefaultBitmapFilePath = "/esda_data";
const char *FABCHAR = "D";


static unsigned32 GetRowWord (ev_MemCacheSite *SiteData, int site, int &word)
{
    if (SiteData != NULL)
        return SiteData -> GetXWord (site, word);
    return 0;
}
 
static unsigned32 GetColWord (ev_MemCacheSite *SiteData, int site, int &word)
{
    if (SiteData != NULL)
        return SiteData -> GetYWord (site, word);
    return 0;
}


//******************************************************************************
char *  OutputESDABitmap::
GetCurrentTime ()
{
    struct timeval value;
    if (gettimeofday (&value, NULL) == 0) {
        t1 = ctime (&value.tv_sec);
        if (t1 != NULL)
            return t1;
    }
    sprintf(t1,"Thu Sep  7 16:53:41 2000");
    return t1; 
}

int32 OutputESDABitmap::
NewWafer ()
{
       //Create (touch) a .MOVE file, for the last wafer. 
       //else we'll get a bunch of info and Create a new 
       //DotMoveTouchString for this wafer.  It will get sent 
       //Next time this function gets called.
       if (DotMoveTouchStr != NULL)  system(DotMoveTouchStr);

       //If user has asked us to use the default ESDADevice name, then get it.
       //Else, use the name that the user specifies.  Note that Since this is 
       //Here, any changes the used makes in this param will not take affect
       //Until a new wafer is detected.
       if (strstr(ESDADeviceName,"efault")) {
         if (EV_CURTP->GetProgName()) strcpy(ProgName,EV_CURTP->GetProgName());
         else strcpy(ProgName,"XXXXXXXX");
       } else {
	 strcpy(ProgName,ESDADeviceName);
       }

       //Resolve the pathname, to make an absolute path at run-time.  Allows user to specify 
       //Realtive paths in the Pathname argument to this uflow event.
       if (Pathname[0] == '\0') {
	   strcpy(CurPathname, DefaultBitmapFilePath);
       } else  if (Pathname[0] == '\057') { //starts with a slash
	   strcpy(CurPathname, Pathname);
       } else {
           strcpy (CurPathname, EV_CURTP -> GetDir ());
	   char *ptr = strrchr (CurPathname, '/');  //GetDir returns path, but also program name
	   if (ptr != NULL) *(ptr + 1) = '\0';     // So we need to strip out the program name 
	   strcat (CurPathname,Pathname);
       }

       struct stat rec;  //Check to seee if path exists
       if (stat (CurPathname, &rec) != 0) {
	   EV_ASSERT1(0,"OutputESDABitmap::ERROR - invalid Bitmap path: %s",CurPathname);
       }


       if (EV_CURTP->GetWaferId()) strcpy(WaferID, EV_CURTP->GetWaferId());
       else sprintf(WaferID,"%1.1s-XXXXXXX-XX-F2", FABCHAR);

       strcpy(CurWaferID,WaferID);
       if (strstr(WaferID,"-")) {	
        Fabcode = strtok(CurWaferID,"-"); //Get pointers
        LotNum = strtok(NULL,"-");
        Wafer = strtok(NULL,"-");
        Chksum = strtok(NULL,"-");
        if (DEBUG) cout << "Pulled following out of WaferId: Fabcode =" << Fabcode <<
            " LotNum = " << LotNum << " WaferNum = " << Wafer << " Chksum = " <<
            Chksum << endl;
	} else cout << "ESDAFormat::ERROR didn't get a valid Wafer Scribe ID\n";

	//Scribe Number comes from WaferId.  SMS lotnumber comes from LotId, else
	//use the Scribe Number
        strcpy(ScribeLot, LotNum);
        if (EV_CURTP->GetLotId()) strcpy(SMSLotNum,EV_CURTP->GetLotId());
        else strcpy(SMSLotNum, LotNum);

	//Make sure we get a leading zero
        int WaferNum = atoi(Wafer);
        sprintf(WaferStr,"%2.2d",WaferNum);

	memset(DotMoveTouchStr, '\0',sizeof(DotMoveTouchStr)); //Clear DotMoveTouchStr
	sprintf (DotMoveTouchStr, "/usr/bin/touch %s/.MOVE.%s.%7.7s.%7.7s.%2.2s", 
		CurPathname, ProgName, SMSLotNum, ScribeLot, WaferStr); 

	return strlen(DotMoveTouchStr);
}

int32 OutputESDABitmap::
OutputESDAtoFile (int32 site, ev_MemCacheSite *Sitedata, FILE *fp) {

 int32 FileSize =0;
 if ((fp != NULL) && (site >= 0) && (BId >= 0)) {

   /* Don't need to save an ESDA file if the Array passed */
   if (Sitedata->NumberFails () == 0) {
    return FileSize;
   }
 
   /* **************************************************************** */
   /* Pick an orientation and flag any overlaps among arrays           */
   /* The byproduct (MemUsage) array is used to set up the consolidated*/
   /* Fail copy (Copy Sequence) in the section below.                  */
   /* **************************************************************** */
   if (!MemInfo.CRem) {
      RowOrient = FALSE;
      Func = GetColWord;
   } else if (!MemInfo.RRem) {
      RowOrient = TRUE;
      Func = GetRowWord;
   } else {
     EV_ASSERT0(0,"OutputESDABitmap.cxx: ERROR - At least one axis of your bitmap needs to be divisble by 32.\n");
     return -1;
   }

   /* Note that NumElems is exact and NumWords is padded.  */
   /* Hence, we are only padding in one dimension.         */
 
   int NumElems = (RowOrient) ? MemInfo.RSize : MemInfo.CSize;
   int NumWords = (RowOrient) ? MemInfo.CWords : MemInfo.RWords;
   int NumWordsToCpy = (RowOrient) ? MemInfo.CWordsToCpy : MemInfo.RWordsToCpy;


	
	unsigned32 *Buff = new unsigned32[NumWords];
	int32 size =0;
        int32 WordCount = 0; 
	unsigned32 movedata;
	for (int elem = 0; elem < NumElems; elem++) {
            for (int Word = 0; Word < NumWordsToCpy; Word++) {
	      WordCount = (elem * NumWords) + Word; //Calculate the location in bitmap.
	      movedata = Func (Sitedata, site, WordCount);
              Buff[Word] = movedata; 
              if ((movedata) && (DEBUG)) {
	         printf ("Failing Word: %8x, elem = %d, Word = %d, ",movedata,elem,Word);
              } 
	    } /* For NumWords */
	    size = fwrite (Buff, sizeof (unsigned32), NumWordsToCpy, fp);
	    if (size == NumWordsToCpy) FileSize += sizeof (unsigned32) * size;
	    else printf ("OutputToFile: ERROR - fwrite wrote %d words, and we wanted %d words",
				size, NumWordsToCpy);
	} /* For NumElems */
	delete Buff;
    }




    printf ("****************************************************************\n");
    printf ("OutputESDABitmap: wrote %d Bytes of data %s orientation\n", 
	FileSize, RowOrient ? "Row" : "Col");
    printf ("****************************************************************\n");
    return FileSize;
}
         

//------------------------------------------------------------------------------
ev_multi_boolean OutputESDABitmap::
Execute( void )
{
ev_multi_boolean stat = FALSE;
EV_BitMapContainer *BM = (EV_BitMapContainer *) Memory_bitmap;
 if (ExecutionMode == CreateGlobalBitmap || ExecutionMode == CreateAndSaveGlobalBM) { 
  if (!(BM -> Execute ()))          /* Causes Global bitmap to be built */
	EV_ASSERT0(0,"OutputESDABitmap::ERROR - Couldn't build the requested Global Bitmap\n");
 }

 if (ExecutionMode == SaveGlobalBitmap || ExecutionMode == CreateAndSaveGlobalBM) {
  BId = BM -> MemoryId(); 
  strcpy (MemInfo.BitMapName, BM -> GetFullName());		
  MemInfo.MemId =  BId ;

  if (DEBUG) fprintf(stdout, "Saving ESDA Bitmap!!!");
    
  static double StartTime = ev_GetTime ();
  char buff[BUFSIZE];
  if (EV_CURTP->GetWaferId()) strcpy(buff, EV_CURTP->GetWaferId());
  else strcpy(WaferID, "");

  //If (Wafer ID has changed, or is NULL, assume new wafer
  if ((WaferID == NULL) || (strcmp(buff,WaferID) != 0)) {
       NewWafer();
  } 


  ev_VMBitMap &VMB = ev_MemDescBitMaps[BId];
  ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
  for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
    ev_MemCacheSite *SiteData = VMB.GetSiteData(site -1);


    int numr, numc;
    const evM_AddressPack BMAddPack = BM->GetPackInfo ();
    BMAddPack.GetRowCol ().GetConfig (numr, numc);

    int32 RequestedRows, RequestedCols;
    RequestedRows = BM->GetNumRows();
    RequestedCols = BM->GetNumCols();

    MemInfo.RStart = 0  ;
    MemInfo.CStart = 0  ;
    MemInfo.REnd = RequestedRows -1;
    MemInfo.CEnd = RequestedCols -1;
    MemInfo.RSize =  MemInfo.REnd - MemInfo.RStart + 1 ; /* sizes */
    MemInfo.CSize =  MemInfo.CEnd - MemInfo.CStart + 1 ;
    MemInfo.RRem = MemInfo.RSize & 0x1F; /*remainders */
    MemInfo.CRem = MemInfo.CSize & 0x1F;
    MemInfo.RWordsToCpy = (MemInfo.RSize / 32) + ((MemInfo.RRem + 31)/32);
    MemInfo.CWordsToCpy = (MemInfo.CSize / 32) + ((MemInfo.CRem + 31)/32);
    MemInfo.RWords = (0x01 << (numr-5)); //Subtract by five to get number of 
    MemInfo.CWords = (0x01 << (numc-5)); //32 bit words.
   

    /*Initialize a bunch of stuff before the copy*/
    int32 msg_size = 0;
    int32 revision = 0;
    int fsize=0;
    boolean fails = FALSE;
    char buff2[4096];

    /*Create the proper filename, and open it.*/
    /*Create the current die number.  Unit number is managed by the KFAB EIM. */
    /*If in EBT, use XY because Dale does not support UTT for probing.        */
    /*EVENTUALLY ESDA is suppossed to support a real x.y numbering scheme.    */
    /*Then we don't have to create a fake unit number by combining x and y.   */
    if (CountingMethod == Unit_Mode) {
        if (EV_CURTP->GetCurSerial()) CurrDieNum = EV_CURTP->GetCurSerial();
        else CurrDieNum = 1;
    }  else {
	/* Create a fake unit number from the x and y coordinates */
	/* Thanks to Beena Piuos for the Idea. SKPY 01/20/02      */
	int xx,yy;
	char buff[BUFSIZE];
	if (EV_CURTP->GetWaferXCoord())  xx = EV_CURTP->GetWaferXCoord(); 
	if (EV_CURTP->GetWaferYCoord())  yy = EV_CURTP->GetWaferYCoord(); 
	sprintf(buff,"%2.2d%2.2d",xx,yy);
	CurrDieNum = atoi(buff); 
    }
      
    if (DEBUG) fprintf (stdout, "Calculated CurrDieNum as: CurrDieNum = %d\n", CurrDieNum); 


    sprintf (buff, "%s/%s.%7.7s.%7.7s.%2.2s.%d.%d", CurPathname, ProgName, SMSLotNum, 
    ScribeLot, WaferStr, CurrDieNum, RevisionNumber);
    FILE *fp = fopen (buff, "wb");
    if (fp != NULL) {

    	/*Create and fwrite the ESDA header into the file.*/
	sprintf (buff2, "PROGRAM %s\nDATE %sLOT %7s\nSCRIBE %1s-%7.7s-%2s\nDIE %d\nREV %d\nBIN %d\nPBX %d\nPBY %d\n",
	    ProgName, GetCurrentTime (), SMSLotNum, Fabcode, ScribeLot, WaferStr, CurrDieNum, RevisionNumber,
            EV_CURTP->GetLastBin(),EV_CURTP->GetWaferXCoord() ,EV_CURTP->GetWaferYCoord() );
	msg_size += strlen(buff2);
        char dummy = 1;

	/* ESDA expects first 5 bytes of the file to indicate the size of the header in bytes    */
	/* (excluding these first 5 bytes).  Bitmap starts right after: (5 bytes + header bytes) */
        fwrite(&dummy,1,1,fp);
        fwrite(&msg_size, sizeof(msg_size),1,fp);
	fwrite (buff2, 1, strlen (buff2), fp);

	/* Do the Dirty Deed */
	fsize = OutputESDAtoFile (site-1, SiteData, fp);
    }  /* if file opened properly */

    fclose (fp);

    double EndTime = ev_GetTime ();
    if (fsize) {	
	strcpy (buff2, "compress -f ");
	strcat (buff2, buff);
	system (buff2);
        fprintf (stdout, "Created ESDA file %s.Z - processing time  %sS\n", buff, 
	    feng (EndTime - StartTime, 0));
    } else {
	strcpy (buff2, "/usr/bin/rm -f ");
	strcat (buff2, buff);
	system (buff2);
    } /*else */

  } //For each site

 } /* If save bitmap */
 return (ev_multi_boolean)  TRUE;
} 

//------------------------------------------------------------------------------
void OutputESDABitmap::StartUp( void )
{
   strcpy(DotMoveTouchStr,"");
   strcpy(ProgName,"");
   strcpy(CurPathname,"");
   strcpy(WaferID,"");
   strcpy(ScribeLot,"");
   strcpy(WaferStr,"");

} // OutputESDABitmap::StartUp */

//------------------------------------------------------------------------------
boolean OutputESDABitmap::ParamCheck( void )
{
    if (Memory_bitmap == NULL) {
	EVm_error ("NULL Bitmap object passed to OutputESDABitmap.cxx", __FILE__, __LINE__);
	return FALSE;
    }
    if (DEBUG) printf("OutputESDABitmap::User Changed a parameter, resetting WaferId...\n");
    strcpy(WaferID,"");
    return TRUE;
}

//------------------------------------------------------------------------------
void OutputESDABitmap::Reset( void )
{
    if (DEBUG) printf("OutputESDABitmap::User Hit Reset, resetting WaferId...\n");
    strcpy(WaferID,"");
} // OutputESDABitmap::Reset */

//------------------------------------------------------------------------------
const char* OutputESDABitmap::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // OutputESDABitmap::CompileDate */

