// interface to the GDT GUI

#if !defined(GDT_HVVI_H)
#define GDT_HVVI_H

#include "HvviPropertySet.h"
#include "GDTXInstrument.h"
//#include <evx_include/ev_TM_vi.hxx>
// this enum should map to resource tables.
#define MAX_HVVI_CHANNELS 256

struct HvviDiagramReference
{
    UINT slot;
    UINT channel;
    int  site;
    int  enumSet;
    HvviPropertySet xSet;
};

class XHvviInstrument : public XInstrument
{
public :
    XHvviInstrument     ();
    ~XHvviInstrument    ();
    int Initialize      ();                             // create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();

private:
    int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    RefreshFromDriver  (CXPropertySet& xSet);
    void    ClearAndDestroy    (void);

    HvviDiagramReference* m_diagrams[MAX_HVVI_CHANNELS];
};

#endif
