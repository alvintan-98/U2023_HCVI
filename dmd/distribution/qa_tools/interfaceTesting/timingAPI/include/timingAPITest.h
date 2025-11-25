#ifndef _H_TIMING_API_TEST
#define _H_TIMING_API_TEST
//*******************************************
//
// timingAPITest.h
//
// Description:
// 	Class of test methods for the Diamond timing API
//
// Revision History:
// 	9/24/03		dh	initial
//
//------------------------------------------------
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "CscDmd.h"

const int NUM_TIMING_GROUPS = 3;
const int NUM_WFT = 2;
const int CHAR_BUF_SIZE  = 100;

class TP_timingAPITest
{
 public:
	TP_timingAPITest();
	~TP_timingAPITest();

	bool createTimingGroups( char *message );
	bool checkTimingGroupNames( char *message );
	bool removeTimingGroups( char *message );
	bool createWFT( char *message );
	bool removeWFT( char *message );
	bool checkWFTNames( char *message );

	bool removeAll( char *message );

 private:
	std::ofstream			m_testLog;
	char 				*m_timingNames[ NUM_TIMING_GROUPS ];
	CSCTimingInterface		*m_timing[ NUM_TIMING_GROUPS ];
	char				*m_wftNames[ NUM_WFT ];
	CSCWaveformTableInterface	*m_wft[ NUM_TIMING_GROUPS ][ NUM_WFT ];
};



#endif 
