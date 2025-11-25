// interface to the GDT GUI

#if !defined(GDT_TESTER_H)
#define GDT_TESTER_H

#include "TesterPropertySet.h"
#include "GDTXInstrument.h"

class XTesterInstrument : public XInstrument
{
public :
    XTesterInstrument   ();
    ~XTesterInstrument  ();
    int Initialize      ();                             // create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();

private:
    int     GetPropertiesForChannel(CXPropertySet& xSet, int pinIndex, int enumIndex);
    int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel) {return 0;}
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site) {return &m_xSet;}
    void    ClearAndDestroy    (void);

    TesterPropertySet m_xSet;
};

#endif
