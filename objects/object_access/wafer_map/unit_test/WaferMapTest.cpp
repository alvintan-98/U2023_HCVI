////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  WaferMapTest.cpp
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <WaferDescriptor.hxx>
#include <TestProg.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>

struct WAFER_MAP_RESULT
{
      int         x;
      int         y;
      int         swbin;
      int         hwbin;
      bool        pass;
      int         sn;
      const char* bin;
};

WAFER_MAP_RESULT wfrslt[] =
{
   { 123, 123, 230, 230, true, 1, "BIN_230" },
   { 124, 123, 147, 147, false, 2, "BIN_147" },
   { 125, 123, 172, 172, true, 3, "BIN_172" },
   { 125, 122, 23, 23, false, 4, "BIN_23" },
   { 126, 123, 31, 31, false, 5, "BIN_31" },
   { 126, 122, 56, 56, true, 6, "BIN_56" },
   { 127, 123, 77, 77, false, 7, "BIN_77" },
   { 126, 121, 99, 99, false, 8, "BIN_99" },
   { 127, 122, 167, 167, false, 9, "BIN_167" },
   { 128, 123, 52, 52, true, 10, "BIN_52" },
   { 127, 121, 204, 204, true, 11, "BIN_204" },
   { 128, 122, 208, 208, true, 12, "BIN_208" },
   { 129, 123, 149, 149, false, 13, "BIN_149" },
   { 128, 121, 137, 137, false, 14, "BIN_137" },
   { 129, 122, 170, 170, true, 15, "BIN_170" },
   { 130, 123, 116, 116, true, 16, "BIN_116" }
};
      
   
// TESTINT IMPLEMENTATION ******************************************************
TEST(WaferMap)
{
   EVO_WaferDescriptor* wafermap = (EVO_WaferDescriptor*)TR_FindSymbol( "WaferMapDemo", EV_WAFER_DESCRIPTOR );
   CHECK( wafermap );

   EV_CURTP->SetActiveWaferMap( wafermap );
   for( int ii = 0; ii < 16; ++ii )
   {
      EV_CURTP->SetWaferCoords( wfrslt[ii].x, wfrslt[ii].y, ii+1 );
      wafermap->SetPoint( wfrslt[ii].swbin, wfrslt[ii].pass, wfrslt[ii].hwbin,
                          wfrslt[ii].sn, ii+1, wfrslt[ii].bin );
   }

   WaferMap u_wfm( "WaferMapDemo" );
   CHECK_EQUAL( wafermap->GetNumPoints(), u_wfm.GetNumberOfPoints() );
   CHECK_EQUAL( wafermap->GetNumTested(), u_wfm.GetNumberOfTestedPoints() );
   CHECK_EQUAL( 15, u_wfm.GetNumberOfXPoints() );
   CHECK_EQUAL( 15, u_wfm.GetNumberOfYPoints() );
   CHECK_EQUAL( wafermap->IncreasingXDirection(), u_wfm.GetXDirection() );
   CHECK_EQUAL( wafermap->IncreasingYDirection(), u_wfm.GetYDirection() );
   for( int ii = 0; ii < 16; ++ii )
   {
      WAFER_MAP_RESULT rslt = wfrslt[ii];

      WaferPoint wps_ii = u_wfm.GetPoint( ii );
      CHECK_EQUAL( rslt.x,     wps_ii.XCoord );
      CHECK_EQUAL( rslt.y,     wps_ii.YCoord );
      CHECK_EQUAL( SITE(ii+1), wps_ii.Site );
      CHECK_EQUAL( rslt.sn,    wps_ii.SerialNumber );
      CHECK_EQUAL( rslt.hwbin, wps_ii.HWBin );
      CHECK_EQUAL( rslt.bin,   wps_ii.SWBin.GetName() );
      CHECK_EQUAL( rslt.pass,  wps_ii.State - 1 );

      WaferPoint wps_xy = u_wfm.GetPoint( rslt.x, rslt.y );
      CHECK_EQUAL( wps_ii.XCoord,       wps_xy.XCoord );
      CHECK_EQUAL( wps_ii.YCoord,       wps_xy.YCoord );
      CHECK_EQUAL( wps_ii.State,        wps_xy.State );
      CHECK_EQUAL( wps_ii.Site,         wps_xy.Site );
      CHECK_EQUAL( wps_ii.SerialNumber, wps_xy.SerialNumber );
      CHECK_EQUAL( wps_ii.HWBin,        wps_xy.HWBin );
      CHECK_EQUAL( wps_ii.SWBin,        wps_xy.SWBin );
   }
}

// *****************************************************************************

TEST(CallConstructors)
{
    const char * name = "WaferMapDemo";
    const StringS s1(name);
    WaferMap o1;
    WaferMap o2(name);
    WaferMap o3(s1);
    Object obj(name);
    o1 = o2;
    CHECK_EQUAL(o1,o2);
    o1 = obj;
    CHECK_EQUAL(o1,obj);

    WaferMap o4(WaferMap::Find(name));
    WaferMap o5(WaferMap::Find(s1));

    CHECK_EQUAL(o4,o2);
    CHECK_EQUAL(o5,o2);

    WaferMap o6(UTL_VOID);
    CHECK(!o6.Valid());
}

// *****************************************************************************

