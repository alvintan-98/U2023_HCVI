#include "SiteHolder.h"
#include <boost/thread/recursive_mutex.hpp>
#include <boost/thread/locks.hpp>

namespace UTL { namespace SV { namespace Sites { namespace Internal {

// Force instance() to allocate before threads start
static size_t _dummy = StaticSiteData::NumLoadedSites();
StaticSiteData * StaticSiteData::_instance = NULL;


// Site Holder Base:
namespace bi = boost::intrusive;

typedef bi::list<SiteHolderBase, bi::constant_time_size<false> > siteholder_list_type;
siteholder_list_type & SiteHolderList()
{
    static siteholder_list_type * _instance = NULL;
    return _instance ? *_instance : *(_instance = new siteholder_list_type());
}

boost::recursive_mutex & SiteHolderListMutex()
{
    static boost::recursive_mutex * _instance = NULL;
    return _instance ? *_instance : *(_instance = new boost::recursive_mutex());
}

SiteHolderBase::SiteHolderBase()
{
    siteholder_list_type::node_algorithms::init(this);
    boost::lock_guard<boost::recursive_mutex> lock(SiteHolderListMutex());
    SiteHolderList().push_back(*this);
}

SiteHolderBase::~SiteHolderBase()
{
    boost::lock_guard<boost::recursive_mutex> lock(SiteHolderListMutex());
    siteholder_list_type::node_algorithms::unlink(this);
}
void SiteHolderBase::UpdateLoadedSites(const std::vector<std::pair<int,int> > & indices)
{
    for(SiteHolderBase & holder : SiteHolderList())
    {
        holder.UpdateLoadedSitesImpl(indices);
    }
}


void StaticSiteData::SetLoadedSites(const siteset_type & sites)
{
    sites_lock_type lock(StaticSiteData::Mutex());

    StaticSiteData::NumLoadedSites() = sites.size();
    StaticSiteData::LoadedSitesSet() = sites;
    siteset_type::const_iterator it = sites.begin(), end = sites.end();
    StaticSiteData::LoadedSitesBitset().reset();

    StaticSiteData::PreviousSiteIndexData().swap(StaticSiteData::CurrentSiteIndexData());
    std::fill(StaticSiteData::CurrentSiteIndexData().begin(), StaticSiteData::CurrentSiteIndexData().end(), -1);

    for(int indx = 0; it != end; ++it, ++indx)
    {
        StaticSiteData::CurrentSiteIndexData()[*it] = indx;
        StaticSiteData::LoadedSitesBitset().set(*it);
    }
    UpdateSiteHolders();
}

void StaticSiteData::UpdateSiteHolders()
{
    sites_lock_type lock(StaticSiteData::Mutex());
    const siteset_type & sites = StaticSiteData::LoadedSitesSet();

    std::vector<std::pair<int,int> > indices;
    indices.reserve(sites.size());

    siteset_type::const_iterator it = sites.begin(), end = sites.end();
    for(; it != end; ++it)
        indices.push_back(std::make_pair(StaticSiteData::CurrentSiteIndex(*it),StaticSiteData::PreviousSiteIndex(*it)));

    SiteHolderBase::UpdateLoadedSites(indices);
}

} // Internal

// Instantiates SiteHolder to have the compiler do more compile-time checks here instead of later
template class SiteHolder<int>;

} } } // Sites / SV / UTL

