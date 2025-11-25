/**  
    This file contains the unison, enVision object finder dialog box
*/

#ifndef EWOBJECTFINDER_H
  #include <ewObjectFinder.h>
#include "include/UTL_ImmediateMode.h"
#endif
#include <wx/filename.h>

#ifndef EVO_EXTERNALREF_HXX
#endif
#include <Levels.hxx>
#include <PinState.hxx>
#include <Log.hxx>
#include <EVO_Search.hxx>
#include <UNO_Margin.h>
#include <PatternDebug.hxx>   
#include <UTL_SerMap.h>
#include "UNO_DeviceSetup.h"

#ifndef EVO_CTEST_HXX
#endif

#if !defined(EVO_MSD_HXX)
#endif
#ifndef UNISON_FRAMEWORK_H
  #include <UnisonFramework.h>
#endif

#ifndef EVO_SYNCREFERENCE_HXX
#endif
#ifndef UTL_BASEMID_H
  #include <UTL_BaseMid.h>
#endif

#ifndef UTL_FUNCTIONCALL_H
#endif
#ifndef UTL_UTEST_H
  #include <UTL_UTest.h>
#endif
#ifndef BIN_HXX
#endif
#ifndef DEVICE_HXX
#endif
#ifndef NEW_FLOW_HXX
#endif
#ifndef HARDWARE_HXX
#endif
#ifndef LEVELS_HXX
#endif
#ifndef LOG_OBJECT_HXX
#endif
#ifndef MEMORY_DESCRIPTOR_HXX
#endif
#ifndef WAFER_DESCRIPTOR_HXX
  #include <WaferDescriptor.hxx>
#endif
#ifndef PIN_STATE_HXX
#endif
#ifndef EVO_TRIGGER_HXX
#endif
#ifndef MEMORY_BITMAP_HXX
  #include <MemoryBitMap.hxx>
#endif
#ifndef EVO_MSD_HXX
#endif
#ifndef WFCAPTURE_HXX
#endif
#ifndef EVO_EXPRCONTEXT_HXX
#endif
#ifndef EVO_EXTINTF_HXX
  #include <EVO_ExtIntf.hxx>
#endif
#ifndef SUSPEND_STATE_HXX
  #include <SuspendState.hxx>
#endif
#ifndef PATTERNGROUP_HXX
#endif
#ifndef TIPATTERN_HXX
#endif
#ifndef EVO_GDT_HXX
  #include <EVO_GDT.hxx>
#endif
#ifndef EVO_EXPROBJECT_HXX
  #include <EVO_ExprObject.hxx>
#endif
#ifndef UTL_BREAKPOINT_H
#include <UTL_Breakpoint.h>
#endif
#ifndef UTL_LIMITTABLE_H
#include <UTL_LimitTable.h>
#endif

#ifndef EVO_ICON_HXX
  #include <EVO_Icon.hxx>
#endif
using namespace std;

#ifndef ICONSUPPORTH
  #include <IconSupport.h>
#endif
#ifndef UTILITY_H
  #include <utility.h>
#endif

#ifndef TREELISTCTRL_H
#endif
#include <wx/listctrl.h>
#include <wx/checklst.h>
#ifndef __WX__SIZERPROD__
  #include <guibuilder.h>
#endif
#ifndef LTX_CONTROLS_HXX
#include <ltxControls.h>
#endif
#include <UNO_WaveformTable.h>// 147751 MEM 2013-04-22

extern Display *DisplayP;  // MEM 146032 04-15-2013

#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
WX_DEFINE_OBJARRAY(ewBaseSymbolArray);

using ::Levels;
// to use the GUI_TEST_ON test functions, set LOCAL_CFLAGS "-DGUI_TEST_ON"
void test_object_creation_deletion();
void test_object_cloning();


deque<ClientMessageRecord*> clientMessages;
deque<ClientMessageRecord*> destroyMessages;  // 131474

// 116488 116488 talk to enVision symbol table-ish

#include <ev_motif_common.hxx>
#include <fnmatch.h>

UTL_ApplicationLibrary *CreateApplicationLibraryObject(const char * libraryName);
UTL_ImmediateMode *CreateImmediateModeObject(const char * libraryName);

#ifdef UNUSED_IDE_LIB_CODE
/** is name an existing enVision object
    @param name is the name of a prospect object 
    @return returns the ev_type if the name is an enVision object.
    If is not an object or an empty string was passed in, it 
    returns EV_NOTHING
*/
ev_type ewIsObject ( const wxString &name )  
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || name.IsEmpty() || !tryShmLock ) return(EV_NOTHING);
  BaseSymbol *what = TR_FindDisplaySymbol(name.c_str(), EV_FLOWNODE);
  if(what && what->GetType() == EV_FLOWNODE)
  {
    what = ((EVO_FlowNode*)what)->GetSharedFlowNode();
  }
  if (what == NULL) what = TR_FindSymbol ( name.c_str() );
  if( what ) return(what->GetType());
  return(EV_NOTHING);
}
#endif // UNUSED_IDE_LIB_CODE

ev_type ewGetType(BaseSymbol *bs)
{
  if(bs)
  {
    // 143556 MEM 2012-07-25 Removed hybrid TestGroup/ConcurrentTestGroup code
    return bs->GetType();
  }
  return EV_NULL_SYMBOL;
}

#ifdef UNUSED_IDE_LIB_CODE
//given an obj, get the ev type, then convert to string.
wxString ewObjectToTypeName (const wxString & name) 
{
  ev_type theType = ewObjectType(name); 
  return(ewObjectTypeName(theType));
}
#endif // UNUSED_IDE_LIB_CODE

wxString ewConvertTypeString(const wxString& type_value)
{
  /*if(type_value.Cmp("Test") == 0)
   {
     wxT("TestGroup");
   }
   else if(type_value.Cmp("ConcurrentTest") == 0)
   {
     wxT("ConcurrentTestGroup");
   }
*/
   return type_value;
}
// convert Test and ConcurrentTest to TestGroup and ConcurrentTestGroup respectively
void ewConvertTypeStrings(wxArrayString& type_strings)
{
  for(int ii = 0; ii < type_strings.GetCount(); ii++)
   {
     if(type_strings[ii].Cmp("Test") == 0)
     {
       type_strings[ii] = wxT("TestGroup");
     }
     else if(type_strings[ii].Cmp("ConcurrentTest") == 0)
     {
       type_strings[ii] = wxT("ConcurrentTestGroup");
     }
   }
}

UNO_TestGroup * ewGetTestGroupFromName(const wxString& name)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || name.IsEmpty() || !tryShmLock) return(NULL);

   BaseSymbol *what = TR_FindDisplaySymbol(name.c_str(), EV_UTEST); // returns a flownode
   if(what && what->GetType() == EV_FLOWNODE)
    {
      what = ((EVO_FlowNode*)what)->GetSharedFlowNode(); // this should now be a TestGroup
    }
   if(what && what->GetType() == EV_TESTGROUP)
   {
     return (UNO_TestGroup*)what;
   }
   return NULL;
}
/** ev_type of an existing enVision object
    @param name is the name of a prospect object 
    @return returns the ev_type if the name is an enVision object.
    If is not an object or an empty string was passed in, it 
    returns EV_NOTHING
*/
ev_type ewObjectType ( const wxString &name )  
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || name.IsEmpty() || !tryShmLock) return(EV_NOTHING);

  BaseSymbol *what = TR_FindDisplaySymbol(name.c_str(), EV_UTEST); // returns a flownode
  if(what && what->GetType() == EV_FLOWNODE)
  {
    what = ((EVO_FlowNode*)what)->GetSharedFlowNode(); // this should now be a TestGroup
  }
  else if(what == NULL)
  {
    what = TR_FindDisplaySymbol(name.c_str(), EV_CTEST); // returns a flownode
    if(what && what->GetType() == EV_FLOWNODE)
     {
       what = ((EVO_FlowNode*)what)->GetSharedFlowNode(); // this should now be a CTestGroup
     }
  }

  if (what == NULL) what = TR_FindSymbol ( name.c_str() );

  if( what ) 
  {
    // 143556 MEM 2012-07-25 removed special handling for SharedFlowNodes that are TestGroups
    return(what->GetType());
  }
  return(EV_NOTHING);
}

/** ev_type of an existing enVision object
    @param name is the name of a prospect object 
    @return returns the ev_type if the name is an enVision object.
    If is not an object or an empty string was passed in, it 
    returns EV_NOTHING
*/
ev_type ewObjectType ( BaseSymbol * bs )  
{
  BaseSymbol * what = bs;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || bs == NULL || !tryShmLock) return(EV_NOTHING);

  if(what && what->GetType() == EV_FLOWNODE)
  {
    what = ((EVO_FlowNode*)what)->GetSharedFlowNode();
  }
  if( what ) 
  {
    // 143556 MEM 2012-07-25 Removed hybrid TestGroup/CTestGroup code
    return(what->GetType());
  }
  return(EV_NOTHING);
}


/** ev_type of a type string. Returns EV_NOTHING on error
 */

ev_type ewGetTypeFromString ( const wxString &name )  
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory()|| name.IsEmpty() || !tryShmLock) return(EV_NOTHING);

  // Short circuit sure test since we don't have a new ev_type for it
  // SureTest is basically a UTLTestMethod with the name ev_type
  if (name.Cmp(GetSureTestString().c_str()) == 0)
    return ev_GetType("UTLTestMethod");

  return(ev_GetType(name.c_str()));
}

/** get the names of this type object 
    kinda like the guts of enVision_object_list...
    @param objnamelist is a array to fill with matching type object names
    @param objtype is the ev_type you are interested in
*   @return returns the number of names it found.
* 
*   NOTE: If objtype is EV_UTEST or EV_CTEST, then
*   look for the flownode of the right type
*/
int ewObjectNames (wxArrayString &objnamelist, ev_type objtype ) 
{
  if( objtype == EV_BEGIN_TYPES ) return(0);
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || objtype == EV_NOTHING || !tryShmLock) return(0);

  int num = 0; 
  char_list_xt *Items = NULL;

  if(ewIsATestGroup(objtype))
  {
    num = TR_GetNumOfNames ( EV_FLOWNODE ); // get number of SM objects
    Items = new char_list_xt ( num, OBJECT_NAME_LENGTH ); 
    TR_GetDisplayNameList(Items->get_list(),  num, OBJECT_NAME_LENGTH, objtype);
  }
  else
  {
    num = TR_GetNumOfNames ( objtype ); // get number of SM objects
    // make the transport structure...
    Items = new char_list_xt ( num, OBJECT_NAME_LENGTH ); 
  TR_GetNameList ( Items->get_list(), num, OBJECT_NAME_LENGTH, objtype );
  }
  if(Items)
  {
  //copy Items into objnamelist - how ineficient
  int nn = 0, len = Items->list_length();
  for( nn=0; nn<len; nn++)  // copy into wx consumable form
  {
    char * tmp = Items->get_entry(nn);
    if(tmp && *tmp)
    {
      objnamelist.Add( tmp);
    }
  }
  delete Items;
  Items = NULL;
  }
  return(num);
}

wxString ewObjectTypeName ( ev_type objtype ) // ev_type name
{
  return(ev_GetTypeStr( objtype )); // get ev_type name 
}

wxString ewGetDisplayTypeName(ev_type objtype ) // ev_type name
{
  // 143556 MEM 2012-07-25 Removed hybrid TestGroup/CTestGroup code
  return(ev_GetTypeStr( objtype )); // get ev_type name 
}

wxString ewGenerateName ( ev_type objtype ) // auto-generate a unique name for this ev_type
{
  return(getUniqueName(objtype));
}

#ifdef UNUSED_IDE_LIB_CODE
/*
 * FUNCTION:    getUniqueName
 * PURPOSE:     creates a string containing a unique name for the given type
 *
 *              caller is responsible for releasing the created string
 */
char * getUniqueName(const char * prefix)
{
    int ii = 0;
    int max_iterations = 10000; // one would imagine this would be enough
    int prefix_len = 0;
    char * str = NULL;

    if(prefix == NULL) {
        prefix = "Unknown_Type"; // got to give it something!
    }

    // allocate enough space to hold the prefix and 20 characters
    // for uniqueness
    prefix_len = strlen(prefix);
    str = new char[prefix_len + 20];

    if(str == NULL) {
        return str; // out of memory?
    }

    SharedMemory::lock shmLock;
    for(ii = 0; ii < max_iterations; ii++) {
        sprintf(str, "%s_%d", prefix, ii);
        if ( !TR_SymbolExists ( str ) ) {
            break; // we're done when we find a string that doesn't already exist.
        }
    }
    // at least we tried
    if(ii == max_iterations) {
        sprintf(str, "%s__", prefix);
    }
    return str;
}
#endif // UNUSED_IDE_LIB_CODE

// 135783 2011-08-02 MEM Need to be able to see that this message is an ev_type message.
// When objects send their ev_type as the first argument, it often means you're getting a rename.
bool ewIsEvType(ev_type the_type)
{
  return (EV_BEGIN_TYPES < the_type  && the_type < EV_END_TYPES);
}


bool ewIsEvtypeSupported(ev_type which)
{
  // The tool is disallowing these from being input into the object finder as the system services
  // mix their ev_types and strings.
  switch(which)
  {
    case EV_FLOW:
    case EV_SEARCH: // gary says there is nothing curretly asking for this in U1.0 methods and functions
    case EV_SUBFLOW:
    case EV_FLOWNODE:
    case EV_NEW_FLOW:
     return false;
  }
  return true;
}

 // 143919 MEM 2012-08-08 Removed ewTemplateevType b/c we weren't using it


int ewSystemEvtype ( ev_type which ) // object type the user doesnt need,want to see 
{                                    // from objmantool
  switch( which )
  {
    case EV_RESERVED_WORD:                   /* EVO_SymbolTable reserved word */
    case EV_MID_TEST_METHOD:
    case EV_MID_USER_FUNC:
    case EV_MID_DLOG_FORMAT:
    case EV_MID_EXT_INTF:
    case EV_NULL_SYMBOL:             
      return(true);
    default : return(false);  // new types are assumed to be non-obsolete...
  }
  return(false);  
}
// checks that the pointer is in the list
int ewBaseSymbolIndex(ewBaseSymbolArray& obj_list,BaseSymbol*bs)
{
  if(bs != NULL)
  {
    for(int ii = 0; ii < obj_list.GetCount(); ii++)
    {
      BaseSymbol* obj = obj_list[ii];
      if(obj == bs)
      {
        return ii;
      }
    }
  }
  return wxNOT_FOUND;
}

// require calling function to have semaphore
bool ewIsExternalRefType(EVO_ExternalRef * eref, EVO_ExternalRef::ExternalRefType theType)
{
  return(eref? (eref->get_external_type_val() == theType) : false);
}

// adds only the contents of the eref, not the eref itself
void ewGetExternalRefContents(EVO_ExternalRef* eref, ewBaseSymbolArray& obj_list, bool recursive)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(eref && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    int num = eref->total_files (); // do all evsos or whatever.

    for(int jj=0; jj<num; jj++)
    {
      BaseSymbol * objx = eref->get_object_list(jj); // get the head of the list
      while( objx )                   // and walk it.
      {
        obj_list.Add(objx);

        if(objx->GetType() == EV_EXTERNAL_REF && recursive)
        {
          EVO_ExternalRef * ref = (EVO_ExternalRef*)objx;
          ewGetExternalRefContents(ref, obj_list, recursive);
        }
        objx = objx->GetNextEvaObject();
      }
    }
  }
}


