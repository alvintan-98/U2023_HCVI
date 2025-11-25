#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class AliasMap_AliasSource
    {
        Pat,      // Source data from pattern
        RegSend,  // Source data from Register Send
        RegSendI, // Source data from Register Send
        DspSend,  // Source data from DSP Send
        Prev,     // Use same source as previous cycle
        Apg,      // Deprecated;
    };
    template <>
    AliasMap_AliasSource from_string<AliasMap_AliasSource>(const std::string& label);
    std::string          to_string(AliasMap_AliasSource);
    std::ostream&        operator<<(std::ostream&, AliasMap_AliasSource);
    template <>
    std::map<std::string, AliasMap_AliasSource> getMap<AliasMap_AliasSource>();

    enum class AliasMap_AliasDirection
    {
        Input,
        Output,
        Mask,
        Both,
    };
    template <>
    AliasMap_AliasDirection from_string<AliasMap_AliasDirection>(const std::string& label);
    std::string             to_string(AliasMap_AliasDirection);
    std::ostream&           operator<<(std::ostream&, AliasMap_AliasDirection);
    template <>
    std::map<std::string, AliasMap_AliasDirection> getMap<AliasMap_AliasDirection>();

    enum class AliasMap_AliasData
    {
        Data0,
        Data1,
        MidLevel,
        MidBand,
        Valid,
        DriveOn,
        Mask,
    };
    template <>
    AliasMap_AliasData from_string<AliasMap_AliasData>(const std::string& label);
    std::string        to_string(AliasMap_AliasData);
    std::ostream&      operator<<(std::ostream&, AliasMap_AliasData);
    template <>
    std::map<std::string, AliasMap_AliasData> getMap<AliasMap_AliasData>();

    class AliasMap_Alias
    {
    public:
        Field<char>                            alias;     // Alias character
        Field<char>                            refAlias;  // Reference alias
        std::vector<Field<AliasMap_AliasData>> data;      // List of data values applied to format
        Field<AliasMap_AliasDirection>         direction; // Data direction
        Field<AliasMap_AliasSource>            source;    // Data source

        AliasMap_Alias();
        AliasMap_Alias(AliasMap_Alias const& other) = default;
        AliasMap_Alias& operator=(AliasMap_Alias const& other) = default;
        virtual ~AliasMap_Alias();

        virtual bool operator==(AliasMap_Alias const& rhs) const;
        virtual bool operator!=(AliasMap_Alias const& rhs) const;
        virtual bool operator<(AliasMap_Alias const& rhs) const;

        virtual void         initialize();                                     // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AliasMap_Alias const&); // ostream operator
    };

    class AliasMap_Group
    {
    public:
        Field<int>                         numData;         // Number of data in the group
        std::vector<Field<AliasMap_Alias>> aliases;         // List of Alias objects in the group
        Field<std::string>                 scanGroupInput;  // List of Scan input aliases
        Field<std::string>                 scanGroupOutput; // List of Scan output aliases

        AliasMap_Group();
        AliasMap_Group(AliasMap_Group const& other) = default;
        AliasMap_Group& operator=(AliasMap_Group const& other) = default;
        virtual ~AliasMap_Group();

        virtual bool operator==(AliasMap_Group const& rhs) const;
        virtual bool operator!=(AliasMap_Group const& rhs) const;
        virtual bool operator<(AliasMap_Group const& rhs) const;

        virtual void         initialize();                                     // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, AliasMap_Group const&); // ostream operator
    };

    class AliasMap : public BaseObject
    {
    public:
        std::vector<Field<AliasMap_Group>> groups; // List of Group objects

        AliasMap();
        AliasMap(AliasMap const& other) = default;
        AliasMap& operator=(AliasMap const& other) = default;
        virtual ~AliasMap();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                 // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, AliasMap const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
