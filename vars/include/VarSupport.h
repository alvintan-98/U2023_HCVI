#pragma once

#include <UnisonVars.h>
#undef TC
#undef A
#undef V
#undef F
#undef data_t
#ifndef NDEBUG
#define NDEBUG
#endif
#include "ExternalVarSupport.h"
#include "utl_ObjHdr.h"
#include <cosmlib/thread_support/AtomicCounter.h>

#include <boost/intrusive/list.hpp>
#include <mutex>

typedef std::recursive_mutex sv_mutex_type;

// ***************************************************************************** 
// The utl_BasicVar is the base class used for all the internal structured variable.
// It facilitates storage and service of the common parameters of the variables. There
// is a set of virtual functions that this class supports but this class represents
// the UTL::BasicVar portion of the structured variables, so it is not abstract.

class utl_BasicRef;

// S1D Iter support
class utl_IterRefs
{
public:
    utl_IterRefs() : _head() {}
    void insert(UTL::Iter1DDataBase &);
    static void remove(UTL::Iter1DDataBase &);
    template<class T> UTL::Iter1DData<T> * head() { return static_cast<UTL::Iter1DData<T>*>(&_head); }
    template<class T> const UTL::Iter1DData<T> * head() const { return static_cast<UTL::Iter1DData<T>*>(&_head); }
private:
    UTL::Iter1DDataBase _head;
};

typedef boost::intrusive::list_base_hook<
            boost::intrusive::link_mode<
                boost::intrusive::auto_unlink
            >
        > auto_unlink_hook_type;

class utl_BasicVar : public auto_unlink_hook_type
{
public:
    utl_BasicVar(UTL::SV_TYPE type, UTL::SV_CONFIG config) : 
        Type(type),
        Config(config),
        NCopys(1),
        NRefs(0),
        id(nextBasicvar()),
        isVoid(false),
        isOptForLoadedSites(false),
        iterators(),
        mtx()
    {
    }
    utl_BasicVar(const utl_BasicVar &ot) :
        Type(ot.Type),
        Config(ot.Config),
        NCopys(1),
        NRefs(0),
        id(nextBasicvar()),
        isVoid(false),
        isOptForLoadedSites(false),
        iterators(),
        mtx()
    {
    }
    virtual ~utl_BasicVar()
    {
    }
    utl_BasicVar &operator = (const utl_BasicVar &ot);

    inline UTL::SV_TYPE GetType() const
    {
        return Type;
    }
    inline UTL::SV_CONFIG GetConfig() const
    {
        return Config;
    }
    inline virtual bool NeedsEvaluation() const
    {
        return false;
    }
    inline virtual UTL::SV_CONFIG GetDataConfig() const
    {
        return Config;
    }                                                                  // Data config used for single value optimizations
    virtual const UTL::StringS GetText() const = 0;
    inline virtual void Print(std::ostream &strm = std::cout) const
    {
        strm << (const char*)GetText();
    }

    virtual bool IsVoidValue() const
    {
        return false;
    }

    virtual void CopyContent(const utl_BasicVar &ot) = 0;
    virtual bool Compare(const utl_BasicVar &ot) const = 0;
    virtual void Reclaim() = 0;                                        // puts variable in save stack
    inline virtual void Cleanup()
    {
    }                                                                  // cleans up during Reclaim() if necessary
    virtual bool AddRef(utl_BasicRef &) const = 0;
    virtual bool DelRef(utl_BasicRef &) const = 0;
    virtual UTL::hdr_handle ForceCopy(utl_BasicVar *&ptr) = 0;
    virtual UTL::BasicVar *GetSlaveVar(UTL::SITE site) = 0;
    virtual const UTL::BasicVar *GetSlaveVar(UTL::SITE site) const = 0;
    inline virtual const utl_SVHdr *GetSiteHdr(UTL::SITE) const
    {
        return NULL;
    }
    inline virtual utl_SVHdr *GetSiteHdr(UTL::SITE)
    {
        return NULL;
    }
    inline virtual int GetDimension(int dim) const                     // dim 0 is number of dimensions, dim 1 - 3 are dimension sizes
    {
        return((dim >= 0) && (dim <= 1)) ? 1 : 0;
    }

