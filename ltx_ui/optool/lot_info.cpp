#include <Xm/SeparatoG.h>
#include "include/filename.hxx"
#include "xclasslib/shell.hxx"
#ifndef LOT_INFO_HXX
#include <lot_info.hxx>
#endif
#include <info.hxx>
#include <help.hxx>
#include <errno.h>
#include <string.h>



lotinfo_frame *internal_frame1=NULL;
lotinfo_proxy *fli = NULL;
Widget lot_info_form = NULL;
// buttonbox refs
static Widget ok_button = NULL;
static Widget apply_button = NULL;
static Widget clear_button = NULL;
static Widget restore_button = NULL;


typedef enum _LotInfoButton {
    LotInfoOK,
    LotInfoApply,
    LotInfoClear,
    LotInfoRestore,
    LotInfoHelp,
    LotInfoDismiss
} LotInfoButton;

//    TABLE STUFF

#define COLUMN       2
#define DEF_NUM_COLS 3

static void buttons_sensitive();

static const char* ColLabelList[] = { "System Variable", "Type",  "Contents"};
static const char* burn_states[] = {  "PreBurn", "PostBurn",  "UnKnownBurn" };
//eal burn_states[] = { "PreBurn", "PostBurn",  "UnKnownBurn", };
///static char* burn_states[] = { "Pre Burn In", "Post Burn In",  "Unknown", };
// eal test_states[] = { "NewTest", "ReTest",  "UnKnownTest", };
///static char* test_states[] = { "New", "Retest",  "Unknown", };
static const char* test_states[] = {  "NewTest", "ReTest",  "UnKnownTest" };

// -h- const char *get_evxli_name (EVX_LOTINFO_TYPE )
// general conversion function
const char *get_evxli_name (EVX_LOTINFO_TYPE  lotinfo )
{
  switch (lotinfo)
    {
    case EVX_LotDevice: return "Device"; 
    case EVX_LotNextSerial: return "NextSerial";
    case EVX_LotLotID: return "LotID";
    case EVX_LotSublotID: return "SublotID";
    case EVX_LotLotState: return "LotState";
    case EVX_LotLotStatus: return "LotStatus";
    case EVX_LotLotDescription: return "LotDescription";
    case EVX_LotProductID: return "ProductID";
    case EVX_LotFabricationID: return "FabricationID";
    case EVX_LotWaferID: return "WaferID";
    case EVX_LotProberHandlerID: return "ProberHandlerID";
    case EVX_LotUser: return "User";
    case EVX_LotStartTime: return "StartTime";
    case EVX_LotOperator: return "Operator";
    case EVX_LotShift: return "Shift";
    case EVX_LotHead: return "Head";
    case EVX_LotTestMode: return "TestMode";
    case EVX_LotProtectionCode: return "ProtectionCode";
    case EVX_LotCommandMode: return "CommandMode";
    case EVX_LotTcName: return "TcName";
    case EVX_LotTesterType: return "TesterType";
    case EVX_LotFileName: return "FileName";
    case EVX_LotFileNameRev: return "FileNameRev";
    case EVX_LotSystemName: return "SystemName";
    case EVX_LotTargetName: return "TargetName";
    case EVX_LotTestPhase: return "TestPhase";
    case EVX_LotTestTemp: return "TestTemp";
    case EVX_LotUserText: return "UserText";
    case EVX_LotAuxDataFile: return "AuxDataFile";
    case EVX_LotPackage: return "Package";
    case EVX_LotDateCode: return "DateCode";
    case EVX_LotTestFacility: return "TestFacility";
    case EVX_LotTestFloor: return "TestFloor";
    case EVX_LotOperFreq: return "OperFreq";
    case EVX_LotTestSpecName: return "TestSpecName";
    case EVX_LotTestSpecRev: return "TestSpecRev";
    case EVX_LotActiveFlowName: return "ActiveFlowName";
    case EVX_LotTestSetup: return "TestSetup";
    case EVX_LotDesignRev: return "DesignRev";
    case EVX_LotEngrLotId: return "EngrLotId";
    case EVX_LotRomCode: return "RomCode";
    case EVX_LotTesterSerNum: return "TesterSerNum";
    case EVX_LotSupervisor: return "Supervisor";
    case EVX_LotDispCode: return "DispCode";
    case EVX_LotExecDesc: return "ExecDesc";
    case EVX_LotHandlerType: return "HandlerType";
    case EVX_LotCardType: return "CardType";
    case EVX_LotCardId: return "CardId";
    case EVX_LotLoadBrdType: return "LoadBrdType";
    case EVX_LotLoadBrdId: return "LoadBrdId";
    case EVX_LotDIBType: return "DIBType";
    case EVX_LotActiveLoadBrdName: return "ActiveLoadBrdName";
    case EVX_LotIfCableType: return "IfCableTyp";
    case EVX_LotIfCableId: return "IfCableId";
    case EVX_LotContactorType: return "ContactorType";
    case EVX_LotContactorId: return "ContactorId";
    case EVX_LotLaserType: return "LaserType";
    case EVX_LotLaserId: return "LaserId";
    case EVX_LotExtEquipType: return "xtEquipType";
    case EVX_LotExtEquipId: return "ExtEquipId";
    case EVX_LotFabWaferId: return "FabWaferId";
    case EVX_LotFabWaferFrame: return "FabWaferFrame";
    case EVX_LotWaferMask: return "WaferMask";
    case EVX_LotWaferUserDesc: return "WaferUserDesc";
    case EVX_LotActiveWaferMapName: return "ActiveWaferMapName";
    }
  return "";
}

// -h- const char *get_evxli_nice_name (EVX_LOTINFO_TYPE )
// general conversion function
// for some reason, these names have alternate strings...
const char *get_evxli_nice_name (EVX_LOTINFO_TYPE lotinfo)
{
  switch (lotinfo)
    {
    case EVX_LotDevice: return "Device Name";
    case EVX_LotNextSerial: return "Next Serial";
    case EVX_LotLotID:  return "Lot ID";
    case EVX_LotSublotID: return "Sublot ID";
    case EVX_LotLotState: return "Status";     // ???!
    case EVX_LotLotStatus: return "Burn In";   // ???!
    case EVX_LotLotDescription: return "Description";
    case EVX_LotProductID: return "Product ID";
    case EVX_LotFabricationID: return "Fabrication ID";
    case EVX_LotWaferID: return "Wafer ID";
    case EVX_LotProberHandlerID: return "Prober/Handler ID";
    case EVX_LotStartTime: return "Start Time";
    default:
      return ( get_evxli_name(lotinfo) );
    }
}

// -h- const char *get_evxli_type( EVX_LOTINFO_TYPE )
// general conversion function
const char *get_evxli_type( EVX_LOTINFO_TYPE lotinfo )
{
  if ( lotinfo == EVX_LotNextSerial )
    return "INTEGER";
  else if ( (lotinfo == EVX_LotStartTime) 
   || (lotinfo == EVX_LotUser))
    return  "(Read Only)";
  else if (( lotinfo == EVX_LotLotStatus) 
	   || (lotinfo == EVX_LotLotState))
    return "(Option)";
  else 
    return "STRING";
}

// -h- EVX_LOTINFO_TYPE get_evxli_typename ( const char * )
// general conversion function
EVX_LOTINFO_TYPE get_evxli_typename ( const char *str )
{
  if ( str )
    {
      int nn = 0;
      for  ( nn = (int)EVX_LotDevice; nn<= (int)EVX_LotActiveWaferMapName; nn++ )
	if ( strcmp ( str,get_evxli_name ((EVX_LOTINFO_TYPE)nn) ) == 0 )
	  return (EVX_LOTINFO_TYPE)nn;
    }
  return EVX_LotDevice; // failed... no other enum to return on failure.
}

