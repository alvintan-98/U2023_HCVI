/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : SPARC_AccumFails.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 12/10/07 10:30:40
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.SPARC_AccumFails.cxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
            
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  SPARC_AccumFails.cxx             ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     11/30/07    First release of SPARC_AccumFails    ***/
/***  hho   1.2     12/10/07    Change AccumFailsError               ***/
/***                            to SPARCAccumFailsError              ***/
/***********************************************************************/

// IMPORT LIBRARIES ************************************************************

#include "SPARC_AccumFails.hxx"
#include "SPARC_AccumFails.mid"
#include <tr_typedefs.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <expr.hxx>
/* #include "TIRedundancySupport.hxx" */
#include <MemoryBitMap.hxx>

#define DEBUG 0
#define BIGBUFSIZE 4096

//These are global objects and functions in enVision. 
extern ev_VMBitMapArray ev_MemDescBitMaps;  /* This gets us our VM_Bitmaps */

//This is global to the EV_exec
char SPARCAccumFailsError[BIGBUFSIZE];

/* ***************************************************************************** */

static boolean BadRowColData(const EV_FlmyInfo &ref)
{
			/* Previous to release R14.2.1, there was a serious bug with the EV_RowColFail
			   class where if Z addresses are used and if there is a RowCol failure
			   recorded with a Y bus perspective, the data would get corrupted. This
			   function tests for that corruption and will return a true on releases
			   that do not have the fix for the EV_RowColFail class. */
    if ((ref.GetConfig() == EVM_Log16_10_10) || (ref.GetConfig() == EVM_Log10_16_16)) {
    	EV_RowColFail temp1;
    	temp1.SetConfig(EVM_Log16_10_10);
    	temp1.Set(EV_YAddress, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0);
    	EV_RowColFail temp2;
    	temp2.SetConfig(EVM_Log16_10_10);
    	temp2.Set(EV_YAddress, 0xFFFF, 0xFFFF, 0xFFFF, 0, 0);
    	if (temp1.GetAAddr() != temp2.GetAAddr())
	    return TRUE;
    }
    return FALSE;
}

static boolean AltTransferFails(ev_MemCacheSite &FBM, ev_MemCacheSite &TBM, const EV_MemoryDescriptor *MD, int NumX, int NumY)
{
    boolean ret = FALSE;
    int nx = FBM.NumXWords(0);
    int ny = FBM.NumYWords(0);
    int nd = FBM.GetNumData();
    int nz = FBM.GetNumZ();
    int nzv = 1 << nz;
    ev_MemDConfig DV(nd, nz);
    int NXW = ((1 << NumX) + 31) >> 5;
    int NYW = ((1 << NumY) + 31) >> 5;
    int which = (nx > 0) ? 1 : 0 | (ny > 0) ? 2 : 0;	/* one or both perspectives will be available */
    if (which == 3)					/* both are available, use the lowest perspective */
	which = (nx > ny) ? 1 : 2;
    if (which & 1) {
	for (int zval = 0; zval < nzv; zval++) {
	    for (int dval = 0; dval < nd; dval++) {
		int cnt2 = 0;
		int bnum = DV.GetBitNum(dval, zval);
		for (int xval = 0; xval < nx; xval++) {
		    for (int ybase = 0; ybase < NYW; ybase++) {
		    	unsigned32 wd = FBM.GetXWord(bnum, cnt2++);
		    	if (wd != 0) {
			    for (int bit = 0; bit < 32; bit++)
				if (wd & (0x80000000 >> bit))
				    TBM.AddFail(dval, xval, (ybase << 5) + bit, zval, MD);
			}
		    }
		}
	    }
	}
	ret = TRUE;
    }
    else if (which & 2) {
	int cnt1 = 0;
	for (int zval = 0; zval < nzv; zval++) {
	    for (int dval = 0; dval < nd; dval++) {
		int cnt2 = 0;
		int bnum = DV.GetBitNum(dval, zval);
		for (int yval = 0; yval < ny; yval++) {
		    for (int xbase = 0; xbase < NXW; xbase++) {
		    	unsigned32 wd = FBM.GetYWord(bnum, cnt2++);
		    	if (wd != 0) {
			    for (int bit = 0; bit < 32; bit++)
				if (wd & (0x80000000 >> bit))
				    TBM.AddFail(dval, (xbase << 5) + bit, yval, zval, MD);
			}
		    }
		}
	    }
	}
	ret = TRUE;
    }
    if (ret == TRUE)
   	TBM.ProcessFails ();
    return ret;
}

/* ***************************************************************************** */

