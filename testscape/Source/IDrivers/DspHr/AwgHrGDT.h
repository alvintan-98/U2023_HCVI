
#ifndef AWGHR_GDT_H
#define AWGHR_GDT_H

// INCLUDES

#include <time.h>
#include "GDTXInstrument.h"

#include "IDrivers.h"
#include "InitTester.h"
#include "tester_resource.h"

#define MAX_AWGHR_CHANNELS 64


struct AwgHrDiagramReference
{
    UINT				slot;
    UINT				channel;
    int 				site;
    int 				enumSet;
    AwgHrPropertySet	xSet;
};

class XAwgHrInstrument : public XInstrument
{
public :

    XAwgHrInstrument    ();
    ~XAwgHrInstrument   ();

    int Initialize      ();                             // create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();

    void UpdateSharedResource(int pinIndex, const char* xname, const char* valueString, UINT sharedResource);
    int ApplyProperties (const EVD_GDTPinIdArray&);     // Properties have been updated with new data, do required actions

private:

    int     		GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    		CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet  *GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    		RefreshFromDriver  (CXPropertySet& xSet);
    void    		ClearAndDestroy    (void);

	

    AwgHrDiagramReference  *m_diagrams[MAX_AWGHR_CHANNELS];
};


#endif

