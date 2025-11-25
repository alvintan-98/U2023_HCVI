
#include "ProgramEventsPublisherImpl.h"
#include "BridgeStateNotification.h"
#include "evxa/StateNotification.hxx"

using namespace LTXC;
using namespace std;

extern BridgeStateNotification* stateNotification;
ProgramEventsPublisherImpl* publisherImpl;

// namespace
// {
// LTXC::Uxi::ProgramEventType convert(LTXC::Uii::ProgramEventType const &type)
// {
//     switch(type) {
//         case LTXC::Uii::ProgramEventType::LotStart: return LTXC::Uxi::ProgramEventType::LotStart;
//         case LTXC::Uii::ProgramEventType::TesterOs: return LTXC::Uxi::ProgramEventType::TesterOs;
//         case LTXC::Uii::ProgramEventType::RunStart: return LTXC::Uxi::ProgramEventType::RunStart;
//         case LTXC::Uii::ProgramEventType::RunSummary: return LTXC::Uxi::ProgramEventType::RunSummary;
//         case LTXC::Uii::ProgramEventType::StartOfTest: return LTXC::Uxi::ProgramEventType::StartOfTest;
//         case LTXC::Uii::ProgramEventType::EndOfTest: return LTXC::Uxi::ProgramEventType::EndOfTest;
//         case LTXC::Uii::ProgramEventType::TestData: return LTXC::Uxi::ProgramEventType::TestData;
//         case LTXC::Uii::ProgramEventType::Halt: return LTXC::Uxi::ProgramEventType::Halt;
//         case LTXC::Uii::ProgramEventType::MaintStart: return LTXC::Uxi::ProgramEventType::MaintStart;
//         case LTXC::Uii::ProgramEventType::MaintEnd: return LTXC::Uxi::ProgramEventType::MaintEnd;
//         case LTXC::Uii::ProgramEventType::FileChange: return LTXC::Uxi::ProgramEventType::FileChange;
//         case LTXC::Uii::ProgramEventType::TestProgramSetupInfo: return LTXC::Uxi::ProgramEventType::TestProgramSetupInfo;
//         case LTXC::Uii::ProgramEventType::TestProgramLoad: return LTXC::Uxi::ProgramEventType::TestProgramLoad;
//         case LTXC::Uii::ProgramEventType::Configuration: return LTXC::Uxi::ProgramEventType::Configuration;
//         default: throw std::runtime_error("Unknown ProgramEventType");
//     }
// }
// }

// private:
//     std::shared_ptr<LTXC::Uipc::AutoRemoteServer> remoteServer;
//     std::shared_ptr<LTXC::Uipc::AutoObject<LTXC::Uii::ProgramEventsPublisher>> remotePublisher;
//     std::shared_ptr<BridgeProgramEventsCallback> bridgeProgramEventsCallback;
//     std::shared_ptr<LTXC::Uipc::LocalServer> localServer;
// };

///////////////////////////////////////////////////////////////////////////////////////////////////

LTXC::Uii::ProgramEventType convert(LTXC::Uxi::ProgramEventType type)
{
    return static_cast<LTXC::Uii::ProgramEventType>(type);
}

LTXC::Uxi::TimeVal convert(LTXC::Uii::TimeVal const &data)
{
    return LTXC::Uxi::TimeVal{ data.seconds, data.uSeconds};
}

LTXC::Uxi::StartEnd convert(LTXC::Uii::StartEnd const &data)
{
    return static_cast<LTXC::Uxi::StartEnd>(data);
}

LTXC::Uxi::TesterEventType convert(LTXC::Uii::TesterEventType const &data)
{
    return static_cast<LTXC::Uxi::TesterEventType>(data);
}

LTXC::Uxi::OnlineMode convert(LTXC::Uii::OnlineMode const &data)
{
    return static_cast<LTXC::Uxi::OnlineMode>(data);
}

LTXC::Uxi::UserMode convert(LTXC::Uii::UserMode const &data)
{
    return static_cast<LTXC::Uxi::UserMode>(data);
}

LTXC::Uxi::TesterOsData convert(LTXC::Uii::TesterOsData const &data)
{
    return LTXC::Uxi::TesterOsData { convert(data.eventTime), convert(data.startEnd), convert(data.eventType), convert(data.onlineMode), data.softwareId, convert(data.userMode)};
}
///////////////////////////////////////////////////////////////////////////////////////////////////