static void TransferFails (ev_MemCacheSite &FBM, ev_MemCacheSite &TBM, const EV_MemoryDescriptor *MD = NULL, int NumX = 0, int NumY = 0) {
    int NTrans = 0;

    if (FBM.NumberFails() > 0) {
	int row = 0;
	int col = 0;

   	EV_VMFlmyInfoArray &RCA = FBM.GetRowColFails();    
   	int NRowCol = RCA.LargestDefined() + 1;
   	if (NRowCol >= 0) {
	    if ((MD != NULL) && BadRowColData(RCA[0])) {
		/* If the issue is not fixed yet and if we are using one of the two bad configurations
		   then look to see if there is any Y address perspective RowCol fails and if so, use
		   a slower mechanism to transfer the fails. */
		for (int yy = 0; yy < NRowCol; yy++) {
		    if (RCA[yy].RowColFail.GetStatusA () == EV_YAddress) {
			if (AltTransferFails(FBM, TBM, MD, NumX, NumY))
			    return;
			else
			    break;
		    }
		}
	    }
	    int FStart = NTrans;
      	    for (int ii = 0; ii < NRowCol; ii++) {
        	int aval = RCA[ii].RowColFail.GetAAddr();
        	int dval = RCA[ii].RowColFail.GetData();
		int zval = RCA[ii].RowColFail.GetZAddr();
        	int start = RCA[ii].RowColFail.GetBAddrFrom();
        	int end = RCA[ii].RowColFail.GetBAddrTo();
        	if (RCA[ii].RowColFail.GetStatusA () == EV_XAddress) {
					/* AAddr = X, From and To = Y */
		    int xval = aval;
           	    for (int yval = start; yval <= end; yval++) {
              		TBM.AddFail (dval, xval, yval, zval, MD);
              		NTrans++;
	       	    }
        	} 
        	else {
					/* AAddr = Y, From and To = X */
		    int yval = aval;
           	    for (int xval = start; xval <= end; xval++) {          
              		TBM.AddFail (dval, xval, yval, zval, MD);
	          	NTrans++;
		    }
	       }
            }
	    if (DEBUG)
		fprintf(stdout, "Transferred %d row column fails\n", NTrans - FStart);
      	}

   	EV_VMFlmyInfoArray &SPA = FBM.GetSparseFails();    
   	int NSparse = SPA.LargestDefined() + 1;
   	if (NSparse > 0) {
	    int FStart = NTrans;
      	    for (int ii = 0; ii < NSparse; ii++) {               
        	int xval = SPA[ii].SparseFail.GetXAddr();
        	int yval = SPA[ii].SparseFail.GetYAddr();
        	int zval = SPA[ii].SparseFail.GetZAddr();
        	int dval = SPA[ii].SparseFail.GetData();
        	TBM.AddFail (dval, xval, yval, zval, MD);
        	NTrans++;
	    }
	    if (DEBUG)
		fprintf(stdout, "Transferred %d sparse fails\n", NTrans - FStart);
	}

   	TBM.ProcessFails ();
     }
     if (DEBUG) 
	fprintf (stdout,"AccumFailsDoTransfer() - Transfered %d bits.\n", NTrans);
}

/* ***************************************************************************** */

