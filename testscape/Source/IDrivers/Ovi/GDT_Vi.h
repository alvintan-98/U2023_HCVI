// interface to the GDT GUI

#if !defined(GDT_VI_H)
#define GDT_VI_H

#include "ViPropertySet.h"
#include "GDTXInstrument.h"
//#include <evx_include/ev_TM_vi.hxx>
// this enum should map to resource tables.
#define MAX_VI_CHANNELS 256

struct ViDiagramReference
{
    UINT slot;
    UINT channel;
    int  site;
    int  enumSet;
    ViPropertySet xSet;
};

class XViInstrument : public XInstrument
{
 public :
    XViInstrument       ();
    ~XViInstrument      ();
    int Initialize      ();                             // create properties, enumerations, operations, links 
    int ApplyProperties (const EVD_GDTPinIdArray&);     // Properties have been updated with new data, do required actions
    int GetProperties   (const EVD_GDTPinIdArray&);     // capture the current state of the instrument
    int DoOperation     (int, const EVD_GDTPinIdArray&);// perform requested operation
    int PropertyCheck   (const EVD_GDTPinIdArray&);     // to evaluate apply settings are correct 
    void SetVi16        (BOOL vi16) {m_isVi16 = vi16;}
    BOOL IsVi16         (void) {return m_isVi16;}
    int  OnLoad         ();
    int  OnUnload       ();

private:
    int     GetEnumerationSet  (CXPropertySet& xSet, UINT slot, UINT channel);
    UINT    CreateChannelList  (const EVD_GDTPinIdArray &pins);
    CXPropertySet* GetDiagramPropertySet (UINT slot, UINT channel, int site);
    void    RefreshFromDriver  (CXPropertySet& xSet);
    void    ClearAndDestroy    (void);

    BOOL    TypeMatch          (UINT slot);
    int     IDViPinType        (int resource, TESTHEAD_SLOT_TYPE* slotType);
    void    LoadAllProperties  (CXPropertySet& set);

    ViDiagramReference* m_diagrams[MAX_VI_CHANNELS];
    BOOL    m_isVi16;
};

#endif
