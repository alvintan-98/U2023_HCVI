//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCPatFileHeader.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    Pattern file header container class
//
//--------------------------------------------------------------

#include "CSCPatBurstPatList.h"
#include "CSCRtomVersion.h"
#include "CSCRtomResources.h"
#include "XMLSerializer.h"

using namespace std;


///////////////////////////////////////////////////////////////
//>>CSCPatBurstPatListItemBase methods
void CSCPatBurstPatListItemBase::setPatternName( const std::string& patternName )
{ 
        m_patternName = patternName;
}

std::string CSCPatBurstPatListItemBase::getPatternName() const
{ 
    return m_patternName; 
}

void CSCPatBurstPatListItemBase::setStartLabel( const std::string& startLabel )
{ 
    m_startLabel = startLabel;
}

std::string CSCPatBurstPatListItemBase::getStartLabel() const
{ 
    return m_startLabel; 
}

void CSCPatBurstPatListItemBase::setStopLabel( const std::string& stopLabel )
{ 
    m_stopLabel = stopLabel;
}

std::string CSCPatBurstPatListItemBase::getStopLabel() const
{ 
    return m_stopLabel; 
}

bool operator==( const CSCPatBurstPatListItemBase& x, const CSCPatBurstPatListItemBase& y )
{
    if( x.getPatternName() == y.getPatternName()
        && x.getStartLabel() == y.getStartLabel()
        && x.getStopLabel() == y.getStopLabel() )
    {
        return true;
    }

    return false;
}
//<<

///////////////////////////////////////////////////////////////
//>>CSCPatBurstPatListItemRTOM methods
void CSCPatBurstPatListItemRTOM::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr( parent, "patternName", getPatternName() );
    XMLSerializer::setAttr( parent, "startLabel", getStartLabel() );
    XMLSerializer::setAttr( parent, "stopLabel", getStopLabel() );
}


void CSCPatBurstPatListItemRTOM::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    std::string patternName;
    std::string startLabel;
    std::string stopLabel;

    XMLSerializer::getAttr( parent, "patternName",patternName  );
    XMLSerializer::getAttr( parent, "startLabel", startLabel );
    XMLSerializer::getAttr( parent, "stopLabel", stopLabel  );

    setPatternName( patternName );
    setStartLabel( startLabel  );
    setStopLabel( stopLabel );
}
void CSCPatBurstPatListItemRTOM::serialize(iostream& stream, bool bSave, void* pParam)
{
    // should serialize/deserialize m_startLabel and m_stopLabel data
    if (bSave)
    {
        writeStream(stream, getPatternName() );
        writeStream(stream, getStartLabel());
        writeStream(stream, getStopLabel());
    }
    else
    {
        std::string tmpPatternName;
        std::string tmpStartLabel;
        std::string tmpStopLabel;

        readStream( stream, tmpPatternName );
        readStream( stream, tmpStartLabel );
        readStream( stream, tmpStopLabel );

        setPatternName( tmpPatternName );
        setStartLabel( tmpStartLabel );
        setStopLabel( tmpStopLabel );
    }
}
//<<

///////////////////////////////////////////////////////////////
//>>CSCPatBurstPatList methods    
CSCPatBurstPatList& CSCPatBurstPatList::operator=(const CSCPatBurstPatList& inData)
{
    if ( &inData != this )
    {
        clear();

        std::vector<CSCPatBurstPatListItemBase*>::const_iterator it;
        for(    it = inData.m_vPatListItems.begin();
                it != inData.m_vPatListItems.end();
                ++it )
        {
            addPatListItem( new CSCPatBurstPatListItemBase( **it ) );
        }
    }

    return (*this);
}


void CSCPatBurstPatList::clear()
{
    vector<CSCPatBurstPatListItemBase*>::iterator it;
    
    for(    it = m_vPatListItems.begin();
            it != m_vPatListItems.end();
            ++it)
    {
        //std::cout << "CSCPatBurstPatList::clear(): Deleted pPatListItem=" << (*it) << std::endl;
        delete (*it);
    }

    m_vPatListItems.clear();
}

void CSCPatBurstPatList::addPatListItem( CSCPatBurstPatListItemBase* pItem )
{
    m_vPatListItems.push_back( pItem  );
}


const std::vector<CSCPatBurstPatListItemBase*>& CSCPatBurstPatList::getPatList()
const
{
    return m_vPatListItems;
}


