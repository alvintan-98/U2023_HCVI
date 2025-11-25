////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Sean Hunter (shunter)
// Module:  PinTypeTest.cpp
// Created: Friday July 13, 2007
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2007/07/13       Initial implementation, shunter_UTL_115048
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <TestProg.hxx>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>

// TESTINT IMPLEMENTATION ******************************************************
TEST( LoadboardSetup )
{
   Loadboard* lb = ( Loadboard* )TR_FindSymbol( "Blank_Adapter_Board", EV_LOADBOARD );
   CHECK( lb );

   if( lb )
   {
      EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
      CHECK_EQUAL( SITE_1, LoadedSites.GetLargestSite() );
   }
}

//------------------------------------------------------------------------------
TEST(PinTypeSetup)
{
   EVO_PinType* obj = (EVO_PinType*)TR_FindSymbol( "BID", EV_PIN_TYPE );
   CHECK( obj );
}

//------------------------------------------------------------------------------
TEST(PinType)
{
   StringS name( "BID" );
   PinType pt( name );

   CHECK_EQUAL( PINTYPE_DIGITAL_PIN, pt.GetBasicType() );
   CHECK_EQUAL( false, pt.GetManagedPower() );
   CHECK_EQUAL( 11, pt.GetNumberOfConstraints() );
   CHECK_EQUAL( "Vil", pt.GetConstraintName( 2 ));
   CHECK_EQUAL( "Vih", pt.GetConstraintName( 3 ));
   
   PinML pinml = pt.GetPins();
   CHECK_EQUAL( 19, pinml.GetNumPins() );
   const char* bid_name[] = { "AD14", "AD13", "AD12", "AD11", "AD10", "AD9",
                              "AD8", "AD7", "AD6", "AD5", "AD4", "AD3", "AD2",
                              "AD1", "AD0", "RQ_GT1", "RQ_GT0", "AD15",
                              "Sync_pin" };

   int ii = 0;
   for( PinMLIter it = pinml.Begin(); !it.End(); ++it, ++ii )
   {
      PinM pinm = *it;
      if( pinm.ValidPin() )
         CHECK_EQUAL( strcmp( pinm.GetName(), bid_name[ii] ), 0 );
   }

   FloatM fm = pt.GetUserConstraint( 2, PINTYPE_COL_MIN );
   CHECK_EQUAL( fm[SITE_1], -1 );

   PinType hvpt( "BID_HV" );
   for( ii = 0; ii < 11; ii++ )
   {
      FloatM fm1 = hvpt.GetUserConstraint( ii, PINTYPE_COL_MIN );
      switch( ii )
      {
         case 2:
            CHECK_EQUAL( fm1[SITE_1], -1 );
            break;
         case 3:
            CHECK_EQUAL( 17179869184.0, fm1[SITE_1] );
            break;
         case 4:
            CHECK_EQUAL( fm1[SITE_1], -2 );
            break;
         case 5:
            CHECK_EQUAL( fm1[SITE_1], -2 );
            break;
         case 8:
            CHECK_EQUAL( fm1[SITE_1], -2 );
            break;
         default:
            CHECK_EQUAL( fm1, UTL_VOID );
            break;
      }
   }
}

//------------------------------------------------------------------------------
TEST(RFPinType)
{
   PinType pt("RFPinType");

   CHECK_EQUAL(PINTYPE_RF_PIN,   pt.GetBasicType());
   CHECK_EQUAL(PINTYPE_INPUT,    pt.GetDirection());
   CHECK_EQUAL(1,                pt.GetNumberOfConstraints());
   CHECK_EQUAL("PowerLevel",     pt.GetConstraintName(0));
   CHECK_EQUAL(FloatM("-30dBm"), pt.GetUserConstraint(0, PINTYPE_COL_MIN));
   CHECK_EQUAL(FloatM("0dBm"),   pt.GetUserConstraint(0, PINTYPE_COL_MAX));
}

//------------------------------------------------------------------------------
TEST(TMUPinType)
{
   PinType pt("TMUPinType");

   CHECK_EQUAL(PINTYPE_TMU_PIN,     pt.GetBasicType());
   CHECK_EQUAL(PINTYPE_NODIRECTION, pt.GetDirection());
   CHECK_EQUAL(0,                   pt.GetNumberOfConstraints());
}

// *****************************************************************************
struct PinPinType {
    const char *Pin;
    const char *PinType;
};

static struct PinPinType PinTypeTest[] = {
    {	"AD14",		"BID" },
    {	"NC1",		"NoConnect1" },
    {	"BHE_S7",	"OUT" },
    {	"NC2",		"NoConnect2" },
    {	"MN_MX",	"IN" }
};

TEST(GetPinType)
{
    for (int ii = 0; ii < (sizeof(PinTypeTest)/sizeof(PinTypeTest[0])); ii++) {
	PinM Pin = PinTypeTest[ii].Pin;
	CHECK(Pin.Valid());
	StringS PTName = Pin.GetPinType();
	CHECK(PTName == PinTypeTest[ii].PinType);
	PinType PT = PTName;
	CHECK(PT.Valid());
    }
}

// *****************************************************************************
LOAD_OBJECTS_RUN_ALL( "./adapterboard.uno" );

