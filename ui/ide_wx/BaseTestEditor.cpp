/////////////////////////////////////////////////////////////////////////////
// Name:        BaseTestEditor.cpp
// Purpose:     Base Test editor
// Author:      Mylene Marquez
// Licence:	    2011  LTX-Credence Proprietary Licence
// Purpose:     This is the base class for the Test editors
/////////////////////////////////////////////////////////////////////////////
#include <cinttypes> //32_to_64_porting
#ifndef BASE_TEST_EDITOR_H
  #include <BaseTestEditor.h>
#endif

#include <TestProg.hxx>
#ifndef IDEFRAME_H
  #include "IdeFrame.h"
#endif
#ifndef SUPPORT_DLOGS_H
  #include <SupportDlogs.h>
#endif

#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
WX_DEFINE_OBJARRAY(SetupListDataArray);
extern wxString LIST_DOUBLE_CLICK_PROMPT;



// 145634 vsargsya 2013_11_07
bool CanChangeSetup()
{
  return(EV_CURTP->GetState() == EV_TP_READY);
}

void  parseBreakpointInfo(UTL_BreakpointList& bpList, wxArrayString& choices, wxArrayInt& selected)
{
  int index = -1;

  for(UTL_BreakpointList::const_iterator iter = bpList.begin();
     iter != bpList.end();
     iter++ )
  {
    choices.Add(iter->GetName());
    index++; // keep in sync  with the name

    if(iter->IsSelected())
      selected.Add(index);
  }
}

void setBreakpointInfo(UTL_BreakpointList& bpList, wxArrayString& choices, wxArrayInt& selected)
{
  int index = 0;

  for(UTL_BreakpointList::iterator iter = bpList.begin();
     iter != bpList.end();
     iter++ )
  {
    int here = selected.Index(index);
    bool selectIt =  here != wxNOT_FOUND;
    iter->SetSelected(selectIt);
    index++; // keep in sync  with the name
  }

  // printBreakpointInfo(bpList);
}


BaseTestCacheTable::BaseTestCacheTable(BaseTestDocument * doc, IdeConfigAccess * access)
: LTXSheetCacheTable (),_test_document(doc), m_default_cell(NULL),
  m_insensitive_default_cell(NULL),m_formula_string(wxEmptyString)
{
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
	CacheTableWx * cacheTable = new CacheTableWx();
	SetCacheTablePtr(cacheTable);
    SetConfigAccess(access);

	LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
	myattrp->SetGridTablePtr(this);
	SetAttrProvider( myattrp, true );
}


BaseTestCacheTable::~BaseTestCacheTable()
{
  freeDefaultCell(0);
  freeDefaultCell(1);
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(cacheTable)
  {
    delete cacheTable;
  }
  cacheTable = NULL;


}


void BaseTestCacheTable::FlushCache()
{
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(cacheTable)
  {
    cacheTable->Zap();
  }
}


void BaseTestCacheTable::freeDefaultCell(int which )
{
  if(which == 1 && m_insensitive_default_cell != NULL)
  {
	delete m_insensitive_default_cell;
	m_insensitive_default_cell = NULL;
  }
  else if(which == 0 && m_default_cell != NULL)
  {
    delete m_default_cell;
    m_default_cell = NULL;
  }
}

CacheCellWx * BaseTestCacheTable::getDefaultCell(bool useInsensitiveDefault)
{
  if(!useInsensitiveDefault) return(m_default_cell);
  return(m_insensitive_default_cell);
}

CacheCellWx * BaseTestCacheTable::makeDefaultCell(int which )
{
    wxSheetCellBuilder builder(GetConfigAccess());
	int testCellAttribute = BaseTestCacheTable::NO_CELL; // start with no

	builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
	builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));
	builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("string")));
	builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("string")));
	builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));	// 22 GREY
	builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN));
	builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));

  if(which == 1)
	{
	  // doing the insensitive default cell
	  testCellAttribute |= BaseTestCacheTable::BLOCK_DISABLED;
	  builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INSENSITIVE_FONT_COLOR));
	}

   	builder.SetAttribute(ATTR_SPARE_1, new IntAData(testCellAttribute));

	CacheCellWx * cell = builder.MakeCacheCell();
  return(cell);
}


bool BaseTestCacheTable::HasExprFinder(ExprFundementalType fund)
{
  switch(fund)
  {
    case EXPR_NONE:
    case EXPR_ANY:
    case EXPR_BASIC_CPLUSPLUS:
    case EXPR_PARAMETRIC_TEST:
    case EXPR_FUNCTIONAL_TEST:
    case EXPR_ILLEGAL_TYPE:
    case EXPR_ARRAY:
    case EXPR_SHMPTR:
      return false;
  }
  return true;
}


bool BaseTestCacheTable::HasAStringFinder(ExprFundementalType fund)
{
  return fund == EXPR_STRING;
}

bool BaseTestCacheTable::HasA(const wxSheetCoords& coords, BaseTestCacheTable::TestCellAttributes attr)
{
  CacheTableWx * cacheTable = GetCacheTablePtr();
  CacheCellWx * cell = cacheTable->GetCell(coords.GetRow(), coords.GetCol());
  return(HasA(cell, attr));
}

bool BaseTestCacheTable::HasA(CacheCellWx * cell, BaseTestCacheTable::TestCellAttributes attr)
{
  if(cell)
  {
    int spare1 = cell->GetSpare1();
    return(spare1 & attr);
  }
  return(false);
}



/// The UTL_ToolCellInfo::CellAttribute have grown beyond their original size. Am decoupling the
/// two enum sets so that the tool and object both have the freedom to do what they need
unsigned int BaseTestCacheTable::UTLCellAttrToTest(UTL_ToolCellInfo::CellAttributes cellAttr)
{
  unsigned int testCellAttr = BaseTestCacheTable::NO_ATTRIBUTES;

  testCellAttr |= (cellAttr & UTL_ToolCellInfo::INPUT_VALUE)? BaseTestCacheTable::INPUT_VALUE : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::OUTPUT_VALUE)? BaseTestCacheTable::OUTPUT_VALUE : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::PARAM_GROUP_LABEL)? BaseTestCacheTable::PARAM_GROUP_LABEL : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE) ? BaseTestCacheTable::NOT_EDITABLE : testCellAttr;
  return(testCellAttr);
}

// Adapter between the ewDocument and the wxListctrl
//   setup_object_type m_section; //  EVT_ON_ENTRY, EVT_ON_EXIT, EVT_MASK
//   TestDocument *m_doc;  // test document pointer, and access to UTL_UTest


// 145634 vsargsya 2013_11_07
SetupListData::SetupListData (BaseTestDocument *doc, setup_object_type section) :
m_section(section),
m_doc (doc),
m_allowed_types(),
m_isSetupInherited(false)// 144853 MEM 2012-09-27
{
  if(m_doc)
  {
    m_isSetupInherited = m_doc->GetSetupIsInherited(m_section);
  }
}

SetupListData::~SetupListData()
{
  m_doc = NULL;
}

evt_object_type SetupListData::ConvertSetupType(setup_object_type type)
{
    switch(type)
    {
    case SETUP_ON_MASK: return EVT_MASK;
    case SETUP_ON_EXIT: return EVT_ON_EXIT;
    case SETUP_ON_ENTRY: return EVT_ON_ENTRY;
    default:
        return (evt_object_type)-1;
    }
}
/// cache on our m_allowed_types member variable.for this setup type
void SetupListData::makeAllowedTypesList()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || m_doc == NULL || m_allowed_types.GetCount() > 0 || !tryShmLock)
  {
    return;
  }
  m_doc->GetAllowedSetupTypes(m_section, m_allowed_types);
}

/// cache the m_allowed_types member variable for this setup type and return it.
wxArrayString& SetupListData::GetAllowedTypes()
{
  makeAllowedTypesList();
  return(m_allowed_types);
}

bool SetupListData::IsSetupInherited(bool use_cache)
{
  if(use_cache)
  {
    return m_isSetupInherited;
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock )
	{
    m_isSetupInherited = m_doc->GetSetupIsInherited(m_section);
  }
  return(m_isSetupInherited);

}

int SetupListData::GetNumOfObjectRows()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || m_doc == NULL || !tryShmLock)
  {
    return(0);
  }
  if(m_doc)
  {
    return(m_doc->GetNumOfSetupObjects(m_section));
  }
  return(0);
}

const char* SetupListData::GetName( int where )
{
  if( m_doc && where >= 0)
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
    {
      auto tobj = m_doc->GetTest_no_sem();
      evt_object_type objType = ConvertSetupType(m_section);

      if( tobj )
      {
        return(tobj->GetSetupObjectName ( objType, where ));
      }
    }
  }
  return(NULL);
}

const BaseSymbol *SetupListData::GetObject ( int where )
{
  if( m_doc )
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
    {
      auto tobj = m_doc->GetTest_no_sem();
      evt_object_type objType = ConvertSetupType(m_section);
      if( tobj )
      {
        return(tobj->GetSetupObject ( objType, where ));
      }
    }
  }
  return(NULL);
}

bool SetupListData::DoSetupWarning()
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

  if(IsSetupInherited(true))
  {
    if(frame)
    {
      bool auto_make_local_check = frame->GetSettings()->GetBool("/TestEditor/MakeLocalAsk");
      if ( auto_make_local_check != false ) // we should do the dialog box
      {
        return false;
      }

      wxString message = wxT("This will make all of these entries local. Ok to continue?");
      int  answer = LtxDontAskDialog ( frame, wxT("Warning"), message ,wxT("/TestEditor/MakeLocalAsk") );
      if( answer != wxID_OK)
      {
        return true; // don't do it
      }
      return false; // only show the dialog once
    }
  }
  return false; // all other cases ok
}

ev_type SetupListData::GetType (int where )
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( m_doc != NULL && UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
  {
    BaseSymbol *bs = m_doc->GetSetupObject(m_section, where );
    if( bs)
      return(bs->GetType());
  }
  return(ev_type)EV_NOTHING;
}

// 145634 vsargsya 2013_11_07
bool SetupListData::EnterObject(int where, const wxString& newname, wxString& oldname)
{
	SharedMemory::lock shmLock;

	auto tobj = m_doc->GetTest_no_sem();
	if (tobj)
	{
		ev_type evtype = (ev_type)EV_NOTHING;

		if (m_section != SETUP_ON_GLOBAL_RESULT) {
            evt_object_type objType = ConvertSetupType(m_section);
			// if row > 0, get destination target object name, otherwise its wxEmptyString.
			if (where >= 0 )
				oldname = tobj->GetSetupObjectName(objType, where); // capture object name

			if (!newname.IsEmpty())
			{
				BaseSymbol *bsym = TR_FindSymbol(newname.c_str());
				if (bsym)
				{
					// get the ev_type for the object
					evtype = bsym->GetType();

                    // and let the test object do its magic
					if (tobj->PutSetupObject(objType, (char *)newname.c_str(), evtype, where >= 0 ? where : 0))
					{
						return true;
					}
				}
			}
		}
	}
	return false;
}

// 145634 vsargsya 2013_11_07
bool SetupListData::InsertObject ( int where, const wxString& name)
{
  SharedMemory::lock shmLock;

	auto tobj = m_doc->GetTest_no_sem();
    evt_object_type objType = ConvertSetupType(m_section);
	if (tobj && objType != -1)
	{
		ev_type evtype = (ev_type)EV_NOTHING;

		if (!name.IsEmpty())
		{
			BaseSymbol *bsym = TR_FindSymbol(name.c_str());
			if (bsym)
			{
				// get the ev_type for the object
				evtype = bsym->GetType();

				// Insert an null object into the array
				if ( tobj->InsertSetupObject(objType, where) &&
						 tobj->PutSetupObject(objType, (char *)name.c_str(), evtype, where >= 0 ? where : 0))
				{
					return true;
				}
			}
		}
	}
	return false;
}

// 145634 vsargsya 2013_11_07
bool SetupListData::DeleteObject(int where, wxString& oldname)
{
  SharedMemory::lock shmLock;
    evt_object_type objType = ConvertSetupType(m_section);

	auto test = m_doc->GetTest_no_sem();
	if (test && objType != -1)
	{
		oldname = test->GetSetupObjectName(objType, where); // capture object name
		test->DelSetupObject(objType, where); // clear the row to null, else it wont squeeze
		test->SqueezeSetupObject(objType, where);
		return (true);
	}
	return (false);
}

//============================================================================

IMPLEMENT_ABSTRACT_CLASS(BaseTestDocument, ewDocument)

/** BaseTestDocument is the interface for the system to
 *  either of the test editors */
BaseTestDocument::BaseTestDocument()
:ewDocument (),
m_portTable(NULL),
m_testGroup(NULL),
m_display_modified(false),
m_test_group_name(),
m_CommandProcessor(NULL),
m_has_subflow_parent(false), // 143919 MEM 2012-07-31
m_evtype(EV_NOTHING), // 144853 MEM 2012-09-27
m_isTestInherited(false),  // 144853 MEM 2012-09-27
m_ignore_notify(false) // 151429 MEM 2014-01-07 Some times we need to ignore the ClientMessage - USE WITH CAUTION!!
{
  //IdeConfigAccess * access = NULL;
  IdeFrame *frame = (IdeFrame*  )wxWindow::FindWindowById(IDE_IDEFRAME);
  /*if(frame)
  {
    access = frame->GetConfigAccess();
  }*/
  m_CommandProcessor = new IdeCommandProcessor(this);
}

BaseTestDocument::~BaseTestDocument()
{
  int max_sd = _setupArray.GetCount();
  for(int ii = 0; ii < max_sd; ++ii)
  {
    SetupListData* sd = (SetupListData*)_setupArray.Item(0); // don't have to advance the index as it smushes for us.
    _setupArray.RemoveAt(0); // don't have to advance the index as it smushes for us.

    if(sd)
    {
      delete sd;
    }
  }
  _setupArray.Empty();
  m_testGroup = NULL;

  if(m_CommandProcessor)
  {
    delete m_CommandProcessor;
    m_CommandProcessor = NULL;
  }
}

