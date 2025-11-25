/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "UTLGenericSupport.h"  // First include to assure can compile standalone

using namespace UTL;
using namespace LTXC;
using UTL::UTL_TOKENVAL_NEST;

namespace {
    class NullKeeper {
        NullKeeper() {}
        ~NullKeeper() {}
    public:
        const BoolS     nullBoolS;
        const BoolS1D   nullBoolS1D;
        const BoolM     nullBoolM;
        const BoolM1D   nullBoolM1D;

        const IntS      nullIntS;
        const IntS1D    nullIntS1D;
        const IntS2D    nullIntS2D;
        const IntM      nullIntM;
        const IntM1D    nullIntM1D;
        const IntM2D    nullIntM2D;

        const FloatS    nullFloatS;
        const FloatS1D  nullFloatS1D;
        const FloatS2D  nullFloatS2D;
        const FloatM    nullFloatM;
        const FloatM1D  nullFloatM1D;
        const FloatM2D  nullFloatM2D;

        const StringS   nullStringS;
        const StringS1D nullStringS1D;
        const StringS2D nullStringS2D;
        const StringM   nullStringM;
        const StringM1D nullStringM1D;
        const StringM2D nullStringM2D;

        const UTL_TOKENVAL_NEST nullNest;
        const UTL_TOKENVAL_NEST::ElemVal nullElem;

        static const NullKeeper &get() {
            static NullKeeper *self(new NullKeeper); // Compiler assure 1time threadsafe construction.
            return *self;
        }
    };
}

//---------------------------------------------------------------
UTL_TOKENVAL_NEST::UTL_TOKENVAL_NEST()
{
}

UTL_TOKENVAL_NEST::~UTL_TOKENVAL_NEST()
{
    for(int i(0); i<_elemTable.size(); ++i)
        delete _elemTable[i];
}

int UTL_TOKENVAL_NEST::size() const
{
    return _elemTable.size();
}

const UTL_TOKENVAL_NEST::ElemVal &UTL_TOKENVAL_NEST::operator[](int i) const
{
    if ((i >= 0) && (i < _elemTable.size())) 
        return *_elemTable[i];
    return NullKeeper::get().nullElem;
}

const UTL_TOKENVAL_NEST::ElemVal &UTL_TOKENVAL_NEST::operator[](const Cosmos::PooledString &name) const
{
    for(int i(0); i<_elemTable.size(); ++i)
        if (_elemTable[i]->token() == name)
            return *_elemTable[i];
    return NullKeeper::get().nullElem;
}

UTL_TOKENVAL_NEST::ElemVal *UTL_TOKENVAL_NEST::access(int i)
{
    if ((i >= 0) && (i < _elemTable.size())) 
        return _elemTable[i];
    return 0;
}

UTL_TOKENVAL_NEST::ElemVal *UTL_TOKENVAL_NEST::access(const Cosmos::PooledString &name)
{
    for(int i(0); i<_elemTable.size(); ++i)
        if (_elemTable[i]->token() == name)
            return _elemTable[i];
    return 0;
}

UTL_TOKENVAL_NEST::ElemVal &UTL_TOKENVAL_NEST::pushBack(const Cosmos::PooledString &t)
{
    _elemTable.push_back(new ElemVal(t));
    return *_elemTable.back();
}

void UTL_TOKENVAL_NEST::clear()
{ // Do not clear table memory, just delete & clear entry existence.
    for(; !_elemTable.empty(); _elemTable.pop_back()) 
        delete _elemTable.back();
}

void UTL_TOKENVAL_NEST::print(std::ostream &ostr, bool xml, const std::string &offs) const
{
    if (xml) ostr<<offs<<"<TokenValNest Size="<<_elemTable.size()<<">"<<std::endl;
    for(int i(0); i<_elemTable.size(); ++i)
        _elemTable[i]->print(ostr, xml, offs+" ");
    if (xml) ostr<<offs<<"</TokenValNest>"<<std::endl;
}

