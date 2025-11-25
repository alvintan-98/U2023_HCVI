#pragma once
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
#include <set>
#include <map>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include "Dpin96TimingTestBaseClass.h"
#include "climits"
#include <stdarg.h>
#include <stdio.h>

#define DTS_DSK_PTOP 2.0

namespace CSC {
    namespace Diag {
	namespace Dibu{
   
	class CSCCompareSideWideSkew :  public Dpin96TimingTestBaseClass
		{
		public:		    
		    CSCCompareSideWideSkew(unsigned int slot, CTaskBase *DCInterface);
		    ~CSCCompareSideWideSkew ( );
		    void Test ( );
		    void registerTask();
		    int runTask();
		    void setFsetTset(unsigned int signal,  unsigned int fmt);
		    void utilSetTandF( unsigned int sigUtil, unsigned int fmt );
		    int c2C_wide_validate(CSCDpin96CompCalMode CalMode);
		    void compareSideSkewCallBack (csc::UINT32 *fails);
		private:
		    int setUpUram(unsigned int      pageData, unsigned int      uramaddr ); 
		    CTaskBase  *m_DCInterface;
		    char* DeskewData;
		    void initSearch();
		    double levels(bool term);
		};
	}
    }
}
		
#endif

