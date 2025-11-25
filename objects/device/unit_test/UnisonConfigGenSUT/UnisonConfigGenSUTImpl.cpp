////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"
#include <dirent.h>


TEST(Loadboard1)
{
    static string matchString = "unison_config_for_adapterboard_";
    DIR *dir = opendir(".");
    CHECK_ABORT_FAIL(dir);
    while (1) {
        struct dirent *ent = readdir(dir);
        if (!ent) break;
        string filename = EV_NS(ent->d_name);
        if (filename.substr(0, matchString.size()) == matchString)
        {
            string loadboardName = filename.substr(matchString.size());
            cout << "Verifying against unison config file for: " << loadboardName << endl;
            SetActiveAdapterboard(loadboardName.c_str());
            break;
        }
    }
    closedir(dir);
}

//-----------------------------------------------------------------------------
bool PostSetup()
{
  SetUnitTestCheckAdvisory(true); // enable warning messages

  return (true);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("UnisonConfigGenSUT.uno", PostSetup)
