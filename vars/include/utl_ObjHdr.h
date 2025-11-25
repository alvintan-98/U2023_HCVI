////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      utl_ObjHdr.h
// Created:     Jun 27, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              06/27/07       Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/vars/include/utl_ObjHdr.cpp
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(UTL_OBJHDR_H)
#define UTL_OBJHDR_H

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************


#include <cstdint>


class utl_BasicVar;                // forward reference
class utl_BasicObj;                // forward reference

#include <UnisonGlobals.h> // defines hdr_handle as a 16 byte char which makes use of mmx registers

#define SV_ALWAYS_INLINE inline __attribute__((always_inline))

// This will crash during use when compiled under 64-bit
// To fix it, change 'typedef uint64 hdr_index_type;'
typedef uintptr_t hdr_index_type;

enum UTL_MAGIC_TYPE {
   UTL_MAGIC_VOID,                              // UTL_VOID variable
   UTL_MAGIC_SPARE1,                            // expansion
   UTL_MAGIC_SPARE2,                            // expansion
   UTL_MAGIC_SPARE3                             // last expansion without changing utl_SVHdr
};

// ***************************************************************************** 
// utl_StdHdr union is used to store the handle to the internal variables that
// is kept in the user variables. The handle in the external structured variables
// is implemented with a hdr_handle which is presently defined to be a long double.
// It makes the handle virtually impossible to interpret from the external variable
// side. This union gives us a fast cast to get access to the real data. Care should
// be taken to insure that 64 bits is reserved for the Ptr field so this will remain
// compatible with the 64 bit upgrade. In the gnu compiler using Linux the size of
// the hdr_handle is 96 bits which leaves us with 32 bits for all the fields beyond
// the Ptr field.

// Guard value must be at most 15 bits and a varied pattern unlikely to show up in uninitialized memory
// The guard variable is used for LO and EO types and non-pin RD types 
const unsigned short utl_StdHdrGuard = 0x4BAD; // 100101110101101
const int utl_NullPgid = 0x7FFF;        // must match the number of bits of Pgid field (15 bits presently)

// Scalar Optimization Type
#define likely(x)       __builtin_expect((x),1)
#define unlikely(x)     __builtin_expect((x),0)
#include "templates/Utils.h"

namespace LTXC { struct BaseExtendedData; }

struct Val_type
{
    union Union_type
    {
        double _double;
        int _int;
        unsigned _unsigned;
        bool _bool;

        Val_type * _ptr;

        struct Enum_type
        {
            int _val;
            const std::type_info * _type;
        } _enum;

        struct Compare_type
        {
            int _val[sizeof(double)/sizeof(int)];
            bool operator==(const Compare_type & ot) const
            {
                for (unsigned it = 0; it < sizeof(_val)/sizeof(int); ++it)
                    if (_val[it] != ot._val[it])
                        return false;
                return true;
            }
        } _compare;
    } Union;
    const LTXC::BaseExtendedData * _ext;
    Val_type * _head, * _tail;

    bool _isref : 1;
    bool _isvoid : 1;

    bool GetRef() const
    {
        return _isref;
    }
    void SetRef(bool val)
    {
        _isref = val;
    }

    bool GetVoid() const
    {
        if ( unlikely( _isref && Union._ptr ) )
            return Union._ptr->GetVoid();
        return _isvoid;
    }
    void SetVoid(bool val)
    {
        if ( unlikely( _isref && Union._ptr ) )
            Union._ptr->SetVoid(val);
        else
            _isvoid = val;
    }

    void Destroy()
    {
        if ( unlikely(_head != NULL) )
            _head->_tail = _tail;
        if ( unlikely(_tail != NULL) )
            _tail->_head = _head;

        if ( unlikely(!_isref && _tail) )
        {
            _tail->Union._double = Union._double;
            _tail->_ext = _ext;
            _tail->_isref = false;
            _tail->_isvoid = _isvoid;

            Val_type * cur = _tail->_tail;
            while ( cur )
            {
                cur->Union._ptr = _tail;
                cur = cur->_tail;
            }
        }
        _head = _tail = NULL;
        _ext = NULL;
        _isvoid = true;
        _isref = false;
    }

    void Reference(Val_type & ot)
    {
        if (!ot._isref)
        {
            _isref = true;
            _head = Union._ptr = &ot;
            _tail = ot._tail;
            if ( _tail )
                _tail->_head = this;
            ot._tail = this;
        }
        else
            Reference(*ot.Union._ptr);
    }

