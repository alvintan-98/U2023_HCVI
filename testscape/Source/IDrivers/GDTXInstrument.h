// X series drivers base class gdt interface to the GDT GUI

#if !defined(GDT_X_H)
#define GDT_X_H

#include <CXPropertySet.h>

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "assert.h"
#include "time.h"
#include "vector"
#include "set"
#include "string"
#include "GDTInstrument.h"

#define MAX_CHANNELS_PER_API 256

class XInstrument : public EVD_GDTInstrument
{
public :
    XInstrument         ();
    virtual ~XInstrument();
    int IsPinIdValid    (int resource);                 		// report if PinId resolves to a usable instrument
    int GetProperties   (const EVD_GDTPinIdArray&);     		// capture the current state of the instrument
    int DoOperation     (int, const EVD_GDTPinIdArray&);		// perform requested operation
    int PropertyCheck   (const EVD_GDTPinIdArray&);     		// to evaluate apply settings are correct 

    virtual int ApplyProperties (const EVD_GDTPinIdArray&);     // Properties have been updated with new data, do required actions
    virtual void UpdateSharedResource(int pinIndex, const char* xname, const char* valueString, UINT sharedResource);
    virtual int OnLoad  () {return TRUE;}
    virtual int OnUnload() {return TRUE;}

protected:
    virtual UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins) = 0;
    virtual CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site) = 0;
    virtual int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel) = 0;
    virtual void    RefreshFromDriver  (CXPropertySet& xSet) {}

    virtual int     GetPropertiesForChannel(CXPropertySet& xSet, int pinIndex, int enumIndex);
    GDT_PROPERTY_TYPE CXToGdtType(const CXProperty& property);
    void    LoadEnumStrings    (const char* property, CXPropertySet& xSet);
    void    LoadAllEnumStrings (CXPropertySet& xSet);
    void    LoadEnumStrings    (CXProperty& property, EVD_GDTProperty* epropx, int enumIndex);
    void    LoadAllOperations  (CXPropertySet& xSet);
    void    LoadAllProperties  (CXPropertySet& xSet);
    void    CreateEnumerationSets (CXPropertySet& xSet, int pinIndex);
    int     m_lastDiagram;
    UINT    m_slots         [MAX_CHANNELS_PER_API]; // Per API
    UINT    m_channels      [MAX_CHANNELS_PER_API]; // Per API
    int     m_site          [MAX_CHANNELS_PER_API]; // Per API
    UINT    m_channelCount;                         // Per API
};

#endif
