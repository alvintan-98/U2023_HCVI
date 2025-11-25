/////////////////////////////////////////////////////////////////////////////
// Name:        AppLibEditor.cpp
// Purpose:     Application Library Object editor
// Author:      Mylene Marquez
// Licence:	    LTX Propretiory Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef APPLIBEDITOR_H
  #include "AppLibEditor.h"
#endif
#ifndef _WX_FILEDLG_H_BASE
#include <wx/filedlg.h>
#endif

#ifndef IDEFRAME_H
#endif

#ifndef SUPPORT_DLOGS_H
  #include <SupportDlogs.h>
#endif
#ifndef IDEBROWSERSERVICEH
#include "IdeBrowserService.h"
#endif
#ifndef IDECOMPILESERVICE_H
#include "IdeCompileService.h"
#endif
#ifndef IDEDEBUGSERVICE_H
#include "IdeDebugService.h"
#endif
#include "DuplicateSymbolsValidation.h"

#ifndef TESTPROG_HXX
#endif
#include <wx/toolbar.h>
#include <wx/splitter.h>
#include <EVSODescription.hxx>
#include <UTL_BaseMid.h>

#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!

#include <boost/filesystem.hpp>
#include <boost/utility/string_view.hpp>
#include <boost/algorithm/string.hpp>
#include "common/idelib_wx/IconSupport.h"
#include "GetVisibleObjectPointers.h"

namespace fs = boost::filesystem;

// WX_DEFINE_OBJARRAY(AppLibArray);

AppLibCache globalAppLibCache; // cache of application library objects in the system

using namespace std;

const int APP_LIB_BORDER = 3;
const int APP_LIB_SPACER = 1;

wxString LIST_DOUBLE_CLICK_PROMPT = wxT("<Double click to edit>");
extern ev_ExprDisplayMode getDisplayMode() ;
extern int getSiteNumber();

wxString DOT_MESSAGE=wxT("The path to this Application Library object is used for \".\" and currently resolves to:  ");

/// would be nice to just use the alo's version driectly.
wxString getLoadFromPath( UTL_ApplicationLibrary * alo ) 
{
  if(!UnisonCanAccessSharedMemory())
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if (frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return wxEmptyString;
  }
   SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
   if ( tryShmLock ) // is the semaphore avaliable?
   {
     wxString from = alo ? alo->getLoadFromFile() : wxEmptyString;
  
     if(!from.IsEmpty() )//&& ::wxFileExists(from))
     {
       from = ::wxPathOnly(from.c_str());
     }
     return from;
   }
   return wxEmptyString;
}

/// Convert the path to ve relative to the alo's UNA/UNO file's path
/// path is assumed to be the path NOT a fullfilename
wxString MakeRelativeToLoadFile( UTL_ApplicationLibrary * alo, const wxString& path)
{
  wxString result = path;
  if(alo)
  {
   wxString loadFromPath = getLoadFromPath( alo );

   EV_RefString to = resolvingPath( loadFromPath.c_str(), path.c_str());
   result = to.getSafeString();
  }

  if (result.IsEmpty())
  {
    result = "./";
  }
  return result;
}

/// Expand the given path using the loadFromPath (that is the alo's UNA/UNO file's path)
wxString MakeExpandedFromLoadFile( UTL_ApplicationLibrary * alo, const wxString& path)
{
  wxString result = path;
  if(alo)
  {
   wxString loadFromPath = getLoadFromPath( alo );
   EV_RefString to = expandingPath( path.c_str(),loadFromPath.c_str() );
   result = to.getSafeString();
  }

  if (result.IsEmpty())
  {
    result = "./";
  }
  return result;
}

/// Although wx provides some nice conversion methods, they interpret "." as current 
/// working directory. So, we'll use the enVision ones for now.
/// the wxFilename stuff assumes that directories are represented with a trailing '/'
/// calling functions should be sure to append one if not there
wxString ConvertFilePath(UTL_ApplicationLibrary * alo, wxString& originalString, bool convertToRelative)
{
  wxFileName filename = originalString;
  wxString convertedString = originalString;
  bool isFile = !filename.IsDir(); // Carefull: if this doesn't end in a '/', then it is considered a file!

  wxString path = isFile ? ::wxPathOnly(originalString) : originalString;
  if(convertToRelative)
  {
    convertedString = MakeRelativeToLoadFile(alo, path);
  }
  else
  {
    convertedString = MakeExpandedFromLoadFile(alo, path);
  }

  // recombine the converted path with the filename is this was a file
  if (isFile)
  {
    if (convertedString.Last() != '/')
    {
      convertedString += "/";
    }
    convertedString += filename.GetFullName(); // put the filename back on
  }
  return convertedString;
}



//********************************************************************************************************************//
//
//                                                  A p p    L i b    C a c h e
//
//********************************************************************************************************************//

void AppLibElement::clear()
{
  m_alo = NULL;
  m_needsCompile = false;
  m_needsReload = false;
  m_isOptimized = true;
  m_lastUpdate = 0;
  m_files.Empty();
  m_destSources.clear();
  m_filesToMonitor.clear();
}

void AppLibElement::FillFiles()
{
  if (!m_alo)
      return;

  m_files.Empty();

  //------------------------------------------------------------
  // Setup the load in path for this application library object display
  //------------------------------------------------------------
  wxFileName defaultALOPath;
  defaultALOPath.Assign(getLoadFromPath(m_alo));

  int max_group_files = m_alo->getNumSourceFiles();
  for(int ss = 0; ss < max_group_files; ss++)
  {     
    EV_RefString srcRefString = m_alo->getSourceFileFullname(ss, false);
    if(!srcRefString.isEmpty())
    {
      wxString sourceFilename = srcRefString.getSafeString();
      wxString filePath = ConvertFilePath(m_alo, sourceFilename, false);
      m_files.Add(filePath);
    }
  }
  int max_includes = m_alo->getNumIncludeFiles();

  for(int hh = 0; hh < max_includes; hh++)
  {     
    EV_RefString incRefString = m_alo->getIncludeFileFullname(hh);

    if(!incRefString.isEmpty())
    {
      wxString includeFilename = incRefString.getSafeString();
      m_files.Add(ConvertFilePath(m_alo, includeFilename, false));
    }
  }
}

AppLibElement::~AppLibElement()
{
  clear();
}

// caller must call for semaphore
AppLibElement::AppLibElement(UTL_ApplicationLibrary*bs)
  : m_alo(bs)
  , m_needsCompile(false)
  , m_isOptimized(true)
  , m_needsReload(false)
  , m_lastUpdate()
{
  Refresh();
  // Call this to init m_needsCompile based on status of .o vs sources
  CheckIfNeedsRecompileChanged();
}

namespace
{
  std::vector<std::string> parseDFiles(std::string const & base, std::vector<std::string> const & sources)
  {
    std::vector<std::string> ret;

    for(auto && source : sources)
    {
      std::string filename = source + ".d";
      std::ifstream strm(filename);
      if (!strm)
        continue;

      std::string line;
      while(std::getline(strm, line))
      {
        if (line.size() < 2 || line[0] != ' ')
          continue;

        boost::string_view str = line;
        str.remove_prefix(1);
        
        auto pos = str.rfind("\\");
        if (pos != std::string::npos)
          str.remove_suffix(2);
        
        fs::path path = str.to_string();
        if (path.is_relative())
          path = fs::path(base) / path;
        boost::system::error_code ec; // needed so fs::exists doesn't throw exception
        if (!fs::exists(path, ec))
          continue;
        ret.push_back(path.string());
      }
    }

    return ret;
  }
}

bool AppLibElement::CheckIfNeedsRecompileChanged()
{
  // If we already know we need recompiling, then it hasn't changed
  if (m_needsCompile)
    return false;

  for(auto && file : m_filesToMonitor)
  {
    // Ignore files inside the build
    if (boost::starts_with(file, "/opt/ltx/releases"))
      continue;
    fs::path path = file;
    try
    {
      // If any of the files are missing, assume we need to recompile
      // as the .d file is out of date
      boost::system::error_code ec; // needed so fs::exists doesn't throw exception
      if (!fs::exists(path, ec))
      {
        m_needsCompile = true;
        return true;
      }

      std::time_t lastWrite = fs::last_write_time(path);
      if (lastWrite > m_lastUpdate)
      {
        m_needsCompile = true;
        return true;
      }
    }
    // Ignore permission errors, etc
    catch(...)
    {
    }

  }
  return false;
}

// caller must call for semaphore
void AppLibElement::Refresh()
{
  if (!m_alo)
    return;

  m_isOptimized = m_alo->isLibraryTypeOptimized();
  m_needsCompile = m_alo->needCompilation();
  m_needsReload = m_alo->needReloading();
  m_destSources = m_alo->getSourceDestPaths();
  m_filesToMonitor = parseDFiles(m_alo->getPathToRunMakefileFrom(), m_destSources);

  // Figure out the last write time for each .o, store the latest
  // (assume any files older than that time already caused the rebuild)
  for(auto && source : m_destSources)
  {
    fs::path path = source + ".ii.o";
    try
    {
      // If the .o isn't found, we need to build
      boost::system::error_code ec; // needed so fs::exists doesn't throw exception
      if (!fs::exists(path, ec))
      {
        m_needsCompile = true;
        continue;
      }
      std::time_t lastWrite = fs::last_write_time(path);
      if (lastWrite > m_lastUpdate)
        m_lastUpdate = lastWrite;
    }
    // We'll ignore cases where we can't access files (permission denied, etc)
    catch(...)
    {
    }
  }
  FillFiles();
}

AppLibCache::~AppLibCache() 
{
  emptyCache();
}

void AppLibCache::emptyCache()
{
  int max_sym = m_symbolArray.GetCount();
  for(int ii = 0; ii < max_sym; ii++)
  {
    // val said I didn't need to do this, but experience and the documentaion say otherwise
    BaseSymbol** bs = m_symbolArray.Detach(0); // don't have to advance the index as it smushes for us.
    delete bs;
  }
  int max_lib = m_appLibArray.size();
  for(int ii = 0; ii < max_lib; ii++)
  {
    // val said I didn't need to do this, but experience and the documentaion say otherwise
    std::shared_ptr<AppLibElement> el = m_appLibArray.front(); // don't have to advance the index as it smushes for us.
    m_appLibArray.erase(m_appLibArray.begin()); // don't have to advance the index as it smushes for us.
    if(el)
        el.reset();
  }

  m_symbolArray.Empty();
  m_appLibArray.clear();
}

// caller must get the semaphore before calling
void AppLibCache::rebuildObjectArray()
{
  emptyCache();

  int numobj = TR_GetNumOfNames( EV_APPL_LIB, NULL, NULL, true );
  if( numobj > 0 )
  {
    BaseSymbol** base_list = new BaseSymbol*[ numobj ];
    memset( base_list, 0, sizeof( BaseSymbol* ) * numobj );

    numobj = EV_GetObjectPtrList( base_list, numobj, EV_APPL_LIB, NULL, true );
    for(int ii = 0 ; ii < numobj; ii++ )
    {
      UTL_ApplicationLibrary * alo = (UTL_ApplicationLibrary*)base_list[ii];
      if (alo)
      {
        m_symbolArray.Add(alo);
        std::shared_ptr<AppLibElement> el = std::make_shared<AppLibElement>(alo);
        m_appLibArray.push_back(el);
      }
    }

    delete [] base_list;
  }
}

// rebuild the provided object.  
// caller must get the semaphore before calling
void AppLibCache::Refresh( BaseSymbol*bs)
{
  int idx = Contains(bs);
  if(idx != wxNOT_FOUND )
  {
    if(bs && bs->GetType() == EV_APPL_LIB)
    {
      std::shared_ptr<AppLibElement> el = GetCacheElement(idx);
      if(el)
      {
        el->Refresh();
      }
    }
  }
}

// rebuild the list of objects first if true. Otherwise just rebuild the needsCompile 
// caller must get the semaphore before calling
void AppLibCache::Refresh( bool rebuildObjects)
{
  if (rebuildObjects)
    rebuildObjectArray();

  int num = m_symbolArray.GetCount();
  for(int ii = 0; ii < num; ii++)
  {
    BaseSymbol *bs = m_symbolArray[ii];
    if(bs && bs->GetType() == EV_APPL_LIB)
    {
      std::shared_ptr<AppLibElement> el = GetCacheElement(ii);
      if(el)
      {
        el->Refresh();
      }
    }
  }
}

bool AppLibCache::CheckIfAnyNeedCompilingChanged()
{
  bool ret = false;
  int num = m_appLibArray.size();
  for(int ii = 0; ii < num; ii++)
  {
    std::shared_ptr<AppLibElement> el = GetCacheElement(ii);
    if(!el)
      continue;
    ret |= el->CheckIfNeedsRecompileChanged();
  }
  return ret;
}

// doesn't need semaphore
std::shared_ptr<AppLibElement> AppLibCache::GetCacheElement(int idx)
{
  if(idx >= 0  && idx < m_appLibArray.size())
   {
     return m_appLibArray.at(idx);
   }
  return NULL;
}

// doesn't need semaphore
void AppLibCache::SearchFiles (grep_engine* grepper, wxDialog *watchDlog)
{
  int num = m_appLibArray.size();
  for(int ii = 0; ii < num && grepper !=NULL && watchDlog != NULL && watchDlog->IsShown(); ii++)
  {
    std::shared_ptr<AppLibElement> el = GetCacheElement(ii);
    if(el)
    {
      wxArrayString& files = el->GetAllFiles();
      int num_files = files.GetCount();
      for (int nn = 0; nn < num_files; nn++)
      {
        grepper->grep_file(files[nn]);
      }
    }
  }
}

// doesn't need semaphore
void AppLibCache::GetAllFileNames ( wxArrayString& fileNames )
{
  int num = m_appLibArray.size();
  for(int ii = 0; ii < num; ii++)
  {
    std::shared_ptr<AppLibElement> el = GetCacheElement(ii);
    if(el)
    {
      wxArrayString& files = el->GetAllFiles();
      int num_files = files.GetCount();
      for (int nn = 0; nn < num_files; nn++)
      {
          fileNames.Add(files[nn]);
      }
    }
  }
}

/// returns index where base symbol is stored or wxNOT_FOUND if not there
// doesn't use a semaphore as it reads the cached status
int AppLibCache::Contains(BaseSymbol*bs)
{
  return ewBaseSymbolIndex(m_symbolArray, bs);
}

// doesn't use a semaphore as it reads the cached status
bool AppLibCache::NeedsCompile(BaseSymbol*bs)
{
  int index = ewBaseSymbolIndex(m_symbolArray, bs);
  std::shared_ptr<AppLibElement> el = GetCacheElement(index);
  if(el)
  {
    return el->NeedsCompile();
  }
  return false;
}

// doesn't use a semaphore as it reads the cached status
bool AppLibCache::NeedsCompile(int index)
{
  std::shared_ptr<AppLibElement> el = GetCacheElement(index);
  if(el)
  {
    return el->NeedsCompile();
  }
  return false;
}

// doesn't use a semaphore as it reads the cached status
bool AppLibCache::IsOptimized(BaseSymbol*bs)
{
  int index = ewBaseSymbolIndex(m_symbolArray, bs);
  std::shared_ptr<AppLibElement> el = GetCacheElement(index);
  if(el)
  {
    return el->IsOptimized();
  }
  return false;
}

void AppLibCache::CopyBaseSymbolArray(ewBaseSymbolArray& dest, bool needsCompileOnly)
{
  dest.Empty();
  if(needsCompileOnly)
  {
    int num_objects = m_symbolArray.GetCount();
    for(int ii = 0; ii < num_objects; ii++)
    {
      if(NeedsCompile(ii))
      {
        dest.Add(m_symbolArray[ii]);
      }
    }
  }
  else 
  {
    dest = m_symbolArray;
  }
}



// caller must get the semaphore before calling
void AppLibCache::AddLibraryStatus(BaseSymbol*bs)
{
  int index = ewBaseSymbolIndex(m_symbolArray, bs);
  if(index == wxNOT_FOUND)
  {
    UTL_ApplicationLibrary *alo =(UTL_ApplicationLibrary*)bs;
    m_symbolArray.Add(alo);
    std::shared_ptr<AppLibElement> el = std::make_shared<AppLibElement>(alo);
    m_appLibArray.push_back(el);
  }
  else
  {
    std::shared_ptr<AppLibElement> el = GetCacheElement(index);
    if(el)
    {
      el->Refresh();
    }
  }
}

// doesn't use a semaphore as it reads the cached status
void AppLibCache::RemoveLibraryStatus(BaseSymbol*bs)
{
  int idx = ewBaseSymbolIndex(m_symbolArray, bs);
  if(idx != wxNOT_FOUND)
  {
    m_symbolArray.Detach(idx);

    auto tmp = m_appLibArray.at(idx);
    m_appLibArray.erase(m_appLibArray.begin() + idx);
    tmp.reset();
  }
}


// caller must have the semaphore
void AppLibCache::SetLibraryType(ewBaseSymbolArray& baseSymbolArray, bool isOptimized)
{
  int max_bs = baseSymbolArray.GetCount();
  for(int ii = 0; ii < max_bs; ii++)
  {
    BaseSymbol * bs =   baseSymbolArray[ii];
    int idx = ewBaseSymbolIndex(m_symbolArray,bs);
    if(idx != wxNOT_FOUND && bs->GetType() == EV_APPL_LIB)
    {
      UTL_ApplicationLibrary * alo = (UTL_ApplicationLibrary*)bs;
      bool needsCompile = alo->setLibraryType(isOptimized);

      std::shared_ptr<AppLibElement> el = GetCacheElement(idx);
      if(el)
          el->Refresh();
    }
  }
}

// caller must have the semaphore
void AppLibCache::SetLibraryType(bool isOptimized) // sets them all
{
  int max_bs = m_symbolArray.GetCount();
  for(int idx = 0; idx < max_bs; idx++)
  {
    UTL_ApplicationLibrary * alo = (UTL_ApplicationLibrary*)m_symbolArray[idx];
    if(alo && alo->GetType() == EV_APPL_LIB)
    {
      bool needsCompile = alo->setLibraryType(isOptimized);

      std::shared_ptr<AppLibElement> el = GetCacheElement(idx);
      if(el)
      {
        el->Refresh();
      }
    }
  }
}

/// @warn REQUIRED to establish the focus control
BEGIN_EVENT_TABLE ( AppLibWindow, wxPanel )
EVT_SET_FOCUS(              AppLibWindow::OnFocusWindow)  // who has the focus?
EVT_FIND( wxID_ANY,         AppLibView::OnFind )  // find implementation
EVT_FIND_NEXT(wxID_ANY,     AppLibView::OnFind )
EVT_FIND_CLOSE(wxID_ANY,    AppLibView::OnFind ) 
//EVT_SIZE(           AppLibWindow::OnSize )
EVT_MENU_RANGE (IDE_UNSO_ABSOLUTE_PATH, IDE_UNSO_RELATIVE_PATH, AppLibWindow::OnCommand )
END_EVENT_TABLE ()

/**
*                  A P P  L I B  O B J E C T    W I N D O W
*/

AppLibWindow::AppLibWindow(ewView *vv, wxWindow *parentTab, bool tooltipEnable,  signed int tooltipDelay,
                           const wxPoint& pos, const wxSize& size, signed int )
