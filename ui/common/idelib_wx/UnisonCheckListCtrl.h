#ifndef UnisonCheckListCtrl_H_INCLUDED
#define UnisonCheckListCtrl_H_INCLUDED

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "wx/imaglist.h"
#include "wx/listctrl.h"
#include "wx/timer.h"           // for wxStopWatch
#include "wx/colordlg.h"        // for wxGetColourFromUser
#include "wx/settings.h"
#include "wx/sysopt.h"

// This abstract class provides an outline of the
// methods that are used to provide information to the UnisonCheckListCtrl object
// Classes that provide data to this control must implement this interface
// UnisonCheckListCtrl object will use this interface to query data to populate its
// virtual list control object.

class IDataProviderInterface
{
    public:
    virtual ~IDataProviderInterface() {}

    virtual int GetItemCount () = 0; // number of items in the data source
    virtual wxString GetItemData (int item, int col) = 0; // per cell data item
    virtual int GetColumnHeadings (wxArrayString &titles) = 0; // #columns - gives an array of titles
	virtual void SetSelected (int nItem, bool bFlag = true)= 0;// #Set a flag that this item was selected.
};
class UnisonCheckListCtrl: public wxListCtrl
{
public:
    UnisonCheckListCtrl(wxWindow *parent,
               const wxWindowID id,
               const wxPoint& pos,
               const wxSize& size,
               signed int style,
               const wxValidator &val,
               const wxString &name
              );



    virtual void SetColumnImage(int col, int image);

    // methods use to populate the lc_virtual list
    virtual wxString OnGetItemText(long item, long column) const;
    virtual int OnGetItemColumnImage(long item, long column) const;
    virtual wxListItemAttr *OnGetItemAttr(long item) const;

    // events to handle the state (selected) etc
    virtual void OnKeyUp(wxKeyEvent& event);
    virtual void OnMouseEvent(wxMouseEvent& event);

    // Bind the data source to the GUI object.
    virtual void SetDataProvider (IDataProviderInterface *pIf) ;
	virtual void SetItemCount (int nCount);
	virtual int GetCheckedItemCount ();

protected:
    IDataProviderInterface *pDataProvider ;

    virtual void UpdateColumnHeadings();
    virtual void CreateDefaultColumns(int nCols);
    virtual void DeleteAllColumns();
    virtual void AddColumn (int nCol, wxString &colName);

    virtual void InitCheckedStates();
    virtual int SelectAll(bool bSelectState);
    void InitCheckBoxImageList();
    void ToggleSelectMultipleRows();
    bool IsChecked(signed int item) const;
    void SetChecked(signed int item, bool checked);


private:
    wxListItemAttr m_attr;
    wxImageList *m_imageList;// the images for checked and unchecked are internal to the list control for now.
    bool *bChecked;
	int m_nChecked;
public:
    DECLARE_NO_COPY_CLASS(UnisonCheckListCtrl)
    DECLARE_EVENT_TABLE()
};


#endif // UnisonCheckListCtrl_H_INCLUDED
