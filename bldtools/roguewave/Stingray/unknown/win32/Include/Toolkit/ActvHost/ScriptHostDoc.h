///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//


// ScriptHostDoc.h 
/////////////////////////////////////////////////////////////////////////////

#ifndef __SEC_SCRIPTHOSTDOC_H_
#define __SEC_SCRIPTHOSTDOC_H_

// Include this header file only to resolve the GetForm method
// in SECScriptHostDoc class changed by macro in this file
#include <winspool.h> 

//#include <afxrich.h>
#include "toolkit\ActvHost\ScriptHost.h" 
#include "toolkit\ActvHost\ContainerProps.h"

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

class  SECAFormObj;		//the 'form' that can fire events
class  CScriptHost;		//active engine host
class  SECACtrlItem;		//the control in design mode
class  SECAObjectDef;		//object definition sufficient to create a control
class  SECAEventBar;		//[objects] [events] VB like thing 

////////////////////////////////////////////////update hints//////////
static int UPDATE_CODE_SAVE			 = 1111;  //non-consts: can be modified 
static int UPDATE_CODE_LOAD			 = 1112;  //at run time if they clash with
static int UPDATE_GOTO_ERROR		 = 1113;  //subclassed hints.
static int UPDATE_FIND_EVENT_HANDLER = 1114;
static int UPDATE_ADD_EVENT_HANDLER  = 1115; 
static int UPDATE_CLEAR_CLIENT		 = 1116;
struct EvtHandlerHint { const CString *str1; const CString *str2; };
//////////////////////////////////////////////////////////////////////

enum	ScriptMode { SM_RUN, SM_DESIGN };

//////////////////////////////////////////////////////////////////////

// Dummy window for error notifications to allow proper stack unwind
// on script failure.
#define SEC_WM_SCRIPT_ERR	WM_USER+0x3f0

class SECScriptHostDocDummyWnd : public CWnd
{
public:
	SECScriptHostDocDummyWnd() 			
						{ m_pDoc=(SECScriptHostDoc *)NULL; }
	void SetScriptHostDoc(SECScriptHostDoc *pDoc) 
						{ m_pDoc=pDoc; }
protected:
	//{{AFX_MSG(SECCurrencyEdit)
	//}}AFX_MSG
	afx_msg LRESULT OnErrorNotify(WPARAM u,LPARAM l);
	DECLARE_MESSAGE_MAP()

	SECScriptHostDoc* m_pDoc;
};	

//////////////////////////////////////////////////////////////////////
//@doc SECScriptHostDoc 
//@mfunc SECAFormObj*  | SECScriptHostDoc | GetFormObj | Returns the form associated with the script.
//@xref <c SECScriptHostDoc>

//@doc SECScriptHostDoc 
//@mfunc ScriptMode | SECScriptHostDoc | GetMode | Returns the current mode: SM_RUN or SM_DESIGN
//@xref <c SECScriptHostDoc>

//@doc SECScriptHostDoc 
//@mfunc CString& | SECScriptHostDoc | GetScript | Returns the current script text.
//@xref <c SECScriptHostDoc>

//@doc SECScriptHostDoc 
//@mfunc SECAScriptHost* | SECScriptHostDoc | GetScriptHost | Returns the embedded scripting host.
//@xref <c SECScriptHostDoc>

//@doc SECScriptHostDoc 
//@mfunc BOOL | SECScriptHostDoc | OnEnterCodeMode | Edit mode/code view is about to be entered. Return FALSE to abort.
//@xref <c SECScriptHostDoc>

//@doc SECScriptHostDoc 
//@mfunc BOOL | SECScriptHostDoc | OnEnterEditMode | Edit mode is about to be entered. Return FALSE to abort.
//@xref <c SECScriptHostDoc>

//@doc SECScriptHostDoc 
//@mfunc BOOL | SECScriptHostDoc | OnEnterRunMode | Run mode is about to be entered. Return FALSE to abort.
//@xref <c SECScriptHostDoc>

//@doc SECScriptHostDoc 
//@mfunc  static void | SECScriptHostDoc | SetFormClass | Set the form object runtime class for link back from script.
//@parm CRuntimeClass* | pRuntimeClass | A pointer to the runtime class of the form object
//@xref <c SECScriptHostDoc>