//---------------------------------------------------------------
//---------------------------------------------------------------
UTL_TOKENVAL_NEST::ElemVal::ElemVal():
    _value(UTL_VOID), _subLevel(0)
{
}

UTL_TOKENVAL_NEST::ElemVal::ElemVal(const Cosmos::PooledString &t):
    _token(t), _value(UTL_VOID), _subLevel(0)
{
}

UTL_TOKENVAL_NEST::ElemVal::ElemVal(const Cosmos::PooledString &t, const BasicVar &v):
    _token(t), _value(v), _subLevel(0)
{
}

UTL_TOKENVAL_NEST::ElemVal::~ElemVal()
{
    UTL_TOKENVAL_NEST *sub(_subLevel);
    _subLevel = 0;
    if (sub != 0) delete sub;
}

//---------------------------------------------------------------
void UTL_TOKENVAL_NEST::ElemVal::print(std::ostream &ostr, bool xml, const std::string &offs) const
{
    if (xml) ostr<<offs<<"<ElemVal Name="<<(const char*)_token;
    else     ostr<<offs<<(const char*)_token;
    if      (isIntS())    ostr<<" IntS="<<getIntS();
    else if (isFloatS())  ostr<<" FloatS="<<getFloatS();
    else if (isStringS()) ostr<<" StringS='"<<getStringS()<<"'";

    if (isNested()) {
        if (xml) ostr<<">";
        ostr<<std::endl;
        getSubLevel().print(ostr,xml,offs+" ");
        if (xml) ostr<<offs<<"</ElemVal>"<<std::endl;
    }
    else if (xml) ostr<<"/>"<<std::endl;
    else ostr<<std::endl;
}

//---------------------------------------------------------------
bool UTL_TOKENVAL_NEST::ElemVal::isValid() const
{
    return !_token.empty() && ((_value != UTL_VOID) || (_subLevel != 0));
}

//---------------------------
bool UTL_TOKENVAL_NEST::ElemVal::isVoid() const
{
    return _value == UTL_VOID;
}

bool UTL_TOKENVAL_NEST::ElemVal::isNested() const
{
    return _subLevel != 0;
}

const UTL_TOKENVAL_NEST &UTL_TOKENVAL_NEST::ElemVal::getSubLevel() const
{
    return isNested() ? *_subLevel : NullKeeper::get().nullNest;
}

//---------------------------------------------------------------
bool UTL_TOKENVAL_NEST::ElemVal::isBoolS() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_SCALAR_S) && (_value.GetType() == SV_BOOL); 
}

bool UTL_TOKENVAL_NEST::ElemVal::isBoolS1D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_S1D) && (_value.GetType() == SV_BOOL);
}

bool UTL_TOKENVAL_NEST::ElemVal::isBoolM() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_SCALAR_M) && (_value.GetType() == SV_BOOL); 
}

bool UTL_TOKENVAL_NEST::ElemVal::isBoolM1D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_M1D) && (_value.GetType() == SV_BOOL);
}

//---------------
bool UTL_TOKENVAL_NEST::ElemVal::isIntS() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_SCALAR_S) && (_value.GetType() == SV_INT); 
}

bool UTL_TOKENVAL_NEST::ElemVal::isIntS1D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_S1D) && (_value.GetType() == SV_INT);
}

bool UTL_TOKENVAL_NEST::ElemVal::isIntS2D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_S2D) && (_value.GetType() == SV_INT);
}

bool UTL_TOKENVAL_NEST::ElemVal::isIntM() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_SCALAR_M) && (_value.GetType() == SV_INT); 
}

bool UTL_TOKENVAL_NEST::ElemVal::isIntM1D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_M1D) && (_value.GetType() == SV_INT);
}

bool UTL_TOKENVAL_NEST::ElemVal::isIntM2D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_M2D) && (_value.GetType() == SV_INT);
}
//---------------
bool UTL_TOKENVAL_NEST::ElemVal::isFloatS() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_SCALAR_S) && (_value.GetType() == SV_FLOAT); 
}

