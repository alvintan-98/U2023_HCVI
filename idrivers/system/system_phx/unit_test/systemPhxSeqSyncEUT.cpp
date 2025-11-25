#include "unit_test/LtxEutMacros.h"
#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"
#include "dev/UTLDriver.h"

bool PreSetup(void)
{
  return true;
}

bool PostSetup(void)
{
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("systemPhxSeqSyncEUTLIB.utso", "systemPhxSeqSyncEUT.uno", PreSetup, PostSetup);