: UnisonPanel (vv, parentTab, wxID_ANY, pos, size, wxTAB_TRAVERSAL | wxNO_BORDER, wxString(wxT("AppLibEditor"))),
m_imageList(NULL), m_oldSize(wxDefaultSize), _contextControl(NULL)
{
  initWidgets();

  AppLibDocument *tdoc = (AppLibDocument *) m_view->GetDocument();

  //////////////////////////////////////////////////////////////////
  //////////////////    Main Panel is this    //////////////////////
  //////////////////////////////////////////////////////////////////

  wxBoxSizer *mainSizer = new wxBoxSizer( wxVERTICAL); 
  mainSizer->AddSpacer(14);

  //////////////////////////////////////////////////////////////////
  //////////////            AppLib  Main Panel          ////////////
  //////////////////////////////////////////////////////////////////
  m_notebook = new wxNotebook(this, wxID_ANY, wxDefaultPosition, wxDefaultSize/*GetClientSize()*/, wxNB_TOP);// 2009-08-04 MEM 126336
  disableRightClick(m_notebook); // MEM 2009-04-20 Added so the default notebook tab context menu doesn't show

  mainSizer->Add(m_notebook, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand());

  //////////////////////////////////////////////////////////////////
  //////////////               First Page               ////////////
  //////////////////////////////////////////////////////////////////
 wxPanel * firstPage = createFirstPage(m_notebook);
 firstPage->Connect(firstPage->GetId(), wxEVT_CHILD_FOCUS,
                        wxChildFocusEventHandler(AppLibWindow::OnChildFocus),(wxObject*) NULL,this);
  disableRightClick(firstPage);
  m_notebook->AddPage(firstPage, wxT("Output Paths"), true);
   
  //////////////////////////////////////////////////////////////////
  //////////////              Second Page               ////////////
  //////////////////////////////////////////////////////////////////
   wxPanel * secondPage = createSecondPage(m_notebook);
   m_notebook->AddPage(secondPage, wxT("Files"));
   secondPage->Connect(secondPage->GetId(), wxEVT_CHILD_FOCUS,
                       wxChildFocusEventHandler(AppLibWindow::OnChildFocus),(wxObject*) NULL,this);
   disableRightClick(secondPage);

  //////////////////////////////////////////////////////////////////
  //////////////              Third Page               ////////////
  //////////////////////////////////////////////////////////////////
  wxPanel * thirdPage = createThirdPage(m_notebook);
  m_notebook->AddPage(thirdPage, wxT("Compiler and Linker"));
  thirdPage->Connect(thirdPage->GetId(), wxEVT_CHILD_FOCUS,
                      wxChildFocusEventHandler(AppLibWindow::OnChildFocus),(wxObject*) NULL,this);
  disableRightClick(thirdPage);

  //////////////////////////////////////////////////////////////////
  //////////////              Fourth  Page               ////////////
  //////////////////////////////////////////////////////////////////
  wxPanel * fourthPage = createFourthPage(m_notebook);
  m_notebook->AddPage(fourthPage, wxT("Include Paths"));
  fourthPage->Connect(fourthPage->GetId(), wxEVT_CHILD_FOCUS,
                      wxChildFocusEventHandler(AppLibWindow::OnChildFocus),(wxObject*) NULL,this);
  disableRightClick(fourthPage);



  //////////////////////////////////////////////////////////////////
   //////////////              Fifth  Page               ////////////
   //////////////////////////////////////////////////////////////////
   wxPanel * fifthPage = createFifthPage(m_notebook);
   m_notebook->AddPage(fifthPage, wxT("Dependencies"));
   fifthPage->Connect(fifthPage->GetId(), wxEVT_CHILD_FOCUS,
                       wxChildFocusEventHandler(AppLibWindow::OnChildFocus),(wxObject*) NULL,this);
   disableRightClick(fifthPage);

  // fifthPage->Hide(); // 131076, Hide this page until lib naming/TV issue is fixed.

  //////////////////////////////////////////////////////////////////
  //////////////////        Finish It        //////////////////////
  //////////////////////////////////////////////////////////////////
  SetSizerAndFit(mainSizer);
  SetMinSize(wxDefaultSize);// recover from fit call 2009-08-04 MEM 126336
  m_notebook->Layout();

  SetToolTipEnable(tooltipEnable, tooltipDelay);  
}


void AppLibWindow::OnChildFocus(wxChildFocusEvent& event)
{
 // wxLogMessage(wxT("AppLibWindow::OnChildFocus"));
  UnisonAuiChildFocusEvent(this);
  event.Skip(false);
}

void AppLibWindow::setToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay)
{
  if(parent)
  {  
    const wxWindowList children = parent->GetChildren();
    int num_children = children.GetCount();
    for(int ii = 0; ii < num_children; ii++)
    {
      setToolTipEnable(children[ii], tooltipEnable, tooltipDelay);
    }

    wxToolTip * tip = parent->GetToolTip();
    if(tip)
    {
      tip->Enable(tooltipEnable);
      tip->SetDelay(tooltipDelay);
    }
  }
}
void AppLibWindow::SetToolTipEnable(bool tooltipEnable, signed int tooltipDelay)
{
  setToolTipEnable(this, tooltipEnable, tooltipDelay);
}

void AppLibWindow::initWidgets()
{
      // all of the widgets go here
    m_notebook = NULL;

    // first page widgets
    m_unsoConfiguration = NULL;
    m_linkedFilename = NULL;
    m_linkedPathBrowser = NULL;    
    m_buildPath = NULL;
    m_buildPathButton = NULL;

    // second page widgets
    m_sourceFilesList = NULL;
    m_sourceFileAdd = NULL;
    m_sourceFileRemove = NULL;          

    m_includeFilesList = NULL;
    m_includeFileAdd = NULL;
    m_includeFileRemove = NULL; 

    // third page widgets
    m_compilerFlagsList = NULL;
    m_linkerFlagsList = NULL;
    m_linkerPathList = NULL;
    m_compilerFlagsUp = NULL;
    m_compilerFlagsDown = NULL;
    m_compilerFlagsDelete = NULL;
    m_linkerFlagsUp = NULL;
    m_linkerFlagsDown = NULL;
    m_linkerFlagsDelete = NULL;
    m_linkerSearchUp = NULL;
    m_linkerSearchDown = NULL;
    m_linkerSearchAdd = NULL;
    m_linkerSearchRemove = NULL;          


    // fourth page widgets
    m_includesList = NULL;
    m_includeDirsAdd = NULL;
    m_includeDirsRemove = NULL;          
    m_includeDirsUp = NULL;
    m_includeDirsDown = NULL; 

    // fifth page widgets
    m_dependentList = NULL;
    m_dependentAdd = NULL;
    m_dependentRemove = NULL;          
    m_dependentUp = NULL;
    m_dependentDown = NULL;
}

//////////////////////////////////////////////////////////////////
//////////////    R E M O V E   R I G H T  C L I C K    //////////
//////////////////////////////////////////////////////////////////

void AppLibWindow::IgnoreRightClick(wxMouseEvent& event)
{
  if(event.ButtonDown(wxMOUSE_BTN_RIGHT))
  {
    event.Skip(false);
    event.StopPropagation();
  }
}

// temporarily turning off the default context menu since this behavior is not yet defined.
void AppLibWindow::disableRightClick(wxWindow * control)
{
  if(control)
  {
    control->Connect(control->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler( AppLibWindow::IgnoreRightClick), NULL, this);
  }
}

wxPanel * AppLibWindow::createFirstPage(wxNotebook *notebook)
{
  wxPanel *page = new wxPanel(notebook, wxID_ANY);
  wxBoxSizer *pageSizer = new wxBoxSizer(wxVERTICAL);
  pageSizer->AddSpacer(5);// 2009-08-04 MEM 126336 

  /// start with the configuration option menu
  wxString libraryTypeChoices[] = { "Optimized", "Debug"};
  wxBoxSizer *tmpHSizer = new wxBoxSizer(wxHORIZONTAL);
  wxStaticText * libraryTypeLabel = new wxStaticText(page, wxID_ANY, wxT("Library Type:"));
  tmpHSizer->Add(libraryTypeLabel,  wxSizerFlags(0).Align(wxALIGN_LEFT).Border());
  m_unsoConfiguration = new wxChoice(page, wxID_ANY, wxDefaultPosition, wxDefaultSize, 2, libraryTypeChoices, 0);
  m_unsoConfiguration->Enable(true);
  tmpHSizer->AddSpacer(5);

  tmpHSizer->Add(m_unsoConfiguration,  wxSizerFlags(0).Align(wxALIGN_RIGHT));
  pageSizer->Add(tmpHSizer, wxSizerFlags().Align(wxALIGN_CENTER_VERTICAL).Border());
  m_unsoConfiguration->Connect(m_unsoConfiguration->GetId(), wxEVT_COMMAND_CHOICE_SELECTED, 
                               wxCommandEventHandler (AppLibWindow::OnChoiceChanged), NULL, this );
  pageSizer->AddSpacer(5);


  m_dotText = new wxTextCtrl(page, wxID_ANY, DOT_MESSAGE, wxDefaultPosition, wxDefaultSize,
                                          wxBORDER_NONE|wxTE_READONLY|wxTE_MULTILINE|wxTE_WORDWRAP);
  disableRightClick(m_dotText);
  m_dotText->SetWindowStyleFlag(wxBORDER_NONE|wxTE_READONLY|wxTE_MULTILINE);
  m_dotText->SetBackgroundColour(page->GetBackgroundColour());
  pageSizer->Add(m_dotText,  wxSizerFlags(0).Expand().Align(wxALIGN_LEFT|wxALIGN_RIGHT).Border(wxLEFT|wxRIGHT, APP_LIB_BORDER));
  pageSizer->AddSpacer(5);

  // now get on with the rest of the page
  wxStaticText * label = new wxStaticText(page, wxID_ANY,wxT("Application Library Path:"));
  pageSizer->Add(label,  wxSizerFlags(0).Align(wxALIGN_LEFT).Border(wxLEFT, APP_LIB_BORDER));


  tmpHSizer = new wxBoxSizer(wxHORIZONTAL);
  m_linkedFilename = new FocusTextCtrl(page, wxID_ANY);
  m_linkedFilename->SetWindowStyle(wxTE_PROCESS_ENTER);
  disableRightClick(m_linkedFilename);

  m_linkedFilename->Connect(m_linkedFilename->GetId(), wxEVT_COMMAND_TEXT_ENTER, 
                                           wxCommandEventHandler (AppLibWindow::OnEnterKeyText), NULL, this );

  m_linkedFilename->Connect(m_linkedFilename->GetId(), wxEVT_KILL_FOCUS, 
                                            wxFocusEventHandler (AppLibWindow::OnFocusKillText), NULL, this );

  m_linkedFilename->Connect(m_linkedFilename->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler( AppLibWindow::OnContextMenu), NULL, this);

  tmpHSizer->Add(m_linkedFilename, wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border(wxLEFT, APP_LIB_BORDER));
  tmpHSizer->AddSpacer(4);
  m_linkedPathBrowser = new wxButton(page, wxID_ANY, wxT("Browse..."));
  m_linkedPathBrowser->Connect(m_linkedPathBrowser->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                               wxCommandEventHandler (AppLibWindow::OnSelectDirectory), NULL, this );
  disableRightClick(m_linkedPathBrowser);

  tmpHSizer->Add(m_linkedPathBrowser, wxSizerFlags(0));
  pageSizer->Add(tmpHSizer, wxSizerFlags(0).Expand().Border(wxRIGHT, APP_LIB_BORDER));

  pageSizer->AddSpacer(10);
  label = new wxStaticText(page, wxID_ANY,wxT("Build Path:"));
  pageSizer->Add(label,  wxSizerFlags(0).Align(wxALIGN_LEFT).Border(wxLEFT, APP_LIB_BORDER));

  tmpHSizer = new wxBoxSizer(wxHORIZONTAL);
  m_buildPath = new FocusTextCtrl(page, wxID_ANY);
  disableRightClick(m_buildPath);
  m_buildPath->Connect(m_buildPath->GetId(), wxEVT_COMMAND_TEXT_ENTER, 
                                           wxCommandEventHandler (AppLibWindow::OnEnterKeyText), NULL, this );

  m_buildPath->Connect(m_buildPath->GetId(), wxEVT_KILL_FOCUS, 
                                            wxFocusEventHandler (AppLibWindow::OnFocusKillText), NULL, this );
  m_buildPath->Connect(m_buildPath->GetId(), wxEVT_RIGHT_DOWN, wxMouseEventHandler( AppLibWindow::OnContextMenu), NULL, this);

  m_buildPath->SetWindowStyle(wxTE_PROCESS_ENTER);
  tmpHSizer->Add(m_buildPath, wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border(wxLEFT, APP_LIB_BORDER));
  tmpHSizer->AddSpacer(4);
  m_buildPathButton = new wxButton(page, wxID_ANY, wxT("Browse..."));
  m_buildPathButton->Connect(m_buildPathButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                               wxCommandEventHandler (AppLibWindow::OnSelectDirectory), NULL, this );
  disableRightClick(m_buildPathButton);
  tmpHSizer->Add(m_buildPathButton, wxSizerFlags(0));
  pageSizer->Add(tmpHSizer, wxSizerFlags(0).Expand().Border(wxRIGHT, APP_LIB_BORDER));
  page->SetSizerAndFit(pageSizer);
  page->SetMinSize(wxDefaultSize);// recover from fit call
  return page;
}
/// Splitter event handler. Always vetos the double click on splitter
/// and vetos the position change if it means it's less than 5.
void AppLibWindow::OnSplitterEvent(wxSplitterEvent& event)
{
  if(event.GetEventType() == wxEVT_COMMAND_SPLITTER_DOUBLECLICKED)
  {
    event.Veto();
    event.Skip(false);
  }
  else if(event.GetEventType() == wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGING)
  {
    if (event.GetSashPosition() < 5)
      event.Veto();
     event.Skip(false);
  }
  
}
wxPanel * AppLibWindow::createSecondPage(wxNotebook * notebook)
{
  AppLibView * alv = (AppLibView*)GetView();
  wxSize clientSize = notebook->GetClientSize();
  wxPanel *page = new wxPanel(notebook, wxID_ANY, wxDefaultPosition, clientSize);

  wxBoxSizer *pageSizer = new wxBoxSizer(wxVERTICAL);
  wxSplitterWindow * splitter = new wxSplitterWindow(page, wxID_ANY, wxDefaultPosition, clientSize, wxSP_3D);
  splitter->SetSashGravity(0.5);
  splitter->Connect(splitter->GetId(), wxEVT_COMMAND_SPLITTER_DOUBLECLICKED,
                    wxSplitterEventHandler(AppLibWindow::OnSplitterEvent), NULL, this);
  splitter->Connect(splitter->GetId(), wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGING,
                     wxSplitterEventHandler(AppLibWindow::OnSplitterEvent), NULL, this);

  // all of this code is intended to allow the splitter to determine the size initial size of its 
  // contents and set the intial sash position to a reasonable 1/2 ish postion. Changing the order
  // of this can cause problems in the intial display
  clientSize.SetHeight(clientSize.y / 2);

  pageSizer->Add(splitter, wxSizerFlags(1).Expand());
  wxPanel *topWindow = new wxPanel(splitter, wxID_ANY, wxDefaultPosition, clientSize);
  wxBoxSizer *windowSizer = new wxBoxSizer(wxVERTICAL);
  
  m_sourceFilesList = new AppLibFileListCtrl ( topWindow, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                           wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
                                           | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
                                           GetView());  
  m_sourceFilesList->Show();
  windowSizer->Add(m_sourceFilesList,  wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border());
  alv->SetSourceFilesListId(m_sourceFilesList->GetId());

  wxGridSizer * gridSizer = new wxGridSizer(1, 2, APP_LIB_BORDER, APP_LIB_BORDER);
  m_sourceFileAdd = new wxButton(topWindow, wxID_ANY, wxT("Add Source..."));
  m_sourceFileAdd->Connect(m_sourceFileAdd->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                               wxCommandEventHandler (AppLibWindow::OnFileButton), NULL, this );
  disableRightClick(m_sourceFileAdd);
  gridSizer->Add(m_sourceFileAdd, wxSizerFlags(0));
  m_sourceFileRemove = new wxButton(topWindow, wxID_ANY, wxT("Remove Source"));
  m_sourceFileRemove->Connect(m_sourceFileRemove->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                               wxCommandEventHandler (AppLibWindow::OnFileButton), NULL, this );
  disableRightClick(m_sourceFileRemove);
  m_sourceFileRemove->SetToolTip(wxT("Remove selected source files from the list"));

  gridSizer->Add(m_sourceFileRemove, wxSizerFlags(0));
  windowSizer->Add(gridSizer, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL).Border());
  topWindow->SetSizerAndFit(windowSizer);
  topWindow->SetMinSize(wxDefaultSize);// recover from fit call

  wxPanel *bottomWindow = new wxPanel(splitter, wxID_ANY, wxDefaultPosition, clientSize);
  windowSizer = new wxBoxSizer(wxVERTICAL);
  m_includeFilesList = new AppLibFileListCtrl ( bottomWindow, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                            wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
                                            | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
                                            GetView());  
  m_includeFilesList->Show();
  windowSizer->Add(m_includeFilesList,  wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border());
  alv->SetIncludeFilesListId(m_includeFilesList->GetId());

  gridSizer = new wxGridSizer(1, 2, APP_LIB_BORDER, APP_LIB_BORDER);
  m_includeFileAdd = new wxButton(bottomWindow, wxID_ANY, wxT("Add Include..."));
  m_includeFileAdd->Connect(m_includeFileAdd->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                               wxCommandEventHandler (AppLibWindow::OnFileButton), NULL, this );
  disableRightClick(m_includeFileAdd);
  gridSizer->Add(m_includeFileAdd, wxSizerFlags(0));
  m_includeFileRemove = new wxButton(bottomWindow, wxID_ANY, wxT("Remove Include"));
  m_includeFileRemove->Connect(m_includeFileRemove->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                               wxCommandEventHandler (AppLibWindow::OnFileButton), NULL, this );
  disableRightClick(m_includeFileRemove);
  m_includeFileRemove->SetToolTip(wxT("Remove selected include files from the list"));

  gridSizer->Add(m_includeFileRemove, wxSizerFlags(0));
  windowSizer->Add(gridSizer, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL).Border());
  bottomWindow->SetSizerAndFit(windowSizer);
  bottomWindow->SetMinSize(wxDefaultSize);// recover from fit call


  topWindow->SetInitialSize(clientSize);
  topWindow->SetMinSize(wxDefaultSize);// recover from fit call
 
  bottomWindow->SetInitialSize(clientSize);
  bottomWindow->SetMinSize(wxDefaultSize);// recover from fit call

  splitter->SplitHorizontally(topWindow, bottomWindow);
  splitter->SetSashPosition(clientSize.y);
  // end of intial sash position code

  page->SetSizerAndFit(pageSizer);
  page->SetMinSize(wxDefaultSize); // recover from fit call
  return page;
}


UTL_ApplicationLibrary * AppLibWindow::GetContext()
{
  if(m_view == NULL || m_view->GetDocument() == NULL){
    return NULL;
  }

  AppLibDocument *tdoc = (AppLibDocument *) m_view->GetDocument();
  return tdoc->GetObject();
}

void AppLibWindow::OnChoiceChanged(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && m_unsoConfiguration && 
     eventobject->IsKindOf(CLASSINFO(wxChoice)) 
     && eventobject->GetId() == m_unsoConfiguration->GetId())
  {
    AppLibView *view = (AppLibView*)GetView();
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(!UnisonCanExecGhost() || UnisonCompileInProcess())
    {
      if (frame)frame->SetStatusText(wxT("Cannot change the library state while the system is busy"));

      // can't veto this... so set it back to current value
      m_unsoConfiguration->SetSelection(event.GetSelection() == LIB_IS_OPTIMIZED);
      m_unsoConfiguration->Update();// redraw this immediately
      return;
    }
    UTL_ApplicationLibrary * alo = GetContext();
    if(frame && frame->GetSettings() && alo && view)
    {
      int answer = wxID_OK;
      bool auto_save_check = frame->GetSettings()->GetBool("/Browser/AutoCompile");  
      if(!auto_save_check)
      {
        wxString msg = wxT("Changing the library build type requires a rebuild \n"\
                           "and reload of the library. Ok to continue?");
        answer = LtxDontAskDialog (frame, wxT("Warning"), msg, wxT("/Browser/AutoCompile"));
      }

      if(answer == wxID_OK)
      {
        SharedMemory::lock shmLock;
        ewDocManager * docManager = frame->GetDocManager();
        IdeCompileDocument *compileme = (IdeCompileDocument *)docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );

        if(compileme == NULL) // create and initialize the service
        {
          compileme = (IdeCompileDocument *) docManager->CreateService( "Compile", wxDOC_SILENT, 0 );
          compileme->SetFrame( frame ); 
        }
        ewBaseSymbolArray baseArray;
        baseArray.Add(alo);

        globalAppLibCache.SetLibraryType(baseArray, event.GetSelection() == LIB_IS_OPTIMIZED);
        view->DoUpdateViews(); // update before we take off

        if (compileme) 
        {
          compileme->Build(baseArray, true);
        }
      }
      else 
      {
        SetLibraryType(globalAppLibCache.IsOptimized(alo));
      }
    }
    if(view)
    {
      view->SetObject(alo, AL_CONFIG_CHANGED);
    }
  }
}

