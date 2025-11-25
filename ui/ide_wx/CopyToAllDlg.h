/***************************************************************
 * Name:      DialogCtrlMain.h
 * Purpose:   Defines Application Frame
 * Author:     ()
 * Created:   2010-11-15
 * Copyright:  ()
 * License:
 **************************************************************/

#ifndef DIALOGCTRLMAIN_H
#define DIALOGCTRLMAIN_H

//(*Headers(CopyToAllDialog)
#include <wx/listctrl.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
//#include <wx/button.h>
#include <wx/dialog.h>
//*)

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif

#ifndef EWDOCVIEWH 
#endif
#ifndef UNISON_FRAMEWORK_H
#endif


#ifndef _WX_LISTCTRL_H_BASE_
	#include <wx/listctrl.h>
#endif

#ifndef _WX_ARRSTR_H
	#include <wx/arrstr.h>
#endif


#include "UnisonCheckListCtrl.h"
#include "UTL_UTest.h"
static const wxString copy2AllColumnHeadings [] =
{
    _T("Property"),
    _T("Type")
};
struct BlockProperty
{
	wxString Name;
	wxString Type;
	bool bSelected ;
	int nIndex;
	BlockProperty ()
	{
		Name = ""; 
		Type = "";
		nIndex = -1;
		bSelected = false;
	}

	BlockProperty (const BlockProperty &newProp)
	{
		CopyItems(this, const_cast<BlockProperty *>(&newProp));
	}
	void operator = (const BlockProperty &newProp)
	{
		CopyItems(this, const_cast<BlockProperty *>(&newProp));
	}
	BlockProperty (wxString strName, wxString strType, int nIdx)
	{
		Name = strName;
		Type = strType;
		nIndex = nIdx;
		bSelected = false;
	
	}
private:
	static void CopyItems(BlockProperty *dest, BlockProperty *const src)
	{
		dest->Name = src->Name;
		dest->Type = src->Type;
		dest->nIndex = src->nIndex;
		dest->bSelected = src->bSelected;
	}

};
typedef std::vector<BlockProperty *> BlockProperties;
class CopyToAllDataSource : public IDataProviderInterface
{

  public:
    CopyToAllDataSource() ;
	CopyToAllDataSource (wxArrayString &names, wxArrayString types, int nItemcount);
	virtual int GetItemCount () ;
    virtual wxString GetItemData (int item, int col) ;
    virtual int GetColumnHeadings (wxArrayString &titles) ; 
//	virtual int GetCheckedItems( BlockProperty **props);
	virtual void SetSelected (int item, bool bSelected);
	BlockProperties GetResults() const;
	virtual int AddEntry (BlockProperty *prop)
	{
		ListOfProperties.push_back(prop);
		return ListOfProperties.size();
	}
	virtual int AddEntry (wxString name, wxString type, int idx)
	{
		ListOfProperties.push_back(new BlockProperty(name,type,idx));
		return ListOfProperties.size();
	}
  private:
	 //wxString **ListOfProperties;
	  BlockProperties ListOfProperties;
	  //BlockProperty *ListOfProperties;
	 int m_nCount;
     
};
class CopyToAllDialog: public wxDialog
{
    public:

        CopyToAllDialog(wxWindow* parent,wxWindowID id = -1, IDataProviderInterface *pIf= NULL);

		CopyToAllDialog ( wxArrayString strNames, wxArrayString strTypes,wxWindow *parent, wxWindowID id);
		virtual ~CopyToAllDialog();
    virtual void InitWithVirtualItems(IDataProviderInterface *pIf);
    virtual void CreateListHeader();

//    virtual void BindTestInfo (UU_Test *tObj, UUT_Block *currBlk);
	virtual void SetDataProvider (IDataProviderInterface *pDataIf) ; 
	virtual void SetSourceBlockName (wxString strName) 
	{ 
		if (BlockName != NULL)
		{
			BlockName->SetLabel(strName);
		}
	}
    private:

        //(*Handlers(CopyToAllDialog)
        void OnKeyDown(wxListEvent& event);
        //*)
		void OnCopy(wxCommandEvent & evt);
		void OnCancel(wxCloseEvent &evt);
		void InitDialogItems(wxWindow* parent,wxWindowID id);
        //(*Identifiers(CopyToAllDialog)
        static const signed int ID_STATICTEXT1;
        static const signed int ID_STATICTEXT2;
        static const signed int ID_LISTCTRL1;
        static const signed int ID_COPYBTN;
        //*)

        //(*Declarations(CopyToAllDialog)
        wxStaticText* BlockName;

        wxButton  *CancelBtn;

		wxStaticText* StaticText1;

		wxButton* CopyToAllBtn;
        UnisonCheckListCtrl* ListOfProperties;
        //*)
        CopyToAllDataSource *m_pDataProvider;
        DECLARE_EVENT_TABLE()
};

#endif // DIALOGCTRLMAIN_H