void BaseTestDocument::SetMenuStrings()
{
  UpdateTest();
}


void BaseTestDocument::UpdateBreakpointText()
{
// 145634 vsargsya 2013_11_07
	BaseTestEditorView * view = (BaseTestEditorView*)GetFirstView();
	if (view)
	{
		BaseTestWindow* twin = (BaseTestWindow*)view->GetWindow();
		twin->updateBreakpointText();
	}
}


// Register to the Flownode and Test combo
void BaseTestDocument::RegisterObjects()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
  {
    auto tobj = GetTest_no_sem();

    if(m_testGroup && WindowID != 0 && !m_testGroup->AmIRegistered())
    {
      m_testGroup->Register(WindowID);
    }
    if(tobj && WindowID != 0 && !tobj->AmIRegistered())
    {
      tobj->Register(WindowID);
  }
}
}

// 146032 MEM sets the base symbol to NULL - DON'T delete, DON'T unregister. our pointer is dead!
void BaseTestDocument::QuitObject()
{
  m_testGroup = NULL; // not delete, no unregister our base symbol is dead
}

// 146032 MEM returns true if its basesymbol is still valid
bool BaseTestDocument::ValidBaseSymbol(bool checkEmpty)
{
  if (checkEmpty && m_test_group_name.IsEmpty())
    return true;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
  {
    if(!m_test_group_name.IsEmpty())
    {
	  // 151941 MEM 2014-02-25 changed to compare the name AND the pointer.
	  BaseSymbol * bs = TR_FindSymbol( m_test_group_name.c_str() );
      return ( bs != NULL && bs == m_testGroup );
    }
  }
  return false; // we should only be calling this from the client message processing so, I assume that we have the semaphore.
}

void BaseTestDocument::UnregisterObjects()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
  {
    auto tobj = GetTest_no_sem();

    if(m_testGroup && WindowID != 0 && m_testGroup->AmIRegistered())
    {
      m_testGroup->UnRegister(WindowID);
    }
    if(tobj && WindowID != 0 && tobj->AmIRegistered())
    {
      tobj->UnRegister(WindowID);
    }
  }
}

EVO_FlowNode * BaseTestDocument::GetFlowNode_sem()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_testGroup && UnisonCanAccessSharedMemory() && tryShmLock) // can be READY or BREAK
  {
    return GetFlowNode_no_sem();
  }
   return NULL;
}
EVO_FlowNode * BaseTestDocument::GetFlowNode_no_sem()
{
  if(m_testGroup)
   {
     return m_testGroup->GetFirstFlowNode();
   }
   return NULL;
}

// 143919 2012-07-31 MEM moved here b/c it was too much to be in header
void BaseTestDocument::SetTestGroup(EVO_SharedFlowNode*fn)
{
  bool isReload = (m_testGroup == fn);
  m_testGroup = fn;

  // 143919 2012-07-31 MEM Orphaned tests cannot be executed
  m_has_subflow_parent = m_testGroup && m_testGroup->GetSharedSubFlowParent() != NULL;

  m_tobj = GetTest_no_sem();
  doSetTestGroup(isReload);
}


PrivacyWrapper<EVO_Test> BaseTestDocument::GetTest_sem()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_testGroup && UnisonCanAccessSharedMemory() && tryShmLock) // can be READY or BREAK
  {
    return GetTest_no_sem();
  }
  return NULL;
}

PrivacyWrapper<EVO_Test> BaseTestDocument::GetTest_no_sem()
{
  if(m_testGroup)
  {
    return PrivacyWrapper<EVO_Test>(static_cast<EVO_Test*>(m_testGroup->GetExecuteObj()));
  }
  return NULL;
}


// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
    not be empty), and calls SaveObject. If SaveObject returns true, the
    document is set to unmodified; otherwise, an error message box is
    displayed.
*/
bool BaseTestDocument::OnSaveDocument( const wxString& ) // filename
{
  // doesnt need to implement save
  return(true);
}



// 143919 MEM 2012-08-08 If this is a top level TestGroup/ConcurrentTestGroup, then we do not allow
                             // them to execute.
bool BaseTestDocument::HasSubFlowParent()
{
  return m_has_subflow_parent; // orphaned test objects don't have a subflow parent.
}


/** enhancement to the exDocView system, this method is used
		to seek a specific type of view in a multiview system. The typical
		document often has only one view, where this service supports
		a number of views, and this will find a view by view type name
		@param viewname view type name wanted
		@return returns the view pointer requested or NULL if not found.
*/
ewView *BaseTestDocument::GetTestView(const wxString &viewname )
{
	const wxList::iterator end = m_documentViews.end();
	for( wxList::iterator ii = m_documentViews.begin(); ii != end; ++ii )
	{
		ewView *view = (ewView *)*ii;
		//   if (view) wxLogMessage(wxT("IdeDebugDocument view = %s"), view->GetViewName().c_str() );
		if(view &&  viewname.Cmp(view->GetViewName()) == 0 )
			return(view);
	}
	return(NULL);
}

/**   You may need to override this if your document view maintains
			its own record of being modified (for example if using wxTextWindow
			to view and edit the document).
			@return  true if the document has been modified since the
			last save, false otherwise.
*/
bool BaseTestDocument::IsModified(void) const
{
	// object are fuuny about modified, they only need
	// to note this for undo...
	return(false);
}

/** You may need to override this if your document view maintains its
		own record of being modified (for example if using wxTextWindow to
		view and edit the document).
		@param mod  Call with true to mark the document as modified
		since the last save, false otherwise.
*/
void BaseTestDocument::Modify(bool mod)
{
	ewDocument::Modify(mod);
	/// @bug what to do about this! the STC has no DiscardEdits type function - do we care?
}


/// The display has (true) or has not (false) been modified since it's last redraw
void BaseTestDocument::DisplayModify(bool mod)
{
  m_display_modified = mod;
}


bool BaseTestDocument::IsDisplayModified() const
{
  return(m_display_modified);
}


int BaseTestDocument::GetNumOfSetupObjects(setup_object_type which)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
  {
    auto tobj = GetTest_no_sem();
    evt_object_type objType = SetupListData::ConvertSetupType(which);
    if( tobj && objType != -1)
    {
      return(tobj->GetNumOfSetupObjects(objType));
    }
  }
  return 0;
}

BaseSymbol * BaseTestDocument::GetSetupObject(setup_object_type which, int where )
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
  {
    auto tobj = GetTest_no_sem();
    evt_object_type objType = SetupListData::ConvertSetupType(which);
    if( tobj && objType != -1 )
    {
      return tobj->GetSetupObject (objType, where );
    }
  }
  return NULL;
}

bool BaseTestDocument::GlobalResultIsValid()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
  {
    auto tobj = GetTest_no_sem();
    if( tobj )
    {
      return tobj->GlobalResultIsValid();
    }
  }
  return false;
}

Expr* BaseTestDocument::GetGlobalResultExpr()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
  {
    auto tobj = GetTest_no_sem();
    if( tobj )
    {
      return tobj->GetGlobalResultExpr();
    }
  }
  return NULL;

}


//***********************************************************************************************************
//***********************************************************************************************************
//
//                                         BaseTestEditorView
//
//***********************************************************************************************************
//***********************************************************************************************************
IMPLEMENT_ABSTRACT_CLASS(BaseTestEditorView, ewView)


BaseTestEditorView::BaseTestEditorView(): ewView(),
m_parent(NULL),
m_panel(NULL), 
cachePrivacy(stgcore::Privacy::Public)
{
}

BaseTestEditorView::~BaseTestEditorView()
{
}

BaseSymbol * BaseTestEditorView::GetBaseSymbol()
{
  BaseTestDocument * tdoc = (BaseTestDocument*)GetDocument();
  return(tdoc != NULL)? tdoc->GetTestGroup(): NULL;
}


///< for aui gui changes
void BaseTestEditorView::ChangeAuiTitle( const wxString &str )
{
  // lookup just wtf this things is...
  wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
  if(ctrl && GetWindow() != NULL )
  {
    int page = ctrl->GetPageIndex(m_panel);
    if( page >= 0 )
    {
      ctrl->SetPageText ( page, str);
    }
  }
}

void BaseTestEditorView::ChangeAuiBitmap( ewViewIcons WXUNUSED(whichicon) )  ///< for aui gui changes
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
  if(ctrl && GetWindow() != NULL )
  {
    int page = ctrl->GetPageIndex(m_panel);
    if( page >= 0 )
    {
      BaseTestDocument * tdoc = (BaseTestDocument*)GetDocument();

      int icon = !UnisonCanExecGhost() ? GetLockedIcon() : GetIcon();
      //  wxLogMessage(wxT("changing icon to: %s"), icon == MINI_LOCKED_TEST ? "MINI_LOCKED_TEST" : "MINI_TEST");
      wxBitmap m_bitmap = wxBitmap( mini2xpm(icon) ); // tab_object_xpm ); break;
      if( !m_bitmap.IsOk() )
      {
        m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
      }
      ctrl->SetPageBitmap  ( page, m_bitmap );
    }
  }
}

/** Implements closing behaviour. The default implementation calls
    ewDocument::Close to close the associated document. Does not delete
    the view. The application may wish to do some cleaning up operations
    in this function, if a call to ewDocument::Close succeeded. For
    example, if your views all share the same window, you need to
    disassociate the window from the view and perhaps clear the window.
    If deleteWindow is true, delete the frame associated with the view.
*/
bool BaseTestEditorView::OnClose(bool deleteWindow )
{
  if(!GetDocument()->Close())
    return(false);

  Activate(false);

  BaseTestDocument * doc = (BaseTestDocument*)GetDocument();
  doc->UnregisterObjects();

  if(deleteWindow)
  {
    // tell the aui to remove the page this view occupies
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
    if(ctrl && GetWindow() != NULL)
    {
      int page = ctrl->GetPageIndex(m_panel);
      if( page >= 0 )
      {
        ctrl->DeletePage(page);
        SetWindow(NULL);
        return(true);
      }
    }
    //     delete m_parent;
    //     return true;
  }
  return(true);
}
//***********************************************************************************************************
//***********************************************************************************************************
//
//                                         BaseTestWindow
//
//***********************************************************************************************************
//***********************************************************************************************************
//
//  @warn REQUIRED to establish the focus control
IMPLEMENT_CLASS( BaseTestWindow, UnisonPanel)

BEGIN_EVENT_TABLE ( BaseTestWindow, UnisonPanel )
END_EVENT_TABLE ()

BaseTestWindow::BaseTestWindow(ewView *vv, wxWindow *parentTab, const wxPoint& pos, const wxSize& size, signed int, const wxString& name)
: UnisonPanel (vv, parentTab, wxID_ANY, pos, size, wxTAB_TRAVERSAL | wxNO_BORDER, name),
// 145634 vsargsya 2013_11_07
m_dashboard(NULL),
m_setup_sheet(NULL),
m_port_sheet(NULL),
m_double_click(500),
m_imageList(NULL),
m_current_icon(RESULT_EXPR_NULL),
m_oldSize(-1, -1),
// when we get the settings/preferences ironed out, these may go away
m_setup_expanded(true),
// 145634 vsargsya 2013_11_07
m_block_height(0.15),
m_port_height(0.85)
{
}

BaseTestWindow::~BaseTestWindow()
{
  if(m_imageList)
  {
    delete m_imageList;
    m_imageList = NULL;
  }
}

// 145634 vsargsya 2013_11_07
void BaseTestWindow::updateBreakpointText()
{
	m_dashboard->updateBreakpointText();
}


BaseTestDocument *BaseTestWindow::GetDocument()
{
  ewView * view = GetView();
  if(view)
  {
    return (BaseTestDocument *)view->GetDocument();
  }
  return NULL;
}

void BaseTestWindow::IgnoreRightClick(wxMouseEvent& event)
{
  if(event.ButtonDown(wxMOUSE_BTN_RIGHT))
  {
    event.Skip(false);
    event.StopPropagation();
  }
}

// temporarily turning off the default context menu since this behavior is not yet defined.
void BaseTestWindow::disableRightClick(wxWindow * control)
{
  if(control)
  {
    control->Connect(control->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler( BaseTestWindow::IgnoreRightClick), NULL, this);
  }
}

// update the visualization of the set up objects
void BaseTestWindow::rebuildSetup()
{
  ewView *viewx = GetView();
  if(viewx)  // make it wake up and smell the context change?
  {
    BaseTestDocument *tdoc = (BaseTestDocument *)viewx->GetDocument();
    if(tdoc)
// 145634 vsargsya 2013_11_07
		{
			BaseSetupSheetTable *setupTable = (BaseSetupSheetTable*)tdoc->GetSetupTable();
			setupTable->Rebuild();

			if (m_setup_sheet)
				m_setup_sheet->Refresh();
		}
	}
}

// update the visualization of the ports spreadsheet
void BaseTestWindow::rebuildPorts(bool redrawTable)
{
  ewView *viewx = GetView();
  if(viewx)  // make it wake up and smell the context change?
  {
    BaseTestDocument *tdoc = (BaseTestDocument *)viewx->GetDocument();
    if(tdoc && m_port_sheet)
    {
      PortTable *port_table = tdoc->GetPortTable();
      port_table->Rebuild();

      if(redrawTable) m_port_sheet->Refresh(); //ForceRefresh ();
    }
  }
}

void BaseTestWindow::refreshPorts(bool flushCache)
{
  ewView *viewx = GetView();
  if(viewx)  // make it wake up and smell the context change?
  {
    BaseTestDocument *tdoc = (BaseTestDocument *)viewx->GetDocument();
    if(tdoc && m_port_sheet)
    {
      if(flushCache && UnisonCanAccessSharedMemory())
      {
        // if we access to shared memory, then it is ok to rebuild
        // otherwise, use the stale data. GetAttr will return the insensitive default cell
        PortTable *port_table = tdoc->GetPortTable();
        port_table->FlushCache();
        port_table->makeAll();
      }
      m_port_sheet->Refresh();
    }
  }
}

/**
 * Protected with UnisonCanAccessSharedMemory
 *
 * @return an index for which bitmap to use for the global
 *         result button
 */
