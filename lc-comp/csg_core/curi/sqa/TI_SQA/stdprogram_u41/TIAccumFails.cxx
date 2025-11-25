/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIAccumFails.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 10/21/04 22:16:14
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIAccumFails.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
  
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIAccumFails.cxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     10/21/04    First release of TIAccumFails        ***/
/***  hho   1.2     10/21/04    Remove ^M characters                 ***/
/***********************************************************************/

//******************************************************************************
// * This program is developed by Siva Paramanandam, LTX software engineer
// *
// * This routine is supported by enVision R11.1.x OS and later
// *
// * Module : TIAccumFails.cxx
// * Purpose: Microflow method to accummulate Fails.
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 
// *   
// * Revision History:
// * SivaP       1/19/2002     Created for TI By Siva Paramanandam. 
// * SivaP       4/10/2002     Swapped X and Y in Do Transfer
// * HongHo      10/21/04      First release of TIAccumFails
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIAccumFails.hxx"
#include "TIAccumFails.mid"
#include <tr_typedefs.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <expr.hxx>
#include "TIRedundancySupport.hxx"
#include <MemoryBitMap.hxx>

#define DEBUG 0
#define BIGBUFSIZE 4096

//These are global objects and functions in enVision. 
extern int FindMem(const char *name);
extern ev_VMBitMapArray ev_MemDescBitMaps;  /* This gets us our VM_Bitmaps */

//This is global to the EV_exec
char AccumFailsError[BIGBUFSIZE];

tm_rslt AccumFailsDoTransfer (ev_MemCacheSite &SBM, ev_MemCacheSite &TBM) {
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
   int ii;
   int zz;
   
   if (num_rowcol >= 0) {
      for (ii = 0; ii <= num_rowcol; ii++) { 
        int aval = Arr2[ii].RowColFail.GetAAddr ();		/* Get the Stuck (dead) row or col Address */
        int dval = Arr2[ii].RowColFail.GetData ();   	/* Get the Data bit			   */
        int start = Arr2[ii].RowColFail.GetBAddrFrom (); 	/* For partial row or column, get starting */
        int end = Arr2[ii].RowColFail.GetBAddrTo ();         /* and ending address                      */
        if (Arr2[ii].RowColFail.GetStatusA () == EV_XAddress) {
           for (zz = start; zz <= end; zz++) {
              TBM.AddFail (dval, aval, zz);              /* order of row,col is important here*/
              if (DEBUG) fprintf (stdout,"Transfering X = %d  Y = %d D = %d \n", aval,zz,dval);
              numtransbits++;
	       }
        } 
        else {
           for (zz = start; zz <= end; zz++) {          
              TBM.AddFail (dval,  zz, aval);             	/* order of row,col is important here*/
              if (DEBUG) fprintf (stdout,"Transfering Y = %d  Y = %d D = %d \n", zz,aval,dval);
	          numtransbits++;
	       } //for zz
        } // else
      } //for ii
   } //there are row_col fails

   TBM.ProcessFails ();
 } //numfails > 0
 if (DEBUG) fprintf (stdout,"AccumFailsDoTransfer() - Transfered %d bits.\n", numtransbits);
 return PASS;
}