    void Copy(const Val_type & ot)
    {
        if (!ot._isref)
        {
            _isref = false;
            _isvoid = ot._isvoid;
            Union._double = ot.Union._double;
            _ext = ot._ext;
        }
        else
            Copy(*ot.Union._ptr);
    }

    bool operator==(const Val_type & ot) const
    {
        return (GetVoid() == ot.GetVoid() && GetCompare() == ot.GetCompare());
    }

    template<class T>
    void SetData(T val)
    {
        if ( unlikely( _isref && Union._ptr ) )
            Union._ptr->SetData<T>(val);
        else
            UnionVal<T>::Set(Union, val);
    }
    template<class T>
    T GetData() const
    {
        if ( unlikely( _isref && Union._ptr ) )
            return Union._ptr->GetData<T>();
        return UnionVal<T>::Get(Union);
    }

    const Union_type::Compare_type & GetCompare() const
    {
        if ( unlikely( _isref && Union._ptr ) )
            return Union._ptr->GetCompare();
        return Union._compare;;
    }

    template<class T>
    T & GetDataRef()
    {
        if ( unlikely( _isref && Union._ptr ) )
            return Union._ptr->GetDataRef<T>();
        return UnionVal<T>::Get(Union);
    }

    template<class T>
    const T & GetDataRef() const
    {
        if ( unlikely( _isref && Union._ptr ) )
            return Union._ptr->GetDataRef<T>();
        return UnionVal<T>::Get(Union);
    }

    const LTXC::BaseExtendedData * GetExt() const
    {
        if ( unlikely( _isref && Union._ptr ) )
            return Union._ptr->GetExt();
        else
            return _ext;
    }

    void SetExt(const LTXC::BaseExtendedData * ptr)
    {
        if ( unlikely( _isref && Union._ptr ) )
            Union._ptr->SetExt(ptr);
        else
            _ext = ptr;
    }
};
#undef likely
#undef unlikely

union utl_StdHdr
{
    UTL::hdr_handle HD;                     // actual handle as stored in user variables
    struct RD_type {                        // Structure Variable header
        union VPUnion
        {
            utl_BasicVar *_Ptr;             // pointer to internal variable
            Val_type Val;
        } _vp;
        bool IsObj                  : 1;    // is this an Object?
        UTL::SV_TYPE Type           : 6;    // variable type
        UTL_MAGIC_TYPE MType        : 2;    // type of magic parameter (only UTL_VOID currently)
        bool IsBasic                : 1;    // true if variable created as BasicVar
        bool TypeUL                 : 1;    // true if Type can change
        UTL::SV_CONFIG Cfg          : 4;    // variable configuration
        bool IsRef                  : 1;    // identifies a reference variable
        bool IsSlave                : 1;    // identifies an S that is in an M variable
        unsigned int Pgid           : 15;   // PinM Pgid is carried here. Processed as unsigned to leave room for resource pgids

        void SetPgid(signed int pgid)
        {
                Pgid = ((pgid >= 0) && (pgid < utl_NullPgid)) ? pgid : utl_NullPgid;
        }

        signed int GetPgid() const
        {
                return ((Pgid == utl_NullPgid) ? -1 : Pgid);
        }

        // Scalar optimization support:
        bool IsInHdr : 1;

        Val_type & Val()
        {
            return _vp.Val;
        }

        const Val_type & Val() const
        {
            return _vp.Val;
        }

        SV_ALWAYS_INLINE utl_BasicVar *& GetPtr()
        {
            if (!IsInHdr)
                return _vp._Ptr;
            return StaticValue<utl_BasicVar*>::val();
        }

        SV_ALWAYS_INLINE const utl_BasicVar * GetPtr() const
        {
            if (!IsInHdr)
                return _vp._Ptr;
            return NULL;
        }
    } RD;

    // Local Object header
    struct LO_type {
        union
        {
            char _align1[sizeof(Val_type)];
            void* _align2;
            utl_BasicObj *Ptr;              // pointer to internal object base type
        };
        bool IsObj                  : 1;    // is this an Object?
        UTL::OBJECT_TYPE Type       : 6;    // object type
        UTL_MAGIC_TYPE MType        : 2;    // type of magic parameter (only UTL_VOID current)
        bool IsBasic                : 1;    // was created as Object or derived
        bool TypeUL                 : 1;    // is the type unlocked or fixed
        bool IsLocal                : 1;    // is this a local or reference object
        bool IsFind                 : 1;    // was the object initialized using a find or get?
        bool IsTemp                 : 1;    // temporary created, deleted once out-of-scope
        bool IsCreate               : 1;    // envision object created by "CreateObject"
        int Spacer                  : 2;    // Spacer so the Guard is 15 bits to match Pgid size
        unsigned short Guard        : 15;   // Guards against uninitialized HDs
    } LO;

