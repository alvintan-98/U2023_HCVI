#include "IMAFileRW.h"
#include "INIFileRW.h"
#include <ostream>

#include <sstream>

using namespace std;

IMAFileRW::IMAFileRW( const std::string &file )
{
    m_iniFileRW = new INIFileRW( file );
}

IMAFileRW::~IMAFileRW()
{
    delete m_iniFileRW;
}

bool IMAFileRW::isOpened() const 
{
    return m_iniFileRW && m_iniFileRW->isValid();
}


bool IMAFileRW::getSiteInfo( FA_LONG globalSite, FA_LONG &testHead, FA_LONG &site ) const 
{
    if( !m_iniFileRW )
        return false;

    std::ostringstream strGlobalSite;
    strGlobalSite << globalSite;

    string value = m_iniFileRW->getValue( "SiteMap", "Global" + strGlobalSite.str() );

    string::size_type idx = value.find('/');

    string strTestHead;
    string strSite;

    if( idx != string::npos )
    {
        size_t hlen = string("Head").length();
        size_t slen = string("Site").length();

        strTestHead = value.substr( hlen, idx-hlen );
        strSite = value.substr( idx+1+slen );

        std::istringstream ist( strTestHead );
        ist >> testHead;
        std::istringstream iss( strSite );
        iss >> site;
    }

    return !strTestHead.empty() && !strSite.empty();
}

