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
namespace LTXC
{
    namespace UBI
    {
        enum class PS_CELL_STATUS
        {
            PS_CELL_VIRGIN,
            PS_CELL_USER_DEFINED,
            PS_CELL_NONHOMOGENEOUS,
            PS_CELL_NONEDITABLE,
            PS_CELL_ERROR,
            PS_CELL_MATCH,
            PS_CELL_NO_STATUS
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(PS_CELL_STATUS lh,PS_CELL_STATUS rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        /**
        PinModes
        */
        enum class PMODE_COL_TYPE
        {
            PS_PM_HASH_NAME,
            PS_PM_BUSPIN,
            PS_PM_DRIVE,
            PS_PM_COMPARE,
            PS_PM_TERMINATION,
            PS_PM_MUX,
            PS_PM_DIFF,
            PS_PM_CLK_SOURCE,
            PS_PM_SS_CLK_PIN,
            PS_PM_INSTR_MODE,
            PS_PM_DEFAULT_DRV_FORMAT,
            PS_PM_DEFAULT_CMP_FORMAT,
            PS_PM_IOTYPE
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(PMODE_COL_TYPE lh,PMODE_COL_TYPE rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        /**
        attern Burst
        */
        enum class PS_BURST_ACTION
        {
            PS_ACTION_NOACTION,
            PS_ACTION_ENTER,
            PS_ACTION_EXIT,
            PS_ACTION_ENTER_EXIT,
            PS_ACTION_CONTINUE,
            PS_ACTION_REFERENCE,
            PS_ACTION_ERROR
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(PS_BURST_ACTION lh,PS_BURST_ACTION rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct PinModesCell
        {
            LTXC::UBI::ExpressionValue CellExpr;
            int32_t CellStatus;

            PinModesCell();
            PinModesCell(const PinModesCell&);
            PinModesCell(const LTXC::UBI::ExpressionValue &CellExpr, int32_t CellStatus);
            PinModesCell& operator=(const PinModesCell&);
        };

        struct PinModesInstrModes
        {
            std::string Instrument;
            std::string Field;
            std::string Value;
            std::vector<std::string> InstrModesValOptions;

            PinModesInstrModes();
            PinModesInstrModes(const PinModesInstrModes&);
            PinModesInstrModes(const std::string &Instrument, const std::string &Field, const std::string &Value, const std::vector<std::string> &InstrModesValOptions);
            PinModesInstrModes& operator=(const PinModesInstrModes&);
        };

        struct PinModesRow
        {
            std::vector<LTXC::UBI::PinModesCell> Cells;
            /**
            InstrModes
            */
            std::vector<LTXC::UBI::PinModesInstrModes> InstrModes;
            int32_t MainRowIndx;
            int32_t SubRowIndx;

            PinModesRow();
            PinModesRow(const PinModesRow&);
            PinModesRow(const std::vector<LTXC::UBI::PinModesCell> &Cells, const std::vector<LTXC::UBI::PinModesInstrModes> &InstrModes, int32_t MainRowIndx, int32_t SubRowIndx);
            PinModesRow& operator=(const PinModesRow&);
        };

        struct AllPinModesData : public BaseDataType
        {
            std::vector<LTXC::UBI::PinModesRow> Rows;

            AllPinModesData();
            AllPinModesData(const AllPinModesData&);
            AllPinModesData(const std::vector<LTXC::UBI::PinModesRow> &Rows);
            AllPinModesData& operator=(const AllPinModesData&);
        };

        /**
        Timing
        */
        enum class TIMING_COL_TYPE
        {
            CLOCK_USER_VALUE_COL,
            CLOCK_ACTUAL_COL,
            CLOCK_ERROR_COL,
            CLOCK_NAME_COL
        };
        #if !defined(_MSC_VER) || _MSC_VER > 1900
        inline bool operator<(TIMING_COL_TYPE lh,TIMING_COL_TYPE rh)
        {
            return static_cast<size_t>(lh) < static_cast<size_t>(rh);
        }
        #endif

        struct WfRefSubRowData
        {
            bool Primary;
            LTXC::UBI::ExpressionValue UserValue;
            LTXC::UBI::ExpressionValue Actual;
            LTXC::UBI::ExpressionValue Error;
            std::string WaveformTableName;

            WfRefSubRowData();
            WfRefSubRowData(const WfRefSubRowData&);
            WfRefSubRowData(bool Primary, const LTXC::UBI::ExpressionValue &UserValue, const LTXC::UBI::ExpressionValue &Actual, const LTXC::UBI::ExpressionValue &Error, const std::string &WaveformTableName);
            WfRefSubRowData& operator=(const WfRefSubRowData&);
        };

        struct WaveformRefRowData
        {
            std::string WaveformRef;
            std::vector<LTXC::UBI::WfRefSubRowData> Rows;
            std::vector<std::string> WFRefTables;

            WaveformRefRowData();
            WaveformRefRowData(const WaveformRefRowData&);
            WaveformRefRowData(const std::string &WaveformRef, const std::vector<LTXC::UBI::WfRefSubRowData> &Rows, const std::vector<std::string> &WFRefTables);
            WaveformRefRowData& operator=(const WaveformRefRowData&);
        };

        struct AllWaveformRefData
        {
            std::vector<LTXC::UBI::WaveformRefRowData> Rows;
            int32_t MaxWFTables; ///< max count of wftables in row

            AllWaveformRefData();
            AllWaveformRefData(const AllWaveformRefData&);
            AllWaveformRefData(const std::vector<LTXC::UBI::WaveformRefRowData> &Rows, int32_t MaxWFTables);
            AllWaveformRefData& operator=(const AllWaveformRefData&);
        };

        struct InstrumentPinsRow
        {
            LTXC::UBI::ExpressionValue Pins;
            bool Primary;
            LTXC::UBI::ExpressionValue UserValue;
            LTXC::UBI::ExpressionValue Actual;
            LTXC::UBI::ExpressionValue Error;

            InstrumentPinsRow();
            InstrumentPinsRow(const InstrumentPinsRow&);
            InstrumentPinsRow(const LTXC::UBI::ExpressionValue &Pins, bool Primary, const LTXC::UBI::ExpressionValue &UserValue, const LTXC::UBI::ExpressionValue &Actual, const LTXC::UBI::ExpressionValue &Error);
            InstrumentPinsRow& operator=(const InstrumentPinsRow&);
        };

        struct AllInstrumentPinsData
        {
            std::vector<LTXC::UBI::InstrumentPinsRow> Rows;

            AllInstrumentPinsData();
            AllInstrumentPinsData(const AllInstrumentPinsData&);
            AllInstrumentPinsData(const std::vector<LTXC::UBI::InstrumentPinsRow> &Rows);
            AllInstrumentPinsData& operator=(const AllInstrumentPinsData&);
        };

        struct SyncNameRow
        {
            std::string SyncName;
            bool Primary;
            LTXC::UBI::ExpressionValue UserValue;
            LTXC::UBI::ExpressionValue Actual;
            LTXC::UBI::ExpressionValue Error;

            SyncNameRow();
            SyncNameRow(const SyncNameRow&);
            SyncNameRow(const std::string &SyncName, bool Primary, const LTXC::UBI::ExpressionValue &UserValue, const LTXC::UBI::ExpressionValue &Actual, const LTXC::UBI::ExpressionValue &Error);
            SyncNameRow& operator=(const SyncNameRow&);
        };

        struct AllSyncNameData
        {
            std::vector<LTXC::UBI::SyncNameRow> Rows;

            AllSyncNameData();
            AllSyncNameData(const AllSyncNameData&);
            AllSyncNameData(const std::vector<LTXC::UBI::SyncNameRow> &Rows);
            AllSyncNameData& operator=(const AllSyncNameData&);
        };

        struct AllTimingData
        {
            bool AutoComputeBase;
            bool Period;
            LTXC::UBI::AllWaveformRefData WFRefData;
            LTXC::UBI::AllInstrumentPinsData InstrPinsData;
            LTXC::UBI::AllSyncNameData SyncNameData;

            AllTimingData();
            AllTimingData(const AllTimingData&);
            AllTimingData(bool AutoComputeBase, bool Period, const LTXC::UBI::AllWaveformRefData &WFRefData, const LTXC::UBI::AllInstrumentPinsData &InstrPinsData, const LTXC::UBI::AllSyncNameData &SyncNameData);
            AllTimingData& operator=(const AllTimingData&);
        };

        struct BurstCellInfo
        {
            bool Readonly;
            bool Error;
            std::string Value;
            LTXC::UBI::ExpressionValue ExpValue;

            BurstCellInfo();
            BurstCellInfo(const BurstCellInfo&);
            BurstCellInfo(bool Readonly, bool Error, const std::string &Value, const LTXC::UBI::ExpressionValue &ExpValue);
            BurstCellInfo& operator=(const BurstCellInfo&);
        };

        /**
        Pattern Burst
        */
        struct BurstDataRow
        {
            std::string RowName;
            std::string StatusMessage;
            LTXC::UBI::BurstCellInfo PatternName;
            LTXC::UBI::BurstCellInfo Action;
            LTXC::UBI::BurstCellInfo RowExec;
            LTXC::UBI::BurstCellInfo StartLabel;
            LTXC::UBI::BurstCellInfo EndLabel;
            LTXC::UBI::PS_BURST_ACTION Grafic;
            std::vector<std::string> LebelsList;

            BurstDataRow();
            BurstDataRow(const BurstDataRow&);
            BurstDataRow(const std::string &RowName, const std::string &StatusMessage, const LTXC::UBI::BurstCellInfo &PatternName, const LTXC::UBI::BurstCellInfo &Action, const LTXC::UBI::BurstCellInfo &RowExec, const LTXC::UBI::BurstCellInfo &StartLabel, const LTXC::UBI::BurstCellInfo &EndLabel, LTXC::UBI::PS_BURST_ACTION Grafic, const std::vector<std::string> &LebelsList);
            BurstDataRow& operator=(const BurstDataRow&);
        };

        struct ExecModiffiersData
        {
            int32_t ExecRows;
            LTXC::UBI::ExpressionValue IgnorCount;
            LTXC::UBI::ExpressionValue SingleRowExec;
            LTXC::UBI::ExpressionValue StopCount;

            ExecModiffiersData();
            ExecModiffiersData(const ExecModiffiersData&);
            ExecModiffiersData(int32_t ExecRows, const LTXC::UBI::ExpressionValue &IgnorCount, const LTXC::UBI::ExpressionValue &SingleRowExec, const LTXC::UBI::ExpressionValue &StopCount);
            ExecModiffiersData& operator=(const ExecModiffiersData&);
        };

        struct BurstData
        {
            std::string Name;
            bool Inherited;
            std::vector<LTXC::UBI::BurstDataRow> BurstRows;
            LTXC::UBI::ExecModiffiersData ExecModif;

            BurstData();
            BurstData(const BurstData&);
            BurstData(const std::string &Name, bool Inherited, const std::vector<LTXC::UBI::BurstDataRow> &BurstRows, const LTXC::UBI::ExecModiffiersData &ExecModif);
            BurstData& operator=(const BurstData&);
        };

        struct AllBurstData
        {
            std::vector<LTXC::UBI::BurstData> Data;

            AllBurstData();
            AllBurstData(const AllBurstData&);
            AllBurstData(const std::vector<LTXC::UBI::BurstData> &Data);
            AllBurstData& operator=(const AllBurstData&);
        };

        struct PatternBurstListRow
        {
            std::string BurstName;
            bool PerSiteExecute;
            bool IsInherited;

            PatternBurstListRow();
            PatternBurstListRow(const PatternBurstListRow&);
            PatternBurstListRow(const std::string &BurstName, bool PerSiteExecute, bool IsInherited);
            PatternBurstListRow& operator=(const PatternBurstListRow&);
        };

        struct AllPatternBurstListData
        {
            std::vector<LTXC::UBI::PatternBurstListRow> Rows;
            std::vector<std::string> NamespaceBursts;

            AllPatternBurstListData();
            AllPatternBurstListData(const AllPatternBurstListData&);
            AllPatternBurstListData(const std::vector<LTXC::UBI::PatternBurstListRow> &Rows, const std::vector<std::string> &NamespaceBursts);
            AllPatternBurstListData& operator=(const AllPatternBurstListData&);
        };

        struct AllPatternSetupData
        {
            std::vector<std::string> PatternsList;
            LTXC::UBI::AllPinModesData PinModes;
            LTXC::UBI::AllTimingData Timing;
            LTXC::UBI::AllBurstData Burst;
            LTXC::UBI::AllPatternBurstListData PatternBurstList;

            AllPatternSetupData();
            AllPatternSetupData(const AllPatternSetupData&);
            AllPatternSetupData(const std::vector<std::string> &PatternsList, const LTXC::UBI::AllPinModesData &PinModes, const LTXC::UBI::AllTimingData &Timing, const LTXC::UBI::AllBurstData &Burst, const LTXC::UBI::AllPatternBurstListData &PatternBurstList);
            AllPatternSetupData& operator=(const AllPatternSetupData&);
        };

        class UBIPatternSetup : public UBIBaseSymbol
        {
        public:
            UBIPatternSetup();
            UBIPatternSetup(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBIPatternSetup(const LTXC::Uipc::Object &obj);
            UBIPatternSetup &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBIPatternSetup();

            static const uint32_t uipcClassId = 4293529287U;

            /**
            AllPatternSetupData GetData(in GetDataContext context);
            */
            LTXC::UBI::AllPinModesData GetPinModes(const LTXC::UBI::GetDataContext &context); 
            /**
            return Headers
            */
            std::vector<std::string> GetPinModesColumns(); 
            /**
            return Combo selections
            */
            std::vector<std::string> GetPinModesSelections(LTXC::UBI::PMODE_COL_TYPE colType); 
            /**
            // PinModes
            */
            void SetPinModesRowCell(int32_t mainRow, int32_t subRow, LTXC::UBI::PMODE_COL_TYPE colType, const std::string &value); 
            void InsertPinModesRow(int32_t row, const std::string &pinName); 
            void DeletePinModesRow(int32_t row); 
            void PinModesDeepPaste(int32_t mainRow, const std::string &pinName, const std::vector<std::string> &values); 
        };

        class UBIPatternSetupServant : virtual public UBIBaseSymbolServant
        {
        public:
            UBIPatternSetupServant();
            virtual ~UBIPatternSetupServant();

            static const uint32_t uipcClassId = 4293529287U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            AllPatternSetupData GetData(in GetDataContext context);
            */
            virtual LTXC::UBI::AllPinModesData GetPinModes(LTXC::UBI::GetDataContext &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            return Headers
            */
            virtual std::vector<std::string> GetPinModesColumns() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            return Combo selections
            */
            virtual std::vector<std::string> GetPinModesSelections(LTXC::UBI::PMODE_COL_TYPE /* colType*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            // PinModes
            */
            virtual void SetPinModesRowCell(int32_t /* mainRow*/ , int32_t /* subRow*/ , LTXC::UBI::PMODE_COL_TYPE /* colType*/ , std::string &&/* value*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void InsertPinModesRow(int32_t /* row*/ , std::string &&/* pinName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void DeletePinModesRow(int32_t /* row*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void PinModesDeepPaste(int32_t /* mainRow*/ , std::string &&/* pinName*/ , std::vector<std::string> &&/* values*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBIPatternSetupServant(const UBIPatternSetupServant &) = delete;
            UBIPatternSetupServant &operator=(const UBIPatternSetupServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PS_CELL_STATUS arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PS_CELL_STATUS &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::PS_CELL_STATUS> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::PS_CELL_STATUS";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "PS_CELL_VIRGIN", "PS_CELL_USER_DEFINED", "PS_CELL_NONHOMOGENEOUS", "PS_CELL_NONEDITABLE", "PS_CELL_ERROR", "PS_CELL_MATCH", "PS_CELL_NO_STATUS", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PMODE_COL_TYPE arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PMODE_COL_TYPE &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::PMODE_COL_TYPE> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::PMODE_COL_TYPE";
            static const size_t numElements = 13;
            static constexpr const char * names[13] = { "PS_PM_HASH_NAME", "PS_PM_BUSPIN", "PS_PM_DRIVE", "PS_PM_COMPARE", "PS_PM_TERMINATION", "PS_PM_MUX", "PS_PM_DIFF", "PS_PM_CLK_SOURCE", "PS_PM_SS_CLK_PIN", "PS_PM_INSTR_MODE", "PS_PM_DEFAULT_DRV_FORMAT", "PS_PM_DEFAULT_CMP_FORMAT", "PS_PM_IOTYPE", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PS_BURST_ACTION arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::PS_BURST_ACTION &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::PS_BURST_ACTION> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::PS_BURST_ACTION";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "PS_ACTION_NOACTION", "PS_ACTION_ENTER", "PS_ACTION_EXIT", "PS_ACTION_ENTER_EXIT", "PS_ACTION_CONTINUE", "PS_ACTION_REFERENCE", "PS_ACTION_ERROR", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::PinModesCell &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::PinModesCell &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::PinModesCell> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::PinModesCell";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::PinModesCell & obj, Func && func)
            {
                func("CellExpr", obj.CellExpr);
                func("CellStatus", obj.CellStatus);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::PinModesInstrModes &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::PinModesInstrModes &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::PinModesInstrModes> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::PinModesInstrModes";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::PinModesInstrModes & obj, Func && func)
            {
                func("Instrument", obj.Instrument);
                func("Field", obj.Field);
                func("Value", obj.Value);
                func("InstrModesValOptions", obj.InstrModesValOptions);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::PinModesRow &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::PinModesRow &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::PinModesRow> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::PinModesRow";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::PinModesRow & obj, Func && func)
            {
                func("Cells", obj.Cells);
                func("InstrModes", obj.InstrModes);
                func("MainRowIndx", obj.MainRowIndx);
                func("SubRowIndx", obj.SubRowIndx);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllPinModesData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllPinModesData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllPinModesData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllPinModesData";
            static const size_t numElements = 1;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllPinModesData & obj, Func && func)
            {
                func("Rows", obj.Rows);
            }
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::TIMING_COL_TYPE arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::TIMING_COL_TYPE &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::TIMING_COL_TYPE> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::TIMING_COL_TYPE";
            static const size_t numElements = 4;
            static constexpr const char * names[4] = { "CLOCK_USER_VALUE_COL", "CLOCK_ACTUAL_COL", "CLOCK_ERROR_COL", "CLOCK_NAME_COL", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::WfRefSubRowData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::WfRefSubRowData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::WfRefSubRowData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::WfRefSubRowData";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::WfRefSubRowData & obj, Func && func)
            {
                func("Primary", obj.Primary);
                func("UserValue", obj.UserValue);
                func("Actual", obj.Actual);
                func("Error", obj.Error);
                func("WaveformTableName", obj.WaveformTableName);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::WaveformRefRowData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::WaveformRefRowData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::WaveformRefRowData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::WaveformRefRowData";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::WaveformRefRowData & obj, Func && func)
            {
                func("WaveformRef", obj.WaveformRef);
                func("Rows", obj.Rows);
                func("WFRefTables", obj.WFRefTables);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllWaveformRefData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllWaveformRefData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllWaveformRefData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllWaveformRefData";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllWaveformRefData & obj, Func && func)
            {
                func("Rows", obj.Rows);
                func("MaxWFTables", obj.MaxWFTables);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::InstrumentPinsRow &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::InstrumentPinsRow &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::InstrumentPinsRow> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::InstrumentPinsRow";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::InstrumentPinsRow & obj, Func && func)
            {
                func("Pins", obj.Pins);
                func("Primary", obj.Primary);
                func("UserValue", obj.UserValue);
                func("Actual", obj.Actual);
                func("Error", obj.Error);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllInstrumentPinsData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllInstrumentPinsData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllInstrumentPinsData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllInstrumentPinsData";
            static const size_t numElements = 1;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllInstrumentPinsData & obj, Func && func)
            {
                func("Rows", obj.Rows);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::SyncNameRow &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::SyncNameRow &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::SyncNameRow> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::SyncNameRow";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::SyncNameRow & obj, Func && func)
            {
                func("SyncName", obj.SyncName);
                func("Primary", obj.Primary);
                func("UserValue", obj.UserValue);
                func("Actual", obj.Actual);
                func("Error", obj.Error);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllSyncNameData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllSyncNameData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllSyncNameData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllSyncNameData";
            static const size_t numElements = 1;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllSyncNameData & obj, Func && func)
            {
                func("Rows", obj.Rows);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllTimingData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllTimingData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllTimingData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllTimingData";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllTimingData & obj, Func && func)
            {
                func("AutoComputeBase", obj.AutoComputeBase);
                func("Period", obj.Period);
                func("WFRefData", obj.WFRefData);
                func("InstrPinsData", obj.InstrPinsData);
                func("SyncNameData", obj.SyncNameData);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::BurstCellInfo &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::BurstCellInfo &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::BurstCellInfo> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::BurstCellInfo";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::BurstCellInfo & obj, Func && func)
            {
                func("Readonly", obj.Readonly);
                func("Error", obj.Error);
                func("Value", obj.Value);
                func("ExpValue", obj.ExpValue);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::BurstDataRow &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::BurstDataRow &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::BurstDataRow> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::BurstDataRow";
            static const size_t numElements = 9;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::BurstDataRow & obj, Func && func)
            {
                func("RowName", obj.RowName);
                func("StatusMessage", obj.StatusMessage);
                func("PatternName", obj.PatternName);
                func("Action", obj.Action);
                func("RowExec", obj.RowExec);
                func("StartLabel", obj.StartLabel);
                func("EndLabel", obj.EndLabel);
                func("Grafic", obj.Grafic);
                func("LebelsList", obj.LebelsList);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::ExecModiffiersData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::ExecModiffiersData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::ExecModiffiersData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::ExecModiffiersData";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::ExecModiffiersData & obj, Func && func)
            {
                func("ExecRows", obj.ExecRows);
                func("IgnorCount", obj.IgnorCount);
                func("SingleRowExec", obj.SingleRowExec);
                func("StopCount", obj.StopCount);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::BurstData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::BurstData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::BurstData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::BurstData";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::BurstData & obj, Func && func)
            {
                func("Name", obj.Name);
                func("Inherited", obj.Inherited);
                func("BurstRows", obj.BurstRows);
                func("ExecModif", obj.ExecModif);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllBurstData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllBurstData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllBurstData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllBurstData";
            static const size_t numElements = 1;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllBurstData & obj, Func && func)
            {
                func("Data", obj.Data);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::PatternBurstListRow &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::PatternBurstListRow &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::PatternBurstListRow> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::PatternBurstListRow";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::PatternBurstListRow & obj, Func && func)
            {
                func("BurstName", obj.BurstName);
                func("PerSiteExecute", obj.PerSiteExecute);
                func("IsInherited", obj.IsInherited);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllPatternBurstListData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllPatternBurstListData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllPatternBurstListData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllPatternBurstListData";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllPatternBurstListData & obj, Func && func)
            {
                func("Rows", obj.Rows);
                func("NamespaceBursts", obj.NamespaceBursts);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllPatternSetupData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllPatternSetupData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllPatternSetupData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllPatternSetupData";
            static const size_t numElements = 5;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllPatternSetupData & obj, Func && func)
            {
                func("PatternsList", obj.PatternsList);
                func("PinModes", obj.PinModes);
                func("Timing", obj.Timing);
                func("Burst", obj.Burst);
                func("PatternBurstList", obj.PatternBurstList);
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
        template <> struct traits< ::LTXC::UBI::UBIPatternSetup> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBIPatternSetup";
            static const size_t numElements = 7;
            static constexpr const char * names[7] = { "GetPinModes", "GetPinModesColumns", "GetPinModesSelections", "SetPinModesRowCell", "InsertPinModesRow", "DeletePinModesRow", "PinModesDeepPaste", };
        };
    }
}
#endif