wxString ewGetExtRefName(EVO_ExternalRef * eref)
{
  wxString name = wxEmptyString;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(eref && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    name = eref->get_source_file(0);
  }
  return(name);
}

wxString ewGetExtRefFullName(EVO_ExternalRef * eref)
{
  wxString name = wxEmptyString;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(eref && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    name = eref->get_source_path();
    if(name.IsEmpty())
    {
      name = wxT("./");
    }
    if(!wxEndsWithPathSeparator(name))
    {
      name += "/";
    }
    name += eref->get_source_file(0);
  }
  return(name);
}

/// Gets all of the external references currently loaded. Returns an allocated array of
/// base symbol objects if sucessful, otherwise returns NULL.
/// filter - filters OUT anything not matching this type
/// upon return, num_allocated is set to the number of slots in the list whether they are empty or not.
/// NOTE: Caller is responsible for delete[]ing the allocated array
/// WARNING: If filtered, the list is NOT SQUISHED
BaseSymbol** ewGetExtRefObjects(int& num_allocated, int filter)
{
  num_allocated = 0;
  BaseSymbol** list = NULL;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    num_allocated = TR_GetNumOfNames( EV_EXTERNAL_REF, NULL, NULL, true );
    if( num_allocated > 0 )
    {
      list = new BaseSymbol*[ num_allocated ];
      memset( list, 0, sizeof( BaseSymbol* ) * num_allocated );
      EV_GetObjectPtrList( list, num_allocated, EV_EXTERNAL_REF, NULL, true );

      if(filter > -1)
      {
        int length = num_allocated;
        for(int ii = 0; ii < length ;  ii++)
        {
          if(!ewIsExternalRefType((EVO_ExternalRef*)list[ii], (EVO_ExternalRef::ExternalRefType)filter))
          {
            list[ii] = NULL;
          }
        }
      }
    }
  }
  return(list);
}

BaseSymbol *ewLookupExtRef ( const char *filename ) 
{   
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!UnisonCanAccessSharedMemory() || !tryShmLock) {return NULL;}
  EVO_ExternalRef *erf = EVO_ExternalRef::SearchExtref(filename);
  return(erf);
}

/// returns the result of input.IsSameAs(bs->GetName()) or false if error
bool ewRenameBasesymbol( BaseSymbol *bs, wxString& new_name ) 
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(bs && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    // validate name first
    std::string err;
    if (EV_CheckNameSyntax((char *)new_name.c_str(), err) == false)
    {
         wxString message;
         message.sprintf(wxT(err.c_str()));
         wxMessageBox(message, wxT("Error creating object"), wxOK |wxICON_ERROR, evFindSuitableParent());
         return(false);
    }

    bs->Rename((char*)new_name.c_str()); 

    // check it to be sure!
    const char * set_name = bs->GetDisplayName();
    return(new_name.IsSameAs(set_name));
  }
  return(false);
}

/**
 * Given a string array of the type names, ewFindObjectName2 displays the object 
 * finder dialog for the user to choose an object. 
 * 
 * @param parent     suitable parent for the object finder dialog
 * @param arrytypes  string of type name that represents the input filteredList 
 * @param filteredList string array of the items to show in the object list 
 * @param objectlist The user's selection(s) go into this string array.
 * 
 * @return Number of selected items. -1 if user clicked cancel
 */
int ewFindFilteredObjectName( wxWindow * parent, const wxString& arrytypes,wxArrayString& filteredList,
                              wxArrayString& objectlist, const wxString& seed) 
{
  // create the dialog from evObjectDialog subclass
  evFilteredObjectDialog dlg( parent, wxID_ANY, wxT("Filtered Object Finder"), arrytypes, filteredList, 
                              wxDefaultPosition,wxSize(25,30), 
                              wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );

  dlg.FinalizeColumns();
  dlg.MapDialog(seed);

  int selected_count = -1;
  if( dlg.ShowModal() == wxID_OK )
  {
    //update the 
    selected_count = dlg.GetSelectedObjectNames(objectlist);
  }
  else
    objectlist.Empty();

  return(selected_count);  
}

/**
 * Given a string array of the type names, ewFindObjectName2 displays the object 
 * finder dialog for the user to choose an object. 
 * 
 * @param parent     suitable parent for the object finder dialog
 * @param types      string array of type names
 * @param objectlist The user's selection(s) go into this string array.
 * @param creationAllowed
 *                   tells the object finder whether to enable the New button
 * @param multiSelect
 *                   tells the object finder whether to allow multiple selection.
 * 
 * @return Number of selected items. -1 if user clicked cancel
 */
int ewFindObjectName2( wxWindow * parent, const wxArrayString& arrytypes, wxArrayString& objectlist, 
                       const wxString& seed, bool creationAllowed, bool multiSelect, bool forceTMResultRetVal) 
{
  // create the dialog from evObjectDialog subclass
  evObjectDialog dlg( parent, wxID_ANY, wxT("Object Finder"),arrytypes, arrytypes,creationAllowed, 
                      multiSelect, wxDefaultPosition, wxSize(25,30), 
                      wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );
  dlg.FinalizeColumns();
  dlg.MapDialog(seed);
  dlg.SetForceTMResultRetRval(forceTMResultRetVal);

  int selected_count = -1;
  if( dlg.ShowModal() == wxID_OK )
  {
    //update the 
    selected_count = dlg.GetSelectedObjectNames(objectlist);
  }
  else
    objectlist.Empty();

  return(selected_count);  
}


/** ewFindExternalRef is a wrapper call for handling the
 *  evExtRefDialog external reference finder
 * 
 * @param parent     suitable parent for the object finder dialog
 * @param creationAllowed
 *                   tells the object finder whether to enable the New button
 * returns BaseSymbol* to the selected external
 * reference or NULL if user clicked the
 */
EVO_ExternalRef * ewFindExternalRef(wxWindow * parent,  bool creationAllowed)
{
  // create the dialog from evObjectDialog subclass
  wxArrayString arrytypes;
  arrytypes.Add(ewObjectTypeName(EV_EXTERNAL_REF));

  evExtRefDialog dlg( parent,arrytypes, arrytypes, creationAllowed, wxDefaultPosition, wxSize(25,30),
                      wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP );
  dlg.FinalizeColumns();
  dlg.MapDialog();

  if( dlg.ShowModal() == wxID_OK )
  {
    //update the 
    return(dlg.GetSelectedExternalRef());
  }
  return(NULL);
}


// Special case the test objects. 144853  MEM 2012-09-27 updated to optionally check for ConcurrentTestGroups
bool ewAllowsTestGroup(const wxArrayString& types, bool bIncludeCTestGroups)
{
  for(int ii = 0; ii < types.GetCount(); ii++)
  {
    // 143556 MEM 2012-07-25
    if(types[ii].Cmp(wxT("TestGroup"))  == 0 
       || (bIncludeCTestGroups && types[ii].Cmp(wxT("ConcurrentTestGroup")) == 0))
    {
      return true;
    }
  }
  return false;
}

// Special case the test objects. 144853  MEM 2012-10-11 updated to optionally check for ConcurrentTestGroups
bool ewIsATestGroup(const wxString& type, bool bIncludeCTestGroups)
{
  if(!type.IsEmpty() && 
     (type.IsSameAs(wxT("TestGroup")) 
        || (bIncludeCTestGroups && type.IsSameAs(wxT("ConcurrentTestGroup")))))
  {
    return true;
  }
  return false;
}

bool ewIsATestGroup(const BaseSymbol * bs)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(bs && UnisonCanAccessSharedMemory() && tryShmLock)
  {

    ev_type theType = bs->GetType();
    // 143556 MEM 2012-07-25
    if(theType == EV_TESTGROUP || theType == EV_CTESTGROUP)
     {
       const EVO_SharedFlowNode* fn = (const EVO_SharedFlowNode*)bs;
       return fn->IsTestGroup() || fn->IsCTestGroup();
     }
  }
  return false;
}


// MEM 2012-04-16 SPR 142201 Helper function to pull out an imbedded test group from the passed in
// flownode. Note that we return NULL if this is not some type of TestGroup.
BaseSymbol* ewExtractTestGroup(BaseSymbol*bs)
{
   // 143919 MEM 2012-08-08 should have been any kind of test group 
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(bs && UnisonCanAccessSharedMemory() && tryShmLock && ewIsATestGroup(bs))
   {
     return bs;
  }
  return NULL;
}



bool ewIsAConcurrentTestGroup(const BaseSymbol * bs)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(bs && UnisonCanAccessSharedMemory() && tryShmLock)
   {
     ev_type theType = bs->GetType();
     return theType == EV_CTESTGROUP;  // 143919 MEM 2012-08-08
  }
   return false;
}

bool ewIsATestGroup(ev_type type)
{
  return type == EV_CTESTGROUP || type == EV_TESTGROUP; // 143556 MEM 2012-07-25
}

IMPLEMENT_CLASS ( evExtRefDialog, evObjectDialog )

BEGIN_EVENT_TABLE(evExtRefDialog, evObjectDialog )
EVT_COMMAND (wxID_ANY, wxEVT_COMMAND_TEXT_UPDATED, evExtRefDialog::OnTextUpdate)
END_EVENT_TABLE()

evExtRefDialog::evExtRefDialog (wxWindow* parent, const wxArrayString& arrytypes,const wxArrayString& selectedtypes,
                                bool creationAllowed,const wxPoint& pos,const wxSize& size, signed int style, const wxString& name)
: evObjectDialog(parent, wxID_ANY, wxT("External Reference Finder"), arrytypes, selectedtypes, creationAllowed,false, pos, size, style, name),
m_objnamelist(NULL)
{
}

evExtRefDialog::~evExtRefDialog()
{
  if(m_objnamelist)
  {
    delete [] m_objnamelist;
    m_objnamelist = NULL;
  }
}

void evExtRefDialog::DoNewButton()
{
  EVO_ExternalRef * eref = NewExternalRefDialog(this);
  void WaitForObjectProcessorDone();
  WaitForObjectProcessorDone();
  MapDialog(eref);
}

void evExtRefDialog::OnTextUpdate(wxCommandEvent& event)
{
    if (m_searchFilterText && m_searchFilterText->GetId() == event.GetId())
    {
        MapDialog();
    }
}

