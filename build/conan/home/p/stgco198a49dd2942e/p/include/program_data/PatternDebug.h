#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    enum class PatternDebug_ColumnType
    {
        Count,            // Display cycle count
        Vector,           // Display vector number
        LineNo,           // Display pattern file line number
        Label,            // Display vector label
        Pins,             // Display pins
        WFTRef,           // Display WafeformTable Reference
        MicroInstruction, // Display MicroInstruction
        PinReferencs,     // Display PinReferences
        SyncRefs,         // Display SyncRefs
        Comment,          // Display vector comments
        Period,           // Display vector period
        Pattern,          // Display pattern name
        Time,             // Display elapsed time
    };
    template <>
    PatternDebug_ColumnType from_string<PatternDebug_ColumnType>(const std::string& label);
    std::string             to_string(PatternDebug_ColumnType);
    std::ostream&           operator<<(std::ostream&, PatternDebug_ColumnType);
    template <>
    std::map<std::string, PatternDebug_ColumnType> getMap<PatternDebug_ColumnType>();

    class PatternDebug_Column
    {
    public:
        Field<PatternDebug_ColumnType> type;           // Column type
        Field<std::string>             attributes;     // Attributes
        Field<int>                     width;          // Column width
        Field<int>                     scrollPosition; // Scroll position

        PatternDebug_Column();
        PatternDebug_Column(PatternDebug_Column const& other) = default;
        PatternDebug_Column& operator=(PatternDebug_Column const& other) = default;
        virtual ~PatternDebug_Column();

        virtual bool operator==(PatternDebug_Column const& rhs) const;
        virtual bool operator!=(PatternDebug_Column const& rhs) const;
        virtual bool operator<(PatternDebug_Column const& rhs) const;

        virtual void         initialize();                                          // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternDebug_Column const&); // ostream operator
    };

    class PatternDebug_Pin
    {
    public:
        Field<std::string> name;       // Pin name or Pin list for bus
        Field<std::string> attributes; // Attributes

        PatternDebug_Pin();
        PatternDebug_Pin(PatternDebug_Pin const& other) = default;
        PatternDebug_Pin& operator=(PatternDebug_Pin const& other) = default;
        virtual ~PatternDebug_Pin();

        virtual bool operator==(PatternDebug_Pin const& rhs) const;
        virtual bool operator!=(PatternDebug_Pin const& rhs) const;
        virtual bool operator<(PatternDebug_Pin const& rhs) const;

        virtual void         initialize();                                       // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternDebug_Pin const&); // ostream operator
    };

    class PatternDebug_PinOrBus
    {
    public:
        Field<std::string>                   name;       // Name of pin or bus
        Field<std::string>                   attributes; // Attributes
        std::vector<Field<PatternDebug_Pin>> busPins;    // Pin list in case of bus

        PatternDebug_PinOrBus();
        PatternDebug_PinOrBus(PatternDebug_PinOrBus const& other) = default;
        PatternDebug_PinOrBus& operator=(PatternDebug_PinOrBus const& other) = default;
        virtual ~PatternDebug_PinOrBus();

        virtual bool operator==(PatternDebug_PinOrBus const& rhs) const;
        virtual bool operator!=(PatternDebug_PinOrBus const& rhs) const;
        virtual bool operator<(PatternDebug_PinOrBus const& rhs) const;

        virtual void         initialize();                                            // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternDebug_PinOrBus const&); // ostream operator
    };

    class PatternDebug_Block
    {
    public:
        Field<std::string>                        segmentName;    // Segment name
        std::vector<Field<PatternDebug_Column>>   displayColumns; // List of display columns information
        std::vector<Field<PatternDebug_PinOrBus>> pinsUsed;       // List of Bin/Bus to display

        PatternDebug_Block();
        PatternDebug_Block(PatternDebug_Block const& other) = default;
        PatternDebug_Block& operator=(PatternDebug_Block const& other) = default;
        virtual ~PatternDebug_Block();

        virtual bool operator==(PatternDebug_Block const& rhs) const;
        virtual bool operator!=(PatternDebug_Block const& rhs) const;
        virtual bool operator<(PatternDebug_Block const& rhs) const;

        virtual void         initialize();                                         // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternDebug_Block const&); // ostream operator
    };

    class PatternDebug_Setup
    {
    public:
        Field<std::string>                     name;         // Setup name
        Field<int>                             headerHeight; // Height of header row
        std::vector<Field<PatternDebug_Block>> blocks;       // List of block information

        PatternDebug_Setup();
        PatternDebug_Setup(PatternDebug_Setup const& other) = default;
        PatternDebug_Setup& operator=(PatternDebug_Setup const& other) = default;
        virtual ~PatternDebug_Setup();

        virtual bool operator==(PatternDebug_Setup const& rhs) const;
        virtual bool operator!=(PatternDebug_Setup const& rhs) const;
        virtual bool operator<(PatternDebug_Setup const& rhs) const;

        virtual void         initialize();                                         // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, PatternDebug_Setup const&); // ostream operator
    };

    class PatternDebug : public BaseObject
    {
    public:
        std::vector<Field<PatternDebug_Setup>> setups; // List of Setup information

        PatternDebug();
        PatternDebug(PatternDebug const& other) = default;
        PatternDebug& operator=(PatternDebug const& other) = default;
        virtual ~PatternDebug();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                     // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, PatternDebug const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
