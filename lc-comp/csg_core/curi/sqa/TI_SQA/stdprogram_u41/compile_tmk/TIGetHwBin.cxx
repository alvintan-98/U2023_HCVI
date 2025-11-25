

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetHwBin.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:31
        PREVIOUS DELTA  : 05/10/02 00:52:51
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetHwBin.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetHwBin.cxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     05/09/02    Release of TIGetHwBin                ***/
/***                                                                 ***/
/***********************************************************************/


//******************************************************************************
//
//  Module : TIGetHwBin.cxx
//  Purpose: Source file for TIGetHwBin
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIGetHwBin.hxx"
#include "TIGetHwBin.mid"

//------------------------------------------------------------------------------
int TIGetHwBin::Execute( void )
{
	const int MaxBinIndex = 1024;
	EVO_BinMap *pbm = static_cast<EVO_BinMap*>(EV_CURTP->GetActiveBinMap());
	if (pbm)
	{
		for (int i = 0; i < MaxBinIndex; ++i)
		{	EVO_Bin * pb = pbm->GetBin(i);
			if (!pb) { continue; }	// using continue might shave a few ns :-)
			if (pb->GetSoftBinNumber() == soft_bin_num)
			{	return pb->GetHWBin();
			}
		}
	}
	return -1;
} // TIGetHwBin::Execute */

//------------------------------------------------------------------------------
const char* TIGetHwBin::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIGetHwBin::CompileDate */

