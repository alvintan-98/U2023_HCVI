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

    class MemoryBitMap_CoordinateData
    {
    public:
        Field<MemoryBitMap_Reference> sourceBitmap;    // BitMap object
        Field<int>                    sourceTop;       // Global BitMap Row data - TopLeft Row
        Field<int>                    sourceLeft;      // Global BitMap Row data - TopLeft Column
        Field<int>                    sourceBottom;    // Global BitMap Row data - BottomRight Row
        Field<int>                    sourceRight;     // Global BitMap Row data - BottomRight Column
        Field<int>                    destinationTop;  // Global BitMap Row data - Destination TopLeft Row
        Field<int>                    destinationLeft; // Global BitMap Row data - Destination TopLeft Column
        Field<std::string>            flip;            // Global BitMap Row data - Flip Rule
        Field<std::string>            rotation;        // Global BitMap Row data - Rotate Rule

        MemoryBitMap_CoordinateData();
        MemoryBitMap_CoordinateData(MemoryBitMap_CoordinateData const& other) = default;
        MemoryBitMap_CoordinateData& operator=(MemoryBitMap_CoordinateData const& other) = default;
        virtual ~MemoryBitMap_CoordinateData();

        virtual bool operator==(MemoryBitMap_CoordinateData const& rhs) const;
        virtual bool operator!=(MemoryBitMap_CoordinateData const& rhs) const;
        virtual bool operator<(MemoryBitMap_CoordinateData const& rhs) const;

        virtual void         initialize();                                                  // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, MemoryBitMap_CoordinateData const&); // ostream operator
    };

    class MemoryBitMap : public BaseObject
    {
    public:
        Field<int>                                      numRows; // Number of rows
        Field<int>                                      numCols; // Number of columns
        std::vector<Field<MemoryBitMap_CoordinateData>> globals; // Coordinate data information

        MemoryBitMap();
        MemoryBitMap(MemoryBitMap const& other) = default;
        MemoryBitMap& operator=(MemoryBitMap const& other) = default;
        virtual ~MemoryBitMap();

        virtual bool operator==(BaseObject const& rhs) const;
        virtual bool operator!=(BaseObject const& rhs) const;
        virtual bool operator<(BaseObject const& rhs) const;

        virtual std::shared_ptr<BaseObject> clone() const;

        virtual void          initialize(); // Initialize object to default values
        virtual void          accept(Visitor& visitor) { visitor.visit(*this); }
        virtual void          accept(ConstVisitor& visitor) const { visitor.visit(*this); }
        virtual std::ostream& print(std::ostream&) const;                     // virtual ostream operator
        friend std::ostream&  operator<<(std::ostream&, MemoryBitMap const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
