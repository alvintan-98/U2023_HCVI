//******************************************************************************
//
//  Module : GetBinName.cxx
//  Purpose: Source file for GetBinName
//
//	Returns the name of the soft bin when given the soft bin number. If the
//	soft bin number is < -100, it prints out the whole bin map to stderr and
//	returns the active bin map name.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "GetBinName.hxx"
#include "GetBinName.mid"

//------------------------------------------------------------------------------
const char* GetBinName::Execute( void )
{
	const int MaxBinIndex = 1024;
	boolean   PrintBinMap = soft_bin_num < -100 ? TRUE : FALSE;
	EVO_BinMap *pbm = static_cast<EVO_BinMap*>(EV_CURTP->GetActiveBinMap());
	if (pbm)
	{
		if (PrintBinMap)
		{	cerr << "Active Bin Map = " << EV_NS(pbm->GetName()) << endl;
		}
		for (int i = 0; i < MaxBinIndex; ++i)
		{	EVO_Bin * pb = pbm->GetBin(i);
			if (!pb) { continue; }
			if (PrintBinMap)
			{	cerr << "Bin[" << i << "]: Name=" << EV_NS(pb->GetName()) << ", SwBin=" << pb->GetSoftBinNumber() << ", HwBin=" << pb->GetHWBin() << endl;
			}
			else if (pb->GetSoftBinNumber() == soft_bin_num)
			{	return EV_NS(pb->GetName());
			}
		}
	}
	else
	{	cerr << "GetBinName: No Active Bin Map!\n";
		return "?";
	}
	return PrintBinMap ? EV_NS(pbm->GetName()) : "?";
} // GetBinName::Execute */

//------------------------------------------------------------------------------
const char* GetBinName::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // GetBinName::CompileDate */