bool UTL_TOKENVAL_NEST::ElemVal::isFloatS1D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_S1D) && (_value.GetType() == SV_FLOAT);
}

bool UTL_TOKENVAL_NEST::ElemVal::isFloatS2D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_S2D) && (_value.GetType() == SV_FLOAT);
}

bool UTL_TOKENVAL_NEST::ElemVal::isFloatM() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_SCALAR_M) && (_value.GetType() == SV_FLOAT); 
}

bool UTL_TOKENVAL_NEST::ElemVal::isFloatM1D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_M1D) && (_value.GetType() == SV_FLOAT);
}

bool UTL_TOKENVAL_NEST::ElemVal::isFloatM2D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_M2D) && (_value.GetType() == SV_FLOAT);
}
//---------------
bool UTL_TOKENVAL_NEST::ElemVal::isStringS() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_SCALAR_S) && (_value.GetType() == SV_STRING); 
}

bool UTL_TOKENVAL_NEST::ElemVal::isStringS1D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_S1D) && (_value.GetType() == SV_STRING);
}

bool UTL_TOKENVAL_NEST::ElemVal::isStringS2D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_S2D) && (_value.GetType() == SV_STRING);
}

bool UTL_TOKENVAL_NEST::ElemVal::isStringM() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_SCALAR_M) && (_value.GetType() == SV_STRING); 
}

bool UTL_TOKENVAL_NEST::ElemVal::isStringM1D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_M1D) && (_value.GetType() == SV_STRING);
}

bool UTL_TOKENVAL_NEST::ElemVal::isStringM2D() const {
    return (_value != UTL_VOID) && (_value.GetConfig() == SV_ARRAY_M2D) && (_value.GetType() == SV_STRING);
}

//-------------------------------------------------------------------------
const BoolS &UTL_TOKENVAL_NEST::ElemVal::getBoolS() const {
    return isBoolS() ? static_cast<const BoolS&>(_value) : NullKeeper::get().nullBoolS;
}

const BoolS1D &UTL_TOKENVAL_NEST::ElemVal::getBoolS1D() const {
    return isBoolS1D() ? static_cast<const BoolS1D&>(_value) : NullKeeper::get().nullBoolS1D;
}

const BoolM &UTL_TOKENVAL_NEST::ElemVal::getBoolM() const {
    return isBoolM() ? static_cast<const BoolM&>(_value) : NullKeeper::get().nullBoolM;
}

const BoolM1D &UTL_TOKENVAL_NEST::ElemVal::getBoolM1D() const {
    return isBoolM1D() ? static_cast<const BoolM1D&>(_value) : NullKeeper::get().nullBoolM1D;
}
//---------------
const IntS &UTL_TOKENVAL_NEST::ElemVal::getIntS() const {
    return isIntS() ? static_cast<const IntS&>(_value) : NullKeeper::get().nullIntS;
}

const IntS1D &UTL_TOKENVAL_NEST::ElemVal::getIntS1D() const {
    return isIntS1D() ? static_cast<const IntS1D&>(_value) : NullKeeper::get().nullIntS1D;
}

const IntS2D &UTL_TOKENVAL_NEST::ElemVal::getIntS2D() const {
    return isIntS2D() ? static_cast<const IntS2D&>(_value) : NullKeeper::get().nullIntS2D;
}

const IntM &UTL_TOKENVAL_NEST::ElemVal::getIntM() const {
    return isIntM() ? static_cast<const IntM&>(_value) : NullKeeper::get().nullIntM;
}

const IntM1D &UTL_TOKENVAL_NEST::ElemVal::getIntM1D() const {
    return isIntM1D() ? static_cast<const IntM1D&>(_value) : NullKeeper::get().nullIntM1D;
}

const IntM2D &UTL_TOKENVAL_NEST::ElemVal::getIntM2D() const {
    return isIntM2D() ? static_cast<const IntM2D&>(_value) : NullKeeper::get().nullIntM2D;
}
//---------------
const FloatS &UTL_TOKENVAL_NEST::ElemVal::getFloatS() const {
    return isFloatS() ? static_cast<const FloatS&>(_value) : NullKeeper::get().nullFloatS;
}

