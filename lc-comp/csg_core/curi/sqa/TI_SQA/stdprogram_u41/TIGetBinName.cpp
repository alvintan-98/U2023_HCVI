/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name: TIGetBinName.cpp                  ***/
/***                    Description: TIGetBinName source file        ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***********************************************************************/

#include <Unison.h>

StringS TIGetBinName(IntS soft_bin_num)
{
	bool PrintBinMap = soft_bin_num < -100 ? true : false;
	BinMap pbm = TestProg.GetActiveBinMap();
	if (pbm.Valid())
	{
		if (PrintBinMap)
		{	printf("Active Bin Map = %s\n", (const char*)pbm.GetName());
		}
		for (int i = 0; i < pbm.GetNumberOfBins(); ++i)
		{	
		    	Bin pb = pbm.GetBin(i);
			if (!pb.Valid()) { continue; }
			if (PrintBinMap)
			{
				printf("Bin[%d]: Name=%s, SwBin=%d, HwBin=%d\n",i,(const char*)pb.GetName(),pb.GetSoftBinNumber(),pb.GetBinNumber());
			}
			else if (pb.GetSoftBinNumber() == soft_bin_num)
			{	return (pb.GetName());
			}
		}
	}
	else
	{	printf("TIGetBinName: No Active Bin Map!\n");
		return "?";
	}
	return (PrintBinMap ? pbm.GetName() : "?");


}