// returns a pointer to the base symbol if an object has been created otherwise NULL
EVO_ExternalRef * NewExternalRefDialog(wxWindow *parent)
{
  EVO_ExternalRef * bs = NULL;
  UnisonFrame * uFrame = UnisonGetFrame();
  if(uFrame == NULL || !UnisonCanAccessSharedMemory()){
    return(bs);
  }

  wxString descrBuf = wxT("Unison Files (*.uno)|*.uno|Envision Files (*.evo)|*.evo");
  int FilterIndex = -1;
  bool done = false;

  while(!done)
  {
    wxString pathTmp;
    wxGenericFileDialog dfile(parent, "Create a new or select an existing file", uFrame->GetLastDirectory(), wxEmptyString, 
                              descrBuf, wxFD_OPEN, wxDefaultPosition);
    if(dfile.ShowModal() == wxID_OK )
    {
      pathTmp = dfile.GetPath();

      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if(!pathTmp.IsEmpty() && tryShmLock)
      {
        // we'll have to find the External Ref associated with this file
        wxFileName fileName = pathTmp;
        if(fileName.GetExt().CmpNoCase(wxT("uno"))!=0)
        {
          fileName.SetExt(wxT("uno"));
        }
        if(fileName.GetFullName().IsEmpty() ) // So no name given, should error
        {
          return(NULL);
        }

        // update our global
        uFrame->SetLastDirectory(fileName.GetPath());

        bs = (EVO_ExternalRef*)ewLookupExtRef ( fileName.GetFullPath().c_str() );
        if(bs == NULL)
        {
          // full name is the file name + extension (but without the path)
          bs = EVO_ExternalRef::Create( fileName.GetFullName().c_str(),fileName.GetPath().c_str(),(EVO_ExternalRef*) NULL, true );    // init it???
        }
      }
    }
    done = true;
  }
  return(bs);
}
/// fill in the contents of the dialog. the external reference list is more simplistic than the
/// objectfinder. we only have external references
void evExtRefDialog::MapDialog(BaseSymbol * base_seed)
{
  if(m_objects == NULL){
    return;
  }
  wxBeginBusyCursor();

  // turn off the selection listening to the notification during the mapping
  // wish there was api to not notify
  SetIgnoreNotify(true);

  m_objects->DeleteAllItems();
  wxString value = wxEmptyString;
  signed int display_index = 0;

  if(m_objnamelist)
  {
    delete [] m_objnamelist;
    m_objnamelist = NULL;
  }
  // we have to copy the selected type strings because the setting of selected will cause
  // selection messages to be set to ewObjectDialog::OnSelection which changes our stored copy of 
  // selected type strings
  wxArrayString currentlySelectedTypes = GetSelectedTypeStrings();
  int num_selected = currentlySelectedTypes.GetCount();

  // now update the visuals
  if(num_selected == 1)
  {
    int num_in_list = m_sparseIconList->GetCount();
    if(ewGetTypeFromString(currentlySelectedTypes[0]) == EV_EXTERNAL_REF)
    {
      int num_objs = 0;
      m_objnamelist = ewGetExtRefObjects(num_objs, EVO_ExternalRef::EVO);
      int mini = m_sparseIconList->Index(ev_type2mini(EV_EXTERNAL_REF));
      int image_index = mini != wxNOT_FOUND ? mini : m_imagelist->GetImageCount()-2; // last is private now

      for(int obj = 0; m_objnamelist != NULL && obj < num_objs; obj++)
      {
        if(m_objnamelist[obj] != NULL)
        {
          EVO_ExternalRef* eref = (EVO_ExternalRef*)m_objnamelist[obj];
          wxString objName = ewGetExtRefName(eref);
          wxString pathName = ewGetExtRefFullName(eref);
          if(!objName.IsEmpty() && DoRegexFilter(objName))
          {
            display_index = m_objects->InsertItem(9999, objName);
            m_objects->SetItem(display_index, EVOBJ_TYPE_COL, pathName);

            m_objects->SetItemColumnImage(display_index, EVOBJ_NAME_COL, image_index);
            m_objects->SetItemData(display_index, reinterpret_cast<long>(eref));

            if(base_seed && base_seed == eref)
            {
              m_objects->SetItemState(display_index, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
              m_objects->EnsureVisible(display_index);
            }
          }
        }
      }
    }
  }

  // let's not ignore the notification any more
  SetIgnoreNotify(false);
  wxEndBusyCursor();
}

EVO_ExternalRef * evExtRefDialog::GetSelectedExternalRef()
{
  EVO_ExternalRef *bs = NULL;
  int num_selected = m_objects->GetSelectedItemCount();
  signed int item = -1;
  for(int sel = 0; sel < num_selected; sel++)
  {
    item = m_objects->GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if(item != -1)
    {
      break; // we're done
    }
  }

  if(item != -1)
  {
    bs = (EVO_ExternalRef*)m_objects->GetItemData(item);
  }
  return(bs);
}

int evExtRefDialog::GetSelectedObjectNames(wxArrayString& arry)
{
  arry.Empty();

  int num_selected = m_objects->GetSelectedItemCount();
  signed int item = -1;
  for(int sel = 0; sel < num_selected; sel++)
  {
    item = m_objects->GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if(item == -1)
    {
      break; // we're done
    }

    wxListItem info;
    info.SetId(item);
    info.SetColumn(EVOBJ_TYPE_COL);

    if(m_objects->GetItem(info))
    {
      wxString selectedString = info.GetText();
      if(!selectedString.IsEmpty())
      {
        arry.Add(selectedString);
      }
    }
  }
  return(arry.GetCount());
}

void evExtRefDialog::FinalizeColumns()
{
  SetIgnoreNotify(true);

  m_objects->InsertColumn ( EVOBJ_NAME_COL, "Name" ); // stupido
  m_objects->SetColumnWidth( EVOBJ_NAME_COL, EVOBJ_NAME_WIDTH);
  m_objects->InsertColumn ( EVOBJ_TYPE_COL, "Path" ); // stupido
  m_objects->SetColumnWidth( EVOBJ_TYPE_COL, EVOBJ_TYPE_WIDTH);
  m_objects->Connect(m_objects->GetId(), wxEVT_SIZE, 
                     wxSizeEventHandler( evObjectDialog::OnResize ), NULL, this);

  m_filter->InsertColumn ( EVOBJ_TYPE_COL, "Allowed Types" ); // stupido
  m_filter->SetColumnWidth( EVOBJ_TYPE_COL, EVOBJ_NAME_WIDTH);


  // first add the allowed types
  int num_types = _allowed_types.Count();
  signed int display_index = 0;
  for(int ii = 0; ii <num_types; ii++ )
  {
    wxString typeName = _allowed_types[ii];
    if(!typeName.IsEmpty())
    {
      ev_type theType = ewGetTypeFromString(typeName);
      int mini = m_sparseIconList->Index(ev_type2mini(theType));
      int image_index = mini != wxNOT_FOUND ? mini : m_imagelist->GetImageCount()-2; // last is private now

      display_index = m_filter->InsertItem(9999, typeName);     
      m_filter->SetItemColumnImage(display_index, EVOBJ_NAME_COL, image_index);
      m_filter->SetItemData(display_index, display_index);
    }
  }


  // we have to copy the selected type strings because the setting of selected will cause
  // selection messages to be set to ewObjectDialog::OnSelection which changes our stored copy of 
  // selected type strings
  wxArrayString currentlySelectedTypes = GetSelectedTypeStrings();
  int num_selected = currentlySelectedTypes.GetCount();
  for(int ss = 0; ss < num_selected; ss++)
  {
    wxString typeName = currentlySelectedTypes[ss];
    if(!typeName.IsEmpty())
    {
      signed int index = m_filter->FindItem(0L, typeName);
      if(index != wxNOT_FOUND)
      {
        m_filter->SetItemState(index, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
      }
    }
  }
  SetIgnoreNotify(false);
}


#define LISTRESIZE 16

IMPLEMENT_CLASS ( evMultiListDialog, wxDialog )

BEGIN_EVENT_TABLE(evMultiListDialog, wxDialog )
EVT_LIST_ITEM_ACTIVATED (wxID_ANY,  evMultiListDialog::OnDClick )
END_EVENT_TABLE()

evMultiListDialog::evMultiListDialog (wxWindow* parent, wxWindowID id, const wxString& title,
                                      bool creationAllowed, bool multiSelect, const wxPoint& pos, 
                                      const wxSize& size, signed int style, const wxString& name ) 
: wxDialog (parent,id,title,pos,size,style,name), m_ignore_notify(false),
m_objects(NULL),  m_new_button(NULL), m_filter(NULL), m_creation_allowed(creationAllowed)
{
    // text definition of the dialog box contents
  wxGuiBuilder gbf(
                  "V{"
                  "  %w>"
                  "	 V{ "
                  "  	H{$1+,1 V{H{'Filter:'[---------]+,1:pfSearchFilterText}^+ H{$2+,2}+,1}+,2}+,1"
                  "   }+,1"
                  "   H{[_CANCEL_]['New...']:newObjButton [_OK_]}.1a"
                  "}+,2"
                  );

  signed int list_style = wxLC_REPORT | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN;
  list_style |= (multiSelect != true)? wxLC_SINGLE_SEL : 0;

  // create the objects list dynamically
  m_objects = new wxListCtrl( parent, wxID_ANY, wxDefaultPosition, 
                              wxSize(EVOBJ_NAME_WIDTH+LISTRESIZE+EVOBJ_TYPE_WIDTH, 250), 
                              list_style, wxDefaultValidator, "objectListCtrl");
  m_filter = new wxListCtrl( parent, wxID_ANY, wxDefaultPosition, 
                             wxSize(EVOBJ_NAME_WIDTH+LISTRESIZE, 230), 
                             wxLC_REPORT | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN, 
                             wxDefaultValidator, "filterListCtrl");

  gbf << wxGbWindowStub( 1, m_filter );  // Subsitute in the combo widget
  gbf << wxGbWindowStub( 2, m_objects );  // Subsitute in the object list
  gbf << wxGbTextCtrl(wxT("pfSearchFilterText"), &m_searchFilterText, wxID_ANY);
  gbf << wxGbButton("newObjButton", &m_new_button); // Subsitute in our new button

  if( gbf.Build(this, wxID_ANY)) // make the dialog appear, if built properly
  {
    gbf.GetSizer()->Fit(this);
    SetSizer( gbf.GetSizer()); // install sizer into dialog box at declared dialog box size
    //SetMinSize ( GetClientSize() ); // tell dialog that this is also the min size
    SetMinSize ( wxSize(540,500) ); // dlg->GetClientSize() );

    Centre(); // centers the dialog box on the display.

    m_filter->Connect(m_filter->GetId(), wxEVT_SIZE, 
                wxSizeEventHandler( evMultiListDialog::OnResize ), NULL, this);
    m_new_button->Enable(m_creation_allowed);
  }
}

void evMultiListDialog::OnResize(wxSizeEvent& event)
{
  // resize the columns to be the width of the window
  if(event.GetId() == m_filter->GetId())
  {
    m_filter->SetColumnWidth(EVOBJ_NAME_COL, event.GetSize().GetWidth() - LISTRESIZE );
  }
  else if(event.GetId() == m_objects->GetId())
  {
    int used_width = m_objects->GetColumnWidth(EVOBJ_TYPE_COL);
    int remaining =  event.GetSize().GetWidth() - LISTRESIZE - used_width;

    m_objects->SetColumnWidth(EVOBJ_NAME_COL,
                              remaining < EVOBJ_NAME_WIDTH ? EVOBJ_NAME_WIDTH : remaining );
  }
  // don't let the others do their thing...
  event.Skip();
}
/// make a local copy of the evtype array
void evMultiListDialog::SetAllowedTypeString(const wxArrayString& arrytypes)
{
  _allowed_types = arrytypes;
  _allowed_types.Sort();
  ewConvertTypeStrings(_allowed_types);
}

void evMultiListDialog::SetSelectedTypeStrings(const wxArrayString& selection)
{
  _selected_types = selection;
  ewConvertTypeStrings(_selected_types);
}

int evMultiListDialog::GetSelectedObjectNames(wxArrayString& arry)
{
  arry.Empty();

  int num_selected = m_objects->GetSelectedItemCount();
  signed int item = -1;
  for(int sel = 0; sel < num_selected; sel++)
  {
    item = m_objects->GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if(item == -1)
    {
      break; // we're done
    }

    wxListItem info;
    info.SetId(item);
    info.SetColumn(EVOBJ_NAME_COL);

    if(m_objects->GetItem(info))
    {
      wxString selectedString = info.GetText();
      if(!selectedString.IsEmpty())
      {
        arry.Add(selectedString);
      }
    }
  }
  return(arry.GetCount());
}

void evMultiListDialog::FinalizeColumns()
{
  m_objects->InsertColumn ( EVOBJ_NAME_COL, "Name" );
  m_objects->SetColumnWidth( EVOBJ_NAME_COL, EVOBJ_NAME_WIDTH);
  m_objects->InsertColumn ( EVOBJ_TYPE_COL, "Type" );
  m_objects->SetColumnWidth( EVOBJ_TYPE_COL, EVOBJ_TYPE_WIDTH);
  m_objects->Connect(m_objects->GetId(), wxEVT_SIZE, 
                     wxSizeEventHandler( evObjectDialog::OnResize ), NULL, this);

  m_filter->InsertColumn ( EVOBJ_TYPE_COL, "Allowed Types" );
  m_filter->SetColumnWidth( EVOBJ_TYPE_COL, EVOBJ_NAME_WIDTH);

  // first add the allowed types
  int num_types = _allowed_types.Count();
  signed int display_index = 0;
  for(int ii = 0; ii <num_types; ii++ )
  {
    wxString typeName = _allowed_types[ii];
    if(!typeName.IsEmpty())
    {
      ev_type theType = ewGetTypeFromString(typeName);
      int mini = m_sparseIconList->Index(ev_type2mini(theType));
      int image_index = mini != wxNOT_FOUND ? mini : m_imagelist->GetImageCount()-2; // last is private now

      display_index = m_filter->InsertItem(9999, typeName);     
      m_filter->SetItemColumnImage(display_index, EVOBJ_NAME_COL, image_index);
      m_filter->SetItemData(display_index, display_index);
    }
  }

  // clear the selections first
  int mask = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
  int state = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
  m_filter->SetItemState(-1, state, mask); // this causes it to change it all
}
/** OnDClick is an event handler for the wxListCtrl.
    it is called when an entry is selected in the tree.
    It will send the selection text to the object name text 
    control if it is a "leaf" and close the dialog
*/
void evMultiListDialog::OnDClick(wxListEvent& event)  // select object name
{
  wxListCtrl *objects = (wxListCtrl *)event.GetEventObject();
  if(objects && objects->GetId() != m_filter->GetId() )
  {
    int num_selected = objects->GetSelectedItemCount();
    if(num_selected > 0)
    {
      EndModal(wxID_OK);
    }
  }
}


/** evFilteredObjectDialog is a subclass of a
    evMultiListDialog, this is done to add an event table to
    take care of controls which will be added to the dialog
    once it is created. Though the controls could have been
    Connect()ed up dynamically, this approch shows the
    intent much clearer, and multiple control events can be
    easily handled.
*/
IMPLEMENT_CLASS ( evFilteredObjectDialog, evMultiListDialog )

BEGIN_EVENT_TABLE(evFilteredObjectDialog, evMultiListDialog )
EVT_LIST_ITEM_SELECTED (wxID_ANY,  evFilteredObjectDialog::OnSelection )
EVT_COMMAND (wxID_ANY, wxEVT_COMMAND_TEXT_UPDATED, evFilteredObjectDialog::OnTextUpdate)
END_EVENT_TABLE()

evFilteredObjectDialog::evFilteredObjectDialog (wxWindow* parent, wxWindowID id, const wxString& title,
                                      const wxString& arrytypes, const wxArrayString& filterObjectList,
                                      const wxPoint& pos, const wxSize& size, signed int style, const wxString& name ) 
: evMultiListDialog (parent,id,title,false, false, pos,size, style, name), _filterObjectList(filterObjectList)
{
    wxArrayString tmpArray;
    tmpArray.Add(arrytypes);
    init(tmpArray);
}
/** init is a helper function to allow us to finish mapping
 *  our parameters to the general dialog */
void evFilteredObjectDialog::init(const wxArrayString& arrytypes)
{
    SetAllowedTypeString(arrytypes);
    SetSelectedTypeStrings(arrytypes);

    m_imagelist = new wxImageList(16, 16, true);
    m_sparseIconList = new wxArrayInt();

    FillIconMapStrings(arrytypes, m_imagelist, m_sparseIconList);
    m_objects->SetImageList(m_imagelist, wxIMAGE_LIST_SMALL);
    m_filter->SetImageList(m_imagelist, wxIMAGE_LIST_SMALL); 
}

void evFilteredObjectDialog::OnTextUpdate(wxCommandEvent& event)
{
    if (m_searchFilterText && m_searchFilterText->GetId() == event.GetId())
    {
        MapDialog();
    }
}

/// fill in the contents of the dialog. The types list only fills in once.
void evFilteredObjectDialog::MapDialog(const wxString& seed)
{
  if(m_objects == NULL){
    return;
  }
  wxBeginBusyCursor();

  // turn off the selection listening to the notification during the mapping
  // wish there was api to not notify
  SetIgnoreNotify(true);

  m_objects->DeleteAllItems();
  wxString value = wxEmptyString;
  signed int display_index = 0;
  
  wxArrayString currentlySelectedTypes = GetSelectedTypeStrings();
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock && currentlySelectedTypes.GetCount() > 0)
  {
      wxString typeName = currentlySelectedTypes[0];
      ev_type theType = ewGetTypeFromString(typeName);

      int mini;
      int image_index;
      int num_objs = _filterObjectList.GetCount();
      for(int obj = 0; obj < num_objs; obj++)
      {
        wxString objName = _filterObjectList[obj];
        if(!objName.IsEmpty() && DoRegexFilter(objName))
        {
          display_index = m_objects->InsertItem(9999, objName.fn_str());
          m_objects->SetItem(display_index, EVOBJ_TYPE_COL, typeName);

          BaseSymbol * bs = TR_FindSymbol(objName.c_str());
          if (bs)
            mini = m_sparseIconList->Index(ev_type2mini(theType, bs->GetDerivedPrivacy()));
          else 
            mini = m_sparseIconList->Index(ev_type2mini(theType));
          image_index = mini != wxNOT_FOUND ? mini : m_imagelist->GetImageCount()-2; // last is private icon
          m_objects->SetItemColumnImage(display_index, EVOBJ_NAME_COL, image_index);
          m_objects->SetItemData(display_index, display_index);

          if(!seed.IsEmpty() && objName.Cmp(seed.c_str())==0)
          {
            m_objects->SetItemState(display_index, wxLIST_STATE_SELECTED|wxLIST_STATE_FOCUSED, wxLIST_STATE_SELECTED|wxLIST_STATE_FOCUSED);
            m_objects->EnsureVisible(display_index);
          }
        }
      }
  }

  // let's not ignore the notification any more
  SetIgnoreNotify(false);

  wxEndBusyCursor();
}

/** OnSelection is an event handler for the
*   evFilteredObjectDialog's wxListCtrls. it is called when an
*   item is selected in the list. If the types list is
*   selected, it clears the text control and then causes the
*   objects list to be updated. If the objects list is
*   selected, then it sets the text contrl to the items text..
*/
void evFilteredObjectDialog::OnSelection(wxListEvent& event)  // select object name
{
  if(IsNotifyIgnored()){ 
    return;
  }

  wxWindow *eventobject = (wxWindow*)event.GetEventObject();  
  wxListCtrl *paren = (wxListCtrl *)eventobject;
  if(paren && paren->GetId() == m_objects->GetId())
  {
    wxListItem info;
    info.SetId(event.GetIndex());
    info.SetColumn(EVOBJ_NAME_COL);

  }
  else if(paren && paren->GetId() == m_filter->GetId())
  {
    int num_selected = m_filter->GetSelectedItemCount();
    wxArrayString selectedStrings;

    signed int item = -1;
    for(int sel = 0; sel < num_selected; sel++)
    {
      item = m_filter->GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
      if(item == -1)
      {
        break; // we're done
      }

      wxListItem info;
      info.SetId(item);
      info.SetColumn(EVOBJ_NAME_COL);

      if(m_filter->GetItem(info))
      {
        wxString selectedString = info.GetText();
        if(!selectedString.IsEmpty())
        {
          selectedStrings.Add(selectedString);
        }
      }
    }
    SetSelectedTypeStrings(selectedStrings);
    MapDialog();
  }
}



/** evObjectDialog is a subclass of a evMultiListDialog,
    this is done to add an event table to take care of
    controls which will be added to the dialog once it is
    created. Though the controls could have been Connect()ed
    up dynamically, this approch shows the intent much
    clearer, and multiple control events can be easily
    handled.
*/
IMPLEMENT_CLASS ( evObjectDialog, evMultiListDialog )

BEGIN_EVENT_TABLE(evObjectDialog, evMultiListDialog )
EVT_LIST_ITEM_SELECTED (wxID_ANY,  evObjectDialog::OnSelection )
EVT_COMMAND (wxID_ANY, wxEVT_COMMAND_TEXT_UPDATED, evObjectDialog::OnTextUpdate)
END_EVENT_TABLE()

evObjectDialog::evObjectDialog (wxWindow* parent, wxWindowID id, const wxString& title,const wxArrayString& arrytypes,
                                const wxArrayString& selectedtypes, bool creationAllowed, bool multiSelect, 
                                const wxPoint& pos, const wxSize& size, signed int style, const wxString& name ) 
: evMultiListDialog (parent,id,title,creationAllowed, multiSelect, pos,size, style, name)
{
  init(arrytypes, selectedtypes);
}

/** init is a helper function to map our parameters to the
 *  general dialog */
void evObjectDialog::init(const wxArrayString& arrytypes, const wxArrayString& selectedtypes)
{
  SetAllowedTypeString(arrytypes);
  SetSelectedTypeStrings(selectedtypes);
  m_filter->Connect(m_filter->GetId(), wxEVT_SIZE, 
                    wxSizeEventHandler( evObjectDialog::OnResize ), NULL, this);

  m_new_button->Connect(m_new_button->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                        wxCommandEventHandler( evObjectDialog::OnButtonClick), NULL, this);

  m_imagelist = new wxImageList(16, 16, true);
  m_sparseIconList = new wxArrayInt();

  FillIconMapStrings(arrytypes, m_imagelist, m_sparseIconList);
  m_objects->SetImageList(m_imagelist, wxIMAGE_LIST_SMALL);
  m_filter->SetImageList(m_imagelist, wxIMAGE_LIST_SMALL);
}

void evObjectDialog::updateAllowedSelections()
{
  SetIgnoreNotify(true);

  // clear the selections first
  int mask = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
  m_filter->SetItemState(-1, 0, mask); // this causes it to change it all

  // we have to copy the selected type strings because the setting of selected will cause
  // selection messages to be set to ewObjectDialog::OnSelection which changes our stored copy of 
  // selected type strings
  wxArrayString currentlySelectedTypes = GetSelectedTypeStrings();
  int num_selected = currentlySelectedTypes.GetCount();
  for(int ss = 0; ss < num_selected; ss++)
  {
    wxString typeName = currentlySelectedTypes[ss];
    if(!typeName.IsEmpty())
    {
      signed int index = m_filter->FindItem(0L, typeName);
      if(index != wxNOT_FOUND)
      {
        m_filter->SetItemState(index, wxLIST_STATE_SELECTED | wxLIST_STATE_FOCUSED, wxLIST_STATE_SELECTED | wxLIST_STATE_FOCUSED);
      }
    }
  }
  SetIgnoreNotify(false);
}

void evObjectDialog::OnTextUpdate(wxCommandEvent& event)
{
    if (m_searchFilterText && m_searchFilterText->GetId() == event.GetId())
    {
        MapDialog();
    }
}

/** OnSelection is an event handler for the evObjectDialog's
*   wxListCtrls. it is called when an item is selected in the
*   list. If the types list is selected, it clears the text
*   control and then causes the objects list to be updated. If
*   the objects list is selected, then it sets the text contrl
*   to the items text..
*/
void evObjectDialog::OnSelection(wxListEvent& event)  // select object name
{
  if(IsNotifyIgnored()){ 
    return;
  }

  wxWindow *eventobject = (wxWindow*)event.GetEventObject();  
  wxListCtrl *paren = (wxListCtrl *)eventobject;
  if(paren && paren->GetId() == m_objects->GetId())
  {
    wxListItem info;
    info.SetId(event.GetIndex());
    info.SetColumn(EVOBJ_NAME_COL);

  }
  else if(paren && paren->GetId() == m_filter->GetId())
  {
    int num_selected = m_filter->GetSelectedItemCount();
    wxArrayString selectedStrings;

    signed int item = -1;
    for(int sel = 0; sel < num_selected; sel++)
    {
      item = m_filter->GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
      if(item == -1)
      {
        break; // we're done
      }

      wxListItem info;
      info.SetId(item);
      info.SetColumn(EVOBJ_NAME_COL);

      if(m_filter->GetItem(info))
      {
        wxString selectedString = info.GetText();
        if(!selectedString.IsEmpty())
        {
          selectedStrings.Add(selectedString);
        }
      }
    }
    SetSelectedTypeStrings(selectedStrings);
    MapDialog();
  }
}



/** OnButtonClick is intended to handle the New buttonfor the
 *  ev)bjectDialog. If this is a button click on the New button,
 *  then prompt the user for a new name. 
 * 
 * @param event
 */
void evObjectDialog::OnButtonClick(wxCommandEvent& event)
{ 
  wxWindow *eventobject = (wxWindow*)event.GetEventObject(); 
  wxButton * button = (wxButton*)eventobject;
  if(button && button->IsKindOf(CLASSINFO(wxButton)))
  {
    if(button->GetId() == m_new_button->GetId())
    {
      DoNewButton();
      event.Skip(false); // nope, we didn't skip this
    }
  }
}
void evObjectDialog::DoNewButton()
{
  wxString type_seed = wxEmptyString;

  if(_selected_types.GetCount() == 1)
  {
    type_seed = _selected_types.Item(0);
  }

#ifdef GUI_TEST_ON
  test_object_creation_deletion();
  test_object_cloning();
#else
  NewObjectDialog dlog(this, wxT("Name:"),wxT("Create a new object"), GetAllowedTypeString(), type_seed);
  if(dlog.ShowModal() == wxID_OK)
  {
    wxString new_string = dlog.GetValue();
    type_seed = dlog.GetTypeStringSelection();
    wxArrayString selectedType;
    selectedType.Add(type_seed);
    SetSelectedTypeStrings(selectedType);
    updateAllowedSelections();
    MapDialog(new_string);
  }
#endif
}

bool evMultiListDialog::DoRegexFilter(const wxString& objectName)
{
    if (!m_searchFilterText || m_searchFilterText->GetValue().IsEmpty() || objectName.IsEmpty())
        return true;

    std::string searchFilterString = m_searchFilterText->GetValue().c_str();
    // If the beginning and the end of the string do not contain the character '*',
    // add it for the "glob" search behavior
    if (searchFilterString[0] != '*')
        searchFilterString = '*' + searchFilterString;
    if (searchFilterString[searchFilterString.length() - 1] != '*')
        searchFilterString += '*';
    return (fnmatch(searchFilterString.c_str(), objectName.c_str(), FNM_CASEFOLD) == 0);
}

/// fill in the contents of the dialog. The types list only fills in once.
void evObjectDialog::MapDialog(const wxString& seed)
{
  if(m_objects == NULL){
    return;
  }
  wxBeginBusyCursor();

  // turn off the selection listening to the notification during the mapping
  // wish there was api to not notify
  SetIgnoreNotify(true);

  m_objects->DeleteAllItems();
  wxString value = wxEmptyString;
  signed int display_index = 0;

  // we have to copy the selected type strings because the setting of selected will cause
  // selection messages to be set to ewObjectDialog::OnSelection which changes our stored copy of 
  // selected type strings
  wxArrayString currentlySelectedTypes = GetSelectedTypeStrings();
  int num_selected = currentlySelectedTypes.GetCount();
  Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
  int numSerMaps = 0;
  if (lb != NULL) 
     numSerMaps = lb->NumOfSerMaps();
  // now update the visuals
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  // need shared memory to get into symbols privacy and no reason to release and 
  // regrab so quickly...so just hold it for the loop
  if (UnisonCanAccessSharedMemory() && tryShmLock)
  {
      std::vector<std::string> sureTestsCache{};
    for(int tt = 0; tt < num_selected; tt++)
    {
      wxString typeName = currentlySelectedTypes[tt];
      int num_in_list = m_sparseIconList->GetCount();
      if(!typeName.IsEmpty())
      {
        wxArrayString objnamelist;
        ev_type theType = ewGetTypeFromString(typeName);
        int numObjs = ewObjectNames (objnamelist, theType );
        int mini;
        int image_index;

        int num_objs = objnamelist.GetCount();
        for(int obj = 0; obj < num_objs; obj++)
        {
          wxString objName = objnamelist[obj];
          bool found = true;
          if (theType == EV_SERMAP)  // need to look only in the active adapterboard
          {
            found = false;

            for (int i = 0; !found && (i < numSerMaps); i++) {
                if (strcmp(lb->GetSerMap(i)->GetName(), objName.fn_str()) == 0)
                    found = true;
            }
          }
          if(found && !objName.IsEmpty() && DoRegexFilter(objName))
          {
            BaseSymbol * bs = TR_FindSymbol(objName.c_str());
            bool isSureTestName = (typeName.Cmp(GetSureTestString().c_str()) == 0);
            if (bs)
            {
                if (isSureTestName || typeName.Cmp("UTLTestMethod") == 0)
                {
                    std::string namespaceName = bs->GetFullName();
                    bool isSureTestMethod = (namespaceName.find(GetSureTestString()) != std::string::npos);
                    if (isSureTestName && isSureTestMethod)
                    {
                        sureTestsCache.push_back(namespaceName);
                        continue;
                    }
                    else if (isSureTestName && !isSureTestMethod)
                        continue;
                    else if (!isSureTestName && isSureTestMethod)
                        continue;
                }
                else if (theType == EV_DEVICE_SETUP && static_cast<UNO_DeviceSetup*>(bs)->IsAnonymous())
                    continue; // skip top-level anonymous DeviceSetups
            }
            display_index = m_objects->InsertItem(9999, objName.fn_str());
            m_objects->SetItem(display_index, EVOBJ_TYPE_COL, typeName);

            if (bs)
              mini = m_sparseIconList->Index(ev_type2mini(theType, bs->GetDerivedPrivacy()));
            else 
              mini = m_sparseIconList->Index(ev_type2mini(theType));
            image_index = mini != wxNOT_FOUND ? mini : m_imagelist->GetImageCount()-2; // last is private icon
            m_objects->SetItemColumnImage(display_index, EVOBJ_NAME_COL, image_index);
            m_objects->SetItemData(display_index, display_index);

            if(!seed.IsEmpty() && objName.Cmp(seed.c_str())==0)
            {
              m_objects->SetItemState(display_index, wxLIST_STATE_SELECTED|wxLIST_STATE_FOCUSED, wxLIST_STATE_SELECTED|wxLIST_STATE_FOCUSED);
              m_objects->EnsureVisible(display_index);
            }
          }
        }
      }
    }

    for (int ii = 0; ii < sureTestsCache.size(); ++ii)
    {
        wxString sureTestName = sureTestsCache[ii];
        display_index = m_objects->InsertItem(9999, sureTestName.fn_str());
        m_objects->SetItem(display_index, EVOBJ_TYPE_COL, GetSureTestString().c_str());

        BaseSymbol * bs = TR_FindSymbol(sureTestName.c_str());
        int mini = 0;
        if (bs)
            mini = m_sparseIconList->Index(ev_type2mini(EV_MID_TM_FAMILY, bs->GetDerivedPrivacy()));
        else 
            mini = m_sparseIconList->Index(ev_type2mini(EV_MID_TM_FAMILY));

        int image_index = mini != wxNOT_FOUND ? mini : m_imagelist->GetImageCount()-2; // last is private icon
        m_objects->SetItemColumnImage(display_index, EVOBJ_NAME_COL, image_index);
        m_objects->SetItemData(display_index, display_index);

        if(!seed.IsEmpty() && sureTestName.Cmp(seed.c_str()) == 0)
        {
            m_objects->SetItemState(display_index, wxLIST_STATE_SELECTED|wxLIST_STATE_FOCUSED, wxLIST_STATE_SELECTED|wxLIST_STATE_FOCUSED);
            m_objects->EnsureVisible(display_index);
        }
    }
  }

  // let's not ignore the notification any more
  SetIgnoreNotify(false);

  wxEndBusyCursor();
}




BEGIN_EVENT_TABLE(NewObjectDialog, wxDialog)
EVT_BUTTON(wxID_OK, NewObjectDialog::OnOK)
END_EVENT_TABLE()

IMPLEMENT_CLASS(NewObjectDialog, wxDialog)


/**
 * NewObjectDialog is a text + control dialog that allows the user to select the object type and
 * name for a new object. The dialog is displayed with ShowModal and the name and type strings are 
 * available upon the return from that call with a reponse code of wxID_OK.
 * 
 * @param parent
 * @param message
 * @param caption
 * @param value - useful if the choices are only one, you can
 *              provide a generic name
 * @param choices - array of object type strings
 * @param pos
 */
NewObjectDialog::NewObjectDialog(wxWindow *parent, const wxString& message,const wxString& caption,
                                 const wxArrayString& types, const wxString& type_value, const wxPoint& pos)
:wxDialog(parent, wxID_ANY, caption, pos, wxDefaultSize, wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER|wxSTAY_ON_TOP),
m_type_value(type_value), 
m_temp_selection(0), 
m_temp_StringSelection(wxEmptyString),
m_preview(NULL), 
m_advanced(NULL),
m_template(NULL),
_selected_bs(NULL),
m_subflow_textctrl(NULL),
m_findSubflowButton(NULL),
m_ok_button(NULL), 
m_inherit_textctrl(NULL),
m_findInheritButton(NULL)

{
  signed int buttons_style = wxOK|wxCANCEL;
  wxBoxSizer *topsizer = new wxBoxSizer( wxVERTICAL );

  wxSizerFlags flagsBorder2;
  flagsBorder2.DoubleBorder();

#if wxUSE_STATTEXT
  // 1) text message
 // topsizer->Add(CreateTextSizer(message), flagsBorder2);
#endif
  wxStaticText * name = new wxStaticText(this,wxID_ANY,message);
  topsizer->Add(name, wxSizerFlags().Expand().DoubleBorder(wxLEFT |wxTOP));

  // 2) text ctrl
  m_textctrl = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(300, wxDefaultCoord));
  topsizer->Add(m_textctrl,wxSizerFlags(0).Expand().DoubleBorder(wxLEFT | wxRIGHT));
  m_textctrl->Connect(m_textctrl->GetId(), wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler(NewObjectDialog::TextUpdated), NULL, this );

  // 3) add text prompt for the types combo filter
  wxStaticText * text = new wxStaticText(this,wxID_ANY,wxT("Type:"));
  topsizer->Add(text, wxSizerFlags().Expand().DoubleBorder(wxLEFT |wxTOP));

  // 4) add the combo control here
  m_object_type = createCombo( types, type_value );

  int sel = types.Index(type_value);
  SetTypeSelection(sel<0?0:sel); // so our dialog knows it

  m_object_type->Enable(types.GetCount() >1);
  topsizer->Add(m_object_type,wxSizerFlags(0).Expand().DoubleBorder(wxLEFT | wxRIGHT));

  if(ewAllowsTestGroup(types))
  {
    m_object_type->Connect(m_object_type->GetId(), wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler(NewObjectDialog::OnCombo), NULL, this );

    wxStaticText * temp1 = new wxStaticText(this,wxID_ANY,wxT("Create in Subflow:"));
    topsizer->Add(temp1, wxSizerFlags().Expand().DoubleBorder(wxLEFT | wxTOP));

    wxBoxSizer * subflowBox = new wxBoxSizer(wxHORIZONTAL);

    m_subflow_textctrl = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition); //143919 2012-07-31 MEM 
    m_subflow_textctrl->Connect(m_subflow_textctrl->GetId(), wxEVT_COMMAND_TEXT_UPDATED, 
                                wxCommandEventHandler(NewObjectDialog::TextUpdated), NULL, this );

    subflowBox->Add(m_subflow_textctrl, wxSizerFlags(1).Expand().DoubleBorder(wxRIGHT));


      m_findSubflowButton = new wxButton(this, wxID_ANY, wxT("..."));
      m_findSubflowButton->Connect(m_findSubflowButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                            wxCommandEventHandler( NewObjectDialog::OnButtonClick), NULL, this);
  
      subflowBox->Add(m_findSubflowButton, wxSizerFlags().DoubleBorder(wxLEFT));
  
      topsizer->Add(subflowBox, wxSizerFlags().Expand().DoubleBorder(wxLEFT|wxRIGHT));
  
      // updateSubFlowControls(); can't do this here since we don't have the ok button... do it later down.
  
  
      // 144853 MEM 2012-09-27 build the inherit field and button
      if(ewAllowsTestGroup(types, false))
      {
        wxStaticText * temp2 = new wxStaticText(this,wxID_ANY,wxT("Inherit From:"));
        topsizer->Add(temp2, wxSizerFlags().Expand().DoubleBorder(wxLEFT | wxTOP));
    
        wxBoxSizer * inheritBoxSizer = new wxBoxSizer(wxHORIZONTAL);
    
        m_inherit_textctrl = new wxTextCtrl(this, wxID_ANY, wxEmptyString, wxDefaultPosition); //143919 2012-07-31 MEM 

        inheritBoxSizer->Add(m_inherit_textctrl, wxSizerFlags(1).Expand().DoubleBorder(wxRIGHT));
    
        m_findInheritButton = new wxButton(this, wxID_ANY, wxT("..."));
        m_findInheritButton->Connect(m_findInheritButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                              wxCommandEventHandler( NewObjectDialog::OnButtonClick), NULL, this);
    
        inheritBoxSizer->Add(m_findInheritButton, wxSizerFlags().DoubleBorder(wxLEFT));
    
        topsizer->Add(inheritBoxSizer, wxSizerFlags().Expand().DoubleBorder(wxLEFT|wxRIGHT));
      }
  }
  // 5) add text prompt for the templates combo filter
  wxStaticText * temp = new wxStaticText(this,wxID_ANY,wxT("Templates:"));
  topsizer->Add(temp, wxSizerFlags().Expand().DoubleBorder(wxLEFT | wxRIGHT | wxTOP));

  // determine the first set of templates here?
  wxArrayString templates;
  templates.Add(wxT("None"));

  // 6) add the template combo control here
  m_template = createCombo( templates, wxT("None") );
  sel = templates.Index(wxT("None"));
  SetTemplateSelection(sel<0?0:sel); // so our dialog knows it

  m_template->Enable(templates.GetCount() >1);

  wxBoxSizer * templateBox = new wxBoxSizer(wxHORIZONTAL);
  m_advanced = new wxButton(this, wxID_ANY, wxT("Advanced..."));
  // TODO: when we actually have templates, then we'll  have to enable this as appropriate.
  m_advanced->Enable(false);

  templateBox->Add(m_template, wxSizerFlags(1).Expand().Left().DoubleBorder(wxRIGHT));
  templateBox->Add(m_advanced, wxSizerFlags(0).Right().DoubleBorder(wxLEFT));

  topsizer->Add(templateBox, wxSizerFlags().Expand().DoubleBorder(wxLEFT|wxRIGHT));
  
  topsizer->AddStretchSpacer(1);

  // 7) buttons if any
  wxSizer *buttonSizer = CreateSeparatedButtonSizer(buttons_style & ButtonSizerFlags);
  if( buttonSizer )
  {
    // get the stand button sizer so we can stick our own buttons in
    wxSizerItem * item = buttonSizer->GetItem((size_t)1);
    if(item && item->IsSizer())
    {
      wxSizer *stdSizer = item->GetSizer();
      if(stdSizer)
      {
        m_preview = new wxButton(this, wxID_ANY, wxT("Preview..."));
        // TODO: when we actually have templates, then we'll  have to enable this as appropriate.
        m_preview->Enable(false);
        stdSizer->Insert(stdSizer->GetChildren().GetCount()-1, m_preview, 0,  wxLEFT | wxRIGHT, 3);
      }
    }
    topsizer->Add(buttonSizer, wxSizerFlags(flagsBorder2).Expand());
  }

  SetAutoLayout( true );
  SetSizer( topsizer );

  topsizer->SetSizeHints( this );
  topsizer->Fit( this );

  Centre( wxBOTH );
  m_ok_button = (wxButton*)FindWindow(wxID_OK);
  updateSubFlowControls();

  m_textctrl->SetSelection(-1, -1);
  m_textctrl->SetFocus();
}

