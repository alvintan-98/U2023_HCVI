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

namespace LTXC
{
    namespace Uipc
    {
        namespace SVs
        {
            class Object : public LTXC::Uipc::Client
            {
            public:
                Object();
                Object(LTXC::Uipc::RemoteServer &comms, const std::string &name);
                Object(const LTXC::Uipc::Object &obj);
                Object &operator=(const LTXC::Uipc::Object &obj);
                virtual ~Object();

                static const uint32_t uipcClassId = 2491176889U;
            };

            class ObjectServant : virtual public LTXC::Uipc::Servant
            {
            public:
                ObjectServant();
                virtual ~ObjectServant();

                static const uint32_t uipcClassId = 2491176889U;
                virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

                ObjectServant(const ObjectServant &) = delete;
                ObjectServant &operator=(const ObjectServant &) = delete;

            protected:
                virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
                virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
            };

            enum class TYPE
            {
                TYPE_NONE, ///< uninitialized type
                TYPE_INT, ///< Int variations
                TYPE_UINT, ///< Unsigned variations
                TYPE_FLOAT, ///< Float variations
                TYPE_BOOL, ///< Bool variations
                TYPE_STRING, ///< String variations
                TYPE_PIN, ///< Pin variations
                TYPE_OBJECT, ///< Object variations
                TYPE_ENUM, ///< Enum variations
                TYPE_ARRAY_OF ///< ArrayOf structured variables
            };
            #if !defined(_MSC_VER) || _MSC_VER > 1900
            inline bool operator<(TYPE lh,TYPE rh)
            {
                return static_cast<size_t>(lh) < static_cast<size_t>(rh);
            }
            #endif

            enum class CONFIG
            {
                CONFIG_NONE, ///< uninitialized config
                CONFIG_SCALAR_S, ///< scalar value, single site
                CONFIG_SCALAR_M, ///< scalar value, multisite capable
                CONFIG_ARRAY_S1D, ///< one dimensional array, single site
                CONFIG_ARRAY_M1D, ///< one dimensional array, multisite capable
                CONFIG_ARRAY_S2D, ///< two dimensional array, single site
                CONFIG_ARRAY_M2D, ///< two dimensional array, multisite capable
                CONFIG_ARRAY_S3D, ///< three dimensional array, single site
                CONFIG_ARRAY_M3D, ///< three dimensional array, multisite capable
                CONFIG_LIST_S, ///< one dimensional list, single site
                CONFIG_LIST_M ///< one dimensional list, multisite capable
            };
            #if !defined(_MSC_VER) || _MSC_VER > 1900
            inline bool operator<(CONFIG lh,CONFIG rh)
            {
                return static_cast<size_t>(lh) < static_cast<size_t>(rh);
            }
            #endif

            struct PinML
            {
                std::string name;
                std::vector<std::string> pins;

                PinML();
                PinML(const PinML&);
                PinML(const std::string &name, const std::vector<std::string> &pins);
                PinML& operator=(const PinML&);
            };

            struct notset
            {

                notset();
                notset(const notset&);
                notset& operator=(const notset&);
            };

            class ValueUnion
            {
            public:
                ValueUnion();

                LTXC::Uipc::SVs::notset &na();
                const LTXC::Uipc::SVs::notset &na() const;
                void na(const LTXC::Uipc::SVs::notset &value);
                void na(LTXC::Uipc::SVs::notset &&value);
                bool &bv();
                bool bv() const;
                void bv(bool value);
                int32_t &iv();
                int32_t iv() const;
                void iv(int32_t value);
                uint32_t &uv();
                uint32_t uv() const;
                void uv(uint32_t value);
                double &dv();
                double dv() const;
                void dv(double value);
                std::string &sv();
                const std::string &sv() const;
                void sv(const std::string &value);
                void sv(std::string &&value);
                LTXC::Uipc::SVs::Object &ov();
                const LTXC::Uipc::SVs::Object &ov() const;
                void ov(const LTXC::Uipc::SVs::Object &value);
                void ov(LTXC::Uipc::SVs::Object &&value);
                LTXC::Uipc::SVs::PinML &pv();
                const LTXC::Uipc::SVs::PinML &pv() const;
                void pv(const LTXC::Uipc::SVs::PinML &value);
                void pv(LTXC::Uipc::SVs::PinML &&value);
                std::vector<bool> &ba();
                const std::vector<bool> &ba() const;
                void ba(const std::vector<bool> &value);
                void ba(std::vector<bool> &&value);
                std::vector<int32_t> &ia();
                const std::vector<int32_t> &ia() const;
                void ia(const std::vector<int32_t> &value);
                void ia(std::vector<int32_t> &&value);
                std::vector<uint32_t> &ua();
                const std::vector<uint32_t> &ua() const;
                void ua(const std::vector<uint32_t> &value);
                void ua(std::vector<uint32_t> &&value);
                std::vector<double> &da();
                const std::vector<double> &da() const;
                void da(const std::vector<double> &value);
                void da(std::vector<double> &&value);
                std::vector<std::string> &sa();
                const std::vector<std::string> &sa() const;
                void sa(const std::vector<std::string> &value);
                void sa(std::vector<std::string> &&value);
                std::vector<LTXC::Uipc::SVs::Object> &oa();
                const std::vector<LTXC::Uipc::SVs::Object> &oa() const;
                void oa(const std::vector<LTXC::Uipc::SVs::Object> &value);
                void oa(std::vector<LTXC::Uipc::SVs::Object> &&value);

