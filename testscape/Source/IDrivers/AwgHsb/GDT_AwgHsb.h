
#if !defined(GDT_AWGHSB_H)
#define GDT_AWGHSB_H

#include "GDTXInstrument.h"
#include "AwgHsbPropertySet.h"
#define MAX_AWGHSB_CHANNELS (2*20*4)

struct AwgHsbDiagramReference
{
    UINT slot;
    UINT channel;
    int  site;
    int  enumSet;
    AwgHsbPropertySet xSet;
};

class AwgHsbInstrument : public XInstrument
{
public :
    AwgHsbInstrument    ();
    ~AwgHsbInstrument   ();
    int Initialize      ();                             // create properties, enumerations, operations, links 
    int OnLoad         ();
    int OnUnload       ();
    int GetPropertiesForChannel(CXPropertySet& xSet, int pinIndex, int enumIndex);
    int PropertyCheck   (const EVD_GDTPinIdArray&);
    int GetProperties   (const EVD_GDTPinIdArray&);     // capture the current state of the instrument
private:
    int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    RefreshFromDriver  (CXPropertySet& xSet);
    void    ClearAndDestroy    (void);

    AwgHsbDiagramReference*  m_diagrams[MAX_AWGHSB_CHANNELS];
};

#endif