void NewObjectDialog::updateSubFlowControls()
{
  if(m_object_type && m_subflow_textctrl && m_findSubflowButton )
  {
    wxString type_value = m_object_type->GetStringSelection();
    bool disAbleIt = true;

    if(ewIsATestGroup(type_value))
    {
      m_findSubflowButton->Enable(true); // can be in TestGroup or ConcurrentTestGroup
      m_subflow_textctrl->Enable(true); // only in TestGroups

       bool isTestGroup = ewIsATestGroup(type_value, false); 
       if (m_findInheritButton) m_findInheritButton->Enable(isTestGroup); // can be in TestGroup or ConcurrentTestGroup
       if (m_inherit_textctrl) m_inherit_textctrl->Enable(isTestGroup); // only in TestGroups

      // 144853 2012-09-26
       // removed the check for subflow name being empty as it is now optional
      disAbleIt = m_textctrl->GetValue().IsEmpty(); // 143919 left this since it was optional
    }
    else 
    {
      m_findSubflowButton->Enable(false);
      m_subflow_textctrl->Enable(false);

      if (m_findInheritButton) m_findInheritButton->Enable(false); // can be in TestGroup or ConcurrentTestGroup
      if (m_inherit_textctrl) m_inherit_textctrl->Enable(false); // only in TestGroups

      disAbleIt = m_textctrl->GetValue().IsEmpty();   // 143919 left this since it was optional
    }

    if (m_ok_button) m_ok_button->Enable(!disAbleIt); 

  }
}

