// 
// CSCDTSDriveDeskew.h
// Kurt R. Bunce
// April ?? 2008
// 
// Code Using the Wavecrest DTS to calibrate the driver timing of the Dpin96
// 
#if !defined( _CDCTEST_H_ )
#define _CDCTEST_H_

#include "CSCDynamicFormatLogic.h"
#include "map"
#include <string>
#include "string"
#include "CSCDts.h"
#include "climits"
#include <stdarg.h>
#include <sstream>
#include <iostream>
#include <stdio.h>
#include "CSCLimitCheckingLogger.h"
#include "CSCRelayBoard.h"
    


namespace CSC {
    namespace Diag {
	namespace Dpin96{
   
	class CSCDTSDriveDeSkew :  public CSCDynamicFormatLogic
		{
		public:
		    CSCDTSDriveDeSkew ( );
		    ~CSCDTSDriveDeSkew ( );
			void UpdateCharParameter();
		    teDiagResult Test ( );
		    void registerTask();
		    int runTask();
		    void utilSetTandF( void );
		    bool deskew_drive();
		    // void dts_grab_pulse( unsigned int uramStrartaddr );
		    DTS_STATUS setDtsMeasure(  unsigned int fmt );
		    DTS_STATUS dts_patstart_meas_patstop
                ( DtsMode mode, struct dtsMeasurements& Mes  );
		    DTS_STATUS setupDtsMeas(  unsigned int fmt );
		    // DTS_STATUS setupDtsMode( DtsMode mode );		    
		    DTS_STATUS dtsInitWideDsk( int measurements, double threshold );
		private:
		    int setUpUram(void); 
		    CSCDts*    m_pDts;
            CSCLimitCheckingLogger m_logJitter;
		    char* DeskewData;
            double measure
                (U32 ch, RtTgEdge edge, RtTgFmt fmt, DtsMode mode, const char *desc, 
                    CSCLimitCheckingLogger &log, CSCRelayBoard &Rbd, double cval = NOM_DRV_CAL / 51.2e9);
            double measure_DZ
                (U32 ch, RtTgEdge edge, const char *desc, CSCLimitCheckingLogger &log, CSCRelayBoard &Rbd);
            void setLevels( csc::UINT32 signalId, double vih, double vil );
            void levelsInit(double vi );
			double m_Period;
		};
	}
    }
}
		
#endif

