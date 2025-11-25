/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIOutputESDABitmap.cxx                
        VERSION NO.     : 1.9
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 11/04/11 09:21:42
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIOutputESDABitmap.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIOutputESDABitmap.cxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/09/03    First release of TIOutputESDABitmap  ***/
/***                            to standard program.                 ***/
/***  hho   1.2     06/24/03    Change all calls for OutputESDABitmap***/
/***                            to TIOutputESDABitmap.               ***/
/***  hho   1.3     02/03/04    Remove the leading zeros from the    ***/
/***                            ESDA file name and filename will have***/
/***                            revision field if revision starting  ***/
/***                            from "1".                            ***/
/***  hho   1.4     11/13/07    Update to print format to sync up    ***/
/***                            with SPARC's requirements.           ***/
/***  hho   1.5     10/22/08    Use mtp_endian macro to correct the  ***/
/***                            byte-swap issue between Solaris &    ***/
/***                            Linux. Byte-swapping are done at     ***/
/***                            header file & failwords.             ***/
/***                            Change output file name & header     ***/
/***                            to ESDA V3 format.                   ***/
/***  hho   1.6     10/22/08    Add ReadGlobalSpecInt/Char funcs. to ***/
/***                            read TIX/Ycoordinates, TIWaferID &   ***/
/***                            TISMS370Lot from TIGlobalSpecs.      ***/
/***  hho   1.7     03/19/09    Add include <stdio.h>                ***/
/***                            Replace the call for '/usr/bin/rm -f'***/
/***                            with stdio's remove function.        ***/
/***                            Add [] to delete Buff to prevent     ***/
/***                            memory leak.                         ***/
/***                            Add DEBUG print statements.          ***/
/***  dua   1.8     02/22/11    Eliminate memory leak on Buf in      ***/
/***                            OutputESDAtoFile                     ***/
/***  phb   1.9     11/04/11    Change value for Dummy from 1 to 3   ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIOutputESDABitmap.cxx
//  Purpose: Source file for TIOutputESDABitmap
//
//  Suported in enVision R10.8.3.1  - released in Kfab 1/30/2002
//
// * Revision History:
// * SivaP       1/19/2002       Created for TI By Siva Paramanandam. 
// * HongHo      04/09/03        First release of TIOutputESDABitmap to standard program.
// * HongHo      06/24/03        Change all calls for OutputESDABitmap to 
// *                             TIOutputESDABitmap.
// * HongHo      02/03/04        Remove the leading zeros from the ESDA filename.
// *                             Filename will have revision field if revision 
// *                             starting from "1".
// * HongHo      11/13/07        Update to print format to sync up with 
// *                             SPARC's requirements.
// * HongHo      10/22/08        Use mtp_endian macro to correct the byte-swap issue  
// *                             between Solaris & Linux. Byte-swapping are done at
// *                             header file & failwords.
// *                             Change output file name & header to ESDA V3 format.
// *                             Add ReadGlobalSpecInt/Char funcs. to read 
// *                             TIX/Ycoordinates, TIWaferID & TISMS370Lot from TIGlobalSpecs.
// * HongHo      03/19/09        Add include <stdio.h>  
// *                             Replace the call for '/usr/bin/rm -f' 
// *                             with stdio's remove function. 
// *                             Add [] to delete Buff to prevent memory leak. 
// *                             Add DEBUG print statements. 
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIOutputESDABitmap.hxx"
#include "TIOutputESDABitmap.mid"
#include <ev_datalog.hxx>
#include <MemoryBitMap.hxx>
#include <MemoryDescriptor.hxx>
#include <VirtArray.hxx>
#include <time.h>
#include <sys/timeb.h>
#include <sys/stat.h>
#include <mtplib/mtp_endian.hxx>
#include <stdio.h>  

#define DEBUG 0
#define BIGBUFSIZE 4096
#define BUFSIZE 512


int CurrDieNum = 0;
const char *DefaultBitmapFilePath = "/esda_data";
char OutputESDAError[BIGBUFSIZE];

extern ev_VMBitMapArray ev_MemDescBitMaps;  /* This gets us our VM_Bitmaps */

static unsigned32 GetRowWord (ev_MemCacheSite *SiteData, int site, int &word) {
    if (SiteData != NULL)   
        return SiteData -> GetXWord (site, word);
    return 0;
}
 