int BaseTestWindow::getGlobalResultIconIndex()
{
  int which = RESULT_EXPR_NOT_AVAIL;

  BaseTestEditorView *viewx = (BaseTestEditorView*)GetView();
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || !tryShmLock)
  {
    return(RESULT_EXPR_NOT_AVAIL);
  }

  if(viewx && viewx->GetDocument())
  { // make it wake up and smell the context change?

    which = RESULT_EXPR_NO_FLOW;
    BaseTestDocument *tdoc = (BaseTestDocument *)viewx->GetDocument();

    // in order to be active, it must have a flow node
    if(tdoc->GetTestGroup())
    {
      which = RESULT_EXPR_NULL;
      if(tdoc->UsesGlobalResult())
      {
        which = tdoc->GlobalResultIsValid()? RESULT_EXPR_ACTIVE : RESULT_EXPR_ERROR;
      }
    }
  }
  return(which);
}


bool BaseTestWindow::isActiveTest()
{
  IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  if(mainFrame == NULL ||  mainFrame->GetDocManager() == NULL)
  {
    return(false);
  }
  ewView * someView = GetView();
  if(someView == NULL || mainFrame->GetDocManager()->GetCurrentDocument() != someView->GetDocument())
  {
    return(false);
  }
  return(true);
}

// 145634 vsargsya 2013_11_07
void BaseTestWindow::updateDashboard()
{
	m_dashboard->updateEnableText();
	m_dashboard->updateMajorIdText();
	m_dashboard->updateBreakpointText();
	m_dashboard->updateResultText();
}

// 145634 vsargsya 2013_11_07
void BaseTestWindow::widgetHasContext(int widgetId)
{
	bool enableIt = false;
	BaseTestEditorView *view = (BaseTestEditorView *)GetView();
	wxWindow *win = FindWindowById(widgetId, this);
	if (win)
	{
		if (view && view->GetDocument())
		{
			BaseTestDocument *tdoc = (BaseTestDocument *)view->GetDocument();
			EVO_SharedFlowNode *sharedFlowNode =  tdoc->GetTestGroup();
			bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
			if (sharedFlowNode != NULL  && canAccessSharedMemory)
			{
				enableIt = true;
			}
		}
		win->Enable(enableIt);
	}
}
//***********************************************************************************************************
//***********************************************************************************************************
//
//                                         Port Interface Handling
//
//***********************************************************************************************************
//***********************************************************************************************************
PrivacyWrapper<EVO_Test> PortInterface::GetTest_sem()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
  {
    return  GetTest_no_sem();
  }
  return NULL;
}

PrivacyWrapper<EVO_Test> PortInterface::GetTest_no_sem()
{
  if(m_doc)
  {
    return m_doc->GetTest_no_sem();
  }
  return NULL;
}

//***********************************************************************************************************
//***********************************************************************************************************
//
//                                         Port Handling
//
//***********************************************************************************************************
//***********************************************************************************************************
const char * portHeadings[] = { "Port", "Count", "Port Expression", "Port Action", NULL};

PortTable::PortTable (BaseTestDocument * doc, PortInterface * interface, IdeConfigAccess * access )
: BaseTestCacheTable(doc, access), m_portInterface(interface)
{
  PortSheetAdapter *adapter = new PortSheetAdapter();
  adapter->SetSheetTable(this);
  SetSheetAdapter(adapter);

  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);
}

PortTable::~PortTable()
{
    if(m_portInterface)
    {
        delete m_portInterface;
        m_portInterface = NULL;
    }

    auto adapter = GetPortAdapter();
    if (adapter)
    {
        delete adapter;
        adapter = nullptr;
    }
}

void PortTable::ApplyColumnWidths()
{
  wxArrayInt userColWidths = GetUserColumnWidths();
  int last_recorded_col = userColWidths.GetCount();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if(sheet == NULL){
    return;
  }
  sheet->BeginBatch();
  int num_cols = GetNumberCols();
  int col = 0;

  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols && col < last_recorded_col; col++)
  {
    if(userColWidths[col] > -1)
    {
      sheet->SetColWidth(col, userColWidths[col]);
    }
    else
    {
      sheet->AutoSizeCol(col, false);
    }
  }

  // auto size what's left
  for( ; col < num_cols; col++)
  {
    sheet->AutoSizeCol(col, false);
  }

  sheet->EndBatch();
}


PrivacyWrapper<EVO_Test> PortTable::GetTest_no_sem()
{
  if(m_portInterface)
  {
    return(m_portInterface->GetTest_no_sem());
  }
  return(NULL);
}

PrivacyWrapper<EVO_Test> PortTable::GetTest_sem()
{
  if(m_portInterface)
  {
    return(m_portInterface->GetTest_sem());
  }
  return(NULL);
}

void PortTable::Rebuild(bool redrawTable)
{
  m_portInterface->IsPortsInherited(false);

  ApplyColumnWidths();
  FlushCache();

  UpdateSheetRowsCols(wxSHEET_UpdateAll);

  // keep this upt to date with any possible configuration changes
  freeDefaultCell(0);
  freeDefaultCell(1);

  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);

  if(redrawTable)
  {
    UnisonSheet * sheet = (UnisonSheet*)GetView();
    sheet->Refresh();
  }
}

void PortTable::FlushCache()
{
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(cacheTable)
  {
    cacheTable->Zap();
  }
}


int PortTable::GetNumberRows()
{
  if(m_portInterface && m_portInterface->GetTest_sem())
  {
    return(20);
  }
  return(0);
}

int PortTable::GetNumberCols()
{
  return(PORTCOL_LAST);
}

bool PortTable::DoAllPortsWarning( bool isInherited)
{
  if(!isInherited)
  {
    return false;
  }
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

  bool auto_make_local_check = frame->GetSettings()->GetBool("/TestEditor/MakeLocalAsk");
  if ( auto_make_local_check != false ) // we should do the dialog box
  {
    return false;
  }

  wxString message = wxT("This will make ALL of the port definitions local. Ok to continue?");
  int  answer = LtxDontAskDialog ( frame, wxT("Warning"), message ,wxT("/TestEditor/MakeLocalAsk") );
  if( answer != wxID_OK)
  {
    return true; // don't do it
  }
  return false; // all other cases ok
}


void PortTable::ClearPort( const wxSheetCoords& coords)
{
  UnisonSheet *sheet = (UnisonSheet *)GetView(); // get wxsheet we use ...
  PortInterface * pInterface = GetPortInterface();
  BaseTestDocument *tdoc = GetDocument();

  if(tdoc && pInterface && tdoc->GetType() != EV_CTESTGROUP)
  {
    // 144853 MEM 2012-09-27
    bool isInherited = pInterface->IsPortsInherited(true); //enable or disable
    if (DoAllPortsWarning(isInherited))
    {
      return; // don't do it
    }

  }

  if(tdoc && tdoc->GetCommandProcessor() )
  {
    tdoc->GetCommandProcessor()->Submit( new portClearCommand( tdoc, coords ) );
  }
  ResetString();
  if(sheet)
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}


void PortTable::SetValue( const wxSheetCoords& coords, const wxString& mystr)
{
  if(!DoAllPortsWarning(coords, PortTable::CELL_HAS_SIDE_EFFECTS))
  {
    UnisonSheet *sheet = (UnisonSheet *)GetView(); // get wxsheet we use ...

    BaseTestDocument *tdoc = GetDocument();
    if(tdoc && tdoc->GetCommandProcessor() )
    {
      tdoc->GetCommandProcessor()->Submit( new portEnterCommand( tdoc, coords, mystr ) );
    }
    ResetString();
    if(sheet)
      sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
  }
}

void PortTable::SetValue( const wxSheetBlock& block, const wxArrayString &mystr )
{
  BaseTestDocument *tdoc = GetDocument();
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( tdoc == NULL || !UnisonCanAccessSharedMemory() || !tryShmLock) // can be READY or BREAK
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if( frame )frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }

  SharedMemory::reverse_lock reverseShmLock;
  if(!DoAllPortsWarning(block, PortTable::CELL_HAS_SIDE_EFFECTS))
  {
    SharedMemory::lock shmLock;
    UnisonSheet *sheet = (UnisonSheet *)GetView(); // get wxsheet we use ...
    if(tdoc->GetCommandProcessor() )
    {
      tdoc->GetCommandProcessor()->Submit( new portEnterCommand( tdoc, block, mystr ) );
    }
    ResetString();
    if(sheet)
      sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
  }
}

bool PortTable::DoAllPortsWarning(const wxSheetCoords& coords, int side_effect)
{
  PortSheetAdapter * adapter = GetPortAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

  if( adapter && cacheTable && wxSheet::IsGridCell(coords) && frame)
  {
    bool auto_make_local_check = frame->GetSettings()->GetBool("/TestEditor/MakeLocalAsk");
    if ( auto_make_local_check != false ) // we should do the dialog box
    {
      return false;
    }

    int cache_row = 0, cache_col = 0;
    if( adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col) )
    {
      CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
      if( cell && cell->GetSpare1() & side_effect )
      {
        wxString message = wxT("This will make ALL of the port definitions local. Ok to continue?");

        int  answer = LtxDontAskDialog ( frame, wxT("Warning"), message ,wxT("/TestEditor/MakeLocalAsk") );
        if( answer != wxID_OK)
        {
          return true; // don't do it
        }
      }
    }
  }
  return false; // all other cases ok
}


bool PortTable::DoAllPortsWarning(const wxSheetBlock& selection, int side_effect)
{
  PortSheetAdapter * adapter = GetPortAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

  if( adapter && cacheTable  && frame)
  {
    bool auto_make_local_check = frame->GetSettings()->GetBool("/TestEditor/MakeLocalAsk");
    if ( auto_make_local_check != false ) // we should do the dialog box
    {
      return false;
    }

    for( int sel_row = selection.GetTop(); sel_row <= selection.GetBottom(); sel_row++ )
    {
      for( int sel_col = selection.GetLeft(); sel_col <= selection.GetRight(); sel_col++ )
      {
        wxSheetCoords coords( sel_row, sel_col);
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell && cell->GetSpare1() & side_effect )
          {
            wxString message = wxT("This will make ALL of the port definitions local. Ok to continue?");

            int  answer = LtxDontAskDialog ( frame, wxT("Warning"), message ,wxT("/TestEditor/MakeLocalAsk") );
            if( answer != wxID_OK)
            {
              return true; // don't do it
            }
            return false; // only show the dialog once
          }
        }
      }
    }
  }
  return false; // all other cases ok
}

void PortTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

// if this isn't the edit coordinates, then we want the cached data.
// if we're in the cell under edit, then we want the saved formula string
wxString PortTable::GetString(const wxSheetCoords &coords )
{
  if(m_formula_string.IsEmpty() || !IsEditMode(coords))
  {
    SheetAdapterWx * adapter = GetSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();
    wxString buffer = wxEmptyString;

    if(cacheTable && (wxSheet::IsGridCell(coords) || wxSheet::IsColLabelCell(coords)))
    {
      int cache_row = coords.GetRow();
      int cache_col = coords.GetCol();

      if(adapter)
      {
        cache_row = adapter->SSRowToCache(coords.GetRow());
        cache_col = adapter->SSColToCache(coords.GetCol());
      }

      CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return(buffer);
  }
  return(m_formula_string);
}

/// So, we have to save the temp string in our formula buffer as we don't
// send it to the object until there is an actual enter
void PortTable::SetString(const wxSheetCoords &coords, const wxString& buffer)
{
  m_formula_string = buffer;
  SetEditMode(coords);
}


wxString PortTable::GetValue( const wxSheetCoords& coords )
{
  SheetAdapterWx * adapter = GetSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  ev_ExprDisplayMode  mode = getDisplayMode();

  wxSheet * sheet = GetView();

  // if we are in edit mode and this is the cell that is edit mode, then return the string
  if(IsEditMode(coords))
    return(GetString(coords));

  // MEM 2009-03-17 Fixed the logic here
  if(cacheTable && (wxSheet::IsGridCell(coords) || wxSheet::IsColLabelCell(coords)))
  {
    int cache_row = coords.GetRow();
    int cache_col = coords.GetCol();

    if(adapter)
    {
      cache_row = adapter->SSRowToCache(coords.GetRow());
      cache_col = adapter->SSColToCache(coords.GetCol());
    }

    CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
    if(cell == NULL && UnisonCanAccessSharedMemory())
    {
      // wxLogMessage(wxT("PortTable::GetValue calling makeCell"));

      // make cell is expected to work with the adapter, so send in the unconverted coordinates.
      makeCell(coords.GetRow(), coords.GetCol() );
      cell = cacheTable->GetCell( cache_row, cache_col );
    }

    if(InCopyMode())
    {
      mode = ev_ShowExpr; // override this
    }
    if(cell)
    {
      return(wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
    }
  }
  return("");
}

wxSheetCellAttr PortTable::GetAttr( const wxSheetCoords& coords,wxSheetAttr_Type kind )
{
  PortSheetAdapter * adapter =  GetPortAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  if(cacheTable && wxSheet::IsGridCell(coords))
  {
    int cache_row = coords.GetRow();
    int cache_col = coords.GetCol();

    if(adapter)
    {
      cache_row = adapter->SSRowToCache(coords.GetRow());
      cache_col = adapter->SSColToCache(coords.GetCol());
    }

    CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
    if(cell == NULL && UnisonCanAccessSharedMemory())
    {
      //wxLogMessage(wxT("PortTable::GetAttr calling makeCell"));

      // make cell is expected to work with the adapter, so send in the unconverted coordinates.
      makeCell(coords.GetRow(), coords.GetCol() );
      cell = cacheTable->GetCell( cache_row, cache_col );
    }

    if(cell) // is this needed? && UnisonCanAccessSharedMemory())
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if(techHandler)
      {
        wxSheetCellAttr attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
    else {
      CacheCellWx * defaultCell = getDefaultCell(false); // this this needed? !UnisonCanAccessSharedMemory());
      if(defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
      {
        wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
  }
  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
  return(attr);
}


CacheCellWx * PortTable::getDefaultCell(bool useInsensitiveDefault)
{
  if(!useInsensitiveDefault) return(m_default_cell);
  return(m_insensitive_default_cell);
}
void PortTable::freeDefaultCell(int which )
{
  if(which == 1 && m_insensitive_default_cell != NULL)
  {
    delete m_insensitive_default_cell;
    m_insensitive_default_cell = NULL;
  }
  else if(which == 0 && m_default_cell != NULL)
  {
    delete m_default_cell;
    m_default_cell = NULL;
  }
}

CacheCellWx * PortTable::makeDefaultCell(int which )
{
  wxSheetCellBuilder builder(GetConfigAccess());
  int testCellAttribute = BaseTestCacheTable::NO_CELL; // start with no

  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("string")));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("string")));
  builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));  // 22 GREY
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN));
  builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));

  if(which == 1)
  {
    // doing the insensitive default cell
    testCellAttribute |= BaseTestCacheTable::BLOCK_DISABLED;
    builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INSENSITIVE_FONT_COLOR));
  }

  builder.SetAttribute(ATTR_SPARE_1, new IntAData(testCellAttribute));

  CacheCellWx * cell = builder.MakeCacheCell();
  return(cell);
}

