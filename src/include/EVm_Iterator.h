#ifndef EVM_ITERATOR_H
#define EVM_ITERATOR_H

#include <Multisite.hxx>
#include <Pgid.hxx>
//#include <evIterator.hxx>
#include "EVm_Include.h"

class evPinIterator;
class ev_SiteIterator;

ev_SiteInfo MSDGetSiteInfo(MSD_SITE_INFO_TYPE siteInfoType);

class MSD_ETIC_API MsdPinIterator {
public:
    MsdPinIterator(const EV_Pgid &pgid);

    ~MsdPinIterator();

    int PinIndex() const;
    const EV_Pgid& Pin() const;

    const EV_Pgid& Start();
    const EV_Pgid& Next();
    bool Done() const;
protected:
    evPinIterator* m_pinLoop;

    EV_Pgid m_pin;
    int m_pinIndex;
    bool m_done;
    int m_firstActiveSite;

    void Init(const EV_Pgid& pgid);
};

/* Iterates pins in outer loop and sites in inner loop
   To iterate sites in outer loop, use MsdSitePinIterator instead */
class MSD_ETIC_API MsdChannelIterator {
public:
    MsdChannelIterator(const EV_Pgid &pgid, MSD_SITE_INFO_TYPE siteInfoType = MSD_ACTIVE_SITES);

    MsdChannelIterator(const EV_Pgid &pgid, int mapped, ev_SiteInfo *SiteInfo);
    MsdChannelIterator(int pgid, int mapped, ev_SiteInfo *SiteInfo);
    ~MsdChannelIterator();

    int Channel() const;
    int PinIndex() const;
    int ChanIndex() const;
    int NumSites() const;
    EV_Pgid Pin() const;
    ev_SiteNumber Site() const;
        
    int Start();
    int Next();
    bool Done() const;
protected:
    ev_SiteInfo m_siteInfo;

    ev_SiteIterator* m_siteLoop;
    evPinIterator* m_pinLoop;

    EV_Pgid m_pin;
    int m_pinIndex;
    int m_chanIndex;
    int m_chan;
    int m_site;
    bool m_done;

	void Init(const EV_Pgid& pgid, const ev_SiteInfo& siteInfo);
};

/* Iterates pins in outer loop and sites in inner loop */
class MSD_ETIC_API MsdPinSiteIterator: public MsdChannelIterator {
public:
    MsdPinSiteIterator(const EV_Pgid &pgid, MSD_SITE_INFO_TYPE siteInfoType = MSD_ACTIVE_SITES): MsdChannelIterator(pgid,siteInfoType) {}

    MsdPinSiteIterator(const EV_Pgid &pgid, int mapped, ev_SiteInfo *siteInfo) : MsdChannelIterator(pgid, mapped, siteInfo) {}
    MsdPinSiteIterator(int pgid, int mapped, ev_SiteInfo *siteInfo) : MsdChannelIterator(pgid, mapped, siteInfo) {}
};

/** 
 * Iterates sites in outer loop and pins in inner loop 
 * Do NOT use for iterating through possibly mixed lists of pins an single channel pgid's
 */
class MSD_ETIC_API MsdSitePinIterator: public MsdChannelIterator {
public:
    MsdSitePinIterator(const EV_Pgid &pgid, MSD_SITE_INFO_TYPE siteInfoType = MSD_ACTIVE_SITES): MsdChannelIterator(pgid,siteInfoType) {}

    MsdSitePinIterator(const EV_Pgid &pgid, int mapped, ev_SiteInfo *siteInfo) : MsdChannelIterator(pgid, mapped, siteInfo) {}
    MsdSitePinIterator(int pgid, int mapped, ev_SiteInfo *siteInfo) : MsdChannelIterator(pgid, mapped, siteInfo) {}

};


/** inline definitions **/

inline int MsdPinIterator::PinIndex() const
{
    return m_pinIndex;
}

inline const EV_Pgid& MsdPinIterator::Pin() const
{
    return m_pin;
}

inline bool MsdPinIterator::Done() const
{
    return m_done;
}

inline int MsdChannelIterator::Channel() const
{
    return m_chan;
}

inline int MsdChannelIterator::PinIndex() const
{
    return m_pinIndex;
}

inline int MsdChannelIterator::ChanIndex() const
{
    return m_chanIndex;
}

inline ev_SiteNumber MsdChannelIterator::Site() const
{
    return m_site;
}

inline EV_Pgid MsdChannelIterator::Pin() const
{
    return m_pin;
}

inline int MsdChannelIterator::NumSites() const
{
    return m_siteInfo.NumberOfSites();
}

inline bool MsdChannelIterator::Done() const
{
    return m_done;
}


#endif //EVM_CHANMAP_H
