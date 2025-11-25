

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TestFlags.hxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 02/19/04 19:58:17
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TestFlags.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TestFlags.cxx                    ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First releae of TestFlags            ***/
/***        1.2     05/27/02    Update SummaryBins to Pass/Fail      ***/
/***  dvo   1.3     06/16/02    Clean up unused stuff from Mega      ***/
/***  msh   1.4     11/26/03    Add multiple-include guard.          ***/
/***                                                                 ***/
/***********************************************************************/

#if !defined(_TESTFLAGS_HXX_)
#define _TESTFLAGS_HXX_


typedef unsigned char	TestFlagValues;
const int				min_TestFlagValues = 0;
const int				max_TestFlagValues = 1;
enum SummaryType
{
	LotSegment,
	LotTotal,
	last_SummaryType
};
enum SummaryBinType
{
    FailBin,
    GoodBin,
    last_SummaryBinType
};


#endif // _TESTFLAGS_HXX_
