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
#include "FormatSet.h"

namespace stgcore { namespace ProgramData {

    enum class WaveformTableClockName
    {
        C0,
        C1,
        C2,
        C3,
    };
    template <>
    WaveformTableClockName from_string<WaveformTableClockName>(const std::string& label);
    std::string            to_string(WaveformTableClockName);
    std::ostream&          operator<<(std::ostream&, WaveformTableClockName);
    template <>
    std::map<std::string, WaveformTableClockName> getMap<WaveformTableClockName>();

    enum class WaveformTableSection
    {
        Drive,
        Compare,
    };
    template <>
    WaveformTableSection from_string<WaveformTableSection>(const std::string& label);
    std::string          to_string(WaveformTableSection);
    std::ostream&        operator<<(std::ostream&, WaveformTableSection);
    template <>
    std::map<std::string, WaveformTableSection> getMap<WaveformTableSection>();

    enum class WaveformTable_RowIOType
    {
        IOUnidirect,
        IOBidirect,
        IONone,
        IOInput,  // Deprecated;
        IOOutput, // Deprecated;
        Bidirect, // Deprecated;
    };
    template <>
    WaveformTable_RowIOType from_string<WaveformTable_RowIOType>(const std::string& label);
    std::string             to_string(WaveformTable_RowIOType);
    std::ostream&           operator<<(std::ostream&, WaveformTable_RowIOType);
    template <>
    std::map<std::string, WaveformTable_RowIOType> getMap<WaveformTable_RowIOType>();

    class WaveformTable_Clock
    {
    public:
        Field<WaveformTableClockName> name;   // Clock name
        Field<Expression>             timing; // Value to assign to clock

        WaveformTable_Clock();
        WaveformTable_Clock(WaveformTable_Clock const& other) = default;
        WaveformTable_Clock& operator=(WaveformTable_Clock const& other) = default;
        virtual ~WaveformTable_Clock();

        virtual bool operator==(WaveformTable_Clock const& rhs) const;
        virtual bool operator!=(WaveformTable_Clock const& rhs) const;
        virtual bool operator<(WaveformTable_Clock const& rhs) const;

        virtual void         initialize();                                          // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, WaveformTable_Clock const&); // ostream operator
    };

    class WaveformTable_Edge
    {
    public:
        Field<FormatSet_EventType> event;  // Edge event type name (ignored for format-based edge)
        Field<Expression>          timing; // Timing expression associated with event

        WaveformTable_Edge();
        WaveformTable_Edge(WaveformTable_Edge const& other) = default;
        WaveformTable_Edge& operator=(WaveformTable_Edge const& other) = default;
        virtual ~WaveformTable_Edge();

        virtual bool operator==(WaveformTable_Edge const& rhs) const;
        virtual bool operator!=(WaveformTable_Edge const& rhs) const;
        virtual bool operator<(WaveformTable_Edge const& rhs) const;

        virtual void         initialize();                                         // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, WaveformTable_Edge const&); // ostream operator
    };

    class WaveformTable_ObjectPins
    {
    public:
        Field<ObjectReference> object; // The Object these pins should use
        Field<Expression>      pins;   // Pins to tie to object for this usage

        WaveformTable_ObjectPins();
        WaveformTable_ObjectPins(WaveformTable_ObjectPins const& other) = default;
        WaveformTable_ObjectPins& operator=(WaveformTable_ObjectPins const& other) = default;
        virtual ~WaveformTable_ObjectPins();

        virtual bool operator==(WaveformTable_ObjectPins const& rhs) const;
        virtual bool operator!=(WaveformTable_ObjectPins const& rhs) const;
        virtual bool operator<(WaveformTable_ObjectPins const& rhs) const;

        virtual void         initialize();                                               // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, WaveformTable_ObjectPins const&); // ostream operator
    };

    class WaveformTable_Section
    {
    public:
        Field<std::string>                     format;     // Format name if using Format-based waveform (empty for Event-based waveform)
        std::vector<Field<WaveformTable_Edge>> edges;      // List of edge information
        std::vector<Field<std::string>>        eventNames; // Deprecated; Legacy syntax for event names. Now use event member inside edges (WaveformTable_Edge class).

        WaveformTable_Section();
        WaveformTable_Section(WaveformTable_Section const& other) = default;
        WaveformTable_Section& operator=(WaveformTable_Section const& other) = default;
        virtual ~WaveformTable_Section();

        virtual bool operator==(WaveformTable_Section const& rhs) const;
        virtual bool operator!=(WaveformTable_Section const& rhs) const;
        virtual bool operator<(WaveformTable_Section const& rhs) const;

        virtual void         initialize();                                            // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, WaveformTable_Section const&); // ostream operator
    };

    class WaveformTable_Row
    {
    public:
        Field<std::string>                    name;                   // Name of Row
        Field<std::string>                    aliases;                // String of alias characters for the row (eg, "01LHX")
        Field<Expression>                     pins;                   // Pins for row
        Field<WaveformTable_RowIOType>        ioType;                 // I/O type (eg, IOUnidirect/IOBidirect/IONone)
        Field<WaveformTable_Section>          drive;                  // Drive waveform
        Field<WaveformTable_Section>          compare;                // Compare waveform
        std::vector<Field<WaveformTable_Row>> subrows;                // Same as rows, but allowing different data for a single Pin to override that of a parent PinGroup
        Field<std::string>                    inheritedWaveformTable; // Inherit from named WaveformTable object

        WaveformTable_Row();
        WaveformTable_Row(WaveformTable_Row const& other) = default;
        WaveformTable_Row& operator=(WaveformTable_Row const& other) = default;
        virtual ~WaveformTable_Row();

        virtual bool operator==(WaveformTable_Row const& rhs) const;
        virtual bool operator!=(WaveformTable_Row const& rhs) const;
        virtual bool operator<(WaveformTable_Row const& rhs) const;

        virtual void         initialize();                                        // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, WaveformTable_Row const&); // ostream operator
    };

    class WaveformTable : public BaseObject
    {
    public:
        Field<Expression>                            t0;               // Value to assign to T0
        std::vector<Field<WaveformTable_Clock>>      clocks;           // List of clocking information
        std::vector<Field<WaveformTable_Row>>        rows;             // List of WaveformTable row information
        Field<AliasMap_Reference>                    defaultAliasMap;  // Default AliasMap
        std::vector<Field<WaveformTable_ObjectPins>> aliasMaps;        // List of Pins to AliasMap for those not using default
        Field<FormatSet_Reference>                   defaultFormatSet; // Default FormatSet
        std::vector<Field<WaveformTable_ObjectPins>> formatSets;       // List of Pins to FormatSet for those not using default

        WaveformTable();
        WaveformTable(WaveformTable const& other) = default;
        WaveformTable& operator=(WaveformTable const& other) = default;
        virtual ~WaveformTable();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                      // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, WaveformTable const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
