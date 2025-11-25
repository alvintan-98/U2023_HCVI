#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "References.h"
#include "Background.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class SubFlow_PortConnection
    {
    public:
        Field<ObjectReference> fromNode; // FlowNode this connection starts from (SubFlow execution exits from this Node)
        Field<int>             fromPort; // FlowNode port number this connection starts from (SubFlow execution exits from this Port)
        Field<ObjectReference> toNode;   // FlowNode this connection goes to (SubFlow execution enters this Node)

        SubFlow_PortConnection();
        SubFlow_PortConnection(SubFlow_PortConnection const& other) = default;
        SubFlow_PortConnection& operator=(SubFlow_PortConnection const& other) = default;
        virtual ~SubFlow_PortConnection();

        virtual bool operator==(SubFlow_PortConnection const& rhs) const;
        virtual bool operator!=(SubFlow_PortConnection const& rhs) const;
        virtual bool operator<(SubFlow_PortConnection const& rhs) const;

        virtual void         initialize();                                             // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, SubFlow_PortConnection const&); // ostream operator
    };

    class SubFlow : public BaseObject
    {
    public:
        Field<bool>                                verifyBin;       // True to throw an error if a DLOG.Value does not have a FailBin
        std::vector<Field<ObjectReference>>        nodes;           // List of nodes (eg SubFlows, TestGroups, etc) in the SubFlow
        std::vector<Field<Background>>             backgrounds;     // List of Background objects (text) for the GUI canvas
        Field<std::string>                         nameFormat;      // name_format_string (see documentation) used when creating new or renaming objects to help ensure unique names; typically left to default
        Field<ObjectReference>                     startNode;       // FlowNode where the SubFlow starts execution
        std::vector<Field<SubFlow_PortConnection>> portConnections; // List of of port connections (flow execution links between nodes in this SubFlow)

        SubFlow();
        SubFlow(SubFlow const& other) = default;
        SubFlow& operator=(SubFlow const& other) = default;
        virtual ~SubFlow();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, SubFlow const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
