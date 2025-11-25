#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"
#include "References.h"

namespace stgcore { namespace ProgramData {

    enum class Pattern_PatternType
    {
        Kap,   // Keep-Alive pattern
        Logic, // Logic pattern
        USeq,  // Micro-Sequencer pattern
        Scan,  // Scan pattern
    };
    template <>
    Pattern_PatternType from_string<Pattern_PatternType>(const std::string& label);
    std::string         to_string(Pattern_PatternType);
    std::ostream&       operator<<(std::ostream&, Pattern_PatternType);
    template <>
    std::map<std::string, Pattern_PatternType> getMap<Pattern_PatternType>();

    enum class Pattern_TriggerInstruction
    {
        NOP,    // No trigger operation on this SyncReference. Not a pattern keyword. This slot in the trigger list will be blank instead.
        TRIG,   // Trigger instruction
        RESYNC, // Resync / Init instruction
    };
    template <>
    Pattern_TriggerInstruction from_string<Pattern_TriggerInstruction>(const std::string& label);
    std::string                to_string(Pattern_TriggerInstruction);
    std::ostream&              operator<<(std::ostream&, Pattern_TriggerInstruction);
    template <>
    std::map<std::string, Pattern_TriggerInstruction> getMap<Pattern_TriggerInstruction>();

    enum class Pattern_BusRadix
    {
        Hex,    // Hexadecimal bus compression
        Binary, // Binary bus compression
        Alias,  // Alias (ie No) bus compression
    };
    template <>
    Pattern_BusRadix from_string<Pattern_BusRadix>(const std::string& label);
    std::string      to_string(Pattern_BusRadix);
    std::ostream&    operator<<(std::ostream&, Pattern_BusRadix);
    template <>
    std::map<std::string, Pattern_BusRadix> getMap<Pattern_BusRadix>();

    enum class Pattern_ScanPinFill
    {
        PreFill,  // Pad Scan bits to chain length before supplied data
        PostFill, // Pad Scan bits to chain length after supplied data
    };
    template <>
    Pattern_ScanPinFill from_string<Pattern_ScanPinFill>(const std::string& label);
    std::string         to_string(Pattern_ScanPinFill);
    std::ostream&       operator<<(std::ostream&, Pattern_ScanPinFill);
    template <>
    std::map<std::string, Pattern_ScanPinFill> getMap<Pattern_ScanPinFill>();

    enum class Pattern_PinReferenceType
    {
        SendRef,    // Send data reference - use with DSPSend
        RegSendRef, // Register send data reference - use with RegSend
        CaptureRef, // Capture data reference
        AlignRef,   // Alignment clock reference
    };
    template <>
    Pattern_PinReferenceType from_string<Pattern_PinReferenceType>(const std::string& label);
    std::string              to_string(Pattern_PinReferenceType);
    std::ostream&            operator<<(std::ostream&, Pattern_PinReferenceType);
    template <>
    std::map<std::string, Pattern_PinReferenceType> getMap<Pattern_PinReferenceType>();

    class Pattern_BackgroundVector
    {
    public:
        Field<std::string> name;       // Background vector name
        Field<std::string> vectorData; // Background vector alias data

        Pattern_BackgroundVector();
        Pattern_BackgroundVector(Pattern_BackgroundVector const& other) = default;
        Pattern_BackgroundVector& operator=(Pattern_BackgroundVector const& other) = default;
        virtual ~Pattern_BackgroundVector();

        virtual bool operator==(Pattern_BackgroundVector const& rhs) const;
        virtual bool operator!=(Pattern_BackgroundVector const& rhs) const;
        virtual bool operator<(Pattern_BackgroundVector const& rhs) const;

        virtual void         initialize();                                               // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_BackgroundVector const&); // ostream operator
    };

    class Pattern_BusDefinition
    {
    public:
        Field<std::string>      name;  // Bus name
        Field<std::string>      pins;  // Bus pins
        Field<Pattern_BusRadix> radix; // Bus data compression in vector data

        Pattern_BusDefinition();
        Pattern_BusDefinition(Pattern_BusDefinition const& other) = default;
        Pattern_BusDefinition& operator=(Pattern_BusDefinition const& other) = default;
        virtual ~Pattern_BusDefinition();

        virtual bool operator==(Pattern_BusDefinition const& rhs) const;
        virtual bool operator!=(Pattern_BusDefinition const& rhs) const;
        virtual bool operator<(Pattern_BusDefinition const& rhs) const;

        virtual void         initialize();                                            // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_BusDefinition const&); // ostream operator
    };

    class Pattern_DataRatio
    {
    public:
        Field<int>         value; // DataRatio 'pins' will have 'value' aliases per vector
        Field<std::string> pins;  // Pinlist for DataRatio

        Pattern_DataRatio();
        Pattern_DataRatio(Pattern_DataRatio const& other) = default;
        Pattern_DataRatio& operator=(Pattern_DataRatio const& other) = default;
        virtual ~Pattern_DataRatio();

