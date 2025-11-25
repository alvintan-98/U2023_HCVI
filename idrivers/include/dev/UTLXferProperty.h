#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//  This file defines a generic property transfer interface
//    The developer needs to implement the XferPropInfo::Helper class with the fillInfo interface.
//    This is the worker class which needs to find the associated property and utl_IPinML to xfer the call to
#include "UTLPropertyManager.h"
#include "UTLPropertyS.h"
#include "UTLPropertyM.h"
#include "UTLPropertyPM1D.h"
#include "UTLPropertyPM2D.h"

namespace UTL{

    //------------------------------------------------------------------------------------------------------
	class XferPropInfo { // Stack based object with Property Transfer Information.
    public:
        struct XferPins {
            const UTL::PinML *pinML;
            const utl_IPinML *iPins;
            XferPins(): pinML(0), iPins(&utl_IPinML::NullIPinML()) {}
            XferPins(const utl_IPinML &p): pinML(0), iPins(&p) {}
        };

        class Helper {
        protected:
            void setToDriver(XferPropInfo&, UTL_DRIVER*) const;
            void setToProp  (XferPropInfo&, UTL_PROPERTY*) const;
            void setToHwType(XferPropInfo&, int) const;
            XferPins &accessPins(XferPropInfo&) const;
        public:  // Helper to stuff XferPropInfo data.
            Helper();
            virtual ~Helper();
            Helper(const Helper&) = delete;
            Helper &operator=(const Helper&) = delete;

            virtual bool isXferNeeded(const XferPropInfo&) const =0;
            virtual void fillInfo(XferPropInfo&) const =0;
            virtual std::ostream *displayOverhead() const { return 0; }
        };
        //--------------------------------------------------------------------------

        XferPropInfo(const Helper&, const UTL_PROPERTY *fromProp, const char*, int h=-1, bool alwaysFill=false);
        XferPropInfo(const Helper&, const UTL_PROPERTY *fromProp, const char*, const utl_IPinML&, bool alwaysFill=false);
        XferPropInfo(const XferPropInfo&) = delete;            // No copies.
        XferPropInfo &operator=(const XferPropInfo&) = delete; // No assignment.
        ~XferPropInfo(); // Non virtual

        LTXC::Core::HWContext &hwContext() const { return _hwContext; }
        const Helper          &getHelper() const { return _helper; }
        const char           *methodName() const { return _mthdName; }
        const UTL_PROPERTY     *fromProp() const { return _fromProp; }
        UTL_PROPERTY_MANAGER    *propMgr() const { return _propMgr; }
        UTL_DRIVER             *toDriver() const { return _toDriver; }
        UTL_PROPERTY             *toProp() const { return _toProp; }
        const UTL::PinML       *getPinML() const { return _pins.pinML; }
        const utl_IPinML      &getIPinML() const { return *_pins.iPins; }
        int                    getHwType() const { return _hwType; }

        bool                isXferNeeded() const { return _toProp != 0; }

        void tagC() { _tagC.tag(); }
        void tagE() { _tagE.tag(); }

        //--------------------------------------------------------------------------
        // Error support.  All throw UTL_REPORT_ERROR.
        void genPropError() const;
        void genTypeError() const;
        void genPinsError() const;
        //--------------------------------------------------------------------------
    private:
        LTXC::Cosmos::CpuTickTime _startTag; // MUSTBE first class member item, for overhead checking.
        LTXC::Core::HWContext &_hwContext; // HWContext for current thread.
        const Helper          &_helper;
        const char            *_mthdName;
        const UTL_PROPERTY    *_fromProp;
        UTL_PROPERTY_MANAGER  *_propMgr;
        UTL_DRIVER            *_toDriver;
        UTL_PROPERTY          *_toProp; 
        int                    _hwType;
        XferPins               _pins;
        LTXC::Cosmos::CpuTickTime _tagA; // XferPropInfo instantiation.
        LTXC::Cosmos::CpuTickTime _tagB; // XferPropInfo construction (via Helper.fillInfo);
        LTXC::Cosmos::CpuTickTime _tagC; // XferStack construction.
        LTXC::Cosmos::CpuTickTime _tagE; // XferStack destruction.
    };

    //------------------------------------------------------------------------------------------------------
    //------------------------------------------------------------------------------------------------------
    // This object lives on the stack for the duration of the transfer Call.
    //  It's job is to first instantiate the XferPropInfo which the Helper fills in the data.
    //   Then it stuffs the PropertyManager Context(thread) for the current Driver / PinML info.
    //    This allows the UTL_PROPERTY_MANAGER::GetDriver() method to return xfer "to" driver.
    //    The original user PinML is by default brought forward so this is available from
    //     UTL_PROPERTY_MANAGER::GetCurrentPins().  The helper can alter this as needed.
    //  When the stackContext is destroyed, the prior UTL_PROPERTY_MANAGER context info is restored.
    class XferStackContext { 
        XferPropInfo &_xInfo; // Must be first for Xfer info filled in by helper.
        UTL_PROPERTY_MANAGER::StuffContext _cStuffer; // Stuffs PinML & XferDriver into PropMgr-ThreadContext.        UTL_PROPERTY_MANAGER::StuffContext _cStuffer; // Stuffs PinML & XferDriver into PropMgr-ThreadContext.
    public:
        XferStackContext(XferPropInfo&);
        XferStackContext(const XferStackContext&) = delete;           // No copies
        XferStackContext operator&(const XferStackContext&) = delete; // No assignment
        virtual ~XferStackContext();

        const XferPropInfo &getInfo() const { return _xInfo; }
        const utl_IPinML   &getPins() const { return _xInfo.getIPinML(); }
        int               getHwType() const { return _xInfo.getHwType(); }
    };

	template <typename PropType>
        class XferPropTypeCtxt : public XferStackContext { // This object lives on the stack for the duration of the transfer Call.
    public:
        XferPropTypeCtxt(XferPropInfo &i): XferStackContext(i) {
            }
        XferPropTypeCtxt(const XferPropTypeCtxt&) = delete;           // No copies
        XferPropTypeCtxt operator&(const XferPropTypeCtxt&) = delete; // No assignment
        virtual ~XferPropTypeCtxt() {}

        operator     bool() const { return getInfo().toProp() != 0; }
        PropType *getProp() const { return static_cast<PropType*>(getInfo().toProp()); }
    };

    //------------------------------------------------------------------------------------------------------
    //------------------------------------------------------------------------------------------------------
    // Xfer_Base: Non-pin based properties.
	template <typename Tvalue, typename Tcache, typename UtlPropType>
		class Xfer_Base : public UtlPropType { 
        const XferPropInfo::Helper &_xferHelper;
    protected:
        typedef XferPropTypeCtxt<UtlPropType> XferTInfo;
        const XferPropInfo::Helper &getHelper() const { return _xferHelper; }
    public:
        Xfer_Base(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xHlp) :
            UtlPropType(propId, propDesc), _xferHelper(xHlp) { // Constructor for non-cache properties
        }
        Xfer_Base(int propId, UTL_PROPERTY_DESCRIPTION propDesc, Tcache init, const XferPropInfo::Helper &xHlp) :
            UtlPropType(propId, propDesc, init), _xferHelper(xHlp) { // Constructor for cache based properties.
        }
        virtual ~Xfer_Base() {}

        virtual bool doXfer(const XferPropInfo &i) const { return i.isXferNeeded(); }
        
