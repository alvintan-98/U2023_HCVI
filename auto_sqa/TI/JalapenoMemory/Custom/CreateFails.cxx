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
//  Module : CreateFails.cxx
//  Purpose: Source file for CreateFails
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "CreateFails.hxx"
#include "CreateFails.mid"
#include <tr_typedefs.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <expr.hxx>
#include "RedundancySupport.hxx"
#include <MemoryBitMap.hxx>

#define DEBUG 1
#define DEBUG2 0
#define SIMULATE_FAILS 0
#define BUFSIZE 1024
#define MAXMEMS 10

extern int FindMem(const char *name);
extern ev_VMBitMapArray ev_MemDescBitMaps;  /* This gets us our VM_Bitmaps */

tm_rslt create_fails (ev_VMBitMap &TBM, int32 site, int32 numdata, int32 numx, int32 numy, int32 SparseFailDiv)
{
        if (DEBUG) fprintf (stdout,"create_fails() - filling up an array configured as : \
	    x=%d y=%d d=%d bits.\n",numx,numy,numdata);
            int numtransbits = 0;
	    int32 maxx = 0x01 << numx;
	    int32 maxy = 0x01 << numy;

		
            for (int dd = 0; dd < numdata; dd++) {               
              for (int ii = 0; ii < maxx; ii+=SparseFailDiv) {               
	        int start = (ii & ((SparseFailDiv*2)-1)) ? 0 : 1; 
                for (int jj = start; jj < maxy; jj+=2) {               
		     //int xval = ii; int yval = jj; int dval = dd;
	   	     TBM.AddFail (site, dd, ii, jj);
        	     if (DEBUG2) fprintf (stdout,"adding X = %d  Y = %d D = %d \n", ii,jj,dd);
		     numtransbits++;
		} /* for jj*/
	      } /* for ii*/
	    }
            TBM.ProcessFails ();
        if (DEBUG) fprintf (stdout,"create_fails() - Transfered %d bits.\n", numtransbits);
        return PASS;
}

