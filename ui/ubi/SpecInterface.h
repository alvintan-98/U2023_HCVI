#include "uipc/UipcClient.h"
#include "uipc/UipcException.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcTraits.h"
#include <string>
#include <vector>

#pragma once

#ifndef SUPPORTS_OVERRIDE_AND_CONSTEXPR
#if __linux__ && !defined(__clang__)
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR ((__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__) > 40600)
#else
#define SUPPORTS_OVERRIDE_AND_CONSTEXPR 1
#endif
#endif
#ifndef CLASS_MEMBER_OVERRIDE
#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
#define CLASS_MEMBER_OVERRIDE override
#else
#define CLASS_MEMBER_OVERRIDE
#endif
#endif

#include "CommonInterface.h"
#include "BaseSymbolInterface.h"
namespace LTXC
{
    namespace UBI
    {
        struct CategoryValue
        {
            bool IsInherited;
            LTXC::UBI::ExpressionValue Value;

            CategoryValue();
            CategoryValue(const CategoryValue&);
            CategoryValue(bool IsInherited, const LTXC::UBI::ExpressionValue &Value);
            CategoryValue& operator=(const CategoryValue&);
        };

        struct CategoryParameter
        {
            LTXC::UBI::CategoryValue Min;
            LTXC::UBI::CategoryValue Max;
            LTXC::UBI::CategoryValue Typ;

            CategoryParameter();
            CategoryParameter(const CategoryParameter&);
            CategoryParameter(const LTXC::UBI::CategoryValue &Min, const LTXC::UBI::CategoryValue &Max, const LTXC::UBI::CategoryValue &Typ);
            CategoryParameter& operator=(const CategoryParameter&);
        };

        struct Parameter : public BaseDataType
        {
            int32_t MaskedItem;
            bool IsActiveMasked;
            bool IsBlankRow;
            LTXC::UBI::CategoryValue Selected;
            LTXC::UBI::CategoryValue Measured;
            std::vector<LTXC::UBI::CategoryParameter> CategoryValues;

            Parameter();
            Parameter(const Parameter&);
            Parameter(int32_t MaskedItem, bool IsActiveMasked, bool IsBlankRow, const LTXC::UBI::CategoryValue &Selected, const LTXC::UBI::CategoryValue &Measured, const std::vector<LTXC::UBI::CategoryParameter> &CategoryValues);
            Parameter& operator=(const Parameter&);
        };

        struct SpecMasks
        {
            std::vector<std::string> Masks;
            std::string ActiveMask;

            SpecMasks();
            SpecMasks(const SpecMasks&);
            SpecMasks(const std::vector<std::string> &Masks, const std::string &ActiveMask);
            SpecMasks& operator=(const SpecMasks&);
        };

        struct AllSpecData : public BaseDataType
        {
            int32_t ActiveCatNum;
            std::vector<std::string> CatNames;
            std::vector<int32_t> CatInhPars;
            std::vector<LTXC::UBI::Parameter> Parameters;

            AllSpecData();
            AllSpecData(const AllSpecData&);
            AllSpecData(int32_t ActiveCatNum, const std::vector<std::string> &CatNames, const std::vector<int32_t> &CatInhPars, const std::vector<LTXC::UBI::Parameter> &Parameters);
            AllSpecData& operator=(const AllSpecData&);
        };

        class UBISpec : public UBIBaseSymbol
        {
        public:
            UBISpec();
            UBISpec(LTXC::Uipc::RemoteServer &comms, const std::string &name);
            UBISpec(const LTXC::Uipc::Object &obj);
            UBISpec &operator=(const LTXC::Uipc::Object &obj);
            virtual ~UBISpec();

            static const uint32_t uipcClassId = 484235930U;

