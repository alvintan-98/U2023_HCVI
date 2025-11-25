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
// * SivaP       4/10/2002       Swapped X and Y in Do Transfer
//******************************************************************************
//
//  Module : AccumFails.cxx
//  Purpose: Source file for AccumFails
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "AccumFails.hxx"
#include "AccumFails.mid"
#include <tr_typedefs.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <expr.hxx>
#include "RedundancySupport.hxx"
#include <MemoryBitMap.hxx>

#define DEBUG 0
#define DEBUG2 0
#define SIMULATE_FAILS 0
#define BUFSIZE 1024
#define MAXMEMS 10

extern int FindMem(const char *name);
extern ev_VMBitMapArray ev_MemDescBitMaps;  /* This gets us our VM_Bitmaps */

tm_rslt DoTransfer (ev_MemCacheSite &SBM, ev_MemCacheSite &TBM)
{
    int numtransbits = 0;
        if (SBM.NumberFails () > 0) {                                          
            int row = 0;
            int col = 0;


	     /* Gather all the SparseFails into an EV_FlmyInfo array called Arr,   */
	     /* translate them from X,Y,D space to Row,Col space and add them      */
	     /* to VMB.  SparseFails are fails that haven't been recognized as a   */
	     /* full row or col							   */
	    //SBM.ProcessFails ();
            const EV_VMFlmyInfoArray Arr = SBM.GetSparseFails ();    
            int num_sparse = Arr.LargestDefined ();
            if (num_sparse >= 0) {
                for (int ii = 0; ii <= num_sparse; ii++) {               
		     int xval = Arr[ii].SparseFail.GetXAddr ();
		     int yval = Arr[ii].SparseFail.GetYAddr ();
		     int dval = Arr[ii].SparseFail.GetData ();
		     TBM.AddFail (dval, xval, yval);
        	     if (DEBUG) fprintf (stdout,"Tranferring X = %d  Y = %d D = %d \n", xval,yval,dval);
		     numtransbits++;
		} /* for */
            } /*if num_sparse*/

	     /* Gather all the RowColFails into an EV_FlmyInfo array called Arr,   */
	     /* translate them from X,Y,D space to Row,Col space, and add them to  */
	     /* VMB. RowColFails are composed of stuck id (X or Y), stuck bit (A), */
	     /* from and to (B) */
            const EV_VMFlmyInfoArray Arr2 = SBM.GetRowColFails ();    
            int num_rowcol = Arr2.LargestDefined ();
            if (num_rowcol >= 0) {
                for (int ii = 0; ii <= num_rowcol; ii++) { 
                    int aval = Arr2[ii].RowColFail.GetAAddr ();		/* Get the Stuck (dead) row or col Address */
                    int dval = Arr2[ii].RowColFail.GetData ();   	/* Get the Data bit			   */
                    int start = Arr2[ii].RowColFail.GetBAddrFrom (); 	/* For partial row or column, get starting */
                    int end = Arr2[ii].RowColFail.GetBAddrTo ();         /* and ending address                      */
                    if (Arr2[ii].RowColFail.GetStatusA () == EV_XAddress) {
                        for (int zz = start; zz <= end; zz++) {
                                TBM.AddFail (dval, aval, zz);              /* order of row,col is important here*/
        	                if (DEBUG) fprintf (stdout,"Transfering X = %d  Y = %d D = %d \n", aval,zz,dval);
				numtransbits++;
			}
                    }
                    else {
                        for (int zz = start; zz <= end; zz++) {          
                                TBM.AddFail (dval,  zz, aval);             	/* order of row,col is important here*/
        	                if (DEBUG) fprintf (stdout,"Transfering Y = %d  Y = %d D = %d \n", zz,aval,dval);
				numtransbits++;
			}
                    }
               }
            }

            //TBM.ProcessFails ();
        } //numfails > 0
        if (DEBUG) fprintf (stdout,"DoTransfer() - Transfered %d bits.\n", numtransbits);
        return PASS;
}

