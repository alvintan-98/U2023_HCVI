// interface to the GDT GUI

#if !defined(GDT_HCOVI_H)
#define GDT_HCOVI_H

#include "HcoviPropertySet.h"
#include "GDTXInstrument.h"
//#include <evx_include/ev_TM_vi.hxx>
// this enum should map to resource tables.
#define MAX_HCOVI_CHANNELS 256

struct HcoviDiagramReference
{
    UINT slot;
    UINT channel;
    int  site;
    int  enumSet;
    HcoviPropertySet xSet;
};

class XHcoviInstrument : public XInstrument
{
public :
    XHcoviInstrument    ();
    ~XHcoviInstrument   ();
    int Initialize      ();                             // create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();

private:
    int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    RefreshFromDriver  (CXPropertySet& xSet);
    void    ClearAndDestroy    (void);

    HcoviDiagramReference*  m_diagrams[MAX_HCOVI_CHANNELS];
};

#endif
