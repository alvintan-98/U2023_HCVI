////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  AxisTest.cpp
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation, rajanee_UTL_117790
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h

#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <utl_PlotWSSerialize.h>

#include <sstream>

#include <boost/archive/text_oarchive.hpp>
#include <boost/archive/text_iarchive.hpp>


// TESTINT IMPLEMENTATION ******************************************************
TEST(PlotWS)
{
    {
        PlotWS ws1, ws2, ws3;
        CHECK(ws1.Valid());
        CHECK(!ws1.IsLocked());
        CHECK(!ws1.IsShownAsTab());
        CHECK(ws1 != UTL_VOID);
        CHECK_EQUAL(0,ws1.GetNumPlots());
    
        CHECK_EQUAL(0,ws1.GetWorkspaceHandle());

        {
            PlotWS ws1;
            CHECK(ws1.Valid());
            CHECK(!ws1.IsLocked());
            CHECK(!ws1.IsShownAsTab());
            CHECK(ws1 != UTL_VOID);
            CHECK_EQUAL(0,ws1.GetNumPlots());
        
            CHECK_EQUAL(3,ws1.GetWorkspaceHandle());

            ws1.ResetWorkspace(true);
            CHECK(ws1.Valid());
            CHECK(ws1.IsLocked());
            CHECK_EQUAL(3,ws1.GetWorkspaceHandle());
        }

        ws1.ResetWorkspace(true);
        CHECK(ws1.Valid());
        CHECK(ws1.IsLocked());
        CHECK(!ws1.IsShownAsTab());
        CHECK_EQUAL(0,ws1.GetWorkspaceHandle());

        ws2.Clear();
        ws3.Clear();

        {
            PlotWS ws2,ws3;
            CHECK_EQUAL(4,ws2.GetWorkspaceHandle());
            CHECK_EQUAL(5,ws3.GetWorkspaceHandle());
        }

        {
        PlotWS ws2(2);
            CHECK_EQUAL(2,ws2.GetWorkspaceHandle());
        }

    }

    {
        PlotWS ws1;
        CHECK(ws1.Valid());
        CHECK(!ws1.IsLocked());
        CHECK(!ws1.IsShownAsTab());
        CHECK(ws1 != UTL_VOID);
        CHECK_EQUAL(0,ws1.GetNumPlots());
        CHECK_EQUAL(6,ws1.GetWorkspaceHandle());

        {
            PlotWS ws1;
            CHECK(ws1.Valid());
            CHECK(!ws1.IsLocked());
            CHECK(!ws1.IsShownAsTab());
            CHECK(ws1 != UTL_VOID);
            CHECK_EQUAL(0,ws1.GetNumPlots());
            CHECK_EQUAL(7,ws1.GetWorkspaceHandle());
        }
    }

    {
        PlotWS ws1(2);
        CHECK(ws1.Valid());
        CHECK(!ws1.IsLocked());
        CHECK(!ws1.IsShownAsTab());
        CHECK(ws1 != UTL_VOID);
        CHECK_EQUAL(0,ws1.GetNumPlots());
        CHECK_EQUAL(2,ws1.GetWorkspaceHandle());

        PlotWS ws2(ws1.GetWorkspaceHandle());
        CHECK(ws2.Valid());
        CHECK(!ws2.IsLocked());
        CHECK(!ws2.IsShownAsTab());
        CHECK(ws2 != UTL_VOID);
        CHECK_EQUAL(0,ws2.GetNumPlots());
        CHECK_EQUAL(ws1.GetWorkspaceHandle(),ws2.GetWorkspaceHandle());

        PlotWS ws3 = PlotWS::Find(ws1.GetWorkspaceHandle());
        CHECK(ws3.Valid());
        CHECK(!ws3.IsLocked());
        CHECK(!ws3.IsShownAsTab());
        CHECK(ws3 != UTL_VOID);
        CHECK_EQUAL(0,ws3.GetNumPlots());
        CHECK_EQUAL(ws1.GetWorkspaceHandle(),ws3.GetWorkspaceHandle());

        ws1.ResetWorkspace(true);
        CHECK(ws1.Valid());
        CHECK(ws1.IsLocked());
        CHECK(!ws1.IsShownAsTab());
        CHECK_EQUAL(2,ws1.GetWorkspaceHandle());
        CHECK(ws2.Valid());
        CHECK(ws2.IsLocked());
        CHECK(!ws2.IsShownAsTab());
        CHECK_EQUAL(ws1.GetWorkspaceHandle(),ws2.GetWorkspaceHandle());

        PlotWS ws4, ws5, ws6, ws7;

        CHECK_EQUAL(8,ws4.GetWorkspaceHandle());
        CHECK_EQUAL(9,ws5.GetWorkspaceHandle());
        CHECK_EQUAL(10,ws6.GetWorkspaceHandle());
        CHECK_EQUAL(11,ws7.GetWorkspaceHandle());
    }
}

