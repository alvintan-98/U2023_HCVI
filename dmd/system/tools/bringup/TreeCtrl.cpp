#include "wx/wxprec.h"
#include "wx/treectrl.h"
#include "wx/image.h"
#include "wx/imaglist.h"
#include "wx/msgdlg.h"


#include "TreeCtrl.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "RegisterMap.h"
#include "BringupFrame.h"
#include "ChanSelCombo.h"

#include "bitmaps/icon1.xpm"
#include "bitmaps/icon_R.xpm"
#include "bitmaps/icon2.xpm"
#include "bitmaps/icon3.xpm"
#include "bitmaps/icon4.xpm"
#include "bitmaps/icon5.xpm"

//-----------------------------------------------------------------------------
//                   CSCTreeItemData
//-----------------------------------------------------------------------------

class CSCTreeItemData:public wxTreeItemData
{
  public:
    CSCTreeItemData()
    {
    }
};


//=============================================================================
//                   CSCTreeCtrl
//=============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCTreeCtrl, wxTreeCtrl)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCTreeCtrl, wxTreeCtrl)
   //EVT_TREE_ITEM_RIGHT_CLICK(-1, CSCTreeCtrl::OnItemRightClick)
   EVT_LEFT_DCLICK(CSCTreeCtrl::OnRMouseDClick)

#ifndef __WXMSW__
  EVT_SIZE(CSCTreeCtrl::OnSize)
#endif
  
END_EVENT_TABLE()
 /* *INDENT-ON* */


#ifndef __WXMSW__
#include "wx/gtk/win_gtk.h"
     void CSCTreeCtrl::OnSize(wxSizeEvent & event)
{
#ifndef BU_WXWIN_2_8
    int clix, cliy;             // view size (on screen)

    GetClientSize(&clix, &cliy);

    if (m_yScrollPixelsPerLine) {
        cliy /= m_yScrollPixelsPerLine;
    } else {
        cliy = 0;
    }      

    m_vAdjust->page_increment = 5 * cliy / 6 + 0.5;
#endif    
    event.Skip();
}
#endif

CSCTreeCtrl::CSCTreeCtrl(wxWindow * parent, const wxWindowID id,
                         const wxPoint & pos, const wxSize & size, long style)
    :
wxTreeCtrl(parent, id, pos, size, style)
{
    /*m_reverseSort = FALSE; */

    CreateImageList();
}


void
CSCTreeCtrl::CreateImageList(int size)
{
    m_imageSize = size;

    // Make an image list containing small icons
    wxImageList *images = new wxImageList(size, size, TRUE);

    // should correspond to eTreeCtrlIcon enum
    wxBusyCursor wait;
    wxIcon icons[6];

    icons[0] = wxIcon(icon1_xpm);
    icons[1] = wxIcon(icon2_xpm);
    icons[2] = wxIcon(icon3_xpm);
    icons[3] = wxIcon(icon4_xpm);
    icons[4] = wxIcon(icon5_xpm);
    icons[5] = wxIcon(icon_R_xpm);

    int sizeOrig = icons[0].GetWidth();

    for (size_t i = 0; i < WXSIZEOF(icons); i++) {
        if (size == sizeOrig) {
            images->Add(icons[i]);
        } else {
            images->
                Add(wxBitmap
                    (wxBitmap(icons[i]).ConvertToImage().
                     Rescale(size, size)));
        }
    }

    AssignImageList(images);
}

void 
CSCTreeCtrl::OnRMouseDClick(wxMouseEvent & event)
{
  RMouseDClick(event);
}


//int CSCTreeCtrl::OnCompareItems(const wxTreeItemId& item1, const wxTreeItemId& item2)
//{
// return wxTreeCtrl::OnCompareItems(item1, item2);
//}

IMPLEMENT_DYNAMIC_CLASS(CSCDpinTreeCtrl, CSCTreeCtrl)

CSCDpinTreeCtrl::CSCDpinTreeCtrl(wxWindow * parent, const wxWindowID id,
                         const wxPoint & pos, const wxSize & size, long style)
    :
CSCTreeCtrl(parent, id, pos, size, style)
{
      // Add items to the tree
    AddItemsToTree();
}

