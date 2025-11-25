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
// Module:  CheckerDLog.cxx
//
// Purpose: Source file that has functions for checker datalogger.
//
// History:
//          060131 -mpb- Rev. 1.0  Created
//          060303 -mpb- Rev. 1.1  Added function DisplayFailPins
//          060313 -mpb- Rev. 1.2  SPR 105949 - Added more functions.
//          060620 -mpb- Rev. 1.3  SPR 108619 - Added functions that accept test IDs.
//
////////////////////////////////////////////////////////////////////////////////////

#include "checker_dlog.hxx"

using namespace DCV;

#ifndef WIN32 //added for porting to ASLX
void CheckerDLog::HaltOnTest(const char *ho_msg, const char *test_msg)
{ HO_Test->create()->now(ho_msg, test_msg); }

void CheckerDLog::HaltOnError(const char *ho_msg, const char *test_msg)
{ HO_Error->create()->now(ho_msg, test_msg); }

void CheckerDLog::HaltOnTest(const char *bpText, const evR_DiagLoopDef *loopDefs, const int32 lpsize)
{ HO_Test->create()->now(bpText, loopDefs, lpsize); }

void CheckerDLog::HaltOnError(const char *bpText, const evR_DiagLoopDef *loopDefs, const int32 lpsize)
{ HO_Error->create()->now(bpText, loopDefs, lpsize); }
#endif // WIN32 //added for porting to ASLX

// ================================================================
// Int type functions
// ================================================================
void CheckerDLog::SetParameters(int32 target, int32 lower_bound, int32 upper_bound)
{
   if (DLOGint == NULL)
      InitChkrDLog();

   DLOGint->setTarget(target);
   DLOGint->setBounds(lower_bound, upper_bound);
}

boolean CheckerDLog::Equal(int32 chan, int32 testval, int32 target, const char *message)
{
   if (DLOGint == NULL)
      InitChkrDLog();

   DLOGint->setTarget(target);
   return(DLOGint->equal(chan, testval, message));
}


boolean CheckerDLog::Above(int32 chan, int32 testval, int32 target, const char *message)
{
   if (DLOGint == NULL)
      InitChkrDLog();

   DLOGint->setLower(target);
   return(DLOGint->above(chan, testval, message));
}


boolean CheckerDLog::Between(int32 chan, int32 testval, const char *message)
{
   if (DLOGint == NULL)
      InitChkrDLog();

   return(DLOGint->between(chan, testval, message));
}

/*
boolean CheckerDLog::Between(int32 testID, int32 chan, int32 testval, char *message)
{
   if (testID) ; //Dummy for now

   if (DLOGint == NULL)
      InitChkrDLog();

   return(DLOGint->between(chan, testval, message));
}
*/

boolean CheckerDLog::Between(int32 chan, int32 testval, int32 target, const char *message)
{
   if (DLOGint == NULL)
      InitChkrDLog();

   DLOGint->setTarget(target);
   return(DLOGint->between(chan, testval, message));
}

// ================================================================
// Float type functions
// ================================================================
void CheckerDLog::SetParameters(double target, double upper_bound, double lower_bound)
{
   if ((DLOGint == NULL) || (DLOGflt == NULL))
      InitChkrDLog();

   DLOGflt->setTarget(target);
   DLOGflt->setBounds(upper_bound, lower_bound);
}

boolean CheckerDLog::TestFloat(int32 chan, double testval, const char *message)
{
   if (DLOGflt == NULL)
      InitChkrDLog();

   return(DLOGflt->between(chan, message, testval));
}


void CheckerDLog::SetPinFail(int32 chan)
{
   if ((DLOGint == NULL) || (DLOGflt == NULL))
      InitChkrDLog();

   DLOGflt->fail(chan);
   DLOGint->fail(chan);
}
void CheckerDLog::SetTestTitle(const char *title, dlogType dlogType)
{
   if ((DLOGint == NULL) || (DLOGflt == NULL))
      InitChkrDLog();

   DLOGint->displayTestTitle(title);
}


void CheckerDLog::DispSubTitle(const char* subTitle, dlogType dlogType)
{
   if ((DLOGint == NULL) || (DLOGflt == NULL))
      InitChkrDLog();

   DLOGint->displaySubTitle(subTitle);
}


void CheckerDLog::SetFormat(DiagValueFormat fmt)
{
   if ((DLOGint == NULL) || (DLOGflt == NULL))
      InitChkrDLog();

   switch(fmt)
   {
      case DecimalFormat:
      case HexFormat16:
      case HexFormat:    // 32 bit
      DLOGint->set(fmt);
      break;
      case FloatFormat:
      case EngNotFormat:
      DLOGflt->set(fmt);
      break;
   }
}


void CheckerDLog::Printf(const char *str)
{
   if ((DLOGint == NULL) || (DLOGflt == NULL))
      InitChkrDLog();

   DLOGint->printf(str);
}

void CheckerDLog::InitChkrDLog()
{
   if (DLOGflt == NULL)
   {
      DLOGflt = new DiagCriteriaFlt;
      DLOGflt->setAttributeColumnWidth(20);
   }

   if (DLOGint == NULL)
   {
      DLOGint = new DiagCriteriaInt;
      DLOGint->setAttributeColumnWidth(20);
   }

#ifndef WIN32 //added for porting to ASLX
   if (HO_Test == NULL)
   { HO_Test = HO_Test->create(); }

   if (HO_Error == NULL)
   { HO_Error = HO_Error->create(); }
#endif // WIN32 //added for porting to ASLX
}


CheckerDLog &CheckerDLog::operator=(const CheckerDLog &)
{
   return(*this);
}


CheckerDLog::CheckerDLog()
{
   DLOGflt = NULL;
   DLOGint = NULL;
#ifndef WIN32 //added for porting to ASLX
   HO_Test = NULL;
   HO_Error = NULL;
#endif // WIN32 //added for porting to ASLX
}


CheckerDLog::~CheckerDLog()
{
#ifndef WIN32 //added for porting to ASLX
   if (HO_Test)  HO_Test->kill();
   if (HO_Error) HO_Error->kill();
#endif // WIN32 //added for porting to ASLX
   if (DLOGflt)
   {
      delete DLOGflt;
      DLOGflt = NULL;
   }
   if (DLOGint)
   {
      delete DLOGint;
      DLOGint = NULL;
   }
}

CheckerDLog DLog;  //Instatiate class