                enum class UipcMember
                {
                    na, 
                    bv, 
                    iv, 
                    uv, 
                    dv, 
                    sv, 
                    ov, 
                    pv, 
                    ba, 
                    ia, 
                    ua, 
                    da, 
                    sa, 
                    oa
                };

                UipcMember uipcGetWhichMember() const;
                void uipcEncode(LTXC::Uipc::Comms *comms) const;
                void uipcDecode(LTXC::Uipc::Comms *comms);

            private:
                UipcMember uipcWhichMember;

                LTXC::Uipc::SVs::notset naUipcValue;
                bool bvUipcValue;
                int32_t ivUipcValue;
                uint32_t uvUipcValue;
                double dvUipcValue;
                std::string svUipcValue;
                LTXC::Uipc::SVs::Object ovUipcValue;
                LTXC::Uipc::SVs::PinML pvUipcValue;
                std::vector<bool> baUipcValue;
                std::vector<int32_t> iaUipcValue;
                std::vector<uint32_t> uaUipcValue;
                std::vector<double> daUipcValue;
                std::vector<std::string> saUipcValue;
                std::vector<LTXC::Uipc::SVs::Object> oaUipcValue;
            };

            struct Site
            {
                uint32_t site;
                LTXC::Uipc::SVs::ValueUnion value;
                std::vector<uint64_t> dims; ///< MLs can be a different size per site
                bool isVoid;

                Site();
                Site(const Site&);
                Site(uint32_t site, const LTXC::Uipc::SVs::ValueUnion &value, const std::vector<uint64_t> &dims, bool isVoid);
                Site& operator=(const Site&);
            };

            struct Var
            {
                LTXC::Uipc::SVs::TYPE type;
                LTXC::Uipc::SVs::CONFIG cfg;
                std::vector<uint64_t> dims;
                std::vector<LTXC::Uipc::SVs::Site> sites;
                LTXC::Uipc::SVs::ValueUnion value;
                bool isVoid;

                Var();
                Var(const Var&);
                Var(LTXC::Uipc::SVs::TYPE type, LTXC::Uipc::SVs::CONFIG cfg, const std::vector<uint64_t> &dims, const std::vector<LTXC::Uipc::SVs::Site> &sites, const LTXC::Uipc::SVs::ValueUnion &value, bool isVoid);
                Var& operator=(const Var&);
            };

            struct BasicVar
            {
                std::vector<LTXC::Uipc::SVs::BasicVar> arrayOfData;
                LTXC::Uipc::SVs::Var data;
                LTXC::Uipc::SVs::TYPE arrayType; ///< will be NONE unless type is ARRAY_OF

                BasicVar();
                BasicVar(const BasicVar&);
                BasicVar(const std::vector<LTXC::Uipc::SVs::BasicVar> &arrayOfData, const LTXC::Uipc::SVs::Var &data, LTXC::Uipc::SVs::TYPE arrayType);
                BasicVar& operator=(const BasicVar&);
            };

            class BasicVarCom : public LTXC::Uipc::Client
            {
            public:
                BasicVarCom();
                BasicVarCom(LTXC::Uipc::RemoteServer &comms, const std::string &name);
                BasicVarCom(const LTXC::Uipc::Object &obj);
                BasicVarCom &operator=(const LTXC::Uipc::Object &obj);
                virtual ~BasicVarCom();

                static const uint32_t uipcClassId = 1044162795U;

                LTXC::Uipc::SVs::BasicVar get(const std::string &input); 
            };

            class BasicVarComServant : virtual public LTXC::Uipc::Servant
            {
            public:
                BasicVarComServant();
                virtual ~BasicVarComServant();

                static const uint32_t uipcClassId = 1044162795U;
                virtual std::vector<uint32_t> uipcGetParentClassIds() const CLASS_MEMBER_OVERRIDE;

                virtual LTXC::Uipc::SVs::BasicVar get(std::string &&/* input*/ ) { throw LTXC::Uipc::NotImplementedException (std::string(__FUNCTION__) + " has not been implemented."); }

                BasicVarComServant(const BasicVarComServant &) = delete;
                BasicVarComServant &operator=(const BasicVarComServant &) = delete;