//RTOM rutines
void CSCPatBurstPatList::marshal(DOMElement *elem)
{
    // should marshal m_patternOptions data
    //convert vector<CSCPatBurstPatListItemBase*> to vector<CSCPatBurstPatListItemRTOM*>
    std::vector<CSCPatBurstPatListItemRTOM*>  vPatListItemsRTOM;
    std::vector<CSCPatBurstPatListItemBase*>::iterator it;
    for(    it = m_vPatListItems.begin();
            it != m_vPatListItems.end();
            ++it )
    {
        CSCPatBurstPatListItemRTOM* pItem = new CSCPatBurstPatListItemRTOM(**it);
        vPatListItemsRTOM.push_back( pItem );
    }

    //write converted vector<CSCPatBurstPatListItemRTOM*>
    vectorXmlIO<CSCPatBurstPatListItemRTOM>::writeRef( 
        elem->getOwnerDocument(), 
        elem, 
        "patternBurstPatList", 
        vPatListItemsRTOM, 
        (void*)0 );    

    //free allocated CSCPatBurstPatListItemRTOM* obect's vector
    std::vector<CSCPatBurstPatListItemRTOM*>::iterator itRTOM;
    for(    itRTOM = vPatListItemsRTOM.begin();
            itRTOM != vPatListItemsRTOM.end();
            ++itRTOM )
    {
        //std::cout << "CSCPatBurstPatList::marshal() delete pItem =" << (*itRTOM)  << std::endl;
        delete (*itRTOM);
    } 
}

void CSCPatBurstPatList::unmarshal(DOMElement *elem)
{
    if (CSCRtomVersion::getInterface()->getFileVersion() >= CSC::DMD::RTOMFORMAT_VER26)
    {
        std::vector<CSCPatBurstPatListItemRTOM*>  vPatListItemsRTOM;
        vectorXmlIO<CSCPatBurstPatListItemRTOM>::readRef( elem, "patternBurstPatList", vPatListItemsRTOM, CSC::DMD::RTOMFORMAT_VER26, 0 );

        m_vPatListItems.insert( 
            m_vPatListItems.begin(), 
            vPatListItemsRTOM.begin(), 
            vPatListItemsRTOM.end() 
        );
    }
    else
    {
        //read only pattern names and set Start and Stop labels empty
        //this must be done in caller function
        //std::cout << "CSCPatBurstPatList::serialize() ASSERT" << std::endl;
    }
}


void CSCPatBurstPatList::serialize(iostream& stream, bool bSave, void* pParam)
{
    std::vector<CSCPatBurstPatListItemRTOM*>  vPatListItemsRTOM;

    if (bSave)
    {
        //create CSCPatBurstPatListItemRTOM* obect's vector to serialization, this will alloc bjects
        std::vector<CSCPatBurstPatListItemBase*>::iterator it;
        for(    it = m_vPatListItems.begin();
                it != m_vPatListItems.end();
                ++it )
        {
            CSCPatBurstPatListItemRTOM* pItem = new CSCPatBurstPatListItemRTOM(**it);
            vPatListItemsRTOM.push_back( pItem );
        }

        //serialize CSCPatBurstPatListItemRTOM* obect's vector
        vectorIO<CSCPatBurstPatListItemRTOM>::writeRef( stream, vPatListItemsRTOM, pParam );

        //free allocated CSCPatBurstPatListItemRTOM* obect's vector
        std::vector<CSCPatBurstPatListItemRTOM*>::iterator itRTOM;
        for(    itRTOM = vPatListItemsRTOM.begin();
                itRTOM != vPatListItemsRTOM.end();
                ++itRTOM )
        {
            //std::cout << "CSCPatBurstPatList::serialize() delete pItem =" << (*itRTOM)  << std::endl;
            delete (*itRTOM);
        } 
    }
    else
    {
        if (CSCRtomVersion::getInterface()->getFileVersion() >= CSC::DMD::RTOMFORMAT_VER26)
        {
            vectorIO<CSCPatBurstPatListItemRTOM>::readRef(stream, vPatListItemsRTOM, pParam);

            m_vPatListItems.insert( 
                m_vPatListItems.begin(), 
                vPatListItemsRTOM.begin(), 
                vPatListItemsRTOM.end() 
            );
        }
        else
        {
            //read only pattern names and set Start and Stop labels empty
            //this must be done in caller function
            //std::cout << "CSCPatBurstPatList::serialize() ASSERT" << std::endl;
        }
    }
}
//<<

bool operator==( const CSCPatBurstPatList& x, const CSCPatBurstPatList& y )
{
    const std::vector<CSCPatBurstPatListItemBase*>& list1 = x.getPatList();
    const std::vector<CSCPatBurstPatListItemBase*>& list2 = y.getPatList();

    if( list1.size() != list2.size() )
    {
        return false;
    }

    std::vector<CSCPatBurstPatListItemBase*>::const_iterator it1;
    std::vector<CSCPatBurstPatListItemBase*>::const_iterator it2;
    for(    it1 = list1.begin(), it2 = list2.begin();
            it1 != list1.end();
            ++it1,++it2 )
    {
        const CSCPatBurstPatListItemBase* p1 = *it1;
        const CSCPatBurstPatListItemBase* p2 = *it2;
        
        if( !(*p1 == *p2) )// "operator!=()" is not implemented: use !( "operator==()" ) only
        {
            return false;
        }
    }

    return true;
}
