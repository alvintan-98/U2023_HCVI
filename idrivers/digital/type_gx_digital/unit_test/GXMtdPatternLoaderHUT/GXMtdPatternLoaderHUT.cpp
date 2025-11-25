////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXMtdPatternLoaderHUT.cpp
//
// Description:
//	Hardware unit test for testing GX MTD pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxHutMacros.h>

bool PreSetupPattern()
{
    //system("$CUSTOMER_DIR/bin/MethodCompiler -force -f GXMtdPatternLoaderHUT.una");
    return CompilePatterns("GXMtdPatternLoaderHUT.una", "GX");
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("GXMtdPatternLoaderHUT.una", "GXMtdPatternLoaderHUTLIB.utso", PreSetupPattern);