// -h- int is_evxli_typename ( const char *)
// general conversion function
int is_evxli_typename ( const char *str ) 
{
  int nn = 0;
  for  ( nn = (int)EVX_LotDevice; nn<= (int)EVX_LotActiveWaferMapName; nn++ )
    if ( strcmp ( str, get_evxli_name ((EVX_LOTINFO_TYPE)nn) ) == 0 )
      return nn;
  return -1;
}

static std::vector<std::string> lot_state_menu_items;

static void create_lotstate_menu_items_from_file ()
{
  char buff[MAXPATHLEN+1];
  char LotVariable[MAXPATHLEN+1];
  const char DELIMITERS[] = "\t \n";
  int index = 0;
  STS sts;
  TEXT filename[1024];
  strcpy(filename,"");
  
  lot_state_menu_items.clear();
  for (index = 0; index < (sizeof(test_states)/sizeof(test_states[0])); ++index)
      lot_state_menu_items.push_back(test_states[index]);
  
  TEXT *ltxhome = getenv("LTXHOME");
  if (ltxhome == NULL) {
    sts.clear();
    uicFile("Optool", filename, sts);   //  Get Optool defaults file
    if (!sts.ok())
      return;
  }
  else {
    strcpy(filename, ltxhome);
    strcat(filename, "/customer/defaults/Optool");
  }

  FILE *r_file = fopen(filename, "r");
  if (r_file == NULL)
    return;

  char* l;
  const char *match_str = "*LotStatus_entry";
  int match_len = strlen(match_str);
  std::vector<std::string> items;
  while (fgets(buff, MAXPATHLEN, r_file) != NULL) {
      char *tok = strtok_r(buff, DELIMITERS, &l);
      if ((buff[0] == '!') || (strncmp(buff, match_str, match_len) != 0))
	  continue;

      int loc = 0;
      char buf1[128];
      buf1[0] = '\0';
      if (sscanf(buff, "*LotStatus_entry%d.labelString:%s", &loc, &buf1) == 2) {
          if ((loc >= 0) && (strlen(buf1) > 0)) {
              if (loc >= items.size())
                  items.resize(loc + 1);
              items[loc] = buf1;
          }
      }
   }
   if (items.size() > 0)
      lot_state_menu_items = items;

  if (r_file)
    fclose(r_file);
}




// -h- lotinfo_row::lotinfo_row()
// lotinfo row class implementation
lotinfo_row::lotinfo_row() :
  lotinfotype (EVX_LotDevice), // persistant data for row lot info type
  contents(NULL),              // persistant string for lot info data
  restore_contents(NULL),      // persistant string for lot info restore data
  user_changed(False)          // flag to indicate the user changed this data
{
}

// -h- lotinfo_row::~lotinfo_row()
// lotinfo_row destructor
lotinfo_row::~lotinfo_row()
{
  if (contents) delete [] contents;
  if (restore_contents ) delete [] restore_contents;
  contents= NULL;
  restore_contents = NULL;
}

// -h- void lotinfo_row::set_contents( const char *, int ) 
// set contents string of a lotinfo row
void lotinfo_row::set_contents( const char *value, int backup ) 
{
  if ( backup > 0 ) // user entered data
    {
      user_changed = True;
    }

  if ( contents)
    {
      delete [] contents;
      contents = NULL;
    }
  if ( value )
    {
      int len = strlen ( value );
      contents = new char[len+1];
      strcpy ( contents, value );
    }
}

// -h- void lotinfo_row::set_restore( const char * ) 
// set the restore value for a lotinfo row
void lotinfo_row::set_restore( const char *value ) 
{
  if ( restore_contents)
    {
      delete [] restore_contents;
      restore_contents = NULL;
    }
  if ( value )
    {
      int len = strlen ( value );
      restore_contents = new char[len+1];
      strcpy ( restore_contents, value );
    }
}

void lotinfo_row::set_systemvalue( EVX_LOTINFO_TYPE value ) { lotinfotype = value; }
EVX_LOTINFO_TYPE lotinfo_row::get_systemvalue_type() { return lotinfotype; }
const char* lotinfo_row::get_systemvalue() { return get_evxli_nice_name(lotinfotype); }
const char* lotinfo_row::get_type() { return get_evxli_type(lotinfotype); }
const char* lotinfo_row::get_contents() { return (const char*) contents; }
const char* lotinfo_row::get_restore() { return (const char*) restore_contents; }

// -h- int lotinfo_row::is_readonly()
// is a lotinfo row read only based on its type string
int lotinfo_row::is_readonly() 
{
  if ( strcmp ( get_type(), "(Read Only)") == 0 )
    return True;
  return False;
}

// -h- void lotinfo_row::clear()
// do a clear on this row.
void lotinfo_row::clear()
{
  set_restore ( get_contents() );
  set_contents ( NULL );
}

// -h- void lotinfo_row::restore()
// do a restore on this row
void lotinfo_row::restore()
{
  set_contents ( get_restore() );  
  set_restore ( NULL );
}


// -h- int lotinfo_row::apply() 
// do apply action, clean up stuff. 
int lotinfo_row::apply() 
{
  int was_changed = changed();
  set_restore (NULL);         // clear restore
  user_changed = False; // clear user change flag
  return was_changed;   // and report back, in case we have to tell the system the new contents.
}

//int lotinfo_row::changed()
// return value to see if user changed the contents.
int lotinfo_row::changed()
{
  return user_changed;
}

// -h- lotinfo_proxy::lotinfo_proxy() 
// lotinfo row container class
lotinfo_proxy::lotinfo_proxy() 
  :
  pointer_base(),
  did_apply(False),
  did_clear(True)
{
}

// -h- lotinfo_proxy::~lotinfo_proxy()
// lotinfo_proxy destructor
lotinfo_proxy::~lotinfo_proxy()
{
  for ( int nn=0; nn<void_ptr_length; nn++ )
    dealloc_node(nn);
}

// -h- lotinfo_row *lotinfo_proxy::alloc_node ()
// allocator for element in the pointer array
lotinfo_row *lotinfo_proxy::alloc_node ()
{
  lotinfo_row *temp = new lotinfo_row;
  return ( temp );
}

