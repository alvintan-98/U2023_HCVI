#ifndef _CSC_PATBURST_PATLIST_H_
#define _CSC_PATBURST_PATLIST_H_


#include <string>
#include <iostream>
#include "CSCPatBurstPatListItem.h"
#include "serialization.h"                   //    stream serialization operations
#include <cstring>
#include "XStrUtil.h"
#include <xercesc/dom/DOM.hpp>
#include <xercesc/util/PlatformUtils.hpp>


class CSCPatBurstPatListItemRTOM: public CSCPatBurstPatListItemBase
{
public:

    //this default constructor needed in serialization
    CSCPatBurstPatListItemRTOM()
    {
    }

    CSCPatBurstPatListItemRTOM( const CSCPatBurstPatListItemBase& item )
    {
        setPatternName( item.getPatternName() );
        setStartLabel( item.getStartLabel() );
        setStopLabel( item.getStopLabel() );
    }

    //RTOM rutines
    void marshal(DOMDocument* doc, DOMElement* parent, void* pParam);

    void unmarshal(DOMElement* parent, float fileVer, void* pParam);

    void serialize(std::iostream& stream, bool bSave, void* pParam);
};

class CSCPatBurstPatList
{
public:

    CSCPatBurstPatList& operator= ( const CSCPatBurstPatList& inData );

    void clear();

    void addPatListItem( CSCPatBurstPatListItemBase* pItem  );


    const std::vector<CSCPatBurstPatListItemBase*>& getPatList() const;

    //RTOM rutines
    void marshal(DOMElement *elem);

    void unmarshal(DOMElement *elem);

    void serialize(std::iostream& stream, bool bSave, void* pParam);

private:
    //the m_vPatListItems 
    std::vector<CSCPatBurstPatListItemBase*>  m_vPatListItems;
};

bool operator==( const CSCPatBurstPatList& pl1, const CSCPatBurstPatList& pl2 );

#endif //_CSC_PATBURST_PATLIST_H_
