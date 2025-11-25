////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Mark Deome
// Module:      IDETestLib.cpp
// Created:     Jan 29, 2008
//
// Description:
//
////////////////////////////////////////////////////////////////////////////////
#include <unit_test/LtxUtso.h>
#include <Unison.h>

// ***************************************************************************** 

TEST(SVTest)
{

    Object glory ( "BD_3_Sites" );

    PinML AD_bus = "AD_bus";

    IntM im1 = 20;
    IntM1D im1d1(20, 30);

    FloatS fs1 = 2 V;
    FloatS1D fs1d1(32, 3 V);

    cout << "fs1d1 = " << fs1d1 << endl;

    BoolM bm1 = true;
    BoolM1D bm1d1(8, false);

    StringS ss1 = "Hello world";
}

// ***************************************************************************** *************************