void CSCDpinTreeCtrl::initAddrFromTo()
{
    CSCBringupFrame *pMainFrame = (CSCBringupFrame *) (GetParent()->GetParent());
    unsigned int uiDramSize = ((CSCInstDpin96 *) pMainFrame->SelectedBoard())->getDramSize();

    unsigned int uiInitialDramAddrTo = (uiDramSize > 0xFFF ? 0xFFF : (uiDramSize - 1));

    m_iDramAddrFrom = 0;
    m_iDramAddrTo = uiInitialDramAddrTo;

    m_iHRamAddrFrom = 0;
    m_iHRamAddrTo = HISTORY_RAM_SIZE - 1;

    m_iTgHRamAddrFrom = 0;
    m_iTgHRamAddrTo = HISTORY_RAM_SIZE - 1;     //?????????!!!!!!!!!!!!!

    m_iDramRawAddrFrom = 0;
    m_iDramRawAddrTo = uiInitialDramAddrTo;
    m_bBitMode3 = true;

    m_iSramAddrFrom = 0;
    m_iSramAddrTo = SRAM_SIZE - 1;

    m_iSramRawAddrFrom = 0;
    m_iSramRawAddrTo = SRAM_SIZE - 1;

    m_iDramFailCapAddrFrom = 0;
    m_iDramFailCapAddrTo = uiInitialDramAddrTo;

    m_iDramFailCapRawAddrFrom = 0;
    m_iDramFailCapRawAddrTo = uiInitialDramAddrTo;

    m_iUramLvmAddrFrom = 0;
    m_iUramLvmAddrTo = URAM_SIZE - 1;

    m_iMemRawAddrFrom = 0;
    m_iMemRawAddrTo = ~0U;

    m_iChnlMemRawAddrFrom = 0;
    m_iChnlMemRawAddrTo = ~0U;
}

