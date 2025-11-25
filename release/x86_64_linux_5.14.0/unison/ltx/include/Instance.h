// Container class for the Instancing bifs.

#pragma once

#include "UnisonVars.h"
#include <memory>

namespace UTL
{

    class UTL_INSTANCE
    {
    public:




        static void Align(const StringS& Label);


        static void BeginSerialization(const StringS& Label);
        static void BeginSerialization(const StringS& Label, const StringS& SerialMap);


        static void EndSerialization(const StringS& Label);


        static BoolS BeginSingleExecution(const StringS& Label);


        static void EndSingleExecution(const StringS& Label);


        static void SetTimeout(const FloatS& Timeout);


        static FloatS GetTimeout();

        UTL_INSTANCE();
        ~UTL_INSTANCE();
    };

    extern UTL_INSTANCE INSTANCE;          /* Instantiated class for "INSTANCE.*" built-in INSTANCE functions */


    enum OwnershipResourceType {
        OwnershipResourceGPIB          = 0x0001,
        OwnershipResourceSDUPower      = 0x0002,
        OwnershipResourceDUTBus        = 0x0004,
        OwnershipResourceDMM           = 0x0008,
        OwnershipResourceEEPROM        = 0x0010,
        OwnershipResourceAnalogCalBus  = 0x0020
    };

    class OwnershipContextLockHolder; // helper class for internal use only




    class OwnershipContext {
    public:
        OwnershipContext(OwnershipResourceType type);
        ~OwnershipContext();

    private:
        OwnershipResourceType m_type;
        std::unique_ptr<OwnershipContextLockHolder> lock;
    };
    // @} end of ownership context group
}
