/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIRedundancy.cxx                
        VERSION NO.     : 1.8
        FILE CREATED    : 11/29/12 14:31:39
        PREVIOUS DELTA  : 04/21/09 19:35:26
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIRedundancy.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIRedundancy.cxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/09/03    First release of TIRedundancy to     ***/
/***                            standard program.                    ***/
/***  hho   1.2     06/10/03    Update to minimize the print out to  ***/
/***                            dataviewer via Datalog variable.     ***/
/***  hho   1.3     07/15/04    Update to minimize the dataviewer    ***/
/***                            print out.                           ***/  
/***  hho   1.4     01/03/05    Add SetBitmapName to DoRedundancy func.*/
/***  hho   1.5     02/11/05    Check for IsGlobalBM from the BMC.   ***/
/***                            Add the handling of Global Bitmap in ***/
/***                            the DoRedundancy func.               ***/
/***  hho   1.6     07/22/07    Change ArrayName's type from char to ***/
/***                            const char in DoRedundancy func.     ***/
/***  hho   1.7     03/31/09    Add TWPDLBMFail function to enable   ***/
/***                            Testware send of BM name & NumFails. ***/
/***                            Add #include TWPDLGlobals.hxx &      ***/
/***                            TWPDLexterns.hxx.                    ***/
/***                            Update DoRedundancy function to add  ***/
/***                            TWDatalog and site variables.        ***/
/***  hho   1.8     04/21/09    Update to enable TW send only when   ***/
/***                            NumFails > 0.                        ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIRedundancy.cxx
//  Purpose: Source file for TIRedundancy
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIRedundancy.hxx"
#include "TIRedundancy.mid"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <expr.hxx>
#include "TIRedundancySupport.hxx"
#include "TWPDLGlobals.hxx"
#include "TWPDLexterns.hxx"

#define EVp_MAX_OBJECT_LIST     8192
#define NUMSORT 256
#define DEBUG 0
#define BUFSIZE 1024
 
/* These objects are global to Ev_exec.  They are declared elsewhere and externed for use here      */
/* they are called in the current execution (like C Static). Available in other u-flows if declared */
/* as extern there. */
extern evS_RedundancyContainer RedundancyInfo;
extern ev_VMBitMapArray ev_MemDescBitMaps;  /* This gets us our VM_Bitmaps */

static boolean IsGlobalBM = FALSE;

boolean TWPDLBMFail (const char * ArrayName, int NumFails, int site) {

 char ArrayNameVar[50] = "";
 char buf[50] = "";
 char Prefix[50] = "";
 char Suffix[50] = "";
 char BMName[50] = "";

 strcpy(buf, ArrayName); 
 if (strstr(buf,"Bmp_")) {
   strcpy(Prefix, strtok(buf,"_")); //Get pointers
   strcpy(BMName, strtok(NULL,"_"));
   strcpy(Suffix, strtok(NULL,"_"));
   sprintf(ArrayNameVar, "%s_%s", BMName, Suffix);
 }
 else sprintf(ArrayNameVar, "%s", ArrayName);  

 int rowindexoffset = (int) lastTWDataType;     /* Number of TWDataTypes in list, will point to row numbers of "OK" values */
 evc_Log ControlLog (TWPDLControlName, TRUE);   /* get a pointer to the control record             */
 TWPDLControlData = &ControlLog;
 evc_Log Log (TWPDLRecordName, TRUE);           /* get a pointer to the data record                */
 TWPDLData = &Log;

 //Log Testware Data
 if (TWPDLData->GetMaxColumnIndex() >= evLogDataValue) {  /* If columns are built, record is ready for use */
    if (atoi(EV_NS(TWPDLControlData->GetValue(evLogDataValue, TWMinimumData+rowindexoffset, site))) == 1) { /* OK to log */
      const char *Units = NULL; int N = 0;
      boolean r[32]; 
     
      r[N++] = LogData(TWPDLData, ArrayNameVar, NumFails, TWMinimumData, Units, site);
      
    } // end if
 } // end if 

 return TRUE;
 
}  // end TWPDLBMFail    

/* mem_num is the element number in the table below (favors redundancy or physical partitions)      */
/* BId is counts the number of bitmap containers (favors testing or logical partitions)             */
/* We have explicitly differentiate these indices to allow for multiple BId's to map into a         */
/* single mem_num, or vice-versa.  Need to make sure we carry this forward into any generic         */
/* redundancy/memoryDescriptor solution - SKPY                                                      */
 
 
 
int soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    //Typical approach: break soln down into slice/row/col.
    //Then rbuild it into soln the way you want the numbering.
    //int slice, row, col;
    switch (type) {
        case EVM_ColSoln: //Old Row soln
                solnout = soln;
                return (solnout);
        case EVM_RowSoln:
                solnout = soln;
                return (solnout);
    }
}

