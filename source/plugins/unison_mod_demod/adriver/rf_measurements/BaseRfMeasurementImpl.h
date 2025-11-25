// Copyright Cohu 2023
#pragma once

#include <memory>

#include "UTL_ModDemodBaseRfMeasurement.h"
#include "Internal_BaseMeasure.h"

namespace UTL 
{
namespace APPS 
{
    class BaseRfMeasurement::BaseRfMeasurementImpl
    {
        public:
        explicit BaseRfMeasurementImpl(std::shared_ptr<Internal_BaseMeasure> newSetup) : internalSetup(newSetup) {}
        virtual ~BaseRfMeasurementImpl() = default;

        inline Internal_BaseMeasure* setup() { return internalSetup.get(); }
        inline Internal_BaseMeasure const* setup() const { return internalSetup.get(); }

        std::shared_ptr<Internal_BaseMeasure> internalSetup;
    };

} // namespace APPS
} // namespace UTL