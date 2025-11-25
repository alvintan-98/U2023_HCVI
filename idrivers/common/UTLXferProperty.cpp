/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "UTLXferProperty.h" // First include to assure can compile standalone.
#include "cosmlib/numeric/EngValue.h"

using namespace LTXC;
using UTL::XferPropInfo;
using UTL::XferStackContext;

//---------------------------------------------------------------------------------------
XferPropInfo::Helper::Helper() 
{
}

XferPropInfo::Helper::~Helper() 
{
}

//---------------------------------------------------------------------------------------
// Helper access to stuff XferInfo.
void XferPropInfo::Helper::setToDriver(XferPropInfo &i, UTL_DRIVER *d) const
{
    i._toDriver = d;
}

void XferPropInfo::Helper::setToProp(XferPropInfo &i, UTL_PROPERTY *p) const
{
    i._toProp = p;
}

void XferPropInfo::Helper::setToHwType(XferPropInfo &i, int t) const
{
    i._hwType = t;
}

XferPropInfo::XferPins &XferPropInfo::Helper::accessPins(XferPropInfo &i) const
{
    return i._pins;
}

//---------------------------------------------------------------------------------------
XferPropInfo::XferPropInfo(const XferPropInfo::Helper &h, const UTL_PROPERTY *f, const char *n, int t, bool alwaysFill): 
    _hwContext(Core::HWContext::getCurrentThreadHWContext()), _helper(h), _mthdName(n), 
    _fromProp(f), _propMgr(), _toDriver(0), _toProp(0), _hwType(t),
    _tagA(0) , _tagB(0), _tagC(0), _tagE(0)
{ 
    _tagA.tag();
    if ((alwaysFill || _helper.isXferNeeded(*this)) && _fromProp && _fromProp->GetDriver()) {
        _propMgr = _fromProp->GetDriver()->GetPropertyManager();
        if (_propMgr) {
            _pins.pinML = _propMgr->GetCurrentPins(_hwContext);
            _helper.fillInfo(*this);
        }
    }
    _tagB.tag();
}
        
XferPropInfo::XferPropInfo(const XferPropInfo::Helper &h, const UTL_PROPERTY *f, const char *n, const utl_IPinML &p, bool alwaysFill):
    _hwContext(Core::HWContext::getCurrentThreadHWContext()), _helper(h), _mthdName(n), 
    _fromProp(f), _propMgr(0), _toDriver(0), _toProp(0), _pins(p), _hwType(-1),
    _tagA(0) , _tagB(0), _tagC(0), _tagE(0)
{ 
    _tagA.tag();
    if ((alwaysFill || _helper.isXferNeeded(*this)) && _fromProp && _fromProp->GetDriver()) {
        _propMgr = _fromProp->GetDriver()->GetPropertyManager();
        if (_propMgr) {
            _pins.pinML = _propMgr->GetCurrentPins(_hwContext);
            _helper.fillInfo(*this);
        }
    }
    _tagB.tag();
}

XferPropInfo::~XferPropInfo()
{
    Cosmos::CpuTickTime final;
    std::ostream *ostr(_helper.displayOverhead());
    if (ostr) {
        double totalTime(final.time(_startTag));
        double execTime(_tagE.time(_tagC));
        double xferOver(totalTime-execTime);
        *ostr<<" XferProperty:"<<methodName()
             <<" :: "<<Cosmos::SecondsValue(totalTime)
             <<" = Exec "<<Cosmos::SecondsValue(execTime)
             <<" + Over "<<Cosmos::SecondsValue(xferOver)
             <<" ("<<Cosmos::SecondsValue(_tagA.time(_startTag))
             <<" "<<Cosmos::SecondsValue(_tagB.time(_tagA))
             <<" "<<Cosmos::SecondsValue(_tagC.time(_tagB))
             <<" "<<Cosmos::SecondsValue(final.time(_tagE))
             <<")";
        if (fromProp() && fromProp()->GetDriver()) {
            *ostr<<"  "<<fromProp()->GetDriver()->GetDriverName();
            if (toDriver())
                *ostr<<"->"<<toDriver()->GetDriverName();
            *ostr<<"."<<fromProp()->GetDriver()->GetPropertyManager()->GetPropertyName(fromProp()->GetID());
        }
        *ostr<<std::endl;
    }
}

//------------------------------------------------------------------------------------------------------
void XferPropInfo::genPropError() const 
{
    if (!fromProp())
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No parent property given", 
                        UTL_VOID, NO_SITES, UTL::StringS(methodName()),
                        __FILE__, __LINE__);
    else if (!toDriver())
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "TransferDriver not found", 
                        UTL::UTL_VOID, UTL::NO_SITES, UTL::StringS(methodName()),
                        __FILE__, __LINE__);
    else {
        int propId(fromProp()->GetID()); 
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "TransferProperty not found", UTL::UTL_VOID, UTL::NO_SITES, 
                        "Property", fromProp()->GetDriver()->GetPropertyManager()->GetPropertyName(propId), 
                        "TransferDriver", UTL::StringS(toDriver()->GetDriverName()),
                        "Driver::Method", UTL::StringS((std::string(fromProp()->GetDriver()->GetDriverName())+"::"+methodName()).c_str()), 
                        __FILE__, __LINE__);
    }
}

void XferPropInfo::genTypeError() const
{
    if (!fromProp())
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No parent property given", 
                        UTL_VOID, NO_SITES, UTL::StringS(methodName()), 
                        __FILE__, __LINE__);
    else if (!toProp())
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "TransferProperty not found", 
                        UTL::UTL_VOID, UTL::NO_SITES, UTL::StringS(methodName()), 
                        __FILE__, __LINE__);
    else {
        int expType(fromProp()->GetValueType());
        UTL_ReportError(UTL_ERR_TYPE_MISMATCH, "Invalid property type", UTL::UTL_VOID, UTL::NO_SITES, 
                        "Expected Property Type", UTL::StringS(fromProp()->GetDriver()->GetPropertyManager()->GetValueTypeText(expType)),
                        "Actual Property Type", UTL::StringS(toProp()->GetDriver()->GetPropertyManager()->GetValueTypeText(expType)),
                        "Driver::Method", UTL::StringS((std::string(fromProp()->GetDriver()->GetDriverName())+"::"+methodName()).c_str()),
                        __FILE__, __LINE__);
    }
}

void XferPropInfo::genPinsError() const
{
    if (!fromProp())
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No parent property given", 
                        UTL_VOID, NO_SITES, UTL::StringS(methodName()), 
                        __FILE__, __LINE__);
    else
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Transfer Pins not found", UTL::UTL_VOID, UTL::NO_SITES, 
                        "Driver::Method", UTL::StringS((std::string(fromProp()->GetDriver()->GetDriverName())+"::"+methodName()).c_str()),
                        __FILE__, __LINE__);
}

//------------------------------------------------------------------------------------------------------
XferStackContext::XferStackContext(XferPropInfo &i):
    _xInfo(i), 
    _cStuffer(_xInfo.hwContext(), _xInfo.propMgr(), _xInfo.toDriver(), _xInfo.getPinML())
{
    _xInfo.tagC();
}

XferStackContext::~XferStackContext()
{
    _xInfo.tagE(); // End of property execution, beginning of xferInfo destruction.
}

//------------------------------------------------------------------------------------------------------
