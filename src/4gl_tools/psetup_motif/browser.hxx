////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2006 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _BROWSER_HXX_
#define _BROWSER_HXX_

#include <stdio.h>
#include <stdlib.h>

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef SYMTAB_HXX
#endif



#ifndef _tool_frames_hxx_
#include "tool_frames.hxx"
#include "include/evm_messagebox.hxx"
#endif

class Browser;
class BrowserSheet;
class BrowserViewData;

extern EW_Editor * browserBuilder(EW_LayoutManager * lo, void * toolkit_data, EW_Context * context);


//******************************************************************************
//
//     B R O W S E R    C O N T E X T 
//
//******************************************************************************
class BrowserContext : public EW_Context
{
    protected:
        BrowserViewData * _sharedBrowserView;
    public:

        BrowserContext(const char * name, ev_type obj_type, BrowserViewData* sharedBrowserView);
        ~BrowserContext();

        BrowserViewData * GetBrowserView() {return _sharedBrowserView;}
};

//******************************************************************************
//
//     V  I  E  W  D  A  T  A     H  O  L  D  E  R 
//
//******************************************************************************
class BrowserViewData : public TreeEditorViewData
{    
    protected: 
        void buildView(context_tree_house * ds, const EW_Context *cxt);

    public:
        BrowserViewData(PSetupToolApp * app);
        ~BrowserViewData();
        virtual EW_Context * MakeEditorContext();

        int GoToEditor(const char *, int, const char *);
        int GoToFolder(int folder_type, const char * name = NULL);

        /// some one thinks that the context has changed. Unregister your current
        /// tree, build your new tree, and register along the way
        void ContextChanged(const EW_Context* cxt);
        void StoreView(EW_Editor* editor);
        void ApplyView(EW_Editor* editor);

        void ReBuildViewData(const EW_Context* cxt);

        /// register the contained bs for ClientMessages w/ the test program
        void EvRegister(const EW_Context* cxt);
        /// unregister the contained bs for ClientMessages w/ the test program
        void EvUnregister(const EW_Context* cxt);

        void defolder(context_tree_house * ds,tree_node *parent, EVO_PatSetup *psetup);
        void defolder(context_tree_house * ds, tree_node *parent, UNO_WaveformTable *wft);
        void defolder(context_tree_house * ds,tree_node *parent, const char * name, ev_type type, int editor_type);
};


//******************************************************************************
//
//     B  R  O  W  S  E  R   S   H   E   E   T
//
//******************************************************************************
class BrowserSheet : public EditorSheet
{
    protected:
        ViewSheetAdapter *m_adapter; // talks w/ our cache table            
        
        // returns the object or NULL
        virtual BaseSymbol *getCellObject(int row, int col);
        void spawnPatternTool(int ss_row, int ss_col);
    
        virtual evm_multimenu * create_popup_menu();
        virtual Boolean calculate_internals(); 
        /// returns tree node level - available on TreeEditorViewData only
        virtual int getRowNodeLevel(int ss_row);

        virtual void makeCell(int ss_row, int ss_col);
        virtual void zapCache();

        /// get our real view data
        virtual BrowserViewData * getBrowserViewData();

        /// get the view converted to TreeEditorViewData
        virtual TreeEditorViewData * getTreeViewData() {return (TreeEditorViewData*)getBrowserViewData();}
        /// get the view converted to the base class editor view
        virtual EditorViewData * getViewData(){return (EditorViewData*)getBrowserViewData();}

        virtual Boolean storeCellText( int row, int col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent=NULL);

        // get the text of the object or NULL
        virtual const char* getCellObjectText(int row, int col, ev_ExprDisplayMode displayMode, 
                                              Boolean autoCreateOK = True);
        int getParentType(int ss_row);
        void setParentType(int parent_type, const char *name = NULL);
        virtual Boolean columnToggles(int col) {return col == 0;}

    public:
        BrowserSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows);
        ~BrowserSheet();

        void FetchCellStyle( int ss_row, int ss_col, SHStyleData *style);
        virtual void DrawCell(int ss_row, int ss_col);
        virtual void EntryCellChange(int ss_row, int ss_col);
        Boolean MouseEvent(int row, int col, XEvent *event);

		virtual void PostBGMenu(int row, int col, XEvent *event );

        /// returns the pointer to the browser's adapter
        virtual ViewSheetAdapter * GetSheetAdapter() {return m_adapter;}

        void adjustColumns(Boolean suppressRedraw = False);

        virtual int GetNumOfObjectRows();
        virtual int GetNumOfObjectCols();
        virtual int GetNumOfDisplayCols();

        void SetToggle(Boolean toggleSet, int menu_id);


        static const char * getDisplayString(const EW_Context * cxt);
};

//******************************************************************************
//
//      B R O W S E R     E D I T O R
//
//******************************************************************************
class Browser : public PSetupEditor
{
    protected:
        BrowserSheet * m_browser_sheet;

        Widget spreadsheet;
    public:

        Browser(EW_LayoutManager * lo, Widget parent, 
                     EW_Context * context, Gcm *gcm);
        ~Browser();

        virtual  EditorSheet * GetSheet() { return m_browser_sheet;}
        virtual void SetEditorMenus(EW_EntryValue * value );

        virtual void onMenuSelect(EW_Event *, EW_Element * from_element);
        virtual void onToolbarSelect(EW_Event *event, EW_Element * from_element);
		virtual void onRefreshNeeded(EW_Event *event, EW_Element * from_element);

        virtual void SetContext(EW_Context* ctx);

        virtual void PushContext(const EW_Context *cxt);
        virtual void RebuildBrowser();
        virtual void BrowseToEditor(const char * name, int editor_type, const char * parent_name);
        virtual void BrowseToEditor(int editor_type);


		// when we get an event that we registered for, we go and do it
		void HandleEvent(EW_Event::EW_EVENT_ID eventId, EW_Element * from_element);
        void HandleEvent(EW_Event * event, EW_Element * from_element );

		// static void titleBarEvents( Widget widget, XtPointer client, XtPointer data );
        static void browser_structure_handler ( Widget, XtPointer data, XEvent *event);

};

#endif