    template<class ST> inline bool GetPointers(ST *&start, ST *&stop)
    {
        return iGetPointers(start,stop);
    }
    template<class ST> inline bool GetPointers(const ST *&start, const ST *&stop) const
    {
        return iGetPointers(start,stop);
    }
    template<class ST> inline bool GetMinValue(ST &minValue)
    {
        const ST *itr, *stop;
        bool rval = GetPointers (itr, stop);
        if (rval)
        {
        minValue = *itr++;
        while (itr < stop)
            minValue = std::min(minValue, *itr++);
        }
        return rval;
    }
    template<class ST> inline bool GetMaxValue(ST &maxValue)
    {
        const ST *itr, *stop;
        bool rval = GetPointers (itr, stop);
        if (rval)
        {
            maxValue = *itr++;
            while (itr < stop)
                maxValue = std::max(maxValue, *itr++);
        }
        return rval;
    }
    struct NRefsException : public std::exception
    {
    };
    struct NCopysException : public std::exception
    {
    };

    bool IsVoid() const
    {
        return isVoid;
    }
    void SetVoid(bool val)
    {
        if (isVoid != val)
        {
            isVoid = val;
            NotifyRefsOfChange();
        }
    }

    inline bool IsOptForLoadedSites() const
    {
        return isOptForLoadedSites;
    }

    inline void OptForLoadedSites(bool opt_loaded = true)
    {
        isOptForLoadedSites = opt_loaded;
    }

    inline signed int GetNumCopys() const
    {
        return NCopys.get();
    }
    inline signed int IncCopys()
    {
        NCopys.inc();
        return GetNumCopys();
    }
    inline signed int DecCopys()
    {
        signed int copies = GetNumCopys();
        if ( copies == 0 )
        {
            utl_SVReportError(UTL_ERR_INTERNAL,"Internal error.");
        }
        if (copies > 0)
        {
            NCopys.dec();
            return NCopys.get();
        }
        return 0;
    }
    inline signed int GetNumRefs() const
    {
        return NRefs.get();
    }
    inline signed int IncRefs()
    {
        std::lock_guard<sv_mutex_type> lock(mutex());
        IncCopys();
        NRefs.inc();
        return GetNumRefs();
    }
    inline signed int DecRefs()
    {
        signed int refs = GetNumRefs();
        if ( refs == 0 )
        {
            utl_SVReportError(UTL_ERR_INTERNAL,"Internal error.");
        }
        
        std::lock_guard<sv_mutex_type> lock(mutex());
        DecCopys();
        if (refs > 0)
        {
            NRefs.dec();
            return NRefs.get();
        }
        return 0;
    }
    inline void InitRefs()
    {
        NCopys = 1;  NRefs = 0;
        isVoid = false;
    }

    inline UTL::hdr_handle GetHandle(UTL::SV_TYPE type, UTL::SV_CONFIG cfg) const
    {
        utl_SVHdr hd(type, cfg, this); return hd.HD;
    }


    virtual const std::type_info * GetEnumType() const
    {
        return NULL;
    }
    virtual UTL::StringS GetEnumName() const
    {
        return UTL::UTL_VOID;
    }

    utl_IterRefs & Iterators() { return iterators; }
    const utl_IterRefs & Iterators() const { return iterators; }

    static void InitGlobalsOnStart();

    virtual void ClearScalarValue() {}

    // Used to reallocate sites when they change
    static void UpdateSites(int old_max_site);
    virtual void RegenVars(int) {};