const FloatS1D &UTL_TOKENVAL_NEST::ElemVal::getFloatS1D() const {
    return isFloatS1D() ? static_cast<const FloatS1D&>(_value) : NullKeeper::get().nullFloatS1D;
}

const FloatS2D &UTL_TOKENVAL_NEST::ElemVal::getFloatS2D() const {
    return isFloatS2D() ? static_cast<const FloatS2D&>(_value) : NullKeeper::get().nullFloatS2D;
}

const FloatM &UTL_TOKENVAL_NEST::ElemVal::getFloatM() const {
    return isFloatM() ? static_cast<const FloatM&>(_value) : NullKeeper::get().nullFloatM;
}

const FloatM1D &UTL_TOKENVAL_NEST::ElemVal::getFloatM1D() const {
    return isFloatM1D() ? static_cast<const FloatM1D&>(_value) : NullKeeper::get().nullFloatM1D;
}

const FloatM2D &UTL_TOKENVAL_NEST::ElemVal::getFloatM2D() const {
    return isFloatM2D() ? static_cast<const FloatM2D&>(_value) : NullKeeper::get().nullFloatM2D;
}
//---------------
const StringS &UTL_TOKENVAL_NEST::ElemVal::getStringS() const {
    return isStringS() ? static_cast<const StringS&>(_value) : NullKeeper::get().nullStringS;
}

const StringS1D &UTL_TOKENVAL_NEST::ElemVal::getStringS1D() const {
    return isStringS1D() ? static_cast<const StringS1D&>(_value) : NullKeeper::get().nullStringS1D;
}

const StringS2D &UTL_TOKENVAL_NEST::ElemVal::getStringS2D() const {
    return isStringS2D() ? static_cast<const StringS2D&>(_value) : NullKeeper::get().nullStringS2D;
}

const StringM &UTL_TOKENVAL_NEST::ElemVal::getStringM() const {
    return isStringM() ? static_cast<const StringM&>(_value) : NullKeeper::get().nullStringM;
}

const StringM1D &UTL_TOKENVAL_NEST::ElemVal::getStringM1D() const {
    return isStringM1D() ? static_cast<const StringM1D&>(_value) : NullKeeper::get().nullStringM1D;
}

const StringM2D &UTL_TOKENVAL_NEST::ElemVal::getStringM2D() const {
    return isStringM2D() ? static_cast<const StringM2D&>(_value) : NullKeeper::get().nullStringM2D;
}

//---------------------------------------------------------------
BoolS *UTL_TOKENVAL_NEST::ElemVal::accessBoolS() {
    return isBoolS() ? &static_cast<BoolS&>(_value) : 0;
}

BoolS1D *UTL_TOKENVAL_NEST::ElemVal::accessBoolS1D() {
    return isBoolS1D() ? &static_cast<BoolS1D&>(_value) : 0;
}

BoolM *UTL_TOKENVAL_NEST::ElemVal::accessBoolM() {
    return isBoolM() ? &static_cast<BoolM&>(_value) : 0;
}

BoolM1D *UTL_TOKENVAL_NEST::ElemVal::accessBoolM1D() {
    return isBoolM1D() ? &static_cast<BoolM1D&>(_value) : 0;
}
//---------------
IntS *UTL_TOKENVAL_NEST::ElemVal::accessIntS() {
    return isIntS() ? &static_cast<IntS&>(_value) : 0;
}

IntS1D *UTL_TOKENVAL_NEST::ElemVal::accessIntS1D() {
    return isIntS1D() ? &static_cast<IntS1D&>(_value) : 0;
}

IntS2D *UTL_TOKENVAL_NEST::ElemVal::accessIntS2D() {
    return isIntS2D() ? &static_cast<IntS2D&>(_value) : 0;
}

