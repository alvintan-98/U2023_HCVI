//-----------------------------------------------------------------------------
//
//  Module : dctm_class_DNL2INL.cxx
//  Purpose: source file for dctm_DNL2INL class
//
//-----------------------------------------------------------------------------
// Class to facilitate DCTM DNL2INL calibration using double bucking technique

#ifndef _DCTM_DNL2INL_HXX_
#define _DCTM_DNL2INL_HXX_


#include <diagDlogHelper.h>

#include "dctm_dcv_connections.h"
#include "DcvSync.h"

// Class definition
class DNL2INL
{
private:
    diagDlogHelper*  _pDlog;        // datalog helper class
    DCV::DiagCriteriaFlt  _DlogF;        // Singleton
//    StiMeterMan* _pMeterManDriver;  // Set in constructor
    Dctm* _pDctmDriver;             // Set in constructor
    //StiSba* _pSbaDriver;            // Set in constructor
    //int _SbaSlot;                   // Set in constructor
    DcvSync* _g_sync;
    double _MaxSrcRngV[4];          // Set in constructor
    bool _IsTesterSimulated;     // Set in constructor
    int _CoarseDacNumBits;          // Set in constructor & ConfigSourceAndBuck
    int _SlotNum;                   // Set in constructor & ConfigSourceAndBuck
    int _SourceChanNum;             // Set in constructor & ConfigSourceAndBuck
    int _BuckChanNum;               // Set in constructor & ConfigSourceAndBuck
    int _MeasChanNum;               // Set in constructor & ConfigSourceAndBuck
    int _RangeNum;                  // Set in constructor & ConfigSourceAndBuck
    double _MaxSourceRangeV;        // Set in constructor & ConfigSourceAndBuck
    double _IdealLsbV;              // Set in constructor & ConfigSourceAndBuck
    double _ActualLsbV;             // Set in constructor to _IdealLsbV & determined in GetDNLErr():
    bool _EnableDNL2INLDebugMode;
public:
    DNL2INL( diagDlogHelper* pDlog,/* StiMeterMan* pmetermandriver,*/ Dctm* pdctmdriver, /*StiSba* psbaDriver,  int sbaSlot,*/ DcvSync* gsync, bool istestersimulated, bool enableDNL2INLDebugMode );
    ~DNL2INL();
    bool SetSourceAndBuckRanges( int rng, DCTM_DSRC_DIFF_MODE diffmode, int coarsedacnumbits = 16 );
    bool ConfigSourceAndBuckCompare( int slot, int chan, DctmDcvConnections* pDctmDcvConnect, DctmDcvConnectionModeEnum connectMode);
    double* GetINLDNLCompareErr( int numpoints, int numsamples, double secsettling, int setBreakTestPoint=-1, int breakInlDnl=0);
    bool EndpointAdjust( double* pHiINLErrArray );
    int GetBuckChanNum();

};

#endif  // _DCTM_DNL2INL_HXX_
