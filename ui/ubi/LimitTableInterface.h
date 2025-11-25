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

#include "CommonInterface.h"
#include "BaseSymbolInterface.h"
#include "BinInterface.h"
#include "SubFlowInterface.h"
/**
UBILimitTable - class implementation for UTL_LimitTable interfaces
*/
namespace LTXC
{
    namespace UBI
    {
        enum class LimitIncrementType
        {
            NO_INC,
            INC_BY_TESTNUM,
            INC_BY_LIMITSTRUCT
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(LimitIncrementType lh,LimitIncrementType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class LimitColumnType
        {
            TESTNUM,
            NAME,
            LOWLIMIT,
            HIGHLIMIT,
            BIN,
            UNITS,
            DLOGTEXT,
            SIMVALUE,
            INCREMENTBY,
            ARRAYEND,
            QA_LOWLIMIT,
            QA_HIGHLIMIT,
            QA_BIN,
            SKIP_ENABLE,
            SAMPLE_ENABLE,
            SAMPLE_STARTAFTER,
            SAMPLE_INTERVAL
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(LimitColumnType lh,LimitColumnType rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        enum class LimitBinPriority
        {
            SOFT_BIN,
            EXECUTION_ORDER,
            UNDEFINED
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(LimitBinPriority lh,LimitBinPriority rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        /**
        the limit table header information.
        */
        struct LimitFileHeader
        {
            std::string Name; ///< limit table name
            std::string FileType; ///< file type
            std::string Revision; ///< revision
            std::string Date; ///< date
            std::string Comment; ///< comment
            bool QAEnable; ///< enable or disable inline QA
            LTXC::UBI::UBIReference QASubFlow; ///< subflow run when QA is enabled
            LTXC::UBI::UBIReference QABin; ///< default bin used when QA is enabled
            LTXC::UBI::UBIReference QASampleBin; ///< sample bin used when QA is enabled
            int32_t QAStartAfter; ///< start QA subflow after this many passing devices
            int32_t QAInterval; ///< run the inline QA for each interval of passing number of devices
            int32_t QAStopAfter; ///< stop running inline QA after this many QA devices passed
            int32_t QARetestCount; ///< QA subflow retest count when it fails
            bool QAKeepProductionPassBin; ///< used to keep the production pass bin in inline QA
            bool QALimitsRequired; ///< enable or disable QA limits required
            bool DowngradingEnable; ///< enable or disable downgrading binning
            bool SkippingEnable; ///< enable or disable test skipping
            bool SamplingEnable; ///< enable or disable test sampling
            LTXC::UBI::LimitBinPriority BinPriority; ///< set global pass bin priority option

            LimitFileHeader();
            LimitFileHeader(const LimitFileHeader&);
            LimitFileHeader(const std::string &Name, const std::string &FileType, const std::string &Revision, const std::string &Date, const std::string &Comment, bool QAEnable, const LTXC::UBI::UBIReference &QASubFlow, const LTXC::UBI::UBIReference &QABin, const LTXC::UBI::UBIReference &QASampleBin, int32_t QAStartAfter, int32_t QAInterval, int32_t QAStopAfter, int32_t QARetestCount, bool QAKeepProductionPassBin, bool QALimitsRequired, bool DowngradingEnable, bool SkippingEnable, bool SamplingEnable, LTXC::UBI::LimitBinPriority BinPriority);
            LimitFileHeader& operator=(const LimitFileHeader&);
        };

        /**
        If the type is high/low/bin of a limit set, it also has the index of the limit set.
        */
        struct LimitColumn
        {
            LTXC::UBI::LimitColumnType Type; ///< column type
            int32_t LimitSetId; ///< id if LowLimit/HightLimit/Bin type, -1 otherwise

            LimitColumn();
            LimitColumn(const LimitColumn&);
            LimitColumn(LTXC::UBI::LimitColumnType Type, int32_t LimitSetId);
            LimitColumn& operator=(const LimitColumn&);
        };

        /**
        The LimitSet struct is used to pass high limit, low limit, and the bin of a limit.
        */
        struct LimitSet
        {
            LTXC::UBI::ExpressionValue LowLimit; ///< low limit
            LTXC::UBI::ExpressionValue HighLimit; ///< high limit
            LTXC::UBI::UBIReference Bin; ///< bin

            LimitSet();
            LimitSet(const LimitSet&);
            LimitSet(const LTXC::UBI::ExpressionValue &LowLimit, const LTXC::UBI::ExpressionValue &HighLimit, const LTXC::UBI::UBIReference &Bin);
            LimitSet& operator=(const LimitSet&);
        };

        /**
        The LimitStruct struct is used to pass the contents of a limit struct.
        */
        struct LimitStruct
        {
            int32_t TestNumber; ///< test number
            std::string Name; ///< name of the limit strcut
            std::string Units; ///< units of the limits
            std::string DlogText; ///< datalog text
            LTXC::UBI::LimitIncrementType IncrementBy; ///< increment setting when datalogging arrays
            bool ArrayEnd; ///< marks the end of array data
            LTXC::UBI::ExpressionValue SimValue; ///< result value used when run in simulation
            std::vector<LTXC::UBI::LimitSet> LimitSets; ///< limits
            LTXC::UBI::LimitSet QALimitSet; ///< used during inline QA
            bool SkippingEnable; ///< enable or disable skipping
            bool SamplingEnable; ///< enable or disable sampling
            int32_t SamplingStartAfter; ///< number of device runs before test sampling begins
            int32_t SamplingInterval; ///< run sampled test one per interval

            LimitStruct();
            LimitStruct(const LimitStruct&);
            LimitStruct(int32_t TestNumber, const std::string &Name, const std::string &Units, const std::string &DlogText, LTXC::UBI::LimitIncrementType IncrementBy, bool ArrayEnd, const LTXC::UBI::ExpressionValue &SimValue, const std::vector<LTXC::UBI::LimitSet> &LimitSets, const LTXC::UBI::LimitSet &QALimitSet, bool SkippingEnable, bool SamplingEnable, int32_t SamplingStartAfter, int32_t SamplingInterval);
            LimitStruct& operator=(const LimitStruct&);
        };

        /**
        The LimitGroup struct is used to pass the contents of a group of limit structs.
        */
        struct LimitGroup
        {
            std::string Name; ///< group name
            std::vector<LTXC::UBI::LimitStruct> Limits; ///< limit structs belong to the group

            LimitGroup();
            LimitGroup(const LimitGroup&);
            LimitGroup(const std::string &Name, const std::vector<LTXC::UBI::LimitStruct> &Limits);
            LimitGroup& operator=(const LimitGroup&);
        };

        /**
        The AllLimitTableData struct is used to pass all the data of a limit table.
        */
        struct AllLimitTableData : public BaseDataType
        {
            std::string CSVFile; ///< csv file name
            std::vector<LTXC::UBI::LimitGroup> Groups; ///< all limit groups
            std::vector<LTXC::UBI::LimitColumn> Columns; ///< column type information
            LTXC::UBI::LimitFileHeader FileHeader; ///< file header information
            LTXC::UBI::LimitStruct LimitDefault; ///< default limit struct

            AllLimitTableData();
            AllLimitTableData(const AllLimitTableData&);
            AllLimitTableData(const std::string &CSVFile, const std::vector<LTXC::UBI::LimitGroup> &Groups, const std::vector<LTXC::UBI::LimitColumn> &Columns, const LTXC::UBI::LimitFileHeader &FileHeader, const LTXC::UBI::LimitStruct &LimitDefault);
            AllLimitTableData& operator=(const AllLimitTableData&);
        };

        /**
        This interface provides methods to access the limit table data.
        */
        class UBILimitTable : public UBIBaseSymbol
        {
        public:
            UBILimitTable();
            UBILimitTable(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBILimitTable(const LTXC::Uipc::Object &obj);
            UBILimitTable &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBILimitTable();

            static const uint32_t uipcClassId = 2012142967U;

            /**
            \return limit table data
            */
            LTXC::UBI::AllLimitTableData GetData(const LTXC::UBI::GetDataContext &context); 
            /**
            CSV File
            */
            void SetCSVFile(const std::string &file); 
            void LoadCSVFile(); 
            void SaveCSVFile(const std::string &file); 
            /**
            \param name name of the group
            */
            void SetGroupName(int32_t group, const std::string &name); 
            /**
            \param name name of the group
            */
            void InsertGroup(int32_t group, const std::string &name); 
            /**
            \param group group index to delete
            */
            void DeleteGroup(int32_t group); 
            /**
            \param name group name
            */
            void StartNewGroup(int32_t group, int32_t row, const std::string &name); 
            /**
            \param testNum test unumber
            */
            void SetTestNumber(int32_t group, int32_t row, int32_t testNum); 
            /**
            \param name limit struct name
            */
            void SetName(int32_t group, int32_t row, const std::string &name); 
            /**
            \param units value units
            */
            void SetUnits(int32_t group, int32_t row, const std::string &units); 
            /**
            \param text datalog text
            */
            void SetDlogText(int32_t group, int32_t row, const std::string &text); 
            /**
            \param incBy increment type the array
            */
            void SetIncrementBy(int32_t group, int32_t row, LTXC::UBI::LimitIncrementType incBy); 
            /**
            \param arrayEnd mark the end of the array
            */
            void SetArrayEnd(int32_t group, int32_t row, bool arrayEnd); 
            /**
            \param value result value used in simulation
            */
            void SetSimValue(int32_t group, int32_t row, const std::string &value); 
            /**
            \param enable enable or disable test skipping
            */
            void SetSkippingEnable(int32_t group, int32_t row, bool enable); 
            /**
            \param enable enable or disable test sampling
            */
            void SetSamplingEnable(int32_t group, int32_t row, bool enable); 
            /**
            \param num number of device runs before test sampling begins
            */
            void SetSamplingStartAfter(int32_t group, int32_t row, int32_t num); 
            /**
            \param num sampled test run interval
            */
            void SetSamplingInterval(int32_t group, int32_t row, int32_t num); 
            /**
            \param value low limit
            */
            void SetQALowLimit(int32_t group, int32_t row, const std::string &value); 
            /**
            \param value high limit
            */
            void SetQAHighLimit(int32_t group, int32_t row, const std::string &value); 
            /**
            \param bin bin to execute
            */
            void SetQABin(int32_t group, int32_t row, const LTXC::UBI::UBIBin &bin); 
            /**
            \param row row number in the group
            */
            void ClearQABin(int32_t group, int32_t row); 
            /**
            \param value low limit
            */
            void SetLowLimit(int32_t group, int32_t row, int32_t limitSet, const std::string &value); 
            /**
            \param value high limit
            */
            void SetHighLimit(int32_t group, int32_t row, int32_t limitSet, const std::string &value); 
            /**
            \param bin bin to execute
            */
            void SetBin(int32_t group, int32_t row, int32_t limitSet, const LTXC::UBI::UBIBin &bin); 
            /**
            \param limitSet limit set index in the row
            */
            void ClearBin(int32_t group, int32_t row, int32_t limitSet); 
            /**
            \param row row number in the group
            */
            void InsertRow(int32_t group, int32_t row); 
            /**
            \param row row number in the group
            */
            void DeleteRow(int32_t group, int32_t row); 
            /**
            Column operations
            */
            void AddLimitSet(); 
            void AddQALimitSet(); 
            void AddSkippingCol(); 
            void AddSamplingCols(); 
            /**
            FileHeader
            */
            void SetFileHeaderName(const std::string &name); 
            void SetFileHeaderFileType(const std::string &type); 
            void SetFileHeaderRevision(const std::string &revision); 
            void SetFileHeaderDate(const std::string &date); 
            void SetFileHeaderComment(const std::string &comment); 
            void SetFileHeaderQAEnable(bool enable); 
            void SetFileHeaderQAStartAfter(int32_t num); 
            void SetFileHeaderQAInterval(int32_t num); 
            void SetFileHeaderQAStopAfter(int32_t num); 
            void SetFileHeaderQARetestCount(int32_t num); 
            void SetFileHeaderQAKeepProductionPassBin(bool keep); 
            void SetFileHeaderQALimitsRequired(bool required); 
            void SetFileHeaderDowngradingEnable(bool enable); 
            void SetFileHeaderSkippingEnable(bool enable); 
            void SetFileHeaderSamplingEnable(bool enable); 
            void SetFileHeaderBinPriority(LTXC::UBI::LimitBinPriority priority); 
            void SetFileHeaderQASubFlow(const LTXC::UBI::UBISubFlow &subflow); 
            void ClearFileHeaderQASubFlow(); 
            void SetFileHeaderQABin(const LTXC::UBI::UBIBin &bin); 
            void ClearFileHeaderQABin(); 
            void SetFileHeaderQASampleBin(const LTXC::UBI::UBIBin &bin); 
            void ClearFileHeaderQASampleBin(); 
        };

        /**
        This interface provides methods to access the limit table data.
        */
        class UBILimitTableServant : virtual public UBIBaseSymbolServant
        {
        public:
            UBILimitTableServant();
            virtual ~UBILimitTableServant();

            static const uint32_t uipcClassId = 2012142967U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            \return limit table data
            */
            virtual LTXC::UBI::AllLimitTableData GetData(LTXC::UBI::GetDataContext &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            CSV File
            */
            virtual void SetCSVFile(std::string &&/* file*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void LoadCSVFile() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SaveCSVFile(std::string &&/* file*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param name name of the group
            */
            virtual void SetGroupName(int32_t /* group*/ , std::string &&/* name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param name name of the group
            */
            virtual void InsertGroup(int32_t /* group*/ , std::string &&/* name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param group group index to delete
            */
            virtual void DeleteGroup(int32_t /* group*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param name group name
            */
            virtual void StartNewGroup(int32_t /* group*/ , int32_t /* row*/ , std::string &&/* name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param testNum test unumber
            */
            virtual void SetTestNumber(int32_t /* group*/ , int32_t /* row*/ , int32_t /* testNum*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param name limit struct name
            */
            virtual void SetName(int32_t /* group*/ , int32_t /* row*/ , std::string &&/* name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param units value units
            */
            virtual void SetUnits(int32_t /* group*/ , int32_t /* row*/ , std::string &&/* units*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param text datalog text
            */
            virtual void SetDlogText(int32_t /* group*/ , int32_t /* row*/ , std::string &&/* text*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param incBy increment type the array
            */
            virtual void SetIncrementBy(int32_t /* group*/ , int32_t /* row*/ , LTXC::UBI::LimitIncrementType /* incBy*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param arrayEnd mark the end of the array
            */
            virtual void SetArrayEnd(int32_t /* group*/ , int32_t /* row*/ , bool /* arrayEnd*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param value result value used in simulation
            */
            virtual void SetSimValue(int32_t /* group*/ , int32_t /* row*/ , std::string &&/* value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param enable enable or disable test skipping
            */
            virtual void SetSkippingEnable(int32_t /* group*/ , int32_t /* row*/ , bool /* enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param enable enable or disable test sampling
            */
            virtual void SetSamplingEnable(int32_t /* group*/ , int32_t /* row*/ , bool /* enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param num number of device runs before test sampling begins
            */
            virtual void SetSamplingStartAfter(int32_t /* group*/ , int32_t /* row*/ , int32_t /* num*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param num sampled test run interval
            */
            virtual void SetSamplingInterval(int32_t /* group*/ , int32_t /* row*/ , int32_t /* num*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param value low limit
            */
            virtual void SetQALowLimit(int32_t /* group*/ , int32_t /* row*/ , std::string &&/* value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param value high limit
            */
            virtual void SetQAHighLimit(int32_t /* group*/ , int32_t /* row*/ , std::string &&/* value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param bin bin to execute
            */
            virtual void SetQABin(int32_t /* group*/ , int32_t /* row*/ , const LTXC::UBI::UBIBin &/* bin*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param row row number in the group
            */
            virtual void ClearQABin(int32_t /* group*/ , int32_t /* row*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param value low limit
            */
            virtual void SetLowLimit(int32_t /* group*/ , int32_t /* row*/ , int32_t /* limitSet*/ , std::string &&/* value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param value high limit
            */
            virtual void SetHighLimit(int32_t /* group*/ , int32_t /* row*/ , int32_t /* limitSet*/ , std::string &&/* value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param bin bin to execute
            */
            virtual void SetBin(int32_t /* group*/ , int32_t /* row*/ , int32_t /* limitSet*/ , const LTXC::UBI::UBIBin &/* bin*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param limitSet limit set index in the row
            */
            virtual void ClearBin(int32_t /* group*/ , int32_t /* row*/ , int32_t /* limitSet*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param row row number in the group
            */
            virtual void InsertRow(int32_t /* group*/ , int32_t /* row*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            \param row row number in the group
            */
            virtual void DeleteRow(int32_t /* group*/ , int32_t /* row*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Column operations
            */
            virtual void AddLimitSet() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void AddQALimitSet() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void AddSkippingCol() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void AddSamplingCols() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            FileHeader
            */
            virtual void SetFileHeaderName(std::string &&/* name*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderFileType(std::string &&/* type*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderRevision(std::string &&/* revision*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderDate(std::string &&/* date*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderComment(std::string &&/* comment*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderQAEnable(bool /* enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderQAStartAfter(int32_t /* num*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderQAInterval(int32_t /* num*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderQAStopAfter(int32_t /* num*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderQARetestCount(int32_t /* num*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderQAKeepProductionPassBin(bool /* keep*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderQALimitsRequired(bool /* required*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderDowngradingEnable(bool /* enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderSkippingEnable(bool /* enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderSamplingEnable(bool /* enable*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderBinPriority(LTXC::UBI::LimitBinPriority /* priority*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderQASubFlow(const LTXC::UBI::UBISubFlow &/* subflow*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void ClearFileHeaderQASubFlow() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderQABin(const LTXC::UBI::UBIBin &/* bin*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void ClearFileHeaderQABin() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFileHeaderQASampleBin(const LTXC::UBI::UBIBin &/* bin*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void ClearFileHeaderQASampleBin() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBILimitTableServant(const UBILimitTableServant &) = delete;
            UBILimitTableServant &operator=(const UBILimitTableServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitIncrementType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitIncrementType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::LimitIncrementType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::LimitIncrementType";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "NO_INC", "INC_BY_TESTNUM", "INC_BY_LIMITSTRUCT", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitColumnType arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitColumnType &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::LimitColumnType> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::LimitColumnType";
            static const size_t numElements = 17;
            static constexpr const char * names[17] = { "TESTNUM", "NAME", "LOWLIMIT", "HIGHLIMIT", "BIN", "UNITS", "DLOGTEXT", "SIMVALUE", "INCREMENTBY", "ARRAYEND", "QA_LOWLIMIT", "QA_HIGHLIMIT", "QA_BIN", "SKIP_ENABLE", "SAMPLE_ENABLE", "SAMPLE_STARTAFTER", "SAMPLE_INTERVAL", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitBinPriority arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitBinPriority &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::LimitBinPriority> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::LimitBinPriority";
            static const size_t numElements = 3;
            static constexpr const char * names[3] = { "SOFT_BIN", "EXECUTION_ORDER", "UNDEFINED", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::LimitFileHeader &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitFileHeader &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::LimitFileHeader> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::LimitFileHeader";
            static const size_t numElements = 19;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::LimitFileHeader & obj, Func && func)
            {
                func("Name", obj.Name);
                func("FileType", obj.FileType);
                func("Revision", obj.Revision);
                func("Date", obj.Date);
                func("Comment", obj.Comment);
                func("QAEnable", obj.QAEnable);
                func("QASubFlow", obj.QASubFlow);
                func("QABin", obj.QABin);
                func("QASampleBin", obj.QASampleBin);
                func("QAStartAfter", obj.QAStartAfter);
                func("QAInterval", obj.QAInterval);
                func("QAStopAfter", obj.QAStopAfter);
                func("QARetestCount", obj.QARetestCount);
                func("QAKeepProductionPassBin", obj.QAKeepProductionPassBin);
                func("QALimitsRequired", obj.QALimitsRequired);
                func("DowngradingEnable", obj.DowngradingEnable);
                func("SkippingEnable", obj.SkippingEnable);
                func("SamplingEnable", obj.SamplingEnable);
                func("BinPriority", obj.BinPriority);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::LimitColumn &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitColumn &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::LimitColumn> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::LimitColumn";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::LimitColumn & obj, Func && func)
            {
                func("Type", obj.Type);
                func("LimitSetId", obj.LimitSetId);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::LimitSet &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitSet &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::LimitSet> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::LimitSet";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::LimitSet & obj, Func && func)
            {
                func("LowLimit", obj.LowLimit);
                func("HighLimit", obj.HighLimit);
                func("Bin", obj.Bin);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::LimitStruct &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitStruct &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::LimitStruct> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::LimitStruct";
            static const size_t numElements = 13;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::LimitStruct & obj, Func && func)
            {
                func("TestNumber", obj.TestNumber);
                func("Name", obj.Name);
                func("Units", obj.Units);
                func("DlogText", obj.DlogText);
                func("IncrementBy", obj.IncrementBy);
                func("ArrayEnd", obj.ArrayEnd);
                func("SimValue", obj.SimValue);
                func("LimitSets", obj.LimitSets);
                func("QALimitSet", obj.QALimitSet);
                func("SkippingEnable", obj.SkippingEnable);
                func("SamplingEnable", obj.SamplingEnable);
                func("SamplingStartAfter", obj.SamplingStartAfter);
                func("SamplingInterval", obj.SamplingInterval);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::LimitGroup &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::LimitGroup &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::LimitGroup> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::LimitGroup";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::LimitGroup & obj, Func && func)
            {
                func("Name", obj.Name);
                func("Limits", obj.Limits);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllLimitTableData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllLimitTableData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllLimitTableData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllLimitTableData";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllLimitTableData & obj, Func && func)
            {
                func("CSVFile", obj.CSVFile);
                func("Groups", obj.Groups);
                func("Columns", obj.Columns);
                func("FileHeader", obj.FileHeader);
                func("LimitDefault", obj.LimitDefault);
            }
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::UBILimitTable> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBILimitTable";
            static const size_t numElements = 55;
            static constexpr const char * names[55] = { "GetData", "SetCSVFile", "LoadCSVFile", "SaveCSVFile", "SetGroupName", "InsertGroup", "DeleteGroup", "StartNewGroup", "SetTestNumber", "SetName", "SetUnits", "SetDlogText", "SetIncrementBy", "SetArrayEnd", "SetSimValue", "SetSkippingEnable", "SetSamplingEnable", "SetSamplingStartAfter", "SetSamplingInterval", "SetQALowLimit", "SetQAHighLimit", "SetQABin", "ClearQABin", "SetLowLimit", "SetHighLimit", "SetBin", "ClearBin", "InsertRow", "DeleteRow", "AddLimitSet", "AddQALimitSet", "AddSkippingCol", "AddSamplingCols", "SetFileHeaderName", "SetFileHeaderFileType", "SetFileHeaderRevision", "SetFileHeaderDate", "SetFileHeaderComment", "SetFileHeaderQAEnable", "SetFileHeaderQAStartAfter", "SetFileHeaderQAInterval", "SetFileHeaderQAStopAfter", "SetFileHeaderQARetestCount", "SetFileHeaderQAKeepProductionPassBin", "SetFileHeaderQALimitsRequired", "SetFileHeaderDowngradingEnable", "SetFileHeaderSkippingEnable", "SetFileHeaderSamplingEnable", "SetFileHeaderBinPriority", "SetFileHeaderQASubFlow", "ClearFileHeaderQASubFlow", "SetFileHeaderQABin", "ClearFileHeaderQABin", "SetFileHeaderQASampleBin", "ClearFileHeaderQASampleBin", };
        };
    }
}
#endif

