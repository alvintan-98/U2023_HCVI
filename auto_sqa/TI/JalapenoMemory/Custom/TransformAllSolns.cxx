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
// * SivaP       4/11/2002       Fixed bug getting solution 0 for every 
// *				 redundancy even if not repairable.
//******************************************************************************
//
//  Module : TransformAllSolns.cxx
//  Purpose: Source file for TransformAllSolns
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TransformAllSolns.hxx"
#include "TransformAllSolns.mid"
#include "RedundancySupport.hxx"

//Declared, initialized and filled during TIredundancy
//Solutions are available here through this vehicle.
extern evS_RedundancyContainer RedundancyInfo;

int32 evenodd[64][2];

//--------------------The Transform functions-----------------------------------

static int ti_icache_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int slice, row, col;
    int icache_slice_trans[6] = {1,3,5,0,2,4};
    int icache_row_offset = 1024;
    int icache_col_offset = 4096;
    int SliceColDim = 128;
    int SliceRowDim = 448;
    switch (type) {
        case EVM_RowSoln:
		slice = (soln / SliceColDim);
		if (slice/3) row = (soln % SliceColDim);
		else row = (SliceColDim -1) - (soln % SliceColDim);
                solnout = ( icache_row_offset + (icache_slice_trans[slice] * SliceColDim) + row);
                return ( solnout);
        case EVM_ColSoln:
		slice = (soln / SliceRowDim);
		if ((soln % SliceRowDim) >= (SliceRowDim/2)) col = (soln % SliceRowDim);  
		else {
		  col = (((SliceRowDim/2) -1) - (soln % SliceRowDim)); 
		  if (col > 0) col-- ; //Make sure we always report the inside col
		}
                solnout = ( icache_col_offset + (icache_slice_trans[slice] * SliceRowDim) + col);
                return ( solnout);
    }
}
static int ti_dcache_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int slice, row, col;
    int dcache_slice_trans[8] = {3,7,2,6,1,5,0,4};
    int dcache_row_offset = 0;
    int dcache_col_offset = 0;
    int SliceColDim = 128;
    int SliceRowDim = 512;
    switch (type) {
        case EVM_RowSoln:
		slice = (soln / SliceColDim);
		if ((slice/2)%2) row = (soln % SliceColDim);
		else row = (SliceColDim -1) - (soln % SliceColDim);
                solnout = ( dcache_row_offset + (dcache_slice_trans[slice] * SliceColDim) + row);
                return ( solnout);
        case EVM_ColSoln:
		slice = (soln / SliceRowDim);
		if ((soln % SliceRowDim) >= (SliceRowDim/2)) col = (soln % SliceRowDim);  
		else {
		  col = (((SliceRowDim/2) -1) - (soln % SliceRowDim)); 
		  if (col > 0) col-- ; //Make sure we always report the inside col
		}
                solnout = ( dcache_col_offset + (dcache_slice_trans[slice] * SliceRowDim) + col);
                return ( solnout);
    }
}
static int ti_ecatag_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int slice, row, col;
    int etag_slice_trans[16] = {3,7,11,15,2,6,10,14,1,5,9,13,0,4,8,12};
    int etag_row_offset = 1792;
    int etag_col_offset = 6784;
    int SliceColDim = 128;
    int SliceRowDim = 384;
    int SliceRowDm2 = 352;  //Remember we added an IO (32 cols) to each slice 
		 	     //in the topo above. Gotta remove it here
    switch (type) {
        case EVM_RowSoln:
		slice = (soln / SliceColDim);
		if ((slice/4)%2) row = (soln % SliceColDim);
		else row = (SliceColDim -1) - (soln % SliceColDim);
                solnout = ( etag_row_offset + (etag_slice_trans[slice] * SliceColDim) + row);
                return ( solnout);
        case EVM_ColSoln:
		slice = (soln / SliceRowDim);
		col = (soln % SliceRowDim);  
                solnout = ( etag_col_offset + (etag_slice_trans[slice] * SliceRowDm2) + col);
                return ( solnout);
    }
}
static int ti_l2cache_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int slice, row, col, tmpslice;
    int l2cache_slice_trans[64] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,15,
                                16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,
                                32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,
                                48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63 };

    int l2cache_block_col_offset[4] = {0, 8832, 17536, 26368};
				
    int l2cache_row_offset = 1792;
    int l2cache_col_offset = 6784;
    int SliceColDim = 256;
    int SliceRowDim = 552;
    int SliceRowDm2 = 544;  //Remember we added an IO (8 cols) to some slices
		 	     //in the topo above. Gotta remove it here
    int iseven;
    switch (type) {

	//Remember, we swapped row and column repairs.  Need to unswap here.	
        case EVM_ColSoln: //Old Row soln
		type = EVM_RowSoln; //Swap type of solution 
		slice = (soln / SliceColDim);
		/* Maybe we don't need to invert.  Depends on Chupong*/
		//if (slice%2) row = (soln % SliceColDim);
		//else row = (SliceColDim -1) - (soln % SliceColDim);
		row = (soln % SliceColDim);
                solnout = ( l2cache_row_offset + (l2cache_slice_trans[slice] * SliceColDim) + row);

                iseven = soln%2;
                if (evenodd[slice][0] > -1) evenodd[slice][1] = iseven;
                else  evenodd[slice][0] = iseven;

                return ( solnout);
        case EVM_RowSoln:
		type = EVM_ColSoln; //Swap type of solution 
		tmpslice = (soln / SliceRowDim);
		col = (soln % SliceRowDim);
		slice = l2cache_slice_trans[tmpslice];
		if ((slice/16)%2) 
                  solnout = ( l2cache_col_offset + l2cache_block_col_offset[slice/16] + ((slice%16) * SliceRowDm2) + col);
		else
                  solnout = ( l2cache_col_offset + l2cache_block_col_offset[slice/16] + ((slice%16) * SliceRowDim) + col);
	
                return ( solnout);
    }
}
static int ti_l2tag_soln_translate (EV_RedunSolType &type, int soln, int &solnout) {
    int slice, col, tmpslice;
    int l2tag_slice_trans[16] = {7,15,6,14,5,13,4,12,3,11,2,10,1,9,0,8};
    int l2tag_col_offset = 41856;
    int l2tag_row_offset = 6784;
    int SliceColDim = 128;
    int SliceRowDim = 192;
    int SliceRowDm2 = 176;  //Remember we added an IO (16 cols) to each slice 
		 	     //in the topo above. Gotta remove it here
    switch (type) {
        case EVM_RowSoln:
		//Better not have a row solution!!
                return ( -1);
        case EVM_ColSoln:
		tmpslice = (soln / SliceRowDim);
		col = (soln % SliceRowDim);  
		slice = l2tag_slice_trans[tmpslice];
		if (slice/8)
                    solnout = ( l2tag_col_offset + (slice/8)*1536 + ((slice%8) * SliceRowDm2) + col);
		else
                    solnout = ( l2tag_col_offset + (slice/8)*1536 + ((slice%8) * SliceRowDim) + col);
                return ( solnout);
    }
}
//--------------------Array of pointers to above Transform functions------------
EV_MemoryInfo ti_MemInfo[] = {
    { "Icache_bitmap", ti_icache_soln_translate },
    { "Dcache_bitmap", ti_dcache_soln_translate },
    { "Etag_bitmap", ti_ecatag_soln_translate },
    { "L2tag_bitmap", ti_l2tag_soln_translate },
    { "L2cache_bitmap",  ti_l2cache_soln_translate },
    { "L2cache_Redundancy_bitmap", ti_l2cache_soln_translate },
};

