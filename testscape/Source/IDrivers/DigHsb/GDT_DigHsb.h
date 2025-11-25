
#if !defined(GDT_DIGHSB_H)
#define GDT_DIGHSB_H

#include "DigHsbPropertySet.h"
#include "GDTXInstrument.h"
#define MAX_DIGHSB_CHANNELS (2*20*4)

struct DigHsbDiagramReference
{
    UINT slot;
    UINT channel;
    int  site;
    int  enumSet;
    DigHsbPropertySet xSet;
};

class DigHsbInstrument : public XInstrument
{
public :
    DigHsbInstrument    ();
    ~DigHsbInstrument   ();
    int Initialize      ();                             // create properties, enumerations, operations, links 
    int  OnLoad         ();
    int  OnUnload       ();
    int  GetPropertiesForChannel(CXPropertySet& xSet, int pinIndex, int enumIndex);
//    int PropertyCheck   (const EVD_GDTPinIdArray&);
    int GetProperties   (const EVD_GDTPinIdArray&);     // capture the current state of the instrument

private:
    int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    RefreshFromDriver  (CXPropertySet& xSet);
    void    ClearAndDestroy    (void);

    DigHsbDiagramReference*  m_diagrams[MAX_DIGHSB_CHANNELS];
};
/*
class DigHsbInstrument : public EVD_GDTInstrument
{ 
    public :
        DigHsbInstrument();
        ~DigHsbInstrument();
        int IsPinIdValid ( int resource );  // report if PinId resolves to a usable instrument
        int Initialize();      // create properties, enumerations, operations, links 
        int ApplyProperties(const EVD_GDTPinIdArray &); // Properties have been updated with new data, do required actions
        int GetProperties(const EVD_GDTPinIdArray &);   // capture the current state of the instrument
        int DoOperation(int, const EVD_GDTPinIdArray &);     // perform requested operation
  
        void report_changes(const EVD_GDTPinIdArray &); // utility method

        void op_adjust_enum(const EVD_GDTPinIdArray &);  // example code
        void op_change_enum(const EVD_GDTPinIdArray &);
        void op_set_editable(const EVD_GDTPinIdArray &);
        void op_unset_editable(const EVD_GDTPinIdArray &);
        void op_set_valid(const EVD_GDTPinIdArray &);
        void op_unset_valid(const EVD_GDTPinIdArray &);
        void op_set_tooltip(const EVD_GDTPinIdArray &);
        void op_set_errorstring(const EVD_GDTPinIdArray &);
        void op_dump_pins(const EVD_GDTPinIdArray &);
        void op_dump_values(const EVD_GDTPinIdArray &);
        void op_change_values(const EVD_GDTPinIdArray &);

 //   private:  comment out to debug
        GDT_PROPERTY_TYPE CXToGdtType(CX_PROPERTY_TYPE cxType);
	void    LoadEnumStrings    (const char* property, DigHsbPropertySet& set);
	void 	LoadAllEnumStrings (DigHsbPropertySet& set);
	void 	LoadAllOperations  (DigHsbPropertySet& set);
	void 	LoadAllProperties  (DigHsbPropertySet& set);
        UINT 	CreateChannelSet (const EVD_GDTPinIdArray &pins);
        UINT    m_channelCount;
        UINT    m_slots[256];
        UINT    m_channels[256];
};

C_DRIVER_API IDRIVERS_API EVD_GDTInstrument* dighsb_gdt_instance(void);
*/
#endif
