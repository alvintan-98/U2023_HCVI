#pragma once
#include "utl_ObjHdr.h"
#include "ExternalVarSupport.h"

struct CommonGeneric
{

    // Helper class as HD is protected on BasicVar, not private
    template<class T> class Derived : public T
    {
        friend class CommonGeneric;
    };
    
    static UTL::hdr_handle & GetHandle(UTL::hdr_handle & ot)
    {
        return ot;
    }
    
    static const UTL::hdr_handle & GetHandle(const UTL::hdr_handle & ot)
    {
        return ot;
    }
    
    static UTL::hdr_handle & GetHandle(UTL::hdr_handle * ot)
    {
        return *ot;
    }
    
    static const UTL::hdr_handle & GetHandle(const UTL::hdr_handle * ot)
    {
        return *ot;
    }

    template<class T> static UTL::hdr_handle & GetHandle(T * ot)
    {
        return static_cast<Derived<T>*>(ot)->HD;
    }
    template<class T> static UTL::hdr_handle & GetHandle(T & ot) { return GetHandle(&ot); }
    
    template<class T> static utl_StdHdr & GetStdHdr(T * ot)
    {
        return *reinterpret_cast<utl_StdHdr*>(&GetHandle(ot));
    }
    template<class T> static utl_StdHdr & GetStdHdr(T & ot) { return GetStdHdr(&ot); }
    
    template<class T> static const UTL::hdr_handle & GetHandle(const T * ot)
    {
        return static_cast<const Derived<T>*>(ot)->HD;
    }
    template<class T> static const UTL::hdr_handle & GetHandle(const T & ot) { return GetHandle(&ot); }
    
    template<class T> static const utl_StdHdr & GetStdHdr(const T * ot)
    {
        return *reinterpret_cast<const utl_StdHdr*>(&GetHandle(ot));
    }
    template<class T> static const utl_StdHdr & GetStdHdr(const T & ot) { return GetStdHdr(&ot); }

    template<class PTR, class T> static PTR * GetRDPtr(T * ot)
    {
        utl_StdHdr & hd = GetStdHdr(ot);
#ifdef DEBUG
        PTR * ptr = dynamic_cast<PTR*>(hd.RD.GetPtr());
        if (ptr == NULL && hd.RD.GetPtr() != NULL)
            utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid cast from one SV type to another");
#else
        PTR * ptr = static_cast<PTR*>(hd.RD.GetPtr());
#endif
        return ptr;
    }
    template<class PTR, class T> static PTR * GetRDPtr(T & ot) { return GetRDPtr<PTR>(&ot); }

    template<class PTR, class T> static const PTR * GetRDPtr(const T * ot)
    {
        const utl_StdHdr & hd = GetStdHdr(ot);
#ifdef DEBUG
        const PTR * ptr = dynamic_cast<const PTR*>(hd.RD.GetPtr());
        if (ptr == NULL && hd.RD.GetPtr() != NULL)
            utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid cast from one SV type to another");
#else
        const PTR * ptr = static_cast<const PTR*>(hd.RD.GetPtr());
#endif
        return ptr;
    }
    template<class PTR, class T> static const PTR * GetRDPtr(const T & ot) { return GetRDPtr<PTR>(&ot); }



    template<class PTR, class T> static PTR * GetLOPtr(T * ot)
    {
        utl_StdHdr & hd = GetStdHdr(ot);
#ifdef DEBUG
        PTR * ptr = dynamic_cast<PTR*>(hd.LO.Ptr);
        if (ptr == NULL && hd.LO.Ptr != NULL)
            utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid cast from one SV type to another");
#else
        PTR * ptr = static_cast<PTR*>(hd.LO.Ptr);
#endif
        return ptr;
    }
    template<class PTR, class T> static PTR * GetLOPtr(T & ot) { return GetLOPtr<PTR>(&ot); }

    template<class PTR, class T> static const PTR * GetLOPtr(const T * ot)
    {
        const utl_StdHdr & hd = GetStdHdr(ot);
#ifdef DEBUG
        const PTR * ptr = dynamic_cast<const PTR*>(hd.LO.Ptr);
        if (ptr == NULL && hd.LO.Ptr != NULL)
            utl_SVReportError(UTL_ERR_INVALID_PARAMETER, "Invalid cast from one SV type to another");
#else
        const PTR * ptr = static_cast<const PTR*>(hd.LO.Ptr);
#endif
        return ptr;
    }
    template<class PTR, class T> static const PTR * GetLOPtr(const T & ot) { return GetLOPtr<PTR>(&ot); }
};