int AppLibWindow::dirButtonToText(int buttonId)
{
  if(buttonId == m_buildPathButton->GetId())
  {
    return m_buildPath->GetId();
  }
  else if(buttonId == m_linkedPathBrowser->GetId())
  {
    return m_linkedFilename->GetId();
  }
  return -1;
}
void AppLibWindow::OnEnterKeyText(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && m_unsoConfiguration && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)))
  {
    wxTextCtrl * textControl = (wxTextCtrl*)eventobject;
    wxString path = textControl->GetValue();
    // the entry is being typed in. Do not convert the string
    setDirectory(textControl->GetId(), path);
  }
}

void AppLibWindow::OnContextMenu(wxMouseEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && event.ButtonDown(wxMOUSE_BTN_RIGHT))
  {
    showTextContextMenu(eventobject);    
  }
}

/// determines the availability of the specific menu items for the first page's text widget
void AppLibWindow::showTextContextMenu(wxWindow*win)
{
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  if(!canAccessSharedMemory || win == NULL){return;}

  _contextControl = NULL;

  if(win->GetId() == m_linkedFilename->GetId() || win->GetId() == m_buildPath->GetId())
  {
    // so that we will know which control in the OnCommand
    _contextControl = (FocusTextCtrl*)win;

    wxMenu menu;
    menu.SetTitle (_T("Path Options"));
    wxMenuItem* absoluteItem = menu.Append( IDE_UNSO_ABSOLUTE_PATH, _T("Make Absolute"));
    wxMenuItem* relativeItem = menu.Append( IDE_UNSO_RELATIVE_PATH, _T("Make Relative"));

    wxString itemText = _contextControl->GetValue();
    if(itemText.IsEmpty())
    {
      itemText = "./";
    }
    bool isAbsolute = ::wxIsAbsolutePath(itemText);

    absoluteItem->Enable(!isAbsolute);
    relativeItem->Enable(isAbsolute);

    // if the coordinates are not specificed, the current mouse cursor position is used
    PopupMenu(&menu);
  }
}

void AppLibWindow::OnFocusKillText(wxFocusEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && m_unsoConfiguration && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)))
  {
    wxTextCtrl * textControl = (wxTextCtrl*)eventobject;
    if(textControl->IsModified())
    {
      wxString path = textControl->GetValue();
      // either they typed in the string or the string was already entered. don't convert
      setDirectory(textControl->GetId(), path);
      textControl->DiscardEdits(); // clear the modified flag
    }
  }
}
AppLibListCtrl* AppLibWindow::listIdToListControl(int listId)
{
  AppLibListCtrl*listCtrl = ( AppLibListCtrl*)FindWindowById (listId );
  return listCtrl;
}


AppLibListCtrl* AppLibWindow::buttonIdToListControl(int buttonId)
{
  if(buttonId == m_compilerFlagsDown->GetId() || buttonId == m_compilerFlagsUp->GetId() || buttonId == m_compilerFlagsDelete->GetId())
  {
    return m_compilerFlagsList;
  }
  else if(buttonId == m_linkerFlagsDown->GetId() || buttonId == m_linkerFlagsUp->GetId() || buttonId == m_linkerFlagsDelete->GetId())
  {
    return m_linkerFlagsList;
  }
  else if(buttonId == m_linkerSearchUp->GetId() || buttonId == m_linkerSearchDown->GetId() || buttonId == m_linkerSearchRemove->GetId())
  {
    return m_linkerPathList;
  }
  else if(buttonId == m_includeDirsUp->GetId() || buttonId == m_includeDirsDown->GetId() || buttonId == m_includeDirsRemove->GetId())
  {
    return m_includesList;
  }
  else if(buttonId == m_dependentUp->GetId() || buttonId == m_dependentDown->GetId() || buttonId == m_dependentRemove->GetId())
  {
    return m_dependentList;
  }
  else if(buttonId == m_unsoUp->GetId() || buttonId == m_unsoDown->GetId() || buttonId == m_unsoRemove->GetId())
   {
     return m_unsoList;
   }
  return NULL;
}

void AppLibWindow::OnMoveUpButton(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)) )
  {
    // since there is no way to do this via the user data... 
    AppLibListCtrl *alctrl = buttonIdToListControl(eventobject->GetId());
    if (alctrl) alctrl->MoveSelected(-1);
  }
}


void AppLibWindow::OnMoveDownButton(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)) )
  {
    // since there is no way to do this via the user data... 
    AppLibListCtrl *alctrl = buttonIdToListControl(eventobject->GetId());
    if (alctrl) alctrl->MoveSelected(1);
  }
}

void AppLibWindow::OnDeleteButton(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)) )
  {
    // since there is no way to do this via the user data... 
    AppLibListCtrl *alctrl = buttonIdToListControl(eventobject->GetId());
    if (alctrl) removeSelectedItems(alctrl->GetId());
  }
}

void AppLibWindow::OnLibraryButton(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)))
  {
    if(eventobject->GetId() == m_dependentAdd->GetId())
    {
      int listId = GetDependentListId();

      wxArrayString arrytypes;

      wxString typeName = ewObjectTypeName(EV_APPL_LIB);
      arrytypes.Add(typeName);

      wxArrayString objectList;
      wxString seed = wxEmptyString;
      ewFindObjectName2( this, arrytypes, objectList, seed, false, true);
      addItems(listId,objectList, true);
    }
    else if(eventobject->GetId() == m_dependentRemove->GetId())
    {
      int listId = GetDependentListId();
      // go figure out who is selected and remove them
      removeSelectedItems(listId);
    }

    else if(eventobject->GetId() == m_unsoAdd->GetId())
     {
       int listId = GetUnsoListId();

       wxArrayString unsoArray;

       // show new dialog here.
       if(DoUnsoDialog(unsoArray))
       {
         addItems(listId, unsoArray, true);
       }
    }
    else if(eventobject->GetId() == m_unsoRemove->GetId())
    {
      int listId = GetUnsoListId();
      // go figure out who is selected and remove them
      removeSelectedItems(listId);
    }

  }
}

bool AppLibWindow::DoUnsoDialog(wxArrayString& unsoArray)
{
  static wxSize size(700,300);

  UnisonUnsoDialog dlog(this, wxT("Search Path Libraries"), size);
  SharedMemory::reverse_lock reverseShmLock;
  if (dlog.ShowModal() == wxID_OK)
  {
    // get the settings from the dialog and add them to the passed in array
    dlog.GetSelections(unsoArray);
    return true;
  }
  return false;
}

void AppLibWindow::OnFileButton(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)))
  {
    if(eventobject->GetId() == m_sourceFileAdd->GetId() || eventobject->GetId() == m_includeFileAdd->GetId())
    {
      wxString startingDir = GetLastVisitedDirectory();

      int listId = GetSourceFilesListId();
      wxString extension = wxT(".c;.cxx;.cpp;.cc;");  // hnalband: SPR156507 - was ".cpp".
      wxString defaultExt = wxT(".cpp");
      wxString filter = wxT("Source Files (*.cpp;*.cxx;*.c;*.cc)|*.cpp;*.cxx;*.c;*.cc");  // hnalband: SPR156507 - was "Source Files (*.cpp)|*.cpp".
      if(eventobject->GetId() == m_includeFileAdd->GetId())
      {
        filter = wxT("Include Files (*.h;*.hxx;*.hpp;*.hh)|*.h;*.hxx;*.hpp;*.hh");  // hnalband: SPR156507 - was "Include Files (*.h)|*.h".
        extension = wxT(".h;.hxx;.hpp;.hh;");  // hnalband: SPR156507 - was ".h".
        defaultExt = wxT(".h");
        listId = GetIncludeFilesListId();
      }

      wxLogNull MakeDirDlogShowUpFaster; // magic to stop spinning on missing links
      wxGenericFileDialog dfile(this, "Select file(s)", startingDir, wxEmptyString, 
                         filter,wxFD_MULTIPLE|wxFD_OPEN, 
                         wxDefaultPosition);
      SharedMemory::reverse_lock reverseShmLock;
      if(dfile.ShowModal() == wxID_OK)
      {
        wxArrayString fileArray;
        dfile.GetPaths(fileArray);
        //
        // create the file if it does not exist
        for (int i = 0; i < fileArray.GetCount(); i++)
        {
          if (!fileArray[i].IsEmpty() && !wxFileExists(fileArray[i]))
          {
            // concatenate the extension if this filename does not already end with the extension.
            wxString ext = fileArray[i].AfterLast('.');
            if (!ext.IsEmpty()) {
                ext.Prepend(".");
                ext.Append(";");
            }
            if (ext.IsEmpty() || extension.Find(ext) == wxNOT_FOUND)
                fileArray[i] += defaultExt;

            ofstream createFile(fileArray[i].c_str());
          }
        }
        // since these are coming in from the picker, convert them to relative
        addItems(listId,fileArray, true);
        AppLibListCtrl * listCtrl = listIdToListControl(listId);
        if(listCtrl)
        {
          listCtrl->SetSelectAll(false);
        }
        /// update the last visited
        if (fileArray.GetCount() > 0 &&
            !fileArray[0].IsEmpty()) 
        {
          SetLastVisitedDirectory(::wxPathOnly(fileArray[0]));
        }
      }
    }
    else if(eventobject->GetId() == m_sourceFileRemove->GetId())
    {
      // go figure out who is selected and remov them
      removeSelectedItems(m_sourceFilesList->GetId());
    }
    else if(eventobject->GetId() == m_includeFileRemove->GetId())
    {
      // go figure out who is selected and remov them
      removeSelectedItems(m_includeFilesList->GetId());
    }
    else if(eventobject->GetId() == m_includeDirsRemove->GetId())
    {
     // go figure out who is selected and remov them
     removeSelectedItems(m_includesList->GetId());
    }
    else if(eventobject->GetId() == m_linkerSearchRemove->GetId())
    {
     // go figure out who is selected and remov them
     removeSelectedItems(m_linkerPathList->GetId());
    }
    else if(eventobject->GetId() == m_includeDirsAdd->GetId() || eventobject->GetId() == m_linkerSearchAdd->GetId())
    {
      wxString startingDir = GetLastVisitedDirectory();
      int listId = GetLinkerPathListId();

      if(eventobject->GetId() == m_includeDirsAdd->GetId())
      {
        listId = GetIncludePathListId();
      }

      wxGenericDirDialog dfile(this, "Select a path", startingDir, wxDD_DEFAULT_STYLE);
      SharedMemory::reverse_lock reverseShmLock;
      if(dfile.ShowModal() == wxID_OK)
      {
        wxArrayString dirArray;
        dirArray.Add(dfile.GetPath());
        if(!dirArray[0].IsEmpty())
        {
          addItems(listId,dirArray,true);
          AppLibListCtrl * listCtrl = listIdToListControl(listId);
          if(listCtrl)
          {
            listCtrl->SetSelectAll(false);
          }
          SetLastVisitedDirectory(dirArray[0]);
        }
      }
    }
  }
}
void AppLibWindow::OnSelectDirectory(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxButton)))
  {
    wxLogNull MakeDirDlogShowUpFaster; // magic to stop spinning on missing links (doesn't work)
    int textId = dirButtonToText(eventobject->GetId());

    wxString startingDir = GetLastVisitedDirectory();
    wxGenericDirDialog ddir(this,"Select a path", startingDir, wxDD_DEFAULT_STYLE);

    SharedMemory::reverse_lock reverseShmLock;
    if(ddir.ShowModal() == wxID_OK)
    {
      wxString path = ddir.GetPath();
      // coming from the picker, then convert to relative
      setDirectory(textId, path, true);
      if (!path.IsEmpty()) SetLastVisitedDirectory(path);
    }   
  }
}

void AppLibWindow::addItems( int whichListId, const wxArrayString& fileList, bool convertToRelative)
{
  AppLibView * view =  (AppLibView*)GetView();
  if(view == NULL){return;}

  view->AddItems(whichListId, fileList, convertToRelative);
}

int IntBackwardsSort(int *n1, int* n2)
{
  return *n2 - *n1;
}

void AppLibWindow::removeSelectedItems(int listId)
{
  AppLibView * view =  (AppLibView*)GetView();
  if(view == NULL){return;}

  if(m_sourceFilesList && listId == m_sourceFilesList->GetId())
  {
    wxArrayInt itemList;
    int num_items = m_sourceFilesList->GetSelections(itemList);

    // reverse our selected index list because we don't want the indices to keep changeing
    itemList.Sort(IntBackwardsSort);
    for(int ii = 0; ii < num_items; ii++)
    {
      view->RemoveItem(listId, itemList[ii]);
    }
    view->RebuildItemsList(listId);
    view->DoUpdateViews();
    m_sourceFilesList->SetSelectAll(false);
  }
  else if(m_includeFilesList && listId == m_includeFilesList->GetId())
  {
    wxArrayInt itemList;
    int num_items = m_includeFilesList->GetSelections(itemList);

    // reverse our selected index list because we don't want the indices to keep changeing
    itemList.Sort(IntBackwardsSort);
    for(int ii = 0; ii < num_items; ii++)
    {
      view->RemoveItem(listId, itemList[ii]);
    }
    view->RebuildItemsList(listId);
    view->DoUpdateViews();
    m_includeFilesList->SetSelectAll(false);
  }
  else if(m_includesList && listId == m_includesList->GetId())
  {
    wxArrayInt itemList;
    int num_items = m_includesList->GetSelections(itemList);

    // reverse our selected index list because we don't want the indices to keep changeing
    itemList.Sort(IntBackwardsSort);
    for(int ii = 0; ii < num_items; ii++)
    {
      view->RemoveItem(listId, itemList[ii]);
    }
    view->RebuildItemsList(listId);
    view->DoUpdateViews();
    m_includesList->SetSelectAll(false);
  }
  else if(m_linkerPathList && listId == m_linkerPathList->GetId())
  {
    wxArrayInt itemList;
    int num_items = m_linkerPathList->GetSelections(itemList);

    // reverse our selected index list because we don't want the indices to keep changeing
    itemList.Sort(IntBackwardsSort);
    for(int ii = 0; ii < num_items; ii++)
    {
      view->RemoveItem(listId, itemList[ii]);
    }
    view->RebuildItemsList(listId);
    view->DoUpdateViews();
    m_linkerPathList->SetSelectAll(false);
  }
  else if(m_compilerFlagsList && listId == m_compilerFlagsList->GetId())
  {
    wxArrayInt itemList;
    int num_items = m_compilerFlagsList->GetSelections(itemList);

    // reverse our selected index list because we don't want the indices to keep changeing
    itemList.Sort(IntBackwardsSort);
    for(int ii = 0; ii < num_items; ii++)
    {
      view->RemoveItem(listId, itemList[ii]);
    }
    view->RebuildItemsList(listId);
    view->DoUpdateViews();
    m_compilerFlagsList->SetSelectAll(false);
  }
  else if(m_linkerFlagsList && listId == m_linkerFlagsList->GetId())
  {
    wxArrayInt itemList;
    int num_items = m_linkerFlagsList->GetSelections(itemList);

    // reverse our selected index list because we don't want the indices to keep changeing
    itemList.Sort(IntBackwardsSort);
    for(int ii = 0; ii < num_items; ii++)
    {
      view->RemoveItem(listId, itemList[ii]);
    }
    view->RebuildItemsList(listId);
    view->DoUpdateViews();
    m_linkerFlagsList->SetSelectAll(false);
  }
  else if(m_dependentList && listId == m_dependentList->GetId())
   {
     wxArrayInt itemList;
     int num_items = m_dependentList->GetSelections(itemList);

     // reverse our selected index list because we don't want the indices to keep changeing
     itemList.Sort(IntBackwardsSort);
     for(int ii = 0; ii < num_items; ii++)
     {
       view->RemoveItem(listId, itemList[ii]);
     }
     view->RebuildItemsList(listId);
     view->DoUpdateViews();
     m_dependentList->SetSelectAll(false);
   }
  else if(m_unsoList && listId == m_unsoList->GetId())
  {
    wxArrayInt itemList;
    int num_items = m_unsoList->GetSelections(itemList);

    // reverse our selected index list because we don't want the indices to keep changeing
    itemList.Sort(IntBackwardsSort);
    for(int ii = 0; ii < num_items; ii++)
    {
      view->RemoveItem(listId, itemList[ii]);
    }
    view->RebuildItemsList(listId);
    view->DoUpdateViews();
    m_unsoList->SetSelectAll(false);
  }
}

/**
 * Sends the path string to the appropriate helper function. 
 * 
 * @param whichId Defines which directory path widget is being acted upon.
 * @param path    Directory path string
 * @param convertToRelative
 *                If true, then convert the given path to a relative path. The from directory is pulled from the object. Which directory is used depends upon which field is being set.
 */
void AppLibWindow::setDirectory(int whichId, const wxString& path, bool convertToRelative)
{
  AppLibView * view =  (AppLibView*)GetView();
  if(view == NULL){return;}

  // first send the path into the object so it will convert it for you
  if(whichId == m_buildPath->GetId())
  {
    view->SetBuildPath(path, convertToRelative);
  }
  else if(whichId == m_linkedFilename->GetId())
  {
    view->SetUnsoPath(path, convertToRelative);
  }
}

