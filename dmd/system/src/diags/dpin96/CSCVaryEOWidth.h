
//
//******************************************************************************
  //
  //    CSCVaryEOWidth.h
  // 	Channel to Channel Deskew Verification class with pulse width variation
  //
  //------------------------------------------------------------------------------
  //
  //    Copyright(c) Credence Systems Inc., 2008
  //
  //------------------------------------------------------------------------------


#if !defined( __CSC_VARY_EO_WIDTH_CAL_H__ )
#define __CSC_VARY_EO_WIDTH_CAL_H__

#include "CSCDynamicFormatLogic.h"

namespace CSC {
    namespace Diag {
        class CSCVaryEOWidth  : public CSCDynamicFormatLogic{
        private:
            int runTask();
            void registerTask();
            teDiagResult Test();
            bool test_wid (const int id_inc,double width, double vterm);
            bool test_ecomb (const int id_inc,double width, double vterm, int ec, RtTgEdge drv, RtTgEdge cmp);
            void test_fmt (RtTgFmt df, double vterm, double *buf);
            static void callback (UINT *fails);
            void parseTestParameters();
			void UpdateCharParams();
            teDcAnswer promptForDIB();
        private:
            static SEARCH srch;
            static CSCKalosRT *spRT;
            static RtTgEdge srch_edge;
            int allPins, m_active;
            bool m_vary_wid;
            std::vector<double> widthSteps;
            std::vector<double> edgeLimits;
            int currentWidthRange;
            double limitFactor;
            bool simulation;
        public:
            static const int NumWidthRanges = 4;
            CSCVaryEOWidth(int active, bool vary_wid);
            ~CSCVaryEOWidth();
        };
    } // namespace Diag
} // namespace CSC

#endif // __CSC_VARY_EO_WIDTH_CAL_H__