void PortTable::makeAll()
{
  int num_rows = GetNumberRows();
  int num_cols = GetNumberCols();

  for(int ss_row = -1; ss_row < num_rows; ss_row++)
  {
    for(int ss_col = 0; ss_col < num_cols; ss_col++)
    {
      makeCell(ss_row, ss_col);
    }
  }
}

void PortTable::makeCell( int grid_row, int grid_col )
{
  wxSheetCellBuilder builder(GetConfigAccess());
  PortSheetAdapter *adapter = GetPortAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  PortInterface * pInterface = GetPortInterface();
  unsigned int testCellAttribute = PortTable::NO_ATTRIBUTES; // start with no


  const char ** bitmap = NULL;
  bool isInherited = false;       // do we make the cell green?    144853  MEM 2012-09-27

  if(adapter == NULL || cacheTable == NULL || pInterface == NULL){
    return ;
  }

  int cache_row = adapter->SSRowToCache(grid_row);
  int cache_col = adapter->SSColToCache(grid_col);
  int obj_row = adapter->CacheRowToObj(cache_row);

  if(cache_col < 0 || cache_row < 0)
  {
    return;
  }
  // NOTE: This sheet is visible even when there is no test object loaded.
  if( !UnisonCanAccessSharedMemory() || m_portInterface == NULL)
  {
    return;
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock ) // is the semaphore avaliable?)
  {
    static char buf[1024];
    Expr *expr_ptr= NULL;
    auto tobj = m_portInterface->GetTest_no_sem();
    bool isPortsInherited = pInterface->IsPortsInherited(false); // might as well be updated since we already of the semaphore

    if(isPortsInherited)
    {
      testCellAttribute |= PortTable::HAS_SIDE_EFFECTS;
    }

    if( tobj != NULL)
    {
      builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
      builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
      builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN));

      // Set the default settings for the cell. If we actually find something later,
      // we'll override these w/ appropriate values.
      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
      builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));

      // if this is the zeroth row, then we'll show the headings
      if(cache_row == 0)
      {
        if(cache_col < sizeof(portHeadings)/sizeof(const char*))
        {
          builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(portHeadings[cache_col])));
          builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(portHeadings[cache_col])));
        }
      }
      else
      {
        if(cache_col < PORTCOL_EXPR)
        {
          builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
          builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));  // 22 GREY

            int port = m_portInterface->GetExitedPort(getSiteNumber());
            if( cache_col == 0 && obj_row == port )
            {
              builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_PORT_SELECT_COLOR));  // 21 GoldenRod
            }
          }

        // now get the strings and  any expression settings
        switch( cache_col )
        {
          case PORTCOL_NUMBER:
            {
              sprintf(buf, "%d", grid_row);
              builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buf)));
              builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData( SHStrDup(buf)));
            }
            break;
          case PORTCOL_COUNT:
            {
              int val1 =  m_portInterface->GetPortStat(obj_row, getSiteNumber());
              if( val1 < 0 ) val1 = 0;
              sprintf(buf, "%d", val1 );
              builder.SetAttribute(ATTR_CMD_STRING, new StringAData( SHStrDup(buf)));
              builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData( SHStrDup(buf)));
            }
            break;
          case PORTCOL_EXPR:
            {
              builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
              builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));
              builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));

              expr_ptr =  m_portInterface->GetPortPtr(obj_row);
              if( expr_ptr != NULL)
              {
                builder.FishExpr(expr_ptr, expr_ptr->GetExprType(), getDisplayMode(), getSiteNumber());
                int exists = 0;
                builder.GetBoolAttribute(ATTR_EXPR_EXISTS, &exists);
                if(exists != 0)
                {
                  int fund_type = -1;
                  builder.GetIntAttribute(ATTR_EXPR_FUND, &fund_type);
                  bitmap = LTXGetExprBitmapData((ExprFundementalType)fund_type);
                }
                isInherited = !(expr_ptr->IsValueLocal());
              }
              else if(isPortsInherited) // if this is empty and ports are inherited then cell has side effects
              {
                testCellAttribute |= PortTable::CELL_HAS_SIDE_EFFECTS;
              }
            }
            break;
          case PORTCOL_ACTION:
            {
              builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
              builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));
              builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));

              expr_ptr = m_portInterface->GetPortActionPtr(obj_row);
              if( expr_ptr != NULL)
              {
                builder.FishExpr(expr_ptr, expr_ptr->GetExprType(), getDisplayMode(), getSiteNumber());
                int exists = 0;
                builder.GetBoolAttribute(ATTR_EXPR_EXISTS, &exists);
                isInherited = !(expr_ptr->IsValueLocal());

                if(exists != 0)
                {
                  int fund_type = -1;
                  builder.GetIntAttribute(ATTR_EXPR_FUND, &fund_type);
                  bitmap = LTXGetExprBitmapData((ExprFundementalType)fund_type);
                }
              }
              else if(isPortsInherited) // if this is empty and ports are inherited then cell has side effects
              {
                testCellAttribute |= PortTable::CELL_HAS_SIDE_EFFECTS;
              }
            }
            break;
        }
      }


      // 144853 2012-09-27
      if(isInherited)
      {
        builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INHERITED_COLOR));	// Green
      }

      builder.SetAttribute(ATTR_SPARE_1, new IntAData(testCellAttribute));

      CacheCellWx * cell = builder.MakeCacheCell();
      if( cell )
      {
        cacheTable->SetCell(cell,  cache_row, cache_col);

        if(bitmap != NULL)
        {
          SheetTechCell * sheetTech = cell->GetSheetTechHandler();
          if(sheetTech == NULL){
            return; /*we're done here*/
          }

          wxSheetCellAttr * attr = sheetTech->FetchCellAttrPointer();
          if(attr == NULL || !attr->HasRenderer()){
            return; /*we're done here*/
          }

          LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
          if(renderer)
          {
            renderer->set_bitmap(bitmap);
            renderer->set_offset(20);
            attr->SetRenderer( renderer);
          }
        }
      }
    }
  }
}


int PortSheetAdapter::SSRowToCache(int ss_row)
{
  return(ss_row +1);
}
int PortSheetAdapter::SSColToCache(int ss_col)
{
  return(ss_col);
}
int PortSheetAdapter::CacheRowToObj(int cache_row)
{
  // if less than zero, then this is the heading row
  return(cache_row-1);
}

int PortSheetAdapter::CacheColToObj(int cache_col)
{
  return(cache_col);
}


/****************************************************************************************************************
*            																	P O R T   S H E E T
****************************************************************************************************************/

BEGIN_EVENT_TABLE ( PortSheet, UnisonSheet )
EVT_MENU_RANGE (IDE_PORT_FIRST, IDE_PORT_LAST, PortSheet::OnCommand )
EVT_MENU_RANGE(   CUT_MENU_ID, PASTE_MENU_ID, PortSheet::OnCommand)
EVT_MENU_RANGE(   UNDO_MENU_ID, REDO_MENU_ID, PortSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN( -1, PortSheet::OnCellRightDown )
END_EVENT_TABLE ()


IMPLEMENT_CLASS( PortSheet, UnisonSheet )
PortSheet::PortSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
                      const wxSize& size,signed int style,const wxString& name )
: UnisonSheet( parent,id,pos, size, style, name )
{
}
PortSheet::~PortSheet()
{
}

#if 0 /// CCTEST  PortSheet::GetTestWindow is commented out b/c I don't think any one uses it
/// convenience function to get this sheet's TestWindow.
BaseTestWindow * PortSheet::GetTestWindow()
{
  UnisonBarPanel * barPanel = (UnisonBarPanel *)GetParent()->GetParent();
  return(BaseTestWindow*)barPanel->GetParentBarManager()->GetParent();
}
#endif

void PortSheet::OnCellRightDown( wxSheetEvent& ev )
{
  wxPoint point = ev.GetPosition();
  // If from keyboard
  if(point.x == -1 && point.y == -1) {
    wxSize size = GetSize();
    point.x = size.x / 2;
    point.y = size.y / 2;
  }
  else {
    point = ScreenToClient(point);
  }

  if(UnisonCompileInProcess())
  {
    UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
    return;
  }

  ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}

void PortSheet::OnCommand ( wxCommandEvent& event)
{
  wxString objname;
  signed int item = -1;

  PortTable* ltxTable = (PortTable*)GetTable();
  if(ltxTable == NULL){
    return;
  }

  PortInterface * portInterface = ltxTable->GetPortInterface();
  if(portInterface == NULL){
    return;
  }

  if(m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }
  if( !UnisonCanAccessSharedMemory() )
  {
    return;
  }
  PortSheetAdapter * adapter = ltxTable->GetPortAdapter();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();

  if(cacheTable && IsGridCell(m_context_coords))
  {
    int cache_row = m_context_coords.GetRow();
    int cache_col = m_context_coords.GetCol();

    int obj_row = cache_row;

    if(adapter)
    {
      cache_row = adapter->SSRowToCache(m_context_coords.GetRow());
      cache_col = adapter->SSColToCache(m_context_coords.GetCol());

      obj_row = adapter->CacheRowToObj(cache_row);
    }

    CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
    if(cell == NULL){
      return;
    }

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(tryShmLock ) // is the semaphore avaliable?)
    {
      switch( event.GetId() )
      {
        case IDE_PORT_EXPR:
          {
            Expr * ee = portInterface->GetPortPtr(obj_row);
            ExamineExpr(ee);
          }
          break;
        case IDE_PORT_DEF_MAKE_LOCAL:
          {
            if(!ltxTable->DoAllPortsWarning(portInterface->IsPortsInherited(false)) &&  UnisonCanExecGhost() )
            {
              portInterface->MakePortDefinitionLocal();
            }
          }
          break;
        case IDE_PORT_CLEAR:

          ltxTable->ClearPort(m_context_coords);
          break;

        case IDE_PORT_PASS:
          ltxTable->SetValue(m_context_coords,".Result = TM_RESULT:TM_PASS");
          break;
        case IDE_PORT_FAIL:
          ltxTable->SetValue(m_context_coords,".Result = TM_RESULT:TM_FAIL");
          break;
        case CUT_MENU_ID:
        case IDE_PORT_CUT:
          if(UnisonCanExecGhost())  // must be READY
          {
            CutCells();
          }
          break;

        case UNDO_MENU_ID:
        {
          BaseTestDocument *tdoc = portInterface->GetTestDocument();
          if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetTest_no_sem() )
          {
            tdoc->GetCommandProcessor()->Undo( );
          }
        }
        break;
        case REDO_MENU_ID:
          {
            BaseTestDocument *tdoc = portInterface->GetTestDocument();
            if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetTest_no_sem() )
            {
              tdoc->GetCommandProcessor()->Redo( );
            }
          }
        break;

        case IDE_PORT_COPY:
        case COPY_PRIMARY_MENU_ID:
          CopyCells();
          break;
        case IDE_PORT_PASTE:
        case PASTE_MENU_ID:
          if(UnisonCanExecGhost()) // must be READY
          {
            PasteCells();
          }
          break;

        default:
          break;
      }
    }
  }
  event.Skip(false);
}

void PortSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  PortTable* ltxTable = (PortTable*)GetTable();
  if(ltxTable == NULL || eventWindow == NULL ){
    return;
  }

  PortInterface * pInterface = ltxTable->GetPortInterface();

  SheetAdapterWx * adapter = ltxTable->GetSheetAdapter();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  BaseTestDocument * base_doc = ltxTable->GetDocument();

  int cache_row = coords.GetRow();
  int cache_col = coords.GetCol();

  if(adapter)
  {
    cache_row = adapter->SSRowToCache(coords.GetRow());
    cache_col = adapter->SSColToCache(coords.GetCol());
  }

  CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
  if(cell == NULL){
    return;
  }
  // set up the sheet context prior to causing the menu event
  m_context_point = pos; // point where the context menu was popped.
  m_context_coords = coords; // coords where the context menu was popped.

  bool isSelecting = AdjustRightMouseSelection(m_context_coords);

  if(coords.GetCol() > PORTCOL_COUNT)
  {
    // set up the sheet context prior to causing the menu event
    if(cell->FetchCellCacheType() == WX_EXPR_CELL)
    {
      ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
      wxMenu menu;
      menu.SetTitle (_T("Port Operations"));
      // find must be of enum type
      wxMenuItem* item = menu.Append( IDE_PORT_EXPR, _T("Expr..."));
      menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting && exprCell->FetchCellExprExists() );

      menu.AppendSeparator();

      // 144853 MEM 2012-09-27 -- menu isn't on the concurrent test
      if(base_doc && pInterface && base_doc->GetType() != EV_CTESTGROUP)
      {
        // 144853 MEM 2012-09-27
        bool canMakeLocal = pInterface->IsPortsInherited(true); //enable or disable
        item = menu.Append( IDE_PORT_DEF_MAKE_LOCAL, _T("Make Port Definitions Local"));
        menu.Enable(item->GetId(), canMakeLocal && canAccessSharedMemory);
        menu.AppendSeparator();
      }

      item = menu.Append( IDE_PORT_PASS, _T("Make PASS Port Expr"));
      menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting && coords.GetCol()== PORTCOL_EXPR);

      item = menu.Append( IDE_PORT_FAIL, _T("Make FAIL Port Expr"));
      menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting && coords.GetCol()== PORTCOL_EXPR);

      menu.AppendSeparator();
      if(coords.GetCol() == PORTCOL_EXPR)
      {
        item = menu.Append( IDE_PORT_CLEAR, _T("Delete Port Expression"));
      }
      else
      {
        item = menu.Append( IDE_PORT_CLEAR, _T("Delete Port Action"));
      }
      menu.Enable(item->GetId(), canAccessSharedMemory && exprCell->FetchCellExprExists());
      menu.AppendSeparator();
      // to cut or copy, you must have something there.
      item = menu.Append( IDE_PORT_CUT, _T("Cut"));
      menu.Enable(item->GetId(), canAccessSharedMemory && exprCell->FetchCellExprExists());
      item = menu.Append( IDE_PORT_COPY, _T("Copy"));
      menu.Enable(item->GetId(), canAccessSharedMemory && exprCell->FetchCellExprExists());
      item = menu.Append( IDE_PORT_PASTE, _T("Paste"));
      menu.Enable(item->GetId(), canAccessSharedMemory && wxTheClipboard->IsSupported( wxDF_TEXT ));

      eventWindow->PopupMenu(&menu, pos.x, pos.y);
    }
  }
  m_context_point = wxPoint(-1,-1); // point where the context menu was popped.
  m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord); // coords where the context menu was popped.
}

void PortSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
  if(!HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    event.Skip(true);
    return;
  }
  if(UnisonCompileInProcess())
  {
    UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
    return;
  }

  PortTable* ltxTable = (PortTable*)GetTable();
  if(ltxTable == NULL){
    return;
  }
  PortInterface* portInterface = ltxTable->GetPortInterface();
  if(portInterface == NULL){
    return;
  }

  // get the cell and see what's in it
  SheetAdapterWx * adapter = ltxTable->GetSheetAdapter();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();

  int cache_row = event.GetRow();
  int cache_col = event.GetCol();

  if(adapter)
  {
    cache_row = adapter->SSRowToCache(event.GetRow());
    cache_col = adapter->SSColToCache(event.GetCol());
  }

  CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
  if(cell == NULL){
    return;
  }

  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }

  // now, figure out what's in the cell to look at
  const char * cell_value = cell->FetchCellString(ev_ShowValue);
  const char * cell_expr = cell->FetchCellString(ev_ShowExpr);

  // if boolean expression then check the string and toggle if no user setting
  ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
  if(cell->FetchCellCacheType() == WX_EXPR_CELL
     && exprCell->FetchCellExprFund() == EXPR_BOOLEAN)
  {
    const char * expr_str = (cell_expr && *cell_expr) ? cell_expr : cell_value;

    if( expr_str && *expr_str )
    {
      if( strcasecmp(expr_str, "TRUE") == 0 )
      {
        ltxTable->SetValue(event.GetCoords(),"FALSE");
      }
      else if( strcasecmp(expr_str, "FALSE") == 0 )
      {
        ltxTable->SetValue(event.GetCoords(),"TRUE");
      }
      else
      {
        IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
        if(frame)frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that have user changes."));
      }
    }
  }
}






//  TestDocument *m_doc;        // document it resides in
//  wxSheetCoords m_coords;     // unconverted cell coordinates
//  wxString m_newname;         // name of entered cell text
//  wxString m_oldname;         // save old cell text

portEnterCommand::portEnterCommand(BaseTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname )
: ewCommand( true, "Edit Text" ),
m_multicellEnter(false),
m_doc(ddoc),
m_coords(coords),
m_selection(),
m_newname_array(),
m_oldname_array(),
m_newname(objname),
m_oldname()
{
}


portEnterCommand::portEnterCommand(BaseTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname )
: ewCommand( true, "Edit Text" ),
m_multicellEnter(true),
m_doc(ddoc),
m_coords(),
m_selection(selection),
m_newname_array(objname),
m_oldname_array(),
m_newname(),
m_oldname()
{
}

portEnterCommand::~portEnterCommand()
{
}

PortTable *  portEnterCommand::getPortTable()
{
  if(m_doc == NULL){
    return(NULL);
  }
  return(m_doc->GetPortTable());
}

/// return NULL if error, "" if blank, and expression display string
const char * portEnterCommand::getObjectText(const wxSheetCoords& coords)
{
  PortTable * portTable = getPortTable();
  if(portTable == NULL){
    return(NULL);
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?)
  {
    auto tobj = m_doc->GetTest_no_sem();
    if( tobj == NULL) {
    return(NULL);
  }

  PortSheetAdapter *adapter = portTable->GetPortAdapter();
  CacheTableWx * cacheTable = portTable->GetCacheTablePtr();

  if( cacheTable && wxSheet::IsGridCell(coords) )
  {
    int cache_row = coords.GetRow();
    //int cache_col = coords.GetCol();
    int obj_row = cache_row;
    //int obj_col = cache_col;

    if(adapter)
    {
      cache_row = adapter->SSRowToCache(coords.GetRow());
      //cache_col = adapter->SSColToCache(coords.GetCol());
      obj_row = adapter->CacheRowToObj(cache_row);
      //obj_col = adapter->CacheColToObj(cache_col);
    }

      Expr * expr_ptr = tobj->GetPortPtr(obj_row);
      if(expr_ptr)
      {
        return(expr_ptr->DisplayCell(ev_ShowExpr));
      }
    }
  }
  return(wxEmptyString);
}

bool portEnterCommand::setObjectText(const wxSheetCoords& coords, wxString& value)
{
  bool rtval = false;
  PortTable * portTable = getPortTable();
  if(portTable == NULL){
    return(rtval);
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?)
  {
    auto tobj = m_doc->GetTest_no_sem();
    if( tobj == NULL) {
      return(rtval);
    }


  PortSheetAdapter *adapter = portTable->GetPortAdapter();
  CacheTableWx * cacheTable = portTable->GetCacheTablePtr();

  if( cacheTable && wxSheet::IsGridCell(coords) )
  {
    int cache_row = coords.GetRow();
    int cache_col = coords.GetCol();
    int obj_row = cache_row;
    int obj_col = cache_col;

    if(adapter)
    {
      cache_row = adapter->SSRowToCache(coords.GetRow());
      cache_col = adapter->SSColToCache(coords.GetCol());
      obj_row = adapter->CacheRowToObj(cache_row);
      obj_col = adapter->CacheColToObj(cache_col);
    }


    if( obj_col == PORTCOL_EXPR )
    {
#if 0  // commented out for UTGI
      if( value.IsNull() || value.IsEmpty())
      {
          tobj->ClearPortPtr( obj_row );
        rtval = true;
      }
      else
#endif
      {
        Expr * expr_ptr = tobj->GetPortPtr( obj_row );
        if( expr_ptr == NULL && !value.IsEmpty()) // don't create an expression if the string is empty
        {
            expr_ptr = tobj->AllocPort( obj_row );
        }
        if( expr_ptr != NULL )
        {
          expr_ptr->Change ( value.c_str() ? value.c_str() : "" );
          rtval = true;
        }
      }
    }
    else if(obj_col == PORTCOL_ACTION)
    {
 #if 0  // commented out for UTGI
      if( value.IsNull() || value.IsEmpty())
      {
          tobj->ClearPortActionPtr( obj_row );
        rtval = true;
      }
      else
#endif
      {
        Expr * expr_ptr = tobj->GetPortActionPtr( obj_row );
        if( expr_ptr == NULL && !value.IsEmpty()) // don't create an expression if the string is empty
        {
            expr_ptr = tobj->AllocPortAction( obj_row );
        }
        if( expr_ptr != NULL )
        {
          expr_ptr->Change ( value.c_str() ? value.c_str() : "" );
          rtval = true;
        }
      }
    }
    if(rtval)
    {
      cacheTable->ZapCell( cache_row, cache_col );
    }
  }
  }
  return(rtval);
}


/// oldname to newname
bool portEnterCommand::Do()
{
  bool success = true;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !m_doc || !UnisonCanAccessSharedMemory() || !tryShmLock)
    return(false);
  
  if( !m_multicellEnter )
  {
    m_oldname = getObjectText(m_coords);
    // value hasn't changed, skip this one
    if( m_oldname.Cmp(m_newname) == 0 ){
      return(true);
    }
    setObjectText(m_coords, m_newname);
  }
  else
  { // Multicell
    // make sure our input data matches the number of cells to fill
    if( m_selection.GetWidth() * m_selection.GetHeight() != m_newname_array.GetCount() )
      return(false);

    m_oldname_array.Alloc (m_newname_array.GetCount()); // allocate space for old values
    for( int row = m_selection.GetTop(); row <= m_selection.GetBottom(); row++ )
    {
      for( int col = m_selection.GetLeft(); col <= m_selection.GetRight(); col++ )
      {
        int idx = (row - m_selection.GetTop()) * m_selection.GetWidth() + (col - m_selection.GetLeft()); // index into value arrays
        if(idx >= 0 && idx < m_newname_array.GetCount())
        {
          wxString oldString = getObjectText(wxSheetCoords(row, col));
          m_oldname_array.Add(oldString); // store old contents for future undo feature

          // only update if value has changed
          if( oldString.Cmp(m_newname_array[idx]) != 0 )
          {
            setObjectText(wxSheetCoords(row, col), m_newname_array[idx]);
          }
        }
      } // for (int sel_col ...
    } // for (int sel_row ...
  } // else Multicell
  m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_PORT_DATA);
  return(success);
}

/// newname to oldname
bool portEnterCommand::Undo()
{
  bool success = true;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !m_doc || !UnisonCanAccessSharedMemory() || !tryShmLock)
    return(false);

  if( !m_multicellEnter )
  {
    // value hasn't changed, skip this one
    if( m_oldname.Cmp(m_newname) == 0 ){
      return(true);
    }
    setObjectText(m_coords, m_oldname); // change it back
  }
  else
  { // Multicell
    // make sure our input data matches the number of cells to fill
    if( m_selection.GetWidth() * m_selection.GetHeight() != m_newname_array.GetCount() )
      return(false);

    m_oldname_array.Alloc (m_newname_array.GetCount()); // allocate space for old values
    for( int row = m_selection.GetTop(); row <= m_selection.GetBottom(); row++ )
    {
      for( int col = m_selection.GetLeft(); col <= m_selection.GetRight(); col++ )
      {
        int idx = (row - m_selection.GetTop()) * m_selection.GetWidth() + (col - m_selection.GetLeft()); // index into value arrays
        if(idx >= 0 && idx < m_newname_array.GetCount())
        {
          // only update if value has changed
          if( m_oldname_array[idx].Cmp(m_newname_array[idx]) != 0 )
          {
            setObjectText(wxSheetCoords(row, col), m_oldname_array[idx]);
          }
        }
      } // for (int sel_col ...
    } // for (int sel_row ...
  } // else Multicell
  m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_PORT_DATA);
  return(success);
}


//  TestDocument *m_doc;        // document it resides in
//  wxSheetCoords m_coords;     // unconverted cell coordinates
//  wxString m_newname;         // name of entered cell text
//  wxString m_oldname;         // save old cell text

portClearCommand::portClearCommand(BaseTestDocument *ddoc, const wxSheetCoords& coords )
: ewCommand( true, "Clear Text" ),
m_doc(ddoc),
m_coords(coords),
m_oldname()
{
}

portClearCommand::~portClearCommand()
{
}

PortTable *  portClearCommand::getPortTable()
{
  if(m_doc == NULL){
    return(NULL);
  }
  return(m_doc->GetPortTable());
}

/// return NULL if error, "" if blank, and expression display string
const char * portClearCommand::getObjectText(const wxSheetCoords& coords)
{
  PortTable * portTable = getPortTable();
  if(portTable == NULL){
    return(NULL);
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?)
  {
    auto tobj = m_doc->GetTest_no_sem();
    if( tobj == NULL) {
    return(NULL);
  }

  PortSheetAdapter *adapter = portTable->GetPortAdapter();
  CacheTableWx * cacheTable = portTable->GetCacheTablePtr();

  if( cacheTable && wxSheet::IsGridCell(coords) )
  {
    int cache_row = coords.GetRow();
    //int cache_col = coords.GetCol();
    int obj_row = cache_row;
    //int obj_col = cache_col;

    if(adapter)
    {
      cache_row = adapter->SSRowToCache(coords.GetRow());
      //cache_col = adapter->SSColToCache(coords.GetCol());
      obj_row = adapter->CacheRowToObj(cache_row);
      //obj_col = adapter->CacheColToObj(cache_col);
    }

      Expr * expr_ptr = tobj->GetPortPtr(obj_row);
      if(expr_ptr)
      {
        return(expr_ptr->DisplayCell(ev_ShowExpr));
      }
    }
  }
  return(wxEmptyString);
}