TEST(DataPlot)
{
    {
        DataPlot dp1, dp2, dp3;
        CHECK(dp1.Valid());
        CHECK(!dp1.IsInFinder());
        CHECK(dp1 != UTL_VOID);
        CHECK_EQUAL(0,dp1.GetNumData());
        CHECK_EQUAL(0,dp1.GetPlotHandle());

        {
            DataPlot dp1;
            CHECK(dp1.Valid());
            CHECK(!dp1.IsInFinder());
            CHECK(dp1 != UTL_VOID);
            CHECK_EQUAL(0,dp1.GetNumData());
            CHECK_EQUAL(3,dp1.GetPlotHandle());
        }

        dp2.Clear();
        dp3.Clear();

        {
            DataPlot dp2,dp3;
            CHECK_EQUAL(4,dp2.GetPlotHandle());
            CHECK_EQUAL(5,dp3.GetPlotHandle());
        }

        {
        DataPlot dp2(2);
        CHECK_EQUAL(2,dp2.GetPlotHandle());
        }
    }

    {
        DataPlot dp1;
        CHECK(dp1.Valid());
        CHECK(!dp1.IsInFinder());
        CHECK(dp1 != UTL_VOID);
        CHECK_EQUAL(0,dp1.GetNumData());
        CHECK_EQUAL(6,dp1.GetPlotHandle());

        {
            DataPlot dp1;
            CHECK(dp1.Valid());
            CHECK(!dp1.IsInFinder());
            CHECK(dp1 != UTL_VOID);
            CHECK_EQUAL(0,dp1.GetNumData());
            CHECK_EQUAL(7,dp1.GetPlotHandle());
        }
    }

    {
        DataPlot dp1(2);
        CHECK(dp1.Valid());
        CHECK(!dp1.IsInFinder());
        CHECK(dp1 != UTL_VOID);
        CHECK_EQUAL(0,dp1.GetNumData());
        CHECK_EQUAL(2,dp1.GetPlotHandle());

        DataPlot dp2(dp1.GetPlotHandle());
        CHECK(dp2.Valid());
        CHECK(!dp2.IsInFinder());
        CHECK(dp2 != UTL_VOID);
        CHECK_EQUAL(0,dp2.GetNumData());
        CHECK_EQUAL(dp1.GetPlotHandle(),dp2.GetPlotHandle());

        DataPlot dp3 = DataPlot::Find(dp1.GetPlotHandle());
        CHECK(dp3.Valid());
        CHECK(!dp3.IsInFinder());
        CHECK(dp3 != UTL_VOID);
        CHECK_EQUAL(0,dp3.GetNumData());
        CHECK_EQUAL(dp1.GetPlotHandle(),dp3.GetPlotHandle());


        DataPlot dp4, dp5, dp6, dp7;

        CHECK_EQUAL(8,dp4.GetPlotHandle());
        CHECK_EQUAL(9,dp5.GetPlotHandle());
        CHECK_EQUAL(10,dp6.GetPlotHandle());
        CHECK_EQUAL(11,dp7.GetPlotHandle());
    }
}