            /**
            Get API
            */
            LTXC::UBI::AllSpecData GetData(const LTXC::UBI::GetDataContext &context); 
            LTXC::UBI::SpecMasks GetMasksOfSpec(); 
            /**
            Set API
            */
            void SetCell(int32_t row, int32_t column, const std::string &str); 
            void SetActiveMask(const std::string &maskName); 
            void SetMask(int32_t row, int32_t ui_col); 
            void SetFixedMask(int32_t row, int32_t ui_col); 
            void SetMaskForColumn(int32_t ui_col); 
            /**
            category operations
            */
            void InsertCategory(int32_t catNum); 
            void RenameCategory(int32_t catNum, const std::string &str); 
            void DeleteCategory(int32_t catNum); 
            void SetActiveCategory(int32_t catNum); 
            void InheritFromCategory(const std::string &fromName, const std::string &toName); 
            void UninheritFromCategory(const std::string &catName, const std::string &catInhParName); 
        };

        class UBISpecServant : virtual public UBIBaseSymbolServant
        {
        public:
            UBISpecServant();
            virtual ~UBISpecServant();

            static const uint32_t uipcClassId = 484235930U;
            virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

            /**
            Get API
            */
            virtual LTXC::UBI::AllSpecData GetData(LTXC::UBI::GetDataContext &&/* context*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual LTXC::UBI::SpecMasks GetMasksOfSpec() { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            Set API
            */
            virtual void SetCell(int32_t /* row*/ , int32_t /* column*/ , std::string &&/* str*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetActiveMask(std::string &&/* maskName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetMask(int32_t /* row*/ , int32_t /* ui_col*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetFixedMask(int32_t /* row*/ , int32_t /* ui_col*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetMaskForColumn(int32_t /* ui_col*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            /**
            category operations
            */
            virtual void InsertCategory(int32_t /* catNum*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void RenameCategory(int32_t /* catNum*/ , std::string &&/* str*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void DeleteCategory(int32_t /* catNum*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void SetActiveCategory(int32_t /* catNum*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void InheritFromCategory(std::string &&/* fromName*/ , std::string &&/* toName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }
            virtual void UninheritFromCategory(std::string &&/* catName*/ , std::string &&/* catInhParName*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

            UBISpecServant(const UBISpecServant &) = delete;
            UBISpecServant &operator=(const UBISpecServant &) = delete;

        protected:
            virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
            virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
        };

    }

}

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::CategoryValue &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::CategoryValue &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::CategoryValue> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::CategoryValue";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::CategoryValue & obj, Func && func)
            {
                func("IsInherited", obj.IsInherited);
                func("Value", obj.Value);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::CategoryParameter &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::CategoryParameter &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::CategoryParameter> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::CategoryParameter";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::CategoryParameter & obj, Func && func)
            {
                func("Min", obj.Min);
                func("Max", obj.Max);
                func("Typ", obj.Typ);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::Parameter &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::Parameter &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::Parameter> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::Parameter";
            static const size_t numElements = 6;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::Parameter & obj, Func && func)
            {
                func("MaskedItem", obj.MaskedItem);
                func("IsActiveMasked", obj.IsActiveMasked);
                func("IsBlankRow", obj.IsBlankRow);
                func("Selected", obj.Selected);
                func("Measured", obj.Measured);
                func("CategoryValues", obj.CategoryValues);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::SpecMasks &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::SpecMasks &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::SpecMasks> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::SpecMasks";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::SpecMasks & obj, Func && func)
            {
                func("Masks", obj.Masks);
                func("ActiveMask", obj.ActiveMask);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllSpecData &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllSpecData &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::AllSpecData> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::AllSpecData";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::UBI::AllSpecData & obj, Func && func)
            {
                func("ActiveCatNum", obj.ActiveCatNum);
                func("CatNames", obj.CatNames);
                func("CatInhPars", obj.CatInhPars);
                func("Parameters", obj.Parameters);
            }
        };
    }
}
#endif

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::UBI::UBISpec> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::UBI::UBISpec";
            static const size_t numElements = 13;
            static constexpr const char * names[13] = { "GetData", "GetMasksOfSpec", "SetCell", "SetActiveMask", "SetMask", "SetFixedMask", "SetMaskForColumn", "InsertCategory", "RenameCategory", "DeleteCategory", "SetActiveCategory", "InheritFromCategory", "UninheritFromCategory", };
        };
    }
}
#endif