//------------------------------------------------------------------------------
tm_rslt AccumFails::Execute( void )
{

 EV_BitMapContainer *BMCATarget = (EV_BitMapContainer *) TargetBitmap;
 EV_BitMapContainer *BMCASource = (EV_BitMapContainer *) SourceBitmap;

 boolean IsGlobalBM = BMCATarget->IsGlobalBitMap();

 if (DEBUG) printf("Target Bitmap name = %s\n",BMCATarget->GetFullName ());
 if (DEBUG) printf("Source Bitmap name = %s\n",BMCASource->GetFullName ());


 if ((BMCATarget != NULL)&&(BMCASource != NULL)) {

     int TargetBId = BMCATarget->MemoryId ();
     int SourceBId = BMCASource->MemoryId ();
     tm_rslt returnval;

     ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
     for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

	//get pointers to site level bitmaps and bug out if no work to be done
	EV_MemoryBitMap *EVSourceBitmap = (EV_MemoryBitMap *) BMCASource -> GetBitMap (site - 1);
        EV_MemoryBitMap *EVTargetBitmap = (EV_MemoryBitMap *) BMCATarget->GetBitMap(site-1);
	ev_VMBitMap &SiteSourceBitmap = ev_MemDescBitMaps[SourceBId]; //Magic...
	ev_VMBitMap &SiteTargetBitmap = ev_MemDescBitMaps[TargetBId]; //Magic...

        // Need to check if configured and configure if not... 
	int32 SrcSites,SrcData,SrcX,SrcY;
	int32 TrgSites,TrgData,TrgX,TrgY;
        SiteSourceBitmap.GetConfig(SrcSites,SrcData,SrcX,SrcY);
        SiteTargetBitmap.GetConfig(TrgSites,TrgData,TrgX,TrgY);

	//If this not a global bitmap, check bitmaps and configure if needed
	if (!IsGlobalBM) {
   	  if (SrcX==0 && SrcY==0) {
	     EV_ASSERT0(0,"ERROR - AccumFails(): Your source had an un-configured physical bitmap. \
			  Can't copy any physical fails.  Aborting...");
	  }
	  if (TrgX==0 && TrgY==0) {
             SiteTargetBitmap.Config(SrcSites, SrcData, SrcX, SrcY);
             SiteTargetBitmap.GetConfig(TrgSites,TrgData,TrgX,TrgY);
             if (DEBUG) printf ("Configured Target Bitmap -> numsites = %d xsize = %d, ysize = %d, numd = %d\n",
               TrgSites,TrgData,TrgX,TrgY);
          }
	} //Not Global Bitmap

	
	
        //So now this should be configured. Get the Physical Bitmaps
	ev_MemCacheSite *NewFails = SiteTargetBitmap.GetSiteData(site -1);
	ev_MemCacheSite *OldFails = SiteSourceBitmap.GetSiteData(site -1);
	ev_MemCacheSite *TargetPhysicalBitmap = NewFails->GetPhysicalData();
	ev_MemCacheSite *SourcePhysicalBitmap = OldFails->GetPhysicalData();

   	//If User Asked us to clear out the old bitmap, do so here
   	if ( ClearTargetBitmap ) {
		NewFails -> Reset();
	        TargetPhysicalBitmap -> Reset();
	}
        
        if ((NewFails == NULL)||(OldFails == NULL)) {
	    fprintf (stdout, "AccumFails::Execute - WARNING One or both of your bitmap arguments\n");
	    fprintf (stdout, "                      Came back with no data.  Make sure they both\n");	
	    fprintf (stdout, "                      are used in a Memtest column somewhere.    \n");	
	    fprintf (stdout, "                      no action taken.  Global Bitmaps           \n");	
	    continue;
	} else {
          if ((TargetPhysicalBitmap != NULL)&&(SourcePhysicalBitmap != NULL)) {
		int32 numfails = SourcePhysicalBitmap->NumberFails();
		if (numfails > 0) 
			returnval = DoTransfer (*SourcePhysicalBitmap , *TargetPhysicalBitmap);
     		printf("Source Bitmap: %s has %d Failing bits. Target Bitmap: %s now has %d Failing bits\n", 
     			BMCASource -> GetFullName (), SourcePhysicalBitmap->NumberFails (),BMCATarget->GetFullName (), 
     			TargetPhysicalBitmap->NumberFails());
	  } else {
		int32 numfails = OldFails->NumberFails();
		if (numfails > 0) 
			returnval = DoTransfer (*OldFails, *NewFails);
     		printf("Source Bitmap: %s has %d Failing bits. Target Bitmap: %s now has %d Failing bits\n", 
     			BMCASource -> GetFullName (), OldFails->NumberFails (),BMCATarget->GetFullName (), 
     			NewFails->NumberFails());
	  }
        }
	
   } //For each Site   

     
 } else {
    EV_ASSERT0(0,"CombineLogicalBitmaps::Execute - ERROR one or more of the Bitmaps passed in were invalid\n");
    return(( tm_rslt )3 ); //Return PARAM_FAIL 
 }
   return(( tm_rslt )1 ); //Return PASS 
} // AccumFails::Execute */

//------------------------------------------------------------------------------
void AccumFails::StartUp( void )
{
} // AccumFails::StartUp */

//------------------------------------------------------------------------------
boolean AccumFails::ParamCheck( void )
{
 if ((SourceBitmap == NULL)||(TargetBitmap == NULL)) {
   EV_ASSERT0(0,"CombineLogicalBitmaps::ParamCheck - ERROR Need to pass Valid bitmaps\n");
   return(( boolean )FALSE );  // default return; need to be replaced by programmer
 }
 ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
 for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
    EV_BitMapContainer *BMCATarget = (EV_BitMapContainer *) TargetBitmap;
    EV_MemoryBitMap *SiteTargetBitmap = (EV_MemoryBitMap *) BMCATarget->GetBitMap(site-1);
    SiteTargetBitmap->Reset();
 }
 return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // AccumFails::ParamCheck */

//------------------------------------------------------------------------------
void AccumFails::Reset( void )
{
} // AccumFails::Reset */

//------------------------------------------------------------------------------
const char* AccumFails::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // AccumFails::CompileDate */

