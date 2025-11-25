// interface to the GDT GUI

#if !defined(GDT_PPVI_H)
#define GDT_PPVI_H

#include "PpviPropertySet.h"
#include "GDTXInstrument.h"
//#include <evx_include/ev_TM_vi.hxx>
// this enum should map to resource tables.
#define MAX_PPVI_CHANNELS 256

struct PpviDiagramReference
{
    UINT slot;
    UINT channel;
    int  site;
    int  enumSet;
    PpviPropertySet xSet;
};

class XPpviInstrument : public XInstrument
{
public :
    XPpviInstrument     ();
    ~XPpviInstrument    ();
    int Initialize      ();                             // create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();

private:
    int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    RefreshFromDriver  (CXPropertySet& xSet);
    void    ClearAndDestroy    (void);

    PpviDiagramReference* m_diagrams[MAX_PPVI_CHANNELS];
};

#endif
