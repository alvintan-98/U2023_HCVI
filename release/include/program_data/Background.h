#pragma once
#include "Field.h"
#include "Visitor.h"
#include <string>
#include <vector>
#include <iostream>
#include <memory>
#include "BaseObject.h"

namespace stgcore { namespace ProgramData {

    class Background
    {
    public:
        Field<std::string>      string; // Background text shown on Unison GUI canvas
        std::vector<Field<int>> values; // List of integer information regarding coordinates, color, highlighting, etc for background text

        Background();
        Background(Background const& other) = default;
        Background& operator=(Background const& other) = default;
        virtual ~Background();

        virtual bool operator==(Background const& rhs) const;
        virtual bool operator!=(Background const& rhs) const;
        virtual bool operator<(Background const& rhs) const;

        virtual void         initialize();                                 // Initialize object to default values
        friend std::ostream& operator<<(std::ostream&, Background const&); // ostream operator
    };

}} // namespace stgcore::ProgramData
