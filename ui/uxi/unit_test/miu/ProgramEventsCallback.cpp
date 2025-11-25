#include "ProgramEventsCallback.h"
#include "idl/ProgramEventsData.h"


using namespace std;


void ProgramEventsCallback::testerOs(LTXC::Uxi::TesterOsData && /* data */ )
{
    std::string message;
    messageReceived(ProgramEventsCallbackFlag::TesterOs, std::move(message));
}

void ProgramEventsCallback::lotStart(LTXC::Uxi::LotStartData &&data )
{
    // struct LotInfoPE
    // {
    //     std::string lotId;
    //     int8_t lotStatusTest;
    //     std::string testPassName;
    //     std::string productId;
    //     std::string operatorId;
    //     std::string testFacilityId;
    //     std::string testFloorId;
    //     std::string operationFrequency;
    //     std::string engineeringLotId;
    //     std::string supervisorId;
    //     int8_t testModeCode;
    //     int32_t burninTime;
    //     std::string packageType;
    //     std::string commandModeCode;
    //     std::string testTemperature;
    //     std::string userText;
    //     std::string auxDataFile;
    //     std::string productFamilyId;
    //     std::string dateCode;
    //     std::string fabProcessId;
    //     std::string testSpecName;
    //     std::string testSpecVersion;
    //     std::string flowId;
    //     std::string designVersion;
    //     std::string romCode;
    // }
    // LTXC::Uxi::TimeVal eventTime;
    // LTXC::Uxi::RunType runType;
    // LTXC::Uxi::LotInfoPE lotInfo;
    std::string message = "lotInfo:\n";

    message += "\trunType: ";
    switch (data.runType) {
        case LTXC::Uxi::RunType::Wafer: message += "Wafer\n"; break;
        case LTXC::Uxi::RunType::Strip: message += "Strip\n"; break;
        case LTXC::Uxi::RunType::WaferPcm: message += "WaferPcm\n"; break;
        case LTXC::Uxi::RunType::Unit: message += "Unit\n"; break;
    }
    message += "\tlotId: " + data.lotInfo.lotId + "\n";
    message += "\tlotStatusTest: " + to_string(data.lotInfo.lotStatusTest) + "\n";
    message += "\ttestPassName: " + data.lotInfo.testPassName + "\n";
    message += "\tproductId: " + data.lotInfo.productId + "\n";
    message += "\toperatorId: " + data.lotInfo.operatorId + "\n";
    message += "\ttestFacilityId: " + data.lotInfo.testFacilityId + "\n";
    message += "\ttestFloorId: " + data.lotInfo.testFloorId + "\n";
    message += "\ttestFacilityId: " + data.lotInfo.testFacilityId + "\n";
    message += "\toperationFrequency: " + data.lotInfo.operationFrequency + "\n";
    message += "\tengineeringLotId: " + data.lotInfo.engineeringLotId + "\n";
    message += "\tsupervisorId: " + data.lotInfo.supervisorId + "\n";
    message += "\ttestModeCode: " + to_string(data.lotInfo.testModeCode) + "\n";
    message += "\tburninTime: " + to_string(data.lotInfo.burninTime) + "\n";
    message += "\tpackageType: " + data.lotInfo.packageType + "\n";
    message += "\tcommandModeCode: " + data.lotInfo.commandModeCode + "\n";
    message += "\ttestTemperature: " + data.lotInfo.testTemperature + "\n";
    message += "\tuserText: " + data.lotInfo.userText + "\n";
    message += "\tauxDataFile: " + data.lotInfo.auxDataFile + "\n";
    message += "\tproductFamilyId: " + data.lotInfo.productFamilyId + "\n";
    message += "\tdateCode: " + data.lotInfo.dateCode + "\n";
    message += "\tfabProcessId: " + data.lotInfo.fabProcessId + "\n";
    message += "\ttestSpecName: " + data.lotInfo.testSpecName + "\n";
    message += "\ttestSpecVersion: " + data.lotInfo.testSpecVersion + "\n";
    message += "\tflowId: " + data.lotInfo.flowId + "\n";
    message += "\tdesignVersion: " + data.lotInfo.designVersion + "\n";
    message += "\ttestFacilityId: " + data.lotInfo.testFacilityId + "\n";
    message += "\tromCode: " + data.lotInfo.romCode + "\n";
    messageReceived(ProgramEventsCallbackFlag::LotStart, std::move(message));
}

