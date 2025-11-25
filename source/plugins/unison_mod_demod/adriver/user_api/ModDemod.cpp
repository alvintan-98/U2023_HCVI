///////////////////////////////////////////////////////////////////
// Name:          ModDemod.cpp
// Purpose:       Unison VSA Class
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date           Comment
// 1.0           Nov 21, 2011   Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemod.h"
#include "Unison.h"
#include <stdio.h>


namespace UTL {
    namespace APPS {

VSigAnalyzer VSA;

const char vsa_build_date[] = __DATE__;
const char vsa_build_time[] = __TIME__;

const char vsa_release_num[] = "1.71RDDEBUG";

////////////////////////////////////////////////////////////
// Vector Signal Analyzer
////////////////////////////////////////////////////////////
VSigAnalyzer::VSigAnalyzer()
{
    unsigned process = Library.GetNumProcessors();
    printf("****************************\n");
    printf("Unison VSA Library\n");
    printf("    Build Date = %s\n", vsa_build_date);
    printf("    Build Time = %s\n", vsa_build_time);
    printf("    Release    = %s\n", vsa_release_num);
    printf("    Processors = %u\n", process);
    printf("****************************\n\n");
}

VSigAnalyzer::~VSigAnalyzer() {}

StringS VSigAnalyzer::GetLibraryBuildDate() { return (vsa_build_date); }
StringS VSigAnalyzer::GetLibraryBuildTime() { return (vsa_build_time); }

    }; // namespace APPS
};     // namespace UTL         