IntM *UTL_TOKENVAL_NEST::ElemVal::accessIntM() {
    return isIntM() ? &static_cast<IntM&>(_value) : 0;
}

IntM1D *UTL_TOKENVAL_NEST::ElemVal::accessIntM1D() {
    return isIntM1D() ? &static_cast<IntM1D&>(_value) : 0;
}

IntM2D *UTL_TOKENVAL_NEST::ElemVal::accessIntM2D() {
    return isIntM2D() ? &static_cast<IntM2D&>(_value) : 0;
}
//---------------
FloatS *UTL_TOKENVAL_NEST::ElemVal::accessFloatS() {
    return isFloatS() ? &static_cast<FloatS&>(_value) : 0;
}

FloatS1D *UTL_TOKENVAL_NEST::ElemVal::accessFloatS1D() {
    return isFloatS1D() ? &static_cast<FloatS1D&>(_value) : 0;
}

FloatS2D *UTL_TOKENVAL_NEST::ElemVal::accessFloatS2D() {
    return isFloatS2D() ? &static_cast<FloatS2D&>(_value) : 0;
}

FloatM *UTL_TOKENVAL_NEST::ElemVal::accessFloatM() {
    return isFloatM() ? &static_cast<FloatM&>(_value) : 0;
}

FloatM1D *UTL_TOKENVAL_NEST::ElemVal::accessFloatM1D() {
    return isFloatM1D() ? &static_cast<FloatM1D&>(_value) : 0;
}

FloatM2D *UTL_TOKENVAL_NEST::ElemVal::accessFloatM2D() {
    return isFloatM2D() ? &static_cast<FloatM2D&>(_value) : 0;
}
//---------------
StringS *UTL_TOKENVAL_NEST::ElemVal::accessStringS() {
    return isStringS() ? &static_cast<StringS&>(_value) : 0;
}

StringS1D *UTL_TOKENVAL_NEST::ElemVal::accessStringS1D() {
    return isStringS1D() ? &static_cast<StringS1D&>(_value) : 0;
}

StringS2D *UTL_TOKENVAL_NEST::ElemVal::accessStringS2D() {
    return isStringS2D() ? &static_cast<StringS2D&>(_value) : 0;
}

StringM *UTL_TOKENVAL_NEST::ElemVal::accessStringM() {
    return isStringM() ? &static_cast<StringM&>(_value) : 0;
}

StringM1D *UTL_TOKENVAL_NEST::ElemVal::accessStringM1D() {
    return isStringM1D() ? &static_cast<StringM1D&>(_value) : 0;
}

StringM2D *UTL_TOKENVAL_NEST::ElemVal::accessStringM2D() {
    return isStringM2D() ? &static_cast<StringM2D&>(_value) : 0;
}

//---------------------------------------------------------------
void UTL_TOKENVAL_NEST::ElemVal::setToken (const Cosmos::PooledString &t)
{
    _token = t;
}

void UTL_TOKENVAL_NEST::ElemVal::setVal(const BasicVar &v)
{
    _value = v;
}

void UTL_TOKENVAL_NEST::ElemVal::stuffSub(UTL_TOKENVAL_NEST *v)
{
    UTL_TOKENVAL_NEST *prev(_subLevel);
    if (prev == v) return;
    _subLevel = v;
    if (prev != 0) delete prev;
}

UTL_TOKENVAL_NEST *UTL_TOKENVAL_NEST::ElemVal::access()
{
    return _subLevel;
}

UTL_TOKENVAL_NEST *UTL_TOKENVAL_NEST::ElemVal::takeSub()
{
    UTL_TOKENVAL_NEST *sub(_subLevel);
    _subLevel = 0;
    return sub;
}

void UTL_TOKENVAL_NEST::ElemVal::clearSub(bool deleteSub)
{
    UTL_TOKENVAL_NEST *prev(_subLevel);
    _subLevel = 0;
    if (deleteSub && (prev != 0)) delete prev;
}

//---------------------------------------------------------------
