#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "Expression.h"
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class PinType_Direction
    {
        Input,    // Tester drives or forces into the device pins
        Output,   // Tester compares or meaasures device pins
        Bidirect, // Tester drives/forces and compares/measures
    };
    template <>
    PinType_Direction from_string<PinType_Direction>(const std::string& label);
    std::string       to_string(PinType_Direction);
    std::ostream&     operator<<(std::ostream&, PinType_Direction);
    template <>
    std::map<std::string, PinType_Direction> getMap<PinType_Direction>();

    enum class PinType_Type
    {
        DigitalPin,
        DSPPin,
        ResourcePin,
        VIPin,
        CBitPin,
        NullPin,
        GroundPin,
        SerDesPin,
        RFPin,
        TMUPin,
    };
    template <>
    PinType_Type  from_string<PinType_Type>(const std::string& label);
    std::string   to_string(PinType_Type);
    std::ostream& operator<<(std::ostream&, PinType_Type);
    template <>
    std::map<std::string, PinType_Type> getMap<PinType_Type>();

    enum class PinType_ConstraintName
    {
        PinVoltage,
        PinCurrent,
        Vswing,
        Vil,
        Vih,
        Vol,
        Voh,
        Iol,
        Ioh,
        Vref,
        Vob,
        Vod,
        Vcom,
        ClampLo,
        ClampHi,
        LoadCapacitance,
        PowerLevel,
        IccMax,      // Deprecated;
        PowerSupply, // Deprecated;
        LoadComp,    // Deprecated;
    };
    template <>
    PinType_ConstraintName from_string<PinType_ConstraintName>(const std::string& label);
    std::string            to_string(PinType_ConstraintName);
    std::ostream&          operator<<(std::ostream&, PinType_ConstraintName);
    template <>
    std::map<std::string, PinType_ConstraintName> getMap<PinType_ConstraintName>();

    enum class PinType_BehaviorFlags
    {
        EnableGanging, // Enable/disables ganging
        ReloadAtStart, // Deprecated; Reload V/I constraints prior to OnInitFlow only
        ReloadAtTest,  // Deprecated; Reload V/I constraints prior to every flow node
    };
    template <>
    PinType_BehaviorFlags from_string<PinType_BehaviorFlags>(const std::string& label);
    std::string           to_string(PinType_BehaviorFlags);
    std::ostream&         operator<<(std::ostream&, PinType_BehaviorFlags);
    template <>
    std::map<std::string, PinType_BehaviorFlags> getMap<PinType_BehaviorFlags>();

    class PinType_NameValue
    {
    public:
        Field<PinType_ConstraintName> name;  // Name of pin parameter (eg, PinVoltage, PinCurrent) allowable values differ by type of PinType
        Field<Expression>             value; // Value of pin parameter

        PinType_NameValue();
        PinType_NameValue(PinType_NameValue const& other) = default;
        PinType_NameValue& operator=(PinType_NameValue const& other) = default;
        virtual ~PinType_NameValue();

        virtual bool operator==(PinType_NameValue const& rhs) const;
        virtual bool operator!=(PinType_NameValue const& rhs) const;
        virtual bool operator<(PinType_NameValue const& rhs) const;

        virtual void         initialize();                                        // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PinType_NameValue const&); // ostream operator
    };

    class PinType_Setup
    {
    public:
        Field<std::string> name;                   // Name of PinType setup
        Field<Expression>  integratorTimeConstant; // Expression for T2 from Power Editor setup
        Field<Expression>  gain;                   // Expression for Gain from Power Editor setup

        PinType_Setup();
        PinType_Setup(PinType_Setup const& other) = default;
        PinType_Setup& operator=(PinType_Setup const& other) = default;
        virtual ~PinType_Setup();

        virtual bool operator==(PinType_Setup const& rhs) const;
        virtual bool operator!=(PinType_Setup const& rhs) const;
        virtual bool operator<(PinType_Setup const& rhs) const;

        virtual void         initialize();                                    // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PinType_Setup const&); // ostream operator
    };

    class PinType_BehaviorFlagSetting
    {
    public:
        Field<PinType_BehaviorFlags> behaviorFlag; // Name of behavior/control flag
        Field<bool>                  setting;      // Establishes true or faalse for behavior/control

        PinType_BehaviorFlagSetting();
        PinType_BehaviorFlagSetting(PinType_BehaviorFlagSetting const& other) = default;
        PinType_BehaviorFlagSetting& operator=(PinType_BehaviorFlagSetting const& other) = default;
        virtual ~PinType_BehaviorFlagSetting();

        virtual bool operator==(PinType_BehaviorFlagSetting const& rhs) const;
        virtual bool operator!=(PinType_BehaviorFlagSetting const& rhs) const;
        virtual bool operator<(PinType_BehaviorFlagSetting const& rhs) const;

        virtual void         initialize();                                                  // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PinType_BehaviorFlagSetting const&); // ostream operator
    };

    class PinType : public BaseObject
    {
    public:
        Field<PinType_Direction>                        direction;      // Enum to designate which direction
        Field<PinType_Type>                             type;           // Enum to designate which type of pin
        Field<bool>                                     mux;            // Deprecated; Not supported in Unison
        Field<bool>                                     managedPower;   // Deprecated; Not supported in Unison
        Field<std::string>                              coupling;       // Coupling type from tester instrument to device pin. AC, DC
        Field<Expression>                               syncWord;       // An expression denoting the SerDes sync word
        Field<std::string>                              activeCol;      // Cohu internal use only
        std::vector<Field<PinType_NameValue>>           minValues;      // Array of minimum values for parameter
        std::vector<Field<PinType_NameValue>>           maxValues;      // Array of maximum values for parameter
        Field<Expression>                               setupSelection; // Index of selected Setup (0 is Unison-defined 'Safe' setup)
        Field<Expression>                               supplyType;     // Instrument PowerType used for pin (eg :code: 'PowerType:HCOVI')
        std::vector<Field<PinType_Setup>>               setups;         // Array of PinType setups
        std::vector<Field<PinType_BehaviorFlagSetting>> behaviorFlags;  // Array of control/behavior flags

        PinType();
        PinType(PinType const& other) = default;
        PinType& operator=(PinType const& other) = default;
        virtual ~PinType();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, PinType const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