//@doc SECScriptHostDoc 
//@mfunc  void | SECScriptHostDoc | SetScript | Set the current runtime scripting code.
//@parm const CString& | strCode | The text for the scripting code
//@xref <c SECScriptHostDoc>




//@doc SECScriptHostDoc 
//@class ActiveScript document class
//@BASE public | COleDocument
//@BASE public | IActiveScriptErrorHandler
//@comm This class is intended to be plugged directly into your frame window's document template. In general, you will not need to utilize any of these member functions unless deriving a class and customizing functionality.
//@xref <c IActiveScriptErrorHandler>
class SECScriptHostDoc : public COleDocument, 
					   public IActiveScriptErrorHandler
{
protected:
	SECScriptHostDoc();
	DECLARE_DYNCREATE(SECScriptHostDoc)

	class SECDocTemplateAccess : public CDocTemplate {
	public:
		SECDocTemplateAccess();
		CRuntimeClass* GetDocClass() 	{ return m_pDocClass; }
		CRuntimeClass* GetViewClass()	{ return m_pViewClass; }
		CRuntimeClass* GetFrameClass()	{ return m_pFrameClass; }
	};


public:
	//public operations

	//@access Accessors

	//@cmember
	/* Access the embedded ScriptHost object*/
	SECAScriptHost* GetScriptHost() { return m_pScriptHost; }

	//@cmember
	/* Access the embedded script form object*/
	SECAFormObj* GetFormObj() { return InternalGetForm(); }

	//@access Operations

	//@cmember
	/* Enable runtime form edit mode*/
	virtual void EnableEditMode();

	//@cmember
	/* Toggle between edit and run mode*/
	virtual BOOL ToggleMode();

	//@cmember
	/* Set the current form mode*/
	virtual BOOL SetMode( ScriptMode sm );

	//@cmember
	/* Get the current form mode*/
	virtual ScriptMode GetMode() { return m_Mode; }

	//@cmember
	/* View scripting code in edit mode*/
	virtual void ViewCode();	

	//@cmember
	/* View OLE objects in edit mode*/
	virtual void ViewObjects();

	BOOL	   OpenDocument( LPCTSTR lpszPathName, BOOL fOpenInEditState ); //initializes the document from the file (should be called from the SM_DESIGN state)
	void	   UpdateTitle();

	//these two should only be accessible to the view

	//@cmember
	/* Initialize the scripting model*/
	virtual HRESULT CreateScriptingModel();

	//@cmember
	/* Destroy the existing scripting model*/
	virtual HRESULT DestroyScriptingModel();

	//access to the script

	//@cmember
	/* Return the current runtime script code*/
	const CString&	GetScript()	{ return m_Script; }

	//@cmember
	/* Set the current runtime scripting code*/
	void SetScript(const CString& strCode)	{ m_Script = strCode; }

	//@cmember
	/* Set the form object runtime class for link back from script.*/
	static void SetFormClass(CRuntimeClass* pRuntimeClass);

	static CRuntimeClass* m_pFormRuntimeClass;

	//creation/destruction of individual items
	virtual SECACtrlItem*	CreateItem(const CString &strNameInScrpt, const CRect *initialRect);
	void				AddFront  (SECACtrlItem* pItem);
	void				DeleteItem(SECACtrlItem* pItem);
	virtual CView	   *GetScriptView(); //default gets the active view
	virtual CFrameWnd  *GetFrame();//different for SDI/MDI -- important override !

	//error handling

	//@access Overridables

	//@cmember
	/* Callback for runtime scripting errors*/
    virtual HRESULT HandleError( IActiveScriptError *perr );

	//event bar interaction
	//@cmember
	/* Adds items to the event bar*/
	virtual HRESULT AddDesignedObjectInfos( SECAEventBar &EventBar );
	BOOL	IsEventHandled( const CString &strEventForItem, BOOL fSelectHandler );
	void    EventIsHandled( BOOL fHandled );
	BOOL    SetEventHandler(const CString &strEventForItem, const CString &strEmptyHandlerBody); //true if set

	//doc's attributes
	SECAContainerProps  &GetContainerProperties() { return m_contProps; }
	const  CSize		  &GetDocumentSize()		{ return m_contProps.GetFormSize(); }
	inline SECAFormObj		  *GetForm()				{ return InternalGetForm(); }
	inline BOOL			   CompoundFile()			{ return m_bCompoundFile; }
	inline BOOL			   IsNewDoc()				{ return m_strPathName == ""; }
protected:
	// virtual overrides

	//@cmember
	/* Create the script host object. Override to hook in a derived class.*/
	virtual SECAScriptHost* OnCreateScriptHost(IActiveScriptErrorHandler* pErrHandler);

	// Mode change - return FALSE to abort the mode change

	//@cmember
	/* Run mode is about to be entered. Return FALSE to abort.*/
	virtual BOOL OnEnterRunMode()  { return TRUE; }

	//@cmember
	/* Edit mode is about to be entered. Return FALSE to abort.*/
	virtual BOOL OnEnterEditMode() { return TRUE; }

	//@cmember
	/* Edit mode/code view is about to be entered. Return FALSE to abort.*/
	virtual BOOL OnEnterCodeMode() { return TRUE; }

	//@cmember
	/* Create runtime form scripting object.*/
	virtual SECAFormObj* OnCreateFormObject(CRuntimeClass* pRuntimeClass);

protected:
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECScriptHostDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL
	virtual ~SECScriptHostDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	//{{AFX_MSG(SECScriptHostDoc)
	afx_msg void OnEditTest();
	afx_msg void OnRun();
	afx_msg void OnUpdateFileSave(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFileSaveAs(CCmdUI* pCmdUI);
	afx_msg void OnFileSaveAs();
	afx_msg void OnToggleView();
	afx_msg void OnUpdateToggleView(CCmdUI* pCmdUI);
	afx_msg void OnUpdateRun(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFileOpen(CCmdUI* pCmdUI);
	afx_msg void OnUpdateFileNew(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(SECScriptHostDoc)
	afx_msg void Caption(LPCTSTR strCaption);
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()

public:
	virtual BOOL   IsModified();
	virtual void   SetModifiedFlag(BOOL bModified = TRUE);
	virtual void   SetModified    (BOOL bModified = TRUE); //modifies the doc

protected:
	virtual HRESULT Run();
	virtual void    ClearAllItems();	//remove all doc's items and update the view
	virtual BOOL    SaveItems();		//serializes items to a temporary file
	virtual BOOL    LoadItems();		//""
	virtual void    ReportSaveLoadException( LPCTSTR lpszPathName, CException* e, BOOL bSaving, UINT nIDPDefault );
	virtual BOOL    OnSaveDocument( LPCTSTR lpszPathName );
	virtual BOOL    OnOpenDocument( LPCTSTR lpszPathName );
	virtual void	OnCloseDocument();
	virtual void    SaveFramePos();		//frame interaction
	virtual void    RestoreFramePos();	//""
	virtual void    ReplaceView(CRuntimeClass* pViewClass, CFrameWnd* pFrame); //this version has only one view. future versions might have several views separated by splitter
	virtual SECAFormObj* InternalGetForm();

protected:
	virtual HRESULT AddEmbeddedObjects(); //make things like 'form' and 'doc' visible to the script
	virtual HRESULT GetDesignedObjects (/*in out*/CArray < SECAObjectDef, SECAObjectDef& > &objectDefs);
	virtual HRESULT CreateActiveObjects( const	  CArray < SECAObjectDef, SECAObjectDef& > &objectDefs);
	virtual HRESULT SavePersistantState( const SECACtrlItem *pItem,
										 COleStreamFile **pPersistFile );


	SECAContainerProps    m_contProps;	//attributes of a form (VBScript or JScript, form size, form name, etc.)
	SECAFormObj			 *m_pForm;	    //event firable item (ole control)
	SECAScriptHost	     *m_pScriptHost;//active engine host. can be used by itself.
	ScriptMode			  m_Mode;		//run or design
	CString				  m_Script;		//serializable
	CString				  m_strTempPathName; //temporarily created file
	BOOL				  m_fLoadingDocument;//are we in a loading state ?
	SECScriptHostDocDummyWnd m_wndError;	// error notification window
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __SEC_SCRIPTHOSTDOC_H_

/////////////////////////////////////////////////////////////////////////////

