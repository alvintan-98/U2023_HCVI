#include <unit_test/LtxSutMacros.h>
#include <object_load.hxx>
# include <unistd.h>
#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"

TEST(FocusCalTranslation)
{
    BaseSymbol *obj = TR_FindSymbol("UsrCalSubFlow");
    CHECK(obj);
    if (!obj) return;

    // remove the previous file
    unlink("fcalsave.uno");

    // save to a file
    ObjectProcess::StandAloneSaving("fcalsave.uno", obj);

    // compare the saved file ignoring the first line
    system("diff -I Unison: fcalgold.uno fcalsave.uno");
}

LOAD_OBJECTS_RUN_ALL("fcal.uno")
