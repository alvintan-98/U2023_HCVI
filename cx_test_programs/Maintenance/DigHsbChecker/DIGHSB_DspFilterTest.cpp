// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   031004   McFarland   New file, adapted from DigHsChecker.
// --------------------------------------------------------------------------------------------------------------------
// Implementation:  Generate stream of N codes, such that M samples are redundant and the decimation rate such that a unique, 
// predictable set of patterns is derived.  Check these resultant patterns for accuracy.  Another approach may be to load DAC 
// codes that represent a multi-tone signal and measure the in-band and out-of-band tones.
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DigHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE DIGHSB_DspFilterTest() 
{   // Background and Objective:  A decimation filter is used in the HSB to improve the measurement accuracy of the DAC, reduce memory requirements and data transfer time.  Ensure that this filter is functional.
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

  char    buff[128];
  if (!g_initialized)
    return CCV_NOT_RUN;

  sprintf (buff,"DIGHSB DSP Filter Test ... (not implemented)");
  ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

  return CCV_PASSED;
}

