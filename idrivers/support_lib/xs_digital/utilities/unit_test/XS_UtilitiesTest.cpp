////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  PatSetupSupportTest.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include "RunTimeData.hxx"

#include "unit_test/LtxSutMacros.h"
#include "Unison.h"
#include "BaseObjSupport.h"
#include "XS_Utilities.h"


// ***************************************************************************** 

TEST(WriteRead)
{
    PinML Pin0("P000");
    utl_IPinML iPin0 = UTL_GetInternalPinML(Pin0);
    PinML Pin1("P001");
    utl_IPinML iPin1 = UTL_GetInternalPinML(Pin1);
    PinML Pin8("P008");
    utl_IPinML iPin8 = UTL_GetInternalPinML(Pin8);
    PinML Pin32("P032");
    utl_IPinML iPin32 = UTL_GetInternalPinML(Pin32);
    PinML PG1("PG1");
    utl_IPinML iPG1 = UTL_GetInternalPinML(PG1);
    PinML PG2("PG2");
    utl_IPinML iPG2 = UTL_GetInternalPinML(PG2);
    PinML PG3("PG3");
    utl_IPinML iPG3 = UTL_GetInternalPinML(PG3);
    PinML PG4("PG4");
    utl_IPinML iPG4 = UTL_GetInternalPinML(PG4);
    IntS isval;
    IntM imval;
    IntS1D is1dval;
    IntM1D im1dval;
    UnsignedS usval;
    UnsignedM umval;
    UnsignedS1D us1dval;
    UnsignedM1D um1dval;
    FloatS fsval;
    FloatM fmval;
    FloatS1D fs1dval;
    FloatM1D fm1dval;

    XS_VerifyPinGroup(PG3);
    XS_VerifyPinGroup(iPG4);
    XS_VerifyPinGroup(iPG2.GetPgid());

	// Test PinML based functions
		// Int
    evWrite(PEDVL, Pin0, IntS(0x1212));
    evWrite(PEDVH, Pin1, IntM(0x13FF));
    evWrite(PECVL, PG3, IntS1D(PG3.GetNumPins(), 0x1234));
    evWrite(PECVH, PG3, IntM1D(PG3.GetNumPins(), 0x1300));
    evRead(PEDVL, Pin0, isval);
    CHECK(isval == 0x1212);    
    evRead(PEDVH, Pin1, imval);
    CHECK(imval == 0x13FF);
    is1dval.Resize(PG3.GetNumPins());
    evRead(PECVL, PG3, is1dval);
    CHECK(is1dval == 0x1234);
    im1dval.Resize(PG3.GetNumPins());
    evRead(PECVH, PG3, im1dval);
    CHECK(im1dval == 0x1300);
		// Unsigned
    evWrite(PEDVL, Pin0, UnsignedS(0x1212));
    evWrite(PEDVH, Pin1, UnsignedM(0x13FF));
    evWrite(PECVL, PG3, UnsignedS1D(PG3.GetNumPins(), 0x1234));
    evWrite(PECVH, PG3, UnsignedM1D(PG3.GetNumPins(), 0x1300));
    evRead(PEDVL, Pin0, usval);
    CHECK(usval == 0x1212);    
    evRead(PEDVH, Pin1, umval);
    CHECK(umval == 0x13FF);
    us1dval.Resize(PG3.GetNumPins());
    evRead(PECVL, PG3, us1dval);
    CHECK(us1dval == 0x1234);
    um1dval.Resize(PG3.GetNumPins());
    evRead(PECVH, PG3, um1dval);
    CHECK(um1dval == 0x1300);
		// Float
    evWrite(PEDVL, Pin0, FloatS(-100e-3));
    evWrite(PEDVH, Pin1, FloatM(1.0));
    evWrite(PECVL, PG3, FloatS1D(PG3.GetNumPins(), 500e-3));
    evWrite(PECVH, PG3, FloatM1D(PG3.GetNumPins(), 600e-3));
    evRead(PEDVL, Pin0, fsval);
    CHECK_CLOSE(fsval, -100e-3, 1e-3);    
    evRead(PEDVH, Pin1, fmval);
    CHECK_CLOSE(fmval, 1.0, 1e-3);
    fs1dval.Resize(PG3.GetNumPins());
    evRead(PECVL, PG3, fs1dval);
    CHECK_CLOSE(fs1dval, 500e-3, 1e-3);
    fm1dval.Resize(PG3.GetNumPins());
    evRead(PECVH, PG3, fm1dval);
    CHECK_CLOSE(fm1dval, 600e-3, 1e-3);

	// Test utl_IPinML based functions
		// Int
    evWrite(PEDVL, iPin0, IntS(0x1212));
    evWrite(PEDVH, iPin1, IntM(0x13FF));
    evWrite(PECVL, iPG3, IntS1D(iPG3.GetNumPins(), 0x1234));
    evWrite(PECVH, iPG3, IntM1D(iPG3.GetNumPins(), 0x1300));
    evRead(PEDVL, iPin0, isval);
    CHECK(isval == 0x1212);    
    evRead(PEDVH, iPin1, imval);
    CHECK(imval == 0x13FF);
    is1dval.Resize(iPG3.GetNumPins());
    evRead(PECVL, iPG3, is1dval);
    CHECK(is1dval == 0x1234);
    im1dval.Resize(iPG3.GetNumPins());
    evRead(PECVH, iPG3, im1dval);
    CHECK(im1dval == 0x1300);
		// Unsigned
    evWrite(PEDVL, iPin0, UnsignedS(0x1212));
    evWrite(PEDVH, iPin1, UnsignedM(0x13FF));
    evWrite(PECVL, iPG3, UnsignedS1D(iPG3.GetNumPins(), 0x1234));
    evWrite(PECVH, iPG3, UnsignedM1D(iPG3.GetNumPins(), 0x1300));
    evRead(PEDVL, iPin0, usval);
    CHECK(usval == 0x1212);    
    evRead(PEDVH, iPin1, umval);
    CHECK(umval == 0x13FF);
    us1dval.Resize(iPG3.GetNumPins());
    evRead(PECVL, iPG3, us1dval);
    CHECK(us1dval == 0x1234);
    um1dval.Resize(iPG3.GetNumPins());
    evRead(PECVH, iPG3, um1dval);
    CHECK(um1dval == 0x1300);
		// Float
    evWrite(PEDVL, iPin0, FloatS(-100e-3));
    evWrite(PEDVH, iPin1, FloatM(1.1));
    evWrite(PECVL, iPG3, FloatS1D(iPG3.GetNumPins(), 500e-3));
    evWrite(PECVH, iPG3, FloatM1D(iPG3.GetNumPins(), 600e-3));
    evRead(PEDVL, iPin0, fsval);
    CHECK_CLOSE(fsval, -100e-3, 1e-3);    
    evRead(PEDVH, iPin1, fmval);
    CHECK_CLOSE(fmval, 1.1, 1e-3);
    fs1dval.Resize(iPG3.GetNumPins());
    evRead(PECVL, iPG3, fs1dval);
    CHECK_CLOSE(fs1dval, 500e-3, 1e-3);
    fm1dval.Resize(iPG3.GetNumPins());
    evRead(PECVH, iPG3, fm1dval);
    CHECK_CLOSE(fm1dval, 600e-3, 1e-3);

    CHECK(XS::AllSitesSame(fmval) == true);
    CHECK_CLOSE(fmval, XS::GetScalarValue(fmval), 1e-3);
}

bool SetupForTests()
{
    {
        SharedMemory::lock shmLock;
        SetUnitTestCheckAdvisory(true);
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
    }

    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("AdapterBoards.uno", SetupForTests);



