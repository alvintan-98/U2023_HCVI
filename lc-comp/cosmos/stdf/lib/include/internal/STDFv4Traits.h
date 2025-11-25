#pragma once
#include <STDFv4.h>
#include <internal/STDFv4RecordData.h>

namespace LTXC
{
    namespace STDFv4
    {

        // Provides a basic static value defaulted to the default value of type T
        // that can be used safely by non-const reference anywhere
        template<class T>
        inline T & DefaultStaticVal()
        {
            static T _retVal = T();
            return _retVal;
        }

        // Define the traits for each record type here
        // Base entry has default values and should never be used

        // ENUM_TYPE is a reference to the Record::TYPE enum
        // TYPE is the STDF type, SUBTYPE is the STDF subtype

        template<Record::TYPES RTYPE>
        struct STDFv4RecordTraits
        {
            enum
            {
                ENUM_TYPE = Record::NO_TYPE,
                TYPE = 0,
                SUBTYPE = 0
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::PCR>
        {
            enum
            {
                ENUM_TYPE = Record::PCR,
                TYPE = 1,
                SUBTYPE = 30
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::ATR>
        {
            enum
            {
                ENUM_TYPE = Record::ATR,
                TYPE = 0,
                SUBTYPE = 20
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::PGR>
        {
            enum
            {
                ENUM_TYPE = Record::PGR,
                TYPE = 1,
                SUBTYPE = 62
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::PRR>
        {
            enum
            {
                ENUM_TYPE = Record::PRR,
                TYPE = 5,
                SUBTYPE = 20
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::PMR>
        {
            enum
            {
                ENUM_TYPE = Record::PMR,
                TYPE = 1,
                SUBTYPE = 60
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::PIR>
        {
            enum
            {
                ENUM_TYPE = Record::PIR,
                TYPE = 5,
                SUBTYPE = 10
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::TSR>
        {
            enum
            {
                ENUM_TYPE = Record::TSR,
                TYPE = 10,
                SUBTYPE = 30
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::WIR>
        {
            enum
            {
                ENUM_TYPE = Record::WIR,
                TYPE = 2,
                SUBTYPE = 10
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::EPS>
        {
            enum
            {
                ENUM_TYPE = Record::EPS,
                TYPE = 20,
                SUBTYPE = 20
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::MIR>
        {
            enum
            {
                ENUM_TYPE = Record::MIR,
                TYPE = 1,
                SUBTYPE = 10
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::SDR>
        {
            enum
            {
                ENUM_TYPE = Record::SDR,
                TYPE = 1,
                SUBTYPE = 80
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::DTR>
        {
            enum
            {
                ENUM_TYPE = Record::DTR,
                TYPE = 50,
                SUBTYPE = 30
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::MRR>
        {
            enum
            {
                ENUM_TYPE = Record::MRR,
                TYPE = 1,
                SUBTYPE = 20
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::SBR>
        {
            enum
            {
                ENUM_TYPE = Record::SBR,
                TYPE = 1,
                SUBTYPE = 50
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::MPR>
        {
            enum
            {
                ENUM_TYPE = Record::MPR,
                TYPE = 15,
                SUBTYPE = 15
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::HBR>
        {
            enum
            {
                ENUM_TYPE = Record::HBR,
                TYPE = 1,
                SUBTYPE = 40
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::PTR>
        {
            enum
            {
                ENUM_TYPE = Record::PTR,
                TYPE = 15,
                SUBTYPE = 10
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::PLR>
        {
            enum
            {
                ENUM_TYPE = Record::PLR,
                TYPE = 1,
                SUBTYPE = 63
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::RDR>
        {
            enum
            {
                ENUM_TYPE = Record::RDR,
                TYPE = 1,
                SUBTYPE = 70
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::WRR>
        {
            enum
            {
                ENUM_TYPE = Record::WRR,
                TYPE = 2,
                SUBTYPE = 20
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::FAR>
        {
            enum
            {
                ENUM_TYPE = Record::FAR,
                TYPE = 0,
                SUBTYPE = 10
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::FTR>
        {
            enum
            {
                ENUM_TYPE = Record::FTR,
                TYPE = 15,
                SUBTYPE = 20
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::WCR>
        {
            enum
            {
                ENUM_TYPE = Record::WCR,
                TYPE = 2,
                SUBTYPE = 30
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::GDR>
        {
            enum
            {
                ENUM_TYPE = Record::GDR,
                TYPE = 50,
                SUBTYPE = 10
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::BPS>
        {
            enum
            {
                ENUM_TYPE = Record::BPS,
                TYPE = 20,
                SUBTYPE = 10
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::VUR>
        {
            enum
            {
                ENUM_TYPE = Record::VUR,
                TYPE = 0,
                SUBTYPE = 30
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::PSR>
        {
            enum
            {
                ENUM_TYPE = Record::PSR,
                TYPE = 1,
                SUBTYPE = 90
            };
        };
    
        template<> struct STDFv4RecordTraits<Record::STR>
        {
            enum
            {
                ENUM_TYPE = Record::STR,
                TYPE = 15,
                SUBTYPE = 30
            };
        };
    }
}