void
CSCDpinTreeCtrl::AddItemsToTree()
{
    int image = CSCTreeCtrl::TreeCtrlIcon_Folder;
    wxTreeItemId rootId = AddRoot(wxT("Sections"), image, image);

    SetItemImage(rootId, TreeCtrlIcon_FolderOpened, wxTreeItemIcon_Expanded);

    for (int iSect = 0; iSect < CSCRegisterMap::m_nSectionNames; iSect++) {
        if (CSCRegisterMap::m_pSectionNames[iSect].chipId <
            CSCRegisterMap::IC_BROADCAST) {
            wxTreeItemId idSect =
                AppendItem(rootId,
                           CSCRegisterMap::m_pSectionNames[iSect].sectionName,
                           image, CSCTreeCtrl::TreeCtrlIcon_Folder);
            SetItemImage(idSect, TreeCtrlIcon_FolderOpened,
                         wxTreeItemIcon_Expanded);

            if (CSCRegisterMap::m_pSectionNames[iSect].chipIndex ==
                CSCInstDpin96::OMNI) {
                wxTreeItemId idReg =
                    AppendItem(idSect, "Eset View", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                SetItemImage(idReg, 5, wxTreeItemIcon_Selected);

                wxTreeItemId idHRam =
                    AppendItem(idSect, "History RAM", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idHRam, 5, wxTreeItemIcon_Normal);
                SetItemImage(idHRam, 5, wxTreeItemIcon_Selected);

                wxTreeItemId idTgHRam =
                    AppendItem(idSect, "Tg History RAM", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idTgHRam, 5, wxTreeItemIcon_Normal);
                SetItemImage(idTgHRam, 5, wxTreeItemIcon_Selected);

                //SB
                wxTreeItemId idFMTLogRam =
                    AppendItem(idSect, "Format Logic RAM", image, image);
                SetItemImage(idFMTLogRam, 5, wxTreeItemIcon_Normal);
                SetItemImage(idFMTLogRam, 5, wxTreeItemIcon_Selected);
                //SB

				wxTreeItemId idFailCntr =
                    AppendItem(idSect, "Fail Proccessing", image, image);
                SetItemImage(idFailCntr, 5, wxTreeItemIcon_Normal);
                SetItemImage(idFailCntr, 5, wxTreeItemIcon_Selected);

                wxTreeItemId idUram =
                    AppendItem(idSect, "Uram", image, image);
                SetItemImage(idSect, TreeCtrlIcon_FolderOpened,
                             wxTreeItemIcon_Expanded);

                wxTreeItemId idBra =
                    AppendItem(idUram, "Branch Controls", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idBra, 5, wxTreeItemIcon_Normal);
                SetItemImage(idBra, 5, wxTreeItemIcon_Selected);

                wxTreeItemId idLvm =
                    AppendItem(idUram, "Logic Vector Mode", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idLvm, 5, wxTreeItemIcon_Normal);
                SetItemImage(idLvm, 5, wxTreeItemIcon_Selected);
            } else if (CSCRegisterMap::m_pSectionNames[iSect].chipIndex ==
                       CSCInstDpin96::MCFPGA) {
                wxTreeItemId idReg =
                    AppendItem(idSect, "Dram", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                SetItemImage(idReg, 5, wxTreeItemIcon_Selected);

#if defined(DPIN96_REV_B)
                idReg =
                    AppendItem(idSect, "Sram0", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                SetItemImage(idReg, 5, wxTreeItemIcon_Selected);

                idReg =
                    AppendItem(idSect, "Sram1", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                SetItemImage(idReg, 5, wxTreeItemIcon_Selected);
#endif

                idReg =
                    AppendItem(idSect, "Raw Dram", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                SetItemImage(idReg, 5, wxTreeItemIcon_Selected);

#if defined(DPIN96_REV_B)
                idReg =
                    AppendItem(idSect, "Sram0 Raw", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                SetItemImage(idReg, 5, wxTreeItemIcon_Selected);

                idReg =
                    AppendItem(idSect, "Sram1 Raw", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                SetItemImage(idReg, 5, wxTreeItemIcon_Selected);
#endif

                idReg =
                    AppendItem(idSect, "Dram Fail Capture", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                SetItemImage(idReg, 5, wxTreeItemIcon_Selected);

                idReg =
                    AppendItem(idSect, "Raw Dram Fail Capture", image,
                               CSCTreeCtrl::TreeCtrlIcon_Folder);
                SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                SetItemImage(idReg, 5, wxTreeItemIcon_Selected);

					 if(((CSCInstDpin96 *) ((CSCBringupFrame *) (GetParent()->GetParent()))->FirstDpin96Inst())->getFirmwareLevel() == CSCInstDpin96::keDpin96_VMC){	
						idReg =
							AppendItem(idSect, "Scan Data", image,
							CSCTreeCtrl::TreeCtrlIcon_Folder);
						SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
						SetItemImage(idReg, 5, wxTreeItemIcon_Selected);
					}
            }

            wxTreeItemId RawMem;
            wxTreeItemId RawChnlMem;
            wxTreeItemId RawChnlReg;
            wxTreeItemId *pRmem = NULL, *pRmemR = NULL;


            SRegisterDesc *pRegDscr = CSCRegisterMap::m_pSRegDscr +
                CSCRegisterMap::m_pChipTypes[CSCRegisterMap::
                                             m_pSectionNames[iSect].iIndex].
                startRegInd;

            SRegisterDesc *pRegDscrEnd = CSCRegisterMap::m_pSRegDscr +
                CSCRegisterMap::m_pChipTypes[CSCRegisterMap::
                                             m_pSectionNames[iSect].iIndex +
                                             1].startRegInd;

            for (; pRegDscr < pRegDscrEnd; pRegDscr++) {
                if(   !strcmp(pRegDscr->name,"VMC_VLC_DIRECT_ACCESS") 
                    || !strcmp(pRegDscr->name,"VMC_CLC_DIRECT_ACCESS") )
                   continue;

                if (pRegDscr->size > 1 && !pRegDscr->w_only) {
                    if (pRegDscr->chnl) {
                        assert(CSCRegisterMap::
                               m_pChipTypes[CSCRegisterMap::
                                            m_pSectionNames[iSect].iIndex].
                               chnlRegInd != -1);
                        if (!RawChnlMem.IsOk()) {
                            RawChnlMem =
                                AppendItem(idSect, "Channel Memory Raw View",
                                           image,
                                           CSCTreeCtrl::TreeCtrlIcon_Folder);
                            SetItemImage(idSect, TreeCtrlIcon_FolderOpened,
                                         wxTreeItemIcon_Expanded);
                            pRmem = &RawChnlMem;
                        }
                    } else {
                        if (!RawMem.IsOk()) {
                            RawMem =
                                AppendItem(idSect, "Memory Raw View", image,
                                           CSCTreeCtrl::TreeCtrlIcon_Folder);
                            SetItemImage(idSect, TreeCtrlIcon_FolderOpened,
                                         wxTreeItemIcon_Expanded);
                            pRmem = &RawMem;
                        }
                    }

                    wxTreeItemId idReg =
                        AppendItem(*pRmem, pRegDscr->name, image,
                                   CSCTreeCtrl::TreeCtrlIcon_Folder,
                                   new CSCTreeItemData());
                    SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                    SetItemImage(idReg, 5, wxTreeItemIcon_Selected);
                }
                if (pRegDscr->size == 1 && !pRegDscr->w_only) {
                    if (pRegDscr->chnl) {
                        assert(CSCRegisterMap::
                               m_pChipTypes[CSCRegisterMap::
                                            m_pSectionNames[iSect].iIndex].
                               chnlRegInd != -1);
                        if (!RawChnlReg.IsOk()) {
                            RawChnlReg =
                                AppendItem(idSect,
                                           "Channel Register Raw View", image,
                                           CSCTreeCtrl::TreeCtrlIcon_Folder);
                            SetItemImage(idSect, TreeCtrlIcon_FolderOpened,
                                         wxTreeItemIcon_Expanded);
                            pRmemR = &RawChnlReg;
                        }

                        wxTreeItemId idReg =
                            AppendItem(*pRmemR, pRegDscr->name, image,
                                       CSCTreeCtrl::TreeCtrlIcon_Folder,
                                       new CSCTreeItemData());
                        SetItemImage(idReg, 5, wxTreeItemIcon_Normal);
                        SetItemImage(idReg, 5, wxTreeItemIcon_Selected);
                    }
                }
            }
            if (!GetChildrenCount(idSect, false)) {
                Delete(idSect);
            } else {
                if (RawMem.IsOk())
                    SortChildren(RawMem);

                if (RawChnlMem.IsOk())
                    SortChildren(RawChnlMem);

                if (RawChnlReg.IsOk())
                    SortChildren(RawChnlReg);
            }
        }
    }
	wxTreeItemId idDcm =
		AppendItem(rootId, "APG DCM Multiplexers", image,
				   CSCTreeCtrl::TreeCtrlIcon_Folder);
	SetItemImage(idDcm, 5, wxTreeItemIcon_Normal);
	SetItemImage(idDcm, 5, wxTreeItemIcon_Selected);

	wxTreeItemId idPElv =
		AppendItem(rootId, "PE Levels", image,
				   CSCTreeCtrl::TreeCtrlIcon_Folder);
	SetItemImage(idPElv, 5, wxTreeItemIcon_Normal);
	SetItemImage(idPElv, 5, wxTreeItemIcon_Selected);

	wxTreeItemId idDCs =
		AppendItem(rootId, "PE Drive/Compare State", image,
				   CSCTreeCtrl::TreeCtrlIcon_Folder);
	SetItemImage(idDCs, 5, wxTreeItemIcon_Normal);
	SetItemImage(idDCs, 5, wxTreeItemIcon_Selected);
}

void
CSCDpinTreeCtrl::RMouseDClick(wxMouseEvent & event)
{
    CSCBringupFrame *pMainFrame =
        (CSCBringupFrame *) (GetParent()->GetParent());

    if (pMainFrame->GetDebugState() != CSCBringupFrame::DEBUG_STOPPED) {
        event.Skip();
        return;
    }

    unsigned int uiDramSize = ((CSCInstDpin96 *) pMainFrame->SelectedBoard())->getDramSize();

    CSCBiPageSaver        BiPageSaver(*((CSCInstDpin96 *) pMainFrame->SelectedBoard()));

    // LockTree lock(this);
    //wxBusyCursor busyCursor;

    wxTreeItemId m_rSelItem = HitTest(event.GetPosition());

    if (!m_rSelItem)
		return;

	if( !GetChildrenCount(m_rSelItem, false)) {
        wxString strItemText = GetItemText(m_rSelItem);

		CSCChanSelCombo *pCmbChanSel = pMainFrame->GetChannelSelCombo();

        if (strItemText == "APG DCM Multiplexers") {
            wxGetApp().CreateApgDcmMuxView();
			return;
		}

		if (strItemText == "PE Levels") {
			if (!pCmbChanSel->InsertIntoCombo(0, 95))
				return;
			wxGetApp().CreatePElevels();
			return;
		}

        if (strItemText == "PE Drive/Compare State") {
            if (!pCmbChanSel->InsertIntoCombo(0, 95))
                return;
            wxGetApp().CreatePeDriveCompareState();
			return;
		}


		int iSectInd = CSCRegisterMap::FindSectNameInd(GetItemText(GetItemParent(m_rSelItem)));

		if (strItemText == "Eset View") {
            int iChnlFrom = CSCRegisterMap::m_pSectionNames[iSectInd].cnhlFrom;
            int iChnlTo = CSCRegisterMap::m_pSectionNames[iSectInd].cnhlTo;

            if (!pCmbChanSel->InsertIntoCombo(iChnlFrom, iChnlTo))
                return;

            wxGetApp().CreateEsetView(iSectInd);

        } else if (strItemText == "History RAM") {
            int iChnlFrom =
                CSCRegisterMap::m_pSectionNames[iSectInd].cnhlFrom;
            int iChnlTo = CSCRegisterMap::m_pSectionNames[iSectInd].cnhlTo;

            if (!pCmbChanSel->InsertIntoCombo(iChnlFrom, iChnlTo))
                return;

            CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().GetFrame(),
                                          m_iHRamAddrFrom,
                                          m_iHRamAddrTo >
                                          0xFFF ? 0xFFF : m_iHRamAddrTo,
                                          HISTORY_RAM_SIZE - 1,
                                          "Memory Address Range");
            dlgAddrRange.CenterOnParent();
            if (dlgAddrRange.ShowModal() == wxID_OK) {
                m_iHRamAddrFrom = dlgAddrRange.GetAddrFrom();
                m_iHRamAddrTo = dlgAddrRange.GetAddrTo();
                wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

                wxGetApp().CreateHistoryRamView(iSectInd, m_iHRamAddrFrom,
                                                m_iHRamAddrTo, strAddrRadix);
            }
        } else if (strItemText == "Tg History RAM") {
            int iChnlFrom =
                CSCRegisterMap::m_pSectionNames[iSectInd].cnhlFrom;
            int iChnlTo = CSCRegisterMap::m_pSectionNames[iSectInd].cnhlTo;

            if (!pCmbChanSel->InsertIntoCombo(iChnlFrom, iChnlTo))
                return;

            CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().GetFrame(),
                                          m_iTgHRamAddrFrom,
                                          m_iTgHRamAddrTo >
                                          0xFFF ? 0xFFF : m_iTgHRamAddrTo,
                                          HISTORY_RAM_SIZE - 1,
                                          "Memory Address Range");
            dlgAddrRange.CenterOnParent();
            if (dlgAddrRange.ShowModal() == wxID_OK) {
                m_iTgHRamAddrFrom = dlgAddrRange.GetAddrFrom();
                m_iTgHRamAddrTo = dlgAddrRange.GetAddrTo();
                wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

                wxGetApp().CreateTgHistoryRamView(iSectInd, m_iTgHRamAddrFrom,
                                                  m_iTgHRamAddrTo,
                                                  strAddrRadix);
            }
        } else if (GetItemText(GetItemParent(m_rSelItem)) == "Uram") {
            iSectInd =
                CSCRegisterMap::
                FindSectNameInd(GetItemText
                                (GetItemParent(GetItemParent(m_rSelItem))));
            if (strItemText == "Branch Controls") {
                wxGetApp().CreateUramBraView(iSectInd);
            } else if (strItemText == "Logic Vector Mode") {
                CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().
                                              GetFrame(), m_iUramLvmAddrFrom,
                                              m_iUramLvmAddrTo, URAM_SIZE - 1,
                                              "Memory Address Range");
                dlgAddrRange.CenterOnParent();

                if (dlgAddrRange.ShowModal() == wxID_OK) {
                    m_iUramLvmAddrFrom = dlgAddrRange.GetAddrFrom();
                    m_iUramLvmAddrTo = dlgAddrRange.GetAddrTo();
                    wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

                    wxGetApp().CreateUramLvmView(iSectInd, m_iUramLvmAddrFrom,
                                                 m_iUramLvmAddrTo,
                                                 strAddrRadix);
                }

            }
        }
#if defined(DPIN96_REV_B)
        else if (strItemText == "Sram0" || strItemText == "Sram1") {
            int iChnlFrom = 0;
            int iChnlTo = OMNI_IO_CHANNELS - 1;

            if (!pCmbChanSel->InsertIntoCombo(iChnlFrom, iChnlTo))
                return;

            CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().GetFrame(),
                                          m_iSramAddrFrom, m_iSramAddrTo,
                                          SRAM_SIZE - 1,
                                          "Memory Address Range");
            dlgAddrRange.CenterOnParent();
            if (dlgAddrRange.ShowModal() == wxID_OK) {
                m_iSramAddrFrom = dlgAddrRange.GetAddrFrom();
                m_iSramAddrTo = dlgAddrRange.GetAddrTo();
                wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

                wxGetApp().CreateSramView(iSectInd, strItemText == "Sram1",
                                          m_iSramAddrFrom, m_iSramAddrTo,
                                          strAddrRadix);
            }
        } else if (strItemText == "Sram0 Raw" || strItemText == "Sram1 Raw") {
            CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().GetFrame(),
                                          m_iSramRawAddrFrom,
                                          m_iSramRawAddrTo, SRAM_SIZE - 1,
                                          "Memory Address Range");
            dlgAddrRange.CenterOnParent();
            if (dlgAddrRange.ShowModal() == wxID_OK) {
                m_iSramRawAddrFrom = dlgAddrRange.GetAddrFrom();
                m_iSramRawAddrTo = dlgAddrRange.GetAddrTo();
                wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

                wxGetApp().CreateSramRawView(iSectInd,
                                             strItemText == "Sram1 Raw",
                                             m_iSramRawAddrFrom,
                                             m_iSramRawAddrTo, strAddrRadix);
            }
        }
#endif
        else if (strItemText == "Dram") {
            int iChnlFrom = 0;
            int iChnlTo = OMNI_IO_CHANNELS - 1;

            if (!pCmbChanSel->InsertIntoCombo(iChnlFrom, iChnlTo))
                return;

            CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().GetFrame(),
                                          m_iDramAddrFrom,
                                          m_iDramAddrTo,
                                          uiDramSize - 1,
                                          "Memory Address Range");
            dlgAddrRange.CenterOnParent();
            if (dlgAddrRange.ShowModal() == wxID_OK) {
                m_iDramAddrFrom = dlgAddrRange.GetAddrFrom();
                m_iDramAddrTo = dlgAddrRange.GetAddrTo();
                wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

#if defined(DPIN96_REV_B)
                wxGetApp().CreateDramView(iSectInd, m_iDramAddrFrom,
                                          m_iDramAddrTo, strAddrRadix);
#else
                wxGetApp().CreateDramCView(iSectInd, m_iDramAddrFrom,
                                           m_iDramAddrTo, strAddrRadix);
#endif
            }
        } else if (strItemText == "Raw Dram") {
#if defined(DPIN96_REV_B)
            CSCDramRawSettDlg dlgAddrRange((wxWindow *) wxGetApp().GetFrame(),
                                           m_iDramRawAddrFrom,
                                           m_iDramRawAddrTo,
                                           uiDramSize - 1, m_bBitMode3);
#else
            CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().GetFrame(),
                                          m_iDramRawAddrFrom,
                                          m_iDramRawAddrTo,
                                          uiDramSize - 1,
                                          "Memory Address Range");
#endif

            dlgAddrRange.CenterOnParent();
            if (dlgAddrRange.ShowModal() == wxID_OK) {
                m_iDramRawAddrFrom = dlgAddrRange.GetAddrFrom();
                m_iDramRawAddrTo = dlgAddrRange.GetAddrTo();
                wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

#if defined(DPIN96_REV_B)
                m_bBitMode3 = dlgAddrRange.IsBitMode3();
                int iDataWidth = 2 * (m_bBitMode3 ? 3 : 4);
#else
                int iDataWidth = 7;
#endif
                wxGetApp().CreateDramRawView(iSectInd, m_iDramRawAddrFrom,
                                             m_iDramRawAddrTo, strAddrRadix,
                                             iDataWidth);

            }
        } 
			else if (strItemText == "Scan Data") {

			  CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().GetFrame(),
                                          m_iDramRawAddrFrom,
                                          m_iDramRawAddrTo,
                                          uiDramSize - 1,
                                          "Memory Address Range");

            dlgAddrRange.CenterOnParent();
            if (dlgAddrRange.ShowModal() == wxID_OK) {
                m_iDramRawAddrFrom = dlgAddrRange.GetAddrFrom();
                m_iDramRawAddrTo = dlgAddrRange.GetAddrTo();
                wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

					 wxGetApp().CreateScanDataView(iSectInd, m_iDramRawAddrFrom,
                                             m_iDramRawAddrTo, strAddrRadix);
            }
        }
		    else if (strItemText == "Dram Fail Capture") {
            int iChnlFrom = 0;
            int iChnlTo = OMNI_IO_CHANNELS - 1;

            if (!pCmbChanSel->InsertIntoCombo(iChnlFrom, iChnlTo))
                return;


            CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().GetFrame(),
                                          m_iDramFailCapAddrFrom,
                                          m_iDramFailCapAddrTo, uiDramSize - 1,
                                          "Memory Address Range");
            dlgAddrRange.CenterOnParent();
            if (dlgAddrRange.ShowModal() == wxID_OK) {
                m_iDramFailCapAddrFrom = dlgAddrRange.GetAddrFrom();
                m_iDramFailCapAddrTo = dlgAddrRange.GetAddrTo();
                wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

#if defined(DPIN96_REV_B)
                wxGetApp().CreateDramFailCapView(iSectInd,
                                                 m_iDramFailCapAddrFrom,
                                                 m_iDramFailCapAddrTo,
                                                 strAddrRadix);
#else
                wxGetApp().CreateDramCFailCapView(iSectInd,
                                                  m_iDramFailCapAddrFrom,
                                                  m_iDramFailCapAddrTo,
                                                  strAddrRadix);
#endif
            }
        } else if (strItemText == "Raw Dram Fail Capture") {
            CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().GetFrame(),
                                          m_iDramFailCapRawAddrFrom,
                                          m_iDramFailCapRawAddrTo,
                                          uiDramSize - 1,
                                          "Memory Address Range");

            dlgAddrRange.CenterOnParent();
            if (dlgAddrRange.ShowModal() == wxID_OK) {
                m_iDramFailCapRawAddrFrom = dlgAddrRange.GetAddrFrom();
                m_iDramFailCapRawAddrTo = dlgAddrRange.GetAddrTo();
                wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

                wxGetApp().CreateDramFailCapRawView(iSectInd,
                                                    m_iDramFailCapRawAddrFrom,
                                                    m_iDramFailCapRawAddrTo,
                                                    strAddrRadix);

            }
        } else if (strItemText == "Format Logic RAM") {
            wxGetApp().CreateFormatLogicRamView(iSectInd);
        }
		    else if (strItemText == "Fail Proccessing") {
            int iChnlFrom =
                CSCRegisterMap::m_pSectionNames[iSectInd].cnhlFrom;
            int iChnlTo = CSCRegisterMap::m_pSectionNames[iSectInd].cnhlTo;

            if (!pCmbChanSel->InsertIntoCombo(iChnlFrom, iChnlTo))
                return;

            wxGetApp().CreateFailCounter(iSectInd);
        }
        else {
            int iRegInd =
                CSCRegisterMap::FindDpin96RegInd(strItemText.c_str());
            iSectInd =
                CSCRegisterMap::
                FindSectNameInd(GetItemText
                                (GetItemParent(GetItemParent(m_rSelItem))));
            int iChnlFrom =
                CSCRegisterMap::m_pSectionNames[iSectInd].cnhlFrom;
            int iChnlTo = CSCRegisterMap::m_pSectionNames[iSectInd].cnhlTo;

            if (CSCRegisterMap::RegChannel(iRegInd)) {
                if (!pCmbChanSel->InsertIntoCombo(iChnlFrom, iChnlTo))
                    return;
            }

            // initialized to -1 as a default since FindSectNameInd will return -1 if 
            // the section name is not found.
            int iSectInd(-1);
            wxString strSect;
            wxString strRegPath;
            wxTreeItemId idRoot = GetRootItem();

            wxTreeItemId idCurr;

            for (idCurr = m_rSelItem; idCurr != idRoot;
                 idCurr = GetItemParent(idCurr)) {
                if (GetItemParent(idCurr) == idRoot) {
                    iSectInd =  CSCRegisterMap::FindSectNameInd(GetItemText(idCurr));
					strSect = GetItemText(idCurr);
                }
                strRegPath = "/" + GetItemText(idCurr) + strRegPath;
            }
            strRegPath = strRegPath;

            unsigned int iRegSize = CSCRegisterMap::RegSize(iRegInd);

            if (GetItemText(GetItemParent(m_rSelItem)) ==
                "Channel Register Raw View") {
                wxGetApp().CreateChnlRegRawView(strSect, strItemText);
            } else if (CSCRegisterMap::RegChannel(iRegInd)) {
                if (m_iChnlMemRawAddrTo > iRegSize - 1) //bs
                    m_iChnlMemRawAddrTo = iRegSize - 1;

                if (m_iChnlMemRawAddrFrom > m_iChnlMemRawAddrTo)
                    m_iChnlMemRawAddrFrom = 0;  //m_iChnlMemRawAddrTo;

                CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().
                                              GetFrame(),
                                              m_iChnlMemRawAddrFrom,
                                              m_iChnlMemRawAddrTo,
                                              iRegSize - 1,
                                              "Memory Address Range");
                dlgAddrRange.CenterOnParent();

                if (dlgAddrRange.ShowModal() == wxID_OK) {
                    m_iChnlMemRawAddrFrom = dlgAddrRange.GetAddrFrom();
                    m_iChnlMemRawAddrTo = dlgAddrRange.GetAddrTo();
                    wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

                    wxGetApp().CreateChnlMemRawView(iSectInd, strItemText,
                                                    strRegPath,
                                                    m_iChnlMemRawAddrFrom,
                                                    m_iChnlMemRawAddrTo,
                                                    strAddrRadix);
                }
            } else {
                if (m_iMemRawAddrTo > iRegSize - 1)     //bs
                    m_iMemRawAddrTo = iRegSize - 1;

                if (m_iMemRawAddrFrom > m_iMemRawAddrTo)
                    m_iMemRawAddrFrom = 0;      //m_iMemRawAddrTo;

                CSCMemAddrRngDlg dlgAddrRange((wxWindow *) wxGetApp().
                                              GetFrame(), m_iMemRawAddrFrom,
                                              m_iMemRawAddrTo, iRegSize - 1,
                                              "Memory Address Range");
                dlgAddrRange.CenterOnParent();

                if (dlgAddrRange.ShowModal() == wxID_OK) {
                    m_iMemRawAddrFrom = dlgAddrRange.GetAddrFrom();
                    m_iMemRawAddrTo = dlgAddrRange.GetAddrTo();
                    wxString strAddrRadix = dlgAddrRange.GetAddrRadix();

                    wxGetApp().CreateMemRawView(GetItemText(GetItemParent(GetItemParent(m_rSelItem))), strItemText,
                                                m_iMemRawAddrFrom, m_iMemRawAddrTo, strAddrRadix);
                }
            }
        }
    }
}

