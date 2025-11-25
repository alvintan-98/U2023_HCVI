#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "References.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class Flow_EntryPoint
    {
        OnStart,        // OnStart entry point
        OnRestart,      // OnRestart entry point
        OnLoad,         // OnLoad entry point
        OnUnload,       // OnUnload entry point
        OnReset,        // OnReset entry point
        OnRunTimeError, // OnRunTimeError entry point
        OnHalt,         // OnHalt entry point
        OnFault,        // OnFault entry point
        OnPowerDown,    // OnPowerDown entry point
        OnBeginLot,     // OnBeginLot entry point
        OnEndLot,       // OnEndLot entry point
        OnDebug,        // OnDebug entry point
        OnGpibSrq,      // OnGpibSrq entry point
        OnInitFlow,     // OnInitFlow entry point
        OnAfterBin,     // OnAfterBin entry point
        OnWaferStart,   // OnWaferStart entry point
        OnWaferEnd,     // OnWaferEnd entry point
        OnBinOverflow,  // OnBinOverflow entry point
        Suspend,        // Suspend entry point
        Resume,         // Resume entry point
        UsrCal,         // UsrCal entry point
        OnEndSite,      // OnEndSite entry point
        OnUsr0,         // OnUsr0 entry point
        OnUsr1,         // OnUsr1 entry point
        OnUsr2,         // OnUsr2 entry point
        OnUsr3,         // OnUsr3 entry point
        OnUsr4,         // OnUsr4 entry point
        OnUsr5,         // OnUsr5 entry point
        OnUsr6,         // OnUsr6 entry point
        OnUsr7,         // OnUsr7 entry point
        OnUsr8,         // OnUsr8 entry point
        OnUsr9,         // OnUsr9 entry point
    };
    template <>
    Flow_EntryPoint from_string<Flow_EntryPoint>(const std::string& label);
    std::string     to_string(Flow_EntryPoint);
    std::ostream&   operator<<(std::ostream&, Flow_EntryPoint);
    template <>
    std::map<std::string, Flow_EntryPoint> getMap<Flow_EntryPoint>();

    class Flow_Entry
    {
    public:
        Field<Flow_EntryPoint>   entry;   // Flow entry point
        Field<SubFlow_Reference> subflow; // SubFlow to map to entry point

        Flow_Entry();
        Flow_Entry(Flow_Entry const& other) = default;
        Flow_Entry& operator=(Flow_Entry const& other) = default;
        virtual ~Flow_Entry();

        virtual bool operator==(Flow_Entry const& rhs) const;
        virtual bool operator!=(Flow_Entry const& rhs) const;
        virtual bool operator<(Flow_Entry const& rhs) const;

        virtual void         initialize();                                 // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Flow_Entry const&); // ostream operator
    };

    class Flow : public BaseObject
    {
    public:
        std::vector<Field<Flow_Entry>> entryPoints;          // List of objects mapping Flow entry points to SubFlows (ie OnStart->MyOnStart)
        Field<Mask_Reference>          mask;                 // Common Mask for all TestGroups in Flow
        Field<bool>                    notify;               // Loop notify
        Field<FunctionCall_Reference>  programConfiguration; // Program configuration FunctionCall to execute before OnLoad

        Flow();
        Flow(Flow const& other) = default;
        Flow& operator=(Flow const& other) = default;
        virtual ~Flow();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;             // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Flow const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
