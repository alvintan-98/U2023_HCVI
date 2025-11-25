#include <boost/test/unit_test.hpp>
#include "UipcInterfaces.h"
#include "ubi/BinMapInterface.h"
#include "ubi/BinInterface.h"
#include <iostream>
#include <vector>

using namespace std;
using namespace LTXC::UBI;

struct BinData {
    vector<string> names;
    vector<int> hwBins;
    vector<int> swBins;
    vector<bool> binTypes;
    vector<bool> overFlows;
    vector<int> colorMapIndexs;
};
// Test of the Flow API.
void UBIBinMapTest()
{
    try
    {
        UipcInterfaces& interface = UipcInterfaces::instance();
        BOOST_CHECK_EQUAL("BinMap", interface.baseSymbolLookup().GetBaseSymbolTypeName(UBIBinMap::uipcClassId));
        vector<UBIReference> binMaps = interface.baseSymbolLookup().GetBaseSymbolList(UBIBinMap::uipcClassId);

        for (auto binMap : binMaps)
        {
            string binMapName = binMap.Name;
            UBIBinMap bMap(binMap.Object);
            BinMapData binMapData = bMap.GetData(GetDataContext());
            std::vector<UBIReference> bins = binMapData.bins;

            // gather actual data from bin maps
            BinData actualBinsData;
            for (auto bin : bins)
            {
                UBIBin ubiBinObject0(bin.Object);
                auto binData = ubiBinObject0.GetData(GetDataContext());
                actualBinsData.names.push_back(bin.Name);
                actualBinsData.hwBins.push_back(binData.HwBin);
                actualBinsData.swBins.push_back(binData.SwBin);
                actualBinsData.binTypes.push_back(binData.BinType);
                actualBinsData.overFlows.push_back(binData.OverFlow);
                actualBinsData.colorMapIndexs.push_back(binData.ColorMapIndex);
            }

            BinData expectedBinsData;

            if (binMapName == "BinMapTest1")
            {
                BOOST_CHECK_EQUAL(bins.size(), 11);

                expectedBinsData.names = { "BIN_00", "BIN_01", "BIN_02", "BIN_03", "BIN_04", "BIN_05", "BIN_06", "BIN_07", "BIN_08", "BIN_09", "evDefaultBin" };
                expectedBinsData.hwBins = { 0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 0};
                expectedBinsData.swBins = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, -1};
                expectedBinsData.binTypes =  { true, false, true, false, true, false, true, false, true, false, false};
                expectedBinsData.overFlows = { true, true, true, true, true, false, true, true, true, false, true};
                expectedBinsData.colorMapIndexs = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 2};

            }
            else if (binMapName == "BinMapTest2")
            {
                BOOST_CHECK_EQUAL(bins.size(), 5);

                expectedBinsData.names = { "BIN_01", "BIN_03", "BIN_07", "BIN_08", "evDefaultBin" };
                expectedBinsData.hwBins = { 10, 30, 70, 80, 0 };
                expectedBinsData.swBins = { 1, 3, 7, 8, -1 };
                expectedBinsData.binTypes =  { false, false, false, true, false};
                expectedBinsData.overFlows = { true, true, true, true, true };
                expectedBinsData.colorMapIndexs = { 1, 3, 7, 8, 2 };

            }
            
            // after setting expected data, verify information
            BOOST_CHECK_EQUAL_COLLECTIONS(expectedBinsData.names.begin(), expectedBinsData.names.end(), actualBinsData.names.begin(), actualBinsData.names.end());
            BOOST_CHECK_EQUAL_COLLECTIONS(expectedBinsData.hwBins.begin(), expectedBinsData.hwBins.end(), actualBinsData.hwBins.begin(), actualBinsData.hwBins.end());
            BOOST_CHECK_EQUAL_COLLECTIONS(expectedBinsData.swBins.begin(), expectedBinsData.swBins.end(), actualBinsData.swBins.begin(), actualBinsData.swBins.end());
            BOOST_CHECK_EQUAL_COLLECTIONS(expectedBinsData.binTypes.begin(), expectedBinsData.binTypes.end(), actualBinsData.binTypes.begin(), actualBinsData.binTypes.end());
            BOOST_CHECK_EQUAL_COLLECTIONS(expectedBinsData.overFlows.begin(), expectedBinsData.overFlows.end(), actualBinsData.overFlows.begin(), actualBinsData.overFlows.end());
            BOOST_CHECK_EQUAL_COLLECTIONS(expectedBinsData.colorMapIndexs.begin(), expectedBinsData.colorMapIndexs.end(), actualBinsData.colorMapIndexs.begin(), actualBinsData.colorMapIndexs.end());
        }
    }
    catch (std::exception& e)
    {
        ostringstream errMsg;
        errMsg << "Error in " << __FUNCTION__ << " " << e.what();
        BOOST_ERROR(errMsg.str());
    }
}
