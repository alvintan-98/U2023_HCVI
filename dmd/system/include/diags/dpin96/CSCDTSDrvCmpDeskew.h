
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDTSDrvCmpDeskew.h $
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
// 08/15/08 KB: Created.

#ifndef _CSCDTSDRVCMPDESKEW_H__
#define _CSCDTSDRVCMPDESKEW_H__

#include "CSCLimitCheckingLogger.h"
#include "CSCRT_SearchBase.h"
#include "CSCRelayBoard.h"


namespace CSC
{
    namespace Diag
    {
        namespace Dpin96
        {
            class CSCDTSDrvCmpDeskew: public CSCDynamicFormatLogic
            {
                CSCLimitCheckingLogger m_log;
                virtual int runTask(void);
                virtual void registerTask(void);
                teDiagResult Test(void);
                teDiagResult TryIt(void);
                teDiagResult sequenceOk (void);
        		// time_t calValueOk
        		//     (teDiagResult &result, BaseCalStruct &cal, time_t tmin,
                //         char *name, stringstream &os);
                double wideFall
                    (const int id_inc, CSCDpin96CompCalMode cal, U32 *vpl, const char *desc, CSCRelayBoard &Rbd);
                double narrowFall
                    (const int id_inc, CSCDpin96CompCalMode cal, U32 *vpl, const char *desc, CSCRelayBoard &Rbd, double center);
                double riseEdge (const int id_inc, U32 *vpl, const char *desc, CSCRelayBoard &Rbd);
                void cycle
                    (U32 *drv_vp, U32 *exp_vp, int eset, double per,
                        RtTgEdge Td, RtTgEdge Te,
                        RtTgFmt exp, RtTgFmt psv, RtTgFmt drv, double wid, CSCRelayBoard &Rbd);
                void bumpCalData (const int id_inc ,OneTimingEdgeTypeAcCalValues &cal, double bump, const char *desc);
                // void bumpDrvCalData (OneTimingEdgeTypeAcCalValues &cal);
                void clr_fset (U32 *vpl);
                void constantHardware(void);
                class DCDSearch : protected CSCRT_SearchBase
                {
                    RtTgEdge m_cmp;
                    int m_calls;
                    virtual void Callback (csc::UINT32 *fails);
                public:
                    void GoWith (REAL *sval, const RtTgEdge cmp);
                    void narrow (double center);
                    double adjust (double sum);
                    DCDSearch (CSCKalosRT *pRT, U32 *vpl);
                    virtual ~DCDSearch (void);
                };
                double edge
                    (const int id_inc, U32 *vpl, RtTgFmt exp1, RtTgFmt psv, RtTgFmt exp2, DCDSearch &srch,
                        const char *dirName, const char *desc, CSCRelayBoard &Rbd, double wid = 100e-9);
            public:
                CSCDTSDrvCmpDeskew(void);
                virtual ~CSCDTSDrvCmpDeskew(void);
			private:
				bool simulation;
            };

        } // namespace Dpin96
    } // namespace Diag
} // namespace CSC

#endif // _CSCDTSDRVCMPDESKEW_H__
