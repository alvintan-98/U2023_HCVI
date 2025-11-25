#if !defined( _CDCTEST_H_ )
#define _CDCTEST_H_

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
#include "Dpin96TimingTestBaseClass.h"
#include "CSCDts.h"
#include "climits"
#include <stdarg.h>
#include <stdio.h>


#define DTS_DSK_PTOP 2.0
#define MODULE_QTY 2

namespace CSC {
    namespace Diag {
	namespace Dibu{

	class CSCACWideSkew :  public Dpin96TimingTestBaseClass
		{
		public:

		    CSCACWideSkew (CTaskBase *DCInterface);

		    ~CSCACWideSkew ( );

		    void Test ( );

		    void registerTask();

		    int runTask();

		    void setTsetFsetPer( unsigned int edge, unsigned int fmt );

		    void utilSetTandF( unsigned int sigUtil );

		    int c2C_wide_validate();

		    // void dts_grab_pulse( unsigned int uramStrartaddr );

		    DTS_STATUS setDtsMeasure(  unsigned int fmt );

		    DTS_STATUS dts_patstart_meas_patstop( DtsMode mode, struct dtsMeasurements& Mes  );

		    DTS_STATUS setupDtsMeas(  unsigned int fmt );

		    // DTS_STATUS setupDtsMode( DtsMode mode );

		    DTS_STATUS dtsInitWideDsk( int measurements, double threshold );

		private:
		    int setUpUram(unsigned int      pageData, unsigned int      uramaddr );

		    int WSstats(bool bypassSlotSkew);

            void ldBoardPower (bool on);

		private:
		    CSCDts*    m_pDts;

		    CTaskBase  *m_DCInterface;

		    char* DeskewData;

            bool m_actMods[MODULE_QTY];
		};
	}
    }
}

#endif
