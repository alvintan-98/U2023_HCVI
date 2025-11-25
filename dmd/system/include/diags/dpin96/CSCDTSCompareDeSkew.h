#if !defined( _CSCCOMPARE_SIDE_SKEW_H )
#define _CSCCOMPARE_SIDE_SKEW_H

/**********************************************************************
 * Module:	CSCCompareSideWideSkew.h                                             
 *                                                                    
 * Author:	Ovi Chitayat
 *		Copyright 2007, Credence Systems Corporation              
 *                                                                    
 * Purpose:	This header file contains class definitions for
 *		the tool to measure compare side skew for ALL dpin96
 *		channels (all present instruments). 
 *                                                                     
 * Notes:	This code developed based on Drive Side Wide skew validation
 *		tool co-developed by Belayneh Z. and M Kanyi.
 **********************************************************************/

#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <map>
#include <set>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include "climits"
#include <stdarg.h>
#include <stdio.h>
#include "CSCDynamicFormatLogic.h"
#include "map"
#define DTS_DSK_PTOP 2.0

namespace CSC {
    namespace Diag {
	namespace Dpin96{
   
	class CSCDTSCompareDeSkew :  public CSCDynamicFormatLogic
		{
		public:		    
		    CSCDTSCompareDeSkew ( );
		    ~CSCDTSCompareDeSkew ( );
		    void registerTask();
		    int runTask();
        private:
		    void utilSetTandF( );
		    bool deskew_compare();
		    void compareSideSkewCallBack (csc::UINT32 *fails);
            static void searchCallBack(csc::UINT32 * fails );
		    int setUpUram(void); 
		    char* DeskewData;
		    void initSearch();
            void search_EL 
                (const char *desc, teTaskResult &result, double prop_del, double vmid);
            void search_EH 
                (const char *desc, teTaskResult &result, double prop_del, double vmid);
            void search_any (const char *desc, teTaskResult &result, double prop_del);
		    double levels();
		    teDiagResult Test ( );
			int allPins ;
            RtAddress cb_addr; 
            RtTgFmt cb_fmt;
            // static const utility_channel sigUtil = Util_Ch0;
            U32 m_uch;
		};
	}
    }
}
		
#endif

