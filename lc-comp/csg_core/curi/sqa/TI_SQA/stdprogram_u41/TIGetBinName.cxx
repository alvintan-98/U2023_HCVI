

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIGetBinName.cxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 05/10/02 00:52:52
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIGetBinName.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIGetBinName.cxx                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***   dvo  1.1     05/09/02    Release of TIGetBinName              ***/
/***                                                                 ***/
/***********************************************************************/



//******************************************************************************
//
//  Module : TIGetBinName.cxx
//  Purpose: Source file for TIGetBinName
//
//	Returns the name of the soft bin when given the soft bin number. If the
//	soft bin number is < -100, it prints out the whole bin map to stderr and
//	returns the active bin map name.
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "TIGetBinName.hxx"
#include "TIGetBinName.mid"

//------------------------------------------------------------------------------
const char* TIGetBinName::Execute( void )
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
	{	cerr << "TIGetBinName: No Active Bin Map!\n";
		return "?";
	}
	return PrintBinMap ? EV_NS(pbm->GetName()) : "?";
} // TIGetBinName::Execute */

//------------------------------------------------------------------------------
const char* TIGetBinName::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TIGetBinName::CompileDate */