// -h- void lotinfo_proxy::dealloc_node ( int )
// deletes an element in the pointer array
void lotinfo_proxy::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      lotinfo_row* temp = ( lotinfo_row*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

// -h- void lotinfo_proxy::set ( int, int, const char * )
// sets an element at the given index
void lotinfo_proxy::set ( int row, int col, const char *string )
{
  if ( row >= 0 && row <void_ptr_length )
    {
      lotinfo_row *rowx = (lotinfo_row*)void_ptr[row];
      if ( rowx )
	{
	  if ( col == -1 ) rowx->set_systemvalue( get_evxli_typename(string) );
	  if ( col ==  1 )
	    {
	      // dont send change of its the same as the current value
	      if ( string )
		{
		  if ( rowx->get_contents() == NULL ) // just assign it, they arent equal
		    rowx->set_contents(string, 1);
		  if ( strcmp ( string, rowx->get_contents()) != 0 ) // not equal, assign it.
		    rowx->set_contents(string, 1);
		}
	      else // check to make sure its not a clear operation
		{
		  if ( rowx->get_contents() != NULL )
		    rowx->set_contents(string, 1);
		}
	    }
	}
    }
}

// -h- const char *lotinfo_proxy::get ( int, int )
// returns string from the list of elements
const char *lotinfo_proxy::get ( int row, int col )
{
  if ( row >= 0 && row <void_ptr_length )
    {
      lotinfo_row *rowx = (lotinfo_row*)void_ptr[row];
      if ( rowx )
	{
	  if ( col == -1 ) return rowx->get_systemvalue();
	  if ( col ==  0 ) return rowx->get_type();
	  if ( col ==  1 ) return rowx->get_contents();
	}
    }
  return NULL;
}
 
// -h- int lotinfo_proxy::num_rows()
// returns number of lotinfo rows/elements
int lotinfo_proxy::num_rows()
{
  return get_last() + 1;
}

// -h- void lotinfo_proxy::add_row ( const char *, const char * )
// creates a row from a lotinfo description
void lotinfo_proxy::add_row ( const char *str1, const char *str2  )
{
  lotinfo_row *rowx = alloc_node();
  if ( rowx )
    {
      rowx->set_systemvalue( get_evxli_typename(str1));
      rowx->set_contents(str2);
      insert_index ( get_non_null(), (void *)rowx );
      calculate_internals();
    }
}
 
// -h- void lotinfo_proxy::change_contents ( EVX_LOTINFO_TYPE, const char * )
// user entered string in the spreadsheet
void lotinfo_proxy::change_contents ( EVX_LOTINFO_TYPE litype, const char *str2 )
{
  int nn = 0;
  lotinfo_row* rowx = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      rowx = ( lotinfo_row*)get_index ( nn );
      if ( rowx )
	if (rowx->get_systemvalue_type() == litype )
	  rowx->set_contents ( str2 );
    }
}

// -h- int lotinfo_proxy::is_row_readonly ( int )
// report if row is tagged read only
int lotinfo_proxy::is_row_readonly ( int row )
{
  if ( row >= 0 && row <void_ptr_length )
    {
      lotinfo_row *rowx = (lotinfo_row*)void_ptr[row];
      if ( rowx )
	return rowx->is_readonly();
    }
  return False;
}

// -h- EVX_LOTINFO_TYPE lotinfo_proxy::row_type ( int row ) 
// row lotinfo type  
EVX_LOTINFO_TYPE lotinfo_proxy::row_type ( int row )
{
  if ( row >= 0 && row <void_ptr_length )
    {
      lotinfo_row *rowx = (lotinfo_row*)void_ptr[row];
      if ( rowx )
	return rowx->get_systemvalue_type();
    }
  return EVX_LotDevice; // failed... no other enum to return on failure.  
}

// -h- int lotinfo_proxy::is_changed () 
// has the user edited this row
int lotinfo_proxy::is_changed ()
{
  int nn;
  lotinfo_row *rowx = NULL;
  for ( nn=0; nn <void_ptr_length; nn++ )
    {
      rowx = (lotinfo_row*)void_ptr[nn];
      if ( rowx )
	if ( rowx->changed() ) return True;
    }
  return False;
}


// -h- int lotinfo_proxy::is_clear()
// has clear been pressed
int lotinfo_proxy::is_clear() 
{
   return did_clear;
}


// -h- void lotinfo_proxy::Zap()
// remove all contents from the cache
void lotinfo_proxy::Zap()
{
  for ( int nn=0; nn<void_ptr_length; nn++ )
    dealloc_node(nn);
  calculate_internals();
 
  did_apply=False;
  did_clear=True;
}

// -h- void lotinfo_proxy::DebugDump() 
// for debugging lotinfo
void lotinfo_proxy::DebugDump()
{
  int nn = 0;
  lotinfo_row* rowx = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      rowx = (lotinfo_row*)get_index ( nn );
      if ( rowx )
	{
  	  fprintf ( stderr, "row[%d] = %s, %s, %s\n",
  		  nn, rowx->get_systemvalue(), rowx->get_type(), rowx->get_contents() );
	}
    }
}

// -h- void lotinfo_proxy::clear_action()
// clear all editable values via buttonbox
void lotinfo_proxy::clear_action()
{
  int nn = 0;
  lotinfo_row* rowx = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      rowx = (lotinfo_row*)get_index ( nn );
      if ( rowx )
	rowx->clear();  
    }
  did_clear = False;
}

// -h- void lotinfo_proxy::restore_action() 
// restore all editable values via buttonbox
void lotinfo_proxy::restore_action()
{
  int nn = 0;
  lotinfo_row* rowx = NULL;
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      rowx = (lotinfo_row*)get_index ( nn );
      if ( rowx )
	rowx->restore();  
    }
  did_clear = True;
}

// -h- void lotinfo_proxy::apply_action() 
// apply all user changed values via buttonbox
void lotinfo_proxy::apply_action()
{
  int nn = 0;
  lotinfo_row* rowx = NULL;
  EVX_LOTINFO_TYPE litype = EVX_LotDevice;
  const char* value = NULL; 
  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      rowx = (lotinfo_row*)get_index ( nn );
      if ( rowx )
	{
	  if ( rowx->apply() ) // update real data structures
	    {
	      litype = rowx->get_systemvalue_type();
	      value = rowx->get_contents();  
	      program->clearStatus();
	      program->setLotInformation(litype, value );
	      
	    }
	}
    }
  did_apply = True;
  did_clear = True;
}

// -h- void lotinfo_proxy::update_action() 
// get fresh values from program object
void lotinfo_proxy::update_action()
{
  int nn = 0;
  lotinfo_row* rowx = NULL;
  const char *system_value = NULL;
  EVX_LOTINFO_TYPE litype = EVX_LotDevice;

  for ( nn=0; nn<void_ptr_length; nn++ )
    {
      rowx = (lotinfo_row*)get_index ( nn );
      if ( rowx )
	{
	  litype = rowx->get_systemvalue_type();
          system_value = program->getLotInformation(litype);
	  rowx->set_contents(system_value);  
	}
    } 
}

// -h- void lotinfo_proxy::create_lot_info_table_from_file (const char * )
// read in config file.
void lotinfo_proxy::create_lot_info_table_from_file (const char *filename )
{
  char buff[MAXPATHLEN+1];
  char LotVariable[MAXPATHLEN+1];
  const char DELIMITERS[] = "\t \n";
  int index = 0;

  FILE *r_file = fopen(filename, "r");
  if (r_file == NULL)
    return;

  char* l;
  while (fgets(buff, MAXPATHLEN, r_file) != NULL)
    {
      strcpy(LotVariable,"");
      char *tok = strtok_r(buff, DELIMITERS, &l);
      if ((tok == NULL) || (tok[0] == '#') || (tok[0] == '!'))
	continue;

      if ((index = is_evxli_typename (tok)) >= 0)
        {
	  strcpy(LotVariable,tok);
	  add_row ( LotVariable, "" ); // add_to_lot_info_table(LotVariable);

          // Create that item in the linked list

	  if ((tok = strtok_r(NULL, DELIMITERS, &l)) == NULL)
	    continue;   // if it is null check for value absent
	  else
	    {
	      //add_to_lot_info_table(LotVariable);
	      //strcpy(type_label, tok);
	    }
        }
    }

  if (r_file)
    fclose(r_file);
}

