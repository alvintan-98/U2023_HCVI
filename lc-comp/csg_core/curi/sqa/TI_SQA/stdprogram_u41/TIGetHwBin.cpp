/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIGetHwBin.cpp                    ***/
/***                    Description: TIGetHwBin source file          ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>


IntS TIGetHwBin(IntS soft_bin_num)
{
	BinMap pbm = TestProg.GetActiveBinMap();
	if (pbm.Valid())
	{
		for (int i = 0; i < pbm.GetNumberOfBins(); ++i)
		{	
			Bin pb = pbm.GetBin(i);
			if (!pb.Valid()) { continue; }	// using continue might shave a few ns :-)
			if (pb.GetSoftBinNumber() == soft_bin_num)
			{	return (pb.GetBinNumber());
			}
		}
	}
	return -1;
}

