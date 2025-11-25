#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class PinState_State
    {
    public:
        Field<std::string> pin;   // Pin name
        Field<char>        state; // State of current Pin set as single character

        PinState_State();
        PinState_State(PinState_State const& other) = default;
        PinState_State& operator=(PinState_State const& other) = default;
        virtual ~PinState_State();

        virtual bool operator==(PinState_State const& rhs) const;
        virtual bool operator!=(PinState_State const& rhs) const;
        virtual bool operator<(PinState_State const& rhs) const;

        virtual void         initialize();                                     // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PinState_State const&); // ostream operator
    };

    class PinState : public BaseObject
    {
    public:
        std::vector<Field<PinState_State>> pinStates; // List of PinStates

        PinState();
        PinState(PinState const& other) = default;
        PinState& operator=(PinState const& other) = default;
        virtual ~PinState();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                 // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, PinState const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
