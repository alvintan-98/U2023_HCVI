#include <boost/test/unit_test.hpp>
#include "UipcInterfaces.h"
#include "ubi/WaferDescriptorInterface.h"
#include <vector>
#include <iostream>

using namespace std;
using namespace LTXC::UBI;


string stringify(const ExpressionValue &value)
{
    string ret = value.Name + "=" + value.Expr + "; (" + value.Units + ") " + (value.Valid?"Valid":"Invalid");
    return ret;
}

ostream& operator<< (ostream& out, ExpressionValue& expr) 
{
    out << expr.Name << "=" << expr.Expr << "; (" << expr.Units << ") " << (expr.Valid?"Valid":"Invalid") << endl;
    return out;
}

void checkSimpleWaferBasics(const AllWaferDescriptorData &descData)
{
    BOOST_CHECK_EQUAL("Wafer", descData.SubstrateType);
    BOOST_CHECK_EQUAL("SimpleWafer.NUMX=59; () Valid", stringify(descData.NumXDie));
    BOOST_CHECK_EQUAL("SimpleWafer.NUMY=60; () Valid", stringify(descData.NumYDie));
    BOOST_CHECK_EQUAL("LowerLeft", descData.OriginLocation);
    BOOST_CHECK_EQUAL("SimpleWafer.Diameter=228.6mMeter; (Meter) Valid", stringify(descData.Diameter));
    BOOST_CHECK_EQUAL("SimpleWafer.X=3.5mMeter; (Meter) Valid", stringify(descData.DieXLength));
    BOOST_CHECK_EQUAL("SimpleWafer.Y=3.3mMeter; (Meter) Valid", stringify(descData.DieYLength));
    BOOST_CHECK_EQUAL((int)WaferDirection::BOTTOM, (int)descData.Orientation);
    BOOST_CHECK_EQUAL(3540, descData.NumberOfDie);
    BOOST_CHECK_EQUAL(1, descData.XCoord1stDie);
    BOOST_CHECK_EQUAL(2, descData.YCoord1stDie);
    BOOST_CHECK_EQUAL(6, descData.XPosition1stDie);
    BOOST_CHECK_EQUAL(7, descData.YPosition1stDie);
    BOOST_CHECK_EQUAL((int)WaferDirection::RIGHT, (int)descData.IncXDirection);
    BOOST_CHECK_EQUAL((int)WaferDirection::TOP, (int)descData.IncYDirection);
    BOOST_CHECK_EQUAL((int)WaferDisplayMode::DISPLAY_SW_BIN, (int)descData.DisplayMode);
    BOOST_CHECK_EQUAL(true, descData.IsWafer);
    BOOST_CHECK_EQUAL("'${LTXHOME}/testers/${LTX_TESTER}/wafermap/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}.xml'", descData.SaveDestination);
    BOOST_CHECK_EQUAL("SimpleWafer.AutoSaveEnable=TRUE; () Valid", stringify(descData.AutoSaveEnable));
}

vector<AllWaferPointData> generateWaferPoints()
{
    vector<AllWaferPointData> points;
    AllWaferPointData pt;
    pt.XCoord=1;pt.YCoord=2;pt.SwBin=1000;pt.HwBin=1;pt.SwBinName="GoodDUT";pt.SerialN=1;pt.State=WaferTestState::WAFER_PASS;pt.Site=1;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=2;pt.YCoord=2;pt.SwBin=1;pt.HwBin=1;pt.SwBinName="BIN_01";pt.SerialN=2;pt.State=WaferTestState::WAFER_PASS;pt.Site=2;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=3;pt.YCoord=2;pt.SwBin=1000;pt.HwBin=1;pt.SwBinName="GoodDUT";pt.SerialN=3;pt.State=WaferTestState::WAFER_PASS;pt.Site=3;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=4;pt.YCoord=2;pt.SwBin=2000;pt.HwBin=4;pt.SwBinName="BadDUT";pt.SerialN=4;pt.State=WaferTestState::WAFER_FAIL;pt.Site=4;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=5;pt.YCoord=2;pt.SwBin=3;pt.HwBin=3;pt.SwBinName="BIN_03";pt.SerialN=5;pt.State=WaferTestState::WAFER_FAIL;pt.Site=5;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=6;pt.YCoord=2;pt.SwBin=2000;pt.HwBin=4;pt.SwBinName="BadDUT";pt.SerialN=6;pt.State=WaferTestState::WAFER_FAIL;pt.Site=6;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=7;pt.YCoord=2;pt.SwBin=7;pt.HwBin=7;pt.SwBinName="BIN_07";pt.SerialN=7;pt.State=WaferTestState::WAFER_FAIL;pt.Site=7;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=8;pt.YCoord=2;pt.SwBin=7;pt.HwBin=7;pt.SwBinName="BIN_07";pt.SerialN=8;pt.State=WaferTestState::WAFER_FAIL;pt.Site=8;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=9;pt.YCoord=2;pt.SwBin=1000;pt.HwBin=1;pt.SwBinName="GoodDUT";pt.SerialN=9;pt.State=WaferTestState::WAFER_PASS;pt.Site=9;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=16;pt.YCoord=2;pt.SwBin=1000;pt.HwBin=1;pt.SwBinName="GoodDUT";pt.SerialN=10;pt.State=WaferTestState::WAFER_PASS;pt.Site=10;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=15;pt.YCoord=2;pt.SwBin=1;pt.HwBin=1;pt.SwBinName="BIN_01";pt.SerialN=11;pt.State=WaferTestState::WAFER_PASS;pt.Site=11;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=14;pt.YCoord=2;pt.SwBin=3;pt.HwBin=3;pt.SwBinName="BIN_03";pt.SerialN=12;pt.State=WaferTestState::WAFER_FAIL;pt.Site=12;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=13;pt.YCoord=2;pt.SwBin=2000;pt.HwBin=4;pt.SwBinName="BadDUT";pt.SerialN=13;pt.State=WaferTestState::WAFER_FAIL;pt.Site=13;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=12;pt.YCoord=2;pt.SwBin=1000;pt.HwBin=1;pt.SwBinName="GoodDUT";pt.SerialN=14;pt.State=WaferTestState::WAFER_PASS;pt.Site=14;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=11;pt.YCoord=2;pt.SwBin=1000;pt.HwBin=1;pt.SwBinName="GoodDUT";pt.SerialN=15;pt.State=WaferTestState::WAFER_PASS;pt.Site=15;pt.RetestFlag=false;
    points.push_back(pt);
    pt.XCoord=10;pt.YCoord=2;pt.SwBin=2000;pt.HwBin=4;pt.SwBinName="BadDUT";pt.SerialN=16;pt.State=WaferTestState::WAFER_FAIL;pt.Site=16;pt.RetestFlag=false;
    points.push_back(pt);

    return points;
}
                        // index 0 unused;