        virtual void InitializeCache(const int instance = -1) {
            XferPropInfo xInfo(getHelper(), this, "InitializeCache");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->InitializeCache(instance);  // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_InitCacheI::InitializeCache(instance);
        }
        virtual void SetCacheDirty() {
            XferPropInfo xInfo(getHelper(), this, "SetCacheDirty");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->SetCacheDirty(); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_SetCacheDirtyE::SetCacheDirty();
        }
        virtual void SetCacheDirty(const utl_IPinML& pins) {
            XferPropInfo xInfo(getHelper(), this, "SetCacheDirty(IPinML)", pins);
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->SetCacheDirty(tInfo.getPins()); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_SetCacheDirtyIPin::SetCacheDirty(pins);
        }
        virtual void GetCacheDirty(UTL::BoolS& val) {
            XferPropInfo xInfo(getHelper(), this, "GetCacheDirty(BoolS)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->GetCacheDirty(val);  // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_GetCacheDirtyBoolS::GetCacheDirty(val);
        }
        virtual void GetCacheDirty(UTL::BoolM& val) {
            XferPropInfo xInfo(getHelper(), this, "GetCacheDirty(BoolM)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->GetCacheDirty(val); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_GetCacheDirtyBoolM::GetCacheDirty(val);
        }
        virtual void GetCacheDirty(const utl_IPinML& pins, UTL::BoolM1D& val) {
            XferPropInfo xInfo(getHelper(), this, "GetCacheDirty(IPinML,BoolM1D)", pins);
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->GetCacheDirty(tInfo.getPins(),val); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_GetCacheDirtyIPinBoolM::GetCacheDirty(pins,val);
        }
        virtual UTL::StringS GetText() {
            XferPropInfo xInfo(getHelper(), this, "GetText()");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    return tInfo.getInfo().toProp()->GetText(); // Go to baseclass for full virtual support
                return "<not applicable>";
            }
            else return UtlPropType::Impl_GetTextE::GetText();
        }
        virtual UTL::StringS GetText(const utl_IPinML& pins) {
            XferPropInfo xInfo(getHelper(), this, "GetText(IPinML)", pins);
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    return tInfo.getInfo().toProp()->GetText(tInfo.getPins()); // Go to baseclass for full virtual support
                return "<not applicable>";
            }
            else return UtlPropType::Impl_GetTextIPin::GetText(pins);
        }
        virtual void InitConcurrentPropertyCache(void) {
            XferPropInfo xInfo(getHelper(), this, "InitConcurrentPropertyCache()");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->InitConcurrentPropertyCache(); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_InitConcPropCacheE::InitConcurrentPropertyCache();
        }
        virtual void Get(Tvalue& val) {
            XferPropInfo xInfo(getHelper(), this, "Get(val)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getProp()->Get(val);
            }
            else UtlPropType::Get(val);
        }
        virtual bool Validate(const Tvalue& val) const {
            XferPropInfo xInfo(getHelper(), this, "Validate(val)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    return tInfo.getProp()->Validate(val);
                return false;
            }
            else return UtlPropType::Validate(val);
        }
        virtual void SetCache(const Tvalue& val) {
            XferPropInfo xInfo(getHelper(), this, "SetCache(val)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getProp()->SetCache(val);
            }
            else UtlPropType::SetCache(val);
        }
        virtual void SetUnitsIfUndefined(Tvalue& val, const UTL::StringS& unit) const {
            XferPropInfo xInfo(getHelper(), this, "SetUnitsIfUndefined(val,unit)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getProp()->SetUnitsIfUndefined(val, unit);
            }
            else UtlPropType::SetUnitsIfUndefined(val, unit);
        }
        virtual void Read(Tvalue& val) { 
            // Read needs subClass impl. Base always transfers when called.
            XferPropInfo xInfo(getHelper(), this, "Read(val)", -1, true);
            XferTInfo tInfo(xInfo);
            if (tInfo)
                tInfo.getProp()->Read(val);
        }
        virtual void Write(const Tvalue& val) {
            // Write needs subClass impl. Base always transfers when called.
            XferPropInfo xInfo(getHelper(), this, "Write(val)", -1, true);
            XferTInfo tInfo(xInfo);
            if (tInfo)
                tInfo.getProp()->Write(val);
        }
    };
    //------------------------------------------------------------------------------
    class Xfer_PROPERTY_INT : public Xfer_Base<int, int, UTL_PROPERTY_INT> {
    public:
        Xfer_PROPERTY_INT(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<int,int,UTL_PROPERTY_INT>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_STRUCT : public Xfer_Base<UTL_GENERIC_STRUCT, int, UTL_PROPERTY_STRUCT> {
    public:
        Xfer_PROPERTY_STRUCT(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL_GENERIC_STRUCT,int,UTL_PROPERTY_STRUCT>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_PIN_M : public Xfer_Base<UTL::PinM, int, UTL_PROPERTY_PIN_M> {
    public:
        Xfer_PROPERTY_PIN_M(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::PinM,int,UTL_PROPERTY_PIN_M>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_PIN_ML : public Xfer_Base<UTL::PinML, int, UTL_PROPERTY_PIN_ML> {
    public:
        Xfer_PROPERTY_PIN_ML(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::PinML,int,UTL_PROPERTY_PIN_ML>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_BASICVAR_S : public Xfer_Base<UTL::BasicVar, int, UTL_PROPERTY_BASICVAR_S> {
    public:
        Xfer_PROPERTY_BASICVAR_S(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::BasicVar,int,UTL_PROPERTY_BASICVAR_S>(propId, propDesc, xfrHlpr) { 
        }
    };

    class Xfer_PROPERTY_BOOL_S1D : public Xfer_Base<UTL::BoolS1D, int, UTL_PROPERTY_BOOL_S1D> {
    public:
        Xfer_PROPERTY_BOOL_S1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::BoolS1D,int,UTL_PROPERTY_BOOL_S1D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_BOOL_S2D : public Xfer_Base<UTL::BoolS2D, int, UTL_PROPERTY_BOOL_S2D> {
    public:
        Xfer_PROPERTY_BOOL_S2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::BoolS2D,int,UTL_PROPERTY_BOOL_S2D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_STRING_S1D : public Xfer_Base<UTL::StringS1D, int, UTL_PROPERTY_STRING_S1D> {
    public:
        Xfer_PROPERTY_STRING_S1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::StringS1D,int,UTL_PROPERTY_STRING_S1D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_STRING_S2D : public Xfer_Base<UTL::StringS2D, int, UTL_PROPERTY_STRING_S2D> {
    public:
        Xfer_PROPERTY_STRING_S2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::StringS2D,int,UTL_PROPERTY_STRING_S2D>(propId, propDesc, xfrHlpr) { 
        }
    };

    template <typename Te> 
        class Xfer_PROPERTY_ENUM_S1D : public Xfer_Base<UTL::EnumS1D<Te>, int, UTL_PROPERTY_ENUM_S1D<Te> > {
    public:
        Xfer_PROPERTY_ENUM_S1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::EnumS1D<Te>,int,UTL_PROPERTY_ENUM_S1D<Te> >(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_BOOL_M1D : public Xfer_Base<UTL::BoolM1D, int, UTL_PROPERTY_BOOL_M1D> {
    public:
        Xfer_PROPERTY_BOOL_M1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::BoolM1D,int,UTL_PROPERTY_BOOL_M1D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_BOOL_M2D : public Xfer_Base<UTL::BoolM2D, int, UTL_PROPERTY_BOOL_M2D> {
    public:
        Xfer_PROPERTY_BOOL_M2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::BoolM2D,int,UTL_PROPERTY_BOOL_M2D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_STRING_M1D : public Xfer_Base<UTL::StringM1D, int, UTL_PROPERTY_STRING_M1D> {
    public:
        Xfer_PROPERTY_STRING_M1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::StringM1D,int,UTL_PROPERTY_STRING_M1D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_STRING_M2D : public Xfer_Base<UTL::StringM2D, int, UTL_PROPERTY_STRING_M2D> {
    public:
        Xfer_PROPERTY_STRING_M2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<UTL::StringM2D,int,UTL_PROPERTY_STRING_M2D>(propId, propDesc, xfrHlpr) { 
        }
	};

    //------------------------------------------------------------------------------------------
    // Simular to Base with cache.  Cache not accessed from top-level so Xfer_Base is ok to use 
    class Xfer_PROPERTY_BOOL_S : public Xfer_Base<UTL::BoolS, bool, UTL_PROPERTY_BOOL_S> {
    public:
        Xfer_PROPERTY_BOOL_S(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, bool init=false):
            Xfer_Base<UTL::BoolS,bool,UTL_PROPERTY_BOOL_S>(propId, propDesc, init, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_STRING_S : public Xfer_Base<UTL::StringS, const char*, UTL_PROPERTY_STRING_S> {
    public:
        Xfer_PROPERTY_STRING_S(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, const char* init=""):
            Xfer_Base<UTL::StringS,const char*,UTL_PROPERTY_STRING_S>(propId, propDesc, init, xfrHlpr) { 
        }
	};

    template <typename Te> 
        class Xfer_PROPERTY_ENUM_S : public Xfer_Base<UTL::EnumS<Te>, Te, UTL_PROPERTY_ENUM_S<Te> > {
    public:
        Xfer_PROPERTY_ENUM_S(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, Te init=Te(0)):
            Xfer_Base<UTL::EnumS<Te>,Te,UTL_PROPERTY_ENUM_S<Te> >(propId, propDesc, init, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_BOOL_M : public Xfer_Base<UTL::BoolM, bool, UTL_PROPERTY_BOOL_M> {
    public:
        Xfer_PROPERTY_BOOL_M(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, bool init=false):
            Xfer_Base<UTL::BoolM,bool,UTL_PROPERTY_BOOL_M>(propId, propDesc, init, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_STRING_M : public Xfer_Base<UTL::StringM, const char*, UTL_PROPERTY_STRING_M> {
    public:
        Xfer_PROPERTY_STRING_M(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, const char* init=""):
            Xfer_Base<UTL::StringM,const char*,UTL_PROPERTY_STRING_M>(propId, propDesc, init, xfrHlpr) { 
        }
	};

    template <typename Te> 
        class Xfer_PROPERTY_ENUM_M : public Xfer_Base<UTL::EnumM<Te>, Te, UTL_PROPERTY_ENUM_M<Te> > {
    public:
        Xfer_PROPERTY_ENUM_M(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, Te init=Te(0)):
            Xfer_Base<UTL::EnumM<Te>,Te,UTL_PROPERTY_ENUM_M<Te> >(propId, propDesc, init, xfrHlpr) { 
        }
	};

    //------------------------------------------------------------------------------------------
    // Numeric base, adds constraints.
    template <typename Tvalue, typename Tvalid, typename Tfund, typename UtlPropType>
        class Xfer_NumBase : public Xfer_Base<Tvalue, Tfund, UtlPropType> {
        typedef XferPropTypeCtxt<UtlPropType> XferTInfo;
        typedef Xfer_Base<Tvalue,Tfund,UtlPropType> BaseType;
    public:
        Xfer_NumBase(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<Tvalue,Tfund,UtlPropType>(propId, propDesc, xfrHlpr) { 
        }
        Xfer_NumBase(int propId, UTL_PROPERTY_DESCRIPTION propDesc, Tfund init, const XferPropInfo::Helper &xfrHlpr):
            Xfer_Base<Tvalue,Tfund,UtlPropType>(propId, propDesc, init, xfrHlpr) { // Cache version
        }

        virtual void GetConstraints(Tfund& mini, Tfund& maxi) const {
            // Constraint needs subClass impl. Base always transfers when called.
            XferPropInfo xInfo(BaseType::getHelper(), this, "GetConstraints(Tfund-min,max)", -1, true);
            XferTInfo tInfo(xInfo);
            if (tInfo)
                tInfo.getProp()->GetConstraints(mini, maxi);
        }
        virtual void GetConstraints(Tvalid& mini, Tvalid& maxi) const {
            // Constraint needs subclass impl. Base always transfers when called.
            XferPropInfo xInfo(BaseType::getHelper(), this, "GetConstraints(Tvalid-min,max)", -1, true);
            XferTInfo tInfo(xInfo);
            if (tInfo)
                tInfo.getProp()->GetConstraints(mini, maxi);
        }
    };

    class Xfer_PROPERTY_INT_S1D : public Xfer_NumBase<UTL::IntS1D, UTL::IntS, int, UTL_PROPERTY_INT_S1D> {
    public:
        Xfer_PROPERTY_INT_S1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::IntS1D,UTL::IntS,int,UTL_PROPERTY_INT_S1D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_INT_S2D : public Xfer_NumBase<UTL::IntS2D, UTL::IntS, int, UTL_PROPERTY_INT_S2D> {
    public:
        Xfer_PROPERTY_INT_S2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::IntS2D,UTL::IntS,int,UTL_PROPERTY_INT_S2D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_FLOAT_S1D : public Xfer_NumBase<UTL::FloatS1D, UTL::FloatS, double, UTL_PROPERTY_FLOAT_S1D> {
    public:
        Xfer_PROPERTY_FLOAT_S1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::FloatS1D,UTL::FloatS,double,UTL_PROPERTY_FLOAT_S1D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_FLOAT_S2D : public Xfer_NumBase<UTL::FloatS2D, UTL::FloatS, double, UTL_PROPERTY_FLOAT_S2D> {
    public:
        Xfer_PROPERTY_FLOAT_S2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::FloatS2D,UTL::FloatS,double,UTL_PROPERTY_FLOAT_S2D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_UNSIGNED_S1D : public Xfer_NumBase<UTL::UnsignedS1D, UTL::UnsignedS, unsigned int, UTL_PROPERTY_UNSIGNED_S1D> {
    public:
        Xfer_PROPERTY_UNSIGNED_S1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::UnsignedS1D,UTL::UnsignedS,unsigned int,UTL_PROPERTY_UNSIGNED_S1D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_UNSIGNED_S2D : public Xfer_NumBase<UTL::UnsignedS2D, UTL::UnsignedS, unsigned int, UTL_PROPERTY_UNSIGNED_S2D> {
    public:
        Xfer_PROPERTY_UNSIGNED_S2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::UnsignedS2D,UTL::UnsignedS,unsigned int,UTL_PROPERTY_UNSIGNED_S2D>(propId, propDesc, xfrHlpr) { 
        }
	};

    //------------------------------------------------------------------------------------------------
    // Simular to Base with cache.
    class Xfer_PROPERTY_INT_S : public Xfer_NumBase<UTL::IntS, UTL::IntS, int, UTL_PROPERTY_INT_S> {
    public:
        Xfer_PROPERTY_INT_S(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, int init=0):
            Xfer_NumBase<UTL::IntS,UTL::IntS,int,UTL_PROPERTY_INT_S>(propId, propDesc, init, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_FLOAT_S : public Xfer_NumBase<UTL::FloatS, UTL::FloatS, double, UTL_PROPERTY_FLOAT_S> {
    public:
        Xfer_PROPERTY_FLOAT_S(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, double init=0):
            Xfer_NumBase<UTL::FloatS,UTL::FloatS,double,UTL_PROPERTY_FLOAT_S>(propId, propDesc, init, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_UNSIGNED_S : public Xfer_NumBase<UTL::UnsignedS, UTL::UnsignedS, unsigned int, UTL_PROPERTY_UNSIGNED_S> {
    public:
        Xfer_PROPERTY_UNSIGNED_S(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, unsigned init=0):
            Xfer_NumBase<UTL::UnsignedS,UTL::UnsignedS,unsigned int,UTL_PROPERTY_UNSIGNED_S>(propId, propDesc, init, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_INT_M : public Xfer_NumBase<UTL::IntM, UTL::IntM, int, UTL_PROPERTY_INT_M> {
    public:
        Xfer_PROPERTY_INT_M(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, int init=0):
            Xfer_NumBase<UTL::IntM,UTL::IntM,int,UTL_PROPERTY_INT_M>(propId, propDesc, init, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_FLOAT_M : public Xfer_NumBase<UTL::FloatM, UTL::FloatM, double, UTL_PROPERTY_FLOAT_M> {
    public:
        Xfer_PROPERTY_FLOAT_M(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, double init=0):
            Xfer_NumBase<UTL::FloatM,UTL::FloatM,double,UTL_PROPERTY_FLOAT_M>(propId, propDesc, init, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_UNSIGNED_M : public Xfer_NumBase<UTL::UnsignedM, UTL::UnsignedM, unsigned int, UTL_PROPERTY_UNSIGNED_M> {
    public:
        Xfer_PROPERTY_UNSIGNED_M(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, unsigned init=0):
            Xfer_NumBase<UTL::UnsignedM,UTL::UnsignedM,unsigned int,UTL_PROPERTY_UNSIGNED_M>(propId, propDesc, init, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_INT_M1D : public Xfer_NumBase<UTL::IntM1D, UTL::IntM, int, UTL_PROPERTY_INT_M1D> {
    public:
        Xfer_PROPERTY_INT_M1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::IntM1D,UTL::IntM,int,UTL_PROPERTY_INT_M1D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_INT_M2D : public Xfer_NumBase<UTL::IntM2D, UTL::IntM, int, UTL_PROPERTY_INT_M2D> {
    public:
        Xfer_PROPERTY_INT_M2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::IntM2D,UTL::IntM,int,UTL_PROPERTY_INT_M2D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_FLOAT_M1D : public Xfer_NumBase<UTL::FloatM1D, UTL::FloatM, double, UTL_PROPERTY_FLOAT_M1D> {
    public:
        Xfer_PROPERTY_FLOAT_M1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::FloatM1D,UTL::FloatM,double,UTL_PROPERTY_FLOAT_M1D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_FLOAT_M2D : public Xfer_NumBase<UTL::FloatM2D, UTL::FloatM, double, UTL_PROPERTY_FLOAT_M2D> {
    public:
        Xfer_PROPERTY_FLOAT_M2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::FloatM2D,UTL::FloatM,double,UTL_PROPERTY_FLOAT_M2D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_UNSIGNED_M1D : public Xfer_NumBase<UTL::UnsignedM1D, UTL::UnsignedM, unsigned int, UTL_PROPERTY_UNSIGNED_M1D> {
    public:
        Xfer_PROPERTY_UNSIGNED_M1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::UnsignedM1D,UTL::UnsignedM,unsigned int,UTL_PROPERTY_UNSIGNED_M1D>(propId, propDesc, xfrHlpr) { 
        }
	};

    class Xfer_PROPERTY_UNSIGNED_M2D : public Xfer_NumBase<UTL::UnsignedM2D, UTL::UnsignedM, unsigned int, UTL_PROPERTY_UNSIGNED_M2D> {
    public:
        Xfer_PROPERTY_UNSIGNED_M2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumBase<UTL::UnsignedM2D,UTL::UnsignedM,unsigned int,UTL_PROPERTY_UNSIGNED_M2D>(propId, propDesc, xfrHlpr) { 
        }
    };

    //------------------------------------------------------------------------------------------------------
    //------------------------------------------------------------------------------------------------------
    template <typename Tvalue, typename Tvalid, typename Tfund, typename UtlPropType>
		class Xfer_PinBase : public UtlPropType {
        const XferPropInfo::Helper &_xferHelper;
    protected:
        typedef XferPropTypeCtxt<UtlPropType> XferTInfo;
        const XferPropInfo::Helper &getHelper() const { return _xferHelper; }
    public:
        typedef Xfer_PinBase<Tvalue, Tvalid, Tfund, UtlPropType> XferPinBaseType;
        Xfer_PinBase(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xHlp) :
            UtlPropType(propId, propDesc), _xferHelper(xHlp) {
        }
        Xfer_PinBase(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xHlp, 
                     int numElem, Tfund init, const UTL_PROPERTY_PINBASE_INDEXER &idxer):
            UtlPropType(propId, propDesc, numElem, init, idxer), _xferHelper(xHlp) {
        }
        virtual ~Xfer_PinBase() {}
        
        virtual bool doXfer(const XferPropInfo &i) const { return i.isXferNeeded(); }
        
        virtual void InitializeCache(const int instance = -1) {
            XferPropInfo xInfo(getHelper(), this, "InitializeCache");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->InitializeCache(instance); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_InitCacheI::InitializeCache(instance);
        }
        virtual void SetCacheDirty() {
            XferPropInfo xInfo(getHelper(), this, "SetCacheDirty");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->SetCacheDirty(); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_SetCacheDirtyE::SetCacheDirty();
        }
        virtual void SetCacheDirty(const utl_IPinML& pins) {
            XferPropInfo xInfo(getHelper(), this, "SetCacheDirty(IPinML)", pins);
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->SetCacheDirty(tInfo.getPins()); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_SetCacheDirtyIPin::SetCacheDirty(pins);
        }
        virtual void GetCacheDirty(UTL::BoolS& val) {
            XferPropInfo xInfo(getHelper(), this, "GetCacheDirty(BoolS)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->GetCacheDirty(val); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_GetCacheDirtyBoolS::GetCacheDirty(val);
        }
        virtual void GetCacheDirty(UTL::BoolM& val) {
            XferPropInfo xInfo(getHelper(), this, "GetCacheDirty(BoolM)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->GetCacheDirty(val); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_GetCacheDirtyBoolM::GetCacheDirty(val);
        }
        virtual void GetCacheDirty(const utl_IPinML& pins, UTL::BoolM1D& val) {
            XferPropInfo xInfo(getHelper(), this, "GetCacheDirty(IPinML,BoolM1D)", pins);
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->GetCacheDirty(tInfo.getPins(),val); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_GetCacheDirtyIPinBoolM::GetCacheDirty(pins,val);
        }
        virtual UTL::StringS GetText() {
            XferPropInfo xInfo(getHelper(), this, "GetText()");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    return tInfo.getInfo().toProp()->GetText(); // Go to baseclass for full virtual support
                return "<not applicable>";
            }
            else return UtlPropType::Impl_GetTextE::GetText();
        }
        virtual UTL::StringS GetText(const utl_IPinML& pins) {
            XferPropInfo xInfo(getHelper(), this, "GetText(IPinML)", pins);
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    return tInfo.getInfo().toProp()->GetText(tInfo.getPins()); // Go to baseclass for full virtual support
                return "<not applicable>";
            }
            else return UtlPropType::Impl_GetTextIPin::GetText(pins);
        }
        virtual void InitConcurrentPropertyCache(void) {
            XferPropInfo xInfo(getHelper(), this, "InitConcurrentPropertyCache()");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getInfo().toProp()->InitConcurrentPropertyCache(); // Go to baseclass for full virtual support
            }
            else UtlPropType::Impl_InitConcPropCacheE::InitConcurrentPropertyCache();
        }
        virtual void Get(const utl_IPinML& pins, Tvalue& val) {
            XferPropInfo xInfo(getHelper(), this, "Get(IPinML,val)", pins);
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getProp()->Get(tInfo.getPins(), val);
            }
            else UtlPropType::Get(pins,val);
        }
        virtual bool Validate(const utl_IPinML& pins, const Tvalue& val) const {
            XferPropInfo xInfo(getHelper(), this, "Validate(IPinML,val)", pins);
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    return tInfo.getProp()->Validate(tInfo.getPins(), val);
                return false;
            }
            else return UtlPropType::Validate(pins,val);
        }
        virtual bool Validate(int hwType, const Tvalid& val) const {
            XferPropInfo xInfo(getHelper(), this, "Validate(hwType,val)", hwType);
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    return tInfo.getProp()->Validate(tInfo.getHwType(), val);
                return false;
            }
            else return UtlPropType::Validate(hwType, val);
        }
        virtual void SetCache(const utl_IPinML& pins, const Tvalue& val) {
            XferPropInfo xInfo(getHelper(), this, "SetCache(pins,val)", pins);
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getProp()->SetCache(tInfo.getPins(), val);
            }
            else UtlPropType::SetCache(pins, val);
        }
        virtual void SetUnitsIfUndefined(Tvalue& val, const UTL::StringS& unit) const {
            XferPropInfo xInfo(getHelper(), this, "SetUnitsIfUndefined(val,unit)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    tInfo.getProp()->SetUnitsIfUndefined(val, unit);
            }
            else UtlPropType::SetUnitsIfUndefined(val, unit);
        }
        virtual void Read(const utl_IPinML& pins, Tvalue& val) {
            // Read needs subclass impl. Base always transfers when called.
            XferPropInfo xInfo(getHelper(), this, "Read(IPinML,val)", pins, true);
            XferTInfo tInfo(xInfo);
            if (tInfo)
                tInfo.getProp()->Read(tInfo.getPins(), val);
        }
        virtual void Write(const utl_IPinML& pins, const Tvalue& val) {
            // Write needs subclass impl. Base always transfers when called.
            XferPropInfo xInfo(getHelper(), this, "Write(pins,val)", pins, true);
            XferTInfo tInfo(xInfo);
            if (tInfo)
                tInfo.getProp()->Write(tInfo.getPins(), val);
        }
    };

	//------------------------------------------------------------------------------------------
	//------------------------------------------------------------------------------------------
	class Xfer_PROPERTY_INT_PINML : public Xfer_PinBase<int, int, int, UTL_PROPERTY_INT_PINML> {
	public:
        Xfer_PROPERTY_INT_PINML(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_PinBase<int,int,int,UTL_PROPERTY_INT_PINML>(propId, propDesc, xfrHlpr) {
        }
        virtual bool Validate(int hwType, int pIdx, const int& val) const {
            XferPropInfo xInfo(getHelper(), this, "Validate(hwt,pdx,val)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    return tInfo.getProp()->Validate(hwType, pIdx, val);
                return false;
            }
            else return UTL_PROPERTY_INT_PINML::Validate(hwType, pIdx, val);
        }
	};

	class Xfer_PROPERTY_STRUCT_PINML : public Xfer_PinBase<UTL_GENERIC_STRUCT, UTL_GENERIC_STRUCT, int, UTL_PROPERTY_STRUCT_PINML> {
	public:
        Xfer_PROPERTY_STRUCT_PINML(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_PinBase<UTL_GENERIC_STRUCT,UTL_GENERIC_STRUCT,int,UTL_PROPERTY_STRUCT_PINML>(propId, propDesc, xfrHlpr) {
		}
        virtual bool Validate(int hwType, int pIdx, const UTL_GENERIC_STRUCT& val) const {
            XferPropInfo xInfo(getHelper(), this, "Validate(hwt,pdx,val)");
            if (doXfer(xInfo)) {
                XferTInfo tInfo(xInfo);
                if (tInfo)
                    return tInfo.getProp()->Validate(hwType, pIdx, val);
                return false;
            }
            else return UTL_PROPERTY_STRUCT_PINML::Validate(hwType, pIdx, val);
        }
	};

	class Xfer_PROPERTY_BOOL_PM1D : public Xfer_PinBase<UTL::BoolM1D, UTL::BoolM, bool, UTL_PROPERTY_BOOL_PM1D> {
	public:
        Xfer_PROPERTY_BOOL_PM1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, int numElem, bool init=false,
                                const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
            Xfer_PinBase<UTL::BoolM1D,UTL::BoolM,bool,UTL_PROPERTY_BOOL_PM1D>(propId, propDesc, xfrHlpr, numElem, init, idxer) {
		}
	};

	class Xfer_PROPERTY_BOOL_PM2D : public Xfer_PinBase<UTL::BoolM2D, UTL::BoolM1D, int, UTL_PROPERTY_BOOL_PM2D> {
	public:
        Xfer_PROPERTY_BOOL_PM2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_PinBase<UTL::BoolM2D,UTL::BoolM1D,int,UTL_PROPERTY_BOOL_PM2D>(propId, propDesc, xfrHlpr) {
		}
	};

	class Xfer_PROPERTY_STRING_PM1D : public Xfer_PinBase<UTL::StringM1D, UTL::StringM, const char*, UTL_PROPERTY_STRING_PM1D> {
	public:
        Xfer_PROPERTY_STRING_PM1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, int numElem, const char *init="",
                                  const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
            Xfer_PinBase<UTL::StringM1D,UTL::StringM,const char*,UTL_PROPERTY_STRING_PM1D>(propId, propDesc, xfrHlpr, numElem, init, idxer) {
		}
	};

	class Xfer_PROPERTY_STRING_PM2D : public Xfer_PinBase<UTL::StringM2D, UTL::StringM1D, int, UTL_PROPERTY_STRING_PM2D> {
	public:
        Xfer_PROPERTY_STRING_PM2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_PinBase<UTL::StringM2D,UTL::StringM1D,int,UTL_PROPERTY_STRING_PM2D>(propId, propDesc, xfrHlpr) {
		}
	};

	template <typename Te>
		class Xfer_PROPERTY_ENUM_PM1D : public Xfer_PinBase<UTL::EnumM1D<Te>, UTL::EnumM<Te>, Te, UTL_PROPERTY_ENUM_PM1D<Te> > {
	public:
        Xfer_PROPERTY_ENUM_PM1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, int numElem, Te init=Te(0),
                                const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
            Xfer_PinBase<UTL::EnumM1D<Te>,UTL::EnumM<Te>,Te,UTL_PROPERTY_ENUM_PM1D<Te> >(propId, propDesc, xfrHlpr, numElem, init, idxer) {
		}
	};

	template <typename Te>
		class Xfer_PROPERTY_ENUM_PM2D : public Xfer_PinBase<UTL::EnumM2D<Te>, UTL::EnumM1D<Te>, Te, UTL_PROPERTY_ENUM_PM2D<Te> > {
	public:
        Xfer_PROPERTY_ENUM_PM2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_PinBase<UTL::EnumM2D<Te>,UTL::EnumM1D<Te>,Te,UTL_PROPERTY_ENUM_PM2D<Te> >(propId, propDesc, xfrHlpr) {
		}
	};

    //------------------------------------------------------------------------------------------
    // Numeric base, adds constraints.
    template <typename Tvalue, typename Tcons, typename Tvalid, typename Tfund, typename UtlPropType>
        class Xfer_NumPinBase : public Xfer_PinBase<Tvalue, Tvalid, Tfund, UtlPropType> {
        typedef XferPropTypeCtxt<UtlPropType> XferTInfo;
        typedef Xfer_PinBase<Tvalue,Tvalid,Tfund,UtlPropType> BaseType;
    public:
        Xfer_NumPinBase(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_PinBase<Tvalue,Tvalid,Tfund,UtlPropType>(propId, propDesc, xfrHlpr) { 
        }
        Xfer_NumPinBase(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, 
                        int numElem, Tfund init, const UTL_PROPERTY_PINBASE_INDEXER &idxer) :
            Xfer_PinBase<Tvalue,Tvalid,Tfund,UtlPropType>(propId, propDesc, xfrHlpr, numElem, init, idxer) { 
        }

        virtual void GetConstraints(Tfund& mini, Tfund& maxi) const {
            // Constraint needs subclass impl. Base always transfers when called.
            XferPropInfo xInfo(BaseType::getHelper(), this, "GetConstraints(Tfund-min,max)", -1, true);
            XferTInfo tInfo(xInfo);
            if (tInfo)
                tInfo.getProp()->GetConstraints(mini, maxi);
        }
        virtual void GetConstraints(int hwt, Tfund& mini, Tfund& maxi) const {
            // Constraint needs subclass impl. Base always transfers when called.
            XferPropInfo xInfo(BaseType::getHelper(), this, "GetConstraints(hwt,min,max)", hwt, true);
            XferTInfo tInfo(xInfo);
            if (tInfo)
                tInfo.getProp()->GetConstraints(tInfo.getHwType(), mini, maxi);
        }
        virtual void GetConstraints(const utl_IPinML &pins, Tcons& mini, Tcons& maxi) const {
            // Constraint needs subclass impl. Base always transfers when called.
            XferPropInfo xInfo(BaseType::getHelper(), this, "GetConstraints(pins,min,max)", pins, true);
            XferTInfo tInfo(xInfo);
            if (tInfo)
                tInfo.getProp()->GetConstraints(tInfo.getPins(), mini, maxi);
        }
    };

	class Xfer_PROPERTY_INT_PM1D : public Xfer_NumPinBase<UTL::IntM1D, UTL::IntM1D, UTL::IntM, int, UTL_PROPERTY_INT_PM1D> {
	public:
        Xfer_PROPERTY_INT_PM1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, int numElem, int init=0,
                               const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
            Xfer_NumPinBase<UTL::IntM1D,UTL::IntM1D,UTL::IntM,int,UTL_PROPERTY_INT_PM1D>(propId, propDesc, xfrHlpr, numElem, init, idxer) {
		}
	};
	
	class Xfer_PROPERTY_INT_PM2D : public Xfer_NumPinBase<UTL::IntM2D, UTL::IntM1D, UTL::IntM1D, int, UTL_PROPERTY_INT_PM2D> {
	public:
	    Xfer_PROPERTY_INT_PM2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumPinBase<UTL::IntM2D,UTL::IntM1D,UTL::IntM1D,int,UTL_PROPERTY_INT_PM2D>(propId, propDesc, xfrHlpr) {
		}
	};
	
	class Xfer_PROPERTY_FLOAT_PM1D : public Xfer_NumPinBase<UTL::FloatM1D, UTL::FloatM1D, UTL::FloatM, double, UTL_PROPERTY_FLOAT_PM1D> {
	public:
        Xfer_PROPERTY_FLOAT_PM1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, int numElem, double init=0,
                                const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
            Xfer_NumPinBase<UTL::FloatM1D,UTL::FloatM1D,UTL::FloatM,double,UTL_PROPERTY_FLOAT_PM1D>(propId, propDesc, xfrHlpr, numElem, init, idxer) {
		}
	};
	
	class Xfer_PROPERTY_FLOAT_PM2D : public Xfer_NumPinBase<UTL::FloatM2D, UTL::FloatM1D, UTL::FloatM1D, double, UTL_PROPERTY_FLOAT_PM2D> {
	public:
	    Xfer_PROPERTY_FLOAT_PM2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumPinBase<UTL::FloatM2D,UTL::FloatM1D,UTL::FloatM1D,double,UTL_PROPERTY_FLOAT_PM2D>(propId, propDesc, xfrHlpr) {
		}
	};
	
	class Xfer_PROPERTY_UNSIGNED_PM1D : public Xfer_NumPinBase<UTL::UnsignedM1D, UTL::UnsignedM1D, UTL::UnsignedM, unsigned int, UTL_PROPERTY_UNSIGNED_PM1D> {
	public:
        Xfer_PROPERTY_UNSIGNED_PM1D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr, int numElem, unsigned init=0,
                                    const UTL_PROPERTY_PINBASE_INDEXER &idxer = UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer()) :
            Xfer_NumPinBase<UTL::UnsignedM1D,UTL::UnsignedM1D,UTL::UnsignedM,unsigned int,UTL_PROPERTY_UNSIGNED_PM1D>(propId, propDesc, xfrHlpr, numElem, init, idxer) {
		}
	};
	
	class Xfer_PROPERTY_UNSIGNED_PM2D : public Xfer_NumPinBase<UTL::UnsignedM2D, UTL::UnsignedM1D, UTL::UnsignedM1D, unsigned int, UTL_PROPERTY_UNSIGNED_PM2D> {
	public:
	    Xfer_PROPERTY_UNSIGNED_PM2D(int propId, UTL_PROPERTY_DESCRIPTION propDesc, const XferPropInfo::Helper &xfrHlpr):
            Xfer_NumPinBase<UTL::UnsignedM2D,UTL::UnsignedM1D,UTL::UnsignedM1D,unsigned int,UTL_PROPERTY_UNSIGNED_PM2D>(propId, propDesc, xfrHlpr) {
		}
	};
	//------------------------------------------------------------------------------------------
} // End of namespace UTL