// -h- lotinfo_frame::lotinfo_frame ( Gcm *, Widget, Widget, Widget, Widget )
// lotinfo spreadsheet class
lotinfo_frame::lotinfo_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) :
  local_object(NULL), 
  menu_control(NULL), 
  vScroll(vsb),
  hScroll(hsb),
  dArea(da),
  cmdline(cmd)
{
  Dimension wi=0, hi=0;
   if ( da )
    {
      XtVaGetValues (da, XmNfontList, &wfontlist, NULL );
      XtVaGetValues( da, XtNwidth, &wi, XtNheight, &hi, NULL );
      local_coord = new iCOORD;
      if (local_coord)
	{
	  local_coord->swid = XtWindow(da);
	  local_coord->setScaling ( 1.0, 1.0 );     // scaling
	  local_coord->setLimits ( 0, 0, 1024, 1024 );  // viewport origin
	  local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
	  local_coord->setViewportExtents ( wi, hi );  // viewport origin
	}
    }
   setBgoPointers ( local_coord, lgcm, None );
   if ( getVsb() )
     {
      XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc) scroll_vert, (XtPointer)this );
      XtAddCallback ( vsb, XmNdragCallback, (XtCallbackProc) scroll_vert, (XtPointer)this );
    }
  if ( getHsb() )
    {
      XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc) scroll_horz,(XtPointer)this );
      XtAddCallback ( hsb, XmNdragCallback, (XtCallbackProc) scroll_horz,(XtPointer)this );
    }
  if (getCmd())
    XtAddCallback ( getCmd(), XmNactivateCallback, (XtCallbackProc) lotinfo_frame::change_text,(XtPointer)this );
  if (da)
    XtAddEventHandler ( da, ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
			| Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
			| LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask, False,
			(XtEventHandler)lotinfo_frame::x_events, (XtPointer)this );
 
  create_lotstate_menu_items_from_file();	// This has to be before init_menus()
  init_menus();
  setAppCols(2);
  setLocalCols(2);
  setAppRows(10);
  setLocalRows(10);
  setHeight ( -1, 27 );
  setWidth ( -1, wi/4 );
  setWidth ( 0, wi/5 );
  setWidth ( 1, wi - getWidth(-1) - getWidth(0) );
  setAppSelect( -2, -2 );
  setMoveDirection ( MOVE_DIR_DOWN );
}

// -h- lotinfo_frame::~lotinfo_frame() 
// destructor, clean up everything
lotinfo_frame::~lotinfo_frame() 
{
  local_object = NULL;
  wfontlist = NULL;
  if (menu_control) delete menu_control; 
  if (local_coord) delete local_coord;
}

// -h- void lotinfo_frame::setWindowExtents ( int, int, int )
// spreadsheet internal method
void lotinfo_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
  if ( window_width > width || window_height > height )
    if ( update_on_shrink )
      if ( dArea && XtWindow(dArea) > 0 )
	draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
  window_width = width;
  window_height = height;
  local_coord->setLimits ( 0, 0, width+200, height+200 );
  local_coord->setViewportExtents ( width, height );
}

// -h- void lotinfo_frame::clearWindow()
// spreadsheet internal method
void lotinfo_frame::clearWindow()
{
  if ( local_coord->getSwid() == 0 ) // window id was not valid on creation!
      local_coord->setSwid ( XtWindow(getDa()) ); // try to re-install.

  if ( dArea && XtWindow(getDa()) > 0 && XtDisplay(getDa()) != NULL )
     XClearWindow ( XtDisplay(getDa()), XtWindow(getDa()) );
}

// -h- bgo_frame* lotinfo_frame::userCreateBgo()
// spreadsheet internal method
bgo_frame* lotinfo_frame::userCreateBgo()
{
  opBgo *return_bgo = new opBgo ( local_coord, local_gcm, wfontlist );
  return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}
  
// -h- void lotinfo_frame::simpleConnect()
// spreadsheet internal method
void lotinfo_frame::simpleConnect()
{
  int arow = -1 , acol = -1, count = 0;  
  for ( count=0; count<cache_length; count++ ) 
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True ) 
	  {
	    arow = bgo_cache[count]->getAppRow();
	    acol = bgo_cache[count]->getAppCol();
	    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, get_editable(arow, acol) );
	    bgo_cache[count]->setName ( (char*)get_object_string(arow, acol, expr_display, 1 ) );
	  }
    }    
}

// -h- void lotinfo_frame::set_object ( lotinfo_proxy * )
// associates a data source with the spreadsheet
void lotinfo_frame::set_object ( lotinfo_proxy *holder )
{
  int rows = 20, cols = 2;
  local_object = holder;
  
  if ( local_object )
    {
      setAppCols( cols );
      setLocalCols( cols );
      rows = local_object->num_rows();
      setAppRows( rows);
      setLocalRows(rows);
    }
  else
    {
      setAppCols(cols);
      setLocalCols(cols);
      setAppRows(rows);
      setLocalRows(rows);
    }

  update(); // suppose to layout the matrix 
  fix_scrollbars(); 
  if ( dArea && XtWindow(dArea) > 0 && XtIsManaged(dArea) )
    draw_list();   
}

// -h- lotinfo_proxy *lotinfo_frame::get_object()
// returns a data source from the spreadsheet
lotinfo_proxy *lotinfo_frame::get_object()
{
   return( local_object );
}

// -h- int lotinfo_frame::get_editable ( int row, int col )
// internal spreadsheet method
int lotinfo_frame::get_editable ( int row, int col )
{
  if ( row ==-1 ) return 8;
  if ( col == 0 && row > -1 ) return 6;  // needed for traversal checks...
  if ( col < 1 || row < -1 ) return 8;  // needed for traversal checks...
  if ( col >= getLocalCols() ) return 6; 
  if ( row >= getLocalRows() ) return 6; 
  if (local_object)
    if ( local_object->is_row_readonly (row) ) return 6;
  return 0;
}

// -h- const char *lotinfo_frame::get_object_string( int, int, int, int )
// internal spreadsheet method
const char *lotinfo_frame::get_object_string( int row, int col, int, int )
{
  if ( row == -1 && col == -1 ) return ("System Variable");
  else if ( row == -1 && col == 0 ) return ("Type");
  else if ( row == -1 && col == 1 ) return ("Contents");
  if ( local_object )
    {
      if ( row >= 0 && row < local_object->num_rows() )
	return local_object->get ( row, col );
    }
  return ( "" );
}

// -h- void lotinfo_frame::set_object_string( int, int, const char *)
// internal spreadsheet method
void lotinfo_frame::set_object_string( int row, int col, const char *str)
{
  if ( local_object == NULL ) return;  // 3-31-95 VG
  
  if ( local_object )
    {
      if ( row >= 0 && row < local_object->num_rows() )
	local_object->set ( row, col, (char*)str);
    }
  update();
}

// -h- void lotinfo_frame::DragCancel()
// internal spreadsheet method
void lotinfo_frame::DragCancel()
{
}

// -h- int lotinfo_frame::DragStart ( int, int, int )
// internal spreadsheet method
int lotinfo_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
{
  bgo_frame *selectedBgo = NULL;
  
  setDropStatus( False );
  selectedBgo = findBgo ( xpos, ypos );
  if ( selectedBgo ) {
    int row = selectedBgo->getAppRow();
    int col = selectedBgo->getAppCol();
    if ( row >= 0 )
      if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE )
	{
	  if ( modifier_key & ControlMask ) {
	    local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor );
	  }
	  else {
	    local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor );
	  }
	  setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
	  setDropStatus( True );
	}
  }
  return ( getDropStatus() );
}

