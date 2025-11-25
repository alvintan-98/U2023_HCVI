
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCLimitCheckingLogger.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
//
// Date:
// Author:
//
// Description:
//
//
// 08/08/08 KB: Created.

#ifndef _CSCLIMITCHECKINGLOGGER_H__
#define _CSCLIMITCHECKINGLOGGER_H__

#include "CSCDynamicFormatLogic.h"
#include "Dpin96TimingTestBaseClass.h"
// #include "CSCInstrumentTypes.h"

namespace CSC
{
    namespace Diag
    {
        // A limit checker supports calls to LogMessage that are nice to pivot tables
        // and check data log values against limits.  It provides a level parameter
        // and tracks a return result.  The first character of the units string also
        // tells it a scaling factor
        class CSCLimitCheckingLoggerBase
        {
            const char *m_unit;
            double m_scale, m_lim1, m_lim2;
            bool m_again;
            virtual const char *slot_name(void) = 0;
            virtual void set_slot (U32 ch) = 0;
            virtual void set_bad (void)= 0;
            virtual void set_chan_ok (U32 ch, bool ok)= 0;
            void report (bool ok);
            bool unck_log (const int id_inc,std::stringstream &os, double val);
            bool unck_log_chan (const int id_inc, const char *desc, U32 ch, double val);
        protected:
            bool base_log (const int id_inc, const char *desc, U32 *vplist, double *vallist);
            // bool base_log (std::stringstream &os, U32 *vplist, double *vallist);
            bool base_log (const int id_inc,std::stringstream &os, double val);
        public:
            CTaskBase *pBase;

            CSCLimitCheckingLoggerBase
                (CTaskBase *pB, double lim1, double lim2, const char *unit);
            bool log_chan (const int id_inc, std::stringstream &os, U32 ch, double val);
            bool log_chan (const int id_inc, const char *desc, U32 ch, double val);

            virtual ~CSCLimitCheckingLoggerBase() {}
        };
        class CSCLimitCheckingLogger : public CSCLimitCheckingLoggerBase
        {
            bool m_bad;
            CSCDynamicFormatLogic *pDFL;
            static bool new_chan [NUM_CH_D96];
            // virtual bool unck_log_chan (const char *desc, U32 ch, double val);
            virtual const char *slot_name(void);
            virtual void set_slot (U32 ch) { };
            virtual void set_bad (void);
            virtual void set_chan_ok (U32 ch, bool ok);
        public:
            CSCLimitCheckingLogger
                (CSCDynamicFormatLogic *pB, double lim1, double lim2, const char *unit);
            static void initChannelResults (void);
            teDiagResult result (teDiagResult prev = keCalDiagPass);
            void reset(void);
            bool log (const int id_inc, std::stringstream &os, U32 *vplist, double *vallist);
            bool log (int id, const char *desc, U32 *vplist, double *vallist);
            bool log (const int id_inc,std::stringstream &os, double val);
        };
        class CSCMultiSlotLimitLogger : public CSCLimitCheckingLoggerBase
        {
            // virtual bool unck_log_chan (const char *desc, U32 ch, double val);
            virtual const char *slot_name(void);
            virtual void set_slot (U32 ch);
            virtual void set_bad (void);
            virtual void set_chan_ok (U32 ch, bool ok);
            struct slot_item
            {
                STargetLocation *slot;
                bool new_chan [NUM_CH_D96];
            };
            static slot_item m_slot_map[csc::NUMINSTRUMENTS];
            static int m_NumTargets;
            static STargetLocation *m_parrTargets;
            CTaskBase &m_base;
            Dpin96TimingTestBaseClass &m_tt_base;
            slot_item *m_cur_slot;
            STargetLocation *m_targloc;
        public:
            CSCMultiSlotLimitLogger
                (CTaskBase *base, Dpin96TimingTestBaseClass *tt_base,
                    double lim1, double lim2, const char *unit);
            static bool GetAllTargetsLocation
                (CTaskBase *pBase, int *pNumTargets, STargetLocation **parrTargets);
//            static void initChannelResults (void);
//            teDiagResult result (teDiagResult prev = keCalDiagPass);
//            void reset(void);
            bool log (const int id_inc,std::stringstream &os, U32 *vplist, double *vallist);
            bool log (const int id_inc,const char *desc, STargetLocation &slot, double val);
            bool log (const int id_inc,std::stringstream &os, STargetLocation &slot, double val);
        };
    } // namespace Diag
} // namespace CSC
#endif // _CSCLIMITCHECKINGLOGGER_H__
