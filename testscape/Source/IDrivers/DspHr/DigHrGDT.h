#ifndef DIGHR_GDT_H
#define DIGHR_GDT_H

// INCLUDES

#include "DigHrPropertySet.h"
#include "GDTXInstrument.h"
#define MAX_DIGHR_CHANNELS 256


// CLASSES

struct DigHrDiagramReference 
{
    UINT slot;
    UINT channel;
    int  site;
    int  enumSet;
    DigHrPropertySet xSet;
};


class XDigHrInstrument : public XInstrument    // public EVD_GDTInstrument
{
  public :

    XDigHrInstrument    ();
    ~XDigHrInstrument   ();
    int Initialize      ();                             // create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();


  private:

    int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    RefreshFromDriver  (CXPropertySet& xSet);
    void    ClearAndDestroy    (void);

    DigHrDiagramReference*  m_diagrams[MAX_DIGHR_CHANNELS];

};

#endif