// -h- void lotinfo_frame::DropSiteUpdate ( int, int, int ) 
// user drag and drop 1-6-94 VG
// internal spreadsheet method
void lotinfo_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{
  bgo_frame *selectedBgo = NULL;
  
  if ( getDropStatus() == True ) {
    XUndefineCursor( local_gcm->get_display(), local_coord->swid );
    XFlush( local_gcm->get_display() );
    selectedBgo = findBgo ( xpos, ypos );
    if ( selectedBgo ) {
      int row = selectedBgo->getAppRow();
      int col = selectedBgo->getAppCol();
      int udrag_row = getDragSource(EV_DRAG_ROW);
      int udrag_col = getDragSource(EV_DRAG_COL);

      if ( row == -1 || col == -1 )
	{
	  // set_message_text( helpMessages, "Incorrect destination for drag and drop operation" );
	  setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
	  setDropStatus ( False );
	  return;
	}
      if ( (row == udrag_row) && (col == udrag_col) )  // doh!
	{
	  // set_message_text( helpMessages, NULL );
	  setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
	  setDropStatus ( False );
	  return;
	}
      if ( modifier_key & ControlMask )
	{  // copy
	  set_object_string( row, col, get_object_string(udrag_row, udrag_col, 1,1) );
	}
      else 
	{  // move
	  set_object_string( row, col, get_object_string(udrag_row, udrag_col, 1,1) );
	  set_object_string( udrag_row, udrag_col, "" );
	}
    }
    setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
    setDropStatus ( False );
    update();
    draw_list();
  }
}

// -h- void lotinfo_frame::change_text(Widget text_widget, XtPointer client, XtPointer) 
// command line action
// internal spreadsheet method
void lotinfo_frame::change_text(Widget text_widget, XtPointer client, XtPointer) // command line
{
  lotinfo_frame *frame = ( lotinfo_frame*)client; 
  char *new_data = XmTextFieldGetString(text_widget);
  int row = frame->getSelectRow();
  int col = frame->getSelectCol();

  if ( frame->get_row_type( row ) == EVX_LotLotState ) // must be 1 of 3 exact-ish state values
    {
      if (new_data) // have something
	{
          bool found = false;
          for (int ii = 0; ii < lot_state_menu_items.size(); ++ii) {
            if ( strcasecmp ( new_data, lot_state_menu_items[ii].c_str() ) == 0) {
              frame->set_object_string ( row, col, lot_state_menu_items[ii].c_str() );
              found = true;
              break;
            }
          }
          if (found == false)
            frame->set_object_string ( row, col, new_data );
	}
//      else frame->set_object_string ( row, col, lot_state_menu_items[0].c_str() ); // bad input, set 1st value 
    }
  else if (frame->get_row_type( row ) == EVX_LotLotStatus ) // must be 1 of 3 exact-ish burnin values
    {
      if (new_data)
	{
	  if ( strcasecmp ( new_data, burn_states[1] ) == 0 ) 
	    frame->set_object_string ( row, col, burn_states[1] );
	  else if ( strcasecmp ( new_data, burn_states[2] ) == 0 ) 
	    frame->set_object_string ( row, col, burn_states[2] );
	  else frame->set_object_string ( row, col, burn_states[0] );
	}
      else frame->set_object_string ( row, col, burn_states[0] ); // bad input, set 1st value 
    } 
  else // normal cell, just let the string thru
    {
      frame->set_object_string ( row, col, new_data ); 
    }  
  
  if ( frame->selectNextCell() ) // turn on traverse to next cell down
    {
      if ( row != frame->getSelectRow() )
	row = frame->getSelectRow();
      if ( col != frame->getSelectCol() )
	col = frame->getSelectCol();
      XmTextFieldSetString( text_widget, (char*)frame->get_object_string(row, col, 0, 1) );
    }
  
  frame->update(); // and update the screen
  iCOORD *cx = frame->get_coord(); 
  if (cx)
    if ( cx->swid > 0 )
      frame->draw_list();

  buttons_sensitive();

  if ( new_data ) XtFree (new_data);
}

// -h- int lotinfo_frame::selectNextCell( int do_update ) 
// performs function to move the selected cell 9-9-93 VG
// internal spreadsheet method
int lotinfo_frame::selectNextCell( int do_update ) // performs function to move the selected cell 9-9-93 VG
{
  int move_return = False;
  if ( move_direction != MOVE_DIR_NONE ) // invoke cursor movement if its suppose to be moving
    {
      int new_row = -1;
      int new_col = -1;
      int row = getSelectRow();  // returns select obj row
      int col = getSelectCol();  // returns select obj col
      if ( move_direction == MOVE_DIR_DOWN  ) // move down
	{
	  if ( row+1 == getAppRows() )// if its at the end, wrap it to the 1st row
	    {
	      new_row = 0;
	      if ( get_editable (new_row, col) > 0 ) // read only
		{
		  while ( new_row != getAppRows() ) // scan to the end
		    {
		      if ( get_editable (new_row, col) == 0 ) break; // found editable
		      new_row ++; // inc rows 
		    }
		}
 	    }
	  else 
	    new_row = row+1;
	  
	  // if its read only, skip it too.
	  if ( get_editable (new_row, col) > 0 ) // read only
	    {
	      while ( new_row != getAppRows() ) // scan to the end
		{
		  if ( get_editable (new_row, col) == 0 ) break; // found editable
		  new_row ++; // inc rows 
		}
	    }
	  // else just increment it.
	  
	  new_col = col;
	}
      else if ( move_direction == MOVE_DIR_RIGHT ) // move right
	{  
	  new_row = row;
	  new_col = col+1; 
        }
      else if ( move_direction == MOVE_DIR_LEFT  ) // move left
        {
            new_row = row;
            new_col = col-1; 
        }
      else if ( move_direction == MOVE_DIR_UP ) // move up
        {
	  new_row = row-1;
	  new_col = col; 
        }
      setAppSelect( new_row, new_col );
      move_return = True;
    }

  if ( do_update == True )
    {
      update();
      iCOORD *cx = get_coord(); 
      if ( cx )
	if ( cx->swid > 0 )
	  draw_list();
    }

  return ( move_return ); 
}

// -h- void lotinfo_frame::init_menus() 
// initialize the multimenu for the different columns
void lotinfo_frame::init_menus() // initialize the multimenu for the different columns
{
  if ( getDa() )
    menu_control = new evm_multimenu ( getDa(), 4 );
  if (menu_control)
    {
      menu_control->set_info_pointer( (XtPointer)this);
      menu_control->add_menu( 0, "LotStatus", (XtCallbackProc)menu_state );
      menu_control->add_menu( 1, "LotBurnin", (XtCallbackProc)menu_burn );
      menu_control->add_menu( 2, "General", (XtCallbackProc)menu_ccp );
      for (int ii = 0; ii < lot_state_menu_items.size(); ++ii)
         menu_control->add_menu_entry( 0, XmPUSHBUTTON);
      menu_control->add_menu_entry( 1, XmPUSHBUTTON); // "Pre Burn In"
      menu_control->add_menu_entry( 1, XmPUSHBUTTON); // "Post Burn In"
      menu_control->add_menu_entry( 1, XmPUSHBUTTON); // "Unknown"
      menu_control->add_menu_entry( 2, XmPUSHBUTTON); // Cut
      menu_control->add_menu_entry( 2, XmPUSHBUTTON); // Copy
      menu_control->add_menu_entry( 2, XmPUSHBUTTON); // Paste
    }
}   