tm_rslt SPARC_AccumFails::
Execute() 
{
    tm_rslt ret = (tm_rslt)FAIL;
    EV_BitMapContainer *FBMC = (EV_BitMapContainer *)SourceBitmap;
    EV_BitMapContainer *TBMC = (EV_BitMapContainer *)TargetBitmap;
    if ((TBMC != NULL) && (FBMC != NULL)) {

    	boolean IsGlobalBM = TBMC->IsGlobalBitMap();
   	EV_MemoryDescriptor *Mem = NULL;

    	if (!IsGlobalBM) {
   	    Mem = (EV_MemoryDescriptor *)TBMC->GetDescriptor();
   	    if (Mem == NULL)  
       	    	Mem = (EV_MemoryDescriptor *)FBMC->GetDescriptor();
   	    if (Mem != NULL)  {
     	    	Mem -> ExecPrep();
     	    	TBMC -> SetDescriptor((const EV_MemoryDescriptor *)Mem);
   	    }
     	}

     	if (DEBUG) 
	    fprintf(stdout, "Target Bitmap name = %s\n", EV_NS(TBMC->GetName()));
     	if (DEBUG) 
	    fprintf(stdout, "Source Bitmap name = %s\n", EV_NS(FBMC->GetName()));


			/* The MemoryIds are unique per BitMapContainer */
   	int FBId = TBMC -> MemoryId();
   	int TBId = FBMC -> MemoryId();
	if ((FBId >= 0) && (TBId >= 0)) {
			/* In the enVision run-time software there is an array of ev_VMBitMaps
			   that are stored in an array by the MemoryId index. All enVision
			   drivers that generate BitMaps output their results to this array so
			   there are not extra copies of the data processed until this stage. */
   	    ev_VMBitMap &FBM = ev_MemDescBitMaps[TBId];
   	    ev_VMBitMap &TBM = ev_MemDescBitMaps[FBId];

   	    int32 SrcSites, SrcData, SrcX, SrcY;
   	    FBM.GetConfig(SrcSites, SrcData, SrcX, SrcY);
   	    TBM.Config(SrcSites, *TBMC, SrcData);

   	    ev_SiteIterator Iter(EV_CURTP -> GetActiveSites());
   	    for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {

     		ev_MemCacheSite *TSiteLog = TBM.GetSiteData(site - 1);
     		ev_MemCacheSite *FSiteLog = FBM.GetSiteData(site - 1);
		if ((TSiteLog != NULL) && (FSiteLog != NULL)) {
     		    ev_MemCacheSite *TSitePhy = TSiteLog -> GetPhysicalData();
     		    ev_MemCacheSite *FSitePhy = FSiteLog -> GetPhysicalData();

     		    if (ClearTargetBitmap) {
	    	    	TSiteLog -> Reset();
	    	    	if (TSitePhy != NULL)
        		    TSitePhy -> Reset();
     		    }
    
	   	    int32 NLogFails = FSiteLog -> NumberFails();
	   	    if (NLogFails > 0)
	       		TransferFails (*FSiteLog, *TSiteLog, Mem, SrcX, SrcY);

           	    if (!IsGlobalBM && (FSitePhy != NULL) && (TSitePhy != NULL)) {
			int32 NPhyFails = FSitePhy -> NumberFails();
			if ((NPhyFails > 0) && (Mem == NULL))
			   TransferFails(*FSitePhy , *TSitePhy);
       		    	fprintf(stdout, "Source Bitmap: %s has %d Failing bits. Target Bitmap: %s now has %d Failing bits\n", 
       				EV_NS(FBMC -> GetName()), FSitePhy -> NumberFails(), 
				EV_NS(TBMC->GetName()), TSitePhy -> NumberFails());
     		    }
		    else
       		    	fprintf(stdout, "Source Bitmap: %s has %d Failing bits. Target Bitmap: %s now has %d Failing bits\n", 
       				EV_NS(FBMC -> GetName()), FSiteLog -> NumberFails(), 
				EV_NS(TBMC->GetName()), TSiteLog -> NumberFails());
		    ret = (tm_rslt)PASS;
		}
     		else {
       		    sprintf(SPARCAccumFailsError,"SPARC_AccumFails::Execute - ERROR one or more of the Bitmaps passed in was unconfiguredfor site %d\n",site);
       		    EVm_error(SPARCAccumFailsError, __FILE__, __LINE__);
       		    return (tm_rslt)PARAM_FAIL ;
		} 
	    }
	    TBMC -> GenBitMap(TBM);
   	}
    }
    else {
     	sprintf(SPARCAccumFailsError,"SPARC_AccumFails - ERROR one or more of the Bitmaps passed in were invalid\n");
     	EVm_error(SPARCAccumFailsError, __FILE__, __LINE__);
     	return (tm_rslt)PARAM_FAIL ;
    }
    return (tm_rslt)ret;
}

/* ***************************************************************************** */

void SPARC_AccumFails::
StartUp( void )
{ 
}

/* ***************************************************************************** */

boolean SPARC_AccumFails::
ParamCheck( void ) 
{
     if ((SourceBitmap == NULL) || (TargetBitmap == NULL)) {
	sprintf(SPARCAccumFailsError,"CombineLogicalBitmaps::ParamCheck - ERROR Need to pass Valid bitmaps\n");
	EVm_error(SPARCAccumFailsError, __FILE__, __LINE__);
	return ((boolean )FALSE);
     }
     ev_SiteIterator Iter (&EV_CURTP -> GetActiveSites ());
     EV_BitMapContainer *TBMC = (EV_BitMapContainer *) TargetBitmap;
     for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
    	EV_MemoryBitMap *TBM = (EV_MemoryBitMap *) TBMC->GetBitMap(site-1);
	if (TBM != NULL)
    	    TBM -> Reset();
     }
     return ((boolean)TRUE);
}

/* ***************************************************************************** */

void SPARC_AccumFails::
Reset( void )
{ 
}

/* ***************************************************************************** */

const char* SPARC_AccumFails::
CompileDate( void ) {
   return( __DATE__ " " __TIME__ );
}