wxPanel * AppLibWindow::createThirdPage(wxNotebook * notebook)
{
  AppLibView * alv = (AppLibView*)GetView();

  wxPanel *page = new wxPanel(notebook, wxID_ANY);
  wxBoxSizer *pageSizer = new wxBoxSizer(wxVERTICAL);


  // ---------------------------------------------------------------------------------------------
  // add the compiler flags list 
  // ---------------------------------------------------------------------------------------------
  wxBoxSizer *tmpHSizer = new wxBoxSizer(wxHORIZONTAL);
  m_compilerFlagsList = new AppLibFlagsListCtrl ( page, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                         wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
                                         | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
                                         GetView());  
  m_compilerFlagsList->InsertColumn ( 0, "Compiler Flags" ); // stupido
  m_compilerFlagsList->SetColumnWidth(0, 400);
  alv->SetCompilerFlagsListId(m_compilerFlagsList->GetId());
  tmpHSizer->Add(m_compilerFlagsList,  wxSizerFlags(1).Expand().HorzBorder());

  // compiler flags list up button
  wxFlexGridSizer * flexGridSizer = new wxFlexGridSizer(5,1, APP_LIB_BORDER, APP_LIB_BORDER);
  flexGridSizer->AddSpacer(APP_LIB_SPACER);
  m_compilerFlagsUp = new wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_UP), 
                                         wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_compilerFlagsUp->Connect(m_compilerFlagsUp->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                               wxCommandEventHandler (AppLibWindow::OnMoveUpButton), NULL, this );
  disableRightClick(m_compilerFlagsUp);
  m_compilerFlagsUp->SetToolTip(wxT("Move selected compiler flags up in the list"));

  flexGridSizer->Add(m_compilerFlagsUp,wxSizerFlags(0));

  // compiler flags list down button
  m_compilerFlagsDown = new wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_DOWN), 
                                         wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_compilerFlagsDown->Connect(m_compilerFlagsDown->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                wxCommandEventHandler (AppLibWindow::OnMoveDownButton), NULL, this );
  disableRightClick(m_compilerFlagsDown);
  m_compilerFlagsDown->SetToolTip(wxT("Move selected compiler flags down in the list"));

  flexGridSizer->Add(m_compilerFlagsDown,wxSizerFlags(0));

  m_compilerFlagsDelete = new wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap("gtk-delete"),
                                           wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_compilerFlagsDelete->Connect(m_compilerFlagsDelete->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                  wxCommandEventHandler (AppLibWindow::OnDeleteButton), NULL, this );
  disableRightClick(m_compilerFlagsDelete);
  m_compilerFlagsDelete->SetToolTip(wxT("Remove selected compiler flags from the list"));
  flexGridSizer->Add(m_compilerFlagsDelete,wxSizerFlags(0));


  flexGridSizer->AddSpacer(APP_LIB_SPACER);
  flexGridSizer->AddGrowableRow(0, 1);
  flexGridSizer->AddGrowableRow(4, 1);
  tmpHSizer->Add(flexGridSizer, wxSizerFlags(0).Expand());
  pageSizer->Add(tmpHSizer, wxSizerFlags(1).Expand().Border());

  // ---------------------------------------------------------------------------------------------
  // add the linker flags list 
  // ---------------------------------------------------------------------------------------------  
  tmpHSizer = new wxBoxSizer(wxHORIZONTAL);
  m_linkerFlagsList = new AppLibFlagsListCtrl (page, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                               wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
                                               | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
                                               GetView());  
  m_linkerFlagsList->InsertColumn ( 0, "Linker Flags" ); // stupido
  m_linkerFlagsList->SetColumnWidth(0, 400);
  alv->SetLinkerFlagsListId(m_linkerFlagsList->GetId());

  tmpHSizer->Add(m_linkerFlagsList,  wxSizerFlags(1).Expand().HorzBorder());

  // linker flags list up button
  flexGridSizer = new wxFlexGridSizer(5,1, APP_LIB_BORDER, APP_LIB_BORDER);
  flexGridSizer->AddSpacer(APP_LIB_SPACER);

  m_linkerFlagsUp = new wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_UP), 
                                         wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_linkerFlagsUp->Connect(m_linkerFlagsUp->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                wxCommandEventHandler (AppLibWindow::OnMoveUpButton), NULL, this );
  disableRightClick(m_linkerFlagsUp);
  m_linkerFlagsUp->SetToolTip(wxT("Move selected linker flags up in the list"));

  flexGridSizer->Add(m_linkerFlagsUp,wxSizerFlags(0));

  // linker flags list down button
  m_linkerFlagsDown = new wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_DOWN), 
                                         wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_linkerFlagsDown->Connect(m_linkerFlagsDown->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                wxCommandEventHandler (AppLibWindow::OnMoveDownButton), NULL, this );
  disableRightClick(m_linkerFlagsDown);

  m_linkerFlagsDown->SetToolTip(wxT("Move selected linker flags down in the list"));

  flexGridSizer->Add(m_linkerFlagsDown,wxSizerFlags(0));

  // linker delete item button
  m_linkerFlagsDelete = new wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap("gtk-delete"),
                                           wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_linkerFlagsDelete->Connect(m_linkerFlagsDelete->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                  wxCommandEventHandler (AppLibWindow::OnDeleteButton), NULL, this );
  disableRightClick(m_linkerFlagsDelete);
  m_linkerFlagsDelete->SetToolTip(wxT("Remove selected linker flags from the list"));

  flexGridSizer->Add(m_linkerFlagsDelete,wxSizerFlags(0));

  flexGridSizer->AddSpacer(APP_LIB_SPACER);
  flexGridSizer->AddGrowableRow(0, 1);
  flexGridSizer->AddGrowableRow(4, 1);
  tmpHSizer->Add(flexGridSizer, wxSizerFlags(0).Expand());
  pageSizer->Add(tmpHSizer, wxSizerFlags(1).Expand().Border());

  // ---------------------------------------------------------------------------------------------
  // add the library search list 
  // ---------------------------------------------------------------------------------------------
 // label = new wxStaticText(page, wxID_ANY, wxT("Linker Paths:"));
 // pageSizer->Add(label, wxSizerFlags(0).Align(wxALIGN_LEFT).DoubleBorder(wxLEFT));
  pageSizer->AddSpacer(5);

  tmpHSizer = new wxBoxSizer(wxHORIZONTAL);
  m_linkerPathList = new AppLibDirListCtrl ( page, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                             wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
                                             | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
                                             GetView());  
  m_linkerPathList->InsertColumn ( 0, "Linker Paths" ); // stupido
  m_linkerPathList->SetColumnWidth(0, 400);
  alv->SetLinkerPathListId(m_linkerPathList->GetId());

  tmpHSizer->Add(m_linkerPathList,  wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().HorzBorder());

  flexGridSizer = new wxFlexGridSizer(4,1, APP_LIB_BORDER, APP_LIB_BORDER);
  flexGridSizer->AddSpacer(APP_LIB_SPACER);
  // library search list up button
  m_linkerSearchUp = new wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_UP), 
                                         wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_linkerSearchUp->Connect(m_linkerSearchUp->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                wxCommandEventHandler (AppLibWindow::OnMoveUpButton), NULL, this );
  disableRightClick(m_linkerSearchUp);
  m_linkerSearchUp->SetToolTip(wxT("Move selected linker paths up in the list"));

  flexGridSizer->Add(m_linkerSearchUp,wxSizerFlags(0));
  // library search list down button
  m_linkerSearchDown = new wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_DOWN), 
                                         wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_linkerSearchDown->Connect(m_linkerSearchDown->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                 wxCommandEventHandler (AppLibWindow::OnMoveDownButton), NULL, this );
  disableRightClick(m_linkerSearchDown);
  m_linkerSearchDown->SetToolTip(wxT("Move selected linker paths down in the list"));

  flexGridSizer->Add(m_linkerSearchDown,wxSizerFlags(0));
  flexGridSizer->AddSpacer(APP_LIB_SPACER);
  flexGridSizer->AddGrowableRow(0, 1);
  flexGridSizer->AddGrowableRow(3, 1);
  tmpHSizer->Add(flexGridSizer, wxSizerFlags(0).Expand());
  pageSizer->Add(tmpHSizer, wxSizerFlags(1).Expand().Border());

  // ---------------------------------------------------------------------------------------------
  // add the library search Add Remove buttons 
  // ---------------------------------------------------------------------------------------------

  wxGridSizer* gridSizer = new wxGridSizer(1, 2, APP_LIB_BORDER, APP_LIB_BORDER);
  m_linkerSearchAdd = new wxButton(page, wxID_ANY, wxT("Add Path..."));
  m_linkerSearchAdd->Connect(m_linkerSearchAdd->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                               wxCommandEventHandler (AppLibWindow::OnFileButton), NULL, this );
  disableRightClick(m_linkerSearchAdd);

  gridSizer->Add(m_linkerSearchAdd, wxSizerFlags(0));

  m_linkerSearchRemove = new wxButton(page, wxID_ANY, wxT("Remove Path"));
  m_linkerSearchRemove->Connect(m_linkerSearchRemove->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                wxCommandEventHandler (AppLibWindow::OnFileButton), NULL, this );
  disableRightClick(m_linkerSearchRemove);
  m_linkerSearchRemove->SetToolTip(wxT("Remove selected linker paths from the list"));

  gridSizer->Add(m_linkerSearchRemove, wxSizerFlags(0));
  pageSizer->Add(gridSizer, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL).Border());
  // ---------------------------------------------------------------------------------------------

  page->SetSizerAndFit(pageSizer);
  page->SetMinSize(wxDefaultSize);// recover from fit call

  return page;
}

wxPanel * AppLibWindow::createFourthPage(wxNotebook * notebook)
{
  AppLibView * alv = (AppLibView*)GetView();

  wxPanel *page = new wxPanel(notebook, wxID_ANY);
  wxBoxSizer *pageSizer = new wxBoxSizer(wxVERTICAL);
  pageSizer->AddSpacer(10);
  pageSizer->AddSpacer(10);

  // ---------------------------------------------------------------------------------------------
  // add the include path list 
  // ---------------------------------------------------------------------------------------------

  m_includesList = new AppLibDirListCtrl( page, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                          wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
                                          | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
                                          GetView());  
  m_includesList->InsertColumn( 0, "Include Paths" ); // stupido
  m_includesList->SetColumnWidth(0, 400);
  m_includesList->Show();
  alv->SetIncludePathListId(m_includesList->GetId());

  wxBoxSizer* tmpHSizer = new wxBoxSizer(wxHORIZONTAL);
  tmpHSizer->Add(m_includesList, wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().HorzBorder());

  wxFlexGridSizer *flexGridSizer = new wxFlexGridSizer(4,1, APP_LIB_BORDER, APP_LIB_BORDER);
  flexGridSizer->AddSpacer(APP_LIB_SPACER);

  // add the up button
  m_includeDirsUp = new wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_UP),
                                       wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_includeDirsUp->Connect(m_includeDirsUp->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                 wxCommandEventHandler (AppLibWindow::OnMoveUpButton), NULL, this );
  disableRightClick(m_includeDirsUp);
  m_includeDirsUp->SetToolTip(wxT("Move selected include paths up in the list"));

  flexGridSizer->Add(m_includeDirsUp, wxSizerFlags(0));

  // add the down button
  m_includeDirsDown = new wxBitmapButton(page, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_DOWN),wxDefaultPosition, 
                                         wxDefaultSize, wxBU_AUTODRAW);
  m_includeDirsDown->Connect(m_includeDirsDown->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                 wxCommandEventHandler (AppLibWindow::OnMoveDownButton), NULL, this );
  disableRightClick(m_includeDirsDown);
  m_includeDirsDown->SetToolTip(wxT("Move selected include paths down in the list"));

  flexGridSizer->Add(m_includeDirsDown, wxSizerFlags(0));
  flexGridSizer->AddSpacer(APP_LIB_SPACER);
  flexGridSizer->AddGrowableRow(0, 1);
  flexGridSizer->AddGrowableRow(3, 1);

  tmpHSizer->Add(flexGridSizer,  wxSizerFlags(0).Expand());
  pageSizer->Add(tmpHSizer,  wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border());

  // ---------------------------------------------------------------------------------------------
  // add the include paths Add Remove buttons 
  // ---------------------------------------------------------------------------------------------

  wxGridSizer* gridSizer = new wxGridSizer(1, 2, APP_LIB_BORDER, APP_LIB_BORDER);
  m_includeDirsAdd = new wxButton(page, wxID_ANY, wxT("Add Path..."));
  m_includeDirsAdd->Connect(m_includeDirsAdd->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                wxCommandEventHandler (AppLibWindow::OnFileButton), NULL, this );
  disableRightClick(m_includeDirsAdd);

  gridSizer->Add(m_includeDirsAdd, wxSizerFlags(0));

  m_includeDirsRemove = new wxButton(page, wxID_ANY, wxT("Remove Path"));
  m_includeDirsRemove->Connect(m_includeDirsRemove->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                 wxCommandEventHandler (AppLibWindow::OnFileButton), NULL, this );
  disableRightClick(m_includeDirsRemove);
  m_includeDirsRemove->SetToolTip(wxT("Remove selected include paths from the list"));

  gridSizer->Add(m_includeDirsRemove, wxSizerFlags(0));
  pageSizer->Add(gridSizer, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL).Border());

  page->SetSizerAndFit(pageSizer);
  page->SetMinSize(wxDefaultSize);// recover from fit call
 
  return page;
}


wxPanel * AppLibWindow::createFifthPage(wxNotebook * notebook)
{
  AppLibView * alv = (AppLibView*)GetView();
  wxSize clientSize = notebook->GetClientSize();
  wxPanel *page = new wxPanel(notebook, wxID_ANY, wxDefaultPosition, clientSize);

  wxBoxSizer *pageSizer = new wxBoxSizer(wxVERTICAL);
  wxSplitterWindow * splitter = new wxSplitterWindow(page, wxID_ANY, wxDefaultPosition, clientSize, wxSP_3D);
  splitter->SetSashGravity(0.5);
  splitter->Connect(splitter->GetId(), wxEVT_COMMAND_SPLITTER_DOUBLECLICKED,
                    wxSplitterEventHandler(AppLibWindow::OnSplitterEvent), NULL, this);
  splitter->Connect(splitter->GetId(), wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGING,
                     wxSplitterEventHandler(AppLibWindow::OnSplitterEvent), NULL, this);

  // all of this code is intended to allow the splitter to determine the size initial size of its 
  // contents and set the intial sash position to a reasonable 1/2 ish postion. Changing the order
  // of this can cause problems in the intial display
  clientSize.SetHeight(clientSize.y / 2);

  pageSizer->Add(splitter, wxSizerFlags(1).Expand());

  // ---------------------------------------------------------------------------------------------
  // Begin Top window definition
  // ---------------------------------------------------------------------------------------------
  wxPanel *topWindow = new wxPanel(splitter, wxID_ANY, wxDefaultPosition, clientSize);
  wxBoxSizer *windowSizer = new wxBoxSizer(wxVERTICAL);
  
  windowSizer->AddSpacer(10);
  wxStaticText * dependentDescription = new wxStaticText(topWindow, wxID_ANY, 
                                                         wxT("List of Application Library Objects that are referenced by this library."));
  disableRightClick(dependentDescription);
  windowSizer->Add(dependentDescription, wxSizerFlags(0).Align(wxALIGN_LEFT).Expand().DoubleHorzBorder());
  windowSizer->AddSpacer(10);

  // ---------------------------------------------------------------------------------------------
  // add the dependent library object list 
  // ---------------------------------------------------------------------------------------------
  m_dependentList = new AppLibDirListCtrl( topWindow, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                          wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
                                          | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
                                          GetView());  
  m_dependentList->InsertColumn( 0, "Application Library Objects" ); // stupido
  m_dependentList->SetColumnWidth(0, 400);
  m_dependentList->Show();
  alv->SetDependentListId(m_dependentList->GetId());

  wxBoxSizer* tmpHSizer = new wxBoxSizer(wxHORIZONTAL);
  tmpHSizer->Add(m_dependentList, wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().HorzBorder());

  wxFlexGridSizer *flexGridSizer = new wxFlexGridSizer(4,1, APP_LIB_BORDER, APP_LIB_BORDER);
  flexGridSizer->AddSpacer(APP_LIB_SPACER);

  // add the up button
  m_dependentUp = new wxBitmapButton(topWindow, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_UP),
                                       wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_dependentUp->Connect(m_dependentUp->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                 wxCommandEventHandler (AppLibWindow::OnMoveUpButton), NULL, this );
  disableRightClick(m_dependentUp);
  m_dependentUp->SetToolTip(wxT("Move selected library objects up in the list"));

  flexGridSizer->Add(m_dependentUp, wxSizerFlags(0));

  // add the down button
  m_dependentDown = new wxBitmapButton(topWindow, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_DOWN),wxDefaultPosition, 
                                         wxDefaultSize, wxBU_AUTODRAW);
  m_dependentDown->Connect(m_dependentDown->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                 wxCommandEventHandler (AppLibWindow::OnMoveDownButton), NULL, this );
  disableRightClick(m_dependentDown);
  m_dependentDown->SetToolTip(wxT("Move selected library objects down in the list"));

  flexGridSizer->Add(m_dependentDown, wxSizerFlags(0));
  flexGridSizer->AddSpacer(APP_LIB_SPACER);
  flexGridSizer->AddGrowableRow(0, 1);
  flexGridSizer->AddGrowableRow(3, 1);

  tmpHSizer->Add(flexGridSizer,  wxSizerFlags(0).Expand());
  windowSizer->Add(tmpHSizer,  wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border());

  // ---------------------------------------------------------------------------------------------
  // add the Library Object Add/Remove buttons 
  // ---------------------------------------------------------------------------------------------

  wxGridSizer* gridSizer = new wxGridSizer(1, 2, APP_LIB_BORDER, APP_LIB_BORDER);
  m_dependentAdd = new wxButton(topWindow, wxID_ANY, wxT("Add Library Object..."));
  m_dependentAdd->Connect(m_dependentAdd->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                wxCommandEventHandler (AppLibWindow::OnLibraryButton), NULL, this );
  m_dependentAdd->SetToolTip(wxT("Add library objects to the dependent library objects list"));
  disableRightClick(m_dependentAdd);

  gridSizer->Add(m_dependentAdd, wxSizerFlags(0));

  m_dependentRemove = new wxButton(topWindow, wxID_ANY, wxT("Remove Library Object"));
  m_dependentRemove->Connect(m_dependentRemove->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                 wxCommandEventHandler (AppLibWindow::OnLibraryButton), NULL, this );
  disableRightClick(m_dependentRemove);
  m_dependentRemove->SetToolTip(wxT("Remove selected library objects from the list"));

  gridSizer->Add(m_dependentRemove, wxSizerFlags(0));
  windowSizer->Add(gridSizer, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL).Border());

  topWindow->SetSizerAndFit(windowSizer);
  topWindow->SetMinSize(wxDefaultSize);// recover from fit call

  // ---------------------------------------------------------------------------------------------
  //  End Top window definition
  // ---------------------------------------------------------------------------------------------


  // ---------------------------------------------------------------------------------------------
  //  Begin Bottom window definition
  // ---------------------------------------------------------------------------------------------

  wxPanel *bottomWindow = new wxPanel(splitter, wxID_ANY, wxDefaultPosition, clientSize);
  windowSizer = new wxBoxSizer(wxVERTICAL);
  windowSizer->AddSpacer(10);

  wxStaticText * unsoDescription = new wxStaticText(bottomWindow, wxID_ANY, 
                                                         wxT("List of Libraries in search path that are referenced by this library."));
  disableRightClick(unsoDescription);

  windowSizer->Add(unsoDescription, wxSizerFlags(0).Align(wxALIGN_LEFT).Expand().DoubleHorzBorder());
  windowSizer->AddSpacer(10);

  // ---------------------------------------------------------------------------------------------
  // add the dependent library object list 
  // ---------------------------------------------------------------------------------------------
  m_unsoList = new AppLibDirListCtrl( bottomWindow, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                          wxLC_REPORT | wxLC_EDIT_LABELS| wxLC_VIRTUAL 
                                          | wxSUNKEN_BORDER | wxHSCROLL | wxVSCROLL,
                                          GetView());  
  m_unsoList->InsertColumn( 0, "Libraries" ); // stupido
  m_unsoList->Show();
  alv->SetUnsoListId(m_unsoList->GetId());

  tmpHSizer = new wxBoxSizer(wxHORIZONTAL);
  tmpHSizer->Add(m_unsoList, wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().HorzBorder());

  flexGridSizer = new wxFlexGridSizer(4,1, APP_LIB_BORDER, APP_LIB_BORDER);
  flexGridSizer->AddSpacer(APP_LIB_SPACER);

  // add the up button
  m_unsoUp = new wxBitmapButton(bottomWindow, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_UP),
                                       wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
  m_unsoUp->Connect(m_unsoUp->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                 wxCommandEventHandler (AppLibWindow::OnMoveUpButton), NULL, this );
  disableRightClick(m_unsoUp);
  m_unsoUp->SetToolTip(wxT("Move selected libraries up in the list"));

  flexGridSizer->Add(m_unsoUp, wxSizerFlags(0));

  // add the down button
  m_unsoDown = new wxBitmapButton(bottomWindow, wxID_ANY, wxArtProvider::GetBitmap(wxART_GO_DOWN),wxDefaultPosition, 
                                         wxDefaultSize, wxBU_AUTODRAW);
  m_unsoDown->Connect(m_unsoDown->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                 wxCommandEventHandler (AppLibWindow::OnMoveDownButton), NULL, this );
  disableRightClick(m_unsoDown);
  m_unsoDown->SetToolTip(wxT("Move selected libraries down in the list"));

  flexGridSizer->Add(m_unsoDown, wxSizerFlags(0));
  flexGridSizer->AddSpacer(APP_LIB_SPACER);
  flexGridSizer->AddGrowableRow(0, 1);
  flexGridSizer->AddGrowableRow(3, 1);

  tmpHSizer->Add(flexGridSizer,  wxSizerFlags(0).Expand());
  windowSizer->Add(tmpHSizer,  wxSizerFlags(1).Align(wxALIGN_LEFT).Expand().Border());

  // ---------------------------------------------------------------------------------------------
  // add the librareis Add/Remove buttons 
  // ---------------------------------------------------------------------------------------------

  gridSizer = new wxGridSizer(1, 2, APP_LIB_BORDER, APP_LIB_BORDER);
  m_unsoAdd = new wxButton(bottomWindow, wxID_ANY, wxT("Add Library..."));
  m_unsoAdd->Connect(m_unsoAdd->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                wxCommandEventHandler (AppLibWindow::OnLibraryButton), NULL, this );
  m_unsoAdd->SetToolTip(wxT("Add libraries brought in from the search path to the list"));
  disableRightClick(m_unsoAdd);

  gridSizer->Add(m_unsoAdd, wxSizerFlags(0));

  m_unsoRemove = new wxButton(bottomWindow, wxID_ANY, wxT("Remove Library"));
  m_unsoRemove->Connect(m_unsoRemove->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                                 wxCommandEventHandler (AppLibWindow::OnLibraryButton), NULL, this );
  disableRightClick(m_unsoRemove);
  m_unsoRemove->SetToolTip(wxT("Remove selected libraries from the list"));

  gridSizer->Add(m_unsoRemove, wxSizerFlags(0));
  windowSizer->Add(gridSizer, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL).Border());

  bottomWindow->SetSizerAndFit(windowSizer);
  bottomWindow->SetMinSize(wxDefaultSize);// recover from fit call

  // ---------------------------------------------------------------------------------------------
  //  End Top window definition
  // ---------------------------------------------------------------------------------------------

  topWindow->SetInitialSize(clientSize);
  topWindow->SetMinSize(wxDefaultSize);// recover from fit call
 
  bottomWindow->SetInitialSize(clientSize);
  bottomWindow->SetMinSize(wxDefaultSize);// recover from fit call

  splitter->SplitHorizontally(topWindow, bottomWindow);
  splitter->SetSashPosition(clientSize.y);
  // end of intial sash position code

  page->SetSizerAndFit(pageSizer);
  page->SetMinSize(wxDefaultSize); // recover from fit call

 
  return page;
}