bool operator==(const UTL::PlotConfig & lh, const UTL::PlotConfig & rh)
{
    return (lh.Title           == rh.Title           &&
            lh.SubTitle        == rh.SubTitle        &&
            lh.Type            == rh.Type            &&
            lh.BGColor         == rh.BGColor         &&
            lh.Persistence     == rh.Persistence     &&
            lh.Legend          == rh.Legend          &&
            lh.EnableVertGrid  == rh.EnableVertGrid  &&
            lh.EnableHorizGrid == rh.EnableHorizGrid &&
            lh.SwapXandY       == rh.SwapXandY);
}

bool operator==(const UTL::PlotDataConfig & lh, const UTL::PlotDataConfig & rh)
{
    return (lh.Type       == rh.Type       &&
            lh.Color      == rh.Color      &&
            lh.Width      == rh.Width      &&
            lh.Precision  == rh.Precision  &&
            lh.XAxisIndex == rh.XAxisIndex &&
            lh.YAxisIndex == rh.YAxisIndex &&
            lh.ZAxisIndex == rh.ZAxisIndex &&
            lh.HistogramBinCount == rh.HistogramBinCount);
}

bool operator==(const UTL::PlotAxisConfig & lh, const UTL::PlotAxisConfig & rh)
{
    return (lh.Mode          == rh.Mode          &&
            lh.Label         == rh.Label         &&
            lh.Units         == rh.Units         &&
            lh.Multiplier    == rh.Multiplier    &&
	    lh.Offset        == rh.Offset        &&
            lh.TotalTicks    == rh.TotalTicks    &&
            lh.NumMajorTicks == rh.NumMajorTicks &&
            lh.Width         == rh.Width         &&
            lh.Precision     == rh.Precision     &&
            lh.Min           == rh.Min           &&
            lh.Max           == rh.Max           &&
            lh.DisplayAsLog  == rh.DisplayAsLog);
}

