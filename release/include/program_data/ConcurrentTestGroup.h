#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "Expression.h"
#include "References.h"
#include "FlowNode.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class ConcurrentTestGroup_ClockType
    {
        T0,
        C0,
        C1,
        C2,
        C3,
    };
    template <>
    ConcurrentTestGroup_ClockType from_string<ConcurrentTestGroup_ClockType>(const std::string& label);
    std::string                   to_string(ConcurrentTestGroup_ClockType);
    std::ostream&                 operator<<(std::ostream&, ConcurrentTestGroup_ClockType);
    template <>
    std::map<std::string, ConcurrentTestGroup_ClockType> getMap<ConcurrentTestGroup_ClockType>();

    class ConcurrentTestGroup_DigitalPrimaryPeriod
    {
    public:
        Field<PatternSetup_Reference>                     patternSetup;      // PatternSetup
        Field<std::string>                                waveformReference; // Waveform Ref
        std::vector<Field<ConcurrentTestGroup_ClockType>> clockTypes;        // List of clock types being used

        ConcurrentTestGroup_DigitalPrimaryPeriod();
        ConcurrentTestGroup_DigitalPrimaryPeriod(ConcurrentTestGroup_DigitalPrimaryPeriod const& other) = default;
        ConcurrentTestGroup_DigitalPrimaryPeriod& operator=(ConcurrentTestGroup_DigitalPrimaryPeriod const& other) = default;
        virtual ~ConcurrentTestGroup_DigitalPrimaryPeriod();

        virtual bool operator==(ConcurrentTestGroup_DigitalPrimaryPeriod const& rhs) const;
        virtual bool operator!=(ConcurrentTestGroup_DigitalPrimaryPeriod const& rhs) const;
        virtual bool operator<(ConcurrentTestGroup_DigitalPrimaryPeriod const& rhs) const;

        virtual void         initialize();                                                               // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, ConcurrentTestGroup_DigitalPrimaryPeriod const&); // ostream operator
    };

    class ConcurrentTestGroup_ExecutionPhase
    {
    public:
        Field<TestGroup_Reference> testGroup; // TestGroup that has block to execute
        Field<std::string>         blockName; // Block name to execute within TestGroup
        Field<int>                 phase;     // Phase of testGroup.blockName to execute

        ConcurrentTestGroup_ExecutionPhase();
        ConcurrentTestGroup_ExecutionPhase(ConcurrentTestGroup_ExecutionPhase const& other) = default;
        ConcurrentTestGroup_ExecutionPhase& operator=(ConcurrentTestGroup_ExecutionPhase const& other) = default;
        virtual ~ConcurrentTestGroup_ExecutionPhase();

        virtual bool operator==(ConcurrentTestGroup_ExecutionPhase const& rhs) const;
        virtual bool operator!=(ConcurrentTestGroup_ExecutionPhase const& rhs) const;
        virtual bool operator<(ConcurrentTestGroup_ExecutionPhase const& rhs) const;

        virtual void         initialize();                                                         // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, ConcurrentTestGroup_ExecutionPhase const&); // ostream operator
    };

    class ConcurrentTestGroup_PrimaryPeriod
    {
    public:
        Field<PatternSetup_Reference> patternSetup; // PatternSetup
        Field<std::string>            rowName;      // Row Name

        ConcurrentTestGroup_PrimaryPeriod();
        ConcurrentTestGroup_PrimaryPeriod(ConcurrentTestGroup_PrimaryPeriod const& other) = default;
        ConcurrentTestGroup_PrimaryPeriod& operator=(ConcurrentTestGroup_PrimaryPeriod const& other) = default;
        virtual ~ConcurrentTestGroup_PrimaryPeriod();

        virtual bool operator==(ConcurrentTestGroup_PrimaryPeriod const& rhs) const;
        virtual bool operator!=(ConcurrentTestGroup_PrimaryPeriod const& rhs) const;
        virtual bool operator<(ConcurrentTestGroup_PrimaryPeriod const& rhs) const;

        virtual void         initialize();                                                        // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, ConcurrentTestGroup_PrimaryPeriod const&); // ostream operator
    };

    class ConcurrentTestGroup_Section
    {
    public:
        Field<std::string>                      name;       // Section name
        Field<std::string>                      attribute;  // Attribute string
        std::vector<Field<TestGroup_Reference>> testGroups; // List of TestGroups in the section

        ConcurrentTestGroup_Section();
        ConcurrentTestGroup_Section(ConcurrentTestGroup_Section const& other) = default;
        ConcurrentTestGroup_Section& operator=(ConcurrentTestGroup_Section const& other) = default;
        virtual ~ConcurrentTestGroup_Section();

        virtual bool operator==(ConcurrentTestGroup_Section const& rhs) const;
        virtual bool operator!=(ConcurrentTestGroup_Section const& rhs) const;
        virtual bool operator<(ConcurrentTestGroup_Section const& rhs) const;

        virtual void         initialize();                                                  // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, ConcurrentTestGroup_Section const&); // ostream operator
    };

    class ConcurrentTestGroup_Exec
    {
    public:
        Field<std::string>                                           comment;                     // Test comments
        std::vector<Field<ObjectReference>>                          entries;                     // List of Entry objects
        std::vector<Field<ObjectReference>>                          exits;                       // List of Exit objects
        std::vector<Field<ConcurrentTestGroup_Section>>              sections;                    // List of concurrent sections
        Field<bool>                                                  autoBasePeriod;              // True to auto compute base period
        Field<bool>                                                  displayModePeriod;           // True to display Period in Unison GUI; false for Frequency
        std::vector<Field<ConcurrentTestGroup_DigitalPrimaryPeriod>> digitalPrimaryPeriods;       // List of Digital period information
        std::vector<Field<ConcurrentTestGroup_PrimaryPeriod>>        instrumentPrimaryPeriods;    // List of instrument period information
        std::vector<Field<ConcurrentTestGroup_PrimaryPeriod>>        syncReferencePrimaryPeriods; // List of SyncRef period information
        std::vector<Field<ConcurrentTestGroup_ExecutionPhase>>       executions;                  // List of Execution Phase information
        std::vector<Field<Expression>>                               portExpressions;             // List of Exit Port Expressions
        std::vector<Field<Expression>>                               portActions;                 // List of Exit Port Actions

        ConcurrentTestGroup_Exec();
        ConcurrentTestGroup_Exec(ConcurrentTestGroup_Exec const& other) = default;
        ConcurrentTestGroup_Exec& operator=(ConcurrentTestGroup_Exec const& other) = default;
        virtual ~ConcurrentTestGroup_Exec();

        virtual bool operator==(ConcurrentTestGroup_Exec const& rhs) const;
        virtual bool operator!=(ConcurrentTestGroup_Exec const& rhs) const;
        virtual bool operator<(ConcurrentTestGroup_Exec const& rhs) const;

        virtual void         initialize();                                               // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, ConcurrentTestGroup_Exec const&); // ostream operator
    };

    class ConcurrentTestGroup : public FlowNode_Base
    {
    public:
        Field<ConcurrentTestGroup_Exec> exec; // ConcurrentTest Exec object

        ConcurrentTestGroup();
        ConcurrentTestGroup(ConcurrentTestGroup const& other) = default;
        ConcurrentTestGroup& operator=(ConcurrentTestGroup const& other) = default;
        virtual ~ConcurrentTestGroup();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                            // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, ConcurrentTestGroup const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