    //typedef boost::lockfree::queue<utl_BasicVar*> AllVarsPendingQueueType;
    //static AllVarsPendingQueueType & AllVarsPendingQueue();

    void AppendToMultisiteVarList();
    sv_mutex_type & mutex() const { return mtx; }

private:
    UTL::SV_TYPE Type;
    UTL::SV_CONFIG Config;
    LTXC::Cosmos::AtomicCounter NCopys;                                // number of smart copy variables pointing to me
    LTXC::Cosmos::AtomicCounter NRefs;                                 // number of reference objects pointing to me
    size_t id;
    bool isVoid;
    bool isOptForLoadedSites;
    utl_IterRefs iterators;

    mutable sv_mutex_type mtx;

    utl_BasicVar();                                                    // disable default constructor

    static size_t nextBasicvar();

    inline virtual bool iGetPointers(int *&p1, int *&p2)
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(const int *&p1, const int *&p2) const
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(unsigned *&p1, unsigned *&p2)
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(const unsigned *&p1, const unsigned *&p2) const
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(double *&p1, double *&p2)
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(const double *&p1, const double *&p2) const
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(bool *&p1, bool *&p2)
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(const bool *&p1, const bool *&p2) const
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(std::string *&p1, std::string *&p2)
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(const std::string *&p1, const std::string *&p2) const
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(UTL::StringS *&p1, UTL::StringS *&p2)
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(const UTL::StringS *&p1, const UTL::StringS *&p2) const
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(UTL::Object *&p1, UTL::Object *&p2)
    {
        p1 = p2 = NULL;
        return false;
    }
    inline virtual bool iGetPointers(const UTL::Object *&p1, const UTL::Object *&p2) const
    {
        p1 = p2 = NULL;
        return false;
    }

    virtual void NotifyRefsOfChange() {}
public:
    virtual void NotifyOfStorageChange() {}
};

template<class T>
struct utl_BasicVarM
{
    utl_BasicVarM()
    {
        static_cast<T*>(this)->AppendToMultisiteVarList();
    }
};

class utl_BasicArrayOfVarBase : public utl_BasicVar
{
public:
    utl_BasicArrayOfVarBase(UTL::SV_TYPE type, UTL::SV_CONFIG cfg) : 
        utl_BasicVar(UTL::SV_ARRAY_OF, UTL::SV_CONFIG_NONE), ArrayType(type), ArrayConfig(cfg)
    {
    }
    virtual ~utl_BasicArrayOfVarBase()
    {
    }

    // Fixed Config/Type methods:
    UTL::SV_CONFIG  GetArrayConfig() const
    {
        return ArrayConfig;
    }
    UTL::SV_TYPE    GetArrayType() const
    {
        return ArrayType;
    }

    virtual int GetSize() const
    {
        return 0;
    }

    virtual UTL::BasicVar GetVar(int /*index*/) const
    {
        return UTL::UTL_VOID;
    }
private:
    UTL::SV_TYPE    ArrayType;
    UTL::SV_CONFIG  ArrayConfig;
};

// Legacy IDE Support - DO NOT USE FOR NEW CODE
int UTL_GetVirtualMemorySize(const utl_StdHdr &hd);
int UTL_GetVirtualMemorySize(const utl_StdHdr &hd, UTL::SITE site);
int UTL_GetDimensionSizes(const utl_StdHdr &hd, int *dims, int dimsize);
int UTL_GetDimensionSizes(const utl_StdHdr &hd, UTL::SITE site, int *dims, int dimsize);
bool UTL_GetVirtualMemory(const utl_StdHdr &hd, void *data, int num_bytes);
bool UTL_GetVirtualMemory(const utl_StdHdr &hd, UTL::SITE site, void *data, int num_bytes);
bool UTL_SetVirtualMemory(utl_StdHdr &hd, const void *data, int num_bytes);
bool UTL_SetVirtualMemory(utl_StdHdr &hd, UTL::SITE site, const void *data, int num_bytes);
