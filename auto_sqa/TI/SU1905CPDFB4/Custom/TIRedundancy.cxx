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
// * SivaP       3/02/2002       Added capability to uses regular or global physical maps.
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
#include "RedundancySupport.hxx"

#define EVp_MAX_OBJECT_LIST     8192
#define NUMSORT 256
#define DEBUG 0
#define BUFSIZE 1024
 
int ColNotRepairable = 0;
int RowNotRepairable = 0;

/* These objects are global to Ev_exec.  They are Available every time this u-flow event*/
/*is called in the current execution (like C Static). Available in other u-flows if declared */
/*as extern there. */
//evS_RedundancyContainer RedundancyInfo;
evS_RedundancyContainer RedundancyInfo;

/* mem_num is the element number in the table below (favors redundancy or physical partitions) */
/* BId is counts the number of bitmap containers (favors testing or logical partitions) */
/* We have explicitly differentiate these indices to allow for multiple BId's to map into a */
/* single mem_num, or vice-versa.  Need to make sure we carry this forward into any generic */
/* redundancy/memoryDescriptor solution - SKPY                                              */
 
 
 
int soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int slice, row, col, tmpslice;
    switch (type) {
        case EVM_ColSoln: //Old Row soln
                solnout = soln;
                return (solnout);
                break;
        case EVM_RowSoln:
                solnout = soln;
                return (solnout);
                break;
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
	evS_VMRedContSite &RDC, char * Fname, char * ArrayName)
{
     /*store the bitmap name in the redundancy configuration.  This is */
     /*useful for the later post processing of Redundancy solutions. */
     
    ColNotRepairable =0;
    RowNotRepairable =0;
    
    RDC.SetBitmapName(ArrayName);

     /*since VMB is a constant,  get a version of the translated bitmap that */
     /*we can mess with.  Data bit = 0 for flat physical bitmaps.            */
    ev_MemCacheSite *PhysicalBitmap = VMB.GetPhysicalData();
    int32 EvenOdd_Repair = 1;
    ev_MemCacheData *FailData;
    if (PhysicalBitmap != NULL) 
    	FailData = PhysicalBitmap->GetWorkingData(0);  
    else 
    	FailData = VMB.GetWorkingData(0);  

    EV_RepResult ret = EV_Error ;                     
    if (mem_num >= 0) {
        if (FailData == NULL) {
                printf("ERROR - DoRedundancy: couldn't get a working copy of fail data\n");
                return EV_Error;
        }
        /*If RDC is already configured, and confige file has not has not been changed since */
        /*The last configuration, RDC.ReadRedunFile() will ZapSolns and kick back out immediately.*/
        int reslt;
        reslt = RDC.ReadRedunFile(Fname);
        if (reslt == -1) {
              printf("ERROR - Couldn't open Redundancy File");
              return EV_Error;
        }
        if (reslt==1)
            fprintf(stdout," ------- LOADED Redundancy Configuration File\n");

//        if (reslt==2)
//            if (DEBUG) fprintf(stdout," OK_AS_IS. Redundancy Configuration File not loaded\n");


         /*Let's get started....  The name of the game is to bug out as */
	 /* SOON as we learn we can't repair.				*/
        int numfails = FailData->NumFails();
	fprintf (stdout,"%s: Failing bits =  %d \n",  ArrayName , numfails);
     /* This is only needed in KFAB  - Siva P 09/25/01*/
     /*	char ExprToSend[BUFSIZE];
	char ExprToRecieve[BUFSIZE];
	double result;

	sprintf(ExprToSend,"%d->bitcnt_%s",numfails, ArrayName);
	
	if (!(InstantExpr((const char *)ExprToSend,EXPR_INTEGER,result,ExprToRecieve,BUFSIZE)))
                 printf("****WARNING: bitcount could not be updated for this array \n"); */

	
        if (numfails == 0 )                             /*Sanity Check */
                return EV_Nominal;

         /* If there's more failing bits than repairable bits, bug out NOW! */
        if (numfails > RDC.GetMaxRepableFails() )
                return EV_NonRepairable;

	 /* *********************************************************** */
	 /* *********************************************************** */
         /* For every slice, do must_cols(), must_rows(), and bitrep()  */
	 /* *********************************************************** */
	 /* *********************************************************** */
	//boolean BuiltAxis = FailData->BuildOtherAxis();

        int32 xstart, xstop, ystart, ystop, elem, fails, assign;
	int32 NumSlices = RDC.GetNumSlices();
	int32 NumXSlices = RDC.Getnumxslices();   // Add in 12-10 for missing colSol fix
	
        for (int slice = 0; slice < NumSlices; slice ++) {

             /* Create a smaller, temporary Physical bitmap, */
             /* on the slice scale                           */
           ev_MemCacheData SliceFails;
           RDC.GetSize(slice,xstart,xstop,ystart,ystop);

	   // Add in 12-10 for missing colSol fix
           numfails = ev_ImageFailsBySlice (*FailData, SliceFails, 
		(((xstop-xstart)+1)*NumXSlices), xstart, ystart, xstop, ystop);
//           numfails = ev_ImageFailsBySlice (*FailData, SliceFails, 
//		((xstop-xstart)+1), xstart, ystart, xstop, ystop);





	   if (numfails == 0) { /*nominal Slice*/
	   	RDC.SetResult(slice,EV_Nominal);
		continue; /* Continue looping through slices */
	   }

	  
           /* Bug out if too many bits to repair slice      */
           if (numfails >  RDC.GetMaxRepFailsPerSlice() ) {
                RDC.SetResult(slice,EV_NonRepairable);  /*Set Slice result */
                RDC.SetResult(EV_NonRepairable);         /*Set Array Result */
                RDC.ZapSolns();
                //if (BuiltAxis) FailData->CondenseOtherAxis(); 		
                return EV_NonRepairable;
	   }

	   int RedNotRun = 0;
	   /* ****************************************** */
	   /* ***********   Do Must_Cols   ************* */
	   /* ****************************************** */
	   
	   ret = RDC.DoMustCols(slice, SliceFails);
	   
           if (ret == EV_Unknown) RedNotRun++;
	   else if ( ret != EV_Repairable ) { /*IE ret = EV_Nominal, EV_NonRepairable, or EV_Error */
	     RDC.SetResult(slice,ret);  /*Set Slice result */
             RDC.SetResult(ret);         /*Set Array Result */
             RDC.ZapSolns();
             //if (BuiltAxis) FailData->CondenseOtherAxis(); 
	     return ret;
	   } 
	     

	   /* ****************************************** */
	   /* ***********   Do Must_Rows   ************* */
	   /* ****************************************** */
	   
	   ret = RDC.DoMustRows(slice, SliceFails);
           if (ret == EV_Unknown) RedNotRun++;
	   else if ( ret != EV_Repairable ) { /*IE ret = EV_Nominal, EV_NonRepairable, or EV_Error */
	     RDC.SetResult(slice,ret);  /*Set Slice result */
             RDC.SetResult(ret);         /*Set Array Result */
             RDC.ZapSolns();
             //if (BuiltAxis) FailData->CondenseOtherAxis(); 
	     
             return ret;
	   } 

	   /* ****************************************** */
	   /* ***********   Do Bit_rep     ************* */
	   /* ****************************************** */

	   ret = RDC.DoBitRep(slice, SliceFails);
	    int32 RowEvenOddRepair = RDC.GetRowEvenOdd();
	    int32 ColEvenOddRepair = RDC.GetColEvenOdd();
           if (ret == EV_Unknown) RedNotRun++;
	   else if ( ret != EV_Repairable ) { /*IE ret = EV_Nominal, EV_NonRepairable, or EV_Error */
	     RDC.SetResult(slice,ret);  /*Set Slice result */
             RDC.SetResult(ret);         /*Set Array Result */
             RDC.ZapSolns();
	     //if (BuiltAxis) FailData->CondenseOtherAxis(); 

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
             RDC.SetResult(slice,EV_Unknown);  /*Set Slice result */
             RDC.SetResult(EV_Unknown);  /*Set Array Result */
             RDC.ZapSolns();
             //if (BuiltAxis) FailData->CondenseOtherAxis(); 
	     
             return EV_Unknown;
           } else if (numfails > 0) {
             RDC.SetResult(slice,EV_NonRepairable);  /*Set Slice result */
             RDC.SetResult(EV_NonRepairable);  /*Set Array Result */
             RDC.ZapSolns();
	     //if (BuiltAxis) FailData->CondenseOtherAxis(); 

             return EV_NonRepairable;
           } else if (numfails < 0) {
             RDC.SetResult(slice,EV_Error);  /*Set Slice result */
             RDC.SetResult(EV_Error);  /*Set Array Result */
             RDC.ZapSolns();
	     //if (BuiltAxis) FailData->CondenseOtherAxis(); 
	     
	     return EV_Error;
	     /* *************************************************************** */
	     /* ****************** Insert Even/Odd Code Here ****************** */
	     /* *************************************************************** */
           } else if ( EvenOdd_Repair ) {
                    int EvenRowSoln=0;
                    int OddRowSoln=0;
                    int EvenColSoln=0;
                    int OddColSoln=0;
                    int NumSliceSolns = RDC.BuildSliceSolutions(slice);
                    for (int soln = 0; soln < NumSliceSolns; soln++) {
                        int32 ret = 0; EV_RedunSolType Type; int32 Value;
                        RDC.GetSoln(soln, Type, Value);
                        if (!(RDC.SetSoln(soln, Type, ret))) {
                          printf("ERROR - DoRedundancy: Couldn't write array level solution");
                         //if (BuiltAxis) FailData->CondenseOtherAxis(); 
                          
			  return EV_Error;
                        }
			
                       if( ( Type == EVM_ColSoln ) && ( RDC.GetColEvenOdd() == 1 ) ){
                          if(Value%2) OddColSoln++;
                          else EvenColSoln++;      
                       }
                       if( ( Type == EVM_RowSoln ) && ( RDC.GetRowEvenOdd() == 1 ) ){
                          if(Value%2) OddRowSoln++;
                          else EvenRowSoln++;      
                       }
		       
		       
                    } 

                   if(  OddColSoln == 2 || EvenColSoln == 2 || OddRowSoln == 2 || EvenRowSoln == 2   ) {
		   
		   if(  OddColSoln == 2 || EvenColSoln == 2 ) {
                         ColNotRepairable = 1; 
                         RDC.SetResult(slice,EV_NonRepairable);  
                          printf("******** Exceeded Number of Col Even/Odd Repairs ********\n");
			  }
		   if(  OddRowSoln == 2 || EvenRowSoln == 2 ) {
                         RowNotRepairable = 1; 
                         RDC.SetResult(slice,EV_NonRepairable);  
                          printf("******** Exceeded Number of Row Even/Odd Repairs ********\n");
			  }
			  
			  
                   } else RDC.SetResult(slice,EV_Repairable); 
		   
		   
		   
              } else  RDC.SetResult(slice,EV_Repairable);  
        } /* For each slice */

       /*If we made it this far, good chance this array is repairable.*/
       /*If so, we set the array level variables: build array level solns from */
       /*the slice level solutions.  Translate these solutions into chip level*/
       /*coordinates for the laser.  Finally, double check for sure that this */
       /*array is repairable, and set the array level repairable flag         */
       //if (BuiltAxis) FailData->CondenseOtherAxis(); 

       int NumSolns = RDC.BuildSolutions();

       for (int soln = 0; soln < NumSolns; soln++) {
          int32 ret = 0; EV_RedunSolType Type; int32 Value;
          RDC.GetSoln(soln, Type, Value);
          int32  elem = soln_translate(Type, Value, ret);
          if (!(RDC.SetSoln(soln, Type, ret))) {
              printf("ERROR - DoRedundancy: Couldn't write array level solution");
              return EV_Error;
          }
       }

       /* If there are more two of edd or even colum solutions     */
       /* return the solution  with Verdict of NonRepairable       */
       if( ColNotRepairable || RowNotRepairable ){
          RDC.SetResult(EV_NonRepairable);  
          return EV_NonRepairable;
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




/* ***************************************************************************** */


//------------------------------------------------------------------------------
ev_multi_int32 TIRedundancy::Execute( void )
{  
	
    ev_multi_int32 retnval;

     /* Memory_bitmap is passed in  as a  data member of class Redundancy.  We upcast it */
     /* to an local EV_BitMapContainer called BMC. first thing we do is get the mem_number */
     /* based on a lookup of the object name as specified in the flow.			 */
    EV_BitMapContainer *BMC = (EV_BitMapContainer *) Memory_Bitmap;
    if (BMC != NULL) {                           
        int BId = BMC -> MemoryId ();                   
        if (BId >= 0) {

            printf("****************************************************\n");
            printf("Redundancy called = %s\n",BMC -> GetFullName ());
            printf("****************************************************\n");

	     /*Get a pointer to the virtual memory bitmap (ev_VMBitMap) for     */
	     /*this BId.   Do the same for the Redundancy Container (contains   */
	     /*redundancy configurations for the array). 	                */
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
      		    result = DoRedundancy (BId, *SiteData, SiteRedunInfo, 
			RedundancyFile, BMC -> GetFullName ());

		 /* Process the results and print to DataViewer. Data will persist */
		 /* in RedundancyInfo, since it's a global to the Ev_exec. It will */
		 /* be cleared at next program execution. Declare RedundancyInfo   */ 
		 /* as an extern if you wish to pull this data anytime after 	   */
		 /* redundancy is executed here.                                   */

	 	int32  SliceColDim,  SliceRowDim; 
		SiteRedunInfo.GetSliceDim(SliceColDim,  SliceRowDim);

                printf("Redundancy for site[%d] returned a verdict of: ",site);
                EV_RedunSolType type; int32 value;
                switch(result) {
                    case EV_Nominal:            printf("NOMINAL\n");
                                                retnval[site] = 0;
                                                break;
                    case EV_NonRepairable:      printf("NOT REPAIRABLE\n");
                                                retnval[site] = 2;
                                                if(ColNotRepairable || RowNotRepairable) {
						
						if(ColNotRepairable){printf("More than one Even or Odd Column solutions!!\n");}
						if(RowNotRepairable){printf("More than one Even or Odd Row solutions!!\n");}
						
                                                  for (int xx = 0; xx < SiteRedunInfo.Largest_assigned(); xx++) {
                                                     SiteRedunInfo.GetSoln(xx,type,value);
                                                     if (type==EVM_RowSoln) {
                                                          printf ("Soln[%d] => Repair Row %d in %s\n", xx,
                                                          value, BMC -> GetFullName ());
                                                     } else {
                                                          printf ("Soln[%d] => Repair Col %d in %s\n", xx,
                                                          value, BMC -> GetFullName ());
                                                     }
                                                  }
                                                }
                                                break;
                    case EV_Error:              printf("ERROR During Redundancy Execution\n");
                                                retnval[site] = -1;
                                                break;
                    case EV_Repairable:         printf("REPAIRABLE\n");
                                                retnval[site] = 1;
                                                for (int xx = 0; xx < SiteRedunInfo.Largest_assigned(); xx++) {
                                                   SiteRedunInfo.GetSoln(xx,type,value);

                                                   if (type==EVM_RowSoln) {
                                                        printf ("Soln[%d] => Repair Row %d in %s\n", xx,
                                                        value, BMC -> GetFullName ());
                                                   } else {
                                                        printf ("Soln[%d] => Repair Col %d in %s\n", xx,
                                                        value, BMC -> GetFullName ());
                                                   }
                                                }
                                                break;
                }
                printf("\n");
            }
         }
     }
     return retnval;

   return(retnval ); // default return.  Need to be replaced by programmer
} // TIRedundancy::Execute */

//------------------------------------------------------------------------------
void TIRedundancy::StartUp( void )
{
} // TIRedundancy::StartUp */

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
{
} // TIRedundancy::Reset */

//------------------------------------------------------------------------------
const char* TIRedundancy::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIRedundancy::CompileDate */

