#pragma once
// Site support for things that need to know when sites change, or make use of an efficient indexing method for LoadedSites.
#include <UnisonGlobals.h>

#include <bitset>
#include <vector>
#include <boost/thread/lock_guard.hpp>
#include <boost/thread/recursive_mutex.hpp>
#include <boost/function.hpp>
#include <boost/call_traits.hpp>
#include <boost/foreach.hpp>
#include <boost/container/flat_set.hpp>


#define INLINE() __attribute__((always_inline))

namespace UTL { namespace SV { namespace Sites {

namespace Internal {

    // Internal support API, should not need to use this - use the SiteHolder<T> template instead
    struct StaticSiteData
    {
    public:
        // Typedefs
        typedef boost::container::flat_set<UTL::SITE> siteset_type;
        typedef std::bitset<UTL::MAX_SUPPORTED_SITES> sitebitset_type;

        typedef boost::recursive_mutex sites_mutex_type;
        typedef boost::lock_guard<sites_mutex_type> sites_lock_type;

    public:
        static size_t & NumLoadedSites() INLINE()
        {
            return instance()->_NumLoadedSites;
        }

        static siteset_type & LoadedSitesSet() INLINE()
        {
            return instance()->_LoadedSitesSet;
        }

        static sitebitset_type & LoadedSitesBitset() INLINE()
        {
            return instance()->_LoadedSitesBitset;
        }

        static std::vector<int> & CurrentSiteIndexData() INLINE()
        {
            return instance()->_CurrentSiteIndexData;
        }

        static std::vector<int> & PreviousSiteIndexData() INLINE()
        {
            return instance()->_PreviousSiteIndexData;
        }

        static std::vector<int> & LoadedSitesIndices() INLINE()
        {
            return instance()->_LoadedSitesIndices;
        }

        static int CurrentSiteIndex(UTL::SITE site) INLINE()
        {
            return CurrentSiteIndexData()[site];
        }
        
        static int PreviousSiteIndex(UTL::SITE site) INLINE()
        {
            return PreviousSiteIndexData()[site];
        }

        static void SetActiveSites(const siteset_type & sites);
        static void SetLoadedSites(const siteset_type & sites);

        static void UpdateSiteHolders();
    private:
        StaticSiteData() : 
            _NumLoadedSites(0),
            _LoadedSitesSet(),
            _LoadedSitesBitset(),
            _CurrentSiteIndexData(UTL::MAX_SUPPORTED_SITES,-1), _PreviousSiteIndexData(UTL::MAX_SUPPORTED_SITES,-1),
            _LoadedSitesIndices(),
            _Mutex()
        {
            _LoadedSitesIndices.reserve(UTL::MAX_SUPPORTED_SITES);
            _LoadedSitesSet.reserve(UTL::MAX_SUPPORTED_SITES);
        }

        static sites_mutex_type & Mutex() INLINE()
        {
            return instance()->_Mutex;
        }

        static StaticSiteData * _instance;
        static StaticSiteData * instance() INLINE()
        {
            return _instance ? _instance : (_instance = new StaticSiteData());
        }

        size_t _NumLoadedSites;
        siteset_type _LoadedSitesSet;
        sitebitset_type _LoadedSitesBitset;
        std::vector<int> _CurrentSiteIndexData;
        std::vector<int> _PreviousSiteIndexData;
        std::vector<int> _LoadedSitesIndices;
        sites_mutex_type _Mutex;
    };

}

inline bool IsLoadedSite(UTL::SITE site)
{
    return Internal::StaticSiteData::LoadedSitesSet().find(site) != Internal::StaticSiteData::LoadedSitesSet().end();
}


} } } // Internal / Sites / SV / UTL