/********************************************************************************************/
/* The EV_MemoryBitMap object contains condensed array(s) of fails only in the x,y,d data space.
   The EV_MemoryBitMap class contains two arrays, SparseFails and RowColFails. Each
   array is composed of the EV_FlmyInfo union which can contain either a EV_SparseFail
   class or a EV_RowColFail class (depending on where it comes from). Each of these
   class definitions can be found in MemoryBitMap.hxx. The EV_SparseFail class represents
   a single point in a three demensional array (X address, Y address, and Data bits). The
   EV_RowColFail class represents an array of fails on one of the addresses for a specific
   data bit.

   The v_VMBitMap class contains virtual mem bitmap(s) consisting of an xaxis centric array of bits
   (actually 32 bit ints), and a yaxis centric array of bits.   Each bit can be a pass or a fail.
   The v_VMBitMap is created here from the EV_MemoryBitMap passed in (via EV_BitMapContainer),
   by first setting all bits in the v_VMBitMap to pass (VMB.Reset ().  Then we run through the
   SparseFail fail array, translate each fail from x,y,d space to row, col space and inject the
   fails (using VMB.AddFail) into the  xaxis and yaxis bitmaps.  */
/********************************************************************************************/


static EV_RepResult DoRedundancy (int32 mem_num, ev_MemCacheSite &VMB, 
	evS_VMRedContSite &RDC, char * Fname, const char * ArrayName, int32 bmid, 
    boolean Datalog, boolean TWDatalog, int site)
{

    EV_RepResult ret = EV_Error;                     

    /*store the bitmap name in the redundancy configuration.  This is */
    /*useful for the later post processing of Redundancy solutions. */
    RDC.SetBitmapName(ArrayName);         

    /*since VMB is a constant,  get a version of the translated bitmap that */
    /*we can mess with.  Data bit = 0 for flat physical bitmaps.            */
    ev_MemCacheSite *PhysicalBitmap = VMB.GetPhysicalData();
    ev_MemCacheData *FailData;   
    
    if (PhysicalBitmap != NULL)
        FailData = PhysicalBitmap->GetWorkingData(0);   
    else if (IsGlobalBM == TRUE)
        FailData = VMB.GetWorkingData(0);
    else {
        printf("ERROR - Couldn't find the physical portion of your bitmap. Need a physical or global bitmap for redundancy.");
        return EV_Error;
    }

    if (mem_num >= 0) {
         if (FailData == NULL) {
              printf("ERROR - DoRedundancy: couldn't get a working copy of fail data\n");
              return EV_Error;
         }
         /*If RDC is already configured, and confige file has not has not been changed since */
         /*The last configuration, RDC.ReadRedunFile() will ZapSolns and kick back out immediately.*/
         int reslt;
         reslt = RDC.ReadRedunFile(Fname, bmid);

         if (reslt == -1) {
              printf("ERROR - Couldn't open Redundancy File");
              return EV_Error;
         }
         if (reslt==1)
              if (Datalog) fprintf(stdout," ------- LOADED Redundancy Configuration File\n\n");
         if (reslt==2)
              if (DEBUG) fprintf(stdout," OK_AS_IS. Redundancy Configuration File not loaded\n\n");


         /* Let's get started....  The name of the game is to bug out as    */
         /* SOON as we learn we can't repair.                               */
         int numfails = FailData->NumFails();
         if (Datalog) fprintf (stdout,"%s: Failing bits =  %d    ->",  ArrayName , numfails);

         if ((numfails > 0) && (TWDatalog))
            TWPDLBMFail(ArrayName, numfails, site);
	
         if (numfails == 0 )                                 /*Sanity Check */
              return EV_Nominal;

         /* If there's more failing bits than repairable bits, bug out NOW! */
         if (numfails > RDC.GetMaxRepableFails())
              return EV_NonRepairable;

         /* *********************************************************** */
         /* *********************************************************** */
         /* For every slice, do must_cols(), must_rows(), and bitrep()  */
         /* *********************************************************** */
         /* *********************************************************** */

         int32 xstart, xstop, ystart, ystop, elem;
         int32 NumSlices = RDC.GetNumSlices();
         for (int slice = 0; slice < NumSlices; slice ++) {

              /* Create a smaller, temporary Physical bitmap, on the slice scale   */
              ev_MemCacheData SliceFails;
              RDC.GetSize(slice,xstart,xstop,ystart,ystop);
              numfails = ev_ImageFailsBySlice (*FailData, SliceFails, 
		                 ((xstop-xstart)+1), xstart, ystart, xstop, ystop);

              if (numfails == 0) {                              /*nominal Slice*/ 
                RDC.SetResult(slice,EV_Nominal);
                continue;                                       /* Continue looping through slices */
              }

	  
              /* Bug out if too many bits to repair slice */
              if (numfails >  RDC.GetMaxRepFailsPerSlice() ) {
                RDC.SetResult(slice,EV_NonRepairable);          /*Set Slice result */
                RDC.SetResult(EV_NonRepairable);                /*Set Array Result */
                RDC.ZapSolns();
                return EV_NonRepairable;
              }

              int RedNotRun = 0;
              /* ****************************************** */
              /* ***********   Do Must_Cols   ************* */
              /* ****************************************** */
	   
              ret = RDC.DoMustCols(slice, SliceFails);   
              if (ret == EV_Unknown) RedNotRun++;
              else if ( ret != EV_Repairable ) {                /*IE ret = EV_Nominal, EV_NonRepairable, or EV_Error */
                RDC.SetResult(slice,ret);                       /*Set Slice result */
                RDC.SetResult(ret);                             /*Set Array Result */
                RDC.ZapSolns();
                return ret;
              } 
	     

              /* ****************************************** */
              /* ***********   Do Must_Rows   ************* */
              /* ****************************************** */
	   
              ret = RDC.DoMustRows(slice, SliceFails);
              if (ret == EV_Unknown) RedNotRun++;
              else if ( ret != EV_Repairable ) {                /*IE ret = EV_Nominal, EV_NonRepairable, or EV_Error */
                RDC.SetResult(slice,ret);                       /*Set Slice result */
                RDC.SetResult(ret);                             /*Set Array Result */
                RDC.ZapSolns();
                return ret;
              } 
 
              /* ****************************************** */
              /* ***********   Do Bit_rep     ************* */
              /* ****************************************** */
 
              ret = RDC.DoBitRep(slice, SliceFails);
              if (ret == EV_Unknown) RedNotRun++;
              else if ( ret != EV_Repairable ) {                /*IE ret = EV_Nominal, EV_NonRepairable, or EV_Error */
                RDC.SetResult(slice,ret);                       /*Set Slice result */
                RDC.SetResult(ret);                             /*Set Array Result */
                RDC.ZapSolns();
                return ret;
              } 

              /* Now we've repaired the slice and removed all the fails which we get for free with the */
              /* repair.  Now check to see if we have any failing bits.  If any bug out, we can't repair*/
              /* them.  If no more fails, yipee!  repairable slice, set the slice to repairable and do it */
              /* all over again for the next slice */

              EV_SortFailRec Info[2]; 
              for (int xx = 0; xx <= (2); xx ++) Info[xx].Init();
              numfails = SliceFails.SortFailures(EVM_NoSort, Info, 1,0);
              if (RedNotRun > 2) {
                RDC.SetResult(slice,EV_Unknown);        /*Set Slice result */
                RDC.SetResult(EV_Unknown);              /*Set Array Result */
                RDC.ZapSolns();
                return EV_Unknown;
              } 
              else if (numfails > 0) {
                RDC.SetResult(slice,EV_NonRepairable);  /*Set Slice result */
                RDC.SetResult(EV_NonRepairable);        /*Set Array Result */
                RDC.ZapSolns();
                return EV_NonRepairable;
              } 
              else if (numfails < 0) {
                RDC.SetResult(slice,EV_Error);          /*Set Slice result */
                RDC.SetResult(EV_Error);                /*Set Array Result */
                RDC.ZapSolns();
                return EV_Error;
              } 
              else {
                RDC.SetResult(slice,EV_Repairable);     /*Set Slice result */
              }

         } /* For each slice */

         /*If we made it this far, good chance this array is repairable.         */
         /*If so, we set the array level variables: build array level solns from */
         /*the slice level solutions.  Translate these solutions into chip level */
         /*coordinates for the laser.  Finally, double check for sure that this  */
         /*array is repairable, and set the array level repairable flag          */

         int NumSolns = RDC.BuildSolutions();

         for (int soln = 0; soln < NumSolns; soln++) {
              int32 returnsol = 0; EV_RedunSolType Type; int32 Value;
              RDC.GetSoln(soln, Type, Value);
              elem = soln_translate(Type, Value, returnsol);
              if (!(RDC.SetSoln(soln, Type, returnsol))) {
                printf("ERROR - DoRedundancy: Couldn't write array level solution");
                return EV_Error;
              }
         }

         /* OK so I'm a bit cautious... Double check each slice is repable, or nominal*/
         int32 still_repable = 1;
         for (int ii = 0 ; (ii < RDC.GetNumSlices()) && (still_repable); ii++) {
              if (!((RDC.GetResult(ii) == EV_Nominal) || (RDC.GetResult(ii) == EV_Repairable)))
                still_repable = 0;
         }

         if (still_repable) {
              ret =  EV_Repairable;
	          RDC.SetResult(EV_Repairable); 
         }
    }/* if mem_num > 0 */
    return ret;
} /* DoRedundancy */



