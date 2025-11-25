#ifndef _CSC_PATBURST_PATLIST_ITEM_H_
#define _CSC_PATBURST_PATLIST_ITEM_H_

#include <string>

class CSCPatBurstPatListItemBase
{
public:
    //a public method to set pattern-name
    void setPatternName( const std::string& patternName );

    //a public method to get Start label
    std::string getPatternName() const;

    //a public method to set Start label
    void setStartLabel( const std::string& startLabel );

    //a public method to get Start label
    std::string getStartLabel() const;

    //a public method to set Stop label
    void setStopLabel( const std::string& stopLabel );

    //a public method to get Stop label
    std::string getStopLabel() const;

private:
    std::string m_patternName;
    std::string m_startLabel;
    std::string m_stopLabel;
};

bool operator==( const CSCPatBurstPatListItemBase& x, const CSCPatBurstPatListItemBase& y );


#endif //_CSC_PATBURST_PATLIST_ITEM_H_
