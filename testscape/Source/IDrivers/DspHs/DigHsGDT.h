#ifndef DIGHS_GDT_H
#define DIGHS_GDT_H

// INCLUDES

#include "DigHsPropertySet.h"
#include "GDTXInstrument.h"
#define MAX_DIGHS_CHANNELS 256


// CLASSES

struct DigHsDiagramReference 
{
    UINT slot;
    UINT channel;
    int  site;
    int  enumSet;
    DigHsPropertySet xSet;
};


class XDigHsInstrument : public XInstrument    // public EVD_GDTInstrument
{
  public :

    XDigHsInstrument    ();
    ~XDigHsInstrument   ();
    int Initialize      ();                             // create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();


  private:

    int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    RefreshFromDriver  (CXPropertySet& xSet);
    void    ClearAndDestroy    (void);

    DigHsDiagramReference*  m_diagrams[MAX_DIGHS_CHANNELS];

};

#endif