vector<int> expIndices = {0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

// Test of the WaferDescriptor API.
void UBIWaferDescriptorTest()
{
    try
    {
        UipcInterfaces& interface = UipcInterfaces::instance();
        BOOST_CHECK_EQUAL("WaferDescriptor", interface.baseSymbolLookup().GetBaseSymbolTypeName(UBIWaferDescriptor::uipcClassId));
        vector<UBIReference> waferDescriptors = interface.baseSymbolLookup().GetBaseSymbolList(UBIWaferDescriptor::uipcClassId);
        set<string> expectedWDNames = {"SimpleWafer", "UnrealWafer"};
        set<string> actualWDNames;

        vector<AllWaferPointData> expectedWaferPoints = generateWaferPoints();

        // check before we set any points 
        for (auto entry : waferDescriptors)
        {
            actualWDNames.insert(entry.Name);
            if (entry.Name == "SimpleWafer")
            {
                UBIWaferDescriptor wDescriptor(static_cast<UBIWaferDescriptor>(entry.Object));
                AllWaferDescriptorData descData = wDescriptor.GetData(LTXC::UBI::GetDataContext());
                checkSimpleWaferBasics(descData);
                BOOST_CHECK_EQUAL(0, descData.NumPoints);
                BOOST_CHECK_EQUAL(0, descData.NumTested);

                for (auto point : expectedWaferPoints)
                {
                    wDescriptor.SetPoint(point.SwBin, point.State==WaferTestState::WAFER_PASS, point.HwBin, point.SerialN, point.Site, point.SwBinName);
                }
                descData = wDescriptor.GetData(LTXC::UBI::GetDataContext());
                checkSimpleWaferBasics(descData);
                BOOST_CHECK_EQUAL(expectedWaferPoints.size(), descData.NumPoints);
                BOOST_CHECK_EQUAL(expectedWaferPoints.size(), descData.NumTested);
                BOOST_CHECK_EQUAL(expectedWaferPoints.size(), descData.Points.size());
                auto expIt = expectedWaferPoints.begin();
                auto realIt = descData.Points.begin();
                for ( ; (expIt != expectedWaferPoints.end()) && (realIt != descData.Points.end()); ++expIt, ++realIt)
                {
                    BOOST_CHECK_EQUAL(expIt->SwBin, realIt->SwBin);
                    BOOST_CHECK_EQUAL((int)expIt->State, (int)realIt->State);
                    BOOST_CHECK_EQUAL(expIt->HwBin, realIt->HwBin);
                    BOOST_CHECK_EQUAL(expIt->SerialN, realIt->SerialN);
                    BOOST_CHECK_EQUAL(expIt->Site, realIt->Site);
                    BOOST_CHECK_EQUAL(expIt->SwBinName, realIt->SwBinName);
                    BOOST_CHECK_EQUAL(expIt->RetestFlag, realIt->RetestFlag);
                    BOOST_CHECK_EQUAL(expIt->XCoord, realIt->XCoord);
                    BOOST_CHECK_EQUAL(expIt->YCoord, realIt->YCoord);
                }
                BOOST_CHECK_EQUAL_COLLECTIONS(expIndices.begin(), expIndices.end(), descData.RunPointIndex.begin(), descData.RunPointIndex.end());
            }
        }
        BOOST_CHECK_EQUAL_COLLECTIONS(expectedWDNames.begin(), expectedWDNames.end(), actualWDNames.begin(), actualWDNames.end());
    }
    catch (std::exception& e)
    {
        ostringstream errMsg;
        errMsg << "Error in " << __FUNCTION__ << " " << e.what();
        BOOST_ERROR(errMsg.str());
    }
}