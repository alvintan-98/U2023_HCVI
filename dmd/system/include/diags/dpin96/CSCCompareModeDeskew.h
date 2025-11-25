
#if !defined( _CSCCOMPARE_MODE_DESKEW_H )
#define _CSCCOMPARE_MODE_DESKEW_H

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

#include "map"
#include <string>
#include "string"
#include "CSCRT_SearchBase.h"
#include "CSCLimitCheckingLogger.h"
#include "CSCRelayBoard.h"
    

namespace CSC {
    namespace Diag {
	namespace Dpin96{
   
	class CSCCompareModeDeskew :  public CSCDynamicFormatLogic
		{
		private:
			bool simulation;
		public:		    
		    CSCCompareModeDeskew ( );
		    ~CSCCompareModeDeskew ( );
		    void registerTask();
		    int runTask();
			void UpdateCharParameter();
        private:
            class CvalSearch : public CSCRT_SearchBase
            {
                RtAddress m_addr; 
                RtTgFmt m_fmt;
                CSCCompareModeDeskew *m_pMom;
                virtual void Callback (csc::UINT32 *fails);
            public:
                CvalSearch 
                    (CSCCompareModeDeskew *pMom, U32 *vplist, RtTgFmt fmt, 
                        double cent = -1);
                virtual ~CvalSearch();
                double GoWith (RtTgEdge edge);
            };
		    void utilSetTandF( );
		    bool deskew_compare();
		    int setUpUram(void); 
            double search_any 
                (const int id_inc, RtTgEdge edge, const char *desc, CvalSearch &srch, CSCRelayBoard &Rbd);
            void rise_mode 
                (const int id_inc, const char *desc, U32 ch, OneTimingEdgeTypeAcCalValues &tma, CSCRelayBoard &Rbd);
            double fall_mode 
                (const int id_inc, const char *desc, U32 ch, OneTimingEdgeTypeAcCalValues &tma, 
                 CSCRelayBoard &Rbd, double center = -1);
		    double levels();
		    teDiagResult Test ( );
			int allPins ;
            CSCLimitCheckingLogger m_log;
            U32 m_uch;
            // static const utility_channel sigUtil = Util_Ch0;
		};
				
	}
    }
}
		
#endif // _CSCCOMPARE_MODE_DESKEW_H