AppLibWindow::~AppLibWindow()
{
  if(m_imageList)
  {
    delete m_imageList;
    m_imageList = NULL;
  }
  if (m_linkedFilename != nullptr)
  {
      delete m_linkedFilename;
      m_linkedFilename = nullptr;
  }
  if (m_buildPath != nullptr)
  {
      delete m_buildPath;
      m_buildPath = nullptr;
  }
  if (m_sourceFilesList != nullptr)
  {
      delete m_sourceFilesList;
      m_sourceFilesList = nullptr;
  }
  if (m_includeFilesList != nullptr)
  {
      delete m_includeFilesList;
      m_includeFilesList = nullptr;
  }
  if (m_linkerFlagsList != nullptr)
  {
      delete m_linkerFlagsList;
      m_linkerFlagsList = nullptr;
  }
  if (m_linkerPathList != nullptr)
  {
      delete m_linkerPathList;
      m_linkerPathList = nullptr;
  }
  if (m_includesList != nullptr)
  {
      delete m_includesList;
      m_includesList = nullptr;
  }
  if (m_dependentList != nullptr)
  {
      delete m_dependentList;
      m_dependentList = nullptr;
  }
  if (_contextControl != nullptr)
  {
      delete _contextControl;
      _contextControl = nullptr;
  }
}

void AppLibWindow::DoRefresh()  // get the sheet to redraw
{
  ewView *viewx = GetView();
  if(viewx)  // make it wake up and smell the context change?
  {
    AppLibDocument *adoc = (AppLibDocument *)viewx->GetDocument();
    if(adoc)
    {
    }
  }
}

wxString AppLibWindow::GetLastVisitedDirectory()
{
  ewView *viewx = GetView();
  if(viewx)  // make it wake up and smell the context change?
  {
    AppLibDocument *adoc = (AppLibDocument *)viewx->GetDocument();
    if(adoc)
    {
      return adoc->GetLastVisitedDirectory();
    }
  }
  return wxEmptyString;
}
void AppLibWindow::SetLastVisitedDirectory(const wxString& newDir)
{
  ewView *viewx = GetView();
  if(viewx)  // make it wake up and smell the context change?
  {
    AppLibDocument *adoc = (AppLibDocument *)viewx->GetDocument();
    if(adoc)
    {
      adoc->SetLastVisitedDirectory(newDir);
    }
  }
}

void AppLibWindow::OnFocusWindow( wxFocusEvent &event ) 
{ 
 // wxLogMessage(wxT("AppLibWindow::OnFocusWindow"));
  // tell the docmanager that this is the focused view
  ewView *viewx = GetView();
  if(viewx)
  {
    ewDocManager *edm = viewx->GetDocumentManager();
    if(edm)
    {
      edm->ActivateView( viewx, true ); 
    }
  }
  event.Skip(); // text editor did this, we should too?
}


void AppLibWindow::OnCommand (wxCommandEvent &event )
{
//  wxLogMessage( wxT("AppLibWindow::OnCommand() id = %d"), event.GetId() );

  switch(event.GetId())
  {
    case IDE_UNSO_ABSOLUTE_PATH:
    case IDE_UNSO_RELATIVE_PATH:
      {
        UTL_ApplicationLibrary * alo = GetContext();
        if(UnisonCanAccessSharedMemory() && alo && _contextControl)
        {
          wxString current = _contextControl->GetValue();

          // to make the wx and envision conversion routines work nicely together,
          // make sure that all directory paths end in '/'
          if(current.Last() != '/')
          {
            current += "/";
          }
          wxString convertedString = ConvertFilePath(alo, current, event.GetId() == IDE_UNSO_RELATIVE_PATH);
          if(_contextControl == m_linkedFilename)
          {
            SetLinkedFilename(convertedString);
          }
          else if(_contextControl == m_buildPath)
          {
            SetBuildPath(convertedString);
          }
        }
      }
      break;
  }

  // whatever the command, clear the dirty control
  _contextControl = NULL;
}

//////////////////////// setters for the first page text control
void AppLibWindow::SetLinkedFilename(const wxString& filename)
{
  if(m_linkedFilename)
  {
    // make sure we don't set the dirty flag
    m_linkedFilename->ChangeValue(filename);
  }
}
void AppLibWindow::SetBuildPath(const wxString& dirname)
{
  if(m_buildPath)
  {
    // make sure we don't set the dirty flag
    m_buildPath->ChangeValue(dirname);
  }
}
void AppLibWindow::SetDotMessage(const char * aloPath)
{
  wxString pathStr = aloPath;
  wxString fullText = DOT_MESSAGE + pathStr;

  m_dotText->ChangeValue(fullText);
}

void AppLibWindow::SetLibraryType(bool isOptimized)
{
  m_unsoConfiguration->SetSelection(isOptimized?LIB_IS_OPTIMIZED : LIB_IS_DEBUG);
}

////////////////// reread the target list /////////////////////
void AppLibWindow::ReloadItemsList(int listId)
{
  if(m_sourceFilesList && listId == m_sourceFilesList->GetId())
  {
    m_sourceFilesList->Reload();
  }
  else if(m_dependentList && listId == m_dependentList->GetId())
  {
    m_dependentList->Reload();
  }
  else if(m_includeFilesList && listId == m_includeFilesList->GetId())
  {
    m_includeFilesList->Reload();
  }
  else if (m_linkerPathList && listId == m_linkerPathList->GetId())
  {
    m_linkerPathList->Reload();
  }
  else if(m_includesList && listId == m_includesList->GetId())
  {
    m_includesList->Reload();
  }
  else if(m_compilerFlagsList && listId == m_compilerFlagsList->GetId())
  {
    m_compilerFlagsList->Reload();
  }
  else if(m_linkerFlagsList && listId == m_linkerFlagsList->GetId())
  {
    m_linkerFlagsList->Reload();
  }
  else if(m_unsoList && listId  == m_unsoList->GetId())
  {
    m_unsoList->Reload();
  }
}

/**
*                            A P P  L I B    V i e w
*/

IMPLEMENT_DYNAMIC_CLASS(AppLibView, ewView)
BEGIN_EVENT_TABLE( AppLibView, ewView)
  EVT_MENU(COMMENTS_MENU_ID, AppLibView::OnCommand)
  EVT_MENU_RANGE( BUILD_DEBUG_ID, VALIDATE_DUPLICATES_ID, AppLibView::OnCommand )
END_EVENT_TABLE ()

AppLibView::AppLibView(): ewView(),
m_parent(NULL),
m_panel(NULL),
m_sourceFilesListId(wxNOT_FOUND),
m_includeFilesListId(wxNOT_FOUND),
m_compilerFlagsListId(wxNOT_FOUND),
m_linkerFlagsListId(wxNOT_FOUND),
m_linkerPathListId(wxNOT_FOUND),
m_includePathListId(wxNOT_FOUND),
m_dependentListId(wxNOT_FOUND),
m_unsoListId(wxNOT_FOUND)
{
  Connect( wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(AppLibView::OnCommand ) );
}

AppLibView::~AppLibView() 
{  
}

/** OnCreate()  ewDocManager or ewDocument creates a ewView via an
    ewDocTemplate. Just after the ewDocTemplate creates the ewView, 
    it calls ewView::OnCreate. In its OnCreate member function, the
    ewView can create a ewDocChildFrame or a derived class. This 
    ewDocChildFrame provides user interface elements to view and/or 
    edit the contents of the ewDocument. By default, simply returns 
    true. If the function returns false, the view will be deleted. 
*/
bool AppLibView::OnCreate( ewDocument *doc, signed int ) // flags)
{
  bool addpageselect = false;
  bool tooltips_enabled = true;
  signed int tooltip_delay = 1000; // in ms

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame && frame->GetSettings())
  {
    addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");
    tooltips_enabled = frame->GetShowToolTips(); // using the View->Tooltips menu that has been hooked up to the settings.
                                                 // GetSettings()->GetBool("/Appearance/ToolTips/Enable");
    tooltip_delay = frame->GetSettings()->GetLong("/Appearance/ToolTips/Delay");
  }

  wxAuiNotebook *editorfarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
  if(editorfarm && doc )
  {
    m_panel = new AppLibWindow(this, editorfarm, tooltips_enabled, tooltip_delay, wxDefaultPosition,  editorfarm->GetClientSize(), 0 ); // m_parent
    if(m_panel)
    {
      SetWindow(m_panel);
      wxString title;
      doc->GetPrintableName(title);
      editorfarm->AddPage( m_panel, title, addpageselect ); 
      ChangeAuiBitmap(  EwIconObject );


      return(true); // success
    }
  }
  return(false); // didnt work
}

/** Override this function to render the view on the given device context. */
void AppLibView::OnDraw(wxDC *)
{
  // wxLogMessage( wxT("AppLibWindow::OnDraw()") );
}

/** Called when the view should be updated. sender is a pointer to 
    the view that sent the update request, or NULL if no single view 
    requested the update (for instance, when the document is opened).
    hint is as yet unused but may in future contain application-specific
    information for making updating more efficient.
*/
void AppLibView::OnUpdate(ewView *, wxObject *hint)
{
  // wxLogMessage( wxT("AppLibWindow::OnUpdate() m_panel = 0x%X"), (int)m_panel );
  UTL_ApplicationLibrary * alo = GetContext();
  if (!alo) return;
  ChangeAuiBitmap(globalAppLibCache.NeedsCompile(alo) ? EwIconCaution : EwIconObject);

  int do_what = AppLibWindow::AL_REBUILD_ALL;
  SetObject(alo, do_what);


  UpdateMenus();
  UpdateToolbars();
}

UTL_ApplicationLibrary * AppLibView::GetContext()
{
  AppLibDocument * doc = (AppLibDocument*)GetDocument();
  if(doc)
  {
     return doc->GetObject();
  }
  return NULL;
}
void AppLibView::SetObject( UTL_ApplicationLibrary * alo, int do_what)
{
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if (frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  if(awin && alo)
  {
    bool tooltips_enabled = true;
    signed int tooltips_delay = 1000;

    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame && frame->GetSettings())
    {
      tooltips_enabled =  frame->GetShowToolTips();// frame->GetSettings()->GetBool("/Appearance/ToolTips/Enable");
      tooltips_delay = frame->GetSettings()->GetLong("/Appearance/ToolTips/Delay");
    }
    awin->SetDotMessage(getLoadFromPath(alo));
    awin->SetLibraryType(globalAppLibCache.IsOptimized(alo));
    ChangeAuiBitmap(globalAppLibCache.NeedsCompile(alo) ? EwIconCaution : EwIconObject);

    if(do_what & AppLibWindow::AL_REBUILD_ALL)
    {
      awin->SetLinkedFilename(alo->getLibraryPath());
      awin->SetBuildPath(alo->getBuildPath());

      RebuildItemsList(GetSourceFilesListId());
      RebuildItemsList(GetIncludeFilesListId());
      RebuildItemsList(GetIncludePathListId());
    }

    if(do_what & AppLibWindow::AL_REBUILD_ALL || do_what & AppLibWindow::AL_CONFIG_CHANGED)
    {
      ////////////////  add the compiler, linker, and search paths
      RebuildItemsList(GetCompilerFlagsListId());
      RebuildItemsList(GetLinkerFlagsListId());
      RebuildItemsList(GetLinkerPathListId());
    }

    if(do_what & AppLibWindow::AL_REBUILD_ALL || do_what & AppLibWindow::AL_CONFIG_CHANGED)
    {
      RebuildItemsList(GetDependentListId());
      RebuildItemsList(GetUnsoListId());
    }
    awin->SetToolTipEnable(tooltips_enabled,tooltips_delay );
  }
}



void AppLibView::DoUpdateViews()
{
  ewDocManager * docManager = GetDocumentManager();
  
  if(docManager)
  {
    IdeBrowserDocument *browserDoc = (IdeBrowserDocument *)docManager->FindDocument("BrowserService", ewDOCVIEW_SERVICE );
    if(browserDoc) {
      browserDoc->ApplicationLibrariesChanged(GetContext(), false);
    }
    else 
    {
      // if the borwserdoc is alive, then browserDoc->ApplicationLibrariesChanged will update the cscope

      //125883 big hammer update, this will need to become focused later. 
      ///see similar code in /vobs/ui/ide_wx/AppLibEditor.cpp
      IdeCscopeDocument *cscopeme = (IdeCscopeDocument *)docManager->FindDocument("Cscope", ewDOCVIEW_SERVICE );
      if(cscopeme)
      {
        cscopeme->ApplicationLibrariesChanged();  // rebuild the cscope database
      }     
    }
  }

  UTL_ApplicationLibrary * alo = GetContext();
  if(alo)
  {
    ChangeAuiBitmap(globalAppLibCache.NeedsCompile(alo)  ? EwIconCaution : EwIconObject);
  }
}

void AppLibView::ConvertPath(int listId,wxArrayInt& itemList, bool convertToRelative)
{
  bool doRebuild = false;
  UTL_ApplicationLibrary * alo = GetContext();

  if(listId == GetSourceFilesListId() && itemList.GetCount() > 0)
  {
    int num_items = itemList.GetCount();
    for(int ii = 0; ii < num_items; ii++)
    {
      int item = itemList[ii];
      wxString current = GetItemText(listId, item, 1);

      wxString converteString = ConvertFilePath(alo, current, convertToRelative);
      if (replaceFile(listId, converteString, item))
      {
        doRebuild = true;
      }
    }
  }
  else if((listId == GetIncludePathListId() || listId == GetLinkerPathListId()) && itemList.GetCount() > 0)
  {
    int num_items = itemList.GetCount();
    for(int ii = 0; ii < num_items; ii++)
    {
      int item = itemList[ii];
      wxString current = GetItemText(listId, item, 1);
      // to make the wx and envision conversion routines work nicely together,
      // make sure that all directory paths end in '/'
      if(current.Last() != '/')
      {
        current += "/";
      }

      wxString converteString = ConvertFilePath(alo, current, convertToRelative);
      if (replaceDirectory(listId, converteString, item))
      {
        doRebuild = true;
      }
    }
  }
  if(doRebuild)
  {
    RebuildItemsList(listId);
    DoUpdateViews();
  }
}

int AppLibView::GetNumItems(int listId)
{
  if( listId == wxNOT_FOUND){return 0;}
  if (listId == GetSourceFilesListId())
  {
    return m_sourceFiles.GetCount();
  }
  else if (listId == GetDependentListId())
  {
    return m_dependentLibraries.GetCount();
  }
  else if(listId == GetIncludeFilesListId())
  {
    return  m_includeFiles.GetCount();
  }
  else if(listId == GetCompilerFlagsListId())
  {
    return m_compilerFlags.GetCount();
  }
  else if(listId == GetLinkerFlagsListId())
  {
    return  m_linkerFlags.GetCount();
  }
  else if(listId == GetLinkerPathListId())
  {
    return m_linkerPaths.GetCount();
  }
  else if(listId == GetIncludePathListId())
  {
    return  m_includePaths.GetCount();
  }
  else if(listId == GetUnsoListId())
  {
    return m_unsoLibraries.GetCount();
  }
  return 0;
}

wxString AppLibView::GetItemText(int listId, signed int item, int col)
{
  AppLibWindow * awin = (AppLibWindow*)GetEditor();
  if(awin == NULL || item == wxNOT_FOUND || listId == wxNOT_FOUND){return wxEmptyString;}

  if (listId == GetSourceFilesListId())
  {
    if (col == 0)
    {
      return item < m_sourceFiles.GetCount()? m_sourceFiles[item] : wxString(wxEmptyString);
    }
    else
    {
      return item < m_sourceFilePaths.GetCount()? m_sourceFilePaths[item]: wxString(wxEmptyString);
    }
  }
  else if(listId == GetDependentListId())
  {
    return item < m_dependentLibraries.GetCount() ? m_dependentLibraries[item] : wxString(wxEmptyString);
  }
  else if(listId == GetUnsoListId())
   {
     return item < m_unsoLibraries.GetCount() ? m_unsoLibraries[item] : wxString(wxEmptyString);
   }
  else if(listId == GetIncludeFilesListId())
  {
    if (col == 0)
    {
      return item < m_includeFiles.GetCount()? m_includeFiles[item]: wxString(wxEmptyString);
    }
    else
    {
      return item < m_includeFilePaths.GetCount()? m_includeFilePaths[item]: wxString(wxEmptyString);
    }
  }
  else if(listId == GetCompilerFlagsListId())
  {
    return item < m_compilerFlags.GetCount()? m_compilerFlags[item]: wxString(wxEmptyString);
  }
  else if(listId == GetLinkerFlagsListId())
  {
    return item < m_linkerFlags.GetCount()? m_linkerFlags[item]: wxString(wxEmptyString);
  }
  else if(listId == GetLinkerPathListId())
  {
    return item < m_linkerPaths.GetCount()? m_linkerPaths[item]: wxString(wxEmptyString);
  }
  else if(listId == GetIncludePathListId())
  {
    return item < m_includePaths.GetCount()? m_includePaths[item]: wxString(wxEmptyString);
  }

  return wxEmptyString;
}
     

void AppLibView::RebuildItemsList(int listId, bool doReload)
{
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if (frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || listId == wxNOT_FOUND){return;}

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(listId == GetSourceFilesListId())
  {
    m_sourceFiles.Empty();
    m_sourceFilePaths.Empty();

    if ( tryShmLock ) // is the semaphore avaliable?)
    {
      //// Keep the file and path string arrays in sync
      int num_files = alo->getNumSourceFiles();
      for(int src = 0; src < num_files; src++)
      {
        wxString sourceFile = alo->getSourceFile(src);
        if( !sourceFile.IsEmpty())
        {
          m_sourceFiles.Add(sourceFile);
          wxString loadPath = getLoadFromPath(alo);
  
          /// TODO: in this case, I get the proper behavior, but the API is confused and different.
          EV_String refString = alo->getSourceFileFullname(src,false); // don't resolve it. In this case,
                                                                       // it will remain relative if relative
          m_sourceFilePaths.Add(refString.getSafeString());
        }
      }
    }
    m_sourceFiles.Add(wxT(LIST_DOUBLE_CLICK_PROMPT));
    m_sourceFilePaths.Add(wxEmptyString);
  }
  else if(listId == GetDependentListId())
  {
    m_dependentLibraries.Empty();
    if ( tryShmLock ) // is the semaphore avaliable?)
     {
       /// epend library reading here
       int num_deps = alo->getNumDependsOnAppl();
       for(int dep_idx = 0; dep_idx < num_deps; dep_idx++)
       {
         UTL_ApplicationLibrary *dep_alo = alo->getDependsOnAppl(dep_idx);
         if(dep_alo && dep_alo->GetName())
         {
           m_dependentLibraries.Add(dep_alo->GetName());
         }
       }
    }
    m_dependentLibraries.Add(wxT(LIST_DOUBLE_CLICK_PROMPT));
  }
  else if(listId == GetIncludeFilesListId())
  {
    m_includeFiles.Empty();
    m_includeFilePaths.Empty();
    if ( tryShmLock ) // is the semaphore avaliable?)
    {
      int num_files = alo->getNumIncludeFiles();
      for(int hdr = 0; hdr < num_files; hdr++)
      {
        wxString includeFile = alo->getIncludeFile(hdr);
        if(!includeFile.IsEmpty() )
        {
          m_includeFiles.Add(includeFile);
  
          // the returned string is the full include filename of the first actually found file using the include search path
          /// TODO: there is no conversion argument for this and internally, it uses the DLLApplication's default of false.
          /// therefore, the string is always fully resolved.
          EV_String refString = alo->getIncludeFileFullname(hdr); 
          m_includeFilePaths.Add(refString.getSafeString());
        }
      }
    }
    m_includeFiles.Add(wxT(LIST_DOUBLE_CLICK_PROMPT));
    m_includeFilePaths.Add(wxEmptyString);
  }
  else if(listId == GetCompilerFlagsListId())
  {
    m_compilerFlags.Empty();
    if ( tryShmLock ) // is the semaphore avaliable?)
    {
      int num_flags = alo->getNumCompilerFlags();
      for(int flag = 0; flag < num_flags; flag++)
      {
        wxString flagString = alo->getCompilerFlag(flag);
        if(!flagString.IsEmpty() )
        {
          m_compilerFlags.Add(flagString.c_str());
        }
      }
    }
    m_compilerFlags.Add(wxT(LIST_DOUBLE_CLICK_PROMPT));
  }
  else if(listId == GetLinkerFlagsListId())
  {
    m_linkerFlags.Empty();
    if ( tryShmLock ) // is the semaphore avaliable?)
    {
      int num_flags = alo->getNumLinkerFlags();
      for(int flag = 0; flag < num_flags; flag++)
      {
        wxString flagString = alo->getLinkerFlag(flag);
        if(!flagString.IsEmpty() )
        {
          m_linkerFlags.Add(flagString.c_str());
        }
      }
    }
    m_linkerFlags.Add(wxT(LIST_DOUBLE_CLICK_PROMPT));
  }
  else if(listId == GetLinkerPathListId())
  {
    m_linkerPaths.Empty();
    if ( tryShmLock ) // is the semaphore avaliable?)
    {
      int num_flags = alo->getNumLinkerPaths();
      for(int flag = 0; flag < num_flags; flag++)
      {
        wxString flagString = alo->getLinkerPath(flag);
        if(!flagString.IsEmpty() )
        {
          m_linkerPaths.Add(flagString.c_str());
        }
      }
    }
    m_linkerPaths.Add(wxT(LIST_DOUBLE_CLICK_PROMPT));
  }
  else if(listId == GetIncludePathListId())
  {
    m_includePaths.Empty();
    if ( tryShmLock ) // is the semaphore avaliable?)
    {
      int num_paths = alo->getNumIncludePaths();
      for(int path = 0; path < num_paths; path++)
      {
        wxString pathString = alo->getIncludePath(path);
        if(!pathString.IsEmpty() )
        {
          m_includePaths.Add(pathString.c_str());
        }
      }
    }
    m_includePaths.Add(wxT(LIST_DOUBLE_CLICK_PROMPT));
  }
  else if(listId == GetUnsoListId())
  {
    m_unsoLibraries.Empty();
    if ( tryShmLock ) // is the semaphore avaliable?)
     {
       /// epend library reading here
       int num_deps = alo->getNumDependsOnUnso();
       for(int dep_idx = 0; dep_idx < num_deps; dep_idx++)
       {
         wxString dep_unso = alo->getDependsOnUnso(dep_idx);
         if(!dep_unso.IsEmpty())
         {
           m_unsoLibraries.Add(dep_unso);
         }
       }
    }
    m_unsoLibraries.Add(wxT(LIST_DOUBLE_CLICK_PROMPT));

  }



  if (doReload) awin->ReloadItemsList(listId);
}

