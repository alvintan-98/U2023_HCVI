//
// CSCDeskewValidation.h
// October 3, 2008
// Kurt Bunce
//
// Verification test for timing accuracy with data Logging
//

#if !defined( _CSC_DESKEW_VALIDATION_H )
#define _CSC_DESKEW_VALIDATION_H

#include "map"
#include <string>
#include "string"
#include "CSCRelayBoard.h"
#include "CSCDts.h"
#include "climits"
#include <stdarg.h>
#include <sstream>
#include <iostream>
#include <stdio.h>
#include "CSCLimitCheckingLogger.h"
#include "RelativeLimiter.h"
#include <set>

namespace CSC
{
    namespace Diag
    {
        namespace Dpin96
        {
            class CSCDeskewValidation : public CSCDynamicFormatLogic
            {
                typedef double DrvTimes[4][NUM_CH_D96];
                typedef vector<float> CmpTimes[4][4];
                typedef multiset <float> EpaSet;  //not currently used
    		    virtual void registerTask(void);
    		    virtual int runTask(void);
                teDiagResult Test (void);
                void UpdateCharParams();
                void getParams( void);
                bool m_logAll, m_32Meg, m_tdrRelays;

                int m_Use_DriveTDR_Values;
                int m_Meas_Drive_Skew;
                int m_Meas_Comp_Skew;

                bool m_firstCompPin;
                bool m_firstCompMeas;
                REAL m_baseCompMeas;
                U32 m_uchan;  //utility channel number

                CSCLimitCheckingLogger
                    m_logJitter, m_logEPAch, m_logNarEPA, m_logOTAch,
                    m_logNarOTA, m_logRawComp, m_logUtilChan;
                double m_slot_offset;
                double m_RF_offset;
                double measureDrive
                    (int tid, U32 ch, DtsMode mode, const char *desc, CSCDts &dts, CSCRelayBoard &Rbd);
                void compareCycle
                    (U32 *drv_vp, U32 *exp_vp, int eset, double per, RtTgEdge Td, RtTgEdge Te,
                        RtTgFmt exp, RtTgFmt psv, RtTgFmt drv, double wid, bool measCompWithUtil);
                void DriveLevels( U32 chan, double vih );
                void CompareLevels (U32 *vpl, double vol, double voh);
                void ConstantDriveHardware (void);
                void ConstantCompareHardware (bool measCompWithUtil);
                static const double m_period;
                bool m_singleActive;
                struct compareMeasList
                {
                    double m_wid;
                    // statCollector mel_ota, meh_ota;
                    CmpTimes mv_el, mv_eh;
                    RelativeLimiter ml_el, ml_eh;
                    compareMeasList (double wid);
                    double tweak_both (double spread);
                    virtual ~compareMeasList (void);
                };
                void logRelative
                    (const char *name, int tid, U32 *vpl, double *buf, double tweak, double spread);
                void logAllDrive
                    (const char *fmt, int tid, U32 *vpl, const DrvTimes &time, double tweak, double spread);
                void logAllCompare
                    (const char *fmt, int tid, U32 *vpl, CmpTimes &time, double tweak, double spread);
                void logAllCompareWidth
                    (const char *fmt, double wid, int tid, U32 *vpl, CmpTimes &time, double tweak, double spread);
                void logCompare
                    (int tid, U32 *vpl, double *buf, const double *d_times,
                     RelativeLimiter &lim, vector<float> &vec,
                     const char *desc, int drv, int cmp, double wid, bool narrow,
                     CSCRelayBoard &Rbd, bool measCompWithUtil);
                void measureCompare
                    (int tid, U32 *vpl, const DrvTimes &Tdh, const DrvTimes &Tdl,
                     compareMeasList &meas, CSCRelayBoard &Rbd, bool measCompWithUtil);
                teDiagResult Drive
                   (DrvTimes &Tdh, DrvTimes &Tdl, RelativeLimiter &lim, CSCRelayBoard &Rbd);
                teDiagResult Compare
                   (const DrvTimes &Tdh, const DrvTimes &Tdl, CSCRelayBoard &Rbd,
                    std::vector<compareMeasList> &vec, bool measCompWithUtil);
                teDiagResult TimeSequence (void);

                void setupUtilityChannel(RtTgFmt T1Fmt, double T1Time,
                                         RtTgFmt T2Fmt, double T2Time,
                                         RtTgFmt T3Fmt, double T3Time,
                                         RtTgFmt T4Fmt, double T4Time,
                                         RtTgFmt preCond = RT_FMT_DZ);  //Pre-condition level

                teDiagResult LogDriveEPA(const DrvTimes &Tdh, const DrvTimes &Tdl, RelativeLimiter &d_lim);
                teDiagResult LogCompareEPA(std::vector<compareMeasList> &vec);
                teDiagResult LogOTA(std::vector<compareMeasList> &vec);

            public:
                CSCDeskewValidation (int active);
                virtual ~CSCDeskewValidation (void);
            };
        }
    }
}
#endif // _CSC_DESKEW_VALIDATION_H