TEST(PlotWS2)
{
    PlotWS ws1;
    UTL::DataPlot dp1;

    CHECK(!ws1.IsShownAsTab());
    CHECK(!dp1.IsInFinder());

    FloatS1D s1d(10,0);
    FloatM1D m1d(10,0);

    dp1.SetView(PLOT_WAVE_VIEW);
    CHECK_EQUAL(PLOT_WAVE_VIEW,dp1.GetView());
    CHECK(!dp1.IsInFinder());

    dp1.SetName("DataPlot1");
    CHECK_EQUAL("DataPlot1",dp1.GetName());
    CHECK(!dp1.IsInFinder());

    PlotConfig config("Title1","Subtitle1",WAVEFORM_3D), defplotcfg;
    config.SetupWF(UTL::PLOT_LEGEND_LEFT,false,true);
    config.BGColor = 10;
    config.Persistence = 12;

    dp1.ConfigurePlot(config);
    CHECK(config == dp1.GetPlotConfig());

    CHECK(dp1.SetData("S1D", s1d));
    CHECK_EQUAL(1, dp1.GetNumData());

    CHECK(dp1.SetData("M1D", m1d));
    CHECK_EQUAL(2, dp1.GetNumData());

    CHECK_EQUAL("S1D",dp1.GetDataName(0));
    CHECK_EQUAL("M1D",dp1.GetDataName(1));

    CHECK_EQUAL(0, dp1.GetDataIndex("S1D"));
    CHECK_EQUAL(1, dp1.GetDataIndex("M1D"));

    CHECK_EQUAL(s1d, dp1.GetData("S1D"));
    CHECK_EQUAL(m1d, dp1.GetData("M1D"));

    CHECK_EQUAL(s1d, dp1.GetData(0));
    CHECK_EQUAL(m1d, dp1.GetData(1));

    UTL::PlotDataConfig cf1(UTL::DECIMAL_RADIX, 10, 2, 0, 0, 0), cf2(UTL::FIXED_WIDTH, -1, 3, 1, 0, 1), defcfg;

    CHECK(dp1.ConfigureData("S1D",cf1));
    CHECK(dp1.ConfigureData("M1D",cf2));

    CHECK(cf1 == dp1.GetDataConfig("S1D"));
    CHECK(cf2 == dp1.GetDataConfig("M1D"));

    {
        UTL::DataPlot dp2;
        dp2 = dp1.Copy();

        UTL::PlotConfig config = dp2.GetPlotConfig();

        CHECK(dp2.GetPlotHandle() != dp1.GetPlotHandle());

        CHECK_EQUAL(2, dp2.GetNumData());
    
        CHECK_EQUAL("S1D",dp2.GetDataName(0));
        CHECK_EQUAL("M1D",dp2.GetDataName(1));
    
        CHECK_EQUAL(0, dp2.GetDataIndex("S1D"));
        CHECK_EQUAL(1, dp2.GetDataIndex("M1D"));
    
        CHECK_EQUAL(s1d, dp2.GetData("S1D"));
        CHECK_EQUAL(m1d, dp2.GetData("M1D"));
    
        CHECK_EQUAL(s1d, dp2.GetData(0));
        CHECK_EQUAL(m1d, dp2.GetData(1));
    
        CHECK(dp2.ConfigureData("S1D",cf1));
        CHECK(dp2.ConfigureData("M1D",cf2));
    
        CHECK(cf1 == dp2.GetDataConfig("S1D"));
        CHECK(cf2 == dp2.GetDataConfig("M1D"));

        dp2.RemoveData("S1D", false);
        dp2.RemoveData(1, true);
        CHECK_EQUAL(UTL_VOID, dp2.GetData("S1D"));
        CHECK_EQUAL(UTL_VOID, dp2.GetData(0));
        CHECK(cf1 == dp2.GetDataConfig("S1D"));

        CHECK_EQUAL(UTL_VOID, dp2.GetData("M1D"));
        CHECK_EQUAL(UTL_VOID, dp2.GetData(1));
        CHECK(defcfg == dp2.GetDataConfig("M1D"));

        {
            UTL::DataPlot dp3;
            dp3 = dp2;

            dp3.ClearPlot();
    
            CHECK_EQUAL(0, dp3.GetNumData());
    
            CHECK_EQUAL(PLOT_WAVE_VIEW,dp3.GetView());
            CHECK_EQUAL("DataPlot1",dp3.GetName());
            CHECK(!dp3.IsInFinder());
        
            CHECK(config == dp3.GetPlotConfig());
        
            dp3.ResetPlot();
    
            CHECK_EQUAL(0, dp3.GetNumData());
    
            CHECK_EQUAL(PLOT_DEFAULT_VIEW,dp3.GetView());
            CHECK_EQUAL("",dp3.GetName());
            CHECK(!dp3.IsInFinder());
        
            CHECK(defplotcfg == dp3.GetPlotConfig());
        }
        {
            UTL::DataPlot dp3;
            dp3 = dp2;
            dp3.ResetPlot();
    
            CHECK_EQUAL(0, dp3.GetNumData());
    
            CHECK_EQUAL(PLOT_DEFAULT_VIEW,dp3.GetView());
            CHECK_EQUAL("",dp3.GetName());
            CHECK(!dp3.IsInFinder());

            CHECK(defplotcfg == dp3.GetPlotConfig());
        }
    }


    dp1.AddToFinder("Group1");
    int it1 = ws1.AddPlot(dp1);
    CHECK(!ws1.IsShownAsTab());
    CHECK(dp1.IsInFinder());
    {
        UTL::DataPlot tmp = ws1.GetPlot(it1);
        CHECK_EQUAL(dp1.GetPlotHandle(), tmp.GetPlotHandle());
    
        CHECK(tmp.IsInFinder());
    
        tmp.SetName("TestName");
    
        CHECK_EQUAL("TestName",ws1.GetPlot(it1).GetName());
    }
    {
        PlotWS ws2 = ws1;
    
        CHECK_EQUAL(ws1.GetWorkspaceHandle(),ws2.GetWorkspaceHandle());
    }
    {
        PlotWS ws2;
        ws2 = ws1;
    
        CHECK_EQUAL(ws1.GetWorkspaceHandle(),ws2.GetWorkspaceHandle());
    }
    {
        PlotWS ws2 = ws1.Copy();
    
        CHECK_EQUAL(ws1.GetWorkspaceHandle()+2,ws2.GetWorkspaceHandle());
    }
}