bool portClearCommand::setObjectText(const wxSheetCoords& coords, wxString& value)
{
  bool rtval = false;
  PortTable * portTable = getPortTable();
  if(portTable == NULL){
    return(rtval);
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?)
  {
    auto tobj = m_doc->GetTest_no_sem();
    if( tobj == NULL) {
      return(rtval);
    }


  PortSheetAdapter *adapter = portTable->GetPortAdapter();
  CacheTableWx * cacheTable = portTable->GetCacheTablePtr();

  if( cacheTable && wxSheet::IsGridCell(coords) )
  {
    int cache_row = coords.GetRow();
    int cache_col = coords.GetCol();
    int obj_row = cache_row;
    int obj_col = cache_col;

    if(adapter)
    {
      cache_row = adapter->SSRowToCache(coords.GetRow());
      cache_col = adapter->SSColToCache(coords.GetCol());
      obj_row = adapter->CacheRowToObj(cache_row);
      obj_col = adapter->CacheColToObj(cache_col);
    }


    if( obj_col == PORTCOL_EXPR )
    {
      if( value.IsNull() || value.IsEmpty())
      {
          tobj->ClearPortPtr( obj_row );
        rtval = true;
      }
      else
      {
        Expr * expr_ptr = tobj->GetPortPtr( obj_row );
        if( expr_ptr == NULL && !value.IsEmpty()) // don't create an expression if the string is empty
        {
            expr_ptr = tobj->AllocPort( obj_row );
        }
        if( expr_ptr != NULL )
        {
          expr_ptr->Change ( value.c_str() ? value.c_str() : "" );
          rtval = true;
        }
      }
    }
    else if(obj_col == PORTCOL_ACTION)
    {
      if( value.IsNull() || value.IsEmpty())
      {
          tobj->ClearPortActionPtr( obj_row );
        rtval = true;
      }
      else
      {
        Expr * expr_ptr = tobj->GetPortActionPtr( obj_row );
        if( expr_ptr == NULL && !value.IsEmpty()) // don't create an expression if the string is empty
        {
            expr_ptr = tobj->AllocPortAction( obj_row );
        }
        if( expr_ptr != NULL )
        {
          expr_ptr->Change ( value.c_str() ? value.c_str() : "" );
          rtval = true;
        }
      }
    }
    if(rtval)
    {
      cacheTable->ZapCell( cache_row, cache_col );
    }
  }
  }
  return(rtval);
}


/// oldname to newname
bool portClearCommand::Do()
{
  bool success = true;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !m_doc || !UnisonCanAccessSharedMemory() || !tryShmLock)
    return(false);

  m_oldname = getObjectText(m_coords);
  wxString blank;
  setObjectText(m_coords, blank);

  m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_PORT_DATA);
  return(success);
}

/// newname to oldname
bool portClearCommand::Undo()
{
  bool success = true;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !m_doc || !UnisonCanAccessSharedMemory() || !tryShmLock)
    return(false);

  setObjectText(m_coords, m_oldname); // change it back
  m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_PORT_DATA);
  return(success);
}


///////////////////////////////////////////////////////////////////////////////////////////////////
//
//                       G L O B A L   R E S U L T   D I A L O G
//
///////////////////////////////////////////////////////////////////////////////////////////////////

IMPLEMENT_CLASS ( GlobalResultDialog, wxDialog )

BEGIN_EVENT_TABLE(GlobalResultDialog, wxDialog )
EVT_BUTTON (wxID_APPLY,  GlobalResultDialog::OnApplyGlobalResult )
END_EVENT_TABLE()

GlobalResultDialog::GlobalResultDialog(wxWindow * parent, BaseTestDocument * tdoc, const wxSize& sessionResultSize)
: wxDialog(parent, wxID_ANY,wxT("Global Result Expression Dialog"), wxDefaultPosition,
           sessionResultSize, wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP),
_exprText(NULL), _valueText(NULL),  m_doc(tdoc)
{

  // 144853 MEM 2012-10-02 Added Inherit Button behavior for TestGroup Inheritance

  // initialize the class
  wxString gbfString =  "V{ "
                        "  V{"
                        "     H{ 'To override the default Test Object Result Expression behavior, enter an expression below.'}+"
                        "       <hdiv>+  "
                        "      H{ 'Expression:' [====]<+,5:exprText}<+,1"
                        "    }+,1 "
                        "    H{ 'Value:'.48l [----]+,1:valueText }>+"
                        "    <hdiv>+"
                        "    H{ [_CANCEL_] [_APPLY_] [_OK_]}"
                        " }+";

  wxGuiBuilder gbf(gbfString);
  gbf << wxGbTextCtrl(wxT("exprText"), &_exprText);
  gbf << wxGbTextCtrl(wxT("valueText"), &_valueText);
  if( gbf.Build( this, wxID_ANY)) // build the guibuilder collection
  {
    SetSizer(gbf.GetSizer());
    mapDialog();
  }
}

void GlobalResultDialog::OnApplyGlobalResult(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)))
  {
    // first apply the values
    ApplyDialogChanges();

    // now update the dialog
    mapDialog();
  }
}

// 136312 11-07-12 MEM Modified to handle both Test and Concurrent Test
void GlobalResultDialog::ApplyDialogChanges()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_doc == NULL  || !UnisonCanAccessSharedMemory()
     || !tryShmLock) // 127942 MEM 04-19-2010
  {
    return;
  }

  if(m_doc->UsesGlobalResult())
  {
    wxString exprString = _exprText->GetValue();
    m_doc->ChangeGlobalResultExpr(!exprString.IsEmpty()?exprString.c_str():wxEmptyString);
    m_doc->UpdateGlobalResultDisplay(); // update the view on the front front of the tool
  }
}

// 136312 11-07-12 MEM Modified to handle both Test and Concurrent Test
void GlobalResultDialog::mapDialog()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_doc == NULL || !UnisonCanAccessSharedMemory()
     || !tryShmLock) // 127942 MEM 04-19-2010
  {
    return;
  }

  const Expr *expr_ptr = NULL;
  bool isInherited = false;

  if(m_doc->UsesGlobalResult())
  {
    expr_ptr = (const Expr*)m_doc->GetGlobalResultExpr();
  }

  if(expr_ptr == NULL)
  {
    _exprText->SetValue(wxEmptyString);
    _valueText->SetValue(wxEmptyString);
  }
  else
  {
    isInherited = !(expr_ptr->IsValueLocal());
    const char * expr_string = expr_ptr->DisplayCell(ev_ShowExpr);
    const char * value_string = expr_ptr->DisplayCell(ev_ShowValue);

    if(isInherited)
    {
      IdeConfigAccess * access = NULL;
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
      if(frame)
      {
        access = frame->GetConfigAccess();
      }

      if(access)
      {
        wxColour fg = access->GetColor(EX_INHERITED_COLOR);
        if(fg.Ok())
        {
          _exprText->SetForegroundColour(fg);
          _valueText->SetForegroundColour(fg);
        }
      }
    }

    _exprText->SetValue( (char*)(expr_string?expr_string:""));
    _valueText->SetValue((char*)(value_string?value_string:""));
  }
}

//===========================================================================================================
// 145634 vsargsya 2013_11_07

BEGIN_EVENT_TABLE(BaseSetupSheet, UnisonSheet)
EVT_SHEET_CELL_RIGHT_DOWN(wxID_ANY, BaseSetupSheet::OnCellRightDown)
END_EVENT_TABLE()


IMPLEMENT_CLASS(BaseSetupSheet, UnisonSheet)
BaseSetupSheet::BaseSetupSheet(wxWindow *parent, wxWindowID id, const wxPoint& pos,
							   const wxSize& size, signed int style, const wxString& name)
   : UnisonSheet(parent, id, pos, size, style, name)
{
	m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord);
}

BaseSetupSheet::~BaseSetupSheet()
{
}

void BaseSetupSheet::OnCellRightDown(wxSheetEvent& ev)
{
	wxPoint point = ev.GetPosition();
	// If from keyboard
	if (point.x == -1 && point.y == -1)
	{
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	} else
	{
		point = ScreenToClient(point);
	}

	ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}

void BaseSetupSheet::MoveSelectionUp(int col, int startRow, int lastRow)
{
	wxSheetCoords coords;
	coords.Set(startRow - 1, col);
	SetGridCursorCell(coords);
	SelectCell(coords, true);
	coords.Set(lastRow, col); // startRow + rows - 1
	DeselectCell(coords);
}

void BaseSetupSheet::MoveCellsDown(int col, int startRow, int lastRow)
{
	wxSheetCoords coords;
	coords.Set(startRow + 1, col);
	SetGridCursorCell(coords);
	coords.Set(lastRow + 1, col);
	SelectCell(coords,true);
	coords.Set(startRow, col);
	DeselectCell(coords);
}

void BaseSetupSheet::DeleteCells(bool bCut)
{
	wxSheetSelection sel = GetEffectiveSelection();
	if (sel.GetCount() == 1)
	{
		wxSheetBlock block = sel.GetBlock(0); // if CopyCells was successful, then we've only got one block

		if (block.GetWidth() == 1)
		{
			DeleteCellsImpl(block.GetLeft(), block.GetTop(), block.GetHeight(), bCut);
		}
	}
}

void BaseSetupSheet::CutCells()
{
	if (CopyCells(true))
		DeleteCells(true);
}

void BaseSetupSheet::FindSetupObj(BaseTestDocument *tdoc, SetupListData *setupListData, const wxSheetBlock& block )
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (tdoc && setupListData && UnisonCanAccessSharedMemory() && tryShmLock)
	{
		wxArrayString arrytypes(setupListData->GetAllowedTypes());
		int row = m_context_coords.GetRow();

		wxString seed = row <= setupListData->GetNumOfObjectRows() ? setupListData->GetName(row) : wxEmptyString;

		wxArrayString objectList;
		int num_obj = ewFindObjectName2(this, arrytypes, objectList, seed, UnisonCanExecGhost(), // must be READY
										true); // in ewObjectFinder.cpp

		if (objectList.GetCount() <= 0)
			UnisonSetStatusText(wxT("No object was selected"), USTATUS_LONG);
		else if (tdoc->GetCommandProcessor())
			tdoc->GetCommandProcessor()->Submit(CreateSetupEnterCommand(tdoc, block, objectList));
	}
}

//================================================================================================================================
// 145634 vsargsya 2013_11_07

BaseSetupSheetTable::BaseSetupSheetTable(BaseTestDocument *parent, LTXConfigAccess *access, SetupListDataArray& setupArray)
   : LTXSheetCacheTable()
   , m_document(parent)
   , m_setupArray(setupArray)
   , m_formula_string()
   , windWidth(0)
{
	CacheTableWx *cacheTable = new CacheTableWx();
	SetCacheTablePtr(cacheTable);
	SetConfigAccess(access);

	LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
	myattrp->SetGridTablePtr(this);
	SetAttrProvider(myattrp, true);

	_ColumnWidths.Empty();

}

BaseSetupSheetTable::~BaseSetupSheetTable()
{
    auto cacheTable = GetCacheTablePtr();
    if (cacheTable != nullptr)
    {
        delete cacheTable;
        cacheTable = nullptr;
    }
}

void BaseSetupSheetTable::Rebuild(bool redrawTable)
{
	BaseSetupSheet *sheet = (BaseSetupSheet *)GetView();

	sheet->BeginBatch();

	FlushCache();            // since this is a complete rebuild, dump the cache and the wrapper map
	makeAll();               // makes the cachetable contents and the test wrapper map contents

	ApplyColumnWidths();      // SPR154849 12.01.2015 Lidia

	sheet->Refresh();
	sheet->EndBatch();

	if (redrawTable)
		sheet->Refresh();
}

// SPR154849 12.01.2015 Lidia
void BaseSetupSheetTable::UpdateSettings()
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
   IdeSettings *settings = frame->GetSettings();

   BaseSetupSheetAdapter* adapter = GetSetupSheetAdapter();
  if(adapter)
   {
    if(settings)
	 {
	   adapter->SetColumnBoundaries(settings->GetLong("/TestEditor/ColumnWidth/Minimum"),
								settings->GetLong("/TestEditor/ColumnWidth/Maximum"));
	 }
   }
}

void BaseSetupSheetTable::FlushCache()
{
	CacheTableWx *cacheTable = GetCacheTablePtr();

	if (cacheTable)
		cacheTable->Zap();
}

void BaseSetupSheetTable::makeAll()
{
	CacheTableWx *cacheTable = GetCacheTablePtr();
	wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
	wxSheet *sheet = GetView();
	BaseSetupSheetAdapter* adapter = GetSetupSheetAdapter();
	if (sheet == NULL || cacheTable == NULL || adapter == NULL)
	{
		// because of the need to figure out the width of the columns, we have to
		// wait until we have the sheet to get the text extent.
		return;
	}

  SharedMemory::lock shmLock;
	int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
	sheet->GetClientSize(&sheet_width, &sheet_height);
	// these will pertain to the whole sheet
	wxArrayInt userWidths =  GetUserColumnWidths();
	_ColumnWidths = userWidths;
	int nrows = GetNumberRows(); // already adds one for a title row and one for the blank row
	int ncols = GetNumberCols();
	_ColumnWidths.SetCount(ncols, -1);
	userWidths.SetCount(ncols, -1);
	bool readOnlyRow = false;
	int min_column_width = adapter->GetMinColBoundary();
	int max_column_width = adapter->GetMaxColBoundary();

	for (int row = 0; row < nrows; row++)
	{
		int cursor = 0;
		for (int col = 0; col < ncols; col++)
		{
			// make and stored the cell representation
			CacheCellWx *cell = makeCacheCell(row, col, readOnlyRow);
			cacheTable->SetCell(cell, row, col);

			int stored_col_width = _ColumnWidths[col];
			if((stored_col_width < 0 || (userWidths[col] == -1))
			   && (cursor < sheet_width))
			{
				int calculated_width = CalculateCellWidth(cell, &dc, min_column_width, max_column_width, stored_col_width);
				_ColumnWidths[col] = max(calculated_width, stored_col_width);
			}
			cursor += _ColumnWidths[col];
		}
	}

	UpdateSheetRowsCols(wxSHEET_UpdateAll);
}

