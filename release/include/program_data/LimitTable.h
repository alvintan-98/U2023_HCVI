#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "Expression.h"
#include "References.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class LimitTable_GuardBandOption
    {
        Off,        // GuardBands are not present in LimitTable
        NotApplied, // GuardBands are present in LimitTable, but not to be used
        Applied,    // GuardBands are present in LimitTable and are used; GUI will show them applied
    };
    template <>
    LimitTable_GuardBandOption from_string<LimitTable_GuardBandOption>(const std::string& label);
    std::string                to_string(LimitTable_GuardBandOption);
    std::ostream&              operator<<(std::ostream&, LimitTable_GuardBandOption);
    template <>
    std::map<std::string, LimitTable_GuardBandOption> getMap<LimitTable_GuardBandOption>();

    enum class LimitTable_BinPriority
    {
        SoftBin,        // Lower SoftBin cannot be applied to a site already binned to a higher SoftBin
        ExecutionOrder, // Last Pass Bin is the final result Pass Bin
    };
    template <>
    LimitTable_BinPriority from_string<LimitTable_BinPriority>(const std::string& label);
    std::string            to_string(LimitTable_BinPriority);
    std::ostream&          operator<<(std::ostream&, LimitTable_BinPriority);
    template <>
    std::map<std::string, LimitTable_BinPriority> getMap<LimitTable_BinPriority>();

    enum class LimitTable_Increment
    {
        None,        // Each Pin tested using M1D-Array data uses same Test Number
        TestNumber,  // Each Pin tested using M1D-Array data increments Test Number
        LimitStruct, // Each M1D-Array element uses a new LimitStruct. Only for use with DLOG.ArrayLS()
    };
    template <>
    LimitTable_Increment from_string<LimitTable_Increment>(const std::string& label);
    std::string          to_string(LimitTable_Increment);
    std::ostream&        operator<<(std::ostream&, LimitTable_Increment);
    template <>
    std::map<std::string, LimitTable_Increment> getMap<LimitTable_Increment>();

    class LimitTable_FileHeader
    {
    public:
        Field<std::string>            name;                    // User header file name
        Field<std::string>            limitType;               // User limit file type
        Field<std::string>            revision;                // User limit file revision
        Field<std::string>            date;                    // User limit file date
        Field<std::string>            comment;                 // User limit file comments
        Field<bool>                   qaEnable;                // True to enable QA
        Field<SubFlow_Reference>      qaSubFlow;               // SubFlow to execute for Inline QA
        Field<Bin_Reference>          qaBin;                   // Bin used as the default QA Fail bin
        Field<Bin_Reference>          qaSampleBin;             // If specified, only Sites binned to this Pass Bin will be used for Inline QA
        Field<int>                    qaStartAfter;            // Begin Inline QA only after this many devices in the lot Pass
        Field<int>                    qaInterval;              // Execute Inline QA again after this many Passes since last QA
        Field<int>                    qaStopAfter;             // Stop Inline QA after this many devices have been run through QA
        Field<int>                    qaRetestCount;           // If QA fails, retry QA this many times. QA runs: OnInitFlow->QASubFlow->OnPowerDown
        Field<bool>                   qaKeepProductionPassBin; // If QA passes, true to keep Production Pass Bin as final Bin; false to use QA Pass Bin as final Bin
        Field<bool>                   qaLimitsRequired;        // True to have inline QA use QA limits and Error if both QA high and low limits are missing
        Field<bool>                   qaSampleAllSites;        // True to perform QA on all Pass sites; false randomly chooses one
        Field<bool>                   downgradingEnable;       // True to enable downgrade binning; false to only allow one limit set per test
        Field<bool>                   skippingEnable;          // True to enable test skipping
        Field<bool>                   samplingEnable;          // True to enable test sampling
        Field<bool>                   improvedScaling;         // True to improve unit scaling
        Field<LimitTable_BinPriority> binPriority;             // Set the Pass bin priority setting

        LimitTable_FileHeader();
        LimitTable_FileHeader(LimitTable_FileHeader const& other) = default;
        LimitTable_FileHeader& operator=(LimitTable_FileHeader const& other) = default;
        virtual ~LimitTable_FileHeader();

        virtual bool operator==(LimitTable_FileHeader const& rhs) const;
        virtual bool operator!=(LimitTable_FileHeader const& rhs) const;
        virtual bool operator<(LimitTable_FileHeader const& rhs) const;

        virtual void         initialize();                                            // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, LimitTable_FileHeader const&); // ostream operator
    };

    class LimitTable_LimitSet
    {
    public:
        Field<Expression>    lowLimit;  // Low limit
        Field<Expression>    highLimit; // High limit
        Field<Bin_Reference> bin;       // Bin to execute if test value falls outside limits

        LimitTable_LimitSet();
        LimitTable_LimitSet(LimitTable_LimitSet const& other) = default;
        LimitTable_LimitSet& operator=(LimitTable_LimitSet const& other) = default;
        virtual ~LimitTable_LimitSet();

        virtual bool operator==(LimitTable_LimitSet const& rhs) const;
        virtual bool operator!=(LimitTable_LimitSet const& rhs) const;
        virtual bool operator<(LimitTable_LimitSet const& rhs) const;

        virtual void         initialize();                                          // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, LimitTable_LimitSet const&); // ostream operator
    };

    class LimitTable_LimitStruct
    {
    public:
        Field<int>                              testNumber;       // Test number
        Field<std::string>                      name;             // Test name
        Field<Expression>                       simValue;         // Simulation value
        Field<std::string>                      units;            // Units
        Field<std::string>                      datalogText;      // Descriptive text for datalog purposes
        Field<LimitTable_Increment>             increment;        // Limit increment type
        Field<bool>                             arrayEnd;         // True if this LimitStruct is the end of a Limit array
        std::vector<Field<LimitTable_LimitSet>> limitSets;        // List of limit information (list for possible downgrading)
        Field<LimitTable_LimitSet>              qaLimitSet;       // QA limits
        Field<bool>                             skipEnable;       // True to allow this test to be skipped based on other global conditions and Production control
        Field<bool>                             sampleEnable;     // True to allow this test to be sampled occassionally based on other global conditions and Production control
        Field<int>                              sampleStartAfter; // Minimum number of Passing devices before this test may be sampled
        Field<int>                              sampleInterval;   // Number of Passing devices that must occur after last sample of this test before it is sampled again
        Field<BaseObject_Privacy>               privacy;          // Controls whether data is visible in a secure program.
        std::vector<Field<double>>              lowGuardband;     // Only for csv file
        std::vector<Field<double>>              highGuardband;    // Only for csv file

        LimitTable_LimitStruct();
        LimitTable_LimitStruct(LimitTable_LimitStruct const& other) = default;
        LimitTable_LimitStruct& operator=(LimitTable_LimitStruct const& other) = default;
        virtual ~LimitTable_LimitStruct();

        virtual bool operator==(LimitTable_LimitStruct const& rhs) const;
        virtual bool operator!=(LimitTable_LimitStruct const& rhs) const;
        virtual bool operator<(LimitTable_LimitStruct const& rhs) const;

        virtual void         initialize();                                             // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, LimitTable_LimitStruct const&); // ostream operator
    };

    class LimitTable_Group
    {
    public:
        Field<std::string>                         name;   // Name of group
        std::vector<Field<LimitTable_LimitStruct>> limits; // List of LimitStructs in the group

        LimitTable_Group();
        LimitTable_Group(LimitTable_Group const& other) = default;
        LimitTable_Group& operator=(LimitTable_Group const& other) = default;
        virtual ~LimitTable_Group();

        virtual bool operator==(LimitTable_Group const& rhs) const;
        virtual bool operator!=(LimitTable_Group const& rhs) const;
        virtual bool operator<(LimitTable_Group const& rhs) const;

        virtual void         initialize();                                       // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, LimitTable_Group const&); // ostream operator
    };

    class LimitTable : public BaseObject
    {
    public:
        Field<std::string>                         csvFileStr;      // String-based path to CSV-file if one is used for LimitTable. Relative paths are relative to file containing LimitTable object
        Field<Expression>                          csvFile;         // Expression-based path to CSV-file if one is used for LimitTable. Relative paths are relative to file containing LimitTable object
        Field<LimitTable_GuardBandOption>          guardBandOption; // How to handle guardbands in this LimitTable
        Field<LimitTable_LimitStruct>              limitDefault;    // Default limit struct data used when adding new rows inside Unison
        Field<LimitTable_FileHeader>               fileHeader;      // LimitTable header information
        std::vector<Field<LimitTable_Group>>       groups;          // List of LimitStruct groups used to partition the table into segments
        std::vector<Field<LimitTable_LimitStruct>> noGroupLimits;   // List of LimitStructs that are not grouped
        std::vector<Field<std::string>>            csvColumns;

        LimitTable();
        LimitTable(LimitTable const& other) = default;
        LimitTable& operator=(LimitTable const& other) = default;
        virtual ~LimitTable();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                   // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, LimitTable const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
