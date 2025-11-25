//******************************************************************************
//
//  Module : GetHwBin.cxx
//  Purpose: Source file for GetHwBin
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "GetHwBin.hxx"
#include "GetHwBin.mid"

//------------------------------------------------------------------------------
int GetHwBin::Execute( void )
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
} // GetHwBin::Execute */

//------------------------------------------------------------------------------
const char* GetHwBin::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // GetHwBin::CompileDate */

