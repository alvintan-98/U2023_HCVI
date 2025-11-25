#ifndef AWGHS_GDT_H
#define AWGHS_GDT_H

// INCLUDES
#include <GDT_Instrument.hxx>

#include <time.h>
#include "CXPropertySet.h"
#include "GDTXInstrument.h"

#include "AwgHs.h"
#include "IDrivers.h"
#include "InitTester.h"
#include "tester_resource.h"
#include "StepBusIo.h"

#define MAX_AWGHS_CHANNELS 64


struct AwgHsDiagramReference
{
    UINT				slot;
    UINT				channel;
    int 				site;
    int 				enumSet;
    AwgHsPropertySet	xSet;
};

class XAwgHsInstrument : public XInstrument
{
public :

    XAwgHsInstrument    ();
    ~XAwgHsInstrument   ();

    int Initialize      ();                             // create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();

private:

    int     		GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    		CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet  *GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    		RefreshFromDriver  (CXPropertySet& xSet);
    void    		ClearAndDestroy    (void);

    AwgHsDiagramReference  *m_diagrams[MAX_AWGHS_CHANNELS];
};

#endif