TEST(E142Updates)
{
    EVO_WaferDescriptor *wfd = new(BASE_SHMINFO) EVO_WaferDescriptor("E142WaferMap");
    CHECK(wfd != NULL);
    if (wfd != NULL) {
        const char *substrate_type = wfd -> GetSubstrateType();
        CHECK(substrate_type != NULL);
        if (substrate_type != NULL)
            CHECK(strcmp(substrate_type, "Wafer") == 0);
        CHECK(wfd -> IsWaferSubstrate() == true);
        Expr *diex = wfd -> GetDieXExpr();
        CHECK(diex != NULL);
        Expr *diey = wfd -> GetDieYExpr();
        CHECK(diey != NULL);
        Expr *ndiex = wfd -> GetNumXDieExpr();
        CHECK(ndiex != NULL);
        Expr *ndiey = wfd -> GetNumYDieExpr();
        CHECK(ndiey != NULL);
        if ((diex != NULL) && (diey != NULL) && (ndiex != NULL) && (ndiey != NULL)) {
            WaferMap wm1(WaferMap::Find("E142WaferMap"));
            CHECK(wm1.Valid());
            CHECK(wm1.GetSubstrateType() == "Wafer");
            wfd -> SetSubstrateType("Strip");
            CHECK(strcmp(wfd -> GetSubstrateType(), "Strip") == 0);
            CHECK(wfd -> IsWaferSubstrate() == false);
            CHECK(wm1.GetSubstrateType() == "Strip");
            wfd -> SetSubstrateType("Tray");
            CHECK(strcmp(wfd -> GetSubstrateType(), "Tray") == 0);
            CHECK(wfd -> IsWaferSubstrate() == false);
            CHECK(wm1.GetSubstrateType() == "Tray");
            wfd -> SetSubstrateType("Wafer");
            CHECK(wm1.GetSubstrateType() == "Wafer");
            CHECK(wfd -> IsWaferSubstrate() == true);

            diex -> Change("1000");
            diey -> Change("500");
            CHECK_CLOSE(wm1.GetDieHeight(), 500, 1);
            CHECK_CLOSE(wm1.GetWaferHeight(), 500, 1);
            CHECK_CLOSE(wm1.GetDieWidth(), 1000, 1);
            CHECK_CLOSE(wm1.GetWaferWidth(), 1000, 1);
            ndiex -> Change("200");
            ndiey -> Change("100");
            CHECK_CLOSE(wm1.GetNumberDieX(), 200, 1);
            CHECK_CLOSE(wm1.GetNumberDieY(), 100, 1);

            wfd -> SetSubstrateType("STRIP");
            CHECK(strcmp(wfd -> GetSubstrateType(), "Strip") == 0);
            CHECK(wm1.GetSubstrateType() == "Strip");
            CHECK(wfd -> IsWaferSubstrate() == false);
            wfd -> SetSubstrateType("TRAY");
            CHECK(strcmp(wfd -> GetSubstrateType(), "Tray") == 0);
            CHECK(wm1.GetSubstrateType() == "Tray");
            CHECK(wfd -> IsWaferSubstrate() == false);
            wfd -> SetSubstrateType("WAFER");
            CHECK(wm1.GetSubstrateType() == "Wafer");
            CHECK(wfd -> IsWaferSubstrate() == true);
            wfd -> SetSubstrateType("strip");
            CHECK(strcmp(wfd -> GetSubstrateType(), "Strip") == 0);
            CHECK(wm1.GetSubstrateType() == "Strip");
            CHECK(wfd -> IsWaferSubstrate() == false);
            wfd -> SetSubstrateType("tray");
            CHECK(strcmp(wfd -> GetSubstrateType(), "Tray") == 0);
            CHECK(wm1.GetSubstrateType() == "Tray");
            CHECK(wfd -> IsWaferSubstrate() == false);
            wfd -> SetSubstrateType("wafer");
            CHECK(wm1.GetSubstrateType() == "Wafer");
            CHECK(wfd -> IsWaferSubstrate() == true);

            const char *origin = wfd -> GetOriginLocation();
            CHECK(origin != NULL);
            if (origin != NULL) {
                CHECK(strcmp(origin, "LowerLeft") == 0);
                CHECK(wm1.GetOriginLocation() == "LowerLeft");
                wfd -> SetOriginLocation("LowerLeft");
                CHECK(wm1.GetOriginLocation() == "LowerLeft");
                wfd -> SetOriginLocation("LOWERLEFT");
                CHECK(wm1.GetOriginLocation() == "LowerLeft");
                wfd -> SetOriginLocation("lowerleft");
                CHECK(wm1.GetOriginLocation() == "LowerLeft");
                wfd -> SetOriginLocation("UpperRight");
                CHECK(wm1.GetOriginLocation() == "UpperRight");
                wfd -> SetOriginLocation("UPPERRIGHT");
                CHECK(wm1.GetOriginLocation() == "UpperRight");
                wfd -> SetOriginLocation("upperright");
                CHECK(wm1.GetOriginLocation() == "UpperRight");
                wfd -> SetOriginLocation("LowerRight");
                CHECK(wm1.GetOriginLocation() == "LowerRight");
                wfd -> SetOriginLocation("LOWERRIGHT");
                CHECK(wm1.GetOriginLocation() == "LowerRight");
                wfd -> SetOriginLocation("lowerright");
                CHECK(wm1.GetOriginLocation() == "LowerRight");
                wfd -> SetOriginLocation("UpperLeft");
                CHECK(wm1.GetOriginLocation() == "UpperLeft");
                wfd -> SetOriginLocation("UPPERLEFT");
                CHECK(wm1.GetOriginLocation() == "UpperLeft");
                wfd -> SetOriginLocation("upperleft");
                CHECK(wm1.GetOriginLocation() == "UpperLeft");
                wfd -> SetOriginLocation("Center");
                CHECK(wm1.GetOriginLocation() == "Center");
                wfd -> SetOriginLocation("CENTER");
                CHECK(wm1.GetOriginLocation() == "Center");
                wfd -> SetOriginLocation("center");
                CHECK(wm1.GetOriginLocation() == "Center");
            }
        }
    }
}

// *****************************************************************************
LOAD_OBJECTS_RUN_ALL( "./waferMap.uno" );