static unsigned32 GetColWord (ev_MemCacheSite *SiteData, int site, int &word) {
    if (SiteData != NULL)
        return SiteData -> GetYWord (site, word);
    return 0;
}

static int ReadGlobSpecInt(const char *Flag) {
    char ExprToRecieve[BUFSIZE];
    double result;

    if (InstantExpr((const char *)Flag, EXPR_ANY, result, ExprToRecieve, BUFSIZE)) {
       return (int)result;
    }
    else return (int)-1.0;
}


static int ReadGlobSpecChar(const char * Flag, char * OutputStr) {
   char ExprToRecieve[BUFSIZE];
   double result = 0.0;
   if (!TR_SymbolExists(Flag)) {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }   
   else if (InstantExpr((const char *)Flag, EXPR_ANY, result, ExprToRecieve, BUFSIZE)) {
       if( strcmp(ExprToRecieve, "???") == 0 || strcmp(ExprToRecieve, "") == 0 )
          strcpy(OutputStr, "0");
       else
          strcpy(OutputStr, ExprToRecieve);
       return (int)result;
   }
   else {
      strcpy(OutputStr, "0");
      return (int)0.0;
   }
}


//******************************************************************************

waferdata::waferdata(): BId(-1), RowOrient(FALSE), Fabcode(NULL), LotNum(NULL), Wafer(NULL), Chksum(NULL) {
   memset(t1, '\0',sizeof(t1)); //Clear t1
   memset(DotMoveTouchStr, '\0',sizeof(DotMoveTouchStr)); //Clear DotMoveTouchStr
   memset(ProgName, '\0',sizeof(ProgName)); //Clear ProgName
   memset(WaferID, '\0',sizeof(WaferID)); //Clear WaferID
   memset(CurWaferID, '\0',sizeof(CurWaferID)); //Clear CurWaferID
   memset(CurPathname, '\0',sizeof(CurPathname)); //Clear CurPathname
   memset(ScribeLot, '\0',sizeof(ScribeLot)); //Clear ScribeLot
   memset(WaferStr, '\0',sizeof(WaferStr)); //Clear WaferStr
}

waferdata::~waferdata()
{ }

char *  waferdata::GetCurrentTime () {
    struct timeval value;
    if (gettimeofday (&value, NULL) == 0) {
        strcpy(t1, EV_NS(ctime (&value.tv_sec))); 
        return t1;
    }
    sprintf(t1,"Thu Sep  7 16:53:41 2000");
    return t1; 
}

/* returns -1 if fail */
int32 waferdata::NewWafer (char *Pathname) {
    //Create (touch) a .MOVE file, for the last wafer. 
    //else we'll get a bunch of info and Create a new 
    //DotMoveTouchString for this wafer.  It will get sent 
    //Next time this function gets called.
    if (DotMoveTouchStr != NULL)  system(DotMoveTouchStr);

    //Resolve the pathname, to make an absolute path at run-time.  Allows user to specify 
    //Realtive paths in the Pathname argument to this uflow event.
    if (Pathname[0] == '\0')  strcpy(CurPathname, DefaultBitmapFilePath);
    else  if (Pathname[0] == '\057') strcpy(CurPathname, Pathname);  //starts with a slash
    else {
            strcpy (CurPathname, EV_CURTP -> GetDir ());
	        char *ptr = strrchr (CurPathname, '/');  //GetDir returns path, but also program name
	        if (ptr != NULL) *(ptr + 1) = '\0';     // So we need to strip out the program name 
	        strcat (CurPathname,Pathname);
    }

    struct stat rec;  //Check to seee if path exists
    if (stat (CurPathname, &rec) != 0) {
        sprintf(OutputESDAError,"TIOutputESDABitmap::ERROR - invalid Bitmap path: %s",CurPathname);
        EVm_error(OutputESDAError, __FILE__, __LINE__);
        return -1;
    }
   
    ReadGlobSpecChar("TIWaferID", WaferID);
    if (WaferID == NULL) sprintf(WaferID,"D-XXXXXXX-XX");    

    strcpy(CurWaferID,WaferID);
    if (strstr(WaferID,"-")) {	
        Fabcode = strtok(CurWaferID,"-"); //Get pointers
        LotNum = strtok(NULL,"-");
        Wafer = strtok(NULL,"-");
        if (DEBUG) cout << "Pulled following out of WaferId: Fabcode =" << Fabcode <<
                           " LotNum = " << LotNum << " WaferNum = " << Wafer << endl;
    } else {
	        sprintf(OutputESDAError,"TIOutputESDABitmap::ERROR - didn't get a valid TIWaferID, %s\n", WaferID);
	        EVm_error(OutputESDAError, __FILE__, __LINE__);
	        return -1;
    } 

    //Scribe Number comes from WaferId.  SMS lotnumber comes from LotId, else use the Scribe Number
    strcpy(ScribeLot, LotNum);

    ReadGlobSpecChar("TISMS370Lot", SMSLotNum);
    if (SMSLotNum == NULL) strcpy(SMSLotNum, LotNum);  //Default to scribe number if SMSLotNum is not available

    int WaferNum = atoi(Wafer);
    sprintf(WaferStr,"%2.2d",WaferNum);

    memset(DotMoveTouchStr, '\0',sizeof(DotMoveTouchStr)); //Clear DotMoveTouchStr
    sprintf (DotMoveTouchStr, "/usr/bin/touch %s/.MOVE.%s.%s.%s.%s",
             CurPathname, ProgName, SMSLotNum, ScribeLot, WaferStr); 
	return 1;
}