///////////////////////////////////////////////////////////////////////////////////////
//      CSCMemAddrRngDlg


#include <wx/textctrl.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/button.h>
#include "Resources_wdr.h"
#include "wx/dcclient.h"
#include "wx/window.h"
#include <wx/splitter.h>
#include <wx/spinctrl.h>
#include <wx/tglbtn.h>
#include "wx/filedlg.h"
#include "wx/dirdlg.h"
#include "wx/bmpbuttn.h"
#include "wx/palette.h"
#include "wx/frame.h"
#include "wx/dynarray.h"
#include "wx/combobox.h"
#include <wx/spinbutt.h>
#include "wx/choice.h"
#include "wx/stream.h"
#include <wx/statline.h>
#include "memory.h"
#include "wx/valtext.h"
#include "wx/brush.h"
#include "wx/textdlg.h"
#include "wx/dcmemory.h"
#include "wx/listbox.h"
#include "wx/statbmp.h"
#include "wx/gdicmn.h"
#include "wx/colour.h"
#include "wx/icon.h"
#include "wx/validate.h"
#include "wx/menuitem.h"
#include "wx/region.h"
#include "wx/toplevel.h"
#include "math.h"
#include "wx/utils.h"
#include "wx/choicdlg.h"
#include "wx/dc.h"
#include "wx/scrolbar.h"
#include "wx/app.h"
#include "wx/toolbar.h"
#include "wx/cursor.h"
#include "wx/slider.h"
#include "wx/ctrlsub.h"
#include "wx/pen.h"
#include "wx/checklst.h"
#include "wx/stopwatch.h"
#include "wx/settings.h"
#include "wx/scrolwin.h"
#include "wx/dataobj.h"
#include "wx/radiobox.h"
#include "wx/gdiobj.h"
#include "wx/bitmap.h"
#include "wx/dialog.h"
#include "wx/dcscreen.h"
#include "wx/module.h"
#include "wx/statbox.h"
#include "wx/statusbr.h"
#include "wx/containr.h"
#include "wx/radiobut.h"
#include "wx/layout.h"
#include "wx/font.h"
#include "wx/control.h"
#include "wx/cmndata.h"
#include <wx/grid.h>
#include <wx/listctrl.h>
#include "wx/dcprint.h"
#include "wx/checkbox.h"
#include "wx/gauge.h"
#include <wx/notebook.h>

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCMemAddrRngDlg, wxDialog)
  EVT_BUTTON( ID_BUTTON_OK, CSCMemAddrRngDlg::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCMemAddrRngDlg::OnCancel)
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCMemAddrRngDlg::CSCMemAddrRngDlg(wxWindow * pParent,
                                   int iFrom, int iTo, int iMaxAddr,
                                   const wxString sTitle)
    :
