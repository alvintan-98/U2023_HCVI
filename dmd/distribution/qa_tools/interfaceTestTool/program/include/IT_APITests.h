#ifndef IT_APITESTS_H_HEADER_INCLUDED_BFB198F2
#define IT_APITESTS_H_HEADER_INCLUDED_BFB198F2

#include "IT_CommonDefs.h"

//##ModelId=404E6D1E03E6
class IT_APITests
{
 public:
	//##ModelId=404E6EB400A2
    	IT_APITests();
    	//##ModelId=404E6EB4011A
    	~IT_APITests();

	//
	// for unit test
	//
	//##ModelId=404E6D7C0200
    	IT_TEST_RESULTS testTemplate( bool verbose, bool offline );
    	//##ModelId=404FC2630161
	IT_TEST_RESULTS	ut_Pass( bool verbose, bool offline );
    	//##ModelId=404FC2630189
	IT_TEST_RESULTS	ut_Fail( bool verbose, bool offline );
    	//##ModelId=404FC26301B1
	IT_TEST_RESULTS	ut_SegFault( bool verbose, bool offline );
    	//##ModelId=4050A51600DF
	IT_TEST_RESULTS	ut_VerboseMode( bool verbose, bool offline );
    	//##ModelId=407722D100C5
	IT_TEST_RESULTS ft_Indy_1( bool verbose, bool offline );
    	//##ModelId=407722D10115
	IT_TEST_RESULTS ft_Indy_2( bool verbose, bool offline );
    	//##ModelId=407722D10147
	IT_TEST_RESULTS ft_Indy_3( bool verbose, bool offline );
    	//##ModelId=407722D10183
	IT_TEST_RESULTS ft_Indy_4( bool verbose, bool offline );
    	//##ModelId=407722D101B5
	IT_TEST_RESULTS ft_Inter1_1( bool verbose, bool offline );
    	//##ModelId=407722D101F1
	IT_TEST_RESULTS ft_Inter1_2( bool verbose, bool offline );
    	//##ModelId=407722D1022D
	IT_TEST_RESULTS ft_Inter1_3( bool verbose, bool offline );
    	//##ModelId=407722D10269
	IT_TEST_RESULTS ft_Inter1_4( bool verbose, bool offline );
    	//##ModelId=407722D102A5
	IT_TEST_RESULTS ft_Inter1_5( bool verbose, bool offline );
    	//##ModelId=407722D102EB
	IT_TEST_RESULTS ft_SF_NoStr_1( bool verbose, bool offline );
    	//##ModelId=407722D10328
	IT_TEST_RESULTS ft_SF_NoStr_2( bool verbose, bool offline );
    	//##ModelId=407722D1036E
	IT_TEST_RESULTS ft_SF_NoStr_3( bool verbose, bool offline );
    	//##ModelId=407722D103B4
	IT_TEST_RESULTS ft_SF_1Str_1( bool verbose, bool offline );
    	//##ModelId=407722D20012
	IT_TEST_RESULTS ft_SF_1Str_2( bool verbose, bool offline );
    	//##ModelId=407722D20058
	IT_TEST_RESULTS ft_SF_1Str_3( bool verbose, bool offline );
    	//##ModelId=407722D2009E
	IT_TEST_RESULTS ft_SF_1Str_4( bool verbose, bool offline );
};

#endif /* IT_APITESTS_H_HEADER_INCLUDED_BFB198F2 */
