#ifndef __DC__COMPONENT__H__
#define __DC__COMPONENT__H__

// We keep channel information in bitmap buffer. 2 bits per channel
#define SMC_MAX_CHANNELS            1024
#define SMC_CHNL_BUF_SIZE_IN_INTS   SMC_MAX_CHANNELS / (8 * sizeof(int))

class CComponent
{
public:
    wxString              m_strName;
    int                   m_ModuleID;
    int                   m_SlotID;
//    int                   m_VendorID;
    int                   m_DeviceID;
    int                   m_instrType;
//    int                   m_iInstrRev;
//    int                   m_iActiveState;
//    wxString              m_strPartNumber;

    static const char*    ms_szAllChannels;

    // Possible components child-parent (mezanine???)
    CComponent*           m_pParent;
    ArrayOfComponents     m_arrpSubComponents;

    // Channel stuff. For now made static (and thus is the same for all components)
    // If it is desided in the future to have separate chanel selection for
    // each component make variables non-static.
//    static wxString       m_strChnlList;
//    static int            m_nSelectedChannels;  // -1 means - "all selected"
    static unsigned int   m_bufChannels[SMC_CHNL_BUF_SIZE_IN_INTS + 1];
//    static unsigned int*  m_pChannelList;

    CComponent();
    virtual ~CComponent();

    void ClearChildren();
    void SetChild(CComponent* pComponent);

    // Returns null if succeeds, or format violation position + 1 if an error has occured
    static int SelectChannels(const char* szChannels, wxString* pStrErr, unsigned int* buf = NULL);
    static int SelectChannelsHex(const char* szChannels, wxString* pStrErr, unsigned int* buf = NULL);
//    static const int* GetSelectedChannels(int* pnChannels);

    static int GetNumberOfSelectedChannels(unsigned int* buf = NULL);

    static wxString GetChannelSelectionString(unsigned int* buf = NULL, int formatType = 0);

    static wxString GenerateChannelSelectionString(unsigned int* buf = NULL);
    static wxString GenerateChannelSelectionStringHex(unsigned int* buf = NULL, bool bGetFull = FALSE);

    static void ResetChannles() { memset(m_bufChannels + 1, -1, SMC_CHNL_BUF_SIZE_IN_INTS * sizeof(int));
                                  *m_bufChannels = SMC_CHNL_BUF_SIZE_IN_INTS;  /*m_nSelectedChannels = -1;*/ }

//    static void PrepareChannelsList();
};


#endif  // __DC__COMPONENT__H__
