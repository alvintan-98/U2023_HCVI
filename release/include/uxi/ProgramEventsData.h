#include "uipc/UipcClient.h"
#include "uipc/UipcException.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcTraits.h"
#include <string>
#include <vector>

#pragma once

#ifndef SUPPORTS_OVERRIDE_AND_CONSTEXPR
#if __linux__ && !defined(__clang__)
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR ((__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__) > 40600)
#else
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR 1
#endif
#endif
#ifndef CLASS_MEMBER_OVERRIDE
#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
#define CLASS_MEMBER_OVERRIDE override
#else
#define CLASS_MEMBER_OVERRIDE
#endif
#endif

#include "UxiDefs.h"
namespace LTXC
{
    namespace Uxi
    {
        /**
        Necessary since we can't just reuse that enum
        */
        enum class TestMethodResult
        {
            Pass,
            Fail,
            NoTest,
            ParamFail,
            Repairable,
            Timeout
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(TestMethodResult lh,TestMethodResult rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class UserMode
        {
            Production,
            Engineering,
            Maintenance
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(UserMode lh,UserMode rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class LoadStatus
        {
            LoadSuccess,
            LoadError
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(LoadStatus lh,LoadStatus rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class OnlineMode
        {
            Online,
            Simulation
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(OnlineMode lh,OnlineMode rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class StartEnd
        {
            Start,
            End
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(StartEnd lh,StartEnd rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class TesterEventType
        {
            Initialization,
            Shutdown,
            ModeChange
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(TesterEventType lh,TesterEventType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class RunType
        {
            Wafer,
            Strip,
            WaferPcm,
            Unit
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(RunType lh,RunType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class MaintResultType
        {
            Pass,
            Fail,
            Error,
            Unknown
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(MaintResultType lh,MaintResultType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class LoadEvent
        {
            Load,
            Unload
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(LoadEvent lh,LoadEvent rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class HwIdClass
        {
            Tester,
            Handler,
            DIB,
            HIB,
            CIB
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(HwIdClass lh,HwIdClass rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class LicenseExpirationType
        {
            Perm,
            Term,
            Temp
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(LicenseExpirationType lh,LicenseExpirationType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class WaferDirection
        {
            NoDirection, ///< Undefined direction.
            Left, ///< Incrementing left.
            Right, ///< Incrementing right.
            Top, ///< Incrementing up.
            Bottom ///< Incrementing down.
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(WaferDirection lh,WaferDirection rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class BinPassFail
        {
            Pass,
            Fail
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(BinPassFail lh,BinPassFail rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class FileType
        {
            Datalog,
            Summary
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(FileType lh,FileType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class FileEvent
        {
            Opened,
            Modified,
            Closed,
            Renamed,
            ClosedAndRenamed,
            Unknown
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(FileEvent lh,FileEvent rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        /**
        This is the data structure for the site results.
        */
        struct SiteSummaryPE
        {
            int32_t siteId; ///< Unique site identifier
            int32_t partCount; ///< Total number of devices tested on the site
            int32_t totalPass; ///< Total number of devices assigned to PASS bins for the site

            SiteSummaryPE();
            SiteSummaryPE(const SiteSummaryPE&);
            SiteSummaryPE(int32_t siteId, int32_t partCount, int32_t totalPass);
            SiteSummaryPE& operator=(const SiteSummaryPE&);
        };

        enum class SoftwareClass
        {
            TESTER_EXEC,
            LIBRARY,
            OS,
            DRIVER
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(SoftwareClass lh,SoftwareClass rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct SiteResultPE
        {
            int32_t site;
            int32_t serial;
            int32_t softBin;
            int32_t hardBin;
            int32_t pass; ///< -1 for untested, 0 for fail, 1 for pass following Ghost.cxx

            SiteResultPE();
            SiteResultPE(const SiteResultPE&);
            SiteResultPE(int32_t site, int32_t serial, int32_t softBin, int32_t hardBin, int32_t pass);
            SiteResultPE& operator=(const SiteResultPE&);
        };

        enum class HaltType
        {
            Equipment,
            Tester,
            Das
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(HaltType lh,HaltType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class LogType
        {
            Info,
            Warn,
            Error,
            Unknown
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(LogType lh,LogType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct TimeVal
        {
            uint64_t seconds;
            uint32_t uSeconds;

            TimeVal();
            TimeVal(const TimeVal&);
            TimeVal(uint64_t seconds, uint32_t uSeconds);
            TimeVal& operator=(const TimeVal&);
        };

        struct UserModeChangeData
        {
            LTXC::Uxi::TimeVal eventTime; ///< timestamp
            LTXC::Uxi::UserMode newUserMode; ///< new user mode (Production, Engr, Maint)

            UserModeChangeData();
            UserModeChangeData(const UserModeChangeData&);
            UserModeChangeData(const LTXC::Uxi::TimeVal &eventTime, LTXC::Uxi::UserMode newUserMode);
            UserModeChangeData& operator=(const UserModeChangeData&);
        };

        struct BinInfoPE
        {
            int32_t id;
            std::string name;
            std::vector<int32_t> totals; ///< index 0 is all-sites total
            LTXC::Uxi::BinPassFail passFail;

            BinInfoPE();
            BinInfoPE(const BinInfoPE&);
            BinInfoPE(int32_t id, const std::string &name, const std::vector<int32_t> &totals, LTXC::Uxi::BinPassFail passFail);
            BinInfoPE& operator=(const BinInfoPE&);
        };

        struct LotInfoPE
        {
            std::string lotId;
            int8_t lotStatusTest; ///< Lot retest code.
            std::string testPassName; ///< Operational step name ("final test", "post burnin1", etc)
            std::string productId; ///< Product ID
            std::string operatorId; ///< Operator name
            std::string testFacilityId; ///< Facility ID
            std::string testFloorId; ///< Floor ID
            std::string operationFrequency; ///< Process step
            std::string engineeringLotId;
            std::string supervisorId;
            int8_t testModeCode; ///< Test mode code
            int32_t burninTime; ///< Burnin time in minutes
            std::string packageType;
            std::string commandModeCode;
            std::string testTemperature; ///< Test temperature WITH units (C, K, F)
            std::string userText; ///< Generic text
            std::string auxDataFile;
            std::string productFamilyId;
            std::string dateCode;
            std::string fabProcessId;
            std::string testSpecName;
            std::string testSpecVersion;
            std::string flowId;
            std::string designVersion; ///< Device design revision
            std::string romCode;

            LotInfoPE();
            LotInfoPE(const LotInfoPE&);
            LotInfoPE(const std::string &lotId, int8_t lotStatusTest, const std::string &testPassName, const std::string &productId, const std::string &operatorId, const std::string &testFacilityId, const std::string &testFloorId, const std::string &operationFrequency, const std::string &engineeringLotId, const std::string &supervisorId, int8_t testModeCode, int32_t burninTime, const std::string &packageType, const std::string &commandModeCode, const std::string &testTemperature, const std::string &userText, const std::string &auxDataFile, const std::string &productFamilyId, const std::string &dateCode, const std::string &fabProcessId, const std::string &testSpecName, const std::string &testSpecVersion, const std::string &flowId, const std::string &designVersion, const std::string &romCode);
            LotInfoPE& operator=(const LotInfoPE&);
        };

        struct LotStartData
        {
            LTXC::Uxi::TimeVal eventTime; ///< time stamp of event
            LTXC::Uxi::RunType runType;
            LTXC::Uxi::LotInfoPE lotInfo; ///< lot information

            LotStartData();
            LotStartData(const LotStartData&);
            LotStartData(const LTXC::Uxi::TimeVal &eventTime, LTXC::Uxi::RunType runType, const LTXC::Uxi::LotInfoPE &lotInfo);
            LotStartData& operator=(const LotStartData&);
        };

        struct RunStartData
        {
            LTXC::Uxi::RunType runType;
            LTXC::Uxi::TimeVal eventTime;
            double waferDiam;
            double dieSizeX;
            double dieSizeY;
            std::string substrateUnits;
            std::string originLocation;
            LTXC::Uxi::WaferDirection xAxisOrientation;
            LTXC::Uxi::WaferDirection yAxisOrientation;
            int32_t referenceDieX;
            int32_t referenceDieY;
            std::string substrateId;
            std::string substrateType;
            std::string frameId;
            std::string maskId;
            int32_t numXPoints;
            int32_t numYPoints;
            int32_t substrateOrientation;

            RunStartData();
            RunStartData(const RunStartData&);
            RunStartData(LTXC::Uxi::RunType runType, const LTXC::Uxi::TimeVal &eventTime, double waferDiam, double dieSizeX, double dieSizeY, const std::string &substrateUnits, const std::string &originLocation, LTXC::Uxi::WaferDirection xAxisOrientation, LTXC::Uxi::WaferDirection yAxisOrientation, int32_t referenceDieX, int32_t referenceDieY, const std::string &substrateId, const std::string &substrateType, const std::string &frameId, const std::string &maskId, int32_t numXPoints, int32_t numYPoints, int32_t substrateOrientation);
            RunStartData& operator=(const RunStartData&);
        };

        struct RunSummaryData
        {
            LTXC::Uxi::TimeVal eventTime;
            std::vector<LTXC::Uxi::BinInfoPE> softBinInfo;
            std::vector<LTXC::Uxi::BinInfoPE> hardBinInfo;
            std::vector<LTXC::Uxi::SiteSummaryPE> siteSummary;
            uint32_t totalPartsTested;
            uint32_t totalPartsPassed;
            std::string waferUserDesc;
            std::string execDesc;
            /**
            NOTE: isPartialRunSummary is partial RUN summary in this context, not a partial lot summary
            */
            bool isPartialRunSummary; ///< true = middle of run; false = end of run

            RunSummaryData();
            RunSummaryData(const RunSummaryData&);
            RunSummaryData(const LTXC::Uxi::TimeVal &eventTime, const std::vector<LTXC::Uxi::BinInfoPE> &softBinInfo, const std::vector<LTXC::Uxi::BinInfoPE> &hardBinInfo, const std::vector<LTXC::Uxi::SiteSummaryPE> &siteSummary, uint32_t totalPartsTested, uint32_t totalPartsPassed, const std::string &waferUserDesc, const std::string &execDesc, bool isPartialRunSummary);
            RunSummaryData& operator=(const RunSummaryData&);
        };

        struct StartOfTestData
        {
            LTXC::Uxi::TimeVal eventTime;
            double unitIndexTime; ///< Time between the last EndOfTest event and this event
            /**
            index [0] is skipped as site number will be index into array (and there is no site 0)
            */
            std::vector<bool> isSiteLoaded;
            std::vector<bool> isSiteActive;
            std::vector<bool> isSiteSelected;
            std::string retestCode;
            std::vector<int32_t> xCoords; ///< sized as above, only activeSites will have coords, and site is index into this array
            std::vector<int32_t> yCoords; ///< sized as above, only activeSites will have coords, and site is index into this array

            StartOfTestData();
            StartOfTestData(const StartOfTestData&);
            StartOfTestData(const LTXC::Uxi::TimeVal &eventTime, double unitIndexTime, const std::vector<bool> &isSiteLoaded, const std::vector<bool> &isSiteActive, const std::vector<bool> &isSiteSelected, const std::string &retestCode, const std::vector<int32_t> &xCoords, const std::vector<int32_t> &yCoords);
            StartOfTestData& operator=(const StartOfTestData&);
        };

        struct EndOfTestData
        {
            LTXC::Uxi::TimeVal eventTime;
            std::vector<LTXC::Uxi::SiteResultPE> siteResults; ///< following Ghost.cxx, SiteResult::pass is -1 for untested, 0 for fail, 1 for pass
            double overallTestTime;

            EndOfTestData();
            EndOfTestData(const EndOfTestData&);
            EndOfTestData(const LTXC::Uxi::TimeVal &eventTime, const std::vector<LTXC::Uxi::SiteResultPE> &siteResults, double overallTestTime);
            EndOfTestData& operator=(const EndOfTestData&);
        };

        struct TesterOsData
        {
            LTXC::Uxi::TimeVal eventTime;
            LTXC::Uxi::StartEnd startEnd;
            LTXC::Uxi::TesterEventType eventType;
            LTXC::Uxi::OnlineMode onlineMode;
            std::string softwareId;
            LTXC::Uxi::UserMode userMode;

            TesterOsData();
            TesterOsData(const TesterOsData&);
            TesterOsData(const LTXC::Uxi::TimeVal &eventTime, LTXC::Uxi::StartEnd startEnd, LTXC::Uxi::TesterEventType eventType, LTXC::Uxi::OnlineMode onlineMode, const std::string &softwareId, LTXC::Uxi::UserMode userMode);
            TesterOsData& operator=(const TesterOsData&);
        };

        struct TestProgramLoadData
        {
            LTXC::Uxi::TimeVal eventTime;
            std::string softwareId;
            std::string testProgramFile; ///< file and path
            LTXC::Uxi::StartEnd startEnd;
            LTXC::Uxi::LoadEvent loadEvent;
            LTXC::Uxi::LoadStatus loadStatus;
            std::string jobName;
            std::string jobVersion;
            std::string testSpecificationName;
            std::string testSpecificationVersion;

            TestProgramLoadData();
            TestProgramLoadData(const TestProgramLoadData&);
            TestProgramLoadData(const LTXC::Uxi::TimeVal &eventTime, const std::string &softwareId, const std::string &testProgramFile, LTXC::Uxi::StartEnd startEnd, LTXC::Uxi::LoadEvent loadEvent, LTXC::Uxi::LoadStatus loadStatus, const std::string &jobName, const std::string &jobVersion, const std::string &testSpecificationName, const std::string &testSpecificationVersion);
            TestProgramLoadData& operator=(const TestProgramLoadData&);
        };

        namespace TestDataStructs
        {
            struct LimitType
            {
                double low; ///< NaN if UTL_VOID/UTL_VOID_VALUE
                double high; ///< NaN if UTL_VOID/UTL_VOID_VALUE

                LimitType();
                LimitType(const LimitType&);
                LimitType(double low, double high);
                LimitType& operator=(const LimitType&);
            };

            struct UnitsAndScale
            {
                std::string unitsWithPrefix; ///< ex: uA
                std::string unitsWithoutPrefix; ///< ex: A
                double scale;

                UnitsAndScale();
                UnitsAndScale(const UnitsAndScale&);
                UnitsAndScale(const std::string &unitsWithPrefix, const std::string &unitsWithoutPrefix, double scale);
                UnitsAndScale& operator=(const UnitsAndScale&);
            };

            struct ResultType
            {
                double value; ///< NaN if UTL_VOID/UTL_VOID_VALUE
                LTXC::Uxi::TestMethodResult result;
                LTXC::Uxi::TestDataStructs::LimitType limits; ///< Will be NaN if there are scalar limits or no limits

                ResultType();
                ResultType(const ResultType&);
                ResultType(double value, LTXC::Uxi::TestMethodResult result, const LTXC::Uxi::TestDataStructs::LimitType &limits);
                ResultType& operator=(const ResultType&);
            };

            enum class TestType
            {
                Parametric,
                Functional
            };
            #if !defined(_MSC_VER) || _MSC_VER > 1900
            inline bool operator<(TestType lh,TestType rh)
            {
                return static_cast<size_t>(lh) < static_cast<size_t>(rh);
            }
            #endif

            struct SiteData
            {
                int32_t siteNum;
                /**
                For ParametricTest (IntM, UnsignedM, etc), array will only have 1 element
                */
                std::vector<LTXC::Uxi::TestDataStructs::ResultType> results;
                LTXC::Uxi::TestDataStructs::UnitsAndScale unitsScale;

                SiteData();
                SiteData(const SiteData&);
                SiteData(int32_t siteNum, const std::vector<LTXC::Uxi::TestDataStructs::ResultType> &results, const LTXC::Uxi::TestDataStructs::UnitsAndScale &unitsScale);
                SiteData& operator=(const SiteData&);
            };

        }

        /**
        to follow the naming standard of the other classes.
        */
        struct TestDataData
        {
            LTXC::Uxi::TimeVal eventTime;
            LTXC::Uxi::TestDataStructs::TestType testType;
            std::string limitStructName; ///< TEMS concept uses the limit struct name for 'TEST_NAME', empty if no limit struct
            uint32_t resultId;
            std::string testGroupName; ///< This will contain: SubFlowName.TestGroupName
            LTXC::Uxi::TestDataStructs::LimitType scalarLimits; ///< Will be NaN if not scalar valued or there are no limits
            std::vector<std::string> pinNames; ///< May be empty if no pins used
            uint32_t resultCount; ///< # of results in the per-site results arrays
            std::vector<LTXC::Uxi::TestDataStructs::SiteData> siteArray; ///< Array os results per site

            TestDataData();
            TestDataData(const TestDataData&);
            TestDataData(const LTXC::Uxi::TimeVal &eventTime, LTXC::Uxi::TestDataStructs::TestType testType, const std::string &limitStructName, uint32_t resultId, const std::string &testGroupName, const LTXC::Uxi::TestDataStructs::LimitType &scalarLimits, const std::vector<std::string> &pinNames, uint32_t resultCount, const std::vector<LTXC::Uxi::TestDataStructs::SiteData> &siteArray);
            TestDataData& operator=(const TestDataData&);
        };

        struct HaltData
        {
            LTXC::Uxi::TimeVal eventTime;
            LTXC::Uxi::HaltType haltType;

            HaltData();
            HaltData(const HaltData&);
            HaltData(const LTXC::Uxi::TimeVal &eventTime, LTXC::Uxi::HaltType haltType);
            HaltData& operator=(const HaltData&);
        };

        struct LogObject
        {
            std::string text;
            int32_t module;

            LogObject();
            LogObject(const LogObject&);
            LogObject(const std::string &text, int32_t module);
            LogObject& operator=(const LogObject&);
        };

        struct LogData
        {
            LTXC::Uxi::TimeVal eventTime;
            LTXC::Uxi::LogType logType;
            LTXC::Uxi::LogObject message;

            LogData();
            LogData(const LogData&);
            LogData(const LTXC::Uxi::TimeVal &eventTime, LTXC::Uxi::LogType logType, const LTXC::Uxi::LogObject &message);
            LogData& operator=(const LogData&);
        };

        struct FileChangeData
        {
            LTXC::Uxi::TimeVal eventTime;
            std::string fileType; ///< string to allow user-developed dlog types in future, will require future support in Datalogger
            /**
            be 'STDFV4'. This allows for customer specific formats without updating internal enum.
            */
            std::string fileFormat; ///< string to allow user-developed dlog types
            std::string specVersion;
            LTXC::Uxi::FileEvent event;
            std::string filepath;
            std::string newFilepath; ///< for renamed files

            FileChangeData();
            FileChangeData(const FileChangeData&);
            FileChangeData(const LTXC::Uxi::TimeVal &eventTime, const std::string &fileType, const std::string &fileFormat, const std::string &specVersion, LTXC::Uxi::FileEvent event, const std::string &filepath, const std::string &newFilepath);
            FileChangeData& operator=(const FileChangeData&);
        };

        struct HwResource
        {
            std::string resourceId;
            std::string resourceType;
            std::string partNumber;
            std::string serialId;
            LTXC::Uxi::BinPassFail calStatus;
            LTXC::Uxi::TimeVal calStatusTime;
            std::string vendor;

            HwResource();
            HwResource(const HwResource&);
            HwResource(const std::string &resourceId, const std::string &resourceType, const std::string &partNumber, const std::string &serialId, LTXC::Uxi::BinPassFail calStatus, const LTXC::Uxi::TimeVal &calStatusTime, const std::string &vendor);
            HwResource& operator=(const HwResource&);
        };

        struct Board
        {
            std::string boardId;
            std::string boardType;
            std::string partNumber;
            std::string serialId;
            std::string pcbRev;
            std::string firmwareVersion;
            LTXC::Uxi::BinPassFail calcStatus;
            LTXC::Uxi::TimeVal calStatusTime;
            std::string assemblyRev;
            int32_t numPins;
            std::string vendor;

            Board();
            Board(const Board&);
            Board(const std::string &boardId, const std::string &boardType, const std::string &partNumber, const std::string &serialId, const std::string &pcbRev, const std::string &firmwareVersion, LTXC::Uxi::BinPassFail calcStatus, const LTXC::Uxi::TimeVal &calStatusTime, const std::string &assemblyRev, int32_t numPins, const std::string &vendor);
            Board& operator=(const Board&);
        };

        struct HwModule
        {
            std::string moduleId;
            std::string moduleType;
            std::string partNumber;
            std::string serialId;
            LTXC::Uxi::BinPassFail calStatus;
            LTXC::Uxi::TimeVal calStatusTime;
            std::string vendor;

            HwModule();
            HwModule(const HwModule&);
            HwModule(const std::string &moduleId, const std::string &moduleType, const std::string &partNumber, const std::string &serialId, LTXC::Uxi::BinPassFail calStatus, const LTXC::Uxi::TimeVal &calStatusTime, const std::string &vendor);
            HwModule& operator=(const HwModule&);
        };

        struct Cable
        {
            std::string cableId;
            std::string cableType;

            Cable();
            Cable(const Cable&);
            Cable(const std::string &cableId, const std::string &cableType);
            Cable& operator=(const Cable&);
        };

        struct ResourceConnection
        {
            std::string connectionId;
            std::string resourceEid;
            std::string slotUniqueId;
            int32_t slotNumber;
            std::string boardEid;
            std::string moduleEid;
            std::string cableEid;

            ResourceConnection();
            ResourceConnection(const ResourceConnection&);
            ResourceConnection(const std::string &connectionId, const std::string &resourceEid, const std::string &slotUniqueId, int32_t slotNumber, const std::string &boardEid, const std::string &moduleEid, const std::string &cableEid);
            ResourceConnection& operator=(const ResourceConnection&);
        };

        struct LicenseInfo
        {
            std::string licenseId;
            std::string licenseName;
            int32_t licenseUsed;
            int32_t licenseAvailable;
            LTXC::Uxi::LicenseExpirationType licenseExpType;
            std::string expirationDate;

            LicenseInfo();
            LicenseInfo(const LicenseInfo&);
            LicenseInfo(const std::string &licenseId, const std::string &licenseName, int32_t licenseUsed, int32_t licenseAvailable, LTXC::Uxi::LicenseExpirationType licenseExpType, const std::string &expirationDate);
            LicenseInfo& operator=(const LicenseInfo&);
        };

        struct Software
        {
            std::string softwareId;
            std::string name;
            LTXC::Uxi::SoftwareClass swClass;

            Software();
            Software(const Software&);
            Software(const std::string &softwareId, const std::string &name, LTXC::Uxi::SoftwareClass swClass);
            Software& operator=(const Software&);
        };

        struct SoftwareConfiguration
        {
            std::vector<LTXC::Uxi::Software> softwares;

            SoftwareConfiguration();
            SoftwareConfiguration(const SoftwareConfiguration&);
            SoftwareConfiguration(const std::vector<LTXC::Uxi::Software> &softwares);
            SoftwareConfiguration& operator=(const SoftwareConfiguration&);
        };

        struct CellConfiguration
        {
            std::string id;
            std::string hostname;
            std::string ipAddress;
            std::vector<std::string> macAddress;
            LTXC::Uxi::HwIdClass idClass;
            std::string partNumber;
            std::string invType;
            std::string serialId;

            CellConfiguration();
            CellConfiguration(const CellConfiguration&);
            CellConfiguration(const std::string &id, const std::string &hostname, const std::string &ipAddress, const std::vector<std::string> &macAddress, LTXC::Uxi::HwIdClass idClass, const std::string &partNumber, const std::string &invType, const std::string &serialId);
            CellConfiguration& operator=(const CellConfiguration&);
        };

        struct HardwareConfiguration
        {
            std::vector<LTXC::Uxi::HwResource> resources;
            std::vector<LTXC::Uxi::Board> boards;
            std::vector<LTXC::Uxi::HwModule> modules;
            std::vector<LTXC::Uxi::ResourceConnection> resourceConnections;

            HardwareConfiguration();
            HardwareConfiguration(const HardwareConfiguration&);
            HardwareConfiguration(const std::vector<LTXC::Uxi::HwResource> &resources, const std::vector<LTXC::Uxi::Board> &boards, const std::vector<LTXC::Uxi::HwModule> &modules, const std::vector<LTXC::Uxi::ResourceConnection> &resourceConnections);
            HardwareConfiguration& operator=(const HardwareConfiguration&);
        };

        struct ConfigurationData
        {
            LTXC::Uxi::TimeVal eventTime;
            std::string cellId;
            std::string cellName;
            std::string cellType;
            std::vector<LTXC::Uxi::CellConfiguration> cellConfiguration;
            std::vector<LTXC::Uxi::SoftwareConfiguration> softwareConfiguration;
            std::vector<LTXC::Uxi::HardwareConfiguration> hardwareConfiguration;
            std::vector<LTXC::Uxi::LicenseInfo> licenseInfo;

            ConfigurationData();
            ConfigurationData(const ConfigurationData&);
            ConfigurationData(const LTXC::Uxi::TimeVal &eventTime, const std::string &cellId, const std::string &cellName, const std::string &cellType, const std::vector<LTXC::Uxi::CellConfiguration> &cellConfiguration, const std::vector<LTXC::Uxi::SoftwareConfiguration> &softwareConfiguration, const std::vector<LTXC::Uxi::HardwareConfiguration> &hardwareConfiguration, const std::vector<LTXC::Uxi::LicenseInfo> &licenseInfo);
            ConfigurationData& operator=(const ConfigurationData&);
        };

        struct MaintStartData
        {
            LTXC::Uxi::TimeVal eventTime;

            MaintStartData();
            MaintStartData(const MaintStartData&);
            MaintStartData(const LTXC::Uxi::TimeVal &eventTime);
            MaintStartData& operator=(const MaintStartData&);
        };

        struct MaintEndData
        {
            LTXC::Uxi::TimeVal eventTime;
            LTXC::Uxi::MaintResultType maintResult;

            MaintEndData();
            MaintEndData(const MaintEndData&);
            MaintEndData(const LTXC::Uxi::TimeVal &eventTime, LTXC::Uxi::MaintResultType maintResult);
            MaintEndData& operator=(const MaintEndData&);
        };

    }

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestMethodResult arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestMethodResult &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TestMethodResult> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TestMethodResult";
            static const size_t numElements = 6;
            static constexpr const char * names[6] = { "Pass", "Fail", "NoTest", "ParamFail", "Repairable", "Timeout", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::UserMode arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::UserMode &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::UserMode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::UserMode";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "Production", "Engineering", "Maintenance", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LoadStatus arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LoadStatus &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LoadStatus> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LoadStatus";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "LoadSuccess", "LoadError", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::OnlineMode arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::OnlineMode &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::OnlineMode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::OnlineMode";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Online", "Simulation", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::StartEnd arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::StartEnd &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::StartEnd> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::StartEnd";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Start", "End", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::TesterEventType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::TesterEventType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TesterEventType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TesterEventType";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "Initialization", "Shutdown", "ModeChange", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::RunType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::RunType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::RunType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::RunType";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "Wafer", "Strip", "WaferPcm", "Unit", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::MaintResultType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::MaintResultType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::MaintResultType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::MaintResultType";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "Pass", "Fail", "Error", "Unknown", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LoadEvent arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LoadEvent &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LoadEvent> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LoadEvent";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Load", "Unload", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::HwIdClass arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::HwIdClass &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::HwIdClass> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::HwIdClass";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "Tester", "Handler", "DIB", "HIB", "CIB", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LicenseExpirationType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LicenseExpirationType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LicenseExpirationType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LicenseExpirationType";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "Perm", "Term", "Temp", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::WaferDirection arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::WaferDirection &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::WaferDirection> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::WaferDirection";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "NoDirection", "Left", "Right", "Top", "Bottom", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::BinPassFail arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::BinPassFail &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::BinPassFail> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::BinPassFail";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Pass", "Fail", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::FileType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::FileType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::FileType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::FileType";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Datalog", "Summary", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::FileEvent arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::FileEvent &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::FileEvent> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::FileEvent";
            static const size_t numElements = 6;
            static constexpr const char * names[6] = { "Opened", "Modified", "Closed", "Renamed", "ClosedAndRenamed", "Unknown", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SiteSummaryPE &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SiteSummaryPE &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SiteSummaryPE> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SiteSummaryPE";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SiteSummaryPE & obj, Func && func)
            {
                func("siteId", obj.siteId);
                func("partCount", obj.partCount);
                func("totalPass", obj.totalPass);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SoftwareClass arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SoftwareClass &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SoftwareClass> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SoftwareClass";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "TESTER_EXEC", "LIBRARY", "OS", "DRIVER", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SiteResultPE &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SiteResultPE &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SiteResultPE> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SiteResultPE";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SiteResultPE & obj, Func && func)
            {
                func("site", obj.site);
                func("serial", obj.serial);
                func("softBin", obj.softBin);
                func("hardBin", obj.hardBin);
                func("pass", obj.pass);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::HaltType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::HaltType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::HaltType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::HaltType";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "Equipment", "Tester", "Das", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LogType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LogType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LogType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LogType";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "Info", "Warn", "Error", "Unknown", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TimeVal &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TimeVal &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TimeVal> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TimeVal";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TimeVal & obj, Func && func)
            {
                func("seconds", obj.seconds);
                func("uSeconds", obj.uSeconds);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::UserModeChangeData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::UserModeChangeData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::UserModeChangeData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::UserModeChangeData";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::UserModeChangeData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("newUserMode", obj.newUserMode);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::BinInfoPE &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::BinInfoPE &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::BinInfoPE> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::BinInfoPE";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::BinInfoPE & obj, Func && func)
            {
                func("id", obj.id);
                func("name", obj.name);
                func("totals", obj.totals);
                func("passFail", obj.passFail);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::LotInfoPE &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::LotInfoPE &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LotInfoPE> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LotInfoPE";
            static const size_t numElements = 25;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::LotInfoPE & obj, Func && func)
            {
                func("lotId", obj.lotId);
                func("lotStatusTest", obj.lotStatusTest);
                func("testPassName", obj.testPassName);
                func("productId", obj.productId);
                func("operatorId", obj.operatorId);
                func("testFacilityId", obj.testFacilityId);
                func("testFloorId", obj.testFloorId);
                func("operationFrequency", obj.operationFrequency);
                func("engineeringLotId", obj.engineeringLotId);
                func("supervisorId", obj.supervisorId);
                func("testModeCode", obj.testModeCode);
                func("burninTime", obj.burninTime);
                func("packageType", obj.packageType);
                func("commandModeCode", obj.commandModeCode);
                func("testTemperature", obj.testTemperature);
                func("userText", obj.userText);
                func("auxDataFile", obj.auxDataFile);
                func("productFamilyId", obj.productFamilyId);
                func("dateCode", obj.dateCode);
                func("fabProcessId", obj.fabProcessId);
                func("testSpecName", obj.testSpecName);
                func("testSpecVersion", obj.testSpecVersion);
                func("flowId", obj.flowId);
                func("designVersion", obj.designVersion);
                func("romCode", obj.romCode);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::LotStartData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::LotStartData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LotStartData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LotStartData";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::LotStartData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("runType", obj.runType);
                func("lotInfo", obj.lotInfo);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::RunStartData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::RunStartData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::RunStartData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::RunStartData";
            static const size_t numElements = 18;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::RunStartData & obj, Func && func)
            {
                func("runType", obj.runType);
                func("eventTime", obj.eventTime);
                func("waferDiam", obj.waferDiam);
                func("dieSizeX", obj.dieSizeX);
                func("dieSizeY", obj.dieSizeY);
                func("substrateUnits", obj.substrateUnits);
                func("originLocation", obj.originLocation);
                func("xAxisOrientation", obj.xAxisOrientation);
                func("yAxisOrientation", obj.yAxisOrientation);
                func("referenceDieX", obj.referenceDieX);
                func("referenceDieY", obj.referenceDieY);
                func("substrateId", obj.substrateId);
                func("substrateType", obj.substrateType);
                func("frameId", obj.frameId);
                func("maskId", obj.maskId);
                func("numXPoints", obj.numXPoints);
                func("numYPoints", obj.numYPoints);
                func("substrateOrientation", obj.substrateOrientation);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::RunSummaryData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::RunSummaryData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::RunSummaryData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::RunSummaryData";
            static const size_t numElements = 9;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::RunSummaryData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("softBinInfo", obj.softBinInfo);
                func("hardBinInfo", obj.hardBinInfo);
                func("siteSummary", obj.siteSummary);
                func("totalPartsTested", obj.totalPartsTested);
                func("totalPartsPassed", obj.totalPartsPassed);
                func("waferUserDesc", obj.waferUserDesc);
                func("execDesc", obj.execDesc);
                func("isPartialRunSummary", obj.isPartialRunSummary);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::StartOfTestData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::StartOfTestData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::StartOfTestData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::StartOfTestData";
            static const size_t numElements = 8;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::StartOfTestData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("unitIndexTime", obj.unitIndexTime);
                func("isSiteLoaded", obj.isSiteLoaded);
                func("isSiteActive", obj.isSiteActive);
                func("isSiteSelected", obj.isSiteSelected);
                func("retestCode", obj.retestCode);
                func("xCoords", obj.xCoords);
                func("yCoords", obj.yCoords);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::EndOfTestData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::EndOfTestData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::EndOfTestData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::EndOfTestData";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::EndOfTestData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("siteResults", obj.siteResults);
                func("overallTestTime", obj.overallTestTime);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TesterOsData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TesterOsData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TesterOsData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TesterOsData";
            static const size_t numElements = 6;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TesterOsData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("startEnd", obj.startEnd);
                func("eventType", obj.eventType);
                func("onlineMode", obj.onlineMode);
                func("softwareId", obj.softwareId);
                func("userMode", obj.userMode);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TestProgramLoadData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestProgramLoadData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TestProgramLoadData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TestProgramLoadData";
            static const size_t numElements = 10;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TestProgramLoadData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("softwareId", obj.softwareId);
                func("testProgramFile", obj.testProgramFile);
                func("startEnd", obj.startEnd);
                func("loadEvent", obj.loadEvent);
                func("loadStatus", obj.loadStatus);
                func("jobName", obj.jobName);
                func("jobVersion", obj.jobVersion);
                func("testSpecificationName", obj.testSpecificationName);
                func("testSpecificationVersion", obj.testSpecificationVersion);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TestDataStructs::LimitType &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestDataStructs::LimitType &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TestDataStructs::LimitType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TestDataStructs::LimitType";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TestDataStructs::LimitType & obj, Func && func)
            {
                func("low", obj.low);
                func("high", obj.high);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TestDataStructs::UnitsAndScale &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestDataStructs::UnitsAndScale &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TestDataStructs::UnitsAndScale> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TestDataStructs::UnitsAndScale";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TestDataStructs::UnitsAndScale & obj, Func && func)
            {
                func("unitsWithPrefix", obj.unitsWithPrefix);
                func("unitsWithoutPrefix", obj.unitsWithoutPrefix);
                func("scale", obj.scale);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TestDataStructs::ResultType &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestDataStructs::ResultType &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TestDataStructs::ResultType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TestDataStructs::ResultType";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TestDataStructs::ResultType & obj, Func && func)
            {
                func("value", obj.value);
                func("result", obj.result);
                func("limits", obj.limits);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestDataStructs::TestType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestDataStructs::TestType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TestDataStructs::TestType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TestDataStructs::TestType";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Parametric", "Functional", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TestDataStructs::SiteData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestDataStructs::SiteData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TestDataStructs::SiteData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TestDataStructs::SiteData";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TestDataStructs::SiteData & obj, Func && func)
            {
                func("siteNum", obj.siteNum);
                func("results", obj.results);
                func("unitsScale", obj.unitsScale);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TestDataData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestDataData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TestDataData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TestDataData";
            static const size_t numElements = 9;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TestDataData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("testType", obj.testType);
                func("limitStructName", obj.limitStructName);
                func("resultId", obj.resultId);
                func("testGroupName", obj.testGroupName);
                func("scalarLimits", obj.scalarLimits);
                func("pinNames", obj.pinNames);
                func("resultCount", obj.resultCount);
                func("siteArray", obj.siteArray);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::HaltData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::HaltData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::HaltData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::HaltData";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::HaltData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("haltType", obj.haltType);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::LogObject &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::LogObject &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LogObject> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LogObject";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::LogObject & obj, Func && func)
            {
                func("text", obj.text);
                func("module", obj.module);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::LogData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::LogData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LogData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LogData";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::LogData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("logType", obj.logType);
                func("message", obj.message);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::FileChangeData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::FileChangeData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::FileChangeData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::FileChangeData";
            static const size_t numElements = 7;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::FileChangeData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("fileType", obj.fileType);
                func("fileFormat", obj.fileFormat);
                func("specVersion", obj.specVersion);
                func("event", obj.event);
                func("filepath", obj.filepath);
                func("newFilepath", obj.newFilepath);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::HwResource &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::HwResource &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::HwResource> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::HwResource";
            static const size_t numElements = 7;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::HwResource & obj, Func && func)
            {
                func("resourceId", obj.resourceId);
                func("resourceType", obj.resourceType);
                func("partNumber", obj.partNumber);
                func("serialId", obj.serialId);
                func("calStatus", obj.calStatus);
                func("calStatusTime", obj.calStatusTime);
                func("vendor", obj.vendor);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::Board &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::Board &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::Board> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::Board";
            static const size_t numElements = 11;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::Board & obj, Func && func)
            {
                func("boardId", obj.boardId);
                func("boardType", obj.boardType);
                func("partNumber", obj.partNumber);
                func("serialId", obj.serialId);
                func("pcbRev", obj.pcbRev);
                func("firmwareVersion", obj.firmwareVersion);
                func("calcStatus", obj.calcStatus);
                func("calStatusTime", obj.calStatusTime);
                func("assemblyRev", obj.assemblyRev);
                func("numPins", obj.numPins);
                func("vendor", obj.vendor);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::HwModule &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::HwModule &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::HwModule> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::HwModule";
            static const size_t numElements = 7;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::HwModule & obj, Func && func)
            {
                func("moduleId", obj.moduleId);
                func("moduleType", obj.moduleType);
                func("partNumber", obj.partNumber);
                func("serialId", obj.serialId);
                func("calStatus", obj.calStatus);
                func("calStatusTime", obj.calStatusTime);
                func("vendor", obj.vendor);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::Cable &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::Cable &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::Cable> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::Cable";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::Cable & obj, Func && func)
            {
                func("cableId", obj.cableId);
                func("cableType", obj.cableType);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::ResourceConnection &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::ResourceConnection &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ResourceConnection> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ResourceConnection";
            static const size_t numElements = 7;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::ResourceConnection & obj, Func && func)
            {
                func("connectionId", obj.connectionId);
                func("resourceEid", obj.resourceEid);
                func("slotUniqueId", obj.slotUniqueId);
                func("slotNumber", obj.slotNumber);
                func("boardEid", obj.boardEid);
                func("moduleEid", obj.moduleEid);
                func("cableEid", obj.cableEid);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::LicenseInfo &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::LicenseInfo &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LicenseInfo> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LicenseInfo";
            static const size_t numElements = 6;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::LicenseInfo & obj, Func && func)
            {
                func("licenseId", obj.licenseId);
                func("licenseName", obj.licenseName);
                func("licenseUsed", obj.licenseUsed);
                func("licenseAvailable", obj.licenseAvailable);
                func("licenseExpType", obj.licenseExpType);
                func("expirationDate", obj.expirationDate);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::Software &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::Software &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::Software> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::Software";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::Software & obj, Func && func)
            {
                func("softwareId", obj.softwareId);
                func("name", obj.name);
                func("swClass", obj.swClass);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SoftwareConfiguration &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SoftwareConfiguration &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SoftwareConfiguration> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SoftwareConfiguration";
            static const size_t numElements = 1;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SoftwareConfiguration & obj, Func && func)
            {
                func("softwares", obj.softwares);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::CellConfiguration &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::CellConfiguration &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::CellConfiguration> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::CellConfiguration";
            static const size_t numElements = 8;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::CellConfiguration & obj, Func && func)
            {
                func("id", obj.id);
                func("hostname", obj.hostname);
                func("ipAddress", obj.ipAddress);
                func("macAddress", obj.macAddress);
                func("idClass", obj.idClass);
                func("partNumber", obj.partNumber);
                func("invType", obj.invType);
                func("serialId", obj.serialId);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::HardwareConfiguration &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::HardwareConfiguration &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::HardwareConfiguration> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::HardwareConfiguration";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::HardwareConfiguration & obj, Func && func)
            {
                func("resources", obj.resources);
                func("boards", obj.boards);
                func("modules", obj.modules);
                func("resourceConnections", obj.resourceConnections);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::ConfigurationData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::ConfigurationData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ConfigurationData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ConfigurationData";
            static const size_t numElements = 8;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::ConfigurationData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("cellId", obj.cellId);
                func("cellName", obj.cellName);
                func("cellType", obj.cellType);
                func("cellConfiguration", obj.cellConfiguration);
                func("softwareConfiguration", obj.softwareConfiguration);
                func("hardwareConfiguration", obj.hardwareConfiguration);
                func("licenseInfo", obj.licenseInfo);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::MaintStartData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::MaintStartData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::MaintStartData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::MaintStartData";
            static const size_t numElements = 1;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::MaintStartData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::MaintEndData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::MaintEndData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::MaintEndData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::MaintEndData";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::MaintEndData & obj, Func && func)
            {
                func("eventTime", obj.eventTime);
                func("maintResult", obj.maintResult);
            }
        };
    }
}
#endif