void BaseSetupSheetTable::ApplyColumnWidths()
{
	BaseSetupSheet *sheet = (BaseSetupSheet *)GetView();
	if (sheet == NULL) return;

	int num_cols = GetNumberCols();
	int cnt = 0;
	int windowWidth = GetWindowWidth();
	int userWidth = 0;
	_ColumnWidths.SetCount(num_cols, -1);
	wxArrayInt userWidths = GetUserColumnWidths();
	userWidths.SetCount(num_cols, -1);

	int col = 0, col1 = 0;
	sheet->BeginBatch();

	for (col = 0; col < num_cols; col++)
	{
		if (userWidths[col] > 0) {
			++cnt;
			windowWidth -= userWidths[col];
			userWidth += userWidths[col];
      // SPR 157983
      // windowWidth > 0 condition is added, otherwise
      // while (windowWidth < (15 * (num_cols - cnt)))
      // can be infinite cycle in some cases.
      // Because
      // BaseSetupSheetTable::BaseSetupSheetTable sets windWidth = 0
      // and it is not changed for File->Object->Open action.
      // As result windowWidth -= userWidths[col] is always < 0.
      while (windowWidth < (15 * (num_cols - cnt)) && windowWidth > 0)  {
				if (userWidths[col] > 0) {
					windowWidth = GetWindowWidth();
					for (col1 = 0; col1 <= col; ++col1) {
								if (userWidths[col1] > 0) {
									int wid = userWidths[col1] / 6;
									userWidths[col1] = userWidths[col1] - wid;
									userWidth = userWidth - wid;
									windowWidth -= userWidths[col1];
								}
					}
				}
			}
		}
	}

	// regardless whether this is wrapped or not, use what we can
	for (col = 0; col < num_cols; col++)
	{
		if (userWidths[col] > 0) {
			_ColumnWidths[col] = userWidths[col];
		}
		else if (userWidths[col] < 0 && GetWindowWidth() > 0)
		{
			_ColumnWidths[col] = (windowWidth / (num_cols - cnt));
		}

		// now figure out what to do about it.
		if (_ColumnWidths[col] > 0)
			sheet->SetColWidth(col, _ColumnWidths[col]);
		else
			sheet->AutoSizeCol(col, false);
	}

	sheet->EndBatch();
}

/**
 * In response to the user changing the column width either by dragging it or
 * double clicking on the column sizer
 */
void BaseSetupSheetTable::UserChangedColumnWidth()
{

    // now update the actual column widths.
    ApplyColumnWidths();

}

//================================================================================================
// 145634 vsargsya 2013_11_07

BaseSetupEnterCommand::BaseSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname)
   : ewCommand(true, "Edit Text"),
	 m_multicellEnter(true),
	 m_doc(ddoc),
	 m_coords(),
	 m_selection(selection),
	 m_newname_array(objname),
	 m_oldname_array(),
	 m_newname(),
	 m_oldname()
{
	m_oldname_array.Alloc(m_newname_array.GetCount()); // allocate space for old values
	m_oldname_array.Empty();
}

BaseSetupEnterCommand::BaseSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname)
   : ewCommand(true, "Edit Text"),
	 m_multicellEnter(false),
	 m_doc(ddoc),
	 m_coords(coords),
	 m_selection(),
	 m_newname_array(),
	 m_oldname_array(),
	 m_newname(objname),
	 m_oldname()
{
}

BaseSetupEnterCommand::~BaseSetupEnterCommand()
{
}

bool BaseSetupEnterCommand::Do()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(m_doc && UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
	{
		bool success = true;
		BaseSetupSheetTable *setupTable = m_doc->GetSetupTable();

		if (!setupTable)
			return false;

		BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
		CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();

		if (!adapter || !cacheTable) // || !UnisonCanExecGhost() )
			return (false);

		if (!m_multicellEnter)
		{
			if (wxSheet::IsGridCell(m_coords))
			{
				int cache_row = 0, cache_col = 0;
				if (adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col))
				{
					success = DoImpl(cache_row, cache_col, m_newname, m_oldname);
				}
			}
		}
		else
		{
			for (int idx = 0, row = m_selection.GetTop();  idx < m_newname_array.GetCount(); idx++, row++)
			{
				int cache_row = 0, cache_col = 0;
				if (adapter->SSCoordsToCacheCoords(row, m_selection.GetLeft(), cache_row, cache_col))
				{
					wxString oldname;
					success &= DoImpl(cache_row, cache_col, m_newname_array[idx], oldname, idx==0);
					if (idx >= m_oldname_array.GetCount())
						m_oldname_array.Add(oldname);
				}
			}
		}
		m_doc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_SETUP_NEEDS_REFRESH);
		return success;
	}
	return false;
}

bool BaseSetupEnterCommand::Undo()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(m_doc && UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
	{
		bool success = true;
		BaseSetupSheetTable *setupTable = m_doc->GetSetupTable();

		if (!setupTable)
			return false;

		BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
		CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();

		if (!adapter || !cacheTable) // || !UnisonCanExecGhost() )
			return (false);

		if (!m_multicellEnter)
		{
			if (wxSheet::IsGridCell(m_coords))
			{
				int cache_row = 0, cache_col = 0;
				if (adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col))
					success = DoImpl(cache_row, cache_col, m_oldname, m_newname);
			}
		}
		else
		{
			for (int idx = m_oldname_array.GetCount() - 1, row = m_selection.GetTop() + m_oldname_array.GetCount() - 1;  idx >= 0 ; --idx, --row)
			{
				int cache_row = 0, cache_col = 0;
				if (adapter->SSCoordsToCacheCoords(row, m_selection.GetLeft(), cache_row, cache_col))
				{
					wxString newname;
					success &= DoImpl(cache_row, cache_col, m_oldname_array[idx], newname, false);
				}
			}
		}
		m_doc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_SETUP_NEEDS_REFRESH);
		return success;
	}
	return false;
}

//================================================================================================
// 145634 vsargsya 2013_11_07

BaseSetupDelCommand::BaseSetupDelCommand(BaseTestDocument *ddoc, int col, int startRow, int delCount, bool bCut)
   : ewCommand(true, bCut ? "Cut cell(s)" : "Delete cell(s)"),
	 m_doc(ddoc),
	 m_col(col),
	 m_startRow(startRow),
	 m_delCount(delCount),
	 m_oldname_array()
{
	m_oldname_array.Alloc(delCount); // allocate space for old values
	m_oldname_array.Empty();
}

BaseSetupDelCommand::~BaseSetupDelCommand()
{
}

bool BaseSetupDelCommand::Do()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(m_doc && UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
	{
		bool success = true;
		BaseSetupSheetTable *setupTable = m_doc->GetSetupTable();

		if (!setupTable)
			return false;

		BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
		CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();

		if (!adapter || !cacheTable)
			return (false);

		int lastRow = m_startRow + m_delCount;
		for (int idx=m_delCount - 1, row = m_startRow + m_delCount - 1;  row >= m_startRow; --row, --idx)
		{
			wxString oldname;
			success &= DoImpl(row, m_col, oldname, idx==m_delCount-1);
			if (m_oldname_array.GetCount() < m_delCount)
				m_oldname_array.Insert(oldname,0);
		}
		m_doc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_SETUP_NEEDS_REFRESH);
		return success;
	}
	return false;
}

bool BaseSetupDelCommand::Undo()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if(m_doc && UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
	{
		bool success = true;
		BaseSetupSheetTable *setupTable = m_doc->GetSetupTable();

		if (!setupTable)
			return false;

		BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
		CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();

		if (!adapter || !cacheTable)
			return (false);

		int lastRow = m_startRow + m_delCount;
		for (int idx = 0, row = m_startRow; row < lastRow; row++, idx++)
			success &= UnDoImpl(row, m_col, m_oldname_array[idx]);

		m_doc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_SETUP_NEEDS_REFRESH);
		return success;
	}
	return false;
}
//================================================================================================

// 145634 vsargsya 2013_11_07
SetupInsertCommand::SetupInsertCommand( BaseTestDocument *ddoc, SetupListData* setListData, setup_object_type lt, int where, wxArrayString& objectList)
: ewCommand( true, "Insert Row" ),
m_doc(ddoc),
m_setupListData(setListData),
m_listtype (lt),
m_row(where),
m_newList(objectList)
{
}

// 145634 vsargsya 2013_11_07
SetupInsertCommand::~SetupInsertCommand ()
{
}

// 145634 vsargsya 2013_11_07
bool SetupInsertCommand::Do()
{
  // it was decided on 4/16/2010 that adding/deleteing setup items would do an additional check
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_doc && m_setupListData && !m_newList.IsEmpty() && !m_setupListData->DoSetupWarning() &&
     UnisonCanAccessSharedMemory()  && CanChangeSetup() && tryShmLock)
  {
    auto tobj = m_doc->GetTest_no_sem();
    evt_object_type objType = SetupListData::ConvertSetupType(m_listtype);
    if( tobj && objType !=-1)
    {
      // if the row passed in was -1, it means to append to the list. This occurs when M3->Find occurs off any of the items.
      // so is a very special case. However, if you send -1 to the object either here or in the Undo, you're going to
      // tr_assert.
      m_row = m_row < 0 ? 0 : m_row;
      bool success = true;

      for( int obj = 0, row = m_row;  obj < m_newList.GetCount(); obj++, row++ )
      {
        wxString theName = m_newList[obj];
        if( !theName.IsEmpty())
        {
          ev_type evtype = (ev_type)EV_NOTHING;

          BaseSymbol *bsym = TR_FindSymbol( theName.c_str() );
          if(bsym)
          {
            // get the ev_type for the object
             evtype = bsym->GetType();

             // Insert an null object into the array - this is what makes InsertObject different from SetObject
             if(!tobj->InsertSetupObject( objType, row)
                || !tobj->PutSetupObject ( objType, (char *)theName.c_str(), evtype, row >= 0 ? row : 0 ))
             {
               success = false;
             }
          }
        }
      }
      if(success)
      {
        return success;
      }
    }
  }
  return(false);
}

// 145634 vsargsya 2013_11_07
bool SetupInsertCommand::Undo()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_doc && m_setupListData && !m_newList.IsEmpty() &&
     UnisonCanAccessSharedMemory()  && CanChangeSetup() && tryShmLock)
  {
    auto tobj = m_doc->GetTest_no_sem();
    evt_object_type objType = SetupListData::ConvertSetupType(m_listtype);

    if( tobj && objType != -1)
    {
      bool success = true;
      for( int ii = 0;  ii < m_newList.GetCount(); ii++ )
      {
        // Insert an null object into the array
        success &= tobj->DelSetupObject( objType, m_row );
        tobj->SqueezeSetupObject(objType, m_row);
      }

      if(success)
      {
        return true;
      }
    }
  }
  return(false);
}

// this simply moves the group of rows up by one or down by one as defined by the moveUp flag
// 145634 vsargsya 2013_11_07
SetupMoveCommand::SetupMoveCommand( BaseTestDocument *ddoc, SetupListData* setListData, setup_object_type lt,
                                  EMove move, int startrow, int numrows )
: ewCommand(true, "Move Row(s)"),
m_doc(ddoc),
m_setupListData(setListData),
m_listtype(lt),
m_move(move),
m_startrow(startrow),
m_numrows(numrows),
m_endRow(startrow+numrows-1)
{

}
// 145634 vsargsya 2013_11_07
SetupMoveCommand::~SetupMoveCommand()
{
}
// 145634 vsargsya 2013_11_07
bool SetupMoveCommand::Do()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (m_setupListData &&  m_doc->GetTestGroup() != NULL && !m_setupListData->DoSetupWarning() && UnisonCanAccessSharedMemory() && tryShmLock)
	{
		BaseSetupSheetTable * setupTable = ((BaseTestDocument*)m_doc)->GetSetupTable();
		BaseSetupSheet *sheet = (BaseSetupSheet *)setupTable->GetView();
		BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
		int col = adapter->ObjToCol(m_listtype);

		auto test = m_doc->GetTest_no_sem();
        evt_object_type objType = SetupListData::ConvertSetupType(m_listtype);
		if (test && objType != -1)
		{
			if (m_move == MOVE_UP)
			{
				sheet->MoveSelectionUp(col, m_startrow + 1, m_endRow + 1);
				test->MoveUpSetupObject(objType, m_startrow, m_numrows);
			}
			else
			{
				sheet->MoveCellsDown(col, m_startrow + 1, m_endRow + 1 );
				test->MoveDownSetupObject(objType, m_startrow, m_numrows);
			}
			return true;
		}
	}
	return false;
}

// 145634 vsargsya 2013_11_07
bool SetupMoveCommand::Undo()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (m_doc->GetTestGroup() != NULL && UnisonCanAccessSharedMemory() && tryShmLock)
	{
		BaseSetupSheetTable * setupTable = ((BaseTestDocument*)m_doc)->GetSetupTable();
		BaseSetupSheet *sheet = (BaseSetupSheet *)setupTable->GetView();
		BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
		int col = adapter->ObjToCol(m_listtype);

        evt_object_type objType = SetupListData::ConvertSetupType(m_listtype);
		auto test = m_doc->GetTest_no_sem();
		if (test && objType != -1)
		{
			if (m_move == MOVE_UP)
			{
				sheet->MoveCellsDown(col, m_startrow, m_endRow);
				test->MoveDownSetupObject(objType, m_startrow - 1, m_numrows);
			}
			else
			{
				sheet->MoveSelectionUp(col, m_startrow + 2 , m_endRow + 2);
				test->MoveUpSetupObject(objType, m_startrow + 1, m_numrows);
			}
			return true;
		}
	}
	return false;
}


//***********************************************************************************************************
//***********************************************************************************************************
//
//                                          Port Interface
//
//***********************************************************************************************************
//***********************************************************************************************************
int PortInterface::GetExitedPort(ev_SiteNumber site)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() || tryShmLock)
  {
    auto tobj = GetTest_no_sem();
    if(tobj)
    {
      return tobj->GetExitedPort(getSiteNumber());
    }
  }
  return -1;
}

int PortInterface::GetPortStat(int row, ev_SiteNumber site)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto tobj = GetTest_no_sem();
    if(tobj)
    {
      return tobj->GetPortStat(row, site);
    }
  }
  return -1;
}

bool PortInterface::IsPortsInherited(bool use_cache)
{
  if(use_cache)
  {
    return m_portInherited;
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock )
	{
    m_portInherited = m_doc->GetPortsIsInherited();
  }
  return(m_portInherited);

}

void PortInterface::MakePortDefinitionLocal()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock )
	{
    m_doc->MakePortDefinitionLocal();
    IsPortsInherited(false); // just updating the cached value
  }
}

Expr *PortInterface::GetPortPtr(int row)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto tobj = GetTest_no_sem();
    if(tobj)
    {
      return tobj->GetPortPtr(row);
    }
  }
  return NULL;
}