wxDialog(pParent, -1, sTitle),
m_iFrom(iFrom),
m_iTo(iTo),
m_iMaxAddr(iMaxAddr)
{
    SetDialogItems(this, 1, 1);

    SetInitialSettings();

    SetTitle(sTitle);
}

CSCMemAddrRngDlg::CSCMemAddrRngDlg(wxWindow * pParent, int iFrom, int iTo,
                                   int iMaxAddr, int bBitMode,
                                   const wxString sTitle):
wxDialog(pParent, -1, sTitle),
m_iFrom(iFrom),
m_iTo(iTo),
m_iMaxAddr(iMaxAddr)
{
    SetTitle(sTitle);
}


CSCMemAddrRngDlg::~CSCMemAddrRngDlg()
{

}

void
CSCMemAddrRngDlg::SetInitialSettings()
{
    m_pAddrFrom = (wxTextCtrl *) FindWindow(ID_TEXTCTRL_FROM);
    m_pAddrTo = (wxTextCtrl *) FindWindow(ID_TEXTCTRL_TO);
    wxStaticText *pStatText = (wxStaticText *) FindWindow(ID_TEXT_MAX);

    m_pAddrFrom->SetValue(wxString::Format("0x%X", m_iFrom));
    m_pAddrTo->SetValue(wxString::Format("0x%X", m_iTo));
    wxString str = wxString::Format("( Size  0x%X )", m_iMaxAddr + 1);

    pStatText->SetLabel(str);

    m_pRadix = (wxComboBox *) FindWindow(ID_COMBO);
    m_pRadix->SetSelection(0);
}