// -h- void lotinfo_frame::menu_state ( Widget, XtPointer, XmAnyCallbackStruct * )
// state popup menu callback
void lotinfo_frame::menu_state ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
  lotinfo_frame *frame = (lotinfo_frame*)evm_get_info_pointer ( widget );
  if ( frame )
    {
      int row = frame->getSelectRow();
      int col = frame->getSelectCol();
      if (( number >= 0 ) && ( number < lot_state_menu_items.size() ))
        frame->set_object_string ( row, col, lot_state_menu_items[number].c_str() );
      else frame->set_object_string ( row, col,  lot_state_menu_items[0].c_str() ); 
      XmTextFieldSetString( frame->getCmd(), (char*)frame->get_object_string(row, col, 0, 1) );
      frame->update();
      frame->draw_list();

      buttons_sensitive();
    }
}

// -h- void lotinfo_frame::menu_burn ( Widget, XtPointer, XmAnyCallbackStruct * )
// burnin popup menu callback
void lotinfo_frame::menu_burn ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
  lotinfo_frame *frame = (lotinfo_frame*)evm_get_info_pointer ( widget );
  if ( frame )
    {
      int row = frame->getSelectRow();
      int col = frame->getSelectCol();
      if ( number == 1 ) frame->set_object_string ( row, col, burn_states[1] ); 
      else if ( number == 2 ) frame->set_object_string ( row, col, burn_states[2] ); 
      else frame->set_object_string ( row, col, burn_states[0] ); 
      XmTextFieldSetString( frame->getCmd(), (char*)frame->get_object_string(row, col, 0, 1) );
      frame->update();
      frame->draw_list();
      
      buttons_sensitive();
    }
}

// -h- void lotinfo_frame::menu_ccp ( Widget, XtPointer, XmAnyCallbackStruct * )
// cut/copy/paste popup menu callback
void lotinfo_frame::menu_ccp ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
  intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
  lotinfo_frame *frame = (lotinfo_frame*)evm_get_info_pointer ( widget );
  if ( frame )
    {
      if ( number == 0 ) frame->do_cut();   // x copy buffer
      if ( number == 1 ) frame->do_copy();  // x copy buffer
      if ( number == 2 ) frame->do_paste(); // x copy buffer  
      if ( number != 1 )  // update screen if not a copy
	{
	  frame->update();
	  frame->draw_list();
	}
    }
}

// -h- void lotinfo_frame::x_events ( Widget, XtPointer, XEvent * )
// handle mouse actions in the spreadsheet
void lotinfo_frame::x_events ( Widget widget, XtPointer client, XEvent *event )
{
  static int first_expose = False;
  static Time oldtime;
  lotinfo_frame *frame = (lotinfo_frame *)client; 
  bgo_frame *lastTh = NULL;
  bgo_frame *selectedBgo = NULL;
  int row = -2, col = -2;
  
  switch ( event->type ) 
    {
    case Expose :
      if ( first_expose == False )
        {
	  Dimension width = 0, height = 0;   // window extents
	  XtVaGetValues ( widget, XmNheight, &height, XmNwidth, &width, NULL ); // get info out of widget
	  frame->clearWindow();
	  frame->setWindowExtents ( width, height );
	  frame->update();
	  first_expose = True;
	  frame->fix_scrollbars();
        }
       while ( XCheckWindowEvent( XtDisplay(widget), XtWindow (widget), ExposureMask, event) ) 
	 ;  // compress expose    
       frame->draw_list();
      break;
    case ButtonPress :
      if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
	{
	  lastTh = frame->getSelectedBgo(); // get pointer to last selected BGO
	  if ( lastTh )
	    {
	      lastTh->setSelect(0);
	      lastTh->show();
	    }

	  selectedBgo = frame->findBgo ( event->xbutton.x, event->xbutton.y );
	  if ( selectedBgo )
	    {
	      row = selectedBgo->getAppRow();
	      col = selectedBgo->getAppCol();
	      frame->setAppSelect ( row, col );
	      selectedBgo->setSelect(1);
	      selectedBgo->show();
	      if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) 
		{
		  selectedBgo->setSelect(1);
		  selectedBgo->show(); // sets selected row, col
		  XmTextFieldSetString( frame->getCmd(), (char*)frame->get_object_string ( row, col, 0, 0 ) ); 
		  frame->setAppSelect(row, col);
		  evm_ProcessTraversal ( frame->getCmd(), XmTRAVERSE_CURRENT );		  
 		}
	    }
	  if ( event->xbutton.button == 3 )
	    {
	      row = frame->getSelectRow();
	      col = frame->getSelectCol();
	      evm_multimenu *menu = frame->get_menu();
	      if ( menu ) 
		{
		  if (frame->get_row_type( row ) == EVX_LotLotState && col > 0 )
		    menu->popup_menu ( 0, (XButtonPressedEvent*)event );
		  else if (frame->get_row_type( row ) == EVX_LotLotStatus && col > 0 )
		    menu->popup_menu ( 1, (XButtonPressedEvent*)event );
		  else if ( frame->get_editable(row,col) == 0 )
		    menu->popup_menu ( 2, (XButtonPressedEvent*)event );
		  else menu->popup_menu ( -1, (XButtonPressedEvent*)event );
		}
	    }
	}
      if ( event->xbutton.button == 2 ) 
	{
	  int dnd = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	  if ( dnd == False ) // cant drag anything, lets try resizing it !
	    {
	      XRectangle Rc[1];
	      Rc[0].x = Rc[0].y = 0;
	      Rc[0].width = Rc[0].height = 32000;
	      Gcm *gcmx = frame->get_gcm();
	      XSetClipRectangles( gcmx->get_display(), (GC)gcmx->get_GC(5), 0, 0, Rc, 1, Unsorted );
	      frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	    }
	}
       oldtime = event->xbutton.time;
      break;

    case ConfigureNotify :
      {
	frame->setWindowExtents( event->xconfigure.width, event->xconfigure.height);
	frame->update();
	frame->fix_scrollbars();
      }
      break;

    case LeaveNotify :
      frame->DragCancel();
      frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      break;

    case ButtonRelease:
      if ( event->xbutton.button == 2  )
	{
	  frame->DropSiteUpdate( event->xbutton.x, event->xbutton.y, event->xbutton.state );
	  frame->stopDragArea( event->xbutton.x, event->xbutton.y );
	}
      break;
    case MotionNotify:
      if ( event->xmotion.state & Button2Mask )
	frame->motionDragArea( event->xmotion.x, event->xmotion.y );
      break;
    }  
}

// -h- void lotinfo_frame::do_cut()
// internal spreadsheet method
void lotinfo_frame::do_cut()
{
  do_copy();
  bgo_frame *selectedBgo = getSelectedBgo();
  if ( selectedBgo ) // something is there TO cut....
    {
      int our_row = getSelectRow();
      int our_col = getSelectCol();
      set_object_string( our_row, our_col, NULL );
      if (getCmd())
        XmTextFieldSetString( getCmd(), (char*) get_object_string( our_row, our_col, 0, 1) );
    }
}