        virtual bool operator==(Pattern_DataRatio const& rhs) const;
        virtual bool operator!=(Pattern_DataRatio const& rhs) const;
        virtual bool operator<(Pattern_DataRatio const& rhs) const;

        virtual void         initialize();                                        // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_DataRatio const&); // ostream operator
    };

    class Pattern_Domain
    {
    public:
        Field<std::string> name;        // Domain name
        Field<int>         domainRatio; // Multiplier of the period-ratio-divided waveform table reference period for this domain

        Pattern_Domain();
        Pattern_Domain(Pattern_Domain const& other) = default;
        Pattern_Domain& operator=(Pattern_Domain const& other) = default;
        virtual ~Pattern_Domain();

        virtual bool operator==(Pattern_Domain const& rhs) const;
        virtual bool operator!=(Pattern_Domain const& rhs) const;
        virtual bool operator<(Pattern_Domain const& rhs) const;

        virtual void         initialize();                                     // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_Domain const&); // ostream operator
    };

    class Pattern_DomainGroup
    {
    public:
        Field<std::string>                 name;        // Domain group name
        Field<int>                         periodRatio; // Divisor of the waveform table reference period, across all domains
        std::vector<Field<Pattern_Domain>> domains;     // List of domains in this group

        Pattern_DomainGroup();
        Pattern_DomainGroup(Pattern_DomainGroup const& other) = default;
        Pattern_DomainGroup& operator=(Pattern_DomainGroup const& other) = default;
        virtual ~Pattern_DomainGroup();

        virtual bool operator==(Pattern_DomainGroup const& rhs) const;
        virtual bool operator!=(Pattern_DomainGroup const& rhs) const;
        virtual bool operator<(Pattern_DomainGroup const& rhs) const;

        virtual void         initialize();                                          // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_DomainGroup const&); // ostream operator
    };

    class Pattern_Vector
    {
    public:
        Field<std::string>                             label;             // Label
        Field<std::string>                             vectorData;        // Vector alias data
        Field<std::string>                             WFTRef;            // WaveformTable reference
        Field<std::string>                             headerName;        // Header name
        Field<std::string>                             backgroundName;    // Background vector name
        std::vector<Field<Pattern_TriggerInstruction>> triggers;          // Instructions for pattern triggers. This should have the same number of elements as the list of SyncReferences.
        Field<std::string>                             microInstructions; // Micro-instructions
        Field<std::string>                             comment;           // Comments

        Pattern_Vector();
        Pattern_Vector(Pattern_Vector const& other) = default;
        Pattern_Vector& operator=(Pattern_Vector const& other) = default;
        virtual ~Pattern_Vector();

        virtual bool operator==(Pattern_Vector const& rhs) const;
        virtual bool operator!=(Pattern_Vector const& rhs) const;
        virtual bool operator<(Pattern_Vector const& rhs) const;

        virtual void         initialize();                                     // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_Vector const&); // ostream operator
    };

    class Pattern_PinAliasMap
    {
    public:
        Field<std::string>        pins;     // Pins to apply AliasMap to
        Field<AliasMap_Reference> aliasMap; // AliasMap to use

        Pattern_PinAliasMap();
        Pattern_PinAliasMap(Pattern_PinAliasMap const& other) = default;
        Pattern_PinAliasMap& operator=(Pattern_PinAliasMap const& other) = default;
        virtual ~Pattern_PinAliasMap();

        virtual bool operator==(Pattern_PinAliasMap const& rhs) const;
        virtual bool operator!=(Pattern_PinAliasMap const& rhs) const;
        virtual bool operator<(Pattern_PinAliasMap const& rhs) const;

        virtual void         initialize();                                          // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_PinAliasMap const&); // ostream operator
    };

    class Pattern_PinReference
    {
    public:
        Field<Pattern_PinReferenceType> type; // Type of reference
        Field<std::string>              name; // Name of reference
        Field<std::string>              pins; // Pins used

        Pattern_PinReference();
        Pattern_PinReference(Pattern_PinReference const& other) = default;
        Pattern_PinReference& operator=(Pattern_PinReference const& other) = default;
        virtual ~Pattern_PinReference();

        virtual bool operator==(Pattern_PinReference const& rhs) const;
        virtual bool operator!=(Pattern_PinReference const& rhs) const;
        virtual bool operator<(Pattern_PinReference const& rhs) const;

        virtual void         initialize();                                           // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_PinReference const&); // ostream operator
    };

    class Pattern_PinUsage
    {
    public:
        Field<std::string> digitalType; // Digital instrument type
        Field<std::string> pins;        // Package pins

        Pattern_PinUsage();
        Pattern_PinUsage(Pattern_PinUsage const& other) = default;
        Pattern_PinUsage& operator=(Pattern_PinUsage const& other) = default;
        virtual ~Pattern_PinUsage();