void
CSCMemAddrRngDlg::OnOK(wxCommandEvent & event)
{
    wxString strAddr = m_pAddrFrom->GetValue();
    unsigned int uiAddr;

    if (!CSCBuCommon::Str2Uint(uiAddr, strAddr.c_str())) {
        _MessageBox(wxString::
                    Format(wxT("'%s' : invalid value"), strAddr.c_str()));
        return;
    }

    if ((int) uiAddr > m_iMaxAddr || (int) uiAddr < 0)  //bs
    {
        _MessageBox("From address exceeds available size");
        return;
    }

    m_iFrom = (int) uiAddr;

    strAddr = m_pAddrTo->GetValue();

    if (!CSCBuCommon::Str2Uint(uiAddr, strAddr.c_str())) {
        _MessageBox(wxString::
                    Format(wxT("'%s' : invalid value"), strAddr.c_str()));
        return;
    }

    if ((int) uiAddr > m_iMaxAddr || (int) uiAddr < 0)  //bs
    {
        _MessageBox("To address exceeds available size");
        return;
    }

    m_iTo = (int) uiAddr;


    if (m_iFrom > m_iTo) {
        _MessageBox("From address is great than To");
        return;
    }

    m_sRadix = m_pRadix->GetValue();

#ifndef BU_WXWIN_2_8
	wxDialog::OnOK(event);
#else
    EndModal(wxID_OK);
#endif
}

