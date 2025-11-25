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

    enum class Levels_ColumnType
    {
        DigitalType,     // Column for standard digital pins
        SeqPowerType,    // Column used to sequence (ramp) VI instruments
        DCTestType,      // Column used for DC Test
        VIType,          // Column for VI instruments
        CalibrationType, // Column for calibration
        SerDesType,      // Column for serdes digital pins
    };
    template <>
    Levels_ColumnType from_string<Levels_ColumnType>(const std::string& label);
    std::string       to_string(Levels_ColumnType);
    std::ostream&     operator<<(std::ostream&, Levels_ColumnType);
    template <>
    std::map<std::string, Levels_ColumnType> getMap<Levels_ColumnType>();

    enum class EVLevelsColumnDigitalType
    {
        ExecSeq,
        Vil,
        Vih,
        Vol,
        Voh,
        Voc,
        Iol,
        Ioh,
        Vref,
        Rlv,
        ClampLo,
        ClampHi,
        Delay,
    };
    template <>
    EVLevelsColumnDigitalType from_string<EVLevelsColumnDigitalType>(const std::string& label);
    std::string               to_string(EVLevelsColumnDigitalType);
    std::ostream&             operator<<(std::ostream&, EVLevelsColumnDigitalType);
    template <>
    std::map<std::string, EVLevelsColumnDigitalType> getMap<EVLevelsColumnDigitalType>();

    enum class EVLevelsColumnPowerType
    {
        ExecSeq,
        PowerSupply,
        Delay,
    };
    template <>
    EVLevelsColumnPowerType from_string<EVLevelsColumnPowerType>(const std::string& label);
    std::string             to_string(EVLevelsColumnPowerType);
    std::ostream&           operator<<(std::ostream&, EVLevelsColumnPowerType);
    template <>
    std::map<std::string, EVLevelsColumnPowerType> getMap<EVLevelsColumnPowerType>();

    enum class EVLevelsColumnSeqPowerType
    {
        ExecSeq,
        PowerSupply,
        StepSize,
        StepDelay,
        Delay,
    };
    template <>
    EVLevelsColumnSeqPowerType from_string<EVLevelsColumnSeqPowerType>(const std::string& label);
    std::string                to_string(EVLevelsColumnSeqPowerType);
    std::ostream&              operator<<(std::ostream&, EVLevelsColumnSeqPowerType);
    template <>
    std::map<std::string, EVLevelsColumnSeqPowerType> getMap<EVLevelsColumnSeqPowerType>();

    enum class EVLevelsColumnDCTestType
    {
        ExecSeq,
        ForceValue,
        ForceRange,
        MeasureRange,
        LowClamp,
        HighClamp,
        LowLimit,
        HighLimit,
    };
    template <>
    EVLevelsColumnDCTestType from_string<EVLevelsColumnDCTestType>(const std::string& label);
    std::string              to_string(EVLevelsColumnDCTestType);
    std::ostream&            operator<<(std::ostream&, EVLevelsColumnDCTestType);
    template <>
    std::map<std::string, EVLevelsColumnDCTestType> getMap<EVLevelsColumnDCTestType>();

    enum class EVLevelsColumnDCRefType
    {
        ExecSeq,
        ForceValue,
        ForceRange,
        MeasureRange,
        LowClamp,
        HighClamp,
        Delay,
    };
    template <>
    EVLevelsColumnDCRefType from_string<EVLevelsColumnDCRefType>(const std::string& label);
    std::string             to_string(EVLevelsColumnDCRefType);
    std::ostream&           operator<<(std::ostream&, EVLevelsColumnDCRefType);
    template <>
    std::map<std::string, EVLevelsColumnDCRefType> getMap<EVLevelsColumnDCRefType>();

    enum class EVLevelsColumnCalibrationType
    {
        Cal_Vref_Vih,
        Cal_Vref_Vil,
        Cal_Vih_Vref,
        Cal_Vil_Vref,
        Cal_Vil_Vih,
        Cal_Vih_Vil,
    };
    template <>
    EVLevelsColumnCalibrationType from_string<EVLevelsColumnCalibrationType>(const std::string& label);
    std::string                   to_string(EVLevelsColumnCalibrationType);
    std::ostream&                 operator<<(std::ostream&, EVLevelsColumnCalibrationType);
    template <>
    std::map<std::string, EVLevelsColumnCalibrationType> getMap<EVLevelsColumnCalibrationType>();

    enum class EVLevelsColumnSerdesType
    {
        ExecSeq,
        Vswing,
        Vil,
        Vih,
        Vob,
        Vod,
        Vcom,
        Vref,
        Emphasis,
        Equalization,
    };
    template <>
    EVLevelsColumnSerdesType from_string<EVLevelsColumnSerdesType>(const std::string& label);
    std::string              to_string(EVLevelsColumnSerdesType);
    std::ostream&            operator<<(std::ostream&, EVLevelsColumnSerdesType);
    template <>
    std::map<std::string, EVLevelsColumnSerdesType> getMap<EVLevelsColumnSerdesType>();

    class Levels_Parameter
    {
    public:
        Field<std::string> name;  // One of several pre-defined names, identifying a correspondent parameter.
        Field<Expression>  value; // Value to apply to the named Levels parameter

        Levels_Parameter();
        Levels_Parameter(Levels_Parameter const& other) = default;
        Levels_Parameter& operator=(Levels_Parameter const& other) = default;
        virtual ~Levels_Parameter();

        virtual bool operator==(Levels_Parameter const& rhs) const;
        virtual bool operator!=(Levels_Parameter const& rhs) const;
        virtual bool operator<(Levels_Parameter const& rhs) const;

        virtual void         initialize();                                       // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Levels_Parameter const&); // ostream operator
    };

    class Levels_Column
    {
    public:
        Field<std::string>                   title;      // A valid Unison name, used to identify the column.
        Field<Levels_ColumnType>             type;       // Type for this column
        Field<int>                           number;     // The object column number being specified.
        Field<Expression>                    group;      // A pre-defined group name or a combination of pins and/or groups.
        std::vector<Field<Levels_Parameter>> parameters; // List of parameters within the associated column.
        Field<Expression>                    stepSize;   // Step size used for PowerSequence columns
        Field<Expression>                    stepDelay;  // Delay between steps used for PowerSequence columns

        Levels_Column();
        Levels_Column(Levels_Column const& other) = default;
        Levels_Column& operator=(Levels_Column const& other) = default;
        virtual ~Levels_Column();

        virtual bool operator==(Levels_Column const& rhs) const;
        virtual bool operator!=(Levels_Column const& rhs) const;
        virtual bool operator<(Levels_Column const& rhs) const;

        virtual void         initialize();                                    // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Levels_Column const&); // ostream operator
    };

    class Levels : public BaseObject
    {
    public:
        Field<Expression>                 alwaysExec; // True to always execute Levels; false to use Levels optimization
        std::vector<Field<Levels_Column>> columns;    // List of columns associated with this Levels object.

        Levels();
        Levels(Levels const& other) = default;
        Levels& operator=(Levels const& other) = default;
        virtual ~Levels();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;               // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Levels const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