// -h- void lotinfo_frame::do_copy()
// internal spreadsheet method
void lotinfo_frame::do_copy()
{
  long xcopy_number = 0;
  XmString xs = NULL;
  char *text = NULL;
  int our_row = -1, our_col = -1;
 
  bgo_frame *selectedBgo = getSelectedBgo();
  if ( selectedBgo ) // something is there TO cut....
    {
      our_row = getSelectRow();
      our_col = getSelectCol();

      if ( (our_row < 0 && our_col < 0 )) // stupid labels
      {
        XBell( XtDisplay(getDa()), 50);
        return;
      }
 
      text = (char*)get_object_string( our_row, our_col, 0/*ev_ShowExpr*/, 1);
 
      if ( text )
        {
          xs=XmStringCreateSimple(const_cast<char*>("enVision"));
          int stat = XmClipboardStartCopy( XtDisplay( getDa()), XtWindow(getDa() ),
                                           xs, XtLastTimestampProcessed(XtDisplay(getDa())),
                                           getDa(), NULL,  &xcopy_number );
          XmStringFree(xs); xs = NULL;
          if (stat != ClipboardSuccess)
            {
              XBell( XtDisplay(getDa()), 50);
              return;
            }

          if ( XmClipboardCopy( XtDisplay( getDa()), XtWindow(getDa()),
                                xcopy_number, const_cast<char*>("STRING"), text, 
				strlen(text), 0, NULL) != ClipboardSuccess )
            {
              XBell( XtDisplay(getDa() ), 50);
              return; // we failed, genius
            }

          XmClipboardEndCopy(XtDisplay( getDa()), XtWindow( getDa()), xcopy_number );
        }
    }
}

// -h- void lotinfo_frame::do_paste()
// internal spreadsheet method
void lotinfo_frame::do_paste()
{
  int our_row = -1, our_col = -1;
  unsigned long length, retLength;
  long id = 0;
  char *string = NULL;
  bgo_frame *selectedBgo = getSelectedBgo();
  if ( selectedBgo ) // somewhere TO paste
    {
      our_row = getSelectRow();
      our_col = getSelectCol();

      if ( our_row < 0 && our_col < 0)  // stupid labels
      {
        XBell( XtDisplay(getDa()), 50);
        return;
      }

      if (XmClipboardInquireLength(XtDisplay(getDa()), XtWindow(getDa()), const_cast<char*>("STRING"),
                                   &length) == ClipboardSuccess && length == 0) return;
      string = new char[length+1];
      if (XmClipboardRetrieve(XtDisplay(getDa()), XtWindow(getDa()),
                              const_cast<char*>("STRING"), string, length, &retLength, &id ) != ClipboardSuccess ||
          retLength == 0)
        {
          delete [] string;
          string = NULL;
          XBell( XtDisplay(getDa()), 50);
          return;
        }

      string[retLength] = '\0';
      set_object_string( our_row, our_col, string ); // tell the datasource
      if (getCmd())
        XmTextFieldSetString( getCmd(), const_cast<char*>(get_object_string( our_row, our_col, 0, 1)) );
      delete [] string;
      string = NULL;
    }
}

// -h- void lotinfo_frame::scroll_horz ( Widget, XtPointer, XmScrollBarCallbackStruct * )
// internal spreadsheet method
void lotinfo_frame::scroll_horz ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    lotinfo_frame *frame = (lotinfo_frame *)client; 
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollCol( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
}

// -h- void lotinfo_frame::scroll_vert ( Widget, XtPointer, XmScrollBarCallbackStruct * )
// internal spreadsheet method
void lotinfo_frame::scroll_vert ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    lotinfo_frame *frame = (lotinfo_frame *)client; 
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollRow( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
}

// -h- EVX_LOTINFO_TYPE lotinfo_frame::get_row_type ( int)  
// returns type of lotinfo row
EVX_LOTINFO_TYPE lotinfo_frame::get_row_type ( int row )  
{
  if ( local_object )
    return local_object->row_type (row);   
  return EVX_LotDevice; // failed... no other enum to return on failure.  
}

// -h- int lotinfo_frame::has_change()
// has the user changed any data?
int lotinfo_frame::has_change()
{
  if ( local_object )
    return local_object->is_changed();   
  return False;
}


// -h- int lotinfo_frame::has_clear()  
// has the user cleared
int lotinfo_frame::has_clear()  
{
  if ( local_object )
    return local_object->is_clear();   
  return False;
}

// -h- void lotinfo_frame::create_lot_info_table_from_file (const char * )
// read in config file.
void lotinfo_frame::create_lot_info_table_from_file (const char *filename )
{
  if ( local_object )
    {
      local_object->Zap();
      local_object->create_lot_info_table_from_file(filename);
      setAppRows( local_object->num_rows() );
      setLocalRows(local_object->num_rows() );
      update(); // suppose to layout the matrix 
      fix_scrollbars();
      if ( dArea && XtWindow(dArea) > 0 && XtIsManaged(dArea) )
	draw_list();   
    }
}
  

// -h- void lotinfo_frame::change_lotinfo ( EVX_LOTINFO_TYPE, const char * )
// user changes data
void lotinfo_frame::change_lotinfo ( EVX_LOTINFO_TYPE litype, const char *str )
{
  if ( local_object )
    local_object->change_contents ( litype, str );
}


// -h- void lotinfo_frame::update_lotinfo()  
// get new values from program object
void lotinfo_frame::update_lotinfo() 
{
  if ( local_object )
    local_object->update_action();
}

// -h- void lotinfo_frame::map_callback ( Widget, XtPointer, XtPointer )
// lotifo dialog box is shown
void lotinfo_frame::map_callback ( Widget, XtPointer client_data, XtPointer )
{
  lotinfo_frame *frame = (lotinfo_frame *)client_data;
  if (frame)
    {
      lotinfo_proxy *local_obj = frame->get_object(); // container object access
      if ( local_obj ) // is it created yet and valid ?
	local_obj->update_action(); // get new values from system
      frame->update(); // make the new values displayable
    }
}

// -h- void lotinfo_frame::fix_scrollbars()
// match scrollbars to number of lotinfo items
void lotinfo_frame::fix_scrollbars()
{
  int slider_size = getCreatedRows()-2;
  int page_size = getCreatedRows()-2;
  
  if (slider_size < 1) slider_size = 1;
  if (page_size < 1) page_size = 1;

  if (getVsb())
    x_configure_scrollbar ( getVsb(), getLocalRows(),
			    slider_size, // slider size of the scrollbar
			    1, // step size ( arrow clicked size )
			    page_size ); // page increment size of scrollbar
  if (getHsb())
    x_configure_scrollbar ( getHsb(), 3, // maximum value of the scrollbar
			    1, // slider size of the scrollbar
			    1, // step size ( arrow clicked size )
			    1 ); // page increment size of scrollbar
}

extern void update_front_panel_lot_info();

// -h- static void lot_info_callback(Widget, XtPointer, XtPointer )
// press one of the bottom buttons in the lotinfo dialogbox
static void lot_info_callback(Widget, XtPointer cd, XtPointer call_data)
{
  XmAnyCallbackStruct *cbs = (XmAnyCallbackStruct *)call_data;
  intptr_t button = reinterpret_cast<intptr_t>(cd); // 32_to_64_porting
  if (fli) 
    {
      if ( button == LotInfoOK  )
	{
	  fli->apply_action();
      update_front_panel_lot_info();
	  XtUnmanageChild(lot_info_form);
	}
      if ( button == LotInfoApply ) 
      {
          fli->apply_action();
          update_front_panel_lot_info();
      }
      if ( button == LotInfoClear ) fli->clear_action();
      if ( button == LotInfoRestore ) fli->restore_action();
      
      if (internal_frame1)
	{
	  internal_frame1->update();
	  internal_frame1->draw_list();
	}
    }
  if ( button == LotInfoDismiss ) XtUnmanageChild(lot_info_form);
  if ( button == LotInfoHelp )
    {
      char help_file[MAXPATHLEN];
      strcpy (help_file,
	      ltx_transform_path("/ltx/help/optool/optool_lot_info.hlp"));
      ShowHelpFile(lot_info_form, help_file, cbs->event);
    }
  
  buttons_sensitive();
  
  // if still managed, put focus back on the spreadsheet, sheesh.
  if ( XtIsManaged (lot_info_form) && internal_frame1 )
    evm_ProcessTraversal ( internal_frame1->getCmd() , XmTRAVERSE_CURRENT );          
}