    // enVision Object Reference header
    struct EO_type {
        union
        {
            char _align1[sizeof(Val_type)];
            void* _align2;
            hdr_index_type PtrIndex;        // index into global lookup
        };
        bool IsObj                  : 1;    // is this an Object?
        UTL::OBJECT_TYPE Type       : 6;    // object type
        UTL_MAGIC_TYPE MType        : 2;    // type of magic parameter (only UTL_VOID current)
        bool IsBasic                : 1;    // was created as Object or derived
        bool TypeUL                 : 1;    // is the type unlocked or fixed
        bool IsLocal                : 1;    // is this a local or reference object
        bool IsFind                 : 1;    // was the object initialized using a find or get?
        bool IsTemp                 : 1;    // temporary created, deleted once out-of-scope
        bool IsCreate               : 1;    // envision object created by "CreateObject"
        int Spacer                  : 2;    // Spacer so the Guard is 15 bits to match Pgid size
        unsigned short Guard        : 15;   // Guards against uninitialized HDs
    } EO;

    utl_StdHdr() : HD(UTL::UTL_HDVOID) {}
    ~utl_StdHdr() { }

    // Structured Variable methods
    utl_StdHdr(UTL::SV_TYPE type, UTL::SV_CONFIG cfg, utl_BasicVar *ptr) : HD(UTL::UTL_HDVOID) { RD.GetPtr() = ptr; RD.Type = type; RD.Cfg = cfg; LO.Guard = utl_StdHdrGuard; RD.IsSlave = false; }
    utl_StdHdr(const UTL::SV_TYPE type, const UTL::SV_CONFIG cfg, const utl_BasicVar *ptr) : HD(UTL::UTL_HDVOID) { RD.GetPtr() = (utl_BasicVar *)ptr; RD.Type = type; RD.Cfg = cfg; LO.Guard = utl_StdHdrGuard; RD.IsSlave = false; }
    utl_StdHdr(UTL::SV_TYPE type, UTL::SV_CONFIG cfg, UTL_MAGIC_TYPE MType) : HD(UTL::UTL_HDVOID) { RD.Type = type; RD.Cfg = cfg; RD.MType = MType; SetGuard(); }
    utl_StdHdr(const UTL::hdr_handle & v1) : HD(v1) { }
    utl_StdHdr(UTL::SV_TYPE type, UTL::SV_CONFIG cfg, int pgid) : HD(UTL::UTL_HDVOID)   { RD.Type = type; RD.Cfg = cfg; RD.Pgid = pgid; }
    void SetRef()                                       { RD.IsRef = true; }
    void SetSlave()                                     { RD.IsSlave = true; }
    bool IsObject() const                               { return RD.IsObj; }
    bool IsValid() const                                { const unsigned short tmp = LO.Guard; return (tmp == utl_StdHdrGuard || (RD.Type == UTL::SV_PIN && RD.Cfg == UTL::SV_SCALAR_M)); }
    void SetGuard()                                     { if (RD.Type != UTL::SV_PIN || RD.Cfg != UTL::SV_SCALAR_M) LO.Guard = utl_StdHdrGuard; }
    
    static const utl_StdHdr &GetHdr(const UTL::hdr_handle &hd)  { return *((const utl_StdHdr *)&hd); };
    static utl_StdHdr &GetHdr(UTL::hdr_handle &hd)              { return *((utl_StdHdr *)&hd); };

    static void CopyHdr(UTL::hdr_handle &hd, const UTL::hdr_handle &ot)
    {
        utl_StdHdr &hd1 = GetHdr(hd);
        bool is_slave = hd1.RD.IsSlave;
        hd = ot;
        if (hd1.RD.IsObj == false)
            hd1.RD.IsSlave = is_slave;
    }

