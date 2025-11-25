#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class FormatSet_FormatType
    {
        Drive,
        Compare,
    };
    template <>
    FormatSet_FormatType from_string<FormatSet_FormatType>(const std::string& label);
    std::string          to_string(FormatSet_FormatType);
    std::ostream&        operator<<(std::ostream&, FormatSet_FormatType);
    template <>
    std::map<std::string, FormatSet_FormatType> getMap<FormatSet_FormatType>();

    enum class FormatSet_EventType
    {
        DriveHigh,
        DriveLow,
        DriveOn,
        DriveOff,
        DriveData,
        DriveDataNot,
        CompareHigh,
        CompareLow,
        CompareData,
        CompareDataNot,
        CompareClose,
        CompareOpenData,
        CompareOpenHigh,
        CompareOpenLow,
        CompareOpenFloat,
        CompareFloat,
        UnknownPrevious,
        DriveData2,
        DriveData3,
        DriveData2Not,
        DriveData3Not,
        CompareValid,
        CompareOpenValid,
        CompareData2,
        CompareData3,
        CompareOpenData2,
        CompareData2Not,
        CompareData3Not,
    };
    template <>
    FormatSet_EventType from_string<FormatSet_EventType>(const std::string& label);
    std::string         to_string(FormatSet_EventType);
    std::ostream&       operator<<(std::ostream&, FormatSet_EventType);
    template <>
    std::map<std::string, FormatSet_EventType> getMap<FormatSet_EventType>();

    class FormatSet_Format
    {
    public:
        Field<std::string>                      name;        // Format name
        Field<FormatSet_FormatType>             type;        // Format type
        Field<int>                              numData;     // Number of data entries for used events
        std::vector<Field<std::string>>         eventNames;  // List of event names
        std::vector<Field<FormatSet_EventType>> ioUnidirect; // List of events for unidirectional Pins - list length must match eventNames
        std::vector<Field<FormatSet_EventType>> ioBidirect;  // List of events for bidirectional Pins - list length must match eventNames

        FormatSet_Format();
        FormatSet_Format(FormatSet_Format const& other) = default;
        FormatSet_Format& operator=(FormatSet_Format const& other) = default;
        virtual ~FormatSet_Format();

        virtual bool operator==(FormatSet_Format const& rhs) const;
        virtual bool operator!=(FormatSet_Format const& rhs) const;
        virtual bool operator<(FormatSet_Format const& rhs) const;

        virtual void         initialize();                                       // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, FormatSet_Format const&); // ostream operator
    };

    class FormatSet : public BaseObject
    {
    public:
        std::vector<Field<FormatSet_Format>> formats; // List of formats

        FormatSet();
        FormatSet(FormatSet const& other) = default;
        FormatSet& operator=(FormatSet const& other) = default;
        virtual ~FormatSet();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                  // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, FormatSet const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
