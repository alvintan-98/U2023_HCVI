#include <EVm_Iterator.h>

MsdPinIterator::MsdPinIterator(const EV_Pgid &pgid)
{

}

void MsdPinIterator::Init(const EV_Pgid& pgid)
{
}

MsdPinIterator::~MsdPinIterator()
{

}

const EV_Pgid& MsdPinIterator::Start()
{
  m_pin = TR_NULL_PIN;
  return m_pin;
}

const EV_Pgid& MsdPinIterator::Next()
{
  m_pin = TR_NULL_PIN;
  return m_pin;
}

MsdChannelIterator::MsdChannelIterator(const EV_Pgid &pgid, MSD_SITE_INFO_TYPE siteInfoType)
{
}

void MsdChannelIterator::Init(const EV_Pgid& pgid, const ev_SiteInfo& siteInfo)
{
}

MsdChannelIterator::~MsdChannelIterator()
{
}

int MsdChannelIterator::Start()
{
    return -1;
}

int MsdChannelIterator::Next()
{
    return -1;
}