LTXC::Uxi::LotInfoPE convert(LTXC::Uii::LotInfo const &data)
{
    return LTXC::Uxi::LotInfoPE(
            data.lotId,
            data.lotStatusTest,
            data.testPassName,
            data.productId,
            data.operatorId,
            data.testFacilityId,
            data.testFloorId,
            data.operationFrequency,
            data.engineeringLotId,
            data.supervisorId,
            data.testModeCode,
            data.burninTime,
            data.packageType,
            data.commandModeCode,
            data.testTemperature,
            data.userText,
            data.auxDataFile,
            data.productFamilyId,
            data.dateCode,
            data.fabProcessId,
            data.testSpecName,
            data.testSpecVersion,
            data.flowId,
            data.designVersion,
            data.romCode
    );
}

LTXC::Uxi::RunType convert(LTXC::Uii::RunType const &data)
{
    return static_cast<LTXC::Uxi::RunType>(data);
}

LTXC::Uxi::LotStartData convert(LTXC::Uii::LotStartData const &data)
{
    return LTXC::Uxi::LotStartData(convert(data.eventTime), convert(data.runType), convert(data.lotInfo));
}
///////////////////////////////////////////////////////////////////////////////////////////////////

LTXC::Uxi::WaferDirection convert(LTXC::Uii::WaferDirection const &data)
{
    return static_cast<LTXC::Uxi::WaferDirection>(data);
}

LTXC::Uxi::RunStartData convert(LTXC::Uii::RunStartData const &data)
{
    return LTXC::Uxi::RunStartData(
            convert(data.runType),
            convert(data.eventTime),
            data.waferDiam,
            data.dieSizeX,
            data.dieSizeY,
            data.substrateUnits,
            data.originLocation,
            convert(data.xAxisOrientation),
            convert(data.yAxisOrientation),
            data.referenceDieX,
            data.referenceDieY,
            data.substrateId,
            data.substrateType,
            data.frameId,
            data.maskId,
            data.numXPoints,
            data.numYPoints,
            data.substrateOrientation
        );
}
///////////////////////////////////////////////////////////////////////////////////////////////////

LTXC::Uxi::BinPassFail convert(LTXC::Uii::BinPassFail const &data)
{
    return static_cast<LTXC::Uxi::BinPassFail>(data);
}

LTXC::Uxi::BinInfoPE convert(LTXC::Uii::BinInfo const &data)
{
    return LTXC::Uxi::BinInfoPE(
        data.id,
        data.name,
        data.totals,
        convert(data.passFail)
    );
}