std::string to_string(LTXC::Uxi::WaferDirection waferDirection)
{
    switch(waferDirection) {
    case LTXC::Uxi::WaferDirection::NoDirection: return "NoDirection";
    case LTXC::Uxi::WaferDirection::Left: return "Left";
    case LTXC::Uxi::WaferDirection::Right: return "Right";
    case LTXC::Uxi::WaferDirection::Top: return "Top";
    case LTXC::Uxi::WaferDirection::Bottom: return "Bottom"; 
    }
    return "";
}

void ProgramEventsCallback::runStart(LTXC::Uxi::RunStartData &&data )
{
    // LTXC::Uxi::RunType runType;
    // LTXC::Uxi::TimeVal eventTime;
    // double waferDiam;
    // double dieSizeX;
    // double dieSizeY;
    // std::string substrateUnits;
    // std::string originLocation;
    // LTXC::Uxi::WaferDirection xAxisOrientation;
    // LTXC::Uxi::WaferDirection yAxisOrientation;
    // int32_t referenceDieX;
    // int32_t referenceDieY;
    // std::string substrateId;
    // std::string substrateType;
    // std::string frameId;
    // std::string maskId;
    // int32_t numXPoints;
    // int32_t numYPoints;
    // int32_t substrateOrientation;

    std::string message = "runStartData:\n";
    message += "waferDiam: " + std::to_string(data.waferDiam) + "\n";
    message += "dieSizeX: " + std::to_string(data.dieSizeX) + "\n";
    message += "dieSizeY: " + std::to_string(data.dieSizeY) + "\n";
    message += "substrateUnits: " + data.substrateUnits + "\n";
    message += "originLocation: " + data.originLocation + "\n";
    message += "xAxisOrientation: " + ::to_string(data.xAxisOrientation) + "\n";
    message += "yAxisOrientation: " + ::to_string(data.yAxisOrientation) + "\n";
    message += "referenceDieX: " + std::to_string(data.referenceDieX) + "\n";
    message += "referenceDieY: " + std::to_string(data.referenceDieY) + "\n";
    message += "substrateId: " + data.substrateId + "\n";
    message += "substrateType: " + data.substrateType + "\n";
    message += "frameId: " + data.frameId + "\n";
    message += "maskId: " + data.maskId + "\n";
    message += "numXPoints: " + std::to_string(data.numXPoints) + "\n";
    message += "numYPoints: " + std::to_string(data.numYPoints) + "\n";
    message += "substrateOrientation: " + std::to_string(data.substrateOrientation) + "\n";
    messageReceived(ProgramEventsCallbackFlag::RunStart, std::move(message));
}

void ProgramEventsCallback::runSummary(LTXC::Uxi::RunSummaryData &&data )
{
    // LTXC::Uxi::TimeVal eventTime;
    // std::vector<LTXC::Uxi::BinInfoPE> softBinInfo;
    // std::vector<LTXC::Uxi::BinInfoPE> hardBinInfo;
    // std::vector<LTXC::Uxi::SiteSummaryPE> siteSummary;
    // uint32_t totalPartsTested;
    // uint32_t totalPartsPassed;
    // std::string waferUserDesc;
    // std::string execDesc;
    // bool isPartialRunSummary;
    std::string message = "runSummaryData:\n";
    message += "softBins: ";
    int idx = 0;
    for (auto softBin : data.softBinInfo)
    {
        message += "\t" + softBin.name + "(" + to_string(softBin.id) + "){" + string(softBin.passFail == LTXC::Uxi::BinPassFail::Pass ? "P" : "F") + "} = [";
        idx = 0;
        for (auto binTotal: softBin.totals)
            message += (idx++ ? ", " : "") + to_string(binTotal);
        message += "]\n";
    }
    message += "hardBins: ";
    for (auto hardBin : data.hardBinInfo)
    {
        message += "\t" + hardBin.name + "(" + to_string(hardBin.id) + "){" + string(hardBin.passFail == LTXC::Uxi::BinPassFail::Pass ? "P" : "F") + "} = [";
        idx = 0;
        for (auto binTotal: hardBin.totals)
            message += (idx++ ? ", " : "") + to_string(binTotal);
        message += "]\n";
    }
    for (auto siteSummary : data.siteSummary)
        message += "siteId:" + to_string(siteSummary.siteId) + 
                    ", partCount:" + to_string(siteSummary.partCount) + 
                    ", totalPass:" + to_string(siteSummary.totalPass) + "\n";
    message += "totalPartsTested: " + to_string(data.totalPartsTested) + "\n";
    message += "totalPartsPassed: " + to_string(data.totalPartsPassed) + "\n";
    message += "waferUserDesc: " + data.waferUserDesc + "\n";
    message += "execDesc: " + data.execDesc + "\n";
    message += "isPartialRunSummary: " + to_string(data.isPartialRunSummary) + "\n";
    messageReceived(ProgramEventsCallbackFlag::RunSummary, std::move(message));
}

