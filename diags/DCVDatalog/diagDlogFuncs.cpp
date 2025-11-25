//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: diagDlogFuncs.cxx
// Created: Jun 16, 2005
// Description:
//
#include <diagCriteria.hxx>
#include <string>                       // for std::string

using namespace DCV;


////////////////////////////////////////////////////////////
// dcv_DLog()
// Datalog the result of a test.
// Pass TR_NO_FLOAT for either limit to disable that limit.
// If both min and max are provided, passing is between min and max.
// If only min is provided, passing is above min.
// If only max is provided, passing is below max.
// Returns TRUE if the test passes, FALSE if the test fails (or invalid parameters).
//

// double version (also works for integers)
bool dcv_DLog (
    int          testINumber,
    const char  *testName,
    double       value,
    double       lower,
    double       upper,
    STI_UNITS    units,
    const char  *comment,
    int          pin,
    int          slot
)
{
   double target = TR_NO_FLOAT;

   DLOG_UNIT_ENUM baseUnit = DiagNotation::StiUnit_to_DlogUnit(units);

   std::string combined_comments = testName ? testName : "";
   if (comment && *comment) {
      if (!combined_comments.empty())
         combined_comments += ":";
      combined_comments += comment;
   }
   comment = combined_comments.c_str();

   DiagCriteriaFlt criteria;
   bool pass = criteria.DLog(
        /* int              testID         */ testINumber,
        /* int              slot           */ slot,
        /* int              channel        */ pin,
        /* double           value          */ value,
        /* double           expected       */ target,
        /* double           loLimit        */ lower,
        /* double           hiLimit        */ upper,
        /* DLOG_SCALE_ENUM  displayScaling */ DLOG_SCALE_AUTO,
        /* DLOG_UNIT_ENUM   baseUnit       */ baseUnit,
        /* char            *comment        */ comment
        /* int              numDigits      */ /* default */
        /* STDF_RATIO_ENUM  stdfRatio      */ /* default */
    );
    return pass;

} // end dcv_DLog(tnum,tnam,dvalue,dlower,dupper,units,comment,pin,slot)


// int version
// Converts the parameters and calls the "double" overload of this function
bool dcv_DLog (int testINumber, const char * testName, int value,
               int lower, int upper, STI_UNITS units, const char *comment, int pin, int slot)
{
    double dbl_value = (value == TR_NO_INT) ? TR_NO_FLOAT : static_cast<double>(value);
    double dbl_lower = (lower == TR_NO_INT) ? TR_NO_FLOAT : static_cast<double>(lower);
    double dbl_upper = (upper == TR_NO_INT) ? TR_NO_FLOAT : static_cast<double>(upper);
	bool pass = dcv_DLog(testINumber, testName, dbl_value, dbl_lower, dbl_upper, units, comment, pin, slot);
         /*int tgt =0;
		 if (lower==upper)
			 tgt=lower;
		 else
			 tgt = lower/2 + upper/2 + (upper & lower & 1);*/


   return pass;
} // end dcv_DLog(tnum,tnam,ivalue,imin,imax,comment,pin,slot)

// pass/fail version
// Deprecated; use the overloads above, which have limits.
// Generates some fake limits and calls the "double" overload of this function
bool dcv_DLog (
               int testINumber,       // Test number, TR_NO_INT for none
               const char * testName, // Test name, NULL for none
               double value,          // Actual measured value, TR_NO_FLOAT for none
               STI_UNITS units,       // Units of measured value, U_NULL for none
               bool fail,             // Pass / Fail result of test, TRUE = fail
               const char *comment,   // Comment field, NULL for none
               int pin,               // Tester pin number
               int slot)              // Test slot number
{
	double limit = fail ? !value : value;
	bool pass = dcv_DLog(testINumber, testName, value, limit, limit, units, comment, pin, slot);

    return pass;

} // end dcv_DLog(tnum,tnam,dval,units,fail,comment,pin,slot)

void dcv_DLog_displayMessage (int verbose, const char* msg)
{
    DiagCriteriaFlt criteria;
    criteria.DLogTestMessage(verbose, "%s\n", msg ? msg : "");
}

void dcv_DLog_displayInfo (const char* info)
{
   DiagCriteriaFlt criteria;
   criteria.displayInfo(info);
}

void dcv_DLog_passMessage (int slot, int channel, int testid, const char* name, const char* msg) // SPR_166491
{
   DCV::GenericDlog genDlog;
   genDlog.DLogPassMessage(slot, channel, testid, name, msg);
}

void dcv_DLog_failMessage (int slot, int channel, int testid, const char* name, const char* msg)
{
   DCV::GenericDlog genDlog;
   genDlog.DLogFailMessage(slot, channel, testid, name, msg);
}

void dcv_DLog_setChansPerSlot (const int channels)
{
   DiagCriteriaFlt criteria;

   criteria.setChansPerSlot(channels);
} // end dcv_DLog_setChansPerSlot(channels)

void dcv_DLog_displayTestTitle (const char * testTitle)
{
   DiagCriteriaFlt criteria;

   criteria.displayTestTitle(testTitle);
   criteria.setDisplayType(SlotChanDisplay);
   criteria.setTestIDIncrement(0);
}

void dcv_DLog_displaySubTitle (const char * subTitle)
{
   DiagCriteriaFlt criteria;

   criteria.displaySubTitle(subTitle);
}

void dcv_DLog_useRegistry(DiagRegistry *registry)
{
   GenericDlog::useRegistry(registry);
}