    // Object methods
    utl_StdHdr(UTL::OBJECT_TYPE type, utl_BasicObj *ptr) : HD(UTL::UTL_HDVOID)               { LO.IsObj = true; LO.Ptr = ptr; LO.Type = type; LO.IsLocal = true; LO.Guard = utl_StdHdrGuard; }
    utl_StdHdr(UTL::OBJECT_TYPE type, const utl_BasicObj *ptr) : HD(UTL::UTL_HDVOID)         { LO.IsObj = true; LO.Ptr = (utl_BasicObj *)ptr; LO.Type = type; LO.IsLocal = true; LO.Guard = utl_StdHdrGuard; }
    utl_StdHdr(UTL::OBJECT_TYPE type, const hdr_index_type loc) : HD(UTL::UTL_HDVOID)        { EO.IsObj = true; EO.PtrIndex = loc; EO.Type = type; EO.IsLocal = false; LO.Guard = utl_StdHdrGuard; }
    // Basic objects (Object) (Type Unlocked)
    // Basic RD Object
    static UTL::hdr_handle BasicRD()
    {
        utl_StdHdr oh = utl_StdHdr(UTL::SV_TYPE_NONE, UTL::SV_CONFIG_NONE, (utl_BasicVar *)NULL);
        return oh.HD;
    }
    // Basic Local Object
    static UTL::hdr_handle BasicLO(const UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE)
    {
        utl_StdHdr oh = utl_StdHdr(type,(utl_BasicObj *)NULL);
        oh.LO.IsObj = true;
        oh.LO.IsBasic = true;
        oh.LO.TypeUL = true;
        oh.LO.IsTemp = false;
        oh.LO.IsCreate = false;
        return oh.HD;
    }
    // Basic EnVision Object
    static UTL::hdr_handle BasicGetEO(const UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE)
    {
        utl_StdHdr oh = utl_StdHdr(type,(hdr_index_type)0);
        oh.EO.IsObj = true;
        oh.EO.IsBasic = true;
        oh.EO.TypeUL = true;
        oh.EO.IsFind = false;
        oh.EO.IsTemp = false;
        oh.EO.IsCreate = false;
        return oh.HD;
    }
    static UTL::hdr_handle BasicFindEO(const UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE)
    {
        utl_StdHdr oh = utl_StdHdr(type,(hdr_index_type)0);
        oh.EO.IsObj = true;
        oh.EO.IsBasic = true;
        oh.EO.TypeUL = true;
        oh.EO.IsFind = true;
        oh.EO.IsTemp = false;
        oh.EO.IsCreate = false;
        return oh.HD;
    }

    // Derived objects (Adapterboard, Sites, etc) (Type Locked)
    static UTL::hdr_handle DerivedGetLO(const UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE)
    {
        utl_StdHdr oh = utl_StdHdr(type,(utl_BasicObj *)NULL);
        oh.LO.IsObj = true;
        oh.LO.IsBasic = false;
        oh.LO.TypeUL = false;
        oh.LO.IsTemp = false;
        oh.LO.IsCreate = false;
        return oh.HD;
    }
    static UTL::hdr_handle DerivedGetEO(const UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE)
    {
        utl_StdHdr oh = utl_StdHdr(type,(hdr_index_type)0);
        oh.EO.IsObj = true;
        oh.EO.IsBasic = false;
        oh.EO.TypeUL = false;
        oh.EO.IsFind = false;
        oh.EO.IsTemp = false;
        oh.EO.IsCreate = false;
        return oh.HD;
    }
    static UTL::hdr_handle DerivedFindEO(const UTL::OBJECT_TYPE type = UTL::OBJ_NO_TYPE)
    {
        utl_StdHdr oh = utl_StdHdr(type,(hdr_index_type)0);
        oh.EO.IsObj = true;
        oh.EO.IsBasic = false;
        oh.EO.TypeUL = false;
        oh.EO.IsFind = true;
        oh.EO.IsTemp = false;
        oh.EO.IsCreate = false;
        return oh.HD;
    }
};

typedef utl_StdHdr utl_SVHdr;
typedef utl_StdHdr utl_ObjHdr;


// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************


// ***************************************************************************** 
// utl_BitCountT union, used to fast counting of bit sets.

const int utl_ByteBitSums[256] = {
    0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4, 1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    1, 2, 2, 3, 2, 3, 3, 4, 2, 3, 3, 4, 3, 4, 4, 5, 2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    2, 3, 3, 4, 3, 4, 4, 5, 3, 4, 4, 5, 4, 5, 5, 6, 3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7,
    3, 4, 4, 5, 4, 5, 5, 6, 4, 5, 5, 6, 5, 6, 6, 7, 4, 5, 5, 6, 5, 6, 6, 7, 5, 6, 6, 7, 6, 7, 7, 8
};

union utl_BitCountT {
    int64_t Word;
    unsigned char Bytes[sizeof(int64_t)];

    utl_BitCountT(int64_t v1) : Word(v1)
    { 
    }
    int NumBitsSet() const
    {
        int ret = 0;
        for (unsigned ii = 0; ii < sizeof(int64_t); ii++)
            ret += utl_ByteBitSums[Bytes[ii]];
        return ret;
    }
};

//------------------------------------------------------------------------------

#endif // UTL_OBJHDR_H