//--------------------Misc functions-----------------------------------------
int FindMem(const char *name)
{
    if (name != NULL) {
        for (int ii = 0; ii < EV_DIM (ti_MemInfo); ii++) {
            if (strstr (name, ti_MemInfo[ii].str))
                 return ii;
        }
    }
    return -1;
}

//--------------------------execute---------------------------------------------
tr_float_t TransformAllSolns::Execute( void )
{

   int32 NumberOfBids = RedundancyInfo.LargestDefined();
   for (int BId = 0; BId < NumberOfBids ; BId++) {
      evS_VMRedContArray &RDC = RedundancyInfo[BId];
      ev_SiteInfo &SelectedSites = EV_CURTP->GetSelectedSites();       // get SelectedSites
      ev_SiteIterator nSites (&SelectedSites);
      for (ev_SiteNumber site = nSites.Start(); !nSites.Done(); site = nSites.Next()) {

        evS_VMRedContSite &SiteRedunInfo = RDC[site -1];

        int mem_num = FindMem(SiteRedunInfo.GetBitmapName()); 
        if (mem_num < 0) {
	   //EV_ASSERT1(0,"TransformAllSolns::ERROR - Couldn't find a solution transform function \
           //	       for %s\nPlease add one, list it in ti_MemInfo array, and recompile.\n",
           //	       SiteRedunInfo.GetBitmapName()); 
   	   //	return(( tr_float_t )1.0 ); 
	
	   continue;
	   
        }
        int (*t_func)(EV_RedunSolType &, int, int &) = ti_MemInfo[mem_num].redsoln_func;

        int NumSolns = SiteRedunInfo.Largest_assigned();

        for (int ii = 0 ; ii< 64; ii++) {
           evenodd[ii][0] = -1;
           evenodd[ii][1] = -1;
        }

        for (int soln = 0; soln < NumSolns; soln++) {
          int32 ret = 0; EV_RedunSolType SolnType; int32 Value;
          SiteRedunInfo.GetSoln(soln, SolnType, Value);
	  if (Value > -1) { //Valid solution
            int32  elem = t_func(SolnType, Value, ret);
            if (!(SiteRedunInfo.SetSoln(soln, SolnType, ret))) {
              printf("ERROR - DoRedundancy: Couldn't write array level solution");
              return EV_Error;
	    }
          }
        }

        //The evenodd variables are ONLY set in the ti_l2cache_soln_translate() 
	//function.  Otherwise, temp  always calculates to -2
	for (int jj = 0; jj< 64; jj++) {
         int temp = evenodd[jj][0] + evenodd[jj][0];
         if (temp == 0 || temp == 2) SiteRedunInfo.SetResult(EV_NonRepairable);
        }

      } //for each site
   } //For each BID

   return(( tr_float_t )0.0 ); // default return.  Need to be replaced by programmer
} // TransformAllSolns::Execute */

//------------------------------------------------------------------------------
void TransformAllSolns::StartUp( void )
{
} // TransformAllSolns::StartUp */

//------------------------------------------------------------------------------
boolean TransformAllSolns::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TransformAllSolns::ParamCheck */

//------------------------------------------------------------------------------
void TransformAllSolns::Reset( void )
{
} // TransformAllSolns::Reset */

//------------------------------------------------------------------------------
const char* TransformAllSolns::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TransformAllSolns::CompileDate */

