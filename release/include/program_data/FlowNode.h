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

    class FlowNode_ExitPort
    {
    public:
        Field<std::string> action;   // Expression to evaluate when exiting this port
        Field<int>         position; // Position for the port in the GUI canvas. Clockwise 0 to 359 degrees with 0 being up

        FlowNode_ExitPort();
        FlowNode_ExitPort(FlowNode_ExitPort const& other) = default;
        FlowNode_ExitPort& operator=(FlowNode_ExitPort const& other) = default;
        virtual ~FlowNode_ExitPort();

        virtual bool operator==(FlowNode_ExitPort const& rhs) const;
        virtual bool operator!=(FlowNode_ExitPort const& rhs) const;
        virtual bool operator<(FlowNode_ExitPort const& rhs) const;

        virtual void         initialize();                                        // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, FlowNode_ExitPort const&); // ostream operator
    };

    class FlowNode_SpecPair
    {
    public:
        Field<Spec_Reference> spec;               // Spec object
        Field<Expression>     categoryExpression; // Expression containing Spec and Category name of the format: spec_name.category_name. Do not set if there is only one unnamed Spec category

        FlowNode_SpecPair();
        FlowNode_SpecPair(FlowNode_SpecPair const& other) = default;
        FlowNode_SpecPair& operator=(FlowNode_SpecPair const& other) = default;
        virtual ~FlowNode_SpecPair();

        virtual bool operator==(FlowNode_SpecPair const& rhs) const;
        virtual bool operator!=(FlowNode_SpecPair const& rhs) const;
        virtual bool operator<(FlowNode_SpecPair const& rhs) const;

        virtual void         initialize();                                        // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, FlowNode_SpecPair const&); // ostream operator
    };

    class FlowNode_Base : public BaseObject
    {
    public:
        Field<int>                            x;               // X-coordinate in the FlowTool GUI canvas
        Field<int>                            y;               // Y-coordinate in the FlowTool GUI canvas
        Field<int>                            inputPosition;   // Position for the input nodule in the GUI canvas. Clockwise 0 to 359 degrees with 0 being up
        std::vector<Field<FlowNode_ExitPort>> exitPorts;       // List of exit port objects
        std::vector<Field<FlowNode_SpecPair>> specPairs;       // List of Spec and Category objects
        Field<SuspendState_Reference>         suspend;         // SuspendState object to apply
        Field<Calibration_Reference>          calibration;     // Calibration object to apply
        Field<int>                            portNumber;      // Port number if this FlowNode is to be used as a SubFlow Exit Port
        Field<std::string>                    testId;          // Major ID
        Field<Expression>                     enable;          // Node-level enable (evaluate to false to disable execution)
        Field<std::string>                    portSelect;      // Node Exit Expression whose evaluation chooses which Exit Port the flow follows
        Field<bool>                           syncPoint;       // True to make the Node a SyncPoint
        Field<bool>                           alignmentAnchor; // True to make the Node an Alignment Anchor

        FlowNode_Base();
        FlowNode_Base(FlowNode_Base const& other) = default;
        FlowNode_Base& operator=(FlowNode_Base const& other) = default;
        virtual ~FlowNode_Base();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize();                                    // Initialize object to default values
        virtual std::ostream& print(std::ostream&) const;                      // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, FlowNode_Base const&); // ostream operator
    };

    class FlowNode : public FlowNode_Base
    {
    public:
        Field<ObjectReference> exec; // The object the FlowNode will execute

        FlowNode();
        FlowNode(FlowNode const& other) = default;
        FlowNode& operator=(FlowNode const& other) = default;
        virtual ~FlowNode();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                 // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, FlowNode const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
