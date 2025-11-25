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

    enum class MemoryDescriptor_DefaultView
    {
        Physical,
        Logical,
    };
    template <>
    MemoryDescriptor_DefaultView from_string<MemoryDescriptor_DefaultView>(const std::string& label);
    std::string                  to_string(MemoryDescriptor_DefaultView);
    std::ostream&                operator<<(std::ostream&, MemoryDescriptor_DefaultView);
    template <>
    std::map<std::string, MemoryDescriptor_DefaultView> getMap<MemoryDescriptor_DefaultView>();

    enum class MemoryDescriptor_Redundancy
    {
        EarlyTerminate,
        NoTermination,
        UserDefined,
    };
    template <>
    MemoryDescriptor_Redundancy from_string<MemoryDescriptor_Redundancy>(const std::string& label);
    std::string                 to_string(MemoryDescriptor_Redundancy);
    std::ostream&               operator<<(std::ostream&, MemoryDescriptor_Redundancy);
    template <>
    std::map<std::string, MemoryDescriptor_Redundancy> getMap<MemoryDescriptor_Redundancy>();

    enum class MemoryDescriptor_ReferenceType
    {
        Sector,
        Array,
    };
    template <>
    MemoryDescriptor_ReferenceType from_string<MemoryDescriptor_ReferenceType>(const std::string& label);
    std::string                    to_string(MemoryDescriptor_ReferenceType);
    std::ostream&                  operator<<(std::ostream&, MemoryDescriptor_ReferenceType);
    template <>
    std::map<std::string, MemoryDescriptor_ReferenceType> getMap<MemoryDescriptor_ReferenceType>();

    enum class MemoryDescriptor_Display
    {
        BothPoints,
        TopRow,
        LeftColumn,
        BottomRow,
        RighColumn,
        TopLeft,
        BottomRight,
    };
    template <>
    MemoryDescriptor_Display from_string<MemoryDescriptor_Display>(const std::string& label);
    std::string              to_string(MemoryDescriptor_Display);
    std::ostream&            operator<<(std::ostream&, MemoryDescriptor_Display);
    template <>
    std::map<std::string, MemoryDescriptor_Display> getMap<MemoryDescriptor_Display>();

    enum class MemoryDescriptor_BusType
    {
        Address,
        Data,
        Output,
    };
    template <>
    MemoryDescriptor_BusType from_string<MemoryDescriptor_BusType>(const std::string& label);
    std::string              to_string(MemoryDescriptor_BusType);
    std::ostream&            operator<<(std::ostream&, MemoryDescriptor_BusType);
    template <>
    std::map<std::string, MemoryDescriptor_BusType> getMap<MemoryDescriptor_BusType>();

    class MemoryDescriptor_AddressTransformBit
    {
    public:
        Field<int>         bit;      // Address Transform sheet Row Address number
        Field<std::string> field;    // Address Transform Address Bit
        Field<std::string> topology; // Address Transform Scrambling Term

        MemoryDescriptor_AddressTransformBit();
        MemoryDescriptor_AddressTransformBit(MemoryDescriptor_AddressTransformBit const& other) = default;
        MemoryDescriptor_AddressTransformBit& operator=(MemoryDescriptor_AddressTransformBit const& other) = default;
        virtual ~MemoryDescriptor_AddressTransformBit();

        virtual bool operator==(MemoryDescriptor_AddressTransformBit const& rhs) const;
        virtual bool operator!=(MemoryDescriptor_AddressTransformBit const& rhs) const;
        virtual bool operator<(MemoryDescriptor_AddressTransformBit const& rhs) const;

        virtual void         initialize();                                                           // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryDescriptor_AddressTransformBit const&); // ostream operator
    };

    class MemoryDescriptor_AddressTransformFields
    {
    public:
        Field<int>                                               numberAddress; // Number of addresses
        Field<int>                                               numberBits;    // Number of bits
        std::vector<Field<MemoryDescriptor_AddressTransformBit>> bits;          // List of Address Transform bit information

        MemoryDescriptor_AddressTransformFields();
        MemoryDescriptor_AddressTransformFields(MemoryDescriptor_AddressTransformFields const& other) = default;
        MemoryDescriptor_AddressTransformFields& operator=(MemoryDescriptor_AddressTransformFields const& other) = default;
        virtual ~MemoryDescriptor_AddressTransformFields();

        virtual bool operator==(MemoryDescriptor_AddressTransformFields const& rhs) const;
        virtual bool operator!=(MemoryDescriptor_AddressTransformFields const& rhs) const;
        virtual bool operator<(MemoryDescriptor_AddressTransformFields const& rhs) const;

        virtual void         initialize();                                                              // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryDescriptor_AddressTransformFields const&); // ostream operator
    };

    class MemoryDescriptor_BusScramble
    {
    public:
        Field<std::string> bitName; // Address Bit for this Scramble
        Field<std::string> term;    // Scrambling Term

        MemoryDescriptor_BusScramble();
        MemoryDescriptor_BusScramble(MemoryDescriptor_BusScramble const& other) = default;
        MemoryDescriptor_BusScramble& operator=(MemoryDescriptor_BusScramble const& other) = default;
        virtual ~MemoryDescriptor_BusScramble();

        virtual bool operator==(MemoryDescriptor_BusScramble const& rhs) const;
        virtual bool operator!=(MemoryDescriptor_BusScramble const& rhs) const;
        virtual bool operator<(MemoryDescriptor_BusScramble const& rhs) const;

        virtual void         initialize();                                                   // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryDescriptor_BusScramble const&); // ostream operator
    };

    class MemoryDescriptor_DataAddressBit
    {
    public:
        Field<int>         bit;   // Bit number in list (not the actual bit name)
        Field<std::string> value; // Data Bit name

        MemoryDescriptor_DataAddressBit();
        MemoryDescriptor_DataAddressBit(MemoryDescriptor_DataAddressBit const& other) = default;
        MemoryDescriptor_DataAddressBit& operator=(MemoryDescriptor_DataAddressBit const& other) = default;
        virtual ~MemoryDescriptor_DataAddressBit();

        virtual bool operator==(MemoryDescriptor_DataAddressBit const& rhs) const;
        virtual bool operator!=(MemoryDescriptor_DataAddressBit const& rhs) const;
        virtual bool operator<(MemoryDescriptor_DataAddressBit const& rhs) const;

        virtual void         initialize();                                                      // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryDescriptor_DataAddressBit const&); // ostream operator
    };

    class MemoryDescriptor_RedundantCell
    {
    public:
        Field<int>                      rowSize;      // Number of rows
        Field<int>                      columnSize;   // Number of columns
        Field<int>                      top;          // Top Left Row
        Field<int>                      left;         // Top Left Column
        Field<int>                      bottom;       // Bottom Right Row
        Field<int>                      right;        // Bottom Right Column
        Field<int>                      rowModulo;    // Repair Row Modulo
        Field<int>                      columnModulo; // Repair Column Modulo
        Field<MemoryDescriptor_Display> display;      // Repair Display

        MemoryDescriptor_RedundantCell();
        MemoryDescriptor_RedundantCell(MemoryDescriptor_RedundantCell const& other) = default;
        MemoryDescriptor_RedundantCell& operator=(MemoryDescriptor_RedundantCell const& other) = default;
        virtual ~MemoryDescriptor_RedundantCell();

        virtual bool operator==(MemoryDescriptor_RedundantCell const& rhs) const;
        virtual bool operator!=(MemoryDescriptor_RedundantCell const& rhs) const;
        virtual bool operator<(MemoryDescriptor_RedundantCell const& rhs) const;

        virtual void         initialize();                                                     // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryDescriptor_RedundantCell const&); // ostream operator
    };

    class MemoryDescriptor_Sector
    {
    public:
        Field<int> rowSize;      // Number of rows in the sector
        Field<int> columnSize;   // Number of columns in the sector
        Field<int> originRow;    // Row containing the bit-origin of the sector
        Field<int> originColumn; // Column containing the bit-origin of the sector
        Field<int> numberRow;    // Number of sectors vertically (Row Sectors)
        Field<int> numberColumn; // Number of sectors horizontally (Column Sectors)

        MemoryDescriptor_Sector();
        MemoryDescriptor_Sector(MemoryDescriptor_Sector const& other) = default;
        MemoryDescriptor_Sector& operator=(MemoryDescriptor_Sector const& other) = default;
        virtual ~MemoryDescriptor_Sector();

        virtual bool operator==(MemoryDescriptor_Sector const& rhs) const;
        virtual bool operator!=(MemoryDescriptor_Sector const& rhs) const;
        virtual bool operator<(MemoryDescriptor_Sector const& rhs) const;

        virtual void         initialize();                                              // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryDescriptor_Sector const&); // ostream operator
    };

    class MemoryDescriptor_XYLookupRow
    {
    public:
        Field<Expression> xLookup; // Data Address Lookup X Address algorithm
        Field<Expression> yLookup; // Data Address Lookup Y Address algorithm
        Field<Expression> zLookup; // Data Address Lookup Z Address algorithm
        Field<Expression> dLookup; // Data Address Lookup D Address algorithm

        MemoryDescriptor_XYLookupRow();
        MemoryDescriptor_XYLookupRow(MemoryDescriptor_XYLookupRow const& other) = default;
        MemoryDescriptor_XYLookupRow& operator=(MemoryDescriptor_XYLookupRow const& other) = default;
        virtual ~MemoryDescriptor_XYLookupRow();

        virtual bool operator==(MemoryDescriptor_XYLookupRow const& rhs) const;
        virtual bool operator!=(MemoryDescriptor_XYLookupRow const& rhs) const;
        virtual bool operator<(MemoryDescriptor_XYLookupRow const& rhs) const;

        virtual void         initialize();                                                   // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryDescriptor_XYLookupRow const&); // ostream operator
    };

    class MemoryDescriptor_AddressTransform
    {
    public:
        Field<MemoryDescriptor_AddressTransformFields> row;    // Row information used for address scrambling
        Field<MemoryDescriptor_AddressTransformFields> column; // Column information used for address scrambling
        Field<std::string>                             file;   // File path used for address scrambling definition

        MemoryDescriptor_AddressTransform();
        MemoryDescriptor_AddressTransform(MemoryDescriptor_AddressTransform const& other) = default;
        MemoryDescriptor_AddressTransform& operator=(MemoryDescriptor_AddressTransform const& other) = default;
        virtual ~MemoryDescriptor_AddressTransform();

        virtual bool operator==(MemoryDescriptor_AddressTransform const& rhs) const;
        virtual bool operator!=(MemoryDescriptor_AddressTransform const& rhs) const;
        virtual bool operator<(MemoryDescriptor_AddressTransform const& rhs) const;

        virtual void         initialize();                                                        // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryDescriptor_AddressTransform const&); // ostream operator
    };

    class MemoryDescriptor_Bus
    {
    public:
        Field<char>                                      fieldAttribute; // Bus Definition Field (X, Y, Z, D, E, F, G, or Q)
        Field<MemoryDescriptor_BusType>                  type;           // Bus Type set by the fieldAttribute character
        std::vector<Field<std::string>>                  pins;           // List of Pins
        std::vector<Field<MemoryDescriptor_BusScramble>> scrambles;      // List of Scrambling Term information

        MemoryDescriptor_Bus();
        MemoryDescriptor_Bus(MemoryDescriptor_Bus const& other) = default;
        MemoryDescriptor_Bus& operator=(MemoryDescriptor_Bus const& other) = default;
        virtual ~MemoryDescriptor_Bus();

        virtual bool operator==(MemoryDescriptor_Bus const& rhs) const;
        virtual bool operator!=(MemoryDescriptor_Bus const& rhs) const;
        virtual bool operator<(MemoryDescriptor_Bus const& rhs) const;

        virtual void         initialize();                                           // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryDescriptor_Bus const&); // ostream operator
    };

    class MemoryDescriptor_DataAddress
    {
    public:
        Field<int>                                          numberAddress; // Number of data addresses used for data scrambling
        Field<int>                                          numberBits;    // Number of bits (pins) needed for scrambling - typically not set by user
        std::vector<Field<MemoryDescriptor_DataAddressBit>> bits;          // List of address bit information

        MemoryDescriptor_DataAddress();
        MemoryDescriptor_DataAddress(MemoryDescriptor_DataAddress const& other) = default;
        MemoryDescriptor_DataAddress& operator=(MemoryDescriptor_DataAddress const& other) = default;
        virtual ~MemoryDescriptor_DataAddress();

        virtual bool operator==(MemoryDescriptor_DataAddress const& rhs) const;
        virtual bool operator!=(MemoryDescriptor_DataAddress const& rhs) const;
        virtual bool operator<(MemoryDescriptor_DataAddress const& rhs) const;

        virtual void         initialize();                                                   // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryDescriptor_DataAddress const&); // ostream operator
    };

    class MemoryDescriptor : public BaseObject
    {
    public:
        std::vector<Field<MemoryDescriptor_Bus>>           buses;            // List of Bus object data
        Field<Expression>                                  dutLatency;       // Bitmap Latency (pipeline delay)
        Field<Expression>                                  totalFails;       // Number of fails to log before stopping
        std::vector<Field<MemoryDescriptor_XYLookupRow>>   xyLookups;        // List of X/Y lookup object information
        Field<MemoryDescriptor_DataAddress>                dataAddress;      // Data address information
        Field<MemoryDescriptor_AddressTransform>           addressTransform; // Information about address scrambling
        std::vector<Field<MemoryDescriptor_Sector>>        sectors;          // List of sector information used to partition memory
        std::vector<Field<MemoryDescriptor_RedundantCell>> redundantCells;   // List of redundant memory cell information
        Field<MemoryDescriptor_DefaultView>                defaultView;      // Default view in the GUI
        Field<MemoryDescriptor_Redundancy>                 redudancyRule;    // Memory Repair Solution
        Field<MemoryDescriptor_ReferenceType>              reference;        // Memory Repair Reference

        MemoryDescriptor();
        MemoryDescriptor(MemoryDescriptor const& other) = default;
        MemoryDescriptor& operator=(MemoryDescriptor const& other) = default;
        virtual ~MemoryDescriptor();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                         // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, MemoryDescriptor const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