// -h- static void make_lot_info_box()
// create lotinfo dialog box
static void make_lot_info_box()
{
  if ( lot_info_form == NULL )
    {
      fli = new lotinfo_proxy;
      
      lot_info_form = CreateDialogShell(uic_widget, uic_callback_struct->event,
                                      "EditLotInfo");
      
      XtVaSetValues(lot_info_form,
		    XmNmarginWidth, 3,
		    XmNmarginHeight, 10,
		    XmNwidth, 700,
		    NULL);
      
      ButtonBox* b_box = new ButtonBox(lot_info_form);
      XtVaSetValues( b_box->wBox, XmNbottomAttachment, XmATTACH_FORM, NULL );
      
      Widget sep = XtVaCreateManagedWidget("separator",
					   xmSeparatorGadgetClass, lot_info_form,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNrightAttachment, XmATTACH_FORM,
					   XmNbottomAttachment, XmATTACH_WIDGET,
					   XmNbottomWidget, b_box->wBox, 
					   XmNbottomOffset, 10,
					   NULL);
      // make the sheet area...
      Widget icl = XtVaCreateManagedWidget("icommandLine", 
					   xmTextFieldWidgetClass, lot_info_form,
					   XmNtopAttachment, XmATTACH_FORM,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNrightAttachment, XmATTACH_FORM,
					   XmNtopOffset, 5,
					   XmNleftOffset, 5,
					   NULL);
      
      Widget isw = XtVaCreateManagedWidget("iWindow",
					   xmScrolledWindowWidgetClass,
					   lot_info_form,
					   XmNscrollingPolicy, XmAPPLICATION_DEFINED,
					   XmNscrollBarDisplayPolicy, XmSTATIC,
					   XmNvisualPolicy,  XmVARIABLE,
					   XmNtopWidget, icl,
					   XmNtopAttachment, XmATTACH_WIDGET,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNrightAttachment, XmATTACH_FORM,
					   XmNbottomAttachment, XmATTACH_WIDGET,
					   XmNbottomWidget, sep, 
					   XmNtopOffset, 5,
					   XmNbottomOffset, 5,
					   XmNleftOffset, 5,
					   XmNrightOffset, 5,
					   XmNshadowThickness, 2,
					   NULL);
      
      Widget ivs = XtVaCreateManagedWidget("ivScrollbar",
					   xmScrollBarWidgetClass, isw,
					   XmNorientation, XmVERTICAL,
					   NULL);
      
      Widget ihs = XtVaCreateManagedWidget("ihScrollbar",
					   xmScrollBarWidgetClass, isw,
					   XmNorientation, XmHORIZONTAL,
					   NULL);
      
      Widget ida = XtVaCreateManagedWidget("iDrawingArea",
					   xmDrawnButtonWidgetClass, isw,
					   XmNmarginHeight, 0,
					   XmNmarginWidth, 0,
					   XmNshadowThickness, 0,
					   XmNwidth, 840,
					   XmNheight, 400,
					   NULL);

      if ( gcm == NULL )
	create_support_objects( lot_info_form );

      internal_frame1 = new lotinfo_frame ( gcm, ida, ivs, ihs, icl );
      internal_frame1->set_object(fli);
      internal_frame1->update();

      b_box->addButton("Ok", NULL, lot_info_callback, (XtPointer) LotInfoOK);
      b_box->addButton("Apply", NULL, lot_info_callback, (XtPointer) LotInfoApply);
      b_box->addButton("Clear", NULL, lot_info_callback, (XtPointer) LotInfoClear);
      b_box->addButton("Restore", NULL, lot_info_callback, (XtPointer) LotInfoRestore);
      b_box->addButton("Help", NULL, lot_info_callback, (XtPointer) LotInfoHelp);
      b_box->addButton("Dismiss", NULL, lot_info_callback, (XtPointer) LotInfoDismiss);
      XtVaSetValues(lot_info_form, XmNdefaultButton, b_box->defaultButton, NULL);
      
      XtVaSetValues( lot_info_form, XmNdefaultButton, icl, NULL); // so return makes the spreadsheet work

      XtAddCallback( lot_info_form, XmNmapCallback,
		     (XtCallbackProc)lotinfo_frame::map_callback,
		     (XtPointer)internal_frame1 );

      ok_button = b_box->children[0];
      apply_button = b_box->children[1];
      clear_button = b_box->children[2];
      restore_button = b_box->children[3];
      
      init_lot_info_table(); 
      buttons_sensitive();
    }
}

// -h- static void buttons_sensitive()
// determine button shading based on conditions
static void buttons_sensitive()
{
  Boolean ok = False;
  Boolean clear = False;
  //  Boolean restore = False;
  
  // this function is called inside a loop using iterator already; so backup iterator first
  // more details in ll.hxx. - duan
  if ( internal_frame1 )
    {
      if (!ok && internal_frame1->has_change() )  
	ok = True;
      if (!clear && internal_frame1->has_clear() )
	clear = True;
    }
  if (ok_button)  XtSetSensitive(ok_button, ok);
  if (apply_button ) XtSetSensitive(apply_button, ok);
  if (clear_button ) XtSetSensitive(clear_button, clear);
  if (restore_button ) XtSetSensitive(restore_button, !clear);
}


// -h- void show_lot_info_box() 
// spawn or remap lotinfo dialog box
void show_lot_info_box() 
{
  if (!lot_info_form)
    make_lot_info_box();
  else if (raise_if_managed(lot_info_form))
    return;
  update_lot_info_status();
  
  XtManageChild(lot_info_form);
}

// -h- void init_lot_info_table()
// init dialog box, read in lotinfos to view
void init_lot_info_table()
{
  STS sts;
  TEXT configFile[255];
  strcpy(configFile,"");
  sts.clear();
  uicFile("lot_info.cfg",configFile,sts);   //  Get lot_info.cfg file name
  if (!sts.ok())
    fprintf(stderr,"Error <%s>\n",configFile);
  PrintTimeMessage ("%s: Lot Info Configuration file name is : %s\n",
		    application_name, configFile);
  if ( internal_frame1 )
    {
      internal_frame1->create_lot_info_table_from_file ( configFile );
    }
}

// -h- void update_lot_info_status()
// doing something to the front panel in optool???
void update_lot_info_status()
{
  if ( internal_frame1 )
    {
      internal_frame1->update_lotinfo(); // get new values from program object  
      internal_frame1->update(); // and show them
      if (lot_info_form && XtIsManaged(lot_info_form) )
	internal_frame1->draw_list();
    }
}

// -h- void update_lot_info_status(EVX_LOTINFO_TYPE litype, const char *str )
// doing something to the front panel in optool???
void update_lot_info_status(EVX_LOTINFO_TYPE litype, const char *str )
{
  if ( internal_frame1 )
    {
      internal_frame1->change_lotinfo( litype, str );
      internal_frame1->update(); // and show them
      if (lot_info_form && XtIsManaged(lot_info_form) )
	internal_frame1->draw_list();
    }
}

// -h- void update_lot_device() 
// doing something (copy lotino value) to the front panel in optool???
// this was commented out in the previous implementation.
void update_lot_device() 
{
 if (program->isProgramLoaded())
   {
     const char *value = program->getExpression("TestProgData.Device", EVX_SHOW_VALUE);
     uic->setStatusArea("DeviceNumber", value ? value : "");        
   }
}