/* return -1 if failure*/
int32 waferdata::OutputESDAtoFile (int32 site, ev_MemCacheSite *Sitedata, FILE *fp, MemInfoArray MemInfo) {

    int32 FileSize =0;
    if ((fp != NULL) && (site >= 0) && (BId >= 0)) {

       /* Don't need to save an ESDA file if the Array passed */
       if (DEBUG) printf("NumberFails = %d\n", Sitedata->NumberFails());
       if (Sitedata->NumberFails() == 0)  return FileSize;
 
       /* **************************************************************** */
       /* Pick an orientation and flag any overlaps among arrays           */
       /* **************************************************************** */
       if (!MemInfo.CRem) {
            RowOrient = FALSE;
            Func = GetColWord;
       } else if (!MemInfo.RRem) {
            RowOrient = TRUE;
            Func = GetRowWord;
       } else {
            sprintf(OutputESDAError,"TIOutputESDABitmap::ERROR - At least one axis of \n"
	                                "your bitmap needs to be divisible by 32.  Remember\n"
	                                "the size of your bitmap is determined at the \n"
	                                "top of the GlobalBitmap Window. TIOutputESDABitmap \n"
	                                "only works on GlobalBitmaps.                      \n");
            EVm_error(OutputESDAError, __FILE__, __LINE__);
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
                int32 tmp_movedata = movedata;
                LE_SWAP_4_BYTES (tmp_movedata);
                Buff[Word] = tmp_movedata; 
                if ((movedata) && (DEBUG)) {
                   printf ("Failing Word: %8x, elem = %d, Word = %d. \n", movedata, elem, Word);
                } 
            } /* For NumWords */
            size = fwrite (Buff, sizeof (unsigned32), NumWordsToCpy, fp);
            if (size == NumWordsToCpy) FileSize += sizeof (unsigned32) * size;
            else {
                sprintf (OutputESDAError, "TIOutputESDABitmap: ERROR - Problem copying raw \n"
                                          "data into the ESDA file.  Fwrite wrote %d words,\n"
                                          "and we expected %d words", size, NumWordsToCpy);
                EVm_error(OutputESDAError, __FILE__, __LINE__);
                return -1;
            }
       } /* For NumElems */
       if (DEBUG) printf("size = %d\tNumWordsToCpy = %d\tFileSize = %d\n",size, NumWordsToCpy, FileSize);
       delete [] Buff;
    }

    printf ("****************************************************************\n");
    printf ("TIOutputESDABitmap: wrote %d Bytes of data %s orientation\n", 
            FileSize, RowOrient  ? "Row" : "Col");
    printf ("****************************************************************\n");
    return FileSize;
}
         