//------------------------------------------------------------------------------
ev_multi_int32 TIRedundancy::Execute( void )
{  
	
    ev_multi_int32 ret;

    /* Memory_bitmap is passed in  as a  data member of class Redundancy.  We upcast it   */
    /* to an local EV_BitMapContainer called BMC. first thing we do is get the mem_number */
    /* based on a lookup of the object name as specified in the flow.			          */

    EV_BitMapContainer *BMC = (EV_BitMapContainer *) Memory_Bitmap;

    if (BMC != NULL) {                           
      int BId = BMC -> MemoryId ();                   
      if (BId >= 0) {
         if (DEBUG) {
              printf("****************************************************\n");
              printf("Redundancy called = %s\n",BMC -> GetFullName ());
              printf("****************************************************\n");
         }

         IsGlobalBM = BMC -> IsGlobalBitMap();
         
         /*Get a pointer to the virtual memory bitmap (ev_VMBitMap) fot this BId */
         /*Do the same for the Redundancy Container (contains redundancy         */
         /*configurations for the array).                                        */
         int num_sites = EV_CURTP -> GetActiveSites ().GetMaxSite ();
         ev_VMBitMap &VMB = ev_MemDescBitMaps[BId];
         evS_VMRedContArray &RDC = RedundancyInfo[BId]; 

         /* Multi-site support: Get site level objects for each of VMB, BMC, and RDC */
         ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
         for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) { 
              ev_MemCacheSite *SiteData = VMB.GetSiteData(site -1);
              evS_VMRedContSite &SiteRedunInfo = RDC[site -1];        

              /* ********************************************* */
              /* **** Call The DoRedundancy function above *** */
              /* ********************************************* */
              EV_RepResult result = EV_Error;
              if (SiteData != NULL && &SiteRedunInfo !=NULL) 
                result = DoRedundancy (BId, *SiteData, SiteRedunInfo, RedundancyFile, 
                         BMC -> GetFullName (), BId, Datalog, TWDatalog, site);

              /* Process the results and print to DataViewer. Data will persist */
              /* in RedundancyInfo, since it's a global to the Ev_exec. It will */
              /* be cleared at next program execution. Declare RedundancyInfo   */ 
              /* as an extern if you wish to pull this data anytime after       */
              /* redundancy is executed here.                                   */

              int32  SliceColDim,  SliceRowDim; 
              SiteRedunInfo.GetSliceDim(SliceColDim, SliceRowDim);

              if (DEBUG) printf("Redundancy for site[%d] returned a verdict of: ",site);

              EV_RedunSolType type; int32 value;

              //Set the value properly for Bit53 and Bit54 of DieID
              SiteRedunInfo.SetResult(result);
              
              switch(result) {
                    case EV_Nominal:            if (Datalog) printf("NOMINAL\n");
                                                ret[site] = (tm_rslt) PASS;
                                                break;
                    case EV_NonRepairable:      if (Datalog) printf("NOT REPAIRABLE\n\n");
                                                ret[site] = (tm_rslt) FAIL;
                                                break;
                    case EV_Error:              if (Datalog) printf("ERROR During Redundancy Execution\n\n");
                                                ret[site] = (tm_rslt) PARAM_FAIL;
                                                break;
                    case EV_Repairable:         if (Datalog) printf("REPAIRABLE\n");
                                                ret[site] = (tm_rslt) REPAIRABLE;
                                                for (int xx = 0; xx < SiteRedunInfo.Largest_assigned(); xx++) {
                                                   SiteRedunInfo.GetSoln(xx,type,value);

                                                   if (type==EVM_RowSoln) {
                                                        if (Datalog) printf ("Soln[%d] => Repair Row %d in %s\n", xx,
                                                        value, BMC -> GetFullName ());
                                                   } else {
                                                        if (Datalog) printf ("Soln[%d] => Repair Col %d in %s\n", xx,
                                                        value, BMC -> GetFullName ());
                                                   }
                                                }
                                                break;
              }  // end switch
              if (Datalog) printf("\n");
         }  // end for Site
      }  // end if BId
    }  // end if BMC
    return ret;

} // TIRedundancy::Execute */

//------------------------------------------------------------------------------
void TIRedundancy::StartUp( void )
{ } // TIRedundancy::StartUp */

//------------------------------------------------------------------------------
boolean TIRedundancy::ParamCheck( void )
{
    if  (Memory_Bitmap == NULL) {
      return (boolean) FALSE;
    }
    return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TIRedundancy::ParamCheck */

//------------------------------------------------------------------------------
void TIRedundancy::Reset( void )
{ } // TIRedundancy::Reset */

//------------------------------------------------------------------------------
const char* TIRedundancy::CompileDate( void )
{
    return( __DATE__ " " __TIME__ );
} // TIRedundancy::CompileDate */

