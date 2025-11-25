////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  CheckerDLog.hxx
//
// Purpose: Include file that defines datalogger for checkers.
//
// History:
//          060123 -mpb- Rev. 1.0  Created
//          060303 -mpb- Rev. 1.1  Added function DisplayFailPins
//          060313 -mpb- Rev. 1.2  SPR 105949 - Added more functions.
//
////////////////////////////////////////////////////////////////////////////////////

#ifndef CHECKER_DLOG_HXX
#define CHECKER_DLOG_HXX

#ifndef WIN32 //added for porting to ASLX
#if !defined(breakOnFail_hxx)
#include <breakOnFail.hxx>
#include "include/RunTimeData.hxx"
#endif

#if !defined(breakInTest_hxx)
#include <breakInTest.hxx>
#endif
#endif // WIN32 //added for porting to ASLX

#include <diagCriteria.hxx>

class DCV_DATALOG_DLL CheckerDLog

{
   private:
#ifndef WIN32 //added for porting to ASLX
      BreakInTest *HO_Test;
      BreakOnFail *HO_Error;
#endif // WIN32 //added for porting to ASLX

      DCV::DiagCriteriaFlt *DLOGflt;
      DCV::DiagCriteriaInt *DLOGint;

   public:

      enum dlogType
      {
         dlogIntType,
         dlogFltType
      };

#ifndef WIN32 //added for porting to ASLX
      void HaltOnTest(const char *ho_msg, const char *test_msg  = NULL);
      void HaltOnError(const char *ho_msg, const char *test_msg  = NULL);

      void HaltOnTest(const char *bpText, const evR_DiagLoopDef *loopDefs, const int32 lpsize);
      void HaltOnError(const char *bpText, const evR_DiagLoopDef *loopDefs, const int32 lpsize);
#endif // WIN32 //added for porting to ASLX

      //Int type functions
      void SetParameters(int32 target, int32 lower_bound, int32 upper_bound);

      boolean Equal(int32 chan, int32 testval, int32 target, const char *message);

      boolean Above(int32 chan, int32 testval, int32 target, const char *message);

      boolean Above(int32 testID, int32 chan, int32 testval, int32 target, const char *message);

      boolean Between(int32 chan, int32 testval, const char *message);
//      boolean Between(int32 testID, int32 chan, int32 testval, char *message);

      boolean Between(int32 chan, int32 testval, int32 target, const char *message);
      boolean Between(int32 testID, int32 chan, int32 testval, int32 target, const char *message);

      //Float type functions
      void SetParameters(double target, double lower_bound, double upper_bound);
      boolean TestFloat(int32 chan, double testval, const char *message);

      
      //Generic functions
      void SetPinFail(int32 chan);


      void SetTestTitle(const char *title, dlogType dlogType = dlogIntType);

      void DispSubTitle(const char* subTitle, dlogType dlogType = dlogIntType);

      void SetFormat(DiagValueFormat fmt);

      void DisplayTestSummary();

      void DisplayFailPins();

      void Printf(const char *str = " ");

      void InitChkrDLog();

      int setTestIDIncrement(int new_increment) {
         if (DLOGint != NULL) return(DLOGint->setTestIDIncrement(new_increment));
         if (DLOGflt != NULL) return(DLOGflt->setTestIDIncrement(new_increment));
         return 0;
      };
      CheckerDLog &operator = (const CheckerDLog &);

      CheckerDLog();
      ~CheckerDLog();
};

extern CheckerDLog DLog;  //Diag Datalogger Object

#endif