void NewObjectDialog::TextUpdated(wxCommandEvent& event)
{
  if ((m_textctrl && event.GetId() == m_textctrl->GetId())
      ||(m_subflow_textctrl && event.GetId() == m_subflow_textctrl->GetId()))
  {
    updateSubFlowControls();
  }
}


void NewObjectDialog::OnCombo(wxCommandEvent& event)
{
  if (m_object_type && event.GetId() == m_object_type->GetId())
  {
    updateSubFlowControls();
  }
}



/** OnButtonClick is intended to handle the find subflow for the
 *  NewObjectDialog if the alloweded types include test or
 *  concurrent tests.
 * 
 * @param event
 */
void NewObjectDialog::OnButtonClick(wxCommandEvent& event)
{ 
  wxButton * button = (wxButton*)event.GetEventObject(); 
  if(button && button->IsKindOf(CLASSINFO(wxButton)))
  {
    wxArrayString choices;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (m_findSubflowButton != NULL && 
        m_findSubflowButton->GetId() == button->GetId() && UnisonCanExecGhost() 
        && tryShmLock)
    {
      static wxSize lastSize(300, 310);

      wxArrayString choices;
      ewGetArrayOfNames(EV_SHARED_SUBFLOW, choices);

      choices.Sort();
      wxString caption = wxString::Format(wxT("%s"), wxT("SubFlows"));
      wxArrayInt selected;

      wxString seed = m_subflow_textctrl->GetValue();
      wxString msg = wxString::Format(wxT("H{\'Selected SubFlow:\' <spc>+}.l+"));

      UnisonSelectionDlog dlog(this, caption, msg, choices, selected, seed, wxLC_SINGLE_SEL, lastSize);

      int returncode = -1;
      {
        SharedMemory::reverse_lock reverseShmLock;
        returncode = dlog.ShowModal(); // show dialog and capture results 
      }
      if(returncode == wxID_OK)      // OK button handling
      {
        // read selected items from dialog and set selected list
        selected.clear();
        dlog.GetSelections (selected);
        wxString selectedString = dlog.GetSelectionString();

        if(!selectedString.IsEmpty())
        {
          m_subflow_textctrl->ChangeValue(selectedString);
          m_textctrl->SetFocus();
          updateSubFlowControls();
        }
      }

      lastSize = dlog.GetSize();
    }
    if (m_findInheritButton != NULL && 
        m_findInheritButton->GetId() == button->GetId() && UnisonCanExecGhost() 
        && tryShmLock)
    {
      static wxSize lastSize(300, 310);

      wxArrayString choices;
      ewGetArrayOfNames(EV_TESTGROUP, choices);

      choices.Sort();
      wxString caption = wxString::Format(wxT("%s"), wxT("TestGroups"));
      wxArrayInt selected;

      wxString seed = m_inherit_textctrl->GetValue();
      wxString msg = wxString::Format(wxT("H{\'Selected TestGroup:\' <spc>+}.l+"));

      UnisonSelectionDlog dlog(this, caption, msg, choices, selected, seed, wxLC_SINGLE_SEL, lastSize);

      int returncode = dlog.ShowModal(); // show dialog and capture results 
      if(returncode == wxID_OK)      // OK button handling
      {
        // read selected items from dialog and set selected list
        selected.clear();
        dlog.GetSelections (selected);
        wxString selectedString = dlog.GetSelectionString();

        if(!selectedString.IsEmpty())
        {
          m_inherit_textctrl->ChangeValue(selectedString);
          m_textctrl->SetFocus();
          updateSubFlowControls();
        }
      }

      lastSize = dlog.GetSize();
    }

  }
}
void NewObjectDialog::OnOK(wxCommandEvent& WXUNUSED(event) )
{
  m_type_value = m_textctrl->GetValue();
  m_type_selection = m_object_type->GetSelection();
  m_type_StringSelection = m_object_type->GetStringSelection();

  // 144532 vsargsya 2012-03-12 the following lines are  for checking 
  // if the current working directory (CDW) is write protected or not
  // when trying to add a new UTLFunction
  // If the CWD is write protected then the new object will not be created 
  // since the <program_name>.cpp file can not be created in the CWD.
  // and the Error massage box will be popped up. 
  ev_type target_type = ewGetTypeFromString(m_type_StringSelection);

  if(ewObjectType(m_type_value) == EV_NOTHING && (target_type == EV_MID_TM_FAMILY || target_type == EV_MID_FUNC_DESCRIPTOR))
  {
	  wxString cwd = wxFileName::GetCwd();
	  if (!wxFileName::IsDirWritable(cwd)) 
	  {
		  wxMessageBox("The current working directory is write protected:\n\n" + cwd + "\n\n The source file can not be created.",
					   "Error creating a new object", 
					   wxOK | wxICON_ERROR, evFindSuitableParent());

		  EndModal(wxID_CANCEL);
		  return;
	  }
  }
  m_temp_selection = m_template->GetSelection();
  m_temp_StringSelection = m_template->GetStringSelection();

  m_subflow_value = wxEmptyString;
  if ( m_subflow_textctrl && m_subflow_textctrl->IsEditable())
  { 
    m_subflow_value = m_subflow_textctrl->GetValue();
  }

  //144853  MEM 2012-09-27 TestGroup inheritiances
  m_inherit_value = wxEmptyString;
  if( m_inherit_textctrl && m_inherit_textctrl->IsEditable())
  { 
    m_inherit_value = m_inherit_textctrl->GetValue();
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!m_type_value.IsEmpty() && !m_type_StringSelection.IsEmpty() 
     && UnisonCanExecGhost() && tryShmLock)
  {
    BaseSymbol * obj = NULL;
    if(!m_inherit_value.IsEmpty() && ewIsATestGroup(m_type_StringSelection,false))
    {
      obj = ewInheritTestGroup(m_type_value, m_inherit_value, m_subflow_value);
    }
    else
    {
      obj = objectFactory(m_type_value, m_type_StringSelection, m_subflow_value);
    }
    SetCreatedBaseSymbol(obj); // store so caller can have a handle if desired.
    if(obj )
    {
      // TODO for now, there are no templates and there the user can only add new
      // functions and methods to the program ALO
      if(obj->GetType() == EV_MID_TM_FAMILY || obj->GetType() == EV_MID_FUNC_DESCRIPTOR)
      {
        wxString programName = EV_CURTP->GetProgName();
        wxString aloName = programName;
        aloName += wxT("AppLib");

        UTL_ApplicationLibrary * program_al = (UTL_ApplicationLibrary *)TR_FindSymbol ( aloName.c_str(), EV_APPL_LIB );

        if(program_al == NULL)
        {   
          // then create it
          program_al =  CreateApplicationLibraryObject(aloName.c_str());
        }
        if(program_al)
        {
          bool program_file_exists = false;
          wxString programFile = programName;
          programFile += ".cpp";
          wxString fullname = programName;
          int num_files = program_al->getNumSourceFiles();
          for(int ii = 0; ii < num_files; ii++)
          {
            wxString source_file = program_al->getSourceFile(ii);
            if(!source_file.IsEmpty() && programFile.Cmp(source_file) == 0)
            {
              program_file_exists = true;
              fullname = program_al->getSourceFileFullname(ii); // make it right if we find it.
              break;
            }
          }
          if(!program_file_exists)
          {
            // first add it to the ALO
            program_al->addSourceFile(programFile.c_str());
            int last_file = program_al->getNumSourceFiles()-1;
            fullname = program_al->getSourceFileFullname(last_file); // make it right if we don't find it
          }
          // create it on disk if doesn't exist
          if(!wxFileExists(fullname))
          {
            wxString templateStrings;
            wxFile file(fullname, wxFile::write);
            if(file.IsOpened())
            {
              templateStrings += wxT("#include <Unison.h>\n");
              templateStrings += wxT("\n\n");
              file.Write(templateStrings.c_str(), templateStrings.Length());
              file.Close();
            }
          }

          // this hack will only support new functions. It is intended
          // to be temporary until the template system is fully defined
          if(obj->GetType() == EV_MID_FUNC_DESCRIPTOR && wxFileExists(fullname))
          {
            evObjectDialog* parent = dynamic_cast<evObjectDialog *>(GetParent());
            wxString functionTemplate;
            functionTemplate += ((parent && parent->GetForceTMResultRetVal() == false) ? wxT("IntS ") : wxT("EnumM<TM_RESULT> "));
            functionTemplate += obj->GetName();
            functionTemplate += wxT("()\n");
            functionTemplate += ((parent && parent->GetForceTMResultRetVal() == false) ? wxT("{\n\treturn 0;\n}") : wxT("{\n\treturn TM_NOTEST;\n}"));
            functionTemplate += wxT("\n\n"); // avoid the warning about no new line being there

            // updated to add test to the buffer instead 125522 06-10-2009 MEM
            UnisonFrame* frame = UnisonGetFrame();
            ewDocManager * docManager = (frame != NULL) ? frame->GetDocManager() : NULL;
            ewDocument * theDocument = (docManager != NULL) ? docManager->FindDocument(fullname, ewDOCVIEW_FILE) : NULL;
            if(theDocument != NULL)
            {
              theDocument->AppendText(functionTemplate);
            }
            else
            {
              wxFile file(fullname, wxFile::write_append);
              if(file.IsOpened())
              {
                int before_line_count = file.Tell();
                file.SeekEnd();
                int after_line_count = file.Tell();

                int len = file.Write(functionTemplate.c_str(), functionTemplate.Length());
                file.Flush();
                file.Close();
              }
            }
          }
        }
      }
      EndModal(wxID_OK);
    }
  }
}