bool AppLibView::removeUnso(int whichList, signed int whichItem)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || whichList == wxNOT_FOUND || whichList != GetUnsoListId()){return false;}

   bool doRebuild = false;
   SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
   if ( tryShmLock ) // is the semaphore avaliable?)
   {
       /// coding this such that the object is responsible for 
      if (alo->removeDependsOnUnso(whichItem))
         doRebuild = true;
   }
   return doRebuild;
}


bool AppLibView::removeDependent(int whichList, signed int whichItem)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || whichList == wxNOT_FOUND ){return false;}

   bool doRebuild = false;
   SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
   if ( tryShmLock ) // is the semaphore avaliable?)
   {
     if(whichList == GetDependentListId())
     {
       /// coding this such that the object is responsible for 
       /// not deleting the Double Click on this
       if (alo->removeDependsOnAppl(whichItem))
         doRebuild = true;
     }
   }
   return doRebuild;
}

bool AppLibView::removeDirectory(int whichList, signed int whichItem)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || whichList == wxNOT_FOUND ){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    if(whichList == GetIncludePathListId())
    {
      doRebuild = alo->removeIncludePath(whichItem);
    }
    else if(whichList == GetLinkerPathListId())
    {
      doRebuild = alo->removeLinkerPath(whichItem);
    }
  }
  return doRebuild;
}

bool AppLibView::removeFile(int whichList, signed int whichItem)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || whichList == wxNOT_FOUND || whichItem == wxNOT_FOUND ){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    if(whichList == GetSourceFilesListId())
    {
      doRebuild = alo->removeSourceFile(whichItem);
    }
    else if(whichList == GetIncludeFilesListId())
    {
      doRebuild = alo->removeIncludeFile(whichItem);
    }
  }
  return doRebuild;
}
bool AppLibView::removeFlag(int whichList, signed int whichItem)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || whichList == wxNOT_FOUND || whichItem == wxNOT_FOUND ){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
  
    if(whichList == GetCompilerFlagsListId())
    {
      doRebuild = alo->removeCompilerFlag(whichItem);
    }
    else if(whichList == GetLinkerFlagsListId())
    {
      doRebuild = alo->removeLinkerFlag(whichItem);
    }
  }
  return doRebuild;
}

bool AppLibView::MoveItems( int whichList, int from_item, int num_items, int to_item, bool updateView)
{
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if (frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return false;
  }
  bool doRebuild = false;

  if(whichList == GetLinkerPathListId() || whichList == GetIncludePathListId())
  {
   doRebuild = moveDirectory(whichList, from_item, num_items, to_item);
  }
  else if(whichList == GetSourceFilesListId() || whichList == GetIncludeFilesListId())
  {
   // doRebuild = moveFile(whichList, from_item, num_items, to_item);
  }
  else if(whichList == GetCompilerFlagsListId() || whichList == GetLinkerFlagsListId())
  {
    doRebuild = moveFlag(whichList, from_item, num_items, to_item);
  }
  else if(whichList == GetDependentListId())
  {
    doRebuild = moveDepends(whichList, from_item, num_items, to_item);
  }
  else if(whichList == GetUnsoListId())
   {
     doRebuild = moveUnso(whichList, from_item, num_items, to_item);
   }

  if(doRebuild && updateView)
  {
    RebuildItemsList(whichList);
    if(whichList == GetIncludePathListId())
    {
      // moving paths in the include paths list, may cause display changes in the include files list
      RebuildItemsList(GetIncludeFilesListId());
    }
    DoUpdateViews();
  }
  return doRebuild;
}

bool AppLibView::RemoveItem(int whichList, signed int whichItem, bool updateView)
{
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if (frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return false;
  }

  bool doRebuild = false;
  if(whichList == GetLinkerPathListId() || whichList == GetIncludePathListId())
  {
    doRebuild = removeDirectory(whichList, whichItem);
  }
  else if(whichList == GetSourceFilesListId() || whichList == GetIncludeFilesListId())
  {
   doRebuild = removeFile(whichList, whichItem);
  }
  else if(whichList == GetCompilerFlagsListId() || whichList == GetLinkerFlagsListId())
  {
    doRebuild = removeFlag(whichList, whichItem);
  }
  else if(whichList == GetDependentListId())
  {
    doRebuild = removeDependent(whichList, whichItem);
  }
  else if(whichList == GetUnsoListId())
   {
     doRebuild = removeUnso(whichList, whichItem);
   }
  if(doRebuild && updateView)
  {
    RebuildItemsList(whichList);
    if(whichList == GetIncludePathListId())
    {
      // removing paths from the include paths list, may cause display changes in the include files list
      RebuildItemsList(GetIncludeFilesListId());
    }

    DoUpdateViews();
  }
  return doRebuild;
}


bool  AppLibView::AddItems( int whichList, const wxArrayString& itemArray, bool convertToRelative)
{
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if (frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return false;
  }

  bool doRebuild = false;
  if(whichList == GetLinkerPathListId() || whichList == GetIncludePathListId())
  {
    doRebuild = addDirectories(whichList, itemArray, convertToRelative);
  }
  else if(whichList == GetSourceFilesListId() || whichList == GetIncludeFilesListId())
  {
    doRebuild = addFiles(whichList, itemArray, convertToRelative);
  }
  else if(whichList == GetCompilerFlagsListId() || whichList == GetLinkerFlagsListId())
  {
    doRebuild = addFlags(whichList, itemArray);
  }
  else if(whichList == GetDependentListId())
  {
    doRebuild = addDependents(whichList, itemArray);
  }
  else if(whichList == GetUnsoListId())
  {
    doRebuild = addUnsos(whichList, itemArray);
  }
  if(doRebuild)
  {
    RebuildItemsList(whichList);
    if(whichList == GetIncludeFilesListId())
    {
      // adding files to the include files list may cause changes in the paths list
      RebuildItemsList(GetIncludePathListId());
    }
    else if(whichList == GetIncludePathListId())
    {
      // adding paths to the include paths list, may cause display changes in the include files list
      RebuildItemsList(GetIncludeFilesListId());
    }
    DoUpdateViews();
  }
  return doRebuild;
}


void AppLibView::ReplaceItem( int whichList, const wxString& itemText, signed int index)
{
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if (frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  bool doRebuild = false;
  if(whichList == GetLinkerPathListId() || whichList == GetIncludePathListId())
  {
    doRebuild = replaceDirectory(whichList, itemText, index);
  }
  else if(whichList == GetSourceFilesListId() || whichList == GetIncludeFilesListId())
  {
    doRebuild = replaceFile(whichList, itemText, index);
  }
  else if(whichList == GetCompilerFlagsListId() || whichList == GetLinkerFlagsListId())
  {
    doRebuild = replaceFlag(whichList, itemText, index);
  }
  else if(whichList == GetDependentListId())
  {
    doRebuild = replaceDepends(whichList, itemText, index);
  }
  else if(whichList == GetUnsoListId())
  {
    doRebuild = replaceUnsos(whichList, itemText, index);
  }
  if(doRebuild)
  {
    RebuildItemsList(whichList);
    DoUpdateViews();
  }
}

bool AppLibView::replaceUnsos( int listId, const wxString& itemText, signed int index)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || listId == wxNOT_FOUND || index == wxNOT_FOUND || listId != GetUnsoListId() || itemText.IsEmpty()){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    doRebuild = alo->replaceDependsOnUnso(index, itemText.c_str());
  }
  return doRebuild;
}




bool AppLibView::replaceDepends( int listId, const wxString& itemText, signed int index)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || listId == wxNOT_FOUND || index == wxNOT_FOUND || itemText.IsEmpty()){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    if(listId == GetDependentListId() && !itemText.IsEmpty())
    {  
      UTL_ApplicationLibrary * dep_alo = (UTL_ApplicationLibrary *)TR_FindSymbol ( itemText.c_str(), EV_APPL_LIB );
      if (dep_alo) 
      {
        doRebuild = alo->replaceDependsOnAppl(index, dep_alo);
      }
      else 
      {
        wxString msg = wxString::Format("%s does not exist or is not an Application Library object", itemText.c_str());
        wxMessageBox(msg, wxString::Format(wxT("Warning")), wxOK);
      }
    }
  }
  return doRebuild;
}


bool AppLibView::replaceDirectory( int listId, const wxString& itemText, signed int index)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || listId == wxNOT_FOUND || index == wxNOT_FOUND || itemText.IsEmpty()){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    if(listId == GetLinkerPathListId())
    {  
      doRebuild = alo->replaceLinkerPath(index, itemText.c_str());
    }
    else if (listId == GetIncludePathListId())
    {
      doRebuild = alo->replaceIncludePath(index, itemText.c_str());
    }
  }
  return doRebuild;
}

bool AppLibView::replaceFile( int listId, const wxString& itemText, signed int index)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();

  // 135449 - 2011-06-14 MEM get the current text and compare with new text -- don't do if the same.
  // this is a special case as the source and include files are converted after setting.
  wxString curText = GetItemText(listId, index, 0);
  if(awin == NULL || alo == NULL || listId == wxNOT_FOUND 
     || index == wxNOT_FOUND || itemText.IsEmpty() || itemText.Cmp(curText) == 0){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    if(listId == GetSourceFilesListId())
    {
      doRebuild = alo->renameSourceFile(index, itemText.c_str());
    }
    else if (listId == GetIncludeFilesListId())
    {
      doRebuild = alo->replaceIncludeFile(index, itemText.c_str());
    }
  }
  return doRebuild;
}

bool AppLibView::replaceFlag( int listId, const wxString& itemText, signed int index)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || listId == wxNOT_FOUND || index == wxNOT_FOUND || itemText.IsEmpty()){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    if(listId == GetCompilerFlagsListId())
    {
      doRebuild = alo->replaceCompilerFlag(index, itemText.c_str());
    }
    else if (listId == GetLinkerFlagsListId())
    {
      doRebuild = alo->replaceLinkerFlag(index, itemText.c_str());
    }
  }
  return doRebuild;
}
bool AppLibView::moveDirectory(int listId, int from_item, int num_items, int to_item)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || listId == wxNOT_FOUND || from_item == wxNOT_FOUND || num_items == 0){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    if(listId == GetLinkerPathListId())
    {
      doRebuild = alo->moveLinkerPath(from_item, num_items, to_item);
    }
    else if (listId == GetIncludePathListId())
    {
      doRebuild = alo->moveIncludePath(from_item, num_items, to_item);
    }
  }
  return doRebuild;
}

bool AppLibView::moveUnso( int listId, int from_item, int num_items, int to_item)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || listId == wxNOT_FOUND || from_item == wxNOT_FOUND || num_items == 0){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    if(listId == GetUnsoListId())
    {
      doRebuild = alo->moveDependsOnUnso(from_item, num_items, to_item);
    }
  }
  return doRebuild;
}

bool AppLibView::moveDepends( int listId, int from_item, int num_items, int to_item)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || listId == wxNOT_FOUND || from_item == wxNOT_FOUND || num_items == 0){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    if(listId == GetDependentListId())
    {
      doRebuild = alo->moveDependsOnAppl(from_item, num_items, to_item);
    }
  }
  return doRebuild;
}

bool AppLibView::moveFlag( int listId, int from_item, int num_items, int to_item)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || listId == wxNOT_FOUND || from_item == wxNOT_FOUND || num_items == 0){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    if(listId == GetCompilerFlagsListId())
    {
      doRebuild = alo->moveCompilerFlag(from_item, num_items, to_item);
    }
    else if (listId == GetLinkerFlagsListId())
    {
      doRebuild = alo->moveLinkerFlag(from_item, num_items, to_item);
    }
  }
  return doRebuild;
}


bool AppLibView::addFiles( int whichList, const wxArrayString& fileList, bool convertToRelative)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || fileList.IsEmpty() || whichList == wxNOT_FOUND){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    ApplLibReturnCode retCode = ApplLib_Succeeded;//AA. SPR 145663
    std::list<wxString> lsDupFiles;

    int num_files = fileList.GetCount();
    for(int ii = 0; ii < num_files; ii++)
    {
      if(!fileList[ii].IsEmpty())
      {
        // first determine which way we need to go
        wxFileName filename = fileList[ii];
        wxString ext = filename.GetExt();
        wxString item = fileList[ii];
  
        // if we're told to convert it , then convert it
        if (convertToRelative)
        {
          item = ConvertFilePath(alo, item, convertToRelative);
        }
        if(!ext.IsEmpty() && (ext.CmpNoCase("c")==0 || ext.CmpNoCase("cxx")==0 || ext.CmpNoCase("cpp")==0 || ext.CmpNoCase("cc")==0) && whichList == GetSourceFilesListId()) // hnalband: SPR156507 - added comparison for "c", "cxx" and "cc".
        {
          // tell the object to take the string as given
          retCode = alo->addSourceFileFullname(item.c_str(), false);
          if(retCode == ApplLib_DupFileName)//AA. SPR 145663
          {
            if(lsDupFiles.size() <= MAX_DUP_FILES)
            {
              lsDupFiles.push_back(item);
            }
          }
          doRebuild = true;
        }
        else if(!ext.IsEmpty() && (ext.CmpNoCase("h")==0 || ext.CmpNoCase("hxx")==0 || ext.CmpNoCase("hpp")==0 || ext.CmpNoCase("hh")==0) && whichList == GetIncludeFilesListId()) // hnalband: SPR156507 - added comparison for "hxx", "hpp" and "hh".
        {
          // tell the object to take the string as given.
          retCode = alo->addIncludeFileFullname(item.c_str(), false);
          if(retCode == ApplLib_DupFileName)//AA. SPR 145663
          {
            if(lsDupFiles.size() <= MAX_DUP_FILES)
            {
              lsDupFiles.push_back(item);
            }
          }
          doRebuild = true;
        }
      }
    }
    ShowDupFiles(lsDupFiles);//AA. SPR 145663
  }
  return doRebuild;
}

bool AppLibView::addDirectories( int whichList, const wxArrayString& itemArray, bool convertToRelative)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || itemArray.IsEmpty() || whichList == wxNOT_FOUND){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    int num_items = itemArray.GetCount();
    for(int ii = 0; ii < num_items; ii++)
    {
      if(!itemArray[ii].IsEmpty())
      {
        wxString path = itemArray[ii];
  
        // if we're told to convert it , then convert it
        if (convertToRelative)
        {
          if(path.Last() != '/')
          {
            path += '/';
          }
          path = ConvertFilePath(alo, path, convertToRelative);
        }
  
        if(whichList == GetIncludePathListId())
        {      
          // tell the object to take the string as given
          doRebuild = alo->addIncludePath(path.c_str());
        }
        else if(whichList == GetLinkerPathListId())
        {
          // tell the object to take the string as given
          doRebuild = alo->addLinkerPath(path.c_str());
        }
      }
    }
  }
  return doRebuild;
}

bool AppLibView::addFlags( int whichList, const wxArrayString& itemArray)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || itemArray.IsEmpty() || whichList == wxNOT_FOUND){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    int num_items = itemArray.GetCount();
    for(int ii = 0; ii < num_items; ii++)
    {
      if(!itemArray[ii].IsEmpty())
      {
        if(whichList == GetCompilerFlagsListId())
        {
          doRebuild = alo->addCompilerFlag(itemArray[ii].c_str());
        }
        else if(whichList == GetLinkerFlagsListId())
        {
          doRebuild = alo->addLinkerFlag(itemArray[ii].c_str());
        }
      }
    }
  }
  return doRebuild;
}

bool AppLibView::addUnsos(int listId, const wxArrayString& itemArray)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || itemArray.IsEmpty() || listId != GetUnsoListId()){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    int num_items = itemArray.GetCount();
    for(int ii = 0; ii < num_items; ii++)
    {
      wxString aloName = itemArray[ii];
      if(!aloName.IsEmpty())
      {
       if ( alo->addDependsOnUnso(aloName.c_str()))
          doRebuild = true;
      }
    }
  }
  return doRebuild;
}


bool AppLibView::addDependents( int whichList, const wxArrayString& itemArray)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  if(awin == NULL || alo == NULL || itemArray.IsEmpty() || whichList != GetDependentListId()){return false;}

  bool doRebuild = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if ( tryShmLock ) // is the semaphore avaliable?)
  {
    int num_items = itemArray.GetCount();
    for(int ii = 0; ii < num_items; ii++)
    {
      wxString aloName = itemArray[ii];
      if(!aloName.IsEmpty())
      {
        UTL_ApplicationLibrary * dep_alo = (UTL_ApplicationLibrary *)TR_FindSymbol ( aloName.c_str(), EV_APPL_LIB );
        if (dep_alo && alo->addDependsOnAppl(dep_alo))
          doRebuild = true;
      }
    }
  }
  return doRebuild;
}

void AppLibView::SetBuildPath(const wxString& path, bool convertToRelative)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(alo && awin && tryShmLock ) // is the semaphore avaliable?
  {
    wxString buildPath = path;

    // if we're told to convert it , then convert it
    if (convertToRelative)
    {
      if(buildPath.Last() != '/')
      {
        buildPath += '/';
      }
      buildPath = ConvertFilePath(alo, buildPath, convertToRelative);
    }

    // tell the object to take the string as given
    alo->setBuildPath(buildPath.c_str());
    // update the window using data from the object
    awin->SetBuildPath(alo->getBuildPath());
  }
}

/**
 * Converts the provided path as directed and as necessary and then stores it into the ALO.
 * 
 * @param path
 * @param convertToRelative
 */