void ProgramEventsCallback::startOfTest(LTXC::Uxi::StartOfTestData &&data )
{
    // struct StartOfTestData
    // {
    //     LTXC::Uxi::TimeVal eventTime;
    //     double unitIndexTime;
    //     std::vector<bool> isSiteLoaded;
    //     std::vector<bool> isSiteActive;
    //     std::vector<bool> isSiteSelected;
    //     std::string retestCode;
    //     std::vector<int32_t> xCoords;
    //     std::vector<int32_t> yCoords;
    // }
    std::string message = "startOfTestData:\n";
    message += "sitesLoaded: ";
    for (auto loaded : data.isSiteLoaded)
        message += (loaded ? "T, ":"F, ");
    message += "\nsitesActive: ";
    for (auto activeSite : data.isSiteActive)
        message += (activeSite ? "T, ":"F, ");
    message += "\nsitesSelected: ";
    for (auto selectedSite : data.isSiteSelected)
        message += (selectedSite ? "T, ":"F, ");
    message += "\nxCoords: ";
    for (auto xCoord : data.xCoords)
        message += to_string(xCoord) + ", ";
    message += "\nyCoords: ";
    for (auto yCoord : data.yCoords)
        message += to_string(yCoord) + ", ";
    message += "\nretestCode: " + data.retestCode;
    message += "\n";
    messageReceived(ProgramEventsCallbackFlag::StartOfTest, std::move(message));
}

void ProgramEventsCallback::endOfTest(LTXC::Uxi::EndOfTestData &&data )
{
    // struct SiteResultPE
    // {
    //     int32_t site;
    //     int32_t serial;
    //     int32_t softBin;
    //     int32_t hardBin;
    //     int32_t pass;
    // }
    // LTXC::Uxi::TimeVal eventTime;
    // std::vector<LTXC::Uxi::SiteResultPE> siteResults;
    // double overallTestTime;

    std::string message = "endOfTestData:\n";
    message += "siteResults: ";
    for (auto siteResult : data.siteResults)
    {
        message += "site: " + std::to_string(siteResult.site) + ", ";
        message += "serial: " + std::to_string(siteResult.serial) + ", ";
        message += "softBin: " + std::to_string(siteResult.softBin) + ", ";
        message += "hardBin: " + std::to_string(siteResult.hardBin) + ", ";
        message += "pass: " + std::to_string(siteResult.pass) + "\n";
    }
    messageReceived(ProgramEventsCallbackFlag::EndOfTest, std::move(message));
}

void ProgramEventsCallback::testData(LTXC::Uxi::TestDataData &&/* data*/ )
{
    std::string message;
    messageReceived(ProgramEventsCallbackFlag::TestData, std::move(message));
}

void ProgramEventsCallback::testProgramLoad(LTXC::Uxi::TestProgramLoadData &&data )
{
    std::string message(data.testProgramFile);
            //     LTXC::Uxi::TimeVal eventTime;
            // std::string softwareId;
            // std::string testProgramFile;
            // LTXC::Uxi::StartEnd startEnd;
            // LTXC::Uxi::LoadEvent loadEvent;
            // LTXC::Uxi::LoadStatus loadStatus;
            // std::string jobName;
            // std::string jobVersion;
            // std::string testSpecificationName;
            // std::string testSpecificationVersion;

    messageReceived(ProgramEventsCallbackFlag::TestProgramLoad, std::move(message));
}

void ProgramEventsCallback::fileChange(LTXC::Uxi::FileChangeData &&/* data*/ )
{
    std::string message;
    messageReceived(ProgramEventsCallbackFlag::FileChange, std::move(message));
}

void ProgramEventsCallback::configuration(LTXC::Uxi::ConfigurationData &&/* data*/ )
{
    std::string message;
    messageReceived(ProgramEventsCallbackFlag::Configuration, std::move(message));
}

