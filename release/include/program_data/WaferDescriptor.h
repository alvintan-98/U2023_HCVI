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

    enum class WaferDirection
    {
        Left,
        Right,
        Top,
        Bottom,
    };
    template <>
    WaferDirection from_string<WaferDirection>(const std::string& label);
    std::string    to_string(WaferDirection);
    std::ostream&  operator<<(std::ostream&, WaferDirection);
    template <>
    std::map<std::string, WaferDirection> getMap<WaferDirection>();

    enum class WaferIndicator
    {
        Flat,
        Notch,
    };
    template <>
    WaferIndicator from_string<WaferIndicator>(const std::string& label);
    std::string    to_string(WaferIndicator);
    std::ostream&  operator<<(std::ostream&, WaferIndicator);
    template <>
    std::map<std::string, WaferIndicator> getMap<WaferIndicator>();

    enum class SubstrateType
    {
        Wafer,
        Strip,
        Tray,
    };
    template <>
    SubstrateType from_string<SubstrateType>(const std::string& label);
    std::string   to_string(SubstrateType);
    std::ostream& operator<<(std::ostream&, SubstrateType);
    template <>
    std::map<std::string, SubstrateType> getMap<SubstrateType>();

    enum class WaferOriginLocation
    {
        LowerLeft,
        UpperRight,
        LowerRight,
        UpperLeft,
        Center,
    };
    template <>
    WaferOriginLocation from_string<WaferOriginLocation>(const std::string& label);
    std::string         to_string(WaferOriginLocation);
    std::ostream&       operator<<(std::ostream&, WaferOriginLocation);
    template <>
    std::map<std::string, WaferOriginLocation> getMap<WaferOriginLocation>();

    class WaferDescriptor : public BaseObject
    {
    public:
        Field<Expression>          diameter;             // Diameter of Wafer. Example: 100mMeter
        Field<Expression>          dieXLength;           // Width of a die
        Field<Expression>          dieYLength;           // Height of a die
        Field<WaferDirection>      orientation;          // Orientation of wafer (0 deg = Top, 90 deg = Right, 180 deg = Bottom, 270 deg = Left)
        Field<WaferIndicator>      indicator;            // Usually a Flat
        Field<unsigned int>        numberOfDie;          // Number of die on wafer
        Field<int>                 xCoordinateFirstDie;  // X Coordinate of first die
        Field<int>                 yCoordinateFirstDie;  // Y Coordinate of first die
        Field<int>                 xPositionFirstDie;    // X position of first die
        Field<int>                 yPositionFirstDie;    // Y Position of first die
        Field<WaferDirection>      increasingXDirection; // Direction in which X value increases (Left, Right)
        Field<WaferDirection>      increasingYDirection; // Direction in which Y value increases (Top = Up, Bottom = Down)
        Field<Expression>          autoSaveEnable;       // Setting of automatic save of completed wafer
        Field<std::string>         saveDestination;      // String location to save wafer file
        Field<SubstrateType>       substrateType;        // Substrate type
        Field<WaferOriginLocation> originLocation;       // Used for Strip / Tray to identify origin: LowerLeft, UpperRight, LowerRight, UpperLeft
        Field<Expression>          numXDie;              // Used for Strip / Tray to identify number of devices in X direction
        Field<Expression>          numYDie;              // Used for Strip / Tray to identify number of devices in Y direction

        WaferDescriptor();
        WaferDescriptor(WaferDescriptor const& other) = default;
        WaferDescriptor& operator=(WaferDescriptor const& other) = default;
        virtual ~WaferDescriptor();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                        // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, WaferDescriptor const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