void AppLibView::SetUnsoPath(const wxString& path, bool convertToRelative)
{
  AppLibWindow* awin = (AppLibWindow*)GetEditor();
  UTL_ApplicationLibrary * alo = GetContext();
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(alo && awin && tryShmLock ) // is the semaphore avaliable?
  {
    wxString libraryPath = path;

    // if we're told to convert it , then convert it
    if (convertToRelative)
    {
      if(libraryPath.Last() != '/')
      {
        libraryPath += '/';
      }
      libraryPath = ConvertFilePath(alo, libraryPath, convertToRelative);
    }

    // tell the alo to take the string as given
    alo->setLibraryPath(libraryPath.c_str());
    // give it to the widget
    awin->SetLinkedFilename(alo->getLibraryPath());
  }
}

///< for aui gui changes 
void AppLibView::ChangeAuiTitle( const wxString &str )  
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
void AppLibView::OnChangeFilename()
{
  AppLibDocument * adoc = (AppLibDocument*)GetDocument();
  if(adoc)
  {
    ChangeAuiTitle ( adoc->GetFilename() );
  }
}

void AppLibView::ChangeAuiBitmap( ewViewIcons whichicon ) ///< for aui gui changes
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
  if(ctrl && GetWindow() != NULL )
  {
    int page = ctrl->GetPageIndex(m_panel);
    if( page >= 0 )
    {
      wxBitmap m_bitmap = wxNullBitmap;
      {
        SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
        if (tryShmLock) 
        {
          BaseSymbol * bs = GetBaseSymbol();
          if (bs && bs->GetDerivedPrivacy()==stgcore::Privacy::Private)
            m_bitmap = wxBitmap( mini2xpm(MINI_16x16_LOCK));
        }
      }
      if (!m_bitmap.IsOk())
      {
        switch(  whichicon )
        {
          case EwIconObject : m_bitmap = wxBitmap( mini2xpm(MINI_APPLIB) ); // tab_object_xpm );
              break;
          case EwIconCaution: m_bitmap = wxBitmap( mini2xpm(MINI_DIRTY_APPLIB) ); // tab_object_xpm );
              break;
          default : break;
        }
        if( !m_bitmap.IsOk() )
          m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
      }
      ctrl->SetPageBitmap  ( page, m_bitmap );
    }
  }
}

void AppLibView::DoPopupMenu(wxWindow *win, const wxPoint& pos, wxArrayInt& itemList)
{
  if(win && 
     (win->GetId() == GetSourceFilesListId() || win->GetId() == GetIncludePathListId() || win->GetId() == GetLinkerPathListId()))
  {
    doSourceFilesPopupMenu(win, pos, itemList);
  }
}

void AppLibView::doSourceFilesPopupMenu(wxWindow *win, const wxPoint& pos, wxArrayInt& itemList)
{
  if (!UnisonCanAccessSharedMemory() || win == NULL) return;
  wxMenu menu;
  menu.SetTitle (_T("Path Options"));

  wxMenuItem* absoluteItem = menu.Append( IDE_UNSO_ABSOLUTE_PATH, _T("Make Absolute"));
  wxMenuItem* relativeItem = menu.Append( IDE_UNSO_RELATIVE_PATH, _T("Make Relative"));

  bool enableAbsolute = false;
  bool enableRelative = false;

  int num_items = itemList.GetCount();
  for(int ii = 0; ii < num_items && !(enableRelative && enableAbsolute); ii++)
  {
    int item = itemList[ii];
    wxString itemText = GetItemText(win->GetId(), item, 1); 
    bool absoluteItem = ::wxIsAbsolutePath(itemText);

    // yes, these are switched on purpose. If there is at least one absolute path, then enable the 
    // relative menu.
    // If there is at lease one relative path, then enable the absolute menu
    if ( absoluteItem )
    {
      enableRelative = true;
    }
    else
    {
      enableAbsolute = true;
    }
  }
  absoluteItem->Enable(enableAbsolute);
  relativeItem->Enable(enableRelative);
  win->PopupMenu(&menu, pos.x, pos.y);
}

/** Implements closing behaviour. The default implementation calls 
    ewDocument::Close to close the associated document. Does not delete 
    the view. The application may wish to do some cleaning up operations 
    in this function, if a call to ewDocument::Close succeeded. For 
    example, if your views all share the same window, you need to 
    disassociate the window from the view and perhaps clear the window. 
    If deleteWindow is true, delete the frame associated with the view. 
*/
bool AppLibView::OnClose(bool deleteWindow )
{
  if(!GetDocument()->Close())
    return(false);

  Activate(false);

  AppLibDocument * doc = (AppLibDocument*)GetDocument();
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


BaseSymbol * AppLibView::GetBaseSymbol()
{
  AppLibDocument * adoc = (AppLibDocument*)GetDocument();
  return (adoc != NULL)? adoc->GetObject() : NULL;
}  

exIdHandles AppLibView::GetToolbarHandles()
{
  exIdHandles viewToolbarHandles;
  AppLibDocument * adoc = (AppLibDocument*)GetDocument();
  bool amCurrentView = (this == UnisonGetWorkspaceView(EDITOR_WORKSPACE)) 
                        || (adoc == GetDocumentManager()->GetCurrentDocument());

  // SPR 127478 2010-01-06 Removed the check for debugger and can ghost.
  // otherwise, allow them to do this... we'll have to watch on the other end 
  // and do the Ask permission to detach, reset, compile, unload, and load
  if (amCurrentView)
  {
    viewToolbarHandles.Add(BUILD_BUILD_ID); 
    if (UnisonCompileInProcess())  //added in 08.07.2013, by LM, SPR126758  Add Cancel ID to the Toolbar Handle
    {
      viewToolbarHandles.Add(BUILD_CANCEL_ID); 
    }
  }
  else  
  {
    if (UnisonCompileInProcess())
    { 
      viewToolbarHandles.Add(BUILD_CANCEL_ID);   
    }
  }

  return viewToolbarHandles;
}


exIdHandles AppLibView::GetMenuHandles()
{
  exIdHandles viewMenuHandles;
  AppLibDocument * adoc = (AppLibDocument*)GetDocument();
  bool amCurrentView = (this == UnisonGetWorkspaceView(EDITOR_WORKSPACE)) 
                        || (adoc == GetDocumentManager()->GetCurrentDocument());

  bool canExecGhost = UnisonCanExecGhost();

  // SPR 127478 2010-01-06 Removed the check for debugger and can ghost.
   // otherwise, allow them to do this... we'll have to watch on the other end 
   // and do the Ask permission to detach, reset, compile, unload, and load
  if (amCurrentView)
  {
    viewMenuHandles.Add(BUILD_BUILD_ID); 
    viewMenuHandles.Add(BUILD_FORCE_ID);
    viewMenuHandles.Add(BUILD_RELOAD_ID);

    if (canExecGhost && !WaitForDebugger())
    {
      viewMenuHandles.Add(DELETE_MENU_ID);
      viewMenuHandles.Add(COMMENTS_MENU_ID);
  
      viewMenuHandles.Add(LIBRARY_MENU_ID);
      viewMenuHandles.Add(BUILD_DEBUG_ID);
      viewMenuHandles.Add(BUILD_OPTIMIZE_ID);

      viewMenuHandles.Add(VALIDATE_MENU_ID);
      viewMenuHandles.Add(VALIDATE_DUPLICATES_ID);

      // 127373 MEM 12/4/2009 don't allow rename if dirty
      if(!globalAppLibCache.NeedsCompile(GetContext()))
      {
        viewMenuHandles.Add(RENAME_MENU_ID);
      }
    }
	if (UnisonCompileInProcess())   //added in 08.07.2013, by LM, SPR126758  Add Cancel ID to the Menu Handle
    {
		viewMenuHandles.Add(BUILD_CANCEL_ID);
    }
  }
  else
  {
    if (UnisonCompileInProcess())
    {
      viewMenuHandles.Add(BUILD_CANCEL_ID);
    }
  }

  viewMenuHandles.Add(CLOSE_MENU_ID);
  viewMenuHandles.Add(CLOSE_ALL_MENU_ID);

  return viewMenuHandles;
}
/// callable to update the menus based upon the current state of the application library editor. This is responsible for both enabling AND
/// disabling menu items that this view supports
void AppLibView::UpdateMenus()
{
  AppLibDocument * adoc = (AppLibDocument*)GetDocument();
  bool amCurrentView = (this == UnisonGetWorkspaceView(EDITOR_WORKSPACE)) 
                        || (adoc == GetDocumentManager()->GetCurrentDocument());

  if(adoc)
  {
    ex_menubar_manager * menu_bar_manager = adoc->GetDocumentManager()->GetMenuManager();
    if(menu_bar_manager)
    {
      exIdHandles viewMenuHandles;
      bool compileInProcess = UnisonCompileInProcess();
      bool canExecGhost = UnisonCanExecGhost();
      // if we're not the current view, then we're not responsible for keeping these up to date
      if(amCurrentView)
      {
        // 127373 MEM 12/4/2009 don't allow rename if dirty
        if(!globalAppLibCache.NeedsCompile(GetContext()))
        {
          viewMenuHandles.Add(RENAME_MENU_ID);
        }
  
        // these no longer turn off while running, so the switching of views will take
        // care of the build and force build menus.        
  //      viewMenuHandles.Add(BUILD_BUILD_ID); // make all dirty
  //      viewMenuHandles.Add(BUILD_FORCE_ID); // force make all

        viewMenuHandles.Add(DELETE_MENU_ID);
        viewMenuHandles.Add(COMMENTS_MENU_ID);
        viewMenuHandles.Add(LIBRARY_MENU_ID);
        viewMenuHandles.Add(BUILD_DEBUG_ID);
        viewMenuHandles.Add(BUILD_OPTIMIZE_ID);

        viewMenuHandles.Add(VALIDATE_MENU_ID);
        viewMenuHandles.Add(VALIDATE_DUPLICATES_ID);

        // if we're not the current view, then we're not 
        // responsible for keeping these up to date
        if(canExecGhost && !WaitForDebugger() && !compileInProcess)
        {
          menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          menu_bar_manager->enable_off(viewMenuHandles);
        }
      }
	  viewMenuHandles.Empty(); ////added in 08.07.2013, by LM, SPR126758  Cancel Application Library
	  viewMenuHandles.Add(BUILD_CANCEL_ID);
	  if (compileInProcess)
	  {  
		  menu_bar_manager->enable_on(viewMenuHandles);
	  }
	  else
	  {
		  menu_bar_manager->enable_off(viewMenuHandles);
	  }
    }
  }
}

/// something else called this to update specific toolbar items based upon the system and document state
void AppLibView::UpdateToolbars()
{
  AppLibDocument * adoc = (AppLibDocument*)GetDocument();
  bool amCurrentView = (this == UnisonGetWorkspaceView(EDITOR_WORKSPACE)) 
                        || (adoc == GetDocumentManager()->GetCurrentDocument());
  if(adoc && amCurrentView)
  {
    // no longer anything to do for this at runtime.
    // we no longer enable/disable the build actions during test run. So only
    // the switching of the views will affect this.
  }
}

void AppLibView::OnFind(wxFindDialogEvent& event) // find event handlers 3-15-07 VG
{
  wxEventType type = event.GetEventType();

  // wxLogMessage( wxT("AppLibWindow::OnFind() m_panel =0x%X "), (int)GetEditor()  );

  if(GetEditor())
    ((AppLibWindow*)GetEditor())->DoRefresh();

  wxBell();

  //   fprintf(stderr,"IdeHtmlView::OnFind() type=%d, flags=%d, id=%d, skipped=%d\n",
  // 	  event.GetEventType(), event.GetFlags(), event.GetId(), event.GetSkipped() );

  if( m_panel && ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT ) )
  {
#if 0
    if( m_panel->FindString ( event.GetFindString(), 
                              (event.GetFlags() & wxFR_MATCHCASE) == wxFR_MATCHCASE,
                              true) == 0 ) // no match
    {
      wxLogMessage( wxT("No more matches for %s"), event.GetFindString().c_str() );
      wxBell();
      wxMessageBox(_T("There are no more matches."), _T("Search"), wxOK);
      m_panel->ResetSearch();  
    }
#endif
  }
}




// edit event handlers
void AppLibView::OnCommand (wxCommandEvent &event )
{
  // wxLogMessage( wxT("AppLibView::OnCommand() id = %d"),  event.GetId() );
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame == NULL || m_panel == NULL){return;}

  ewDocManager * docManager = GetDocumentManager();
  bool loadOnly = false;
  switch(event.GetId())
  {
    case BUILD_RELOAD_ID: loadOnly = true;
    case BUILD_BUILD_ID:
    case BUILD_FORCE_ID:
      {
        IdeCompileDocument *compileme = (IdeCompileDocument *)docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );
  
        if(compileme == NULL) // create and initialize the service
        {
          compileme = (IdeCompileDocument *) docManager->CreateService( "Compile", wxDOC_SILENT, 0 );
          compileme->SetFrame( frame ); 
        }

        if(compileme)
        {
          ewBaseSymbolArray baseArray;
          globalAppLibCache.CopyBaseSymbolArray(baseArray, false);
          if (loadOnly)
            compileme->Reload(baseArray);
          else
            compileme->Build(baseArray, event.GetId() == BUILD_FORCE_ID);
        } 

        // instruct event processing that we have dealt with this event 
        // and to go away and never darken our doors again.
        event.Skip(false);
      }
      break;
    case COMMENTS_MENU_ID:
      {
        AppLibDocument * adoc = (AppLibDocument*)m_viewDocument;
        ewObjectCommentDialog(GetEditor(), adoc->GetObject());
  
        // instruct event processing that we have dealt with this event 
        // and to go away and never darken our doors again.
        event.Skip(false);
      }
      break;
    case BUILD_DEBUG_ID:
    case BUILD_OPTIMIZE_ID:
      {
        // figure out are we really doing all
        int answer = wxID_OK;
        bool auto_save_check = frame->GetSettings()->GetBool("/Browser/AutoCompile");  
        if(!auto_save_check)
        {
          wxString msg = wxT("Changing the library build type requires a rebuild \n"\
                             "and reload of the libraries. Ok to continue?");
          answer = LtxDontAskDialog (frame, wxT("Warning"), msg, wxT("/Browser/AutoCompile"));
        }

        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if( answer != wxID_OK || !UnisonCanExecGhost() || !tryShmLock)
        {
          return;
        }
  
        SharedMemory::lock shmLock;
        globalAppLibCache.SetLibraryType(event.GetId() == BUILD_OPTIMIZE_ID);
  
        // although the applib documents don't do anything specific for compile complete,
        // we need this to kick any open AppLib and the browsers
        // this lets the rest of the system ignore this message if they don't care
        docManager->UpdateAllViews((wxObject*)exVIEW_REASON_COMPILE_STATUS);
  
        IdeCompileDocument *compileme = (IdeCompileDocument *)docManager->FindDocument("Compile", ewDOCVIEW_SERVICE );
        if(compileme == NULL) // create and initialize the service
        {
          compileme = (IdeCompileDocument *) docManager->CreateService( "Compile", wxDOC_SILENT, 0 );
          compileme->SetFrame( frame ); 
        }
  
        // doing all
         if(compileme) 
        {
          ewBaseSymbolArray baseArray;
          globalAppLibCache.CopyBaseSymbolArray(baseArray, false);
          compileme->Build(baseArray, true);
        }
        // instruct event processing that we have dealt with this event 
        // and to go away and never darken our doors again.
        event.Skip(false);
      }
      break;   
      case VALIDATE_DUPLICATES_ID:
      {
        ewBaseSymbolArray baseArray;
        globalAppLibCache.CopyBaseSymbolArray(baseArray, false);
        std::vector<std::string> libraryNames;
        for(int ii = 0; ii < baseArray.GetCount(); ii++)
        {
            UTL_ApplicationLibrary *appLibObj = (UTL_ApplicationLibrary *) baseArray[ii];
            if (appLibObj)
                libraryNames.push_back(appLibObj->getDescription()->get_dll_filename());
        }
        DuplicateSymbolsValidation (libraryNames);
      }
      break;
      break;
        default:
      {
        event.Skip(); // let the docmanager handle this event
      }
    }
}


/**
*              A P P  L I B   D O C U M E N T
*/

/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(AppLibDocument, ewDocument)


AppLibDocument::AppLibDocument()
:ewDocument (),
m_app_lib_obj(NULL), m_last_directory_visited(wxEmptyString)
{
  //IdeConfigAccess * access = NULL;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  /*if(frame)
  {
    access = frame->GetConfigAccess();
  }*/

}

AppLibDocument::~AppLibDocument()
{
  m_app_lib_obj = NULL;
}

/// returns the last visited directory. If non visited by this editor,
/// then initialize it to the load from file path
wxString AppLibDocument::initLastVisitedDirectory()
{
  if(m_app_lib_obj)
  {
    m_last_directory_visited = getLoadFromPath(m_app_lib_obj);
  }
  return m_last_directory_visited;
}

wxString AppLibDocument::GetLastVisitedDirectory()
{
  if(m_last_directory_visited.IsEmpty())
  {
    return initLastVisitedDirectory();
  }
  return m_last_directory_visited;
}

bool AppLibDocument::ValidBaseSymbol(bool checkEmpty)
{
  if (checkEmpty && m_app_lib_name.IsEmpty())
    return true;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    if(!m_app_lib_name.IsEmpty())
    {
	  BaseSymbol * bs = FindVisibleObjectPointer( m_app_lib_name.c_str() );
      return ( bs != NULL && bs == m_app_lib_obj );      
    }
  }
  return false; // we should only be calling this from the client message processing so, I assume that we have the semaphore.
}

void AppLibDocument::RegisterObjects()
{
// Don't Register or UnRegister...it looks like it works on a BaseSymbol, but
// in the current implementation, it Registers/UnRegister(the dangerous one) the WHOLE 
// of TestTool from BaseSymbol update notifications. Not just this doc/BaseSymbol.

  // SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  // if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  // {
  //   if(m_app_lib_obj && WindowID != 0 && !m_app_lib_obj->AmIRegistered())
  //   {
  //     m_app_lib_obj->Register();
  //   }
  // }
}

void AppLibDocument::UnregisterObjects()
{
// Don't Register or UnRegister...it looks like it works on a BaseSymbol, but
// in the current implementation, it Registers/UnRegister(the dangerous one) the WHOLE 
// of TestTool from BaseSymbol update notifications. Not just this doc/BaseSymbol.

  // SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  // if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  // {
  //   if(m_app_lib_obj && WindowID != 0 && m_app_lib_obj->AmIRegistered())
  //   {
  //     m_app_lib_obj->UnRegister(WindowID);
  //   }
  // }
}
bool AppLibDocument::OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
                                       int16 message3, int16 message4, int16 message5)
{
  bool wasHandled = false;
  BaseSymbol * objPtr = (BaseSymbol *)client_obj_ptr;
  
  // the BaseSymbol sends out a EV_APPL_LIB as the Notify message (???) but that's ok because of the
  // potential for a double message with test objects in flownodes (keeps all the handling the same)
  // So, we only react to this that's why I didn't ask to have this changed... 2009-07-14 MEM
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
  
      switch(message1)
      {
        case EV_APPL_LIB:
              if(GetObject() == objPtr)
              {
                wxString title = objPtr->GetName();
                SetFilename(title, true);
              }
          break;
        case EV_INTERTOOL:
          if(GetObject() == objPtr)
          {
            switch( message2)
            {
              case UTL_ApplicationLibrary::VALUE_CHANGED:
                {
                  UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_APPLIB_ANY);
                }
              break;
            }
          }
            break;
        case EV_GLOBAL_REFRESH:
        case EV_QUEUED_EVENTS:
        case EV_END_SAVE_TP:
          {
             UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_APPLIB_ANY);
          }
    		break;
      }
    }
  return(true);
}



UTL_ApplicationLibrary *AppLibDocument::GetObject() 
{
  return(m_app_lib_obj);
}

// load,new,close? will call this to change the 
// test object context.
int AppLibDocument::SetObject( UTL_ApplicationLibrary *fc )
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
    if(m_app_lib_obj != NULL && m_app_lib_obj != fc && WindowID != 0 && m_app_lib_obj->AmIRegistered())
    {
      m_app_lib_obj->UnRegister(WindowID);
    }

    m_app_lib_name = wxEmptyString;
    m_app_lib_obj = fc;
    AppLibView * view = (AppLibView*) GetFirstView();
  
    if(m_app_lib_obj)
    {
      m_app_lib_name = m_app_lib_obj->GetName();
    }
    if(view && view->IsKindOf(CLASSINFO(AppLibView)))
    {
      view->SetObject(m_app_lib_obj, AppLibWindow::AL_REBUILD_ALL);
    }  
    RegisterObjects();
  }
  return(0);
}


// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
    not be empty), and calls SaveObject. If SaveObject returns true, the
    document is set to unmodified; otherwise, an error message box is
    displayed.
*/
bool AppLibDocument::OnSaveDocument( const wxString& ) // filename
{
  // doesnt need to implement save 
  return(true);
}

void AppLibDocument::GlobalRefresh()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
    // we need to recover from the global refresh
    UTL_ApplicationLibrary *appLibObj = (UTL_ApplicationLibrary *) TR_FindSymbol(m_app_lib_name, EV_APPL_LIB);
    SetObject( appLibObj );
  }
}

/** Constructs an input file stream for the given filename (which must 
    not be empty), and calls LoadObject. If LoadObject returns true, the
    document is set to unmodified; otherwise, an error message box is 
    displayed. The document's views are notified that the filename has 
    changed, to give windows an opportunity to update their titles. All 
    of the document's views are then updated.
 */
bool AppLibDocument::OnOpenDocument(const wxString& filename)
{
  UTL_ApplicationLibrary *appLibObj = NULL;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
    appLibObj = (UTL_ApplicationLibrary *)TR_FindSymbol ( filename.c_str(), EV_APPL_LIB );
    m_app_lib_name = filename;

    SetObject( appLibObj );
    SetFilename(filename, true);
  }
  return(appLibObj != NULL);
}


/** The default implementation calls OnSaveModified and
    DeleteContents, makes a default title for the document, 
    and notifies the views that the filename (in fact, the 
    title) has changed. 

    116488 needed to add new object naming...
    Hmmm this happens too late in the sequence.
*/
bool AppLibDocument::OnNewDocument()
{
  // fix the tab, both the filename and (document)title are valid
  if(GetFirstView())
    ((AppLibView*)GetFirstView())->ChangeAuiTitle ( GetFilename() );
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
    UTL_ApplicationLibrary *appLibObj = (UTL_ApplicationLibrary *)new(BASE_SHMINFO)UTL_ApplicationLibrary( GetFilename().c_str());
    // if it loaded, continue.
    SetObject( appLibObj );
  
    // if it works return true, otherwise return false.
    return(true);
  }
  return false;
}



/**   You may need to override this if your document view maintains
      its own record of being modified (for example if using wxTextWindow
      to view and edit the document).
      @return  true if the document has been modified since the
      last save, false otherwise.
*/
bool AppLibDocument::IsModified(void) const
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
void AppLibDocument::Modify(bool mod)
{  
  ewDocument::Modify(mod);
  /// @bug what to do about this! the STC has no DiscardEdits type function - do we care?
}

void AppLibDocument::DebugDump()
{
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if (frame)frame->SetStatusText(_T(AtSrcBrkptString(ASB_USER)));
    else wxLogMessage(wxT(AtSrcBrkptString(ASB_DEBUG)));
    return;
  }

  wxLogMessage( wxT("AppLibDocument::DebugDump()") );
  wxLogMessage( wxT("UTL_ApplicationLibrary = 0x%tX"), (uintptr_t)GetObject() ); 
  wxLogMessage( wxT("view = 0x%tX"), (uintptr_t)GetFirstView());
  if(GetFirstView())
  {
    wxLogMessage( wxT("\t-panel = 0x%tX"), (uintptr_t)(((AppLibView*)GetFirstView())->GetEditor()) );
  }
}



/****************************************************************************************************************
*            												A P P  L I B  L I S T
****************************************************************************************************************/
IMPLEMENT_CLASS(AppLibListCtrl, UnisonListCtrl)

BEGIN_EVENT_TABLE ( AppLibListCtrl, UnisonListCtrl )
EVT_LIST_END_LABEL_EDIT( wxID_ANY,    AppLibListCtrl::OnEditLabel)
EVT_LIST_ITEM_ACTIVATED( wxID_ANY,    AppLibListCtrl::OnListDClick) 
EVT_LIST_KEY_DOWN(wxID_ANY,    AppLibListCtrl::OnKeyDown)
EVT_SIZE(                             AppLibListCtrl::OnSize)
EVT_SET_FOCUS(AppLibListCtrl::OnSetFocus)
END_EVENT_TABLE ()

/** 
		clears the arrays that hold the object names and
		icon indexes.
*/
void AppLibListCtrl::ClearList() 
{
	SetItemCount(0);
}

/// make us turn into edit mode
void AppLibListCtrl::OnListDClick(wxListEvent& event) 
{ 
	Edit(event.GetIndex());
}

void AppLibListCtrl::DoRefresh() ///< gets fresh composition data from the view
{
  AppLibView * view =  (AppLibView*)GetView();
  if(view == NULL){return;}

  view->RebuildItemsList(GetId());
  Reload();
}

void AppLibListCtrl::Reload()
{
	ClearList(); 
  AppLibView * view =  (AppLibView*)GetView();
  if(view == NULL){return;}

  int num_items = view->GetNumItems(GetId());
  SetItemCount(num_items);	// since we are wxLC_VIRTUAL, we need to update this manually.
}

// if negative, then we're moving up. else move down.
void AppLibListCtrl::MoveSelected(int to_offset)
{
  AppLibView * view =  (AppLibView*)GetView();
  if(view == NULL){return;}
  
  signed int item = -1;
  signed int from_row = wxNOT_FOUND;
  wxArrayInt selected;

  signed int num_rows = 0;
  for(;;)
  {
    item = GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if(item == -1 || item == GetItemCount()-1){
     break;
    }

    num_rows++;

    if (from_row == wxNOT_FOUND) from_row = item;    
  }
  if (num_rows > 0) 
  {
    if (view->MoveItems(GetId(), from_row, num_rows, from_row+to_offset, true))
    {
      SelectRange(from_row+to_offset, num_rows);    
    }
  }
}


/** 
	This function may be overloaded in the derived class for a control 
	with wxLC_VIRTUAL style. It should return the attribute for the for 
	the specified item or NULL to use the default appearance parameters.
	wxListCtrl will not delete the pointer or keep a reference of it. 
		You can return the same wxListItemAttr pointer for every 
	OnGetItemAttr call.
		The base class version always returns NULL.

	@param  item is the row index in the list control
	@return  returns an wxListItemAttr or NULL.
*/
wxListItemAttr *AppLibListCtrl::OnGetItemAttr( long item ) const 
{
	if( item < 0 ) return(NULL);
  wxString fileName = OnGetItemText(item, 0);

	if(m_usesBlankAttr && fileName.Cmp(LIST_DOUBLE_CLICK_PROMPT)== 0)
	{
	  return (wxListItemAttr *)&m_blank_row_attr;
	}
	return(NULL);
} 

/**
	 This function must be overloaded in the derived class for a 
	 control with wxLC_VIRTUAL style having an image list (if the 
	 control doesn't have an image list, it is not necessary to overload 
	 it). It should return the index of the items image in the controls 
	 image list or -1 for no image. In a control with wxLC_REPORT 
	 style, OnGetItemImage only gets called for the first column of
	 each line.
	 The base class version always returns -1.

	 @param  item is the row index in the list control.
	 @return  returns the icon index for the row in the imagelist. or -1
 */
int AppLibListCtrl::OnGetItemImage(long item) const
{
	return(-1);
}

/**
	 Overload this function in the derived class for a control with 
	 wxLC_VIRTUAL and wxLC_REPORT styles in order to specify the 
	 image index for the given line and column.
	 The base class version always calls OnGetItemImage for the 
	 first column, else it returns -1.
	 @param  item is the row index in the list control.
	 @return  returns the icon index for the row in the imagelist. or -1
*/
int AppLibListCtrl::OnGetItemColumnImage(long item, long ) const
{
  return(-1);
} 

void AppLibListCtrl::OnSize(wxSizeEvent& event)
{
  wxSize newSize = event.GetSize();

  int num_columns = GetColumnCount();
  if(num_columns > 0)
  {
    int reserved_size = 0;
    for(int cc = 0; cc < num_columns - 1; cc++)
    {
      reserved_size += GetColumnWidth(cc);
    }
    int new_width = newSize.GetWidth() - reserved_size;
    if (new_width > 0) SetColumnWidth(num_columns-1, new_width);

  }

  event.Skip();
}

void AppLibListCtrl::OnKeyDown(wxListEvent& event)
{
  AppLibView * view =  GetAppLibView();
  if(view == NULL || event.IsEditCancelled()){return;}

  int keyCode = event.GetKeyCode();
  signed int index = event.GetIndex();

  wxListItem oldItem;
  oldItem.SetId(index);
  GetItem(oldItem);
  wxString oldString = oldItem.GetText();

  wxListCtrl * listctrl = (wxListCtrl*)wxWindow::FindWindowById(GetId(), NULL);
  if(listctrl && listctrl->IsKindOf(CLASSINFO(UnisonListCtrl))) 
  {
    UnisonListCtrl * uniListCtrl = (UnisonListCtrl*)listctrl;
    if(uniListCtrl && view && !event.GetText().IsEmpty() && oldString.Cmp(LIST_DOUBLE_CLICK_PROMPT) != 0 
      && event.GetKeyCode() == WXK_DELETE)      
    {
      wxString msg = wxString::Format(wxT("Ok to remove selected items?"));
      int answer = wxMessageBox(msg, wxString::Format(wxT("Warning")), wxOK|wxCANCEL|wxICON_QUESTION,this);
      if(answer == wxOK)
      {
        wxArrayInt itemList;
        int num_items = uniListCtrl->GetSelections(itemList);

        // reverse our selected index list because we don't want the indices to keep changeing
        itemList.Sort(IntBackwardsSort);
        for(int ii = 0; ii < num_items; ii++)
        {
          view->RemoveItem(GetId(), itemList[ii]);
        }
        view->RebuildItemsList(GetId());
        view->DoUpdateViews();
        uniListCtrl->SetSelectAll(false);
      }
    }
  }


	event.Skip();      
}


// event handlers
void AppLibListCtrl::OnEditLabel(wxListEvent& event)
{
  AppLibView * view =  GetAppLibView();
  if(view == NULL || event.IsEditCancelled()){return;}

  signed int index = event.GetIndex();

  wxListItem oldItem;
  oldItem.SetId(index);
  GetItem(oldItem);
  wxString oldString = oldItem.GetText();

  if(!event.GetText().IsEmpty())
  {
    // if the oldstring is not the prompt, then this is a replace
    if(oldString.Cmp(LIST_DOUBLE_CLICK_PROMPT) != 0)      
    {
      view->ReplaceItem(GetId(), event.GetText(), index);
    }
    else
    {
      if (event.GetText().Cmp(LIST_DOUBLE_CLICK_PROMPT) == 0)
      {
        event.Veto();
      }
      // else this is a simple append
      else
      {
        wxArrayString fileArray;
        fileArray.Add(event.GetText());
        if (view->AddItems(GetId(), fileArray, false))
        {
          Reload(); // to update the number of items in the virtual list
          EnsureVisible(GetItemCount()-1);
          SelectRange(GetItemCount()-1, 1); // select last
          RefreshItems(0, GetItemCount()-1);
        }
      }
    }
  }
  // if the event string is empty, then we're deleting the file
  else
  {
    // make sure there's a file at the location
    if(oldString.Cmp(LIST_DOUBLE_CLICK_PROMPT) != 0)
    {
       if (view->RemoveItem(GetId(), event.GetIndex(), true))
       {
         SelectRange(GetItemCount(), 1); // select last
         RefreshItems(0, GetItemCount());
       }
    }
    else event.Veto();
  }
}
/// List control tells the AUI manager that they've got focus. 
/// That way the pane will show as active
void AppLibListCtrl::OnSetFocus(wxFocusEvent& event)
{
  // call the virtual handler
 // wxLogMessage(wxT("list control::OnListCtrlSetFocus"));
  UnisonAuiChildFocusEvent(this);
  event.Skip(false);
}


/****************************************************************************************************************
*            												A P P  L I B   F I L E   L I S T
****************************************************************************************************************/
IMPLEMENT_CLASS( AppLibFileListCtrl, AppLibListCtrl )

BEGIN_EVENT_TABLE ( AppLibFileListCtrl, AppLibListCtrl )
EVT_CONTEXT_MENU(                     AppLibFileListCtrl::OnContextMenu)
EVT_MENU_RANGE (IDE_UNSO_FIRST, IDE_UNSO_LAST, AppLibFileListCtrl::OnCommand )
END_EVENT_TABLE ()


// ctor, dtors
AppLibFileListCtrl::AppLibFileListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,
                                       signed int style,ewView *view ) : AppLibListCtrl (parent, id, pos, size, style,view)
{
  InsertColumn ( 0, "Files", wxLIST_FORMAT_LEFT, 250 ); // stupido
  InsertColumn ( 1, "Paths", wxLIST_FORMAT_LEFT, 450 ); // stupido                                                   // 
}

AppLibFileListCtrl::~AppLibFileListCtrl() 
{
	m_view = NULL;
}  

void AppLibFileListCtrl::OnContextMenu(wxContextMenuEvent& event)
{
	wxPoint point = event.GetPosition();
	// If from keyboard
	if(point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	}
	else {
		point = ScreenToClient(point);
	}
	showContextMenu(point);
}

void AppLibFileListCtrl::OnCommand ( wxCommandEvent& event) 
{
  AppLibFileListCtrl * non_const_this = (AppLibFileListCtrl*)this;
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

  AppLibView * view =  non_const_this->GetAppLibView();
  if( view == NULL || !canAccessSharedMemory) return;

  if(GetId() == view->GetSourceFilesListId())
   {
    wxArrayInt itemList;
    GetSelections(itemList);

    switch (event.GetId())
    {
      case IDE_UNSO_RELATIVE_PATH:
      case IDE_UNSO_ABSOLUTE_PATH:
        {
          view->ConvertPath(GetId(),itemList, event.GetId() == IDE_UNSO_RELATIVE_PATH);
        }
        break;
    }
  }
}  


void AppLibFileListCtrl::showContextMenu(const wxPoint& pos)
{
  AppLibFileListCtrl * non_const_this = (AppLibFileListCtrl*)this;
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

  AppLibView * view =  non_const_this->GetAppLibView();
  if( view == NULL || !canAccessSharedMemory) return;

  wxArrayInt itemList;
  GetSelections(itemList);

  view->DoPopupMenu(non_const_this, pos, itemList);
}


/**
	 This function must be overloaded in the derived class for a control 
	 with wxLC_VIRTUAL style. It should return the string containing the 
	 text of the given column for the specified item.
	 
	 @param  item is the row index in the list control.
	 @return  returns a string from the virtual datasource.
*/
wxString AppLibFileListCtrl::OnGetItemText( long item, long col) const 
{
	// wxLogMessage( wxT("IdeTranscript::OnGetItemText (%d,%d)"), item, col  );
  AppLibFileListCtrl * non_const_this = (AppLibFileListCtrl*)this;
  AppLibView * view =  non_const_this->GetAppLibView();
	if( item < 0 || view == NULL) return(wxEmptyString);

  return view->GetItemText(GetId(), item, col); 
}



/****************************************************************************************************************
*            													A P P  L I B   D I R   L I S T
****************************************************************************************************************/
BEGIN_EVENT_TABLE ( AppLibDirListCtrl, AppLibListCtrl )
EVT_CONTEXT_MENU(                     AppLibDirListCtrl::OnContextMenu)
EVT_MENU_RANGE (IDE_UNSO_FIRST, IDE_UNSO_LAST, AppLibDirListCtrl::OnCommand )
END_EVENT_TABLE ()

IMPLEMENT_CLASS( AppLibDirListCtrl, AppLibListCtrl )

// ctor, dtors
AppLibDirListCtrl::AppLibDirListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,
                                     signed int style,ewView *view, bool usesBlankAttr ) 
: AppLibListCtrl (parent, id, pos, size, style,view, usesBlankAttr)
{
}

AppLibDirListCtrl::~AppLibDirListCtrl() 
{
	m_view = NULL;
}  


void AppLibDirListCtrl::OnContextMenu(wxContextMenuEvent& event)
{
	wxPoint point = event.GetPosition();
	// If from keyboard
	if(point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	}
	else {
		point = ScreenToClient(point);
	}
	showContextMenu(point);
}

void AppLibDirListCtrl::OnCommand ( wxCommandEvent& event) 
{
  AppLibDirListCtrl * non_const_this = (AppLibDirListCtrl*)this;
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

  AppLibView * view =  non_const_this->GetAppLibView();
  if( view == NULL || !canAccessSharedMemory) return;

  if(GetId() == view->GetLinkerPathListId() || GetId() == view->GetIncludePathListId())
   {
    wxArrayInt itemList;
    GetSelections(itemList);

    switch (event.GetId())
    {
      case IDE_UNSO_RELATIVE_PATH:
      case IDE_UNSO_ABSOLUTE_PATH:
        {
          view->ConvertPath(GetId(),itemList, event.GetId() == IDE_UNSO_RELATIVE_PATH);
        }
        break;
    }
  }
}

void AppLibDirListCtrl::showContextMenu(const wxPoint& pos)
{
  AppLibDirListCtrl * non_const_this = (AppLibDirListCtrl*)this;
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

  AppLibView * view =  non_const_this->GetAppLibView();
  if( view == NULL || !canAccessSharedMemory) return;

  wxArrayInt itemList;
  GetSelections(itemList);

  view->DoPopupMenu(non_const_this, pos, itemList);
}

/**
	 This function must be overloaded in the derived class for a control 
	 with wxLC_VIRTUAL style. It should return the string containing the 
	 text of the given column for the specified item.
	 
	 @param  item is the row index in the list control.
	 @return  returns a string from the virtual datasource.
*/
wxString AppLibDirListCtrl::OnGetItemText( long item, long col) const 
{
	// wxLogMessage( wxT("IdeTranscript::OnGetItemText (%d,%d)"), item, col  );
  AppLibFileListCtrl * non_const_this = (AppLibFileListCtrl*)this;
  AppLibView * view =  non_const_this->GetAppLibView();
	if( item < 0 || view == NULL) return(wxEmptyString);

  return view->GetItemText(GetId(), item, col);
}


/****************************************************************************************************************
*            													A P P  L I B   D I R   L I S T
****************************************************************************************************************/
BEGIN_EVENT_TABLE ( AppLibFlagsListCtrl, AppLibListCtrl )
EVT_CONTEXT_MENU(                     AppLibFlagsListCtrl::OnContextMenu)
EVT_MENU_RANGE (IDE_UNSO_FIRST, IDE_UNSO_LAST, AppLibFlagsListCtrl::OnCommand )
END_EVENT_TABLE ()


IMPLEMENT_CLASS( AppLibFlagsListCtrl, AppLibListCtrl )

// ctor, dtors
AppLibFlagsListCtrl::AppLibFlagsListCtrl(wxWindow *parent,const wxWindowID id,const wxPoint& pos,const wxSize& size,
                                     signed int style,ewView *view ) : AppLibListCtrl (parent, id, pos, size, style,view)
{
}

void AppLibFlagsListCtrl::OnContextMenu(wxContextMenuEvent& event)
{
	wxPoint point = event.GetPosition();
	// If from keyboard
	if(point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	}
	else {
		point = ScreenToClient(point);
	}
	showContextMenu(point);
}

void AppLibFlagsListCtrl::OnCommand ( wxCommandEvent& WXUNUSED(event)) 
{
  /// TODO: AppLibFlagsListCtrl::OnCommand no popups have been defined for this
}

void AppLibFlagsListCtrl::showContextMenu(const wxPoint& WXUNUSED(pos))
{
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

  /// TODO: AppLibFlagsListCtrl::showContextMenu no popups have been defined for this
}



/**
	 This function must be overloaded in the derived class for a control 
	 with wxLC_VIRTUAL style. It should return the string containing the 
	 text of the given column for the specified item.
	 
	 @param  item is the row index in the list control.
	 @return  returns a string from the virtual datasource.
*/
wxString AppLibFlagsListCtrl::OnGetItemText( long item, long col) const 
{
	// wxLogMessage( wxT("IdeTranscript::OnGetItemText (%d,%d)"), item, col  );
  AppLibFileListCtrl * non_const_this = (AppLibFileListCtrl*)this;
  AppLibView * view =  non_const_this->GetAppLibView();
	if( item < 0 || view == NULL) return(wxEmptyString);

  return view->GetItemText(GetId(), item, col);
}



