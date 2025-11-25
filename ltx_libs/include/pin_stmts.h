/*******************************************************************
**
**   pin_stmts.h -- Generic 'pin' statements parsing.
**
**   Copyright 1998, LTX Corporation, Westwood, MA
**
*******************************************************************/

#ifndef PIN_STMTS_H
#define PIN_STMTS_H

#include "include/ltx_std.h"

enum
    {
        tvPinList             = BIT0, /* Some of these could be combined. */
        tvTestValMSA          = BIT1,
        tvLoValMS             = BIT2,
        tvLoValMSA            = BIT3,
        tvHiValMS             = BIT4,
        tvHiValMSA            = BIT5,
        tvUnitsSpecified      = BIT6,
        tvAlarmSpecified      = BIT7,
        tvAlarmMS             = BIT8,
        tvAlarmMSA            = BIT9,
        tvFailSpecified       = BIT10,
        tvFailMS              = BIT11,
        tvFailMSA             = BIT12,
        tvCommentSpecified    = BIT13,
        tvCommentSpecifiedA   = BIT14,
        tvInstrumentSpecified = BIT15,
        tvTestIDSpecified     = BIT16,
        tvTestIDSpecifiedA    = BIT17,
        tvLoSpecified         = BIT18,
        tvPin                 = BIT19,
        tvOrFailSpecified     = BIT20,
        tvHiSpecified         = BIT21,
        tvUnitsSpecifiedA     = BIT22,
        tvInstrumentSpecifiedA= BIT23,
        tvBinObjectSpecified  = BIT24,
        tvLoValA              = BIT25,
        tvHiValA              = BIT26,
        tvLoSuppress          = BIT27,
        tvLoSuppressA         = BIT28,
        tvHiSuppress          = BIT29,
        tvHiSuppressA         = BIT30,
        tvBinObjectSpecifiedA = BIT31
    };

enum    /* 2nd option word for test_value */
    {
        tvTestValA            = BIT0,
        tvTestValMS           = BIT1,
        tvFailA               = BIT2,
        tvAlarmA              = BIT3,
        tvTestValAoMS         = BIT4
    };

#define TWO_OPT_CODE  (tvLoValMS + tvLoValMSA)

enum { acPinList           = BIT0,
       acDeactivate        = BIT1 };

enum { asList              = BIT0,
       asDeactivate        = BIT1 };

enum { cmPinList             = BIT0,
       cmDefaultSpecified    = BIT1,
       cmElemPerPinSpecified = BIT2 };

enum { vxFailed       = BIT0, /* Some of these could be combined. */
       vxPassed       = BIT1,
       vxPassFailBool = BIT2,
       vxCPA          = BIT3,
       vxDPA          = BIT4,
       vxFailCount    = BIT5, 
       vxCycle        = BIT6,
       vxFailChan     = BIT7,
       vxComment      = BIT8 };

#ifdef  _LTX_CXX
//
// ltx2 only section below...
//
#include <assert.h>

#include "include/ltx2.h"	     
#include "/vobs/ltx_libs/util/ltx_trans_path.h"
#include "/vobs/ltx_libs/include/ltx_std.h"

class PinStmts
{
  public:

	PinStmts()
        { assert(FALSE); }
 	~PinStmts()
        { assert(FALSE); }

    static VOID parseActivateSite(STMT *s, BOOL bDeactivate);
    static VOID parseActivateConnection(STMT *s, BOOL bDeactivate);
    static VOID parseTestValue(STMT *s);
    static VOID parseConvertMultisite(BOOL func, STMT *s);

  private:

    PinStmts(const PinStmts & /* source */)
        { assert(FALSE); }
};

#endif /* _LTX_CXX */
#endif /* PIN_STMTS_HXX */
