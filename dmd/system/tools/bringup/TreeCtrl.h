#ifndef INCLUDED_TREECTRL
#define INCLUDED_TREECTRL

#include "wx/string.h"
#include "wx/textctrl.h"
#include "wx/treectrl.h"

class CSCChannelMemory;
class CSCInstDpin96;

class CSCTreeCtrl:public wxTreeCtrl
{
  public:
    enum eTreeCtrlIcon
    {
        TreeCtrlIcon_File,
        TreeCtrlIcon_FileSelected,
        TreeCtrlIcon_Folder,
        TreeCtrlIcon_FolderSelected,
        TreeCtrlIcon_FolderOpened
    };

    enum
    {
        Tree_ShowGridView = 4000,
    };

      CSCTreeCtrl()
    {
    }
    CSCTreeCtrl(wxWindow * parent, const wxWindowID id, const wxPoint & pos,
                const wxSize & size, long style);
    virtual ~ CSCTreeCtrl() {
    };

    //event handlers
    void OnRMouseDClick(wxMouseEvent & event);

#ifndef __WXMSW__
    void OnSize(wxSizeEvent & event);
#endif

    wxString GetRegName()
    {
        return m_sRegName;
    }

  private:
    void ShowMenu(wxTreeItemId id, const wxPoint & pt);
    void CreateImageList(int size = 16);

    virtual void AddItemsToTree(){};
    virtual void RMouseDClick(wxMouseEvent & event){};


  private:
    int m_imageSize;            // current size of images
    wxTreeItemId m_rSelItem;    //last r-clicked item id
    wxString m_sRegName;

    // NB: due to an ugly wxMSW hack you _must_ use DECLARE_DYNAMIC_CLASS()
    //     if you want your overloaded OnCompareItems() to be called.
    //     OTOH, if you don't want it you may omit the next line - this will
    //     make default (alphabetical) sorting much faster under wxMSW.*/
    DECLARE_DYNAMIC_CLASS(CSCTreeCtrl)
        DECLARE_EVENT_TABLE()
};

class CSCDpinTreeCtrl:public CSCTreeCtrl
{
public:

     CSCDpinTreeCtrl()
    {
    }

    CSCDpinTreeCtrl(wxWindow * parent, const wxWindowID id, const wxPoint & pos,
                const wxSize & size, long style);
    virtual ~ CSCDpinTreeCtrl() {
    };

    virtual void AddItemsToTree();
    virtual void RMouseDClick(wxMouseEvent & event);

	void initAddrFromTo();

  private:

    unsigned int m_iDramAddrFrom;
    unsigned int m_iDramAddrTo;

    unsigned int m_iHRamAddrFrom;
    unsigned int m_iHRamAddrTo;

    unsigned int m_iTgHRamAddrFrom;
    unsigned int m_iTgHRamAddrTo;

    unsigned int m_iDramRawAddrFrom;
    unsigned int m_iDramRawAddrTo;
    bool m_bBitMode3;

    unsigned int m_iSramAddrFrom;
    unsigned int m_iSramAddrTo;

    unsigned int m_iSramRawAddrFrom;
    unsigned int m_iSramRawAddrTo;

    unsigned int m_iDramFailCapAddrFrom;
    unsigned int m_iDramFailCapAddrTo;

    unsigned int m_iDramFailCapRawAddrFrom;
    unsigned int m_iDramFailCapRawAddrTo;

    unsigned int m_iUramLvmAddrFrom;
    unsigned int m_iUramLvmAddrTo;

    unsigned int m_iMemRawAddrFrom;
    unsigned int m_iMemRawAddrTo;

    unsigned int m_iChnlMemRawAddrFrom;
    unsigned int m_iChnlMemRawAddrTo;

    // NB: due to an ugly wxMSW hack you _must_ use DECLARE_DYNAMIC_CLASS()
    //     if you want your overloaded OnCompareItems() to be called.
    //     OTOH, if you don't want it you may omit the next line - this will
    //     make default (alphabetical) sorting much faster under wxMSW.*/
    DECLARE_DYNAMIC_CLASS(CSCDpinTreeCtrl)
};

/////////////////////////////////////////////////////////////////////////////////////////
//                CSCMemAddrRngDlg

#include <wx/dialog.h>

class wxTextCtrl;
class wxComboBox;

class CSCMemAddrRngDlg:public wxDialog
{
  public:                      //constructor/destructor

    CSCMemAddrRngDlg(wxWindow * pParent,
                     int iFrom, int iTo, int iMaxAddr,
                     const wxString sTitle = "Dram Address Range");

      CSCMemAddrRngDlg(wxWindow * pParent,
                       int iFrom, int iTo, int iMaxAddr, int bBitMode,
                       const wxString sTitle = "Dram Address Range");

      virtual ~ CSCMemAddrRngDlg();

    int GetAddrFrom()
    {
        return m_iFrom;
    }
    int GetAddrTo()
    {
        return m_iTo;
    }

    wxString GetAddrRadix()
    {
        return m_sRadix;
    }

  private:                     //private member functions
    wxSizer * SetDialogItems(wxWindow * pParent, bool bCallFit =
                             TRUE, bool bSetSizer = TRUE);

  protected:
    void SetInitialSettings();

//event handlers
    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);

  private:                     //private data

    wxTextCtrl * m_pAddrFrom;
    wxTextCtrl *m_pAddrTo;

    wxComboBox *m_pRadix;

  protected:
    int m_iFrom;
    int m_iTo;
    int m_iMaxAddr;
    wxString m_sRadix;

    DECLARE_EVENT_TABLE()
};

/////////////////////////////////////////////////////////////////////////////////////////
//                CSCDramRawSettDlg

class wxRadioBox;
class CSCDramRawSettDlg:public CSCMemAddrRngDlg
{
  public:                      //constructor/destructor

    CSCDramRawSettDlg(wxWindow * pParent, int iFrom, int iTo, int iMaxAddr,
                      bool bBitMode3, const wxString sTitle =
                      "Dram Raw View Settings");

      virtual ~ CSCDramRawSettDlg()
    {
    };

    bool IsBitMode3()
    {
        return m_bBitMode3;
    }


  private:                     //private member functions
    wxSizer * SetDialogItems(wxWindow * pParent, bool bCallFit =
                             TRUE, bool bSetSizer = TRUE);

  protected:
    void SetInitialSettings();

//event handlers
    void OnOK(wxCommandEvent & event);

  private:                     //private data

    wxRadioBox * m_pBitMode;

    bool m_bBitMode3;

    DECLARE_EVENT_TABLE()
};

#endif //INCLUDED_TREECTRL
