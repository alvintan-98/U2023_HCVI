//******************************************************************************
//
//  Module : Testscape.cxx
//  Purpose: Source file for Testscape
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "Testscape.hxx"

#include <diagDlogFuncs.hxx>


Testscape::Testscape(Vx6DiagContext& Pwtctx) :
                        Vx6DiagTestObjectBase(Pwtctx),
                        result(-1)
                        {
                           strcpy(DiagName, Pwtctx.SubTestName);  //__FIX_ME  is SubTestName correct?
                           ltxhome = getenv("LTXHOME");
                        };

typedef enum
{
  CCV_CHECKER = 0,
  CCV_CALIBRATION,
  CCV_VERIFY,
  CCV_TEST,         //  added for Unix support
  CCV_NC,           //  added for Unix support
  CCV_FXDIAG = 256  //  flag for FX support
} VERIFY_TYPE;

typedef int (*STARTDIAG) (char *,int,VERIFY_TYPE,unsigned int *);

// The SETDCVDLOG typedef should match SetDcvDlog() in SolarisPort/ExternalDlog.h
typedef void (SETDCVDLOG) (
  /* 3 overloads    */ DCV_DLOG1_FUNC*, DCV_DLOG2_FUNC*, DCV_DLOG3_FUNC*,
  /* title          */ DCV_DLOG_TITLE_FUNC*,
  /* subTitle       */ DCV_DLOG_TITLE_FUNC*,
  /* Message        */ DCV_DLOG_MESSAGE_FUNC*,
  /* Fail           */ DCV_DLOG_FAIL_FUNC*,
  /* ChansPerSlot   */ DCV_DLOG_SETCHANS_FUNC*);

//------------------------------------------------------------------------------

Testscape::~Testscape(){};

