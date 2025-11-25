#include <EVm_Iterator.h>
#include <evIterator.hxx>
#include <PinAttr.hxx>

MsdPinIterator::MsdPinIterator(const EV_Pgid &pgid)
{
    Init(pgid);
}

void MsdPinIterator::Init(const EV_Pgid& pgid)
{
    if (pgid != EV_Pgid::NIL && ((int)pgid != TR_NULL_PIN)) 
        m_pinLoop = new evPinIterator(pgid);
    else
        m_pinLoop = (evPinIterator*) 0;

    ev_SiteInfo siteInfo = MSDGetSiteInfo(MSD_ACTIVE_SITES);
    ev_SiteIterator siteLoop(siteInfo);
    m_firstActiveSite = siteLoop.Start();
    
    m_pin = TR_NULL_PIN; // to compensate for a bug in evPinIterator
    m_pinIndex = -1;
    m_done = true;
}

MsdPinIterator::~MsdPinIterator()
{
    delete m_pinLoop;
}

const EV_Pgid& MsdPinIterator::Start()
{
    if (m_pinLoop) {
        m_pinLoop->Start();
        m_pin = m_pinLoop->Next(); // to compensate for a bug in evPinIterator

        while (m_pin.GetTCNum(m_firstActiveSite) == -1 && !m_pinLoop->Done()) {
            m_pin = m_pinLoop->Next();
        }

        m_done = m_pinLoop->Done();
        m_pinIndex = 0;        
    }
    else {
        m_pinIndex = 0; // can be used to get pin count
        m_done = true;
        m_pin = TR_NULL_PIN;
    }
    return m_pin;
}

const EV_Pgid& MsdPinIterator::Next()
{
    m_pin = m_pinLoop->Next();
    m_pinIndex++;
    while (m_pin.GetTCNum(m_firstActiveSite) == -1 && !m_pinLoop->Done()) {
        m_pin = m_pinLoop->Next();
    }

    if (m_pinLoop->Done())  {
        // do not reset m_pinIndex so it can be used for number of pins iterated
        m_pin = TR_NULL_PIN;
        m_done = true;
    }
    return m_pin;
}

MsdChannelIterator::MsdChannelIterator(const EV_Pgid &pgid, MSD_SITE_INFO_TYPE siteInfoType)
{
    m_siteInfo = MSDGetSiteInfo(siteInfoType);

    Init(pgid, m_siteInfo);
}

MsdChannelIterator::MsdChannelIterator(const EV_Pgid &pgid, int mapped, ev_SiteInfo *siteInfo)
{
    if (siteInfo != NULL)
        m_siteInfo = *siteInfo;
    else
        m_siteInfo = MSDGetSiteInfo(MSD_ACTIVE_SITES);

    Init(pgid, m_siteInfo);
}

MsdChannelIterator::MsdChannelIterator(int pgid, int mapped, ev_SiteInfo *siteInfo)
{
    if (siteInfo != NULL)
        m_siteInfo = *siteInfo;
    else
        m_siteInfo = MSDGetSiteInfo(MSD_ACTIVE_SITES);

    Init(pgid, m_siteInfo);
}

void MsdChannelIterator::Init(const EV_Pgid& pgid, const ev_SiteInfo& siteInfo)
{
    m_siteLoop = new ev_SiteIterator(m_siteInfo);

    if (pgid != EV_Pgid::NIL && ((int)pgid != TR_NULL_PIN) && pgid.Valid() && pgid.NumPins() > 0) 
        m_pinLoop = new evPinIterator(pgid);
    else
        m_pinLoop = (evPinIterator*) 0;

    m_site = ev_NoSite;
    m_pin = TR_NULL_PIN; // to compensate for a bug in evPinIterator
    m_pinIndex = -1;
    m_chanIndex = -1;
    m_chan = -1;
    m_done = true;
}

MsdChannelIterator::~MsdChannelIterator()
{
    delete m_siteLoop;
    if (m_pinLoop)
    delete m_pinLoop;
}

int MsdChannelIterator::Start()
{
    bool first_loop = true;
    do {
        if (first_loop) {
            first_loop = false;
            m_site = m_siteLoop->Start();
            if (m_pinLoop) {
                m_pinLoop->Start();
                m_pin = m_pinLoop->Next(); // to compensate for a bug in evPinIterator
                m_pinIndex = 0;
                m_chanIndex = 0;
                while ((m_chan = m_pin.GetTCNum(m_site)) == -1 && !m_pinLoop->Done()) {
                    m_pin = m_pinLoop->Next();
                }

                if (m_pinLoop->Done())  {
                    m_chan = -1;
                }

                m_done = m_pinLoop->Done() || m_siteLoop->Done();
            }
            else {
                m_pin = TR_NULL_PIN; // to compensate for a bug in evPinIterator
                m_pinIndex = 0; // keep this at 0 so that it can be used for number of pins iterated
                m_chanIndex = 0;
                m_chan = -1;
                m_done = true;
            }
            m_chan = evTestChAttrFilter::CheckFilterAttr (m_chan);
        }
        else {
            m_chan = Next();
            if (m_chan == -1) {
                return m_chan;
            }
        }
    } while ((m_chan == TR_NULL_PIN) && (m_done == false));
    return m_chan;
}

int MsdChannelIterator::Next()
{
    do {
        m_chanIndex++;
        m_site = m_siteLoop->Next();
        if (m_siteLoop->Done() || m_pin.IsTCh()) {
            m_pin = m_pinLoop->Next();
            m_site = m_siteLoop->Start();
            m_pinIndex++;

            while ((m_chan = m_pin.GetTCNum(m_site)) == -1 && !m_pinLoop->Done()) {
                m_pin = m_pinLoop->Next();
            }

            if (m_pinLoop->Done())  {
                m_chan = -1;
                // do NOT reset pin and channel indices here
                // they can be used for reading total number of pins and channels elsewhere
                m_done = true;
                return m_chan;
            }
        }
        else {
            m_chan = m_pin.GetTCNum(m_site);
        }
        m_chan = evTestChAttrFilter::CheckFilterAttr (m_chan);
    } while (m_chan == TR_NULL_PIN);
    return m_chan;
}