void NewObjectDialog::SetValue(const wxString& val)
{
  m_type_value = val;

  m_textctrl->SetValue(val);
  updateSubFlowControls();
}

void NewObjectDialog::SetTypeSelection(int sel)
{
  m_object_type->SetSelection(sel);
  m_type_selection = sel;
  updateSubFlowControls();
}


void NewObjectDialog::SetTemplateSelection(int sel)
{
  m_template->SetSelection(sel);
  m_temp_selection = sel;
}

/**
 * Convenience function to clone the provided object.
 * 
 * @param name   Non-empty name to name the new object Not
 *               expected to be empty -- returns NULL silent if
 *               this occurs
 * @param clonee pointer to the object to be cloned. Not
 *               expected to be NULL -- returns NULL silently if
 *               this occurs
 * 
 * @return the newly created BaseSymbol or NULL if error
 */
BaseSymbol * cloneFactory(wxString& name, BaseSymbol* clonee)
{ 

  ev_type currentType = ewObjectType(name); 
  if(currentType != EV_NOTHING)
  {
    wxString typeStr = ewObjectTypeName(currentType);
    wxString message;
    message.sprintf(wxT("An object named %s of type %s already exists."), name.c_str(), typeStr.c_str());
    wxMessageBox(message, wxT("Error creating object"), wxOK |wxICON_ERROR, evFindSuitableParent());
    return(NULL);
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanExecGhost() || clonee == NULL || name.IsEmpty()|| !tryShmLock){
    return(NULL);
  } // most likely a programming error

  // validate name first
  std::string err;
  if (EV_CheckNameSyntax((char *)name.c_str(), err) == false)
  {
        wxString message;
        message.sprintf(wxT(err.c_str()));
        wxMessageBox(message, wxT("Error cloning object"), wxOK |wxICON_ERROR, evFindSuitableParent());
        return(NULL);
  }

  EV_CURTP->Notify(EV_TP_NT_STARTBATCH);// MEM 146032 04-15-2013
  EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 04-15-2013 So no other messages are sent
  XFlush(DisplayP);// MEM 146032 04-15-2013

  BaseSymbol * obj = NULL;

  currentType = clonee->GetType(); // CTEST TODO : should type be changed to ev_type ewGetType(BaseSymbol *bs);?

  switch(currentType)
  {
    case EV_PIN_GROUP: 
      {
        EVO_PinGroup *clonedObj = (EVO_PinGroup*)clonee;
        obj = new(BASE_SHMINFO) EVO_PinGroup(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_PIN_TYPE: 
      {
        EVO_PinType *clonedObj = (EVO_PinType*)clonee;
        obj = new(BASE_SHMINFO) EVO_PinType(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_SHMOO: 
      {
        UNO_Shmoo *clonedObj = (UNO_Shmoo*)clonee;
        obj = new(BASE_SHMINFO) UNO_Shmoo(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;

      // 146644 MEM 02-12-2013 for UDIG removed  EV_SIGNAL_HEADER

    case EV_SEARCH:
      {
#if 0 

        ewObjectFinder.cpp: In copy constructor 'EVO_Search::EVO_Search(const EVO_Search&)':
        /vobs/src/include/MasterCellList.hxx:274: error: 'EV_Mcl::EV_Mcl(const EV_Mcl&)' is protected
        ewObjectFinder.cpp:1502: error: within this context

        EVO_Search *clonedObj = (EVO_Search*)clonee;
        obj = new(BASE_SHMINFO) EVO_Search(*clonedObj);
        obj->Rename((char*)name.c_str());
#endif
      }
      break;
    case EV_ICON:
      {
         EVO_Icon *clonedObj = (EVO_Icon*)clonee;
         obj = new(BASE_SHMINFO) EVO_Icon(*clonedObj);
         obj->Rename((char*)name.c_str());
       }

      break;
    case EV_BREAKPOINT:
      {
        UTL_Breakpoint * clonedObj = (UTL_Breakpoint*)clonee;
        obj = new(BASE_SHMINFO) UTL_Breakpoint(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
     break;
    case EV_WFC_TABLE:
      {
      }
      break;
    case EV_SHARED_SUBFLOW:
      {
          EVO_SharedSubFlow *clonedObj = (EVO_SharedSubFlow*)clonee;
          obj = clonedObj->CloneSubFlow((char*)name.c_str());
      }
      break;
    case EV_SUBFLOW:
      {
         EVO_SubFlow *clonedObj = (EVO_SubFlow*)clonee;
         obj = clonedObj->CloneSubFlow((char *)name.c_str());
      }
      break;
    case EV_FLOWNODE:
      {
         EVO_FlowNode *clonedObj = (EVO_FlowNode*)clonee;
         obj = clonedObj->CloneTestGroup((char *)name.c_str());
      }
      break;

       // 143919 MEM 2012-08-08 Removed EV_SHARED_FLOWNODE
    
    case EV_PIN_STATE:
      {
        EVO_PinState *clonedObj = (EVO_PinState*)clonee;
        obj = new(BASE_SHMINFO) EVO_PinState(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_SUSPEND:
      {
        EVO_SuspendState *clonedObj = (EVO_SuspendState*)clonee;
        obj = new(BASE_SHMINFO) EVO_SuspendState(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
      // 146644 MEM 02-12-2013 removed EV_EXPR_CONTEXT
    case EV_EXPR_OBJECT:
      {
        EVO_ExprObject *clonedObj = (EVO_ExprObject*)clonee;
        obj = new(BASE_SHMINFO) EVO_ExprObject(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_WAVEFORM_FORMAT:
      {
      }
      break;

    case EV_WFCAPTURE: 
      {
        EVW_WFCapture *clonedObj = (EVW_WFCapture*)clonee;
        obj = new(BASE_SHMINFO) EVW_WFCapture(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;

      // 146644 MEM 02-12-2013 for UDIG removed  EV_THREAD:
      // 146644 MEM 02-12-2013 for UDIG removed EV_WAVEFORM_TABLE  

    case EV_WAFER_DESCRIPTOR: 
      {
        EVO_WaferDescriptor *clonedObj = (EVO_WaferDescriptor*)clonee;
        obj = new(BASE_SHMINFO) EVO_WaferDescriptor(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_NEW_FLOW: 
      {
        EVO_Flow *clonedObj = (EVO_Flow*)clonee;
        obj = new(BASE_SHMINFO) EVO_Flow(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_BIN: 
      {
        EVO_Bin *clonedObj = (EVO_Bin*)clonee;
        obj = new(BASE_SHMINFO) EVO_Bin(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_BIN_MAP: 
      {
        EVO_BinMap *clonedObj = (EVO_BinMap*)clonee;
        obj = new(BASE_SHMINFO) EVO_BinMap(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_MEMORY_DESCRIPTOR: 
      {
        EV_MemoryDescriptor *clonedObj = (EV_MemoryDescriptor*)clonee;
        obj = new(BASE_SHMINFO) EV_MemoryDescriptor(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_MEMORY_BITMAP: 
      {
        EV_BitMapContainer *clonedObj = (EV_BitMapContainer*)clonee;
        obj = new(BASE_SHMINFO) EV_BitMapContainer(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_CONNECTION_SETUP: 
      {
        EVO_SetupConnection *clonedObj = (EVO_SetupConnection*)clonee;
        obj = new(BASE_SHMINFO) EVO_SetupConnection(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_PATTERN_DEBUG: 
      {
        EVO_PatternDebug *clonedObj = (EVO_PatternDebug*)clonee;
        obj = new(BASE_SHMINFO) EVO_PatternDebug(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_LIMIT_TABLE:
      {
        UTL_LimitTable *clonedObj = (UTL_LimitTable*)clonee;
        obj = new(BASE_SHMINFO) UTL_LimitTable(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_GDT: 
      {
// The EVO_GDT copy constructor is protected and not implemented MEM 07-10-2009
#if 0
        EVO_GDT *clonedObj = (EVO_GDT*)clonee;
        obj = new(BASE_SHMINFO) EVO_GDT(*clonedObj);
        obj->Rename((char*)name.c_str());
#endif
      }
      break;
    case EV_ALIAS_MAP: 
      {
        UNO_AliasMap *clonedObj = (UNO_AliasMap*)clonee;
        obj = new(BASE_SHMINFO) UNO_AliasMap(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_FORMAT_SET: // 147751 MEM 2013-04-22
      {
        UNO_FormatSet *clonedObj = (UNO_FormatSet*)clonee;
        obj = new(BASE_SHMINFO) UNO_FormatSet(*clonedObj);
        obj->Rename((char*)name.c_str());      
      }
      break;
    case EV_MASK :
      {
        EVO_Mask *clonedObj = (EVO_Mask*)clonee;
        obj = new(BASE_SHMINFO) EVO_Mask(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_LEVELS :
      {
        ::Levels *clonedObj = (::Levels*)clonee;
        obj = new(BASE_SHMINFO) ::Levels(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;

      // 146644 MEM 02-12-2013 for UDIG removed  EV_PAT_SEQ :

    case EV_MSD_OBJ : 
      {
        EVO_MSD *clonedObj = (EVO_MSD*)clonee;
        obj = new(BASE_SHMINFO) EVO_MSD (*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_PAT_SETUP :
      {
	EVO_PatSetup *clonedObj = (EVO_PatSetup*)clonee;
	obj = clonedObj->ClonePatSetup( (char*)name.c_str() );  // 150466 change in clone methodology
      }
      break;
      // 146644 MEM 02-12-2013 for UDIG removed  EV_TIMESET:

    // 147751 MEM 2013-04-22 Added support for the new version of the timeset
    case EV_UWAVEFORM_TABLE:
      {
         UNO_WaveformTable *clonedObj = (UNO_WaveformTable*)clonee;
         obj = new(BASE_SHMINFO) UNO_WaveformTable(*clonedObj);
         obj->Rename((char*)name.c_str());
       }
       break;

    case EV_SYNC_REFERENCE :
      {
        EVO_SyncReference *clonedObj = (EVO_SyncReference*)clonee;
        obj = new(BASE_SHMINFO) EVO_SyncReference(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_AXIS :
      {
        EVO_Axis *clonedObj = (EVO_Axis*)clonee;
        obj = new(BASE_SHMINFO) EVO_Axis(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_CALIBRATION :
      {
        EVO_Calibration *clonedObj = (EVO_Calibration*)clonee;
        obj = new(BASE_SHMINFO) EVO_Calibration(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_LOADBOARD :
      {
        Loadboard *clonedObj = (Loadboard*)clonee;
        obj = new(BASE_SHMINFO) Loadboard(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_MARGIN :
      {
        UNO_Margin *clonedObj = (UNO_Margin*)clonee;
        obj = new(BASE_SHMINFO) UNO_Margin(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_SPEC :
      {
        EVO_Spec *clonedObj = (EVO_Spec*)clonee;
        obj = new(BASE_SHMINFO) EVO_Spec(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_FUNCTION_CALL:
      {
        UTL_FunctionCall *clonedObj = (UTL_FunctionCall*)clonee;
        obj = new (BASE_SHMINFO)UTL_FunctionCall(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_APPL_LIB:
      {
        UTL_ApplicationLibrary *clonedObj = (UTL_ApplicationLibrary*)clonee;
        obj =  new (BASE_SHMINFO)UTL_ApplicationLibrary(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;
    case EV_TESTGROUP:
    case EV_CTESTGROUP:
      {
        // 143556 MEM 2012-07-25
        EVO_SharedFlowNode * cloneeSFN = (EVO_SharedFlowNode*)clonee;
        obj = cloneeSFN->CloneTestGroup((char *)name.c_str());
      }
      break;

      // 146644 MEM 02-12-2013 for UDIG removed  EV_PATTERN_GROUP:

    case EV_TEST_OPTIONS:
      {
        EVO_Option *clonedObj = (EVO_Option*)clonee;
        obj = new (BASE_SHMINFO)EVO_Option(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;

    case EV_RESERVED_WORD:
      {
        ReservedWord *clonedObj = (ReservedWord*)clonee;
        obj = new (BASE_SHMINFO)ReservedWord(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;

    case EV_PIN:
      {
        EVO_Pin *clonedObj = (EVO_Pin*)clonee;
        obj = new (BASE_SHMINFO)EVO_Pin(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;

    case EV_DEVICE_SETUP:
      {
        UNO_DeviceSetup *clonedObj = (UNO_DeviceSetup*)clonee;
        obj = new (BASE_SHMINFO)UNO_DeviceSetup(*clonedObj);
        obj->Rename((char*)name.c_str());
      }
      break;

      // 146644 MEM 02-12-2013 removed  EV_LOG
      // 146644 MEM 02-12-2013 removed  EV_HARDWARE

    case EV_EXTERNAL_REF:
      break;

    case EV_MID_TM_FAMILY:
      {
#if 0
 /vobs/source/objects/include/UTL_BaseMid.h:248: error: 'UTL_TMFamily::UTL_TMFamily(const UTL_TMFamily&)' is private

        UTL_TMFamily *clonedObj = (UTL_TMFamily*)clonee;
        obj = new (BASE_SHMINFO)UTL_TMFamily(*clonedObj);
        obj->Rename((char*)name.c_str());
#endif
      }
      break;

    case EV_MID_FUNC_DESCRIPTOR:
      {
#if 0 
/vobs/source/objects/include/UTL_BaseMid.h:309: error: 'UTL_FuncDescriptor::UTL_FuncDescriptor(const UTL_FuncDescriptor&)' is private
        UTL_FuncDescriptor *clonedObj = (UTL_FuncDescriptor*)clonee;
        obj = new (BASE_SHMINFO)UTL_FuncDescriptor(*clonedObj);
        obj->Rename((char*)name.c_str());
#endif
      }
      break;

    case EV_MID_DATALOG_METHOD:
      {
#if 0 
/vobs/source/objects/include/UTL_BaseMid.h:340: error: 'UTL_DatalogMethod::UTL_DatalogMethod(const UTL_DatalogMethod&)' is private
        UTL_DatalogMethod *clonedObj = (UTL_DatalogMethod*)clonee;
        obj = new (BASE_SHMINFO)UTL_DatalogMethod(*clonedOb
        obj->Rename((char*)name.c_str());
#endif
      }
      break;
    default :
      break;
  }
  EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So other messages will be sent
  EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 04-15-2013
  XFlush(DisplayP);    

  return(obj);

}

// helper function to get a subflow to stick a testgroup in during the 
// creation of a testgroup (remember, testgroups must be inside  a subflow)
static EVO_SubFlow * objectFactory_getSubFlow(const wxString& subflow_name)
{
  // 144853 2012-09-26
  // we are now allowed to not have a subflow for our test groups
  if(subflow_name.IsEmpty())
  {
    return NULL;
  }
  // look for any type object named subflow_name
  BaseSymbol* bs = TR_FindSymbol ( subflow_name.c_str());

  // if this is a shared sub flow, then pull an instance out to use
  if(bs && bs->GetType() == EV_SHARED_SUBFLOW)
  {
    EVO_SharedSubFlow * sharedSub = (EVO_SharedSubFlow*)bs;
    return sharedSub->GetFirstSubFlow();
  }

  // if this is a subflow, great return it
  else if(bs && bs->GetType() == EV_SUBFLOW)
  {
    return (EVO_SubFlow*)bs;
  }

  // if this is something else, then tell the user and return NULL
  else if(bs)
  {
    wxString message;
    message.sprintf(wxT("\'%s\' is not a SubFlow and cannot be used during the creation of a TestGroup."), subflow_name.c_str());
    wxMessageBox(message, wxT("Error creating object"), wxYES |wxICON_QUESTION, evFindSuitableParent());

    return NULL;
  }
  wxWindow* parent = evFindSuitableParent();
  // it isn't an object should we creat it for them?
  wxString message;
  message.sprintf(wxT("SubFlow named \'%s\' does not exist. TestGroups must be created in a SubFlow. Would you like to create it?"), 
                 subflow_name.c_str());
  if (wxMessageBox(message, wxT("Error creating object"), wxYES |wxICON_QUESTION, evFindSuitableParent()) ==wxYES)
  {
    // validate subflow_name first
    std::string err;
    if (EV_CheckNameSyntax((char *)subflow_name.c_str(), err) == false)
    {
        message.sprintf(wxT(err.c_str()));
        wxMessageBox(message, wxT("Error creating object"), wxOK |wxICON_QUESTION, parent);
        return(NULL);
    }
    // subflow_name ok, create it and return
    return (EVO_SubFlow*) new (BASE_SHMINFO)EVO_SubFlow((char*)subflow_name.c_str()); //Internally creates EVO_SharedSubFlow w/ this name
  }
  else return(NULL);
}

// only supports TestGroups
BaseSymbol* ewInheritTestGroup(wxString& name, const wxString& inheritFrom, const wxString& subflow_name)
{  
  ev_type target_type = ewObjectType(inheritFrom);
  ev_type currentType = ewObjectType(name); 


  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || inheritFrom.IsEmpty() || name.IsEmpty() || !tryShmLock) return(NULL);

  // I was going to disallow if an object by that name already exists, however,
  // doing it this way allows for a standard error tool message to be displayed.
  // however, an object is created with the name + object processor number so currentType was added
  if(name.IsEmpty()  || target_type != EV_TESTGROUP || currentType != EV_NOTHING)
  {
    if(currentType != EV_NOTHING)
    {
      wxString message;
      wxString currentTypeStr = ewObjectTypeName(currentType);
      message.sprintf(wxT("A %s object named %s already exists."), currentTypeStr.c_str() ,name.c_str());
      wxMessageBox(message, wxT("Error creating object"), wxOK |wxICON_ERROR, evFindSuitableParent());
    }
    else if(target_type != EV_TESTGROUP)
    {
      wxString message;
      message.sprintf(wxT("%s is not a TestGroup and cannot be inherited from.."),  inheritFrom.IsEmpty() ? "unnamed object" : inheritFrom.c_str());
      wxMessageBox(message, wxT("Error creating object"), wxOK |wxICON_ERROR, evFindSuitableParent());
    }
    return(NULL);
  }

  UNO_TestGroup * fromTestGroup = ewGetTestGroupFromName(inheritFrom);
  if(fromTestGroup == NULL)
  { 
    return NULL; // shouldn't happen
  }

  EV_CURTP->Notify(EV_TP_NT_STARTBATCH);// MEM 146032 04-15-2013
  EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 04-15-2013 So no other messages are sent
  XFlush(DisplayP);// MEM 146032 04-15-2013

  // figure out if we can get a subflow // MEM 146032 04-15-2013 moved so all the checks are done before a subflow is made
  EVO_SubFlow* subflow = objectFactory_getSubFlow(subflow_name);

  EVO_FlowNode * fn =  new (BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, name.c_str() );
  if(fn )
  {
    fn->CreateTestGroup();
    UNO_TestGroup * tgroup = (UNO_TestGroup*)fn->GetSharedFlowNode();
    tgroup->Inherit(fromTestGroup);
    if(subflow)
    {
      subflow->PutFlowNode(fn);
    }
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So other messages will be sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);
      XFlush(DisplayP);
      return(fn->GetSharedFlowNode());
  }
  EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So other messages will be sent
  EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);
  XFlush(DisplayP);
  return NULL;
}

BaseSymbol * ewObjectFactory(wxString& name, ev_type target_type, const wxString& subflow_name)
{
  EVO_SubFlow* subflow = NULL;
  BaseSymbol * obj = NULL;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanExecGhost() && tryShmLock)
  {
    // validate name first
    std::string err;
    if (EV_CheckNameSyntax((char *)name.c_str(), err) == false)
    {
        wxString message;
        message.sprintf(wxT(err.c_str()));
        wxMessageBox(message, wxT("Error creating object"), wxOK |wxICON_ERROR, evFindSuitableParent());
        return(NULL);
    }

    EV_CURTP->Notify(EV_TP_NT_STARTBATCH);// MEM 146032 04-15-2013
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 04-15-2013 So no other messages are sent
    XFlush(DisplayP);// MEM 146032 04-15-2013

    if(ewIsATestGroup(target_type))
    {
      // 144853 2012-09-26
      // removed the check for subflow name being empty as it is now optional

      // figure out if we can get a subflow
      subflow = objectFactory_getSubFlow(subflow_name);

      // 144853 2012-09-26
      // removed the check for subflow being NULL as it is now optional
    }
    
    switch(target_type)
    {

  #if 0
      case EV_PARAM:
        /vobs/src/include/EVO_Parameter.hxx:271: error: 'EVO_Parameter::EVO_Parameter(const char*)' is protected
        obj = new(BASE_SHMINFO) EVO_Parameter((char*)name.c_str());
        break;
  #endif

        // 146644 MEM 02-12-2013 for UDIG removed  EV_SIGNAL_HEADER
      case EV_SEARCH:
        obj = new (BASE_SHMINFO) EVO_Search((char*)name.c_str());
        break;
      case EV_ICON:

        obj = new (BASE_SHMINFO) EVO_Icon((char*)name.c_str());
         break;

        break;
      case EV_SUBFLOW:
        obj = new(BASE_SHMINFO) EVO_SubFlow((char*)name.c_str()); //Internally creates EVO_SharedSubFlow w/ this name
        break;
      case EV_SHARED_SUBFLOW:
        {
          // 04-02-2012 142001 MEM fixed to use the shared subflow created internally to the subflow
          EVO_SubFlow* sf_instance = new(BASE_SHMINFO) EVO_SubFlow((char*)name.c_str()); //Internally creates EVO_SharedSubFlow w/ this name
          obj = sf_instance->GetSharedSubFlow();
        }
        break;
      case EV_SHARED_FLOWNODE:
  //      obj= new(BASE_SHMINFO) EVO_SharedFlowNode((char*)name.c_str());
        break;
      case EV_FLOWNODE:
        obj= new(BASE_SHMINFO) EVO_FlowNode((char*)name.c_str());
        break;
      case EV_PIN_STATE:
        obj= new(BASE_SHMINFO) EVO_PinState((char*)name.c_str());
        break;
      case EV_SUSPEND:
        obj= new(BASE_SHMINFO) EVO_SuspendState((char*)name.c_str());
        break;
        // 146644 MEM 02-12-2013 removed EV_EXPR_CONTEXT
      case EV_EXPR_OBJECT:
        obj= new(BASE_SHMINFO) EVO_ExprObject((char*)name.c_str());
        break;
      case EV_WAVEFORM_FORMAT:
        obj= new(BASE_SHMINFO) EVO_WaveformFormat((char*)name.c_str());
        break;
      case EV_MID_DATALOG_METHOD:
        obj= new(BASE_SHMINFO) UTL_DatalogMethod((char*)name.c_str());
        break;
      case EV_TEST_OPTIONS:
        obj = new (BASE_SHMINFO) EVO_Option((char*)name.c_str());
        break;
      case EV_RESERVED_WORD:
        obj = new (BASE_SHMINFO) ReservedWord((char*)name.c_str());
        break;
      case EV_PIN:
        obj = new(BASE_SHMINFO) EVO_Pin((char*)name.c_str());
        break;
      case EV_PIN_GROUP: 
        obj = new(BASE_SHMINFO) EVO_PinGroup((char*)name.c_str());
        break;
      case EV_PIN_TYPE: 
        obj = new(BASE_SHMINFO) EVO_PinType((char*)name.c_str());
        break;
      case EV_SHMOO: 
        obj = new(BASE_SHMINFO) UNO_Shmoo((char*)name.c_str());
        break;
      case EV_WFCAPTURE: 
        obj = new(BASE_SHMINFO) EVW_WFCapture((char*)name.c_str());
        break;
        // 146644 MEM 02-12-2013 for UDIG removed  EV_THREAD:
        // 146644 MEM 02-12-2013 for UDIG removed EV_WAVEFORM_TABLE  
      case EV_WAFER_DESCRIPTOR: 
        obj = new(BASE_SHMINFO) EVO_WaferDescriptor((char*)name.c_str());
        break;
      case EV_NEW_FLOW: 
        obj = new(BASE_SHMINFO) EVO_Flow((char*)name.c_str());
        break;
      case EV_BIN: 
        obj = new(BASE_SHMINFO) EVO_Bin((char*)name.c_str());
        break;
      case EV_BIN_MAP: 
        obj = new(BASE_SHMINFO) EVO_BinMap((char*)name.c_str());
        break;
      case EV_MEMORY_DESCRIPTOR: 
        obj = new(BASE_SHMINFO) EV_MemoryDescriptor((char*)name.c_str());
        break;
      case EV_MEMORY_BITMAP: 
        obj = new(BASE_SHMINFO) EV_BitMapContainer((char*)name.c_str());
        break;
      case EV_CONNECTION_SETUP: 
        obj = new(BASE_SHMINFO) EVO_SetupConnection((char*)name.c_str());
        break;
      case EV_FORMAT_SET: // 147751 MEM 2013-04-22
        obj = new(BASE_SHMINFO) UNO_FormatSet((char*)name.c_str());
        break;
  #ifdef GUI_TEST_ON
      case EV_EXTERNAL_REF: 
        // external refs need special care and can't use this object factory
        // left this note in so we know I didn't just overlook them
        obj = EVO_ExternalRef::Create((char*)name.c_str(),wxT("./"));
        break;
  #endif

        // 146644 MEM 02-12-2013 for UDIG removed  EV_PATTERN_GROUP:

      case EV_PATTERN_DEBUG: 
        obj = new(BASE_SHMINFO) EVO_PatternDebug((char*)name.c_str());
        break;
      case EV_LIMIT_TABLE:
        obj = new(BASE_SHMINFO) UTL_LimitTable((char*)name.c_str());
        break;
      case EV_GDT: 
        obj = new(BASE_SHMINFO) EVO_GDT((char*)name.c_str());
        break;
      case EV_ALIAS_MAP: 
        obj = new(BASE_SHMINFO) UNO_AliasMap((char*)name.c_str());
        break;

      case EV_MASK :
        obj = new(BASE_SHMINFO) EVO_Mask((char*)name.c_str());
        break;
      case EV_LEVELS :
        obj = new(BASE_SHMINFO) ::Levels((char*)name.c_str());
        break;

        // 146644 MEM 02-12-2013 for UDIG removed  EV_PAT_SEQ :

      case EV_MSD_OBJ : 
        obj = new(BASE_SHMINFO) EVO_MSD ((char*)name.c_str());
        break;
      case EV_PAT_SETUP :
        obj = new(BASE_SHMINFO) EVO_PatSetup((char*)name.c_str());
        break;

      // 146644 MEM 02-12-2013 for UDIG removed  EV_TIMESET:
      // 147751 MEM 2013-04-22 Added support for the new version of the timeset
      case EV_UWAVEFORM_TABLE:
        obj = new(BASE_SHMINFO) UNO_WaveformTable((char*)name.c_str());
        break;
      case EV_SYNC_REFERENCE :
        obj = new(BASE_SHMINFO) EVO_SyncReference((char*)name.c_str());
        break;
      case EV_AXIS :
        obj = new(BASE_SHMINFO) EVO_Axis((char*)name.c_str());
        break;
      case EV_CALIBRATION :
        obj = new(BASE_SHMINFO) EVO_Calibration((char*)name.c_str());
        break;
      case EV_LOADBOARD :
        obj = new(BASE_SHMINFO) Loadboard((char*)name.c_str());
        break;
      case EV_LOG :
        obj = new(BASE_SHMINFO) EVO_Log((char*)name.c_str());
        break;
      case EV_MARGIN :
        obj = new(BASE_SHMINFO) UNO_Margin((char*)name.c_str());
        break;
      case EV_SPEC :
        obj = new(BASE_SHMINFO) EVO_Spec((char*)name.c_str());
        break;
      case EV_MID_TM_FAMILY:
        obj = new(BASE_SHMINFO) UTL_TMFamily(name.c_str());
        break;
      case EV_MID_FUNC_DESCRIPTOR:
        obj = new(BASE_SHMINFO) UTL_FuncDescriptor(name.c_str());
        break;
      case EV_FUNCTION_CALL:
        obj = new (BASE_SHMINFO)UTL_FunctionCall(name.c_str());
        break;
      case EV_IMM_MODE:
        obj =  CreateImmediateModeObject(name.c_str());
        break;
      case EV_APPL_LIB:
        obj =  CreateApplicationLibraryObject(name.c_str());
        break;
      case EV_TESTGROUP:// 143919 2012-0731 MEM
      case EV_CTESTGROUP:// 143919 2012-0731 MEM
        {
          EVO_FlowNode * fn =  new (BASE_SHMINFO) EVO_FlowNode(target_type, name.c_str());
          if(fn )
          {
            // changed to make it a test group 
            if ( target_type == EV_TESTGROUP) fn->CreateTestGroup(); // 143919 2012-0731 MEM
            // changed to make it a concurrent test group 
            else if ( target_type == EV_CTESTGROUP) fn->CreateCTestGroup();// 143919 2012-0731 MEM

            // 144853 2012-09-26
            if (subflow) subflow->PutFlowNode(fn);

            obj = fn->GetSharedFlowNode();
          }
        }
        break;

        // 146644 MEM 02-12-2013  removed  EV_HARDWARE

      case EV_BREAKPOINT:
          obj = new(BASE_SHMINFO) UTL_Breakpoint(name.c_str());
       break;
      
      case EV_DEVICE_SETUP:
          obj = new(BASE_SHMINFO) UNO_DeviceSetup(name.c_str());
        break;

        // 143919 MEM 2012-08-08  Removed EV_CTEST
      default :
        break;
    }
  }

  EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So other messages will be sent
  EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);
  XFlush(DisplayP);

  return(obj);
}

// 147751 MEM 2013-04-22 theme objects are read only Returns true if this is read only, false otherwise
bool ewIsReadOnly(BaseSymbol*bs)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || !tryShmLock ) return(false);

  if(bs)
  {
    if(bs->GetType() == EV_ALIAS_MAP)
    {
      UNO_AliasMap * amap = (UNO_AliasMap*)bs;
      return(amap->IsReadOnly());
    }
    else if(bs->GetType() == EV_FORMAT_SET)
    {
      UNO_FormatSet * fset = (UNO_FormatSet*)bs;
      return(fset->IsReadOnly());
    }
  }
  return(false);
}
void ewGetArrayOfNames(ev_type obj_type, wxArrayString& objnamelist)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || !tryShmLock){return;}
  int num = TR_GetNumOfNames ( obj_type ); // get number of SM objects

  char_list_xt *Items = new char_list_xt ( num, OBJECT_NAME_LENGTH ); 
  if(ewIsATestGroup(obj_type))
  {
    TR_GetDisplayNameList(Items->get_list(),  num, OBJECT_NAME_LENGTH, obj_type);
  }
  else
  {
    // make the transport structure...
    TR_GetNameList ( Items->get_list(), num, OBJECT_NAME_LENGTH, obj_type );
  }
  //copy Items into objnamelist - how ineficient
  int nn = 0, len = Items->list_length();

  for( nn=0; nn<len; nn++)  // copy into wx consumable form
  { 
    char * tmp = Items->get_entry(nn);
    if(tmp && *tmp)
    {
      objnamelist.Add( tmp);
    }
  }
  delete Items;
  Items = NULL;
}

void ewGetInheritableChoices(UNO_TestGroup*tgroup, wxArrayString& objnamelist)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanAccessSharedMemory() || !tryShmLock){return;}
  int num = TR_GetNumOfNames ( EV_TESTGROUP ); // get number of SM objects
  char_list_xt *Items = new char_list_xt ( num, OBJECT_NAME_LENGTH ); 

  tgroup->GetInheritableNameList(Items->get_list(),  num, OBJECT_NAME_LENGTH);

  //copy Items into objnamelist - how inefficient
  int nn = 0, len = Items->list_length();

  for( nn=0; nn<len; nn++)  // copy into wx consumable form
  { 
    char * tmp = Items->get_entry(nn);
    if(tmp && *tmp)
    {
      objnamelist.Add( tmp);
    }
  }
  delete Items;
  Items = NULL;
}

/// objectFactory is not fully implemented. Be sure it supports the object types that you need
BaseSymbol* NewObjectDialog::objectFactory(wxString& name, wxString& typeStr, const wxString& subflow)
{
  ev_type target_type = ewGetTypeFromString(typeStr);
  ev_type currentType = ewObjectType(name); 

  if(!UnisonCanAccessSharedMemory())
  {
    return NULL;
  }
  // I was going to disallow if an object by that name already exists, however,
  // doing it this way allows for a standard error tool message to be displayed.
  // however, an object is created with the name + object processor number so currentType was added
  if(name.IsEmpty() || typeStr.IsEmpty() || target_type == EV_NOTHING || currentType != EV_NOTHING)
  {
    if(currentType != EV_NOTHING)
    {
      wxString message;
      wxString currentTypeStr = ewObjectTypeName(currentType);
      message.sprintf(wxT("A %s object named %s already exists."), currentTypeStr.c_str() ,name.c_str());
      wxMessageBox(message, wxT("Error creating object"), wxOK |wxICON_ERROR, evFindSuitableParent());
    }
    return(NULL);
  }

  return(ewObjectFactory(name, target_type, subflow));
}

BaseSymbol * ewBaseStatusObjToBaseSymbol(BaseStatusObj* obj)
{
  BaseSymbol* bs = NULL;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(obj != NULL && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    ev_type theType = obj->GetType();

    // look for the items that AREN't BaseSymbols That's becuase the 
    // list is WAY shorter
    switch( theType)
    {
      case EV_FLOW:
      case EV_RESERVED_WORD:
      case EV_ZIPPER:
      case EV_NULL_SYMBOL:
      case EV_END_TYPES:
        return(NULL);
    }
    if(theType < EV_LOADBOARD)
    {
      return(NULL);
    }

    bs = (BaseSymbol*)obj;
  }
  return(bs);
}
bool ewSafeDestructor (BaseSymbol *nunu) // 
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( nunu == NULL || !UnisonCanAccessSharedMemory() || !tryShmLock) return(false);

  switch( ewGetType(nunu) )
  {
    case EV_AXIS:
      {
        EVO_Axis *obj = (EVO_Axis*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_PARAM:
    {
      EVO_Parameter * obj = (EVO_Parameter*)nunu;
      obj->Destruct();
      obj = NULL;
      return(true);
    }
    case EV_PIN:
      {
        EVO_Pin *obj = (EVO_Pin*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_ALIAS_MAP:
      {
        UNO_AliasMap* obj = (UNO_AliasMap*)nunu;
        bool didit = obj->DestroyAliasMap(); // 148537 replaces Destruct() for UDIG
        obj = NULL;
        return( didit );
      }
    case EV_FORMAT_SET: // 150634
      {
        UNO_FormatSet *obj = (UNO_FormatSet*) nunu;
        obj->Destruct();
        obj = NULL;
        return(true);   
      }
    case EV_BIN:
      {
        EVO_Bin *obj = (EVO_Bin*)nunu;
        obj->DestroyBin();
        obj = NULL;
        return(true);
      }
    case EV_BIN_MAP:
      {
        EVO_BinMap* obj = ( EVO_BinMap*)nunu;
        obj->Destruct ();
        obj = NULL;
        return(true);
      }
    case EV_CALIBRATION:
      {
        EVO_Calibration *obj = (EVO_Calibration * )nunu;
        obj->Destruct ();
        obj = NULL;
        return(true);
      }
    case EV_MID_TM_FAMILY:
      {
        UTL_TMFamily * obj = (UTL_TMFamily *)nunu;
        obj->Destruct ();
        obj = NULL;
        return(true);
      }
    case EV_MID_FUNC_DESCRIPTOR:
      {
        UTL_FuncDescriptor * obj = (UTL_FuncDescriptor *)nunu;
        obj->Destruct ();
        obj = NULL;
        return(true);
      }
    case EV_MID_DATALOG_METHOD:
      {
        UTL_DatalogMethod * obj = (UTL_DatalogMethod*)nunu;
        obj->Destruct ();
        obj = NULL;
        return(true);
      }
    case EV_CONNECTION_SETUP:
      {
        EVO_SetupConnection *obj = (EVO_SetupConnection*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
     // 146644 MEM 02-12-2013 removed EV_EXPR_CONTEXT
    case EV_EXTERNAL_REF:
      {
        EVO_ExternalRef *obj = ( EVO_ExternalRef *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_EXTINTF:
      {
        EVO_ExtIntf *obj = (EVO_ExtIntf*)nunu; 
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_FLOW:
      {
        EVO_Flow *obj = (EVO_Flow*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }

      // 146644 MEM 02-12-2013  removed  EV_HARDWARE

    case EV_LEVELS:
      {
        ::Levels  *obj = (::Levels *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_LOADBOARD:
      {
        Loadboard *obj = (Loadboard*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_PAT_SETUP :
      {
        EVO_PatSetup *obj = (EVO_PatSetup*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
      // 146644 MEM 02-12-2013 for UDIG removed  EV_TIMESET:

      // 147751 MEM 2013-04-22 Added support for the new version of the timeset
    case EV_UWAVEFORM_TABLE:
      {
         UNO_WaveformTable *obj = ( UNO_WaveformTable*)nunu;
         obj->Destruct();
         obj = NULL;
         return(true);
       }

    case EV_LOG:
      {
        EVO_Log *obj = ( EVO_Log*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_MASK:
      {
        EVO_Mask *obj = (EVO_Mask *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_MEMORY_BITMAP:
      {
        EV_BitMapContainer *obj =  (EV_BitMapContainer *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_MEMORY_DESCRIPTOR:
      {
        EV_MemoryDescriptor *obj = (EV_MemoryDescriptor *)nunu; // a pointer to the top object
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_NEW_FLOW:
      {
        EVO_Flow* obj = (EVO_Flow*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }

      // 146644 MEM 02-12-2013 for UDIG removed  EV_PAT_SEQ :

    case EV_MSD_OBJ:
      {
        EVO_MSD *obj = (EVO_MSD *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_SYNC_REFERENCE:
      {
        EVO_SyncReference *obj = (EVO_SyncReference *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }

      // 146644 MEM 02-12-2013 for UDIG removed  EV_PATTERN_GROUP:

    case EV_LIMIT_TABLE:
      {
        UTL_LimitTable *obj = (UTL_LimitTable *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_PATTERN_DEBUG:
      {
        EVO_PatternDebug *obj = (EVO_PatternDebug *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_PIN_GROUP:
      {
        EVO_PinGroup *obj = (EVO_PinGroup*) nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_PIN_TYPE:
      {
        EVO_PinType *pt = (EVO_PinType*) nunu;
        pt->Destruct();
        pt = NULL;
        return(true);
      }
    case EV_SPEC:
      {
        EVO_Spec *obj = (EVO_Spec*) nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_UTEST:
    case EV_CTEST:
      {
        EVO_FlowNode *obj = (EVO_FlowNode *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }

      // 146644 MEM 02-12-2013 for UDIG removed  EV_THREAD:

    case EV_TI_PATTERN:
      {
        EVO_TIPattern *obj = (EVO_TIPattern *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
      // 146644 MEM 02-12-2013 removed EV_TRIGGER
    case EV_WAFER_DESCRIPTOR:
      {
        EVO_WaferDescriptor *obj = (EVO_WaferDescriptor *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }

    // 146644 MEM 02-12-2013 for UDIG removed EV_WAVEFORM_TABLE  

    case EV_WFCAPTURE:
      {
        EVW_WFCapture *obj = (EVW_WFCapture *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_GDT: 
      {
        EVO_GDT *obj = (EVO_GDT *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }

    case EV_APPL_LIB:
      {
        UTL_ApplicationLibrary * obj = (UTL_ApplicationLibrary *)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_IMM_MODE:
      {
        UTL_ImmediateMode* obj = (UTL_ImmediateMode*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_FUNCTION_CALL:
      {
        UTL_FunctionCall * obj = (UTL_FunctionCall*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_SHMOO:
      {
        UNO_Shmoo *obj = (UNO_Shmoo*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }

      // 146644 MEM 02-12-2013 for UDIG removed  EV_SIGNAL_HEADER

    case EV_SEARCH:
      {
        EVO_Search* obj = (EVO_Search*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_WFC_TABLE:
      {
        return(true);
      }
    case EV_SUBFLOW:
      {
         EVO_SubFlow* obj = (EVO_SubFlow*)nunu;
         obj->DestroySubFlow();
         obj = NULL;
         return(true);
       }
      break;
    case EV_FLOWNODE:
      {
        EVO_FlowNode* obj = (EVO_FlowNode*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
      // 143556 MEM 2012-07-25 Supporting TestGroups/CTestGroups now
    case EV_TESTGROUP:
    case EV_CTESTGROUP:
    case EV_SHARED_FLOWNODE:
      {
        // do not delete the shared flow node directly this will take you off in the weeds
        EVO_SharedFlowNode* sharedFlowNode = (EVO_SharedFlowNode*)nunu;

        sharedFlowNode->Destruct();
        return(true);
      }
    case EV_SHARED_SUBFLOW:
      {
        // do not delete the shared sub flow directly this will take you off in the weeds
        EVO_SharedSubFlow* sharedSubFlow = (EVO_SharedSubFlow*)nunu;
        sharedSubFlow->DestroySubFlow();
        return(true);
      }
      break;
    case EV_PIN_STATE:
      {
        EVO_PinState* obj = (EVO_PinState*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_SUSPEND:
      {
        EVO_SuspendState* obj = (EVO_SuspendState*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_EXPR_OBJECT:
      {
        EVO_ExprObject* obj = (EVO_ExprObject*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_WAVEFORM_FORMAT:
      {
        EVO_WaveformFormat* obj = (EVO_WaveformFormat*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_MARGIN:
      {
        UNO_Margin* obj = (UNO_Margin*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_TEST_OPTIONS:
      {
        EVO_Option* obj = (EVO_Option*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_RESERVED_WORD:
      {
        ReservedWord* obj = (ReservedWord*)nunu;
        obj->Destruct();
        obj = NULL;
        return(true);
      }
    case EV_ICON:
      {
         EVO_Icon* obj = (EVO_Icon*)nunu;
         obj->Destruct();
         obj = NULL;
         return(true);
       }
    case EV_BREAKPOINT:
       {
          UTL_Breakpoint* obj = (UTL_Breakpoint*)nunu;
          obj->Destruct();
          obj = NULL;
          return(true);
        }
      break;
    case EV_DEVICE_SETUP:
        {
            UNO_DeviceSetup* obj = (UNO_DeviceSetup*)nunu;
            obj->Destruct();
            obj = nullptr;
            return true;
        }

    case EV_ZIPPER:


      // obselete/nondeletable objects - oh my - just shun them.
    case EV_PAT_SEQ:
    case EV_WAVEFORM_TABLE:
    case EV_PATTERN_GROUP:
    case EV_TRIGGER:
    case EV_PATTERN_MAP:
    case EV_MICRO_FLOW:
    case EV_END_TYPES:
    case EV_MID_DLOG_FORMAT:
    case EV_MID_EXT_INTF:
    case EV_MID_TEST_METHOD:
    case EV_MID_USER_FUNC:
    case EV_NULL_SYMBOL:
    default :
      break;
  }
  return(false);
}


wxComboBox *NewObjectDialog::createCombo(const wxArrayString& type_value_strings, const wxString& type_value)
{
  wxArrayString choices;
  // We want to skip the SureTest methods since those cannot be created
  size_t size = type_value_strings.GetCount();
  static const wxString sureTestStr = "SureTest";
  for (size_t ii = 0; ii < size; ++ii)
  {
      if (type_value_strings.Item(ii).Cmp(sureTestStr) != 0)
        choices.Add(type_value_strings.Item(ii));
  }
//   wxArrayString choices = type_value_strings;
  ewConvertTypeStrings(choices);

  wxString seed = ewConvertTypeString(type_value);

  return(new wxComboBox( this, wxID_ANY, seed, wxDefaultPosition, wxDefaultSize,
                         choices, wxCB_DROPDOWN|wxCB_READONLY|wxCB_SORT|wxTE_PROCESS_ENTER ));
}

// MEM 2009-04-17 125276 removed the old style way of setting the libraryname and removed setting the
// source path since we don't have that any more.
UTL_ApplicationLibrary *CreateApplicationLibraryObject(const char * libraryName)
{
  // MEM 2010-12-01 132722 added call to see if un.so library of that name
  // already exists.
  if (UTL_ApplicationLibrary::foundInSearchPath(libraryName))
  {
    return NULL; // we don't want to call the constructor at this point
  }

  UTL_ApplicationLibrary * alo = (UTL_ApplicationLibrary *)new(BASE_SHMINFO) UTL_ApplicationLibrary(libraryName); 
  UnisonAddLibraryStatus(alo);

  alo->setLibraryPath("./");
  alo->setBuildPath("./");

  return(alo);
}

UTL_ImmediateMode *CreateImmediateModeObject(const char * libraryName)
{
  UTL_ImmediateMode * imo = (UTL_ImmediateMode *)new(BASE_SHMINFO) UTL_ImmediateMode(libraryName);

  if(imo)
  {
    // Store file path in current directory by default
    imo->setBuildPath("/tmp/");
    imo->setTemporary(false);
  }

  return(imo);
}


bool ClientMessageRecord::Matches(ClientMessageRecord * other)
{
  if(other == NULL){return false;}

   // 131474 added comparison of the object pointers
  return ( GetBaseOjbectPtr() == other->GetBaseOjbectPtr()
          && GetMessage1() == other->GetMessage1() 
          && GetMessage2() == other->GetMessage2()
          && GetMessage3() == other->GetMessage3() 
          && GetMessage4() == other->GetMessage4());
        //  && GetMessage5() == other->GetMessage5());

}

#ifdef UNUSED_IDE_LIB_CODE
wxString ShowBooleanChoices()
{

	wxArrayString EnumItems;
	wxString usersChoice = "";
	EnumItems.Add("TRUE");
	EnumItems.Add("FALSE");
	//int seed = seedString.IsEmpty() || seedString.IsSameAs(wxT("TRUE"), false) ? 0 : 1;
	int seed = 1;
	
	wxSingleChoiceDialog dlog(NULL,wxT("Items:"), wxT("Argument Enumeration"),EnumItems);
	dlog.SetSelection(seed);
	if(dlog.ShowModal() == wxID_OK)
	{
	  usersChoice = dlog.GetStringSelection();
	}
	return usersChoice;
}
#endif // UNUSED_IDE_LIB_CODE