TEST(Serialize)
{

    PlotWS ws1;
    UTL::DataPlot dp0,dp1,dp2;

    FloatS1D s1d(10,0);
    FloatM1D m1d(10,0);

    dp1.SetView(PLOT_WAVE_VIEW);

    dp1.SetName("DataPlot1");

    PlotConfig config("Title1","Subtitle1",WAVEFORM_3D), defplotcfg;
    config.SetupWF(UTL::PLOT_LEGEND_LEFT,false,true);
    config.BGColor = 10;
    config.Persistence = 12;

    dp1.ConfigurePlot(config);

    PlotAxisConfig ax1(UTL::PLOT_SCALE_ON_FIRST, "Label1", "mA", 4.2);
    PlotAxisConfig ax2(UTL::PLOT_AUTO_SCALE,"Label2", "mV", 2.4);
    PlotAxisConfig ax3(UTL::PLOT_SCALE_ON_FIRST, "Label3", "mA", 1.2);
    PlotAxisConfig ax4(UTL::PLOT_SCALE_ON_FIRST, "Label4", "mA", 3.2);
    PlotAxisConfig ax5(UTL::PLOT_AUTO_SCALE,"Label5", "mV", 4.4);

    // itext_archive does not handle nan/inf
    ax1.Min = ax2.Min = ax3.Min = ax4.Min = ax5.Min = 0;
    ax1.Max = ax2.Max = ax3.Max = ax4.Max = ax5.Max = 0;

    dp1.ConfigureAxis(X_PLOT_AXIS, 0, ax1);
    dp1.ConfigureAxis(X_PLOT_AXIS, 1, ax2);
    dp1.ConfigureAxis(Y_PLOT_AXIS, 0, ax3);
    dp1.ConfigureAxis(Z_PLOT_AXIS, 0, ax4);
    dp1.ConfigureAxis(Z_PLOT_AXIS, 1, ax5);

    CHECK(dp1.SetData("S1D", s1d));
    CHECK(dp1.SetData("M1D", m1d));

    UTL::PlotDataConfig cf1(UTL::DECIMAL_RADIX, 10, 2, 0, 0, 0), cf2(UTL::FIXED_WIDTH, -1, 3, 1, 0, 1), defcfg;

    CHECK(dp1.ConfigureData("S1D",cf1));
    CHECK(dp1.ConfigureData("M1D",cf2));

    dp1.AddToFinder("Group1");
    ws1.AddPlot(dp1);

    CHECK(dp2.SetData("S1D", s1d));

    if (1)
    {
        std::stringstream strm, strm2;
        {
            boost::archive::text_oarchive oa(strm);
    
            //cout << CurrentPlotVersion() << endl;
            utl_DataPlotSerializeData tmp(dp1);
    
            int x = 12345;
    
            oa << tmp;

            //cout << strm.str() << endl << endl;
        }
    
        {
            strm.seekp(0);
            boost::archive::text_iarchive ia(strm);
    
            utl_DataPlotSerializeData tmp;
    
            int x = 0;
    
            ia >> tmp;
    
            //cout << strm.str() << endl;
            boost::archive::text_oarchive oa(strm2);
            oa << tmp;
            //tmp.SetName("blargh");

            //oa << tmp;
    
            //cout << strm2.str() << endl << endl;
        }
    }

    if (1)
    {
        std::stringstream strm, strm2;
        {
            boost::archive::text_oarchive oa(strm);
    
            //cout << CurrentPlotVersion() << endl;
            utl_PlotWSSerializeData tmp(ws1);
    
            int x = 12345;
    
            oa << tmp;

            //cout << strm.str() << endl << endl;
        }
    
        {
            strm.seekp(0);
            boost::archive::text_iarchive ia(strm);
    
            utl_PlotWSSerializeData tmp;
    
            int x = 0;
    
            ia >> tmp;
    
            //cout << strm.str() << endl;
            boost::archive::text_oarchive oa(strm2);
            oa << tmp;
            //tmp.SetName("blargh");

            //oa << tmp;
    
            //cout << strm2.str() << endl << endl;
        }
    }


}


// *****************************************************************************
#include <dev/UTLDriverManager.h>

bool PreSetup()
{
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();

    return true;
}

bool PostSetup()
{
    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, PostSetup);

