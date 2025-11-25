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

    enum class PatternSetup_Clock
    {
        T0,
        C0,
        C1,
        C2,
        C3,
    };
    template <>
    PatternSetup_Clock from_string<PatternSetup_Clock>(const std::string& label);
    std::string        to_string(PatternSetup_Clock);
    std::ostream&      operator<<(std::ostream&, PatternSetup_Clock);
    template <>
    std::map<std::string, PatternSetup_Clock> getMap<PatternSetup_Clock>();

    class PatternSetup_InstrumentRow
    {
    public:
        Field<std::string> name;            // Row name
        Field<Expression>  pin;             // Pins
        Field<Expression>  t0;              // User A0 clock value (User Value from GUI)
        Field<bool>        t0PrimaryPeriod; // True to set this row as Primary Period, making base period calculation enforce minimal period error for this row but may cause more error for other rows/periods

        PatternSetup_InstrumentRow();
        PatternSetup_InstrumentRow(PatternSetup_InstrumentRow const& other) = default;
        PatternSetup_InstrumentRow& operator=(PatternSetup_InstrumentRow const& other) = default;
        virtual ~PatternSetup_InstrumentRow();

        virtual bool operator==(PatternSetup_InstrumentRow const& rhs) const;
        virtual bool operator!=(PatternSetup_InstrumentRow const& rhs) const;
        virtual bool operator<(PatternSetup_InstrumentRow const& rhs) const;

        virtual void         initialize();                                                 // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternSetup_InstrumentRow const&); // ostream operator
    };

    class PatternSetup_PatternBurstRow
    {
    public:
        Field<std::string> rowName;    // Row name - typically unused
        Field<Expression>  action;     // Row action (eg, Burst:Execute, Burst:Bypass, Burst:Ref)
        Field<std::string> pattern;    // Pattern name
        Field<Expression>  startLabel; // Label in pattern to start at
        Field<Expression>  endLabel;   // Label in pattern to stop at

        PatternSetup_PatternBurstRow();
        PatternSetup_PatternBurstRow(PatternSetup_PatternBurstRow const& other) = default;
        PatternSetup_PatternBurstRow& operator=(PatternSetup_PatternBurstRow const& other) = default;
        virtual ~PatternSetup_PatternBurstRow();

        virtual bool operator==(PatternSetup_PatternBurstRow const& rhs) const;
        virtual bool operator!=(PatternSetup_PatternBurstRow const& rhs) const;
        virtual bool operator<(PatternSetup_PatternBurstRow const& rhs) const;

        virtual void         initialize();                                                   // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternSetup_PatternBurstRow const&); // ostream operator
    };

    class PatternSetup_PatternListSubRow
    {
    public:
        Field<std::string> file;      // Pattern file name
        Field<std::string> path;      // Pattern source file path
        Field<std::string> cachePath; // Pattern binary file path

        PatternSetup_PatternListSubRow();
        PatternSetup_PatternListSubRow(PatternSetup_PatternListSubRow const& other) = default;
        PatternSetup_PatternListSubRow& operator=(PatternSetup_PatternListSubRow const& other) = default;
        virtual ~PatternSetup_PatternListSubRow();

        virtual bool operator==(PatternSetup_PatternListSubRow const& rhs) const;
        virtual bool operator!=(PatternSetup_PatternListSubRow const& rhs) const;
        virtual bool operator<(PatternSetup_PatternListSubRow const& rhs) const;

        virtual void         initialize();                                                     // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternSetup_PatternListSubRow const&); // ostream operator
    };

    class PatternSetup_PinModesRow
    {
    public:
        Field<Expression>                            pins;               // Pins
        Field<Expression>                            mux;                // Mux-mode selection
        Field<Expression>                            diff;               // Differential selection
        Field<Expression>                            drive;              // Drive selection
        Field<Expression>                            compare;            // Compare selection
        Field<Expression>                            termination;        // Termination selection
        Field<Expression>                            clockSource;        // Clock source selection
        Field<Expression>                            sourceSyncClockPin; // Pin to synchronize the clocking to
        std::vector<Field<Expression>>               instrumentModes;    // List of certain instrument mode settings
        std::vector<Field<PatternSetup_PinModesRow>> subRows;            // List of pin mode sub rows allowing alternate definition of a Pin within a PinList

        PatternSetup_PinModesRow();
        PatternSetup_PinModesRow(PatternSetup_PinModesRow const& other) = default;
        PatternSetup_PinModesRow& operator=(PatternSetup_PinModesRow const& other) = default;
        virtual ~PatternSetup_PinModesRow();

        virtual bool operator==(PatternSetup_PinModesRow const& rhs) const;
        virtual bool operator!=(PatternSetup_PinModesRow const& rhs) const;
        virtual bool operator<(PatternSetup_PinModesRow const& rhs) const;

        virtual void         initialize();                                               // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternSetup_PinModesRow const&); // ostream operator
    };

    class PatternSetup_SyncTimeSetRow
    {
    public:
        Field<std::string> name;          // Name of something in the SyncRef table
        Field<bool>        primaryPeriod; // True to set this row as Primary Period, making base period calculation enforce minimal period error for this row but may cause more error for other rows/periods
        Field<Expression>  userExpr;      // User's clock frequency or period

        PatternSetup_SyncTimeSetRow();
        PatternSetup_SyncTimeSetRow(PatternSetup_SyncTimeSetRow const& other) = default;
        PatternSetup_SyncTimeSetRow& operator=(PatternSetup_SyncTimeSetRow const& other) = default;
        virtual ~PatternSetup_SyncTimeSetRow();

        virtual bool operator==(PatternSetup_SyncTimeSetRow const& rhs) const;
        virtual bool operator!=(PatternSetup_SyncTimeSetRow const& rhs) const;
        virtual bool operator<(PatternSetup_SyncTimeSetRow const& rhs) const;

        virtual void         initialize();                                                  // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternSetup_SyncTimeSetRow const&); // ostream operator
    };

    class PatternSetup_TimeSetRow
    {
    public:
        Field<std::string>                          name;               // WaveformTable reference name
        Field<bool>                                 disableCompression; // True to disable digital pattern timeset compression for the specific Waveform Table reference
        std::vector<Field<PatternSetup_Clock>>      primaryPeriods;     // List of clocks selected as primary periods
        std::vector<Field<WaveformTable_Reference>> waveformTables;     // List of WaveformTables used

        PatternSetup_TimeSetRow();
        PatternSetup_TimeSetRow(PatternSetup_TimeSetRow const& other) = default;
        PatternSetup_TimeSetRow& operator=(PatternSetup_TimeSetRow const& other) = default;
        virtual ~PatternSetup_TimeSetRow();

        virtual bool operator==(PatternSetup_TimeSetRow const& rhs) const;
        virtual bool operator!=(PatternSetup_TimeSetRow const& rhs) const;
        virtual bool operator<(PatternSetup_TimeSetRow const& rhs) const;

        virtual void         initialize();                                              // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternSetup_TimeSetRow const&); // ostream operator
    };

    class PatternSetup_PatternBurst
    {
    public:
        Field<std::string>                               inherit;          // Inherit from named PatternBurst
        Field<std::string>                               patternBurstName; // PatternBurst name
        std::vector<Field<PatternSetup_PatternBurstRow>> rows;             // List of burst row information
        Field<Expression>                                patternRow;       // Single Row Execution - Execute only a single row of the PatternBurst, given by 0-based row index
        Field<Expression>                                stopCount;        // Stop pattern execution after specified cycle count
        Field<Expression>                                ignoreCount;      // Ignore all fails before specified cycle count

        PatternSetup_PatternBurst();
        PatternSetup_PatternBurst(PatternSetup_PatternBurst const& other) = default;
        PatternSetup_PatternBurst& operator=(PatternSetup_PatternBurst const& other) = default;
        virtual ~PatternSetup_PatternBurst();

        virtual bool operator==(PatternSetup_PatternBurst const& rhs) const;
        virtual bool operator!=(PatternSetup_PatternBurst const& rhs) const;
        virtual bool operator<(PatternSetup_PatternBurst const& rhs) const;

        virtual void         initialize();                                                // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternSetup_PatternBurst const&); // ostream operator
    };

    class PatternSetup_PatternListRow
    {
    public:
        Field<std::string>                                 inherit;               // Inherit from named pattern
        Field<std::string>                                 patternName;           // Pattern name
        Field<Expression>                                  fileName;              // Pattern file name
        Field<Expression>                                  sourcePath;            // Pattern source file path
        Field<Expression>                                  binaryPath;            // Pattern binary file path
        Field<bool>                                        hardwareMultisiteFlag; // True to run pattern separately per site (Per Site Execute)
        std::vector<Field<PatternSetup_PatternListSubRow>> subRows;               // List of pattern subrows for using alternative patterns with variable Expressions in Pattern file, path, or cache members

        PatternSetup_PatternListRow();
        PatternSetup_PatternListRow(PatternSetup_PatternListRow const& other) = default;
        PatternSetup_PatternListRow& operator=(PatternSetup_PatternListRow const& other) = default;
        virtual ~PatternSetup_PatternListRow();

        virtual bool operator==(PatternSetup_PatternListRow const& rhs) const;
        virtual bool operator!=(PatternSetup_PatternListRow const& rhs) const;
        virtual bool operator<(PatternSetup_PatternListRow const& rhs) const;

        virtual void         initialize();                                                  // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternSetup_PatternListRow const&); // ostream operator
    };

    class PatternSetup : public BaseObject
    {
    public:
        std::vector<Field<PatternSetup_PatternListRow>> patternListRows;   // List of Pattern information
        std::vector<Field<PatternSetup_PinModesRow>>    pinModes;          // List of pin modes information
        Field<bool>                                     autoBasePeriod;    // True to have system 'best-fit' calculate base period for all rows of user periods
        Field<bool>                                     displayModePeriod; // True to display period (time) in GUI; False to display frequency
        std::vector<Field<PatternSetup_TimeSetRow>>     timeSetRows;       // List of WaveformTable timing editor information
        std::vector<Field<PatternSetup_InstrumentRow>>  instrumentRows;    // List of mixed signal instrument timing editor information
        std::vector<Field<PatternSetup_SyncTimeSetRow>> syncTimeSetRows;   // List of SyncRef timing editor information
        std::vector<Field<PatternSetup_PatternBurst>>   patternBursts;     // List of PatternBursts
        Field<std::string>                              defaultSourcePath; // Default pattern source file path
        Field<std::string>                              defaultBinaryPath; // Default pattern binary file path
        Field<std::string>                              namespaceName;     // Pattern namespace name

        PatternSetup();
        PatternSetup(PatternSetup const& other) = default;
        PatternSetup& operator=(PatternSetup const& other) = default;
        virtual ~PatternSetup();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                     // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, PatternSetup const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