//------------------------------------------------------------------------------
ev_multi_boolean TIOutputESDABitmap::Execute( void ) {

  ev_multi_boolean stat = FALSE;
  EV_BitMapContainer *BM = (EV_BitMapContainer *) Memory_bitmap;
  if (ExecutionMode == CreateGlobalBitmap || ExecutionMode == CreateAndSaveGlobalBM) { 
    if (!(BM -> Execute ()))          /* Causes Global bitmap to be built */
	    EV_ASSERT0(0,"TIOutputESDABitmap::ERROR - Couldn't build the requested Global Bitmap.\n");
  }

  if (ExecutionMode == SaveGlobalBitmap || ExecutionMode == CreateAndSaveGlobalBM) {
    WaferData.BId = BM -> MemoryId(); 
    strcpy (MemInfo.BitMapName, BM -> GetFullName());		
    MemInfo.MemId =  WaferData.BId ;

    if (DEBUG) fprintf(stdout, "Saving ESDA Bitmap!!!\n");
    
    static double StartTime = ev_GetTime ();
    char buff[BUFSIZE];


    ReadGlobSpecChar("TIWaferID", buff);
    
    //If (Wafer ID has changed, or is NULL, assume new wafer
    if ((WaferData.WaferID == NULL) || (strcmp(buff,WaferData.WaferID) != 0)) {
       if (WaferData.NewWafer(Pathname) < 0) return (ev_multi_boolean)  FALSE;
    } 
    //If user has asked us to use the default ESDADevice name, then get it.
    //Else, use the name that the user specifies. 
    if (strstr(ESDADeviceName, "Default")) {
       if (EV_CURTP->GetProgName()) strcpy(WaferData.ProgName, EV_CURTP->GetProgName());
       else strcpy(WaferData.ProgName, "XXXXXXXX");
    }  else strcpy(WaferData.ProgName, ESDADeviceName);
    

    ev_VMBitMap &VMB = ev_MemDescBitMaps[WaferData.BId]; 
    ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
      ev_MemCacheSite *SiteData = VMB.GetSiteData(site -1);
  
      int numr, numc;
      const evM_AddressPack BMAddPack = BM->GetPackInfo ();
      BMAddPack.GetRowCol ().GetConfig (numr, numc);

      int32 RequestedRows, RequestedCols;
      RequestedRows = BM->GetNumRows();
      RequestedCols = BM->GetNumCols();
      if (RequestedCols < 1 || RequestedRows < 1) {
         sprintf(OutputESDAError,"TIOutputESDABitmap::ERROR - Couldn't find bitmap \n"
                                 "size. Remember the size of your bitmap is determined\n"
                                 "in the GlobalBitmap Window. TIOutputESDABitmap \n"
                                 "only works on GlobalBitmaps.                  \n");
         EVm_error(OutputESDAError, __FILE__, __LINE__);
         return (ev_multi_boolean)  FALSE;
      }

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
      int fsize=0;
      boolean fails = FALSE;
      char buff2[4096];

      int TIXCoord = ReadGlobSpecInt("TIXcoordinate");
      int TIYCoord = ReadGlobSpecInt("TIYcoordinate");
      int waferquad = 3;  // With TWAC Wafer QUAD is defaulted to 3 (origin die lower left, X+ right, Y+ up).

      /*Create the proper filename, and open it.*/
      /*Create the current die number.  Unit number is managed by the KFAB EIM. */
      /*If in EBT, use XY because Dale does not support UTT for probing.        */
      /*EVENTUALLY ESDA is suppossed to support a real x.y numbering scheme.    */
      /*Then we don't have to create a fake unit number by combining x and y.   */
      if (CountingMethod == Unit_Mode) {
        if (EV_CURTP->GetCurSerial()) CurrDieNum = EV_CURTP->GetCurSerial(); //SivaP 12/18/02 May be a TIstdprogram Issue
        else CurrDieNum = 1;
      }  
      else {
	    sprintf(buff,"%2.2d%2.2d", TIXCoord, TIYCoord);
	    CurrDieNum = atoi(buff); 
      }
      
      if (DEBUG) fprintf (stdout, "Calculated CurrDieNum as: CurrDieNum = %d\n", CurrDieNum); 

      if ((RevisionNumber < 1) || (RevisionNumber == TR_NO_INT)) {   // ESDA V3 format 
        sprintf (buff, "%s/%s.%s.%s.%s.%d.X%d.Y%d.S%d.M%d.Q%d.V%d.R", WaferData.CurPathname, WaferData.ProgName, 
                        WaferData.SMSLotNum, WaferData.ScribeLot, WaferData.WaferStr, CurrDieNum, 
                        TIXCoord, TIYCoord, site, EV_CURTP->GetLoadedSites().NumberOfSites(), 
                        waferquad, WaferOrientation);   
      } else {   
            sprintf (buff, "%s/%s.%s.%s.%s.%d.X%d.Y%d.S%d.M%d.Q%d.V%d.R%d", WaferData.CurPathname, WaferData.ProgName, 
                            WaferData.SMSLotNum, WaferData.ScribeLot, WaferData.WaferStr, CurrDieNum, 
                            TIXCoord, TIYCoord, site, EV_CURTP->GetLoadedSites().NumberOfSites(), 
                            waferquad, WaferOrientation, RevisionNumber);   
      }   

      FILE *fp = fopen (buff, "wb");
      if (fp != NULL) {


        /*Create and fwrite the ESDA V3 header into the file.*/  
	    sprintf (buff2, "PROGRAM %s\nDATE %sLOT %7s\nSCRIBE %1s-%7.7s-%2s\nDIE %d\nROT %d\nSITE %d\nMAXSITE %d\nQUAD %d\nREV %d\nBIN %d\nPBX %d\nPBY %d\n",   
                     WaferData.ProgName, WaferData.GetCurrentTime(), WaferData.SMSLotNum, WaferData.Fabcode,    
                     WaferData.ScribeLot, WaferData.WaferStr, CurrDieNum, WaferOrientation, 
                     site, EV_CURTP->GetLoadedSites().NumberOfSites(), waferquad, RevisionNumber, 
                     EV_CURTP->GetLastBin(), TIXCoord, TIYCoord);    


        char dummy = 3;

        msg_size += strlen(buff2);
        int32 tmp_msg_size = msg_size;
        LE_SWAP_4_BYTES (tmp_msg_size);

        /* ESDA expects first 5 bytes of the file to indicate the size of the header in bytes    */
        /* (excluding these first 5 bytes).  Bitmap starts right after: (5 bytes + header bytes) */
        fwrite(&dummy,1,1,fp);
        fwrite(&tmp_msg_size, sizeof(tmp_msg_size),1,fp);   
        fwrite(buff2, 1, strlen (buff2), fp);

        /* Do the Dirty Deed */
        fsize = WaferData.OutputESDAtoFile (site-1, SiteData, fp, MemInfo);
      }  /* if file opened properly */

      fclose (fp);

      double EndTime = ev_GetTime ();
      if (fsize) {	
        strcpy (buff2, "compress -f ");
        strcat (buff2, buff);
        system (buff2);
        fprintf (stdout, "Created ESDA file %s.Z - processing time  %sS\n", 
                 buff, feng (EndTime - StartTime, 0));
      } 
      else { //If no fails, or if error remove file
        remove(buff);

      } /*else */

      //If its actually negative, then an error occured.
      if (fsize < 0) return (ev_multi_boolean) FALSE;

    } //For each site
  } /* If save bitmap */

  return (ev_multi_boolean)  TRUE;
} 

//------------------------------------------------------------------------------
void TIOutputESDABitmap::StartUp( void )
{ } // TIOutputESDABitmap::StartUp */

//------------------------------------------------------------------------------
boolean TIOutputESDABitmap::ParamCheck( void )
{
    if (Memory_bitmap == NULL) {
	    EVm_error ("NULL Bitmap object passed to TIOutputESDABitmap.cxx", __FILE__, __LINE__);
	    return FALSE;
    }
    if (DEBUG) printf("TIOutputESDABitmap::User Changed a parameter, resetting WaferId...\n");
    strcpy(WaferData.WaferID,"");
    return TRUE;
}

//------------------------------------------------------------------------------
void TIOutputESDABitmap::Reset( void )
{
    if (DEBUG) printf("TIOutputESDABitmap::User Hit Reset, resetting WaferId...\n");
    strcpy(WaferData.WaferID,"");
} // TIOutputESDABitmap::Reset */

//------------------------------------------------------------------------------
const char* TIOutputESDABitmap::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIOutputESDABitmap::CompileDate */