tm_rslt create_random_fails (ev_VMBitMap &TBM, int32 site, int32 numdata, int32 numx, int32 numy, int32 failstoinject, int32 seed)
{
        if (DEBUG) fprintf (stdout,"create_random_fails() - filling up an array configured as : \
	    x=%d y=%d d=%d bits.\n",numx,numy,numdata);
            int numtransbits = 0;
	    int32 maxx = 0x01 << numx;
	    int32 maxy = 0x01 << numy;
	    int32 xval = 0, yval = 0, dval = 0;
	    float randval = 0.0;

	    if (seed > 1) {
		randval = drand48(); 
		int32 range = (maxx * maxy * numdata) - seed;
		float inc_float = (float) range * randval;
		int32 increment = (int32) inc_float;
		failstoinject = seed + increment; 
		if (DEBUG) printf("Calculated Random number of fails to inject = %d\n",failstoinject);
	    }

                for (int jj = 0; jj < failstoinject + 1; jj++) {               
		     randval = drand48(); 
		     //randval = ( (float) rand() /32768); 
		     dval = (int32) (randval * numdata);
		     randval = drand48(); 
		     //randval = ( (float) rand() /32768); 
		     yval = (int32) (randval * maxy);
		     randval = drand48(); 
		     //randval = ( (float) rand() /32768); 
		     xval = (int32) (randval * maxx);
		     
	   	     TBM.AddFail (site, dval, xval, yval);
        	     if (DEBUG2) fprintf (stdout,"adding X = %d  Y = %d D = %d \n", xval,yval,dval);
        	     if ((dval > numdata) || (xval > maxx) || (yval > maxy)) 
			 	fprintf (stdout,"WARNING: X = %d  Y = %d D = %d out of range\n", xval,yval,dval);
		     numtransbits++;
	    	}
            TBM.ProcessFails ();
        if (DEBUG) fprintf (stdout,"create_random_fails() - Transfered %d bits.\n", numtransbits);
        return PASS;
}
//------------------------------------------------------------------------------
tm_rslt CreateFails::Execute( void )
{

 EV_BitMapContainer *BMCATarget = (EV_BitMapContainer *) TargetBitmap;

 if (DEBUG) printf("Target Bitmap name = %s\n",BMCATarget->GetFullName ());
 if (BMCATarget != NULL) {

     //If this is a Global Bitmap, bug out.
     boolean IsGlobalBM = BMCATarget->IsGlobalBitMap();
     if (IsGlobalBM) {
          EV_ASSERT0(0,"ERROR - CreateFails(): Create Fails doesn't support Global Bitmaps. \
		 Aborting...");
     }
	
     int numrow, numcol, numdata, nsites;

     const evM_AddressPack &Pack = BMCATarget->GetPackInfo();
     evM_RowColPack phy = Pack.GetRowCol ();
     EV_MemoryDescriptor *mem_descr = (EV_MemoryDescriptor *) BMCATarget->GetDescriptor();
     mem_descr -> ExecPrep ();
     BMCATarget->SetDescriptor ((const EV_MemoryDescriptor *)mem_descr);
    

     if (&phy == NULL) 	{
          EV_ASSERT0(0,"ERROR - CreateFails(): Couldn't get configuration info out of your bitmap\n");
     }
     numrow = phy.GetNumR ();
     numcol = phy.GetNumC ();
     numdata = 64;
	

     int TargetBId = BMCATarget->MemoryId ();
     tm_rslt returnval;


     ev_VMBitMap &SiteTargetBitmap = ev_MemDescBitMaps[TargetBId]; 
     nsites = EV_CURTP -> GetLoadedSites ().GetMaxSite ();     
     SiteTargetBitmap.Config(nsites,*BMCATarget,numdata);

     ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());

   for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

     //get pointers to site level bitmaps 

     //SiteTargetBitmap.Config(nsites,Pack);

     //Verify that it got configured
     int32 TrgSites,TrgData,TrgX,TrgY;
     SiteTargetBitmap.GetConfig(TrgSites,TrgData,TrgX,TrgY);

     //So that we can get number of fails
     ev_MemCacheSite *TargetLogicalBitmap = SiteTargetBitmap.GetSiteData(site -1);
     ev_MemCacheSite *TargetPhysicalBitmap = TargetLogicalBitmap->GetPhysicalData();

     //If this Bitmap is not configured, then bug out.  
     //already allocated memory.
     if (TrgX==0 && TrgY==0) {
          EV_ASSERT0(0,"ERROR - CreateFails(): Couldn't configure your bitmap.\n"); 
     }
     
     //Clear out any existing Failures   
     SiteTargetBitmap.Reset ();
     returnval = create_random_fails (SiteTargetBitmap,site-1,TrgData,TrgX,TrgY,NumFailsToInject,RandomNumberSeed);
     printf("Target Bitmap: %s now has %d bits in the logical bitmap \n",
                        BMCATarget->GetFullName (), TargetLogicalBitmap->NumberFails());

     BMCATarget->GenBitMap(SiteTargetBitmap);
		
   } //For each Site   
 } else {
    EV_ASSERT0(0,"CombineLogicalBitmaps::Execute - ERROR one or more of the Bitmaps passed in were invalid\n");
    return(( tm_rslt )3 ); //Return PARAM_FAIL 
 }
   return(( tm_rslt )1 ); //Return PASS 
} // CreateFails::Execute */

//------------------------------------------------------------------------------
void CreateFails::StartUp( void )
{
} // CreateFails::StartUp */

//------------------------------------------------------------------------------
boolean CreateFails::ParamCheck( void )
{
 if (TargetBitmap == NULL) {
   EV_ASSERT0(0,"CombineLogicalBitmaps::ParamCheck - ERROR Need to pass Valid bitmaps\n");
   return(( boolean )FALSE );  // default return; need to be replaced by programmer
 }
 ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
 //for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
 //   EV_BitMapContainer *BMCATarget = (EV_BitMapContainer *) TargetBitmap;
 //   EV_MemoryBitMap *SiteTargetBitmap = (EV_MemoryBitMap *) BMCATarget->GetBitMap(site-1);
 //   SiteTargetBitmap->Reset();
 // }
 return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // CreateFails::ParamCheck */

//------------------------------------------------------------------------------
void CreateFails::Reset( void )
{
} // CreateFails::Reset */

//------------------------------------------------------------------------------
const char* CreateFails::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // CreateFails::CompileDate */