//------------------------------------------------------------------------------
tm_rslt TIAccumFails::Execute( void ) {

 EV_BitMapContainer *BMCATarget = (EV_BitMapContainer *) TargetBitmap;
 EV_BitMapContainer *BMCASource = (EV_BitMapContainer *) SourceBitmap;

 boolean IsGlobalBM = BMCATarget->IsGlobalBitMap();


 //Ensure that the Target Bitmap has a memory descriptor and that it is prepared
 //to do logical to physical translation when we start adding fails. Global
 //bitmaps are already physical, and do not need a memory descriptor.

 if (!IsGlobalBM) {
   EV_MemoryDescriptor *mem_descr = (EV_MemoryDescriptor *) BMCATarget->GetDescriptor();
   if (mem_descr== NULL)  
       mem_descr = (EV_MemoryDescriptor *) BMCASource->GetDescriptor();
   if (mem_descr != NULL)  {
     mem_descr -> ExecPrep ();
     BMCATarget->SetDescriptor ((const EV_MemoryDescriptor *)mem_descr);
   }

 }

 if (DEBUG) printf("Target Bitmap name = %s\n",BMCATarget->GetFullName ());
 if (DEBUG) printf("Source Bitmap name = %s\n",BMCASource->GetFullName ());

 tm_rslt returnval = (tm_rslt)FAIL; //preset to fail

 if ((BMCATarget != NULL)&&(BMCASource != NULL)) {

   int TargetBId = BMCATarget->MemoryId ();
   int SourceBId = BMCASource->MemoryId ();

   ev_VMBitMap &SiteSourceBitmap = ev_MemDescBitMaps[SourceBId]; //Magic...
   ev_VMBitMap &SiteTargetBitmap = ev_MemDescBitMaps[TargetBId]; //Magic...

   // Need configure the bitmaps the same.                
   int32 SrcSites,SrcData,SrcX,SrcY;
   SiteSourceBitmap.GetConfig(SrcSites,SrcData,SrcX,SrcY);

   SiteTargetBitmap.Config(SrcSites,*BMCATarget,SrcData);

   int32 TrgSites,TrgData,TrgX,TrgY;
   SiteTargetBitmap.GetConfig(TrgSites,TrgData,TrgX,TrgY);

   if ((TrgSites != SrcSites)|| (TrgData != SrcData) || (TrgX != SrcX) || (TrgY != SrcY)) {
       sprintf(AccumFailsError,"TIAccumFails::Execute - ERROR Target and Source bitmaps could not be configured the same\n");
       EVm_error(AccumFailsError, __FILE__, __LINE__);
       return( tm_rslt ) PARAM_FAIL ;
   }

   //Loop through the sites.
   ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
   for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

     //by now everything should be configured. Get the actual Bitmap data
     ev_MemCacheSite *NewFails = SiteTargetBitmap.GetSiteData(site -1);
     ev_MemCacheSite *OldFails = SiteSourceBitmap.GetSiteData(site -1);
     ev_MemCacheSite *TargetPhysicalBitmap = NewFails->GetPhysicalData();
     ev_MemCacheSite *SourcePhysicalBitmap = OldFails->GetPhysicalData();

     //If User Asked us to clear out the new bitmap before accumulating fails, do so here
     if ( ClearTargetBitmap ) {
	    NewFails -> Reset();
        TargetPhysicalBitmap -> Reset();
     }
    
     //If the physical bitmap data does not exist, must be a global bitmap.    
     if ((NewFails == NULL)||(OldFails == NULL)) {
       sprintf(AccumFailsError,"TIAccumFails::Execute - ERROR one or more of the Bitmaps passed in was unconfiguredfor site %d\n",site);
       EVm_error(AccumFailsError, __FILE__, __LINE__);
       return( tm_rslt ) PARAM_FAIL ;
     } 
     else {
	   int32 numfails = OldFails->NumberFails();
	   if (numfails > 0) { 
	       returnval = AccumFailsDoTransfer (*OldFails, *NewFails);
           if(!IsGlobalBM)  AccumFailsDoTransfer (*SourcePhysicalBitmap , *TargetPhysicalBitmap);
       }
       printf("Source Bitmap: %s has %d Failing bits. Target Bitmap: %s now has %d Failing bits\n", 
       BMCASource -> GetFullName (), OldFails->NumberFails (),BMCATarget->GetFullName (), 
       NewFails->NumberFails());
     }

     BMCATarget->GenBitMap(SiteTargetBitmap);	

   } //For each Site   

 } 
 else {
     sprintf(AccumFailsError,"CombineLogicalBitmaps::Execute - ERROR one or more of the Bitmaps passed in were invalid\n");
     EVm_error(AccumFailsError, __FILE__, __LINE__);
     return( tm_rslt ) PARAM_FAIL ;
 }

 return( tm_rslt ) returnval ;
} // TIAccumFails::Execute */

//------------------------------------------------------------------------------
void TIAccumFails::StartUp( void )
{ } // TIAccumFails::StartUp */

//------------------------------------------------------------------------------
boolean TIAccumFails::ParamCheck( void ) {
 if ((SourceBitmap == NULL)||(TargetBitmap == NULL)) {
   sprintf(AccumFailsError,"CombineLogicalBitmaps::ParamCheck - ERROR Need to pass Valid bitmaps\n");
   EVm_error(AccumFailsError, __FILE__, __LINE__);
   return(( boolean )FALSE );  // default return; need to be replaced by programmer
 }
 ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
 EV_BitMapContainer *BMCATarget = (EV_BitMapContainer *) TargetBitmap;
 for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
    EV_MemoryBitMap *SiteTargetBitmap = (EV_MemoryBitMap *) BMCATarget->GetBitMap(site-1);
    SiteTargetBitmap->Reset();
 }
 return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TIAccumFails::ParamCheck */

//------------------------------------------------------------------------------
void TIAccumFails::Reset( void )
{ } // TIAccumFails::Reset */

//------------------------------------------------------------------------------
const char* TIAccumFails::CompileDate( void ) {
   return( __DATE__ " " __TIME__ );
} // TIAccumFails::CompileDate */