            protected:
                virtual bool uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId) CLASS_MEMBER_OVERRIDE;
                virtual void uipcGetInterfaceMethods(std::vector<std::string> &methods) CLASS_MEMBER_OVERRIDE;
            };

        }

    }

}

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uipc::SVs::Object> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uipc::SVs::Object";
            static const size_t numElements = 0;
            static constexpr const char * names[1] = { };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::TYPE arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::TYPE &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uipc::SVs::TYPE> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uipc::SVs::TYPE";
            static const size_t numElements = 10;
            static constexpr const char * names[10] = { "TYPE_NONE", "TYPE_INT", "TYPE_UINT", "TYPE_FLOAT", "TYPE_BOOL", "TYPE_STRING", "TYPE_PIN", "TYPE_OBJECT", "TYPE_ENUM", "TYPE_ARRAY_OF", };
        };
    }
}
#endif

extern void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::CONFIG arg);
extern void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::CONFIG &result);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uipc::SVs::CONFIG> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uipc::SVs::CONFIG";
            static const size_t numElements = 11;
            static constexpr const char * names[11] = { "CONFIG_NONE", "CONFIG_SCALAR_S", "CONFIG_SCALAR_M", "CONFIG_ARRAY_S1D", "CONFIG_ARRAY_M1D", "CONFIG_ARRAY_S2D", "CONFIG_ARRAY_M2D", "CONFIG_ARRAY_S3D", "CONFIG_ARRAY_M3D", "CONFIG_LIST_S", "CONFIG_LIST_M", };
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uipc::SVs::PinML &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::PinML &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uipc::SVs::PinML> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uipc::SVs::PinML";
            static const size_t numElements = 2;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uipc::SVs::PinML & obj, Func && func)
            {
                func("name", obj.name);
                func("pins", obj.pins);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uipc::SVs::notset &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::notset &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uipc::SVs::notset> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uipc::SVs::notset";
            static const size_t numElements = 0;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uipc::SVs::notset & obj, Func && func)
            {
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
        template <> struct traits< ::LTXC::Uipc::SVs::ValueUnion> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uipc::SVs::ValueUnion";
            static const size_t numElements = 14;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uipc::SVs::ValueUnion & obj, Func && func)
            {
                switch(obj.uipcGetWhichMember())
                {
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::na:
                        func("na", obj.na());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::bv:
                        func("bv", obj.bv());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::iv:
                        func("iv", obj.iv());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::uv:
                        func("uv", obj.uv());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::dv:
                        func("dv", obj.dv());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::sv:
                        func("sv", obj.sv());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::ov:
                        func("ov", obj.ov());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::pv:
                        func("pv", obj.pv());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::ba:
                        func("ba", obj.ba());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::ia:
                        func("ia", obj.ia());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::ua:
                        func("ua", obj.ua());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::da:
                        func("da", obj.da());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::sa:
                        func("sa", obj.sa());
                        break;
                    case ::LTXC::Uipc::SVs::ValueUnion::UipcMember::oa:
                        func("oa", obj.oa());
                        break;
                }
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uipc::SVs::Site &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::Site &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uipc::SVs::Site> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uipc::SVs::Site";
            static const size_t numElements = 4;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uipc::SVs::Site & obj, Func && func)
            {
                func("site", obj.site);
                func("value", obj.value);
                func("dims", obj.dims);
                func("isVoid", obj.isVoid);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uipc::SVs::Var &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::Var &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uipc::SVs::Var> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uipc::SVs::Var";
            static const size_t numElements = 6;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uipc::SVs::Var & obj, Func && func)
            {
                func("type", obj.type);
                func("cfg", obj.cfg);
                func("dims", obj.dims);
                func("sites", obj.sites);
                func("value", obj.value);
                func("isVoid", obj.isVoid);
            }
        };
    }
}
#endif

extern void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::Uipc::SVs::BasicVar &arg);
extern void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::Uipc::SVs::BasicVar &arg);

#if SUPPORTS_OVERRIDE_AND_CONSTEXPR
namespace LTXC
{
    namespace Uipc
    {
        template <> struct traits< ::LTXC::Uipc::SVs::BasicVar> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uipc::SVs::BasicVar";
            static const size_t numElements = 3;
            template<class Func>
            static constexpr void apply(const ::LTXC::Uipc::SVs::BasicVar & obj, Func && func)
            {
                func("arrayOfData", obj.arrayOfData);
                func("data", obj.data);
                func("arrayType", obj.arrayType);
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
        template <> struct traits< ::LTXC::Uipc::SVs::BasicVarCom> : std::true_type
        {
        public:
            static constexpr const char * name = "LTXC::Uipc::SVs::BasicVarCom";
            static const size_t numElements = 1;
            static constexpr const char * names[1] = { "get", };
        };
    }
}
#endif

