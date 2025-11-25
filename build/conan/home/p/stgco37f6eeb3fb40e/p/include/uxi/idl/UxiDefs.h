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

namespace LTXC
{
    namespace Uxi
    {
        enum class TesterState
        {
            Paused,
            Resumed,
            PollingStarted,
            PollingStopped,
            RobotChangeDone
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(TesterState lh,TesterState rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class GemLinkState
        {
            LinkDisabled,
            NotCommunicating,
            Communicating,
            LinkNoConnect
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(GemLinkState lh,GemLinkState rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class GemControlState
        {
            ControlDisabled,
            EquipmentOffline,
            AttemptOnline,
            HostOffLine,
            OnlineLocal,
            OnlineRemote,
            ControlNoConnect
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(GemControlState lh,GemControlState rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class GemSpoolState
        {
            Disabled,
            Inactive,
            Active,
            NoConnect
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(GemSpoolState lh,GemSpoolState rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class RecipeParseStatus
        {
            Begin,
            Complete,
            Fail,
            Abort
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(RecipeParseStatus lh,RecipeParseStatus rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class DatalogChange
        {
            CadenceDlogOff,
            CadenceDlogOn,
            CadenceDlogFilterChange,
            CadenceDlistOff,
            CadenceDlistOn,
            CadenceDlistPrinterOn,
            CadenceDlistPrinterOff,
            CadenceDlistFilterChange,
            DlogOff,
            DlogOn,
            DlogFilterChange,
            DlistOff,
            DlistOn
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(DatalogChange lh,DatalogChange rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class StateNotification
        {
            NoFlag,
            ProgramLoading,
            ProgramLoaded,
            ProgramLoadAborted,
            ProgramUnloaded,
            ProgramSaving,
            ProgramSaved,
            ProgramUnloading,
            ProgramLoadFailed,
            ProgramStarting,
            ProgramResetting,
            ProgramResetDone,
            FocusCalibrating,
            PatternLoading,
            ResolvingTiming,
            DatalogFileClosed,
            DatalogFileOpened,
            ExpressionChanged,
            ObjectChanged,
            DatalogFilterChanged,
            DatalogFailOverrideFilterChanged,
            BreakpointChanged,
            FocusCalibrationDone,
            TransferProfile,
            ProgramReady,
            ProgramRunning,
            ProgramLoadContinuing,
            ProgramLoadProgress,
            ProgramValidating,
            PatternLoadingOnDemand,
            PatternLoadContinuing,
            ProgramSaveContinuing,
            ProgramOverlayContinuing,
            AtBreakpoint,
            SummaryCompleted,
            OperatorChanged,
            LotIdChanged,
            SublotIdChanged,
            WaitData,
            FocusCalibrationBeginning,
            PowerFault,
            LibraryCompiling,
            LibraryCompiled,
            RobotChanged,
            PatternCompiling,
            PatternCompiled,
            OpVarSet,
            ProgramRunDone,
            TesterRestarted,
            StreamChanged,
            TesterReady,
            AlarmCleared,
            AlarmSet,
            TesterStateChanged,
            WaferStart,
            WaferEnd,
            LotStart,
            LotEnd,
            SelectedSitesChanged,
            LoadedSitesChanged,
            TesterRestarting
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(StateNotification lh,StateNotification rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct TimestampData
        {
            int64_t seconds;
            int64_t nanoseconds;

            TimestampData();
            TimestampData(const TimestampData&);
            TimestampData(int64_t seconds, int64_t nanoseconds);
            TimestampData& operator=(const TimestampData&);
        };

        struct BinInfo
        {
            std::string name;
            int32_t count;
            int32_t hardBin;
            int32_t softBin;
            std::string type; ///< deprecated: remove when isPass is implemented
            bool isPass;
            int32_t color; ///< This is an index into the unison bin color array

            BinInfo();
            BinInfo(const BinInfo&);
            BinInfo(const std::string &name, int32_t count, int32_t hardBin, int32_t softBin, const std::string &type, bool isPass, int32_t color);
            BinInfo& operator=(const BinInfo&);
        };

        enum class LotInfoType
        {
            Device,
            NextSerial,
            LotId,
            SublotId,
            LotState,
            LotStatus,
            LotDescription,
            ProductId,
            FabricationId,
            WaferId,
            ProberHandlerId,
            User,
            StartTime,
            Operator,
            Shift,
            Head,
            TestMode,
            ProtectionCode,
            CommandMode,
            TcName,
            TesterType,
            Filename,
            FilenameRev,
            SystemName,
            TargetName,
            TestPhase,
            TestTemp,
            UserText,
            AuxDataFile,
            Package,
            DateCode,
            TestFacility,
            TestFloor,
            OperFreq,
            TestSpecName,
            TestSpecRev,
            ActiveFlowName,
            TestSetup,
            DesignRev,
            EngrLotId,
            RomCode,
            TesterSerialNum,
            Supervisor,
            DispCode,
            ExecDesc,
            HandlerType,
            CardType,
            CardId,
            LoadboardType,
            LoadboardId,
            DibType,
            ActiveLoadboardName,
            IfCableType,
            IfCableId,
            ContactorType,
            ContactorId,
            LaserType,
            LaserId,
            ExtEquipmentType,
            ExtEquipmentId,
            FabWaferId,
            FabWaferFrame,
            WaferMask,
            WaferUserDesc,
            ActiveWafermapName
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(LotInfoType lh,LotInfoType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class LotSummaryType
        {
            SublotSummary,
            LotSummary
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(LotSummaryType lh,LotSummaryType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class SummaryType
        {
            UpdateFinal,
            UpdateBreakout,
            ClearPartial,
            ClearFinal
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(SummaryType lh,SummaryType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class ExpressionDisplayMode
        {
            Expression,
            Value,
            MultiValue,
            MultiRange
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(ExpressionDisplayMode lh,ExpressionDisplayMode rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class DatalogDisplayMode
        {
            Expression,
            Value
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(DatalogDisplayMode lh,DatalogDisplayMode rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class OpVarMode
        {
            Production,
            Engineering
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(OpVarMode lh,OpVarMode rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class OpVarDirection
        {
            Input,
            Output
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(OpVarDirection lh,OpVarDirection rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct OpVarStruct
        {
            std::string name; ///< name of opvar
            std::string valueExpression; ///< expression string
            std::string valueValue; ///< resolved value
            std::string valueMultivalue; ///< expression multivalue
            std::string valueMultirange; ///< expression multirange
            std::string comment; ///< comment string
            LTXC::Uxi::OpVarDirection direction; ///< input or output
            LTXC::Uxi::OpVarMode mode; ///< eng or production
            int32_t internal; ///< for internal use only

            OpVarStruct();
            OpVarStruct(const OpVarStruct&);
            OpVarStruct(const std::string &name, const std::string &valueExpression, const std::string &valueValue, const std::string &valueMultivalue, const std::string &valueMultirange, const std::string &comment, LTXC::Uxi::OpVarDirection direction, LTXC::Uxi::OpVarMode mode, int32_t internal);
            OpVarStruct& operator=(const OpVarStruct&);
        };

        enum class DatalogFilter
        {
            On,
            Off,
            Fail,
            Trigger,
            FailFunWave,
            FailFunPat,
            Clear
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(DatalogFilter lh,DatalogFilter rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class ErrorSeverity
        {
            Question,
            Advisory,
            Warning,
            Critical,
            Fatal
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(ErrorSeverity lh,ErrorSeverity rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class ErrorButton
        {
            Yes,
            No,
            Ok,
            Reset
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(ErrorButton lh,ErrorButton rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct ErrorDetails
        {
            LTXC::Uxi::ErrorSeverity severity;
            std::string text;
            std::vector<LTXC::Uxi::ErrorButton> buttons;
            int32_t sequenceNumber;
            int32_t module;
            LTXC::Uxi::TimestampData timestamp;

            ErrorDetails();
            ErrorDetails(const ErrorDetails&);
            ErrorDetails(LTXC::Uxi::ErrorSeverity severity, const std::string &text, const std::vector<LTXC::Uxi::ErrorButton> &buttons, int32_t sequenceNumber, int32_t module, const LTXC::Uxi::TimestampData &timestamp);
            ErrorDetails& operator=(const ErrorDetails&);
        };

        enum class FlowEntryPoint
        {
            NotEntryPoint,
            OnStart,
            OnRestart,
            OnLoad,
            OnUnload,
            OnReset,
            OnRuntimeError,
            OnHalt,
            OnFault,
            OnPowerDown,
            OnBeginLot,
            OnEndLot,
            OnDebug,
            OnGpibSrq,
            OnInitFlow,
            OnAfterBin,
            StartOfWafer,
            EndOfWafer,
            BinOverflow,
            Suspend,
            Resume,
            UserCal,
            OnEndOfSite,
            UserDef0,
            UserDef1,
            UserDef2,
            UserDef3,
            UserDef4,
            UserDef5,
            UserDef6,
            UserDef7,
            UserDef8,
            UserDef9
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(FlowEntryPoint lh,FlowEntryPoint rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct BinCounts
        {
            bool isRetrieved;
            uint32_t count;
            uint32_t totalCount;

            BinCounts();
            BinCounts(const BinCounts&);
            BinCounts(bool isRetrieved, uint32_t count, uint32_t totalCount);
            BinCounts& operator=(const BinCounts&);
        };

        struct NamedString
        {
            std::string name;
            std::string value;

            NamedString();
            NamedString(const NamedString&);
            NamedString(const std::string &name, const std::string &value);
            NamedString& operator=(const NamedString&);
        };

        struct WaferCoordinate
        {
            bool enabled;
            int32_t x;
            int32_t y;

            WaferCoordinate();
            WaferCoordinate(const WaferCoordinate&);
            WaferCoordinate(bool enabled, int32_t x, int32_t y);
            WaferCoordinate& operator=(const WaferCoordinate&);
        };

        enum class SubstrateDirection
        {
            NoDirection, ///< Undefined direction.
            Left, ///< Incrementing left.
            Right, ///< Incrementing right.
            Top, ///< Incrementing up.
            Bottom ///< Incrementing down.
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(SubstrateDirection lh,SubstrateDirection rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class SubstrateOrigin
        {
            LowerLeft, ///< default
            UpperRight,
            LowerRight,
            UpperLeft,
            Center
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(SubstrateOrigin lh,SubstrateOrigin rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        /**
        Configuration information from the currently active WaferDescriptor object
        */
        struct SubstrateInfo
        {
            std::string substrateType; ///< Type of substrate
            float waferSize; ///< Diameter of Wafer
            std::string units; ///< units for Diameter
            int32_t numXDie; ///< Number of die to a row on the X axis. Strips only
            int32_t numYDie; ///< Number of Y die to a column on the Y axis. Strips only
            std::string originLocation; ///< Location of wafer/strip origin location
            LTXC::Uxi::SubstrateDirection orientationX; ///< Direction in which indices increment on the X axis
            LTXC::Uxi::SubstrateDirection orientationY; ///< Direction in which indices increment on the Y axis
            int32_t referenceDeviceX; ///< X coordinate of the reference die
            int32_t referenceDeviceY; ///< Y coordinate of the reference die
            std::string frameId; ///< Frame ID where the wafer has been put after the operation, once the wafer ID is not available
            std::string maskId; ///< The Mask used for creation of this wafer

            SubstrateInfo();
            SubstrateInfo(const SubstrateInfo&);
            SubstrateInfo(const std::string &substrateType, float waferSize, const std::string &units, int32_t numXDie, int32_t numYDie, const std::string &originLocation, LTXC::Uxi::SubstrateDirection orientationX, LTXC::Uxi::SubstrateDirection orientationY, int32_t referenceDeviceX, int32_t referenceDeviceY, const std::string &frameId, const std::string &maskId);
            SubstrateInfo& operator=(const SubstrateInfo&);
        };

        /**
        Test results from one die on substrate
        */
        struct SubstratePointResult
        {
            int32_t site; ///< site number
            int32_t xCoordinate; ///< X coordinate
            int32_t yCoordinate; ///< Y coordinate
            bool isPass; ///< true if site passed
            int32_t hardBin; ///< hardBin result
            int32_t softBin; ///< softBin result
            int32_t serial; ///< serial number of DUT

            SubstratePointResult();
            SubstratePointResult(const SubstratePointResult&);
            SubstratePointResult(int32_t site, int32_t xCoordinate, int32_t yCoordinate, bool isPass, int32_t hardBin, int32_t softBin, int32_t serial);
            SubstratePointResult& operator=(const SubstratePointResult&);
        };

        /**
        WaferDescriptor object
        */
        struct WaferDescriptor
        {
            LTXC::Uxi::SubstrateInfo substrateInfo; ///< Substrate Info object
            std::vector<LTXC::Uxi::SubstratePointResult> pointResults; ///< list of substrate point results

            WaferDescriptor();
            WaferDescriptor(const WaferDescriptor&);
            WaferDescriptor(const LTXC::Uxi::SubstrateInfo &substrateInfo, const std::vector<LTXC::Uxi::SubstratePointResult> &pointResults);
            WaferDescriptor& operator=(const WaferDescriptor&);
        };

        enum class StreamType
        {
            Stdin,
            Stdout,
            Stderr,
            Bootup, ///< Tester boot-up messages
            Summary,
            Wafermap,
            Characterization,
            ExtValidation, ///< Extended validation
            HardwareTool,
            Default, ///< Client's default
            Datalog,
            UserDatalog0,
            UserDatalog1,
            UserDatalog2,
            UserDatalog3,
            UserDatalog4,
            UserDatalog5,
            UserDatalog6,
            UserDatalog7,
            UserDatalog8,
            UserDatalog9,
            UserDatalog
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(StreamType lh,StreamType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct TesterStateDetail
        {
            std::string programName;
            bool isLoaded;
            bool isRunning;
            bool isRobotPaused;
            bool isRobotPolling;
            LTXC::Uxi::TimestampData timestamp;

            TesterStateDetail();
            TesterStateDetail(const TesterStateDetail&);
            TesterStateDetail(const std::string &programName, bool isLoaded, bool isRunning, bool isRobotPaused, bool isRobotPolling, const LTXC::Uxi::TimestampData &timestamp);
            TesterStateDetail& operator=(const TesterStateDetail&);
        };

        struct ConsoleDetails
        {
            std::string message;
            int32_t sequenceNumber;
            bool responseNeeded;
            int32_t module;
            LTXC::Uxi::StreamType stream;
            LTXC::Uxi::TimestampData timestamp;

            ConsoleDetails();
            ConsoleDetails(const ConsoleDetails&);
            ConsoleDetails(const std::string &message, int32_t sequenceNumber, bool responseNeeded, int32_t module, LTXC::Uxi::StreamType stream, const LTXC::Uxi::TimestampData &timestamp);
            ConsoleDetails& operator=(const ConsoleDetails&);
        };

        struct JobLoadingDetail
        {
            std::string message; ///< legacy program load continuing message
            int32_t progress; ///< overall job load progress (-1 if not loading)
            std::string progressMessage; ///< last overall job load progress message (empty if not loading)
            LTXC::Uxi::TimestampData timestamp;

            JobLoadingDetail();
            JobLoadingDetail(const JobLoadingDetail&);
            JobLoadingDetail(const std::string &message, int32_t progress, const std::string &progressMessage, const LTXC::Uxi::TimestampData &timestamp);
            JobLoadingDetail& operator=(const JobLoadingDetail&);
        };

        /**
        The type of the substrate.
        */
        enum class SubstrateType
        {
            Wafer,
            Strip,
            WaferPcm,
            Unit,
            Unknown
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(SubstrateType lh,SubstrateType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        /**
        The is the data structure of the lot info.
        */
        struct LotInfo
        {
            std::string lotId; ///< Lot Id
            std::string lotStatus; ///< Lot retest code.
            std::string deviceName; ///< String which identifies the current product under test
            std::string operatorId; ///< Operator name
            std::string testPhase; ///< Operational step name (final test, post burnin1, etc)
            std::string testFacility; ///< Facility ID
            std::string testFloor; ///< Floor ID
            std::string operationFrequency; ///< Process step
            std::string engineeringLotId; ///< Engineering Lot ID
            std::string supervisor; ///< Name of the supervisor of the test line
            std::string testMode; ///< Test mode code
            int32_t burninTime; ///< Burnin time in minutes
            std::string package; ///< Type of package for this product
            std::string commandMode; ///< Command mode of the tester during testing of the parts. The use or tester executive software defines command mode values
            std::string testTemperature; ///< Test temperature WITH units (C, K, F)
            std::string userText; ///< Generic text
            std::string auxDataFile; ///< Files containing auxiliary data
            std::string productId; ///< Product Family ID
            std::string dateCode; ///< Date Code
            std::string fabId; ///< Fabrication Process ID
            std::string testSpecName; ///< Test Specification Name
            std::string testSpecRevision; ///< Test Specification Version
            std::string activeFlow; ///< Test Flow ID
            std::string designRevision; ///< Device design revision
            std::string romCode; ///< ROM Code ID

            LotInfo();
            LotInfo(const LotInfo&);
            LotInfo(const std::string &lotId, const std::string &lotStatus, const std::string &deviceName, const std::string &operatorId, const std::string &testPhase, const std::string &testFacility, const std::string &testFloor, const std::string &operationFrequency, const std::string &engineeringLotId, const std::string &supervisor, const std::string &testMode, int32_t burninTime, const std::string &package, const std::string &commandMode, const std::string &testTemperature, const std::string &userText, const std::string &auxDataFile, const std::string &productId, const std::string &dateCode, const std::string &fabId, const std::string &testSpecName, const std::string &testSpecRevision, const std::string &activeFlow, const std::string &designRevision, const std::string &romCode);
            LotInfo& operator=(const LotInfo&);
        };

        /**
        This is the data structure passed by the SubstrateStart notification
        */
        struct SubstrateStartData
        {
            LTXC::Uxi::SubstrateType substrateType; ///< SubstrateType
            std::string substrateId; ///< Substrate Id
            LTXC::Uxi::SubstrateInfo substrateInfo; ///< Substrate Information
            LTXC::Uxi::TimestampData timestamp; ///< Time and date of message

            SubstrateStartData();
            SubstrateStartData(const SubstrateStartData&);
            SubstrateStartData(LTXC::Uxi::SubstrateType substrateType, const std::string &substrateId, const LTXC::Uxi::SubstrateInfo &substrateInfo, const LTXC::Uxi::TimestampData &timestamp);
            SubstrateStartData& operator=(const SubstrateStartData&);
        };

        /**
        This is the data structure for the site results.
        */
        struct SiteSummary
        {
            int32_t site; ///< Unique site identifier
            int32_t partCount; ///< Total number of devices tested on the site
            int32_t totalPass; ///< Total number of devices assigned to PASS bins for the site

            SiteSummary();
            SiteSummary(const SiteSummary&);
            SiteSummary(int32_t site, int32_t partCount, int32_t totalPass);
            SiteSummary& operator=(const SiteSummary&);
        };

        /**
        This is the data structure passed by the SubstrateEnd notification
        */
        struct SubstrateEndData
        {
            std::string userDesc; ///< User defined during lot description
            std::string execDesc; ///< Software (Tester OS) supplied during lot description
            uint32_t partCount; ///< Total number of devices tested
            uint32_t totalPass; ///< Total number of devices assigned to PASS bins
            std::vector<LTXC::Uxi::BinInfo> binInfo; ///< This has the total of devices tested in each bin for all sites
            std::vector<LTXC::Uxi::SiteSummary> siteSummary; ///< Array of bin information per site
            LTXC::Uxi::TimestampData timestamp; ///< Time and date of message

            SubstrateEndData();
            SubstrateEndData(const SubstrateEndData&);
            SubstrateEndData(const std::string &userDesc, const std::string &execDesc, uint32_t partCount, uint32_t totalPass, const std::vector<LTXC::Uxi::BinInfo> &binInfo, const std::vector<LTXC::Uxi::SiteSummary> &siteSummary, const LTXC::Uxi::TimestampData &timestamp);
            SubstrateEndData& operator=(const SubstrateEndData&);
        };

        /**
        This data structure contains test results for one site
        */
        struct SiteInfo
        {
            int32_t site; ///< Site number
            int32_t xCoordinate; ///< X coordinate on substrate
            int32_t yCoordinate; ///< Y coordinate on substrate

            SiteInfo();
            SiteInfo(const SiteInfo&);
            SiteInfo(int32_t site, int32_t xCoordinate, int32_t yCoordinate);
            SiteInfo& operator=(const SiteInfo&);
        };

        /**
        This is the data structure passed by the TestStart notification
        */
        struct TestStartData
        {
            double unitIndexTime; ///< Time between the last TestEnd event and this event
            std::vector<LTXC::Uxi::SiteInfo> siteInfo; ///< Per-site test info
            LTXC::Uxi::TimestampData timestamp; ///< Time and date of message

            TestStartData();
            TestStartData(const TestStartData&);
            TestStartData(double unitIndexTime, const std::vector<LTXC::Uxi::SiteInfo> &siteInfo, const LTXC::Uxi::TimestampData &timestamp);
            TestStartData& operator=(const TestStartData&);
        };

        /**
        Possible states for site result
        */
        enum class SitePass
        {
            Untested,
            Fail,
            Pass
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(SitePass lh,SitePass rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        /**
        This is the data structure for a single site results.
        */
        struct SiteResult
        {
            int32_t site; ///< site number
            LTXC::Uxi::SitePass pass; ///< pass/fail/untested result
            int32_t hardBin; ///< hardBin result
            int32_t softBin; ///< softBin result
            int32_t serial; ///< serial number of DUT

            SiteResult();
            SiteResult(const SiteResult&);
            SiteResult(int32_t site, LTXC::Uxi::SitePass pass, int32_t hardBin, int32_t softBin, int32_t serial);
            SiteResult& operator=(const SiteResult&);
        };

        /**
        replace with testEndData
        */
        struct SiteResultDetails
        {
            std::vector<LTXC::Uxi::SiteResult> siteResults;
            LTXC::Uxi::TimestampData timestamp;

            SiteResultDetails();
            SiteResultDetails(const SiteResultDetails&);
            SiteResultDetails(const std::vector<LTXC::Uxi::SiteResult> &siteResults, const LTXC::Uxi::TimestampData &timestamp);
            SiteResultDetails& operator=(const SiteResultDetails&);
        };

        /**
        This is the data structure passed by the TestEnd notification
        */
        struct TestEndData
        {
            double unitTestTime; ///< This is the time between the TEST_START and TEST_END
            std::vector<LTXC::Uxi::SiteResult> siteInfo; ///< Per-site test results
            LTXC::Uxi::TimestampData timestamp; ///< Time and date of message

            TestEndData();
            TestEndData(const TestEndData&);
            TestEndData(double unitTestTime, const std::vector<LTXC::Uxi::SiteResult> &siteInfo, const LTXC::Uxi::TimestampData &timestamp);
            TestEndData& operator=(const TestEndData&);
        };

        enum class DatalogType
        {
            InlineQA,
            Production
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(DatalogType lh,DatalogType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class LengthUnit
        {
            Inches,
            Centimeters,
            Millimeters,
            MilInches,
            Unknown
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(LengthUnit lh,LengthUnit rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class QAMode
        {
            Off,
            Inline, ///< default
            Percent100
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(QAMode lh,QAMode rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class FileFilterType
        {
            Load,
            Overlay
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(FileFilterType lh,FileFilterType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct NamedBool
        {
            std::string name;
            bool value;

            NamedBool();
            NamedBool(const NamedBool&);
            NamedBool(const std::string &name, bool value);
            NamedBool& operator=(const NamedBool&);
        };

        enum class FlowPolicy
        {
            FastBin,
            RunToEnd,
            OverrideFails,
            OverrideTrigger
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(FlowPolicy lh,FlowPolicy rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct Expression
        {
            bool valid; ///< true if this is a valid expresion
            std::string name; ///< name of the expression
            std::string expr; ///< expression formula
            std::string units; ///< units for expression value
            std::string range; ///< string representing numberic value, or range for multisite values

            Expression();
            Expression(const Expression&);
            Expression(bool valid, const std::string &name, const std::string &expr, const std::string &units, const std::string &range);
            Expression& operator=(const Expression&);
        };

        enum class DatalogMode
        {
            Immediate,
            Buffered
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(DatalogMode lh,DatalogMode rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct DatalogSetup
        {
            LTXC::Uxi::Expression method;
            LTXC::Uxi::DatalogMode mode;
            LTXC::Uxi::DatalogType type;
            LTXC::Uxi::Expression enableExpression;
            int32_t sampleFrequency;
            LTXC::Uxi::Expression testIdFilter;
            LTXC::Uxi::Expression fileFrequency;
            LTXC::Uxi::Expression fileDestination;
            std::vector<LTXC::Uxi::NamedBool> attributes;

            DatalogSetup();
            DatalogSetup(const DatalogSetup&);
            DatalogSetup(const LTXC::Uxi::Expression &method, LTXC::Uxi::DatalogMode mode, LTXC::Uxi::DatalogType type, const LTXC::Uxi::Expression &enableExpression, int32_t sampleFrequency, const LTXC::Uxi::Expression &testIdFilter, const LTXC::Uxi::Expression &fileFrequency, const LTXC::Uxi::Expression &fileDestination, const std::vector<LTXC::Uxi::NamedBool> &attributes);
            DatalogSetup& operator=(const DatalogSetup&);
        };

        enum class SummaryQAProd
        {
            InlineQA,
            ProductionQA,
            CompleteQA
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(SummaryQAProd lh,SummaryQAProd rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class ObjectType
        {
            ActiveAdapter,
            ActiveBinmap,
            ActiveFlow,
            ActiveTrigger,
            ActiveWafer,
            ActivePatternMap,
            ActiveLimitTable
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(ObjectType lh,ObjectType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class IOType
        {
            DataViewer,
            File,
            Socket
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(IOType lh,IOType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct IOStreamSetup
        {
            std::string name;
            LTXC::Uxi::IOType type;
            std::string path;
            std::vector<LTXC::Uxi::StreamType> streams;
            int32_t module;

            IOStreamSetup();
            IOStreamSetup(const IOStreamSetup&);
            IOStreamSetup(const std::string &name, LTXC::Uxi::IOType type, const std::string &path, const std::vector<LTXC::Uxi::StreamType> &streams, int32_t module);
            IOStreamSetup& operator=(const IOStreamSetup&);
        };

        enum class OperationMode
        {
            Production,
            Engineering
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(OperationMode lh,OperationMode rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class PerformanceState
        {
            PerformanceParameter,
            PerformanceOverrideConfiguration,
            PerformanceFlownodeSpecs,
            PerformanceUseStoredStates,
            PerformanceShowAllExecTime,
            PerformancePatternSequenceCache,
            PerformanceTpaLoadFlag,
            PerformanceBackgroundExecution,
            PerformanceTransientCurrentDetect,
            PerformanceTransientVoltageDetect
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(PerformanceState lh,PerformanceState rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class CommentType
        {
            CommentProgramHeader,
            CommentProgramComment,
            CommentDatalogHeader,
            CommentDatalogComment,
            CommentSummaryHeader,
            CommentSummaryComment,
            CommentInitializationHeader,
            CommentInitializationComment
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(CommentType lh,CommentType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class InformationType
        {
            InformationSMSize,
            InformationVMSize,
            InformationProgramSize,
            InformationStoredStates,
            InformationProgramLoad,
            InformationPatternLoad,
            InformationTimingResolve,
            InformationFocusCalibration,
            InformationFirstExecution,
            InformationExecution
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(InformationType lh,InformationType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class ProfilerMode
        {
            ProfilerOff,
            ProfilerAutomatic,
            ProfilerManual,
            ProfilerTest,
            ProfilerProgram
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(ProfilerMode lh,ProfilerMode rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class InstanceState
        {
            NotReported,
            Skip,
            AtSyncPoint,
            InTest,
            EndTest,
            Reset,
            Error
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(InstanceState lh,InstanceState rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

    }

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::TesterState arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::TesterState &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TesterState> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TesterState";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "Paused", "Resumed", "PollingStarted", "PollingStopped", "RobotChangeDone", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::GemLinkState arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::GemLinkState &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::GemLinkState> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::GemLinkState";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "LinkDisabled", "NotCommunicating", "Communicating", "LinkNoConnect", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::GemControlState arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::GemControlState &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::GemControlState> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::GemControlState";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "ControlDisabled", "EquipmentOffline", "AttemptOnline", "HostOffLine", "OnlineLocal", "OnlineRemote", "ControlNoConnect", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::GemSpoolState arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::GemSpoolState &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::GemSpoolState> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::GemSpoolState";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "Disabled", "Inactive", "Active", "NoConnect", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::RecipeParseStatus arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::RecipeParseStatus &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::RecipeParseStatus> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::RecipeParseStatus";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "Begin", "Complete", "Fail", "Abort", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogChange arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogChange &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::DatalogChange> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::DatalogChange";
            static const size_t numElements = 13;
            static constexpr const char * names[13] = { "CadenceDlogOff", "CadenceDlogOn", "CadenceDlogFilterChange", "CadenceDlistOff", "CadenceDlistOn", "CadenceDlistPrinterOn", "CadenceDlistPrinterOff", "CadenceDlistFilterChange", "DlogOff", "DlogOn", "DlogFilterChange", "DlistOff", "DlistOn", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::StateNotification arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::StateNotification &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::StateNotification> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::StateNotification";
            static const size_t numElements = 61;
            static constexpr const char * names[61] = { "NoFlag", "ProgramLoading", "ProgramLoaded", "ProgramLoadAborted", "ProgramUnloaded", "ProgramSaving", "ProgramSaved", "ProgramUnloading", "ProgramLoadFailed", "ProgramStarting", "ProgramResetting", "ProgramResetDone", "FocusCalibrating", "PatternLoading", "ResolvingTiming", "DatalogFileClosed", "DatalogFileOpened", "ExpressionChanged", "ObjectChanged", "DatalogFilterChanged", "DatalogFailOverrideFilterChanged", "BreakpointChanged", "FocusCalibrationDone", "TransferProfile", "ProgramReady", "ProgramRunning", "ProgramLoadContinuing", "ProgramLoadProgress", "ProgramValidating", "PatternLoadingOnDemand", "PatternLoadContinuing", "ProgramSaveContinuing", "ProgramOverlayContinuing", "AtBreakpoint", "SummaryCompleted", "OperatorChanged", "LotIdChanged", "SublotIdChanged", "WaitData", "FocusCalibrationBeginning", "PowerFault", "LibraryCompiling", "LibraryCompiled", "RobotChanged", "PatternCompiling", "PatternCompiled", "OpVarSet", "ProgramRunDone", "TesterRestarted", "StreamChanged", "TesterReady", "AlarmCleared", "AlarmSet", "TesterStateChanged", "WaferStart", "WaferEnd", "LotStart", "LotEnd", "SelectedSitesChanged", "LoadedSitesChanged", "TesterRestarting", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TimestampData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TimestampData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TimestampData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TimestampData";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TimestampData & obj, Func && func)
            {
                func("seconds", obj.seconds);
                func("nanoseconds", obj.nanoseconds);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::BinInfo &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::BinInfo &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::BinInfo> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::BinInfo";
            static const size_t numElements = 7;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::BinInfo & obj, Func && func)
            {
                func("name", obj.name);
                func("count", obj.count);
                func("hardBin", obj.hardBin);
                func("softBin", obj.softBin);
                func("type", obj.type);
                func("isPass", obj.isPass);
                func("color", obj.color);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LotInfoType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LotInfoType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LotInfoType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LotInfoType";
            static const size_t numElements = 65;
            static constexpr const char * names[65] = { "Device", "NextSerial", "LotId", "SublotId", "LotState", "LotStatus", "LotDescription", "ProductId", "FabricationId", "WaferId", "ProberHandlerId", "User", "StartTime", "Operator", "Shift", "Head", "TestMode", "ProtectionCode", "CommandMode", "TcName", "TesterType", "Filename", "FilenameRev", "SystemName", "TargetName", "TestPhase", "TestTemp", "UserText", "AuxDataFile", "Package", "DateCode", "TestFacility", "TestFloor", "OperFreq", "TestSpecName", "TestSpecRev", "ActiveFlowName", "TestSetup", "DesignRev", "EngrLotId", "RomCode", "TesterSerialNum", "Supervisor", "DispCode", "ExecDesc", "HandlerType", "CardType", "CardId", "LoadboardType", "LoadboardId", "DibType", "ActiveLoadboardName", "IfCableType", "IfCableId", "ContactorType", "ContactorId", "LaserType", "LaserId", "ExtEquipmentType", "ExtEquipmentId", "FabWaferId", "FabWaferFrame", "WaferMask", "WaferUserDesc", "ActiveWafermapName", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LotSummaryType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LotSummaryType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LotSummaryType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LotSummaryType";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "SublotSummary", "LotSummary", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SummaryType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SummaryType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SummaryType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SummaryType";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "UpdateFinal", "UpdateBreakout", "ClearPartial", "ClearFinal", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ExpressionDisplayMode arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ExpressionDisplayMode &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ExpressionDisplayMode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ExpressionDisplayMode";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "Expression", "Value", "MultiValue", "MultiRange", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogDisplayMode arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogDisplayMode &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::DatalogDisplayMode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::DatalogDisplayMode";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Expression", "Value", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::OpVarMode arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::OpVarMode &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::OpVarMode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::OpVarMode";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Production", "Engineering", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::OpVarDirection arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::OpVarDirection &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::OpVarDirection> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::OpVarDirection";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Input", "Output", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::OpVarStruct &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::OpVarStruct &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::OpVarStruct> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::OpVarStruct";
            static const size_t numElements = 9;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::OpVarStruct & obj, Func && func)
            {
                func("name", obj.name);
                func("valueExpression", obj.valueExpression);
                func("valueValue", obj.valueValue);
                func("valueMultivalue", obj.valueMultivalue);
                func("valueMultirange", obj.valueMultirange);
                func("comment", obj.comment);
                func("direction", obj.direction);
                func("mode", obj.mode);
                func("internal", obj.internal);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogFilter arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogFilter &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::DatalogFilter> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::DatalogFilter";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "On", "Off", "Fail", "Trigger", "FailFunWave", "FailFunPat", "Clear", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ErrorSeverity arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ErrorSeverity &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ErrorSeverity> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ErrorSeverity";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "Question", "Advisory", "Warning", "Critical", "Fatal", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ErrorButton arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ErrorButton &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ErrorButton> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ErrorButton";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "Yes", "No", "Ok", "Reset", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::ErrorDetails &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::ErrorDetails &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ErrorDetails> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ErrorDetails";
            static const size_t numElements = 6;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::ErrorDetails & obj, Func && func)
            {
                func("severity", obj.severity);
                func("text", obj.text);
                func("buttons", obj.buttons);
                func("sequenceNumber", obj.sequenceNumber);
                func("module", obj.module);
                func("timestamp", obj.timestamp);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::FlowEntryPoint arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::FlowEntryPoint &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::FlowEntryPoint> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::FlowEntryPoint";
            static const size_t numElements = 33;
            static constexpr const char * names[33] = { "NotEntryPoint", "OnStart", "OnRestart", "OnLoad", "OnUnload", "OnReset", "OnRuntimeError", "OnHalt", "OnFault", "OnPowerDown", "OnBeginLot", "OnEndLot", "OnDebug", "OnGpibSrq", "OnInitFlow", "OnAfterBin", "StartOfWafer", "EndOfWafer", "BinOverflow", "Suspend", "Resume", "UserCal", "OnEndOfSite", "UserDef0", "UserDef1", "UserDef2", "UserDef3", "UserDef4", "UserDef5", "UserDef6", "UserDef7", "UserDef8", "UserDef9", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::BinCounts &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::BinCounts &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::BinCounts> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::BinCounts";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::BinCounts & obj, Func && func)
            {
                func("isRetrieved", obj.isRetrieved);
                func("count", obj.count);
                func("totalCount", obj.totalCount);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::NamedString &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::NamedString &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::NamedString> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::NamedString";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::NamedString & obj, Func && func)
            {
                func("name", obj.name);
                func("value", obj.value);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::WaferCoordinate &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::WaferCoordinate &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::WaferCoordinate> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::WaferCoordinate";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::WaferCoordinate & obj, Func && func)
            {
                func("enabled", obj.enabled);
                func("x", obj.x);
                func("y", obj.y);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SubstrateDirection arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SubstrateDirection &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SubstrateDirection> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SubstrateDirection";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "NoDirection", "Left", "Right", "Top", "Bottom", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SubstrateOrigin arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SubstrateOrigin &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SubstrateOrigin> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SubstrateOrigin";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "LowerLeft", "UpperRight", "LowerRight", "UpperLeft", "Center", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SubstrateInfo &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SubstrateInfo &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SubstrateInfo> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SubstrateInfo";
            static const size_t numElements = 12;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SubstrateInfo & obj, Func && func)
            {
                func("substrateType", obj.substrateType);
                func("waferSize", obj.waferSize);
                func("units", obj.units);
                func("numXDie", obj.numXDie);
                func("numYDie", obj.numYDie);
                func("originLocation", obj.originLocation);
                func("orientationX", obj.orientationX);
                func("orientationY", obj.orientationY);
                func("referenceDeviceX", obj.referenceDeviceX);
                func("referenceDeviceY", obj.referenceDeviceY);
                func("frameId", obj.frameId);
                func("maskId", obj.maskId);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SubstratePointResult &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SubstratePointResult &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SubstratePointResult> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SubstratePointResult";
            static const size_t numElements = 7;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SubstratePointResult & obj, Func && func)
            {
                func("site", obj.site);
                func("xCoordinate", obj.xCoordinate);
                func("yCoordinate", obj.yCoordinate);
                func("isPass", obj.isPass);
                func("hardBin", obj.hardBin);
                func("softBin", obj.softBin);
                func("serial", obj.serial);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::WaferDescriptor &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::WaferDescriptor &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::WaferDescriptor> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::WaferDescriptor";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::WaferDescriptor & obj, Func && func)
            {
                func("substrateInfo", obj.substrateInfo);
                func("pointResults", obj.pointResults);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::StreamType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::StreamType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::StreamType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::StreamType";
            static const size_t numElements = 22;
            static constexpr const char * names[22] = { "Stdin", "Stdout", "Stderr", "Bootup", "Summary", "Wafermap", "Characterization", "ExtValidation", "HardwareTool", "Default", "Datalog", "UserDatalog0", "UserDatalog1", "UserDatalog2", "UserDatalog3", "UserDatalog4", "UserDatalog5", "UserDatalog6", "UserDatalog7", "UserDatalog8", "UserDatalog9", "UserDatalog", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TesterStateDetail &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TesterStateDetail &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TesterStateDetail> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TesterStateDetail";
            static const size_t numElements = 6;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TesterStateDetail & obj, Func && func)
            {
                func("programName", obj.programName);
                func("isLoaded", obj.isLoaded);
                func("isRunning", obj.isRunning);
                func("isRobotPaused", obj.isRobotPaused);
                func("isRobotPolling", obj.isRobotPolling);
                func("timestamp", obj.timestamp);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::ConsoleDetails &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::ConsoleDetails &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ConsoleDetails> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ConsoleDetails";
            static const size_t numElements = 6;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::ConsoleDetails & obj, Func && func)
            {
                func("message", obj.message);
                func("sequenceNumber", obj.sequenceNumber);
                func("responseNeeded", obj.responseNeeded);
                func("module", obj.module);
                func("stream", obj.stream);
                func("timestamp", obj.timestamp);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::JobLoadingDetail &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::JobLoadingDetail &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::JobLoadingDetail> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::JobLoadingDetail";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::JobLoadingDetail & obj, Func && func)
            {
                func("message", obj.message);
                func("progress", obj.progress);
                func("progressMessage", obj.progressMessage);
                func("timestamp", obj.timestamp);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SubstrateType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SubstrateType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SubstrateType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SubstrateType";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "Wafer", "Strip", "WaferPcm", "Unit", "Unknown", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::LotInfo &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::LotInfo &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LotInfo> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LotInfo";
            static const size_t numElements = 25;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::LotInfo & obj, Func && func)
            {
                func("lotId", obj.lotId);
                func("lotStatus", obj.lotStatus);
                func("deviceName", obj.deviceName);
                func("operatorId", obj.operatorId);
                func("testPhase", obj.testPhase);
                func("testFacility", obj.testFacility);
                func("testFloor", obj.testFloor);
                func("operationFrequency", obj.operationFrequency);
                func("engineeringLotId", obj.engineeringLotId);
                func("supervisor", obj.supervisor);
                func("testMode", obj.testMode);
                func("burninTime", obj.burninTime);
                func("package", obj.package);
                func("commandMode", obj.commandMode);
                func("testTemperature", obj.testTemperature);
                func("userText", obj.userText);
                func("auxDataFile", obj.auxDataFile);
                func("productId", obj.productId);
                func("dateCode", obj.dateCode);
                func("fabId", obj.fabId);
                func("testSpecName", obj.testSpecName);
                func("testSpecRevision", obj.testSpecRevision);
                func("activeFlow", obj.activeFlow);
                func("designRevision", obj.designRevision);
                func("romCode", obj.romCode);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SubstrateStartData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SubstrateStartData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SubstrateStartData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SubstrateStartData";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SubstrateStartData & obj, Func && func)
            {
                func("substrateType", obj.substrateType);
                func("substrateId", obj.substrateId);
                func("substrateInfo", obj.substrateInfo);
                func("timestamp", obj.timestamp);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SiteSummary &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SiteSummary &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SiteSummary> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SiteSummary";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SiteSummary & obj, Func && func)
            {
                func("site", obj.site);
                func("partCount", obj.partCount);
                func("totalPass", obj.totalPass);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SubstrateEndData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SubstrateEndData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SubstrateEndData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SubstrateEndData";
            static const size_t numElements = 7;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SubstrateEndData & obj, Func && func)
            {
                func("userDesc", obj.userDesc);
                func("execDesc", obj.execDesc);
                func("partCount", obj.partCount);
                func("totalPass", obj.totalPass);
                func("binInfo", obj.binInfo);
                func("siteSummary", obj.siteSummary);
                func("timestamp", obj.timestamp);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SiteInfo &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SiteInfo &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SiteInfo> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SiteInfo";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SiteInfo & obj, Func && func)
            {
                func("site", obj.site);
                func("xCoordinate", obj.xCoordinate);
                func("yCoordinate", obj.yCoordinate);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TestStartData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestStartData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TestStartData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TestStartData";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TestStartData & obj, Func && func)
            {
                func("unitIndexTime", obj.unitIndexTime);
                func("siteInfo", obj.siteInfo);
                func("timestamp", obj.timestamp);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SitePass arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SitePass &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SitePass> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SitePass";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "Untested", "Fail", "Pass", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SiteResult &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SiteResult &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SiteResult> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SiteResult";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SiteResult & obj, Func && func)
            {
                func("site", obj.site);
                func("pass", obj.pass);
                func("hardBin", obj.hardBin);
                func("softBin", obj.softBin);
                func("serial", obj.serial);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::SiteResultDetails &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::SiteResultDetails &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SiteResultDetails> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SiteResultDetails";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::SiteResultDetails & obj, Func && func)
            {
                func("siteResults", obj.siteResults);
                func("timestamp", obj.timestamp);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::TestEndData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::TestEndData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::TestEndData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::TestEndData";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::TestEndData & obj, Func && func)
            {
                func("unitTestTime", obj.unitTestTime);
                func("siteInfo", obj.siteInfo);
                func("timestamp", obj.timestamp);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::DatalogType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::DatalogType";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "InlineQA", "Production", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LengthUnit arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::LengthUnit &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::LengthUnit> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::LengthUnit";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "Inches", "Centimeters", "Millimeters", "MilInches", "Unknown", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::QAMode arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::QAMode &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::QAMode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::QAMode";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "Off", "Inline", "Percent100", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::FileFilterType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::FileFilterType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::FileFilterType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::FileFilterType";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Load", "Overlay", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::NamedBool &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::NamedBool &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::NamedBool> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::NamedBool";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::NamedBool & obj, Func && func)
            {
                func("name", obj.name);
                func("value", obj.value);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::FlowPolicy arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::FlowPolicy &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::FlowPolicy> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::FlowPolicy";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "FastBin", "RunToEnd", "OverrideFails", "OverrideTrigger", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::Expression &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::Expression &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::Expression> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::Expression";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::Expression & obj, Func && func)
            {
                func("valid", obj.valid);
                func("name", obj.name);
                func("expr", obj.expr);
                func("units", obj.units);
                func("range", obj.range);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogMode arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogMode &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::DatalogMode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::DatalogMode";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Immediate", "Buffered", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::DatalogSetup &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::DatalogSetup &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::DatalogSetup> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::DatalogSetup";
            static const size_t numElements = 9;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::DatalogSetup & obj, Func && func)
            {
                func("method", obj.method);
                func("mode", obj.mode);
                func("type", obj.type);
                func("enableExpression", obj.enableExpression);
                func("sampleFrequency", obj.sampleFrequency);
                func("testIdFilter", obj.testIdFilter);
                func("fileFrequency", obj.fileFrequency);
                func("fileDestination", obj.fileDestination);
                func("attributes", obj.attributes);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SummaryQAProd arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::SummaryQAProd &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::SummaryQAProd> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::SummaryQAProd";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "InlineQA", "ProductionQA", "CompleteQA", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ObjectType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ObjectType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ObjectType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ObjectType";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "ActiveAdapter", "ActiveBinmap", "ActiveFlow", "ActiveTrigger", "ActiveWafer", "ActivePatternMap", "ActiveLimitTable", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::IOType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::IOType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::IOType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::IOType";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "DataViewer", "File", "Socket", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uxi::IOStreamSetup &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uxi::IOStreamSetup &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::IOStreamSetup> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::IOStreamSetup";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uxi::IOStreamSetup & obj, Func && func)
            {
                func("name", obj.name);
                func("type", obj.type);
                func("path", obj.path);
                func("streams", obj.streams);
                func("module", obj.module);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::OperationMode arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::OperationMode &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::OperationMode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::OperationMode";
            static const size_t numElements = 2;
            static constexpr const char * names[2] = { "Production", "Engineering", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::PerformanceState arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::PerformanceState &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::PerformanceState> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::PerformanceState";
            static const size_t numElements = 10;
            static constexpr const char * names[10] = { "PerformanceParameter", "PerformanceOverrideConfiguration", "PerformanceFlownodeSpecs", "PerformanceUseStoredStates", "PerformanceShowAllExecTime", "PerformancePatternSequenceCache", "PerformanceTpaLoadFlag", "PerformanceBackgroundExecution", "PerformanceTransientCurrentDetect", "PerformanceTransientVoltageDetect", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::CommentType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::CommentType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::CommentType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::CommentType";
            static const size_t numElements = 8;
            static constexpr const char * names[8] = { "CommentProgramHeader", "CommentProgramComment", "CommentDatalogHeader", "CommentDatalogComment", "CommentSummaryHeader", "CommentSummaryComment", "CommentInitializationHeader", "CommentInitializationComment", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::InformationType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::InformationType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::InformationType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::InformationType";
            static const size_t numElements = 10;
            static constexpr const char * names[10] = { "InformationSMSize", "InformationVMSize", "InformationProgramSize", "InformationStoredStates", "InformationProgramLoad", "InformationPatternLoad", "InformationTimingResolve", "InformationFocusCalibration", "InformationFirstExecution", "InformationExecution", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ProfilerMode arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::ProfilerMode &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::ProfilerMode> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::ProfilerMode";
            static const size_t numElements = 5;
            static constexpr const char * names[5] = { "ProfilerOff", "ProfilerAutomatic", "ProfilerManual", "ProfilerTest", "ProfilerProgram", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::InstanceState arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uxi::InstanceState &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uxi::InstanceState> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uxi::InstanceState";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "NotReported", "Skip", "AtSyncPoint", "InTest", "EndTest", "Reset", "Error", };
        };
    }
}
#endif