std::vector<LTXC::Uxi::BinInfoPE> convert(std::vector<LTXC::Uii::BinInfo> const &data)
{
    std::vector<LTXC::Uxi::BinInfoPE> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

LTXC::Uxi::SiteSummaryPE convert(LTXC::Uii::SiteSummary const &data)
{
    return LTXC::Uxi::SiteSummaryPE(
        data.siteId,
        data.partCount,
        data.totalPass
    );
}

std::vector<LTXC::Uxi::SiteSummaryPE> convert(std::vector<LTXC::Uii::SiteSummary> const &data)
{
    std::vector<LTXC::Uxi::SiteSummaryPE> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

LTXC::Uxi::RunSummaryData convert(LTXC::Uii::RunSummaryData const &data)
{
    return LTXC::Uxi::RunSummaryData(
        convert(data.eventTime),
        convert(data.softBinInfo),
        convert(data.hardBinInfo),
        convert(data.siteSummary),
        data.totalPartsTested,
        data.totalPartsPassed,
        data.waferUserDesc,
        data.execDesc,
        data.isPartialRunSummary
    );
}
///////////////////////////////////////////////////////////////////////////////////////////////////

LTXC::Uxi::StartOfTestData convert(LTXC::Uii::StartOfTestData const &data)
{
    return LTXC::Uxi::StartOfTestData(
        convert(data.eventTime),
        data.unitIndexTime,
        data.isSiteLoaded,
        data.isSiteActive,
        data.isSiteSelected,
        data.retestCode,
        data.xCoords,
        data.yCoords
    );
}
///////////////////////////////////////////////////////////////////////////////////////////////////

LTXC::Uxi::SiteResultPE convert(LTXC::Uii::SiteResult const &data)
{
    return LTXC::Uxi::SiteResultPE(
        data.site,
        data.serial,
        data.softBin,
        data.hardBin,
        data.pass
    );
}

std::vector<LTXC::Uxi::SiteResultPE> convert(std::vector<LTXC::Uii::SiteResult> const &data)
{
    std::vector<LTXC::Uxi::SiteResultPE> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

LTXC::Uxi::EndOfTestData convert(LTXC::Uii::EndOfTestData const &data)
{
    return LTXC::Uxi::EndOfTestData(
        convert(data.eventTime),
        convert(data.siteResults),
        data.overallTestTime
    );
}
///////////////////////////////////////////////////////////////////////////////////////////////////

LTXC::Uxi::TestMethodResult convert(LTXC::Uii::TestMethodResult const &data)
{
    return static_cast<LTXC::Uxi::TestMethodResult>(data);
}

LTXC::Uxi::TestDataStructs::LimitType convert(LTXC::Uii::TestDataStructs::LimitType const &data)
{
    return LTXC::Uxi::TestDataStructs::LimitType(
        data.low,
        data.high
    );
}

LTXC::Uxi::TestDataStructs::ResultType convert(LTXC::Uii::TestDataStructs::ResultType const &data)
{
    return LTXC::Uxi::TestDataStructs::ResultType(
        data.value,
        convert(data.result),
        convert(data.limits)
    );
}

std::vector<LTXC::Uxi::TestDataStructs::ResultType> convert(std::vector<LTXC::Uii::TestDataStructs::ResultType> const &data)
{
    std::vector<LTXC::Uxi::TestDataStructs::ResultType> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

LTXC::Uxi::TestDataStructs::UnitsAndScale convert(LTXC::Uii::TestDataStructs::UnitsAndScale const &data)
{
    return LTXC::Uxi::TestDataStructs::UnitsAndScale(
        data.unitsWithPrefix,
        data.unitsWithoutPrefix,
        data.scale
    );
}

LTXC::Uxi::TestDataStructs::SiteData convert(LTXC::Uii::TestDataStructs::SiteData const &data)
{
    return LTXC::Uxi::TestDataStructs::SiteData(
        data.siteNum,
        convert(data.results),
        convert(data.unitsScale)
    );
}

std::vector<LTXC::Uxi::TestDataStructs::SiteData> convert(std::vector<LTXC::Uii::TestDataStructs::SiteData> const &data)
{
    std::vector<LTXC::Uxi::TestDataStructs::SiteData> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

LTXC::Uxi::TestDataStructs::TestType convert(LTXC::Uii::TestDataStructs::TestType const &data)
{
    return static_cast<LTXC::Uxi::TestDataStructs::TestType>(data);
}

LTXC::Uxi::TestDataData convert(LTXC::Uii::TestDataData const &data)
{
    return LTXC::Uxi::TestDataData(
        convert(data.eventTime),
        convert(data.testType),
        data.limitStructName,
        data.resultId,
        data.testGroupName,
        convert(data.scalarLimits),
        data.pinNames,
        data.resultCount,
        convert(data.siteArray)
    );
}
///////////////////////////////////////////////////////////////////////////////////////////////////


LTXC::Uxi::LoadEvent convert(LTXC::Uii::LoadEvent const &data)
{
    return static_cast<LTXC::Uxi::LoadEvent>(data);
}

LTXC::Uxi::LoadStatus convert(LTXC::Uii::LoadStatus const &data)
{
    return static_cast<LTXC::Uxi::LoadStatus>(data);
}

LTXC::Uxi::TestProgramLoadData convert(LTXC::Uii::TestProgramLoadData const &data)
{
    return LTXC::Uxi::TestProgramLoadData(
        convert(data.eventTime),
        data.softwareId,
        data.testProgramFile,
        convert(data.startEnd),
        convert(data.loadEvent),
        convert(data.loadStatus),
        data.jobName,
        data.jobVersion,
        data.testSpecificationName,
        data.testSpecificationVersion

    );
}
///////////////////////////////////////////////////////////////////////////////////////////////////

LTXC::Uxi::FileEvent convert(LTXC::Uii::FileEvent const &data)
{
    return static_cast<LTXC::Uxi::FileEvent>(data);
}

LTXC::Uxi::FileChangeData convert(LTXC::Uii::FileChangeData const &data)
{
    return LTXC::Uxi::FileChangeData(
            convert(data.eventTime),
            data.fileType,
            data.fileFormat,
            data.specVersion,
            convert(data.event),
            data.filepath,
            data.newFilepath
    );
}
///////////////////////////////////////////////////////////////////////////////////////////////////

LTXC::Uxi::HwResource convert(LTXC::Uii::HwResource const &data)
{
    return LTXC::Uxi::HwResource(
        data.resourceId,
        data.resourceType,
        data.partNumber,
        data.serialId,
        convert(data.calStatus),
        convert(data.calStatusTime),
        data.vendor
    );
}

LTXC::Uxi::Board convert(LTXC::Uii::Board const &data)
{
    return LTXC::Uxi::Board(
        data.boardId,
        data.boardType,
        data.partNumber,
        data.serialId,
        data.pcbRev,
        data.firmwareVersion,
        convert(data.calcStatus),
        convert(data.calStatusTime),
        data.assemblyRev,
        data.numPins,
        data.vendor
    );
}

LTXC::Uxi::HwModule convert(LTXC::Uii::HwModule const &data)
{
    return LTXC::Uxi::HwModule(
        data.moduleId,
        data.moduleType,
        data.partNumber,
        data.serialId,
        convert(data.calStatus),
        convert(data.calStatusTime),
        data.vendor
    );
}

LTXC::Uxi::Cable convert(LTXC::Uii::Cable const &data)
{
    return LTXC::Uxi::Cable(
        data.cableId,
        data.cableType
   );
}

LTXC::Uxi::ResourceConnection convert(LTXC::Uii::ResourceConnection const &data)
{
    return LTXC::Uxi::ResourceConnection(
        data.connectionId,
        data.resourceEid,
        data.slotUniqueId,
        data.slotNumber,
        data.boardEid,
        data.moduleEid,
        data.cableEid
    );
}

LTXC::Uxi::LicenseExpirationType convert(LTXC::Uii::LicenseExpirationType const &data)
{
    return static_cast<LTXC::Uxi::LicenseExpirationType>(data);
}

LTXC::Uxi::LicenseInfo convert(LTXC::Uii::LicenseInfo const &data)
{
    return LTXC::Uxi::LicenseInfo(
            data.licenseId,
            data.licenseName,
            data.licenseUsed,
            data.licenseAvailable,
            convert(data.licenseExpType),
            data.expirationDate
    );
}

LTXC::Uxi::SoftwareClass convert(LTXC::Uii::SoftwareClass const &data)
{
    return static_cast<LTXC::Uxi::SoftwareClass>(data);
}

LTXC::Uxi::Software convert(LTXC::Uii::Software const &data)
{
    return LTXC::Uxi::Software(
        data.softwareId,
        data.name,
        convert(data.swClass)
    );
}

std::vector<LTXC::Uxi::Software> convert(std::vector<LTXC::Uii::Software> const &data)
{
    std::vector<LTXC::Uxi::Software> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

LTXC::Uxi::SoftwareConfiguration convert(LTXC::Uii::SoftwareConfiguration const &data)
{
    return LTXC::Uxi::SoftwareConfiguration(
        convert(data.softwares)
    );
}

LTXC::Uxi::HwIdClass convert(LTXC::Uii::HwIdClass const &data)
{
    return static_cast<LTXC::Uxi::HwIdClass>(data);
}

LTXC::Uxi::CellConfiguration convert(LTXC::Uii::CellConfiguration const &data)
{
    return LTXC::Uxi::CellConfiguration(
        data.id,
        data.hostname,
        data.ipAddress,
        data.macAddress,
        convert(data.idClass),
        data.partNumber,
        data.invType,
        data.serialId
    );
}

std::vector<LTXC::Uxi::HwResource> convert(std::vector<LTXC::Uii::HwResource> const &data)
{
    std::vector<LTXC::Uxi::HwResource> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

std::vector<LTXC::Uxi::Board> convert(std::vector<LTXC::Uii::Board> const &data)
{
    std::vector<LTXC::Uxi::Board> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

std::vector<LTXC::Uxi::HwModule> convert(std::vector<LTXC::Uii::HwModule> const &data)
{
    std::vector<LTXC::Uxi::HwModule> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

std::vector<LTXC::Uxi::ResourceConnection> convert(std::vector<LTXC::Uii::ResourceConnection> const &data)
{
    std::vector<LTXC::Uxi::ResourceConnection> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

LTXC::Uxi::HardwareConfiguration convert(LTXC::Uii::HardwareConfiguration const &data)
{
    return LTXC::Uxi::HardwareConfiguration(
        convert(data.resources),
        convert(data.boards),
        convert(data.modules),
        convert(data.resourceConnections)
    );
}

std::vector<LTXC::Uxi::CellConfiguration> convert(std::vector<LTXC::Uii::CellConfiguration> const &data)
{
    std::vector<LTXC::Uxi::CellConfiguration> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

std::vector<LTXC::Uxi::SoftwareConfiguration> convert(std::vector<LTXC::Uii::SoftwareConfiguration> const &data)
{
    std::vector<LTXC::Uxi::SoftwareConfiguration> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

std::vector<LTXC::Uxi::HardwareConfiguration> convert(std::vector<LTXC::Uii::HardwareConfiguration> const &data)
{
    std::vector<LTXC::Uxi::HardwareConfiguration> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

std::vector<LTXC::Uxi::LicenseInfo> convert(std::vector<LTXC::Uii::LicenseInfo> const &data)
{
    std::vector<LTXC::Uxi::LicenseInfo> rval;
    for (auto element : data)
        rval.push_back(convert(element));
    return rval;
}

LTXC::Uxi::ConfigurationData convert(LTXC::Uii::ConfigurationData const &data)
{
    return LTXC::Uxi::ConfigurationData(
            convert(data.eventTime),
            data.cellId,
            data.cellName,
            data.cellType,
            convert(data.cellConfiguration),
            convert(data.softwareConfiguration),
            convert(data.hardwareConfiguration),
            convert(data.licenseInfo)
    );
}
///////////////////////////////////////////////////////////////////////////////////////////////////
ProgramEventsRemoteServerConnection::ProgramEventsRemoteServerConnection()
{
}

ProgramEventsRemoteServerConnection *ProgramEventsRemoteServerConnection::instance()
{
    static ProgramEventsRemoteServerConnection* _instance = new ProgramEventsRemoteServerConnection();
    return _instance;
}

void ProgramEventsRemoteServerConnection::connectToRemote(std::string const& testerName)
{
    try
    {
        remoteServer = std::make_shared<LTXC::Uipc::AutoRemoteServer>(testerName, "TcsProgramServer");
        // here we are using TcsProgramServer as a proxy for utlrt. If we get a notification that TcsProgramServer went away,
        // notify BridgeStateNotification so that it can unpublish the UxiProgramServer.
        remoteServer->subscribe(stateNotification, BridgeStateNotification::staticServerCallback);
        remotePublisher = std::make_shared<LTXC::Uipc::AutoObject<LTXC::Uii::ProgramEventsPublisher>>(*remoteServer, "Uii::ProgramEventsPublisher");
    }
    catch (std::exception&)
    {
    }
}

BridgeProgramEventsCallback& ProgramEventsRemoteServerConnection::getCallback()
{
    if (!bridgeProgramEventsCallback)
    {
        bridgeProgramEventsCallback = std::make_shared<BridgeProgramEventsCallback>();
        localServer = std::make_shared<LTXC::Uipc::LocalServer>();
        localServer->serve(bridgeProgramEventsCallback);
    }
    return *bridgeProgramEventsCallback;
}

void ProgramEventsRemoteServerConnection::subscribeToType(LTXC::Uxi::ProgramEventType type)
{
    // subscribe to this type on the remote server
    if (remotePublisher)
        remotePublisher->get().subscribe(convert(type), getCallback());
}

void ProgramEventsRemoteServerConnection::unsubscribeFromType(LTXC::Uxi::ProgramEventType type)
{
    // unsubscribe from this type on the remote server
    if (remotePublisher)
        remotePublisher->get().unsubscribe(convert(type), getCallback());
}

bool ProgramEventsRemoteServerConnection::haveConnection()
{
    return bool(remotePublisher && *remotePublisher);
}

///////////////////////////////////////////////////////////////////////////////////////////////////

ProgramEventsPublisherImpl::ProgramEventsPublisherImpl()
{
}


//-----------------------------------------------------------------------------
//
// Remember who has subscribed for each event type.
//
//-----------------------------------------------------------------------------

void ProgramEventsPublisherImpl::subscribe(Uxi::ProgramEventType type,
                                                const Uxi::ProgramEventsCallback &subscriber)
{
    lock_guard<mutex> lock(mtx);

    // subscribe to this type on the remote server
    ProgramEventsRemoteServerConnection::instance()->subscribeToType(type);
    callbacks_list_type &callbacks = subscribers[(int)type];
    callbacks.insert(subscriber);
}


//-----------------------------------------------------------------------------
//
// After this function, the subscriber will no longer get called back for
// the specified event.
//
//-----------------------------------------------------------------------------

void ProgramEventsPublisherImpl::unsubscribe(Uxi::ProgramEventType type,
                                                  const Uxi::ProgramEventsCallback &subscriber)
{
    lock_guard<mutex> lock(mtx);

    ProgramEventsRemoteServerConnection::instance()->unsubscribeFromType(type);
    callbacks_list_type &callbacks = subscribers[(int)type];
    callbacks.erase(subscriber);
}


//-----------------------------------------------------------------------------
//
// Do we have any subscribers for this event?
//
//-----------------------------------------------------------------------------

bool ProgramEventsPublisherImpl::isSubscribed(Uxi::ProgramEventType type)
{
    lock_guard<mutex> lock(mtx);

    return !subscribers[(int)type].empty();
}

BridgeProgramEventsCallback::BridgeProgramEventsCallback()
: remotePublisher(nullptr)
{
}

void BridgeProgramEventsCallback::setPublisher(ProgramEventsPublisherImpl* publisher)
{
    remotePublisher = publisher;
}

void BridgeProgramEventsCallback::testerOs(LTXC::Uii::TesterOsData &&data )
{
    remotePublisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::testerOs, LTXC::Uxi::ProgramEventType::TesterOs, convert(data));
}

void BridgeProgramEventsCallback::lotStart(LTXC::Uii::LotStartData &&data )
{
    remotePublisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::lotStart, LTXC::Uxi::ProgramEventType::LotStart, convert(data));
}

void BridgeProgramEventsCallback::runStart(LTXC::Uii::RunStartData &&data )
{
    remotePublisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::runStart, LTXC::Uxi::ProgramEventType::RunStart, convert(data));
}

void BridgeProgramEventsCallback::runSummary(LTXC::Uii::RunSummaryData &&data )
{
    remotePublisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::runSummary, LTXC::Uxi::ProgramEventType::RunSummary, convert(data));
}

void BridgeProgramEventsCallback::startOfTest(LTXC::Uii::StartOfTestData &&data )
{
    remotePublisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::startOfTest, LTXC::Uxi::ProgramEventType::StartOfTest, convert(data));
}

void BridgeProgramEventsCallback::endOfTest(LTXC::Uii::EndOfTestData &&data )
{
    remotePublisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::endOfTest, LTXC::Uxi::ProgramEventType::EndOfTest, convert(data));
}

void BridgeProgramEventsCallback::testData(LTXC::Uii::TestDataData &&data )
{
    remotePublisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::testData, LTXC::Uxi::ProgramEventType::TestData, convert(data));
}

void BridgeProgramEventsCallback::testProgramLoad(LTXC::Uii::TestProgramLoadData &&data )
{
    remotePublisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::testProgramLoad, LTXC::Uxi::ProgramEventType::TestProgramLoad, convert(data));
}

void BridgeProgramEventsCallback::fileChange(LTXC::Uii::FileChangeData &&data )
{
    remotePublisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::fileChange, LTXC::Uxi::ProgramEventType::FileChange, convert(data));
}

void BridgeProgramEventsCallback::configuration(LTXC::Uii::ConfigurationData &&data )
{
    remotePublisher->publishEvent(&LTXC::Uxi::ProgramEventsCallback::configuration, LTXC::Uxi::ProgramEventType::Configuration, convert(data));
}