        virtual bool operator==(Pattern_PinUsage const& rhs) const;
        virtual bool operator!=(Pattern_PinUsage const& rhs) const;
        virtual bool operator<(Pattern_PinUsage const& rhs) const;

        virtual void         initialize();                                       // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_PinUsage const&); // ostream operator
    };

    class Pattern_ScanPinRecord
    {
    public:
        Field<std::string>         pins;        // Pins in record
        Field<int>                 chainLength; // Number of Scan bits in chain
        Field<Pattern_ScanPinFill> fill;        // Pre or Post pad chain data to fit to length
        Field<char>                fillAlias;   // Fill alias to pad chain to match chainLength, if needed

        Pattern_ScanPinRecord();
        Pattern_ScanPinRecord(Pattern_ScanPinRecord const& other) = default;
        Pattern_ScanPinRecord& operator=(Pattern_ScanPinRecord const& other) = default;
        virtual ~Pattern_ScanPinRecord();

        virtual bool operator==(Pattern_ScanPinRecord const& rhs) const;
        virtual bool operator!=(Pattern_ScanPinRecord const& rhs) const;
        virtual bool operator<(Pattern_ScanPinRecord const& rhs) const;

        virtual void         initialize();                                            // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_ScanPinRecord const&); // ostream operator
    };

    class Pattern_ScanDefinition
    {
    public:
        Field<std::string>                        name;           // Name of scan chain
        std::vector<Field<Pattern_ScanPinRecord>> scanPinRecords; // List of Scan chain

        Pattern_ScanDefinition();
        Pattern_ScanDefinition(Pattern_ScanDefinition const& other) = default;
        Pattern_ScanDefinition& operator=(Pattern_ScanDefinition const& other) = default;
        virtual ~Pattern_ScanDefinition();

        virtual bool operator==(Pattern_ScanDefinition const& rhs) const;
        virtual bool operator!=(Pattern_ScanDefinition const& rhs) const;
        virtual bool operator<(Pattern_ScanDefinition const& rhs) const;

        virtual void         initialize();                                             // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_ScanDefinition const&); // ostream operator
    };

    class Pattern_SubsetPins
    {
    public:
        Field<std::string> name; // Name of subset pins group
        Field<std::string> pins; // Pins in subset

        Pattern_SubsetPins();
        Pattern_SubsetPins(Pattern_SubsetPins const& other) = default;
        Pattern_SubsetPins& operator=(Pattern_SubsetPins const& other) = default;
        virtual ~Pattern_SubsetPins();

        virtual bool operator==(Pattern_SubsetPins const& rhs) const;
        virtual bool operator!=(Pattern_SubsetPins const& rhs) const;
        virtual bool operator<(Pattern_SubsetPins const& rhs) const;

        virtual void         initialize();                                         // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Pattern_SubsetPins const&); // ostream operator
    };

    class MTDPattern : public BaseObject
    {
    public:
        std::vector<Field<Pattern_DomainGroup>> domainGroups; // List of domain group information

        MTDPattern();
        MTDPattern(MTDPattern const& other) = default;
        MTDPattern& operator=(MTDPattern const& other) = default;
        virtual ~MTDPattern();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                   // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, MTDPattern const&); // ostream operator
    };

    class Pattern : public BaseObject
    {
    public:
        Field<Pattern_PatternType>                   patternType;             // Pattern type
        Field<std::string>                           defaultVector;           // Default vector alias information to use if information missing on pin(s)
        Field<std::string>                           defaultWFTRef;           // Default WaveformTable reference to use if not defined on vector
        Field<std::string>                           pinList;                 // Pins used in the pattern
        std::vector<Field<Pattern_SubsetPins>>       subsetPins;              // List of subset(s) of pinList used for other references. This is called USeqPins in a USeq pattern type.
        std::vector<Field<Pattern_PinUsage>>         pinUsages;               // List of digital-type pin usage information
        std::vector<Field<Pattern_BusDefinition>>    busDefinitions;          // List of Buses
        std::vector<Field<Pattern_DataRatio>>        dataRatios;              // List of DataRatio information for fractional buses
        std::vector<Field<Pattern_ScanDefinition>>   scanDefinitions;         // List of Scan definitions
        Field<AliasMap_Reference>                    defaultAliasMap;         // Default AliasMap to use unless overriden elsewhere
        std::vector<Field<Pattern_PinAliasMap>>      pinAliasMaps;            // List of AliasMap per-pin definitions
        std::vector<Field<Pattern_PinReference>>     pinReferences;           // List of Pin references (ie Capture, Send, etc)
        std::vector<Field<std::string>>              syncReferences;          // Sync References used
        Field<std::string>                           defaultBackgroundVector; // Default background vector
        std::vector<Field<Pattern_BackgroundVector>> backgroundVectors;       // List of background vectors
        std::vector<Field<Pattern_Vector>>           vectors;                 // List of vector data

        Pattern();
        Pattern(Pattern const& other) = default;
        Pattern& operator=(Pattern const& other) = default;
        virtual ~Pattern();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, Pattern const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
