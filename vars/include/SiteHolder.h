#pragma once
#include "SiteSupport.h"

#include <stdexcept>
#include <boost/shared_ptr.hpp>
#include <boost/make_shared.hpp>

#include <boost/intrusive/list.hpp>

namespace UTL { namespace SV { namespace Sites {

namespace Internal {

    // Allows for the container type to allocate the per-site types in case they need to do extra setup
    template<class T>
    struct MultisiteAllocator
    {
        MultisiteAllocator(T & var) : _var(var) {}

        boost::shared_ptr<typename T::site_type> operator()() const
        {
            return _var.AllocateNewSiteData();
        }

        const T & _var;
    };

    template<class T>
    struct DefaultAllocator
    {
        boost::shared_ptr<T> operator()() const
        {
            return boost::make_shared<T>();
        }
    };


    // Base class for SiteHolder<T>, acts like a doubly linked list - allows for quick insertion/removal from the list
    // This list is used to update SiteHolder<T> types so they can reallocate when LoadedSites changes.
    class SiteHolderBase : public boost::intrusive::list_base_hook<boost::intrusive::link_mode<boost::intrusive::normal_link> >
    {
    public:
        SiteHolderBase();
        virtual ~SiteHolderBase();
        static void UpdateLoadedSites(const std::vector<std::pair<int,int> > & indices);

    private:
        SiteHolderBase(SiteHolderBase const &);
        virtual void UpdateLoadedSitesImpl(const std::vector<std::pair<int,int> > & indices) = 0;
    };

} // Internal

// The SiteHolder class stores data per-site in a vector interface.
// Uses boost::shared_ptr's so the vector can be resized and re-ordered without reallocation
// The behavior is this:
// LoadedSites are ordered from 0 to X (X being # of loaded sites) when SetLoadedSites called
// This creates the indices for the vector used in SiteHolder
// When SetLoadedSites is called again, UpdateLoadedSitesImpl is called which reallocates
// the vector in SiteHolder if necessary, filling it back in with the previous data for any sites
// that still exist.
// When SetActiveSites is called, a vector of size UTL::MAX_SUPPORTED_SITES is filled in to act
// like a map of UTL::SITE to index. 
// StaticSiteData::CurrentSiteIndex(UTL::SITE) provides input to this interface.
// This is to move the lookup overhead of UTL::SITE to SetLoadedSites and SetActiveSites,
// so that the site index itself is O(1).
template<class T>
class SiteHolder : public Internal::SiteHolderBase
{
public:
    typedef T type;
    typedef boost::shared_ptr<T> ptr_type;
    typedef boost::function<ptr_type (void)> AllocatorType;
    typedef typename boost::call_traits<T>::param_type param_type;

    SiteHolder(AllocatorType _allocator = Internal::DefaultAllocator<T>()) : Internal::SiteHolderBase(),
        Data(Internal::StaticSiteData::NumLoadedSites()), Allocator(_allocator)
    {
    }
    SiteHolder(const SiteHolder & ot, AllocatorType _allocator) : Internal::SiteHolderBase(),
        Data(ot.Data), Allocator(_allocator)
    {
    }
    // Copy constructor - only use this if you are sure your Allocator can be copied
    SiteHolder(const SiteHolder & ot) : Internal::SiteHolderBase(),
        Data(ot.Data), Allocator(ot.Allocator)
    {
    }
    template<class OT>
    SiteHolder(const SiteHolder<OT> & ot, AllocatorType _allocator = Internal::DefaultAllocator<T>()) : Internal::SiteHolderBase(),
        Data(Internal::StaticSiteData::NumLoadedSites()), Allocator(_allocator)
    {
        for(UTL::SITE site : Internal::StaticSiteData::LoadedSitesSet())
		{
            if (ot.SiteHasData(site))
                operator()(site) = ot.operator()(site);
		}
    }
    ~SiteHolder()
    {
    }

    T & operator()(UTL::SITE site)
    {
        int index = Internal::StaticSiteData::CurrentSiteIndex(site);
        if (index != -1)
        {
            boost::shared_ptr<T> & val = Data[index];
            if (!val || !val.unique())
            {
                if (val)
                    val = boost::make_shared<T>(*val);
                else
                    val = Allocator();
            }

            return *val;
        }

        throw std::runtime_error("Invalid Site");
    }
    const T & operator()(UTL::SITE site) const
    {
        int index = Internal::StaticSiteData::CurrentSiteIndex(site);
        if (index != -1)
        {
            const ptr_type & val = Data[index];
            if (val)
                return *val;
        }

        throw std::runtime_error("Invalid Site");
    }

    bool SiteHasPointer(UTL::SITE site) const
    {
        int index = Internal::StaticSiteData::CurrentSiteIndex(site);
        if (index != -1)
            return bool(Data[index]);
        throw std::runtime_error("Invalid Site");
    }

    void SetSite(UTL::SITE site, ptr_type ptr)
    {
        int index = Internal::StaticSiteData::CurrentSiteIndex(site);
        if (index != -1)
        {
            Data[index] = ptr;
        }
        else
        {
            throw std::runtime_error("Invalid Site");
        }
    }

    const std::vector<ptr_type> & GetData() const
    {
        return Data;
    }

    std::vector<ptr_type> & GetData()
    {
        return Data;
    }

    void ClearSite(UTL::SITE site)
    {
        int index = Internal::StaticSiteData::CurrentSiteIndex(site);
        if (index != -1)
        {
            ptr_type & val = Data[index];
            if (val)
                val.reset();
        }
    }

    void Clear()
    {
        for (ptr_type & val : Data)
        {
            if (val)
                val.reset();
        }
    }

    void SetAllocator(AllocatorType allocator)
    {
        Allocator = allocator;
    }

private:
    void UpdateLoadedSitesImpl(const std::vector<std::pair<int,int> > & indices)
    {
        typedef std::pair<int,int> pair_type;
        std::vector<ptr_type> NewData(Internal::StaticSiteData::NumLoadedSites());

        for (const pair_type & it : indices)
        {
            if (it.second >= 0)
                NewData[it.first].swap(Data[it.second]);
        }
        Data.swap(NewData);
    }
    std::vector<ptr_type> Data;
    AllocatorType Allocator;
};

// Instantiate basic type to enforce code above compiles - intantiation in SiteSupport.cpp
extern template class SiteHolder<int>;

} } } // Sites / SV / UTL
