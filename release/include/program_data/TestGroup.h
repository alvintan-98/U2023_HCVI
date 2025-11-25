#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "References.h"
#include "Expression.h"
#include "FlowNode.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class TestGroup_ArrayOfGroupRowElement
    {
    public:
        Field<std::string> name;       // Test Method ArrayOf argument name
        Field<Expression>  expression; // Test Method ArrayOf argument value

        TestGroup_ArrayOfGroupRowElement();
        TestGroup_ArrayOfGroupRowElement(TestGroup_ArrayOfGroupRowElement const& other) = default;
        TestGroup_ArrayOfGroupRowElement& operator=(TestGroup_ArrayOfGroupRowElement const& other) = default;
        virtual ~TestGroup_ArrayOfGroupRowElement();

        virtual bool operator==(TestGroup_ArrayOfGroupRowElement const& rhs) const;
        virtual bool operator!=(TestGroup_ArrayOfGroupRowElement const& rhs) const;
        virtual bool operator<(TestGroup_ArrayOfGroupRowElement const& rhs) const;

        virtual void         initialize();                                                       // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestGroup_ArrayOfGroupRowElement const&); // ostream operator
    };

    class TestGroup_CharacterizationResult
    {
    public:
        Field<std::string> resultName; // Name of characterization value
        Field<bool>        enable;     // Enable characterization functionality

        TestGroup_CharacterizationResult();
        TestGroup_CharacterizationResult(TestGroup_CharacterizationResult const& other) = default;
        TestGroup_CharacterizationResult& operator=(TestGroup_CharacterizationResult const& other) = default;
        virtual ~TestGroup_CharacterizationResult();

        virtual bool operator==(TestGroup_CharacterizationResult const& rhs) const;
        virtual bool operator!=(TestGroup_CharacterizationResult const& rhs) const;
        virtual bool operator<(TestGroup_CharacterizationResult const& rhs) const;

        virtual void         initialize();                                                       // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestGroup_CharacterizationResult const&); // ostream operator
    };

    class TestGroup_ArrayOfGroupRow
    {
    public:
        Field<std::string>                                   tagName;  // Row name
        std::vector<Field<TestGroup_ArrayOfGroupRowElement>> elements; // List of row elements (Method argument-to-value pairs)

        TestGroup_ArrayOfGroupRow();
        TestGroup_ArrayOfGroupRow(TestGroup_ArrayOfGroupRow const& other) = default;
        TestGroup_ArrayOfGroupRow& operator=(TestGroup_ArrayOfGroupRow const& other) = default;
        virtual ~TestGroup_ArrayOfGroupRow();

        virtual bool operator==(TestGroup_ArrayOfGroupRow const& rhs) const;
        virtual bool operator!=(TestGroup_ArrayOfGroupRow const& rhs) const;
        virtual bool operator<(TestGroup_ArrayOfGroupRow const& rhs) const;

        virtual void         initialize();                                                // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestGroup_ArrayOfGroupRow const&); // ostream operator
    };

    class TestGroup_ArrayOfGroup
    {
    public:
        std::vector<Field<std::string>>               arrayOfs; // List of TestMethod ArrayOf-argument types for this parameter-group
        std::vector<Field<TestGroup_ArrayOfGroupRow>> rows;     // List of argument row data

        TestGroup_ArrayOfGroup();
        TestGroup_ArrayOfGroup(TestGroup_ArrayOfGroup const& other) = default;
        TestGroup_ArrayOfGroup& operator=(TestGroup_ArrayOfGroup const& other) = default;
        virtual ~TestGroup_ArrayOfGroup();

        virtual bool operator==(TestGroup_ArrayOfGroup const& rhs) const;
        virtual bool operator!=(TestGroup_ArrayOfGroup const& rhs) const;
        virtual bool operator<(TestGroup_ArrayOfGroup const& rhs) const;

        virtual void         initialize();                                             // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestGroup_ArrayOfGroup const&); // ostream operator
    };

    class TestGroup_ExecArgument
    {
    public:
        Field<std::string>            argumentName; // Argument name
        Field<Expression>             argumentCell; // Argument value
        Field<TestGroup_ArrayOfGroup> arrayOfGroup; // Argument grouping for ArrayOf argument rows in a parameter-group

        TestGroup_ExecArgument();
        TestGroup_ExecArgument(TestGroup_ExecArgument const& other) = default;
        TestGroup_ExecArgument& operator=(TestGroup_ExecArgument const& other) = default;
        virtual ~TestGroup_ExecArgument();

        virtual bool operator==(TestGroup_ExecArgument const& rhs) const;
        virtual bool operator!=(TestGroup_ExecArgument const& rhs) const;
        virtual bool operator<(TestGroup_ExecArgument const& rhs) const;

        virtual void         initialize();                                             // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestGroup_ExecArgument const&); // ostream operator
    };

    class TestGroup_ResultsProcessing
    {
    public:
        Field<std::string>                         tagName;      // Row name
        Field<Expression>                          enable;       // False to disable Results Processing row (true by default)
        Field<std::string>                         functionName; // Name of function
        std::vector<Field<TestGroup_ExecArgument>> arguments;    // List of arguments for function
        Field<std::string>                         comment;      // Comment about Results Processing step

        TestGroup_ResultsProcessing();
        TestGroup_ResultsProcessing(TestGroup_ResultsProcessing const& other) = default;
        TestGroup_ResultsProcessing& operator=(TestGroup_ResultsProcessing const& other) = default;
        virtual ~TestGroup_ResultsProcessing();

        virtual bool operator==(TestGroup_ResultsProcessing const& rhs) const;
        virtual bool operator!=(TestGroup_ResultsProcessing const& rhs) const;
        virtual bool operator<(TestGroup_ResultsProcessing const& rhs) const;

        virtual void         initialize();                                                  // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestGroup_ResultsProcessing const&); // ostream operator
    };

    class TestGroup_TestBlock
    {
    public:
        Field<std::string>                                   title;                   // Block Title
        Field<bool>                                          wrapCells;               // True to cell-wrap the Unison TestTool GUI; false to force the user to scroll horizontally
        Field<Expression>                                    enable;                  // False to disable Test Block (true by default)
        Field<Expression>                                    value;                   // Internal Unison Expression. Generally not modified
        Field<Expression>                                    result;                  // Internal Unison Expression. Generally not modified
        Field<Expression>                                    continueOnFail;          // If evaluates to true, continue test execution even if Block fails; stop on fail otherwise
        Field<std::string>                                   methodName;              // Name of Executable method/function
        std::vector<Field<TestGroup_ExecArgument>>           arguments;               // List of arguments for Executable method/function
        std::vector<Field<TestGroup_CharacterizationResult>> characterizationResults; // List of characterization results
        Field<DeviceSetup_Reference>                         setup;                   // DeviceSetup to execute for the setup section of this test
        Field<DeviceSetup_Reference>                         exitSetup;               // DeviceSetup to execute for the exit section of this test
        std::vector<Field<TestGroup_ResultsProcessing>>      resultsProcessing;       // results processing functions
        Field<BaseObject_Privacy>                            privacy;                 // Controls whether object data is visible in a secure program

        TestGroup_TestBlock();
        TestGroup_TestBlock(TestGroup_TestBlock const& other) = default;
        TestGroup_TestBlock& operator=(TestGroup_TestBlock const& other) = default;
        virtual ~TestGroup_TestBlock();

        virtual bool operator==(TestGroup_TestBlock const& rhs) const;
        virtual bool operator!=(TestGroup_TestBlock const& rhs) const;
        virtual bool operator<(TestGroup_TestBlock const& rhs) const;

        virtual void         initialize();                                          // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestGroup_TestBlock const&); // ostream operator
    };

    class TestGroup_Exec
    {
    public:
        Field<std::string>                      comment;          // Comment about Test Group exec
        Field<Expression>                       globalResult;     // Set to override the default behavior regarding how the column/block result expressions are used to set the overall test result
        std::vector<Field<ObjectReference>>     entries;          // List of Entry Objects
        std::vector<Field<ObjectReference>>     exits;            // List of Exit Objects
        std::vector<Field<Mask_Reference>>      masks;            // List of Masks
        std::vector<Field<Expression>>          portExpressions;  // List of Expression to determine which port to exit
        std::vector<Field<Expression>>          portActions;      // List of Expression to evaluate when exiting this port
        std::vector<Field<TestGroup_TestBlock>> blocks;           // List of Test Blocks
        Field<TestGroup_Reference>              inherit;          // Inherited from TestGroup
        Field<bool>                             allBlocksLocal;   // For inherited test groups, true value sets all blocks local
        Field<bool>                             allPortDefsLocal; // For inherited test groups, true value sets all port expressions local

        TestGroup_Exec();
        TestGroup_Exec(TestGroup_Exec const& other) = default;
        TestGroup_Exec& operator=(TestGroup_Exec const& other) = default;
        virtual ~TestGroup_Exec();

        virtual bool operator==(TestGroup_Exec const& rhs) const;
        virtual bool operator!=(TestGroup_Exec const& rhs) const;
        virtual bool operator<(TestGroup_Exec const& rhs) const;

        virtual void         initialize();                                     // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, TestGroup_Exec const&); // ostream operator
    };

    class TestGroup : public FlowNode_Base
    {
    public:
        Field<TestGroup_Exec> exec; // Test Group executable data

        TestGroup();
        TestGroup(TestGroup const& other) = default;
        TestGroup& operator=(TestGroup const& other) = default;
        virtual ~TestGroup();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                  // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, TestGroup const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