Expr *PortInterface::GetPortActionPtr(int row)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto tobj = GetTest_no_sem();
    if(tobj)
    {
      return tobj->GetPortActionPtr(row);
    }
  }
  return NULL;
}
//===============================================================================================
// 145634 vsargsya 2013_11_07

enum BASE_TEST_TOOL_TIPS
{
// 145634 vsargsya 2013_11_07
  BASE_TEST_ENABLE_TIP,
  BASE_TEST_MAJOR_ID_TIP,
  BASE_TEST_BREAKPOINT_BUTTON_TIP,
  BASE_TEST_RESULT_TIP
};

// Test ToolTip static strings
const char * BaseTestToolTips[] =
{
// BASE_TEST_ENABLE_TIP
"Enable expression for this TestGroup",
// BASE_TEST_MAJOR_ID_TIP
"Major ID for this TestGroup",
// BASE_TEST_BREAKPOINT_BUTTON_TIP
"Select the breakpoints in this TestGroup.",
// BASE_TEST_RESULT_TIP
"Test Result"
};


BEGIN_EVENT_TABLE ( Dashboard, wxPanel )
END_EVENT_TABLE ()

Dashboard::Dashboard(wxWindow *parent, wxWindowID id) :
   wxPanel(parent, id)
{
	wxBoxSizer *dbSizer = new wxBoxSizer(wxHORIZONTAL);

	wxStaticText *enableLabel = new wxStaticText(this, IDE_ENABLE_ID_BUTTON, wxT("Enable:"));
	dbSizer->Add(enableLabel, wxSizerFlags(0).Expand().Border(wxALL, 3).Align(wxALIGN_CENTER_VERTICAL));
	disableRightClick(enableLabel);
	dbSizer->AddSpacer(2);

	m_enable_text = new FocusTextCtrl(this, IDE_ENABLE_ID_TEXT, wxEmptyString, wxDefaultPosition, wxDefaultSize);
	//m_enable_text->SetView(m_view);
	m_enable_text->SetToolTip(wxT(BaseTestToolTips[BASE_TEST_ENABLE_TIP]));
	disableRightClick(m_enable_text);

	m_enable_text->SetWindowStyle(wxTE_PROCESS_ENTER);
	m_enable_text->Connect(m_enable_text->GetId(), wxEVT_COMMAND_TEXT_ENTER,
						   wxCommandEventHandler(Dashboard::OnEnterKeyText), NULL, this);
	m_enable_text->Connect(m_enable_text->GetId(), wxEVT_KILL_FOCUS,
						   wxFocusEventHandler(Dashboard::OnFocusKillText), NULL, this);

	dbSizer->Add(m_enable_text, wxSizerFlags(3).Expand());

	dbSizer->AddStretchSpacer();

	wxStaticText *majorIdLabel = new wxStaticText(this, IDE_MAJOR_ID_BUTTON, wxT("Major Id:"));
	dbSizer->Add(majorIdLabel, wxSizerFlags(0).Expand().Border(wxALL, 3).Align(wxALIGN_CENTER_VERTICAL));
	disableRightClick(majorIdLabel);
	dbSizer->AddSpacer(2);

	m_majorId_text = new FocusTextCtrl(this, IDE_MAJOR_ID_TEXT, wxEmptyString, wxDefaultPosition, wxDefaultSize);
	//m_majorId_text->SetView(m_view);
	m_majorId_text->SetToolTip(wxT(BaseTestToolTips[BASE_TEST_MAJOR_ID_TIP]));
	disableRightClick(m_majorId_text);

	// 128710 2010-03-30 MEM added on enter text
	m_majorId_text->SetWindowStyle(wxTE_PROCESS_ENTER);
	m_majorId_text->Connect(m_majorId_text->GetId(), wxEVT_COMMAND_TEXT_ENTER,
							wxCommandEventHandler(Dashboard::OnEnterKeyText), NULL, this);
	m_majorId_text->Connect(m_majorId_text->GetId(), wxEVT_KILL_FOCUS,
							wxFocusEventHandler(Dashboard::OnFocusKillText), NULL, this);

	dbSizer->Add(m_majorId_text, wxSizerFlags(3).Expand());

	dbSizer->AddStretchSpacer(); // default proportion is 1

	wxButton *breakpointButton = new wxButton(this, IDE_BREAKPOINT_BUTTON, wxT("Breakpoint..."));
	breakpointButton->SetToolTip(wxT(BaseTestToolTips[BASE_TEST_BREAKPOINT_BUTTON_TIP]));
	breakpointButton->SetHelpText(wxT("Display the currently selected breakpoint."));
	disableRightClick(breakpointButton);
	dbSizer->Add(breakpointButton, wxSizerFlags(0).Expand());
	dbSizer->AddSpacer(2);

	m_breakpoint_text = new FocusTextCtrl(this, IDE_BREAKPOINT_TEXT, wxEmptyString, wxDefaultPosition, wxDefaultSize);
	//m_breakpoint_text->SetView(m_view);
	m_breakpoint_text->SetWindowStyleFlag(wxTE_READONLY);
	disableRightClick(m_breakpoint_text);
	dbSizer->Add(m_breakpoint_text, wxSizerFlags(3).Expand());

	dbSizer->AddStretchSpacer();

	// add the result expr summary and toggle
	m_test_result = new FocusTextCtrl(this, IDE_TEST_RESULT_ID_TEXT, wxEmptyString, wxDefaultPosition, wxDefaultSize);
	//m_test_result->SetView(m_view);
	m_test_result->SetWindowStyleFlag(wxTE_READONLY);
	m_test_result->SetToolTip(wxT(BaseTestToolTips[BASE_TEST_RESULT_TIP]));
	m_test_result->SetHelpText(wxT("Displays the result of the last execution"));
	disableRightClick(m_test_result);

	// since we change the color of some text widgets, make sure to cache the original colors
	m_default_text_fg_color = m_test_result->GetForegroundColour();
	m_default_text_bg_color = m_test_result->GetBackgroundColour();

	dbSizer->Add(m_test_result, wxSizerFlags(3).Expand());
	dbSizer->AddSpacer(2);

	SetSizerAndFit(dbSizer);
	SetMinSize(wxDefaultSize);
}

void Dashboard::IgnoreRightClick(wxMouseEvent& event)
{
	if (event.ButtonDown(wxMOUSE_BTN_RIGHT))
	{
		event.Skip(false);
		event.StopPropagation();
	}
}

// temporarily turning off the default context menu since this behavior is not yet defined.
void Dashboard::disableRightClick(wxWindow *control)
{
	if (control)
	{
		control->Connect(control->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler(Dashboard::IgnoreRightClick), NULL, this); // vkurkchi 07-09-2014 SPR 153973
	}
}

void Dashboard::OnFocusKillText(wxFocusEvent& event)
{
	BaseTestWindow* pBaseTestWindow = (BaseTestWindow*)GetParent();
	BaseTestEditorView *view = (BaseTestEditorView *)pBaseTestWindow->GetView();
	wxWindow *eventobject = (wxWindow *)event.GetEventObject();

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (view && view->GetDocument() != NULL && eventobject
		&& eventobject->IsKindOf(CLASSINFO(wxTextCtrl))
		&& UnisonCanAccessSharedMemory() && tryShmLock)
	{
		wxTextCtrl *textControl = (wxTextCtrl *)eventobject;
		if (textControl->IsModified())
		{
			wxString value = textControl->GetValue();
			BaseTestDocument *tdoc = (BaseTestDocument *)view->GetDocument();
			auto fn = tdoc->GetFlowNode_no_sem();
			if (fn)
			{
				switch (event.GetId())
				{
				case IDE_ENABLE_ID_TEXT:
					fn->SetEnableExpr(value.c_str());
					updateEnableText();
					break;
				case IDE_MAJOR_ID_TEXT:
					fn->SetTestID(value.c_str());
					updateMajorIdText();
					break;
				default:
					break;
				}
			}
		}
	}
}

void Dashboard::OnEnterKeyText(wxCommandEvent& event)
{
	BaseTestWindow* pBaseTestWindow = (BaseTestWindow*)GetParent();
	BaseTestEditorView *view = (BaseTestEditorView *)pBaseTestWindow->GetView();
	wxWindow *eventobject = (wxWindow *)event.GetEventObject();

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (view && view->GetDocument() != NULL && eventobject
		&& eventobject->IsKindOf(CLASSINFO(wxTextCtrl))
		&& UnisonCanAccessSharedMemory() && tryShmLock)
	{
		wxTextCtrl *textControl = (wxTextCtrl *)eventobject;
		wxString value = textControl->GetValue();

		BaseTestDocument *tdoc = (BaseTestDocument *)view->GetDocument();
		auto fn = tdoc->GetFlowNode_no_sem();
		if (fn)
		{
			switch (event.GetId())
			{
			case IDE_ENABLE_ID_TEXT:
				fn->SetEnableExpr(value.c_str());
				updateEnableText();
				break;
			case IDE_MAJOR_ID_TEXT:
				fn->SetTestID(value.c_str());
				updateMajorIdText();
				break;
			default:
				break;
			}
		}
	}
}

void Dashboard::updateEnableText()
{
	BaseTestWindow *pBaseTestWindow = (BaseTestWindow*)GetParent();
	IdeConfigAccess *access = NULL;
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	wxString str;

	BaseTestEditorView *view = (BaseTestEditorView *)pBaseTestWindow->GetView();
	pBaseTestWindow->widgetHasContext(m_enable_text->GetId());

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (view == NULL || view->GetDocument() == NULL || !UnisonCanAccessSharedMemory()
		|| !tryShmLock) // is the semaphore avaliable?
	{
		return;
	}

	BaseTestDocument *tdoc = (BaseTestDocument *)view->GetDocument();
	auto fn = tdoc->GetFlowNode_no_sem();
	if (fn)
	{
		const Expr& expr = fn->GetEnableExpr();
		str = expr.DisplayCell(getDisplayMode());
	}
	m_enable_text->SetValue(str);
}

void Dashboard::updateMajorIdText()
{
	BaseTestWindow *pBaseTestWindow = (BaseTestWindow *)GetParent();
	IdeConfigAccess *access = NULL;
	wxString str;

	BaseTestEditorView *view = (BaseTestEditorView *)pBaseTestWindow->GetView();
	pBaseTestWindow->widgetHasContext(m_majorId_text->GetId());

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (view == NULL || view->GetDocument() == NULL || !UnisonCanAccessSharedMemory() // 127942
		|| !tryShmLock) // is the semaphore avaliable?
	{
		return;
	}

	BaseTestDocument *tdoc = (BaseTestDocument *)view->GetDocument();
	auto fn = tdoc->GetFlowNode_no_sem();
	if (fn)
	{
		// if this is not a concurrent test, then just show the only id which is 0
		// when we do the unison concurrent test, port GetTestIndexID from utest/enVisionInit.cxx
		const Expr *expr_ptr = fn->GetTestIDExpr();
		if (expr_ptr && expr_ptr->DisplayCell(getDisplayMode()))
		{
			if (getDisplayMode() == ev_ShowValue) // 129480, from capureTool
			{
				double dvalue = expr_ptr->GetValue();
				if (dvalue < 1000000000000000.0)  // we didnt overflow the int64, so keep
				{ //showing interger. Numbers bigger than this get off by 1 issues
					int64 ivalue = (int64)tr_round(dvalue, 1e-14);   // round-ish
					str = wxString::Format("%" __PRI64_PREFIX "d", ivalue);//32_to_64_porting
				}
				else // we have problems, revert to old double display
					str = wxString::Format("%s", expr_ptr->DisplayCell(getDisplayMode()));
			}
			else
				str = wxString::Format("%s", expr_ptr->DisplayCell(getDisplayMode()));
		}
	}
	m_majorId_text->SetValue(str);
}

void Dashboard::updateResultText()
{
	BaseTestWindow *pBaseTestWindow = (BaseTestWindow *)GetParent();
	const char *str = "";
	const char *display_str = "";

	IdeConfigAccess *access = NULL;
	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	BaseTestEditorView *viewx = (BaseTestEditorView *)pBaseTestWindow->GetView();

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (viewx == NULL || viewx->GetDocument() == NULL || viewx->GetDocument() == NULL ||
		!UnisonCanAccessSharedMemory() || !tryShmLock)
	{
		m_test_result->Enable(false);
		return;
	}

	// scope this out
	{
		BaseTestDocument *tdoc = (BaseTestDocument *)viewx->GetDocument();
		auto tobj = tdoc->GetTest_no_sem();

		if (tobj)
		{
			const Expr *expr_ptr = (const Expr *)tobj->GetResultPtr();
			if (expr_ptr)
			{
				str = expr_ptr->DisplayCell(ev_ShowValue);
				display_str = expr_ptr->DisplayCell(getDisplayMode());
			}
		}
	}

	m_test_result->SetValue(wxString(display_str));
	m_test_result->SetBackgroundColour(m_default_text_bg_color);
	m_test_result->SetForegroundColour(m_default_text_fg_color);
	m_test_result->Enable(true);

	int color = resultToColor(str, NULL);
	bool useDefaultColor = true;
	if (color)
	{
		IdeConfigAccess *access = NULL;
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if (frame)
		{
			access = frame->GetConfigAccess();
		}

		wxColour resultColor = access ? access->GetColor(color) : wxNullColour;
		if (resultColor.IsOk())
		{
			m_test_result->SetBackgroundColour(resultColor);
			useDefaultColor = false;
		}
	}
	if (useDefaultColor)
		m_test_result->SetBackgroundColour(m_default_text_bg_color);
}

void Dashboard::updateBreakpointText()
{
	BaseTestWindow *pBaseTestWindow = (BaseTestWindow *)GetParent();
	BaseTestEditorView * view = (BaseTestEditorView*)pBaseTestWindow->GetView();
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (view && UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
	{
		BaseTestDocument *doc = (BaseTestDocument *)view->GetDocument();
		auto tobj = doc->GetTest_no_sem();
		wxString str;

		if (tobj)
			str = tobj->GetBreakpointState();

		m_breakpoint_text->SetValue(str);
	}
}