void
CSCMemAddrRngDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

///////////////////////////////////////////////////////////////////////////////////////
//      CSCDramRawSettDlg


/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDramRawSettDlg, CSCMemAddrRngDlg)
  EVT_BUTTON( ID_BUTTON_OK, CSCDramRawSettDlg::OnOK)
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCDramRawSettDlg::CSCDramRawSettDlg(wxWindow * pParent, int iFrom, int iTo,
                                     int iMaxAddr, bool bBitMode3,
                                     const wxString sTitle):
CSCMemAddrRngDlg(pParent, iFrom, iTo, iMaxAddr, bBitMode3, sTitle),
m_bBitMode3(bBitMode3)
{
    SetDialogItems(this, 1, 1);
    SetInitialSettings();
}

void
CSCDramRawSettDlg::SetInitialSettings()
{
    CSCMemAddrRngDlg::SetInitialSettings();
    m_pBitMode = (wxRadioBox *) FindWindow(ID_RADIOBOX_MODE);

    m_pBitMode->SetSelection(m_bBitMode3 ? 0 : 1);

};

void
CSCDramRawSettDlg::OnOK(wxCommandEvent & event)
{
    m_bBitMode3 = m_pBitMode->GetSelection() == 0;
    CSCMemAddrRngDlg::OnOK(event);
}
