// interface to the GDT GUI

#if !defined(GDT_SBA_H)
#define GDT_SBA_H

#include "GDTXInstrument.h"

struct SbaDiagramReference
{
    UINT slot;
	int enumSet;
    CXPropertySet* xSet;
};

class XSbaInstrument : public XInstrument
{
public :
    XSbaInstrument();
    ~XSbaInstrument();
    int IsPinIdValid ( int resource );// report if PinId resolves to a usable instrument
    int Initialize();      			// create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();

private:
	int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    ClearAndDestroy    (void);

    SbaDiagramReference* m_diagrams[OEM_HSS_CAGES];
};

#endif
