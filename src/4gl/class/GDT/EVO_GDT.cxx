///////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Val  Greene (val)
// Module:      EVO_GDT.cxx
// Created:     Thursday March 30, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              03/30/06       Initial implementation, val_PMOS_107227
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#ifndef EVO_GDT_HXX
#include <EVO_GDT.hxx>
#endif
#ifndef GHOST_EXEC_HXX
#include <GhostExec.hxx>
#endif
#ifndef PIN_GROUP_ID_HXX
#endif
#ifndef DEVICE_HXX
#include <Device.hxx>
#endif

#include <mtplib/mtp_client.hxx>
#ifdef UNUSED_CADENCE
#include <mtplib/led_client.hxx>
#endif // UNUSED_CADENCE
#include <etic/EVe_Sites.hxx>

#include <etic/EVe_Utilities.hxx>  // 123169 for adapterboard changes
#include <stdlib.h>
#include <string.h>
#include <dev/UTLDriver.h>
#include <utl_PinML.h>

using namespace std;

// CONSTANT DECLARATION ********************************************************

#define TOOL_DIAGRAM_CHANGE     66
#define TOOL_PINGROUP_CHANGE    67
#define TOOL_INSTRUMENTS_CHANGE 68
#define TOOL_EXECUTE_CHANGE     69
#define TOOL_FREEZE_CHANGE      70   // 123169

#define UNFROZEN_GDT 0 // 123169
#define FROZEN_GDT   1

#define FREEZ_STR1 "The GDT is read only, the adapterboard is invalid (press Start)."  // 123169
#define FREEZ_STR2 "The GDT is read only, the adapterboard has changed (press Start)."
#define FREEZ_STR3 "The GDT is read only (press Start)."
#define FREEZ_STR4 "Resynchronized GDT pins to the adapterboard."
#define FREEZ_STR5 "The GDT is read only, the adapterboard has unresolved pins (press Start)."
const char *ExecCommandStrings[] = {  "EXEC_NONE",
				      "PROPERTY_TO_APPLY", 
				      "APPLY_TO_PROPERTY",
				      "PROPERTY_TO_STORED", 
				      "STORED_TO_PROPERTY",
				      "DO_OPERATION",
				      "DO_LINK",
				      "CHECK_PROPERTY",
				      "INITIALIZE",
				      "DISCOVERY",
				      "PRE_EXECUTE",
				      "POST_EXECUTE",
				      "GDT_EXEC_VERIFY_PINS" 
                                    };

const char * GdtSiteStatusStr[] =
{
  "Dont Care",   ///< GDT_SITE_XCARE - site information is not relevant   
  "Good",        ///< GDT_SITE_GOOD - site may be used
  "Deselected",  ///< GDT_SITE_DESELECTED - site has been deselected, do not use
  "Deactivated", ///< GDT_SITE_DEACTIVATED - site has been deactivated, do not use
  "Unloaded",    ///< GDT_SITE_UNLOADED - site has been unloaded, do not use
  "Other"        ///< GDT_SITE_OTHER - site references alien instrument, or non-handled situation, do not use
};

const char *GdtInitStatusStr[] =
{
  "Constructed",  
  "INITPASS",
  "INITFAIL"
};


// CLASS DECLARATION ***********************************************************
 
const char* GdtExecCommandName ( GDT_EXEC_COMMAND gec)
{
  return ExecCommandStrings[gec];
}

#if defined(PHASE_EXEC_LIB)
typedef void (*EXTM_READ_WRITE) (char *);
typedef void (*EXTM_FUNC) (EXTM_READ_WRITE func); /* 111930 add error routing to gdt */
gui_error_router *error_router;   // error blue wire
void* oemlib_handle; // if x series, a handle to oemlib_g
EXTM_FUNC x_error_router;  // function pointer to extract from oemlib
#endif // defined(PHASE_EXEC_LIB)


#if defined(PHASE_EXEC_LIB) 

//------------------------------------------------------------------------------
// Alternate error handler for GDT calls
//    This function will route error output to the GDT Tool
EVO_GDT *currGDTObject = NULL;
void GDTErrorHandler()
{ // This should only be run when we are processing GDT commands
   UTL_ErrorTrace trace( "GDTErrorHandler()" );

   UTL_ErrorLog* log = UTL_ErrorLog::instance();
   if( log == NULL ) return;

      UTL_ErrorInfoBase* err;
      while ((err = log->GetError( 0 )) != NULL)
      {
         if (currGDTObject)
            currGDTObject->AppendErrorString ( err->GetDisplayMessage() );
         log->DeleteError( 0 );
      }
}

extern "C" void gdt_to_tr_error(char * buf) // function to jam into cx_write_to_tester
{
  TR_DEBUG1( GDT, BIT_13, 0,  "gdt_to_tr_error(%s)", buf?buf:"<null string>" );

  tr_error_handler (ERR_ADVISORY, CADENCE, ERR_TR, "ERROR_1_STR", 0,
					__FILE__, __LINE__, buf );
}
 

/** install router function into cx_write_to_tester, to 
    make the TraceDriver calls be routed into tr_error_handler,
    which will be already redirecting errors into the 
    registered gdt object
*/
GDTErrorRouter::GDTErrorRouter( EVO_GDT *obj ) : gui_error_router(), objptr(obj)
{
   TR_DEBUG2( GDT, BIT_1, 0,  "GDTErrorRouter(0x%X) constructor x_error_router = 0x%x", obj, x_error_router );
  if (x_error_router)
    (x_error_router) ( (EXTM_READ_WRITE)gdt_to_tr_error);
  TR_DEBUG0( GDT, BIT_1, 0, "GDTErrorRouter SetExtmErrorRouting ( TRUE ); " ); 
} 

/** the destructor turns off the TraceDriver error spigot. */
GDTErrorRouter::~GDTErrorRouter() 
{
  objptr = NULL; 
  if (x_error_router)
    (x_error_router) (NULL);  
  TR_DEBUG0( GDT, BIT_1, 0,  "GDTErrorRouter SetExtmErrorRouting (FALSE); " );
}

int GDTErrorRouter::can_route (enum Severity, const char *, enum err_type, int )
{
  return 0;
}

void GDTErrorRouter::push_error ( const char *str )
{
  TR_DEBUG2( GDT, BIT_1, 0, "GDTErrorRouter::push_error (%s) obj= 0x%X",
	     EV_NS(str), objptr );
  if (objptr)
    objptr->AppendErrorString ( str );
}

int GDTErrorRouter::active()
{
  return (objptr != NULL); 
}

#endif // defined(PHASE_EXEC_LIB) 


// ####### #     # #######          #####  ######  #######
// #       #     # #     #         #     # #     #    #
// #       #     # #     #         #       #     #    #
// #####   #     # #     #         #  #### #     #    #
// #        #   #  #     #         #     # #     #    #
// #         # #   #     #         #     # #     #    #
// #######    #    ####### #######  #####  ######     #

EVO_GDT::EVO_GDT( void ) 
  : BaseSymbol( EV_GDT ),
    m_instruments (BASE_SYMBOL_SHMINFO), 
    m_diagram_core(0),
    m_diagram_pin(0),
    m_exec_command(GDT_EXEC_INITIALIZE),
    m_exec_arg1(0),
    m_exec_arg2(0),
    m_string_arg (),
    m_pingroup(),
    m_instrument_names(),
    m_doneflag(FALSE),
    m_string_errors (BASE_SHARED_SHMINFO),
    m_error_service_status (0),
    m_site_overlay_mode(TRUE),
    m_master_site(-1),
    m_exec_site(0),
    m_adapterboard_name(),
    m_freeze(0),
    m_control_number(3),  // 127039
    m_pingroupTypes (BASE_SHARED_SHMINFO),
    m_pingroupRows (BASE_SHARED_SHMINFO)
{
  TR_DEBUG0( GDT, BIT_1, 0,  "EVO_GDT constructor" );
  EVO_PinGroupExpr *group = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr ((BaseSymbol *)this,(const char*) __FILE__, __LINE__ );
  m_pingroup = EVO_PinGroupExprPtr (group); 
  if (EV_CURTP->GetActiveLoadboard() ) //123169 establish LB context
    {
      SetAdapterboard (EV_CURTP->GetActiveLoadboard()->GetName() );
    }
  SetControlNumber ( 3 );  //127039 the default setting 3 signifigant digits
  TR_DEBUG2( GDT, BIT_1, 0, "EVO_GDT constructor()1 id = %s with %d instruments", Id(), NumGdt() );
} 

//------------------------------------------------------------------------------
EVO_GDT::EVO_GDT( const char* the_name )
  : BaseSymbol( the_name, EV_GDT ), 
    m_instruments (BASE_SYMBOL_SHMINFO), 
    m_diagram_core(0),
    m_diagram_pin(0),
    m_exec_command(GDT_EXEC_INITIALIZE),
    m_exec_arg1(0),
    m_exec_arg2(0),
    m_string_arg (),
    m_pingroup(),
    m_instrument_names(),
    m_doneflag(FALSE),
    m_string_errors (BASE_SHARED_SHMINFO),
    m_error_service_status (0),
    m_site_overlay_mode(TRUE),
    m_master_site(-1),
    m_exec_site(0),
    m_adapterboard_name(),
    m_freeze(0),
    m_control_number(3),  // 127039
    m_pingroupTypes (BASE_SHARED_SHMINFO),
    m_pingroupRows (BASE_SHARED_SHMINFO)
{
  TR_DEBUG1( GDT, BIT_1, 0, "EVO_GDT constructor(%s)", EV_NS(the_name) );
  EVO_PinGroupExpr *group = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr ((BaseSymbol *)this,(const char*) __FILE__, __LINE__ );
  m_pingroup = EVO_PinGroupExprPtr (group);

  if (EV_CURTP->GetActiveLoadboard() ) //123169 establish LB context
    {
      SetAdapterboard (EV_CURTP->GetActiveLoadboard()->GetName() );
    }
  SetControlNumber ( 3 );  //127039 the default setting 

  TR_DEBUG2( GDT, BIT_1, 0, "EVO_GDT constructor()2  id = %s, %d instruments", Id(), NumGdt() );
} 

//------------------------------------------------------------------------------
EVO_GDT::~EVO_GDT()
{
  TR_DEBUG2( GDT, BIT_1, 0, "EVO_GDT destructor() id = %s, %d instruments", Id(), NumGdt() );
  // dump the Instruments array
  EV_GDTCore *gdtx = NULL; 
  int nn=0, nmax = NumGdt();
  for ( nn=0; nn<nmax; nn++ )
    {
      delete m_instruments[nn].dref();
      m_instruments[nn].SetNull(); 
    }

  EVO_PinGroupExpr *group = m_pingroup.dref ();
  if ( group ) 
    delete group;

  m_pingroup.SetNull(); 

  if ( m_adapterboard_name.dref ()) 
     m_adapterboard_name.free();

  if (m_instrument_names.dref ()) 
    m_instrument_names.free();

  if (m_string_arg.dref ()) 
    m_string_arg.free();
 
 int ii=0;
  for (ii = 0; ii < m_string_errors.GetSize(); ii++)
    if (!m_string_errors[ii].IsNull()) 
      m_string_errors[ii].free();

    for (ii = 0; ii <= m_pingroupTypes.LargestDefined(); ii++)
    {
        if (!m_pingroupTypes[ii].IsNull())
            m_pingroupTypes[ii].free();
        if (!m_pingroupRows[ii].IsNull())
             m_pingroupRows[ii].free();
    }
    m_pingroupTypes.Zap();
    m_pingroupRows.Zap();
} 

//------------------------------------------------------------------------------
// PURPOSE: If the_obj is being removed/overlay, need to modify the member data
void EVO_GDT::SetAncChange__vtl( BaseStatusObj*    the_obj,
                                 const EVO_Status& the_status,
                                 EVO_StatusData*   the_data  )
{
  TR_DEBUG3( GDT, BIT_1, 0,
	     "Entering EVO_GDT::SetAncChange__vtl( "
	     "the_object<0x%08x>, the_status<%s>, the_data<0x%08x> )\n",
	     the_obj, EV_NS(the_status.Print()), the_data );
  
  if(( the_status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
      ( the_status.IsChangeBitSet( EVO_Status::ChangedSubObj )))
   {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = ( const BaseSymbol* )the_obj;
      //const BaseSymbol* newobj = NULL;
      if( the_data && ( the_data->GetType() == EVO_StatusData::SubObjChange ))
      {
         EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )the_data;
         oldobj = data->GetOldSymbol();
         //newobj = data->GetNewSymbol();
      }

      bool found = false;
      ev_type atype = ( oldobj ? oldobj->GetType() : EV_NOTHING );
      if( atype == EV_NULL_SYMBOL )
         atype = (( EVO_NullSymbol* )oldobj )->GetOldType();
      // Here, implement your member data changes

   } // if overlay or remove

   TR_DEBUG3( GDT, BIT_1, 0,
              "Exiting EVO_GDT::SetAncChange__vtl( "
              "the_object<0x%08x>, the_status<%s>, the_data<0x%08x> )\n",
              the_obj, EV_NS(the_status.Print()), the_data );
} 

//------------------------------------------------------------------------------
void EVO_GDT::DebugDump__vtl( FILE*        the_file,
                              unsigned int the_i,
                              const char*  ) const
{
   fprintf( the_file, "%sDebugDump of %s, %s \n",
            EV_NS( Indent( the_i )),
            EV_NS( ev_GetTypeStr( GetType() )),
            EV_NS( GetName() ) );

   BaseSymbol::DebugDump__vtl( the_file, the_i + 1 );

   EVO_GDT *myGDT = (EVO_GDT *)this; // get non-const EVO_GDT* otherwise
   // it will discard all the args passed into the table methods.

   if ( m_adapterboard_name.dref() )
     {
       fprintf( the_file, "%s Adapterboard name = %s\n",
		EV_NS(Indent(the_i)), EV_NS( (const char*)m_adapterboard_name) );     
     }
   fprintf( the_file, "%s freeze = %d\n",
		EV_NS(Indent(the_i)), m_freeze ); 
    
   fprintf( the_file, "%s format control number = %d\n",
	    EV_NS(Indent(the_i)), m_control_number );     
 
   EVO_PinGroupExpr *group = m_pingroup.dref ();
   if (group)
     {
       fprintf( the_file, "%s pingroup = %s\n",
		EV_NS(Indent(the_i)), EV_NS(group ->GetString() ) );     
     }
   if ( m_instrument_names.dref() )
     {
       fprintf( the_file, "%s instruments = %s\n",
		EV_NS(Indent(the_i)), EV_NS( (const char*)m_instrument_names ) );     
     }
   
   fprintf( the_file, "%s diagram core = %d, diagram pin = %d\n",
	    EV_NS(Indent(the_i)), get_diagram_core(), get_diagram_pin());
   
   fprintf( the_file, "%s execute command = %d %s\n",
	    EV_NS(Indent(the_i)), m_exec_command,
	    EV_NS( GdtExecCommandName(m_exec_command)) );
   fprintf( the_file, "%s execute arg = %d\n",
	    EV_NS(Indent(the_i)), m_exec_arg1 );
   fprintf( the_file, "%s execute gdt = %d\n",
	    EV_NS(Indent(the_i)), m_exec_arg2 );
   fprintf( the_file, "%s execute site = %d\n",
	    EV_NS(Indent(the_i)), m_exec_site );

   fprintf( the_file, "%s is done = %s\n",
	    EV_NS(Indent(the_i)), IsDone() ? "TRUE":"FALSE" );

   fprintf( the_file, "%s  Site Overlay Mode = %s\n",
	    EV_NS(Indent(the_i)), GetSiteOverlay()? "TRUE":"FALSE" );

   fprintf( the_file, "%s Site Master  = %d\n",
	    EV_NS(Indent(the_i)), GetSiteMaster() );


   int nn = 0; 
   fprintf( the_file, "%s EV_GDTCores: %d\n",
	    EV_NS(Indent(the_i)), myGDT->NumGdt() );  

   const EV_GDTCore *corex = NULL;
   for ( nn = 0; nn< myGDT->NumGdt(); nn++ )
     {
       corex = GetGDT (nn);
       fprintf( the_file, "%sEV_GDTCore[%d] = %p\n",
		EV_NS(Indent(the_i)), nn, corex );  
       if (corex ) 
	 corex->DebugDump( the_file, the_i + 1, "GDT" );
     }
   

#if defined(PHASE_EXEC_LIB)

   EVD_GdtManager &gdtManager(EVD_GdtManager::Reference());
   bool isEmpty(gdtManager.empty());
   fprintf( the_file, "%s EVD_GDTInstrTable array %s \n",
			EV_NS(Indent(the_i)), (isEmpty?"is empty":""));

   if (!isEmpty) {
	   const std::vector<int> gdtIds(gdtManager.getGdtIds());
       for(std::vector<int>::const_iterator itr(gdtIds.begin()); itr != gdtIds.end();  ++itr)
		   fprintf( the_file, "%sGlobalInstruments[%d] = %s %p\n",
					EV_NS(Indent(the_i)), *itr,
					gdtManager.getGdtName(*itr).c_str(),
					gdtManager.getGdt(*itr));  
   }
#endif // defined(PHASE_EXEC_LIB)

   fprintf( the_file, "%sEnd of DebugDump of %s, %s\n",
	    EV_NS( Indent( the_i )),
	    EV_NS( ev_GetTypeStr( GetType() )),
	    EV_NS( GetName() ));
} 

//------------------------------------------------------------------------------

boolean EVO_GDT::ParseAndLoad__vtl( void )
{
   // Is here just in case, wrapper is not used.
   return FALSE;
} 

//==============================================================================

// note that site 0 is employed for "instrument" gdts
// where as the site 1..16 is used for pin specific gdts
void EVO_GDT::set_execute_site ( int value ) 
{
  TR_DEBUG1( GDT, BIT_3, 0, "EVO_GDT::set_execute_site (%d)", value);
  m_exec_site = value; // 111933 site execution control
}

int EVO_GDT::get_execute_site() const 
{
  return m_exec_site;
}

void EVO_GDT::SetSiteOverlay ( int value )  // 111933 handle site overlay
{
  TR_DEBUG1( GDT, BIT_3, 0, "EVO_GDT::SetSiteOverlay(%d)", value);
  m_site_overlay_mode = value;
}

int EVO_GDT::GetSiteOverlay() const
{
  TR_DEBUG1( GDT, BIT_3, 0, "EVO_GDT::GetSiteOverlay() = %d", m_site_overlay_mode );
  return m_site_overlay_mode;
}

void EVO_GDT::SetSiteMaster ( int value )  // 111933 handle site overlay
{
  TR_DEBUG2( GDT, BIT_3, 0, "EVO_GDT::SetSiteMaster(%d) current master site = %d", value, m_master_site );

  if ( m_master_site != value ) // rebuild view list
    {
      m_master_site = value;
    }
} 

int EVO_GDT::GetSiteMaster() const
{
  return m_master_site;
}

#if defined(PHASE_EXEC_LIB)
EV_GDTCore* EVO_GDT::rtObtainGDT(int gdtType) // returns existing GDT, or creates, appends and returns one.
{
	TR_DEBUG1( GDT, BIT_3, 0, "EVO_GDT::rtObtainGDT(%d)", gdtType);
	if ( gdtType == EVD_GDT_NONE ) return NULL; // we dont ever support this type GDT

	for (int nn(0), nmax(NumGdt()); nn<nmax; ++nn ) {
		EV_GDTCore *gdtx(GetGDT (nn)); 
		if ( gdtx &&
			 gdtx->GetType() == gdtType )
			return gdtx;
    }
	int number = m_instruments.FindEmpty(); // append-o-matic
	m_instruments[number] = new (BASE_SYMBOL_SHMINFO) EV_GDTCore 
		( *this, static_cast<EVD_GDT_TYPE>(gdtType), EVD_GdtManager::Reference().getGdtName(gdtType));
	return m_instruments[number].dref();
}
#endif //defined(PHASE_EXEC_LIB)

EV_GDTCore *EVO_GDT::GetGDT ( int nn )
{
  if (nn < 0) return NULL;
  return m_instruments[nn].dref();
}

const EV_GDTCore *EVO_GDT::GetGDT ( int nn ) const 
{
  if (nn < 0) return NULL;
  return m_instruments[nn].dref();
}

int EVO_GDT::RemoveGDT( int nn ) // remove gdt and squeeze
{
  if (nn < 0) return 1;
  EV_GDTCore *gdtx = GetGDT (nn);
  if (gdtx)
    {
      delete gdtx;
      m_instruments[nn].SetNull(); 
      m_instruments.Squeeze(nn);
    }
   return 0;
}

/// reports which index this gdt is at in the list 
int EVO_GDT::WhichGDT ( EV_GDTCore *gdty ) const  
{
  int nn=0, nmax = NumGdt();
  for ( nn=0; nn<nmax; nn++ )
    {
      if ( GetGDT(nn) == gdty )
	return nn;
    }
  return -1; 
}

int EVO_GDT::NumGdt() const // returns the number of instruments; 
{
  return m_instruments.LargestDefined()+1;
}


/** call made when an Adapterboard change is made,
    the tool will check this and lock out any gui actions
    until the tool is exited or limbo-time is done (i.e 
    when the current adapterboard is resolved due to a 
    start in optool )
*/
void EVO_GDT::Freeze()
{  
  if ( EV_CURTP->TestChangeFlags(EVG_LB_CHANGED_AND_NEEDS_RESOLVE) != 0 ) // freeze it
    {
      SetFreeze(FROZEN_GDT );
      AppendErrorString( FREEZ_STR1 );
      TR_DEBUG2( GDT, BIT_3, 0, "EVO_GDT::Freeze(%s) EVG_LB_CHANGED_AND_NEEDS_RESOLVE is set, m_freeze = %d", 
		 EV_NS(GetName()), m_freeze );
      return;
    }
  
  Loadboard *active_adapter = (Loadboard *)EV_CURTP->GetActiveLoadboard();
  Loadboard *context_adapter = (Loadboard *)TR_FindSymbol ((const char*)m_adapterboard_name );
  // we can check if the active ab == the context ab and
  // abort the freeze directive (if no deletes or tc changes)
  // if the adapterboad doesnt need resolve, are they the same object ???
  if (active_adapter == context_adapter) // can this even happen ???
    {
      // check object contents here (how?) and make a determination...
      // for now, we'll ASSume no changes
      SetFreeze( UNFROZEN_GDT );
      TR_DEBUG2( GDT, BIT_3, 0, "EVO_GDT::Freeze(%s) Old==New AB, m_freeze = %d",
		EV_NS(GetName()), m_freeze );
      return;
    }
  else // adapterboards are different from old gdt state
    {
      SetFreeze(FROZEN_GDT);
      AppendErrorString( FREEZ_STR2 );
      return;
    }
  
  // no idea, freeze it by default.
  //SetFreeze( FROZEN_GDT);
  //AppendErrorString( FREEZ_STR3 );
  //TR_DEBUG2( GDT, BIT_3, 0, "EVO_GDT::Freeze(%s) default action, m_freeze = %d", EV_NS(GetName()), m_freeze );
}

/** request to unfreeze the GDT if the adapterboard is resolved
    @return returns 0 if the gdt is unfrozen, 1 if the gdt is still
    frozen.
 */
int EVO_GDT::Unfreeze()
{
  TR_DEBUG2( GDT, BIT_3, 0, "EVO_GDT::Unfreeze(%s) start, m_freeze = %d", EV_NS(GetName()), m_freeze );
  // get the active adapterboard
  Loadboard *active_adapter = (Loadboard *)EV_CURTP->GetActiveLoadboard();
  if (active_adapter) // is there an adapterboard?
    { // has it been resolved YET?
      if ( EV_CURTP->TestChangeFlags( EVG_LB_CHANGED_AND_NEEDS_RESOLVE) == 0 ) // yes
	{
	  TR_DEBUG0( GDT, BIT_3, 0, "EVO_GDT::Unfreeze() ab+EVG_LB_CHANGED_AND_NEEDS_RESOLVE" );

 	  // AA is resolved, change context ab name
	  SetAdapterboard ( active_adapter->GetName() );

	  // resync to the pingroup/instrument
	  
	  int nn=0, nr=0, nrows=0, pgc=0, nmax = NumGdt();
	  EV_GDTCore *core = NULL;
	  GDTPinId *row = NULL;
	  char_list *row_pgs = new char_list ( 1, 132 );
	  for ( nn=0; nn<nmax; nn++) // walk cores, collect pingroup strings
	    {
	      core = GetGDT ( nn ); // get core
	      if ( core )
		{
		  nrows = core->NumRows(); // num rows
		  for ( nr=0; nr<nrows; nr++ )
		    {
		      row = core->GetRow( nr ); // retrieve row contents
		      if (row)
			{
			  if (row->get_name()) // got a pingroup name?
			    {
			      row_pgs->set_entry( pgc,row->get_name());
			      pgc++;
			    }
			}
		    }
		}
	    }
 
	  // find rows and remove them 
	  for ( nn=nmax-1; nn>-1; nn-- ) // REMOVE cores....
	      RemoveGDT (nn);

	  for ( nn=0; nn<pgc; nn++) // replay core pingroups
	    AddPinGroup ( GDT_ANY_CORE, GDT_ANY_ROW, (const char*)row_pgs->get_entry(nn) );
 
 	  if ( row_pgs ) delete row_pgs;
	  row_pgs = NULL;

	  // report the change...
	  AppendErrorString( FREEZ_STR4 );

	  // unfreeze it
	  SetFreeze( UNFROZEN_GDT );

	  // ping the tool
	  Notify(EV_GDT, EV_INTERTOOL, TOOL_FREEZE_CHANGE ); // call up the tools

	  return m_freeze;
	}
      else // didnt work, adapterboard is still a problem
	{
	  AppendErrorString( FREEZ_STR5 );
	}
    }
  // if AA is still unresolved, return and wait some more
  SetFreeze(FROZEN_GDT);
  TR_DEBUG2( GDT, BIT_3, 0, "EVO_GDT::Unfreeze(%s) end m_freeze = %d", EV_NS(GetName()), m_freeze  );
  return m_freeze;
}

/**
   @return returns the freeze state of the gdt
 */
int EVO_GDT::GetFreeze() const   
{
  TR_DEBUG2( GDT, BIT_3, 0, "EVO_GDT::GetFreeze(%s) m_freeze = %d", EV_NS(GetName()), m_freeze );
  return m_freeze;
}

/**
   @return returns the freeze state of the gdt
 */
void EVO_GDT::SetFreeze(int value)     
{
  TR_DEBUG3( GDT, BIT_3, 0, "EVO_GDT::SetFreeze(%s, %d) m_freeze = %d", EV_NS(GetName()), value, m_freeze );
  m_freeze = value;
}

/** sets context adapterboard name that is used when the 
    pingroup and instrument names are parsed into cores
*/
void EVO_GDT::SetAdapterboard (const char *str)
{
  tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
  TR_DEBUG2( GDT, BIT_20, 0, "EVO_GDT::SetAdapterboard (%s) to %s ", EV_NS(GetName()), str?str:"NULL" );
  m_adapterboard_name.strcpy(str, BASE_SHARED_SHMINFO);
}


/** sets the format control string for doubles 127039
*/
void EVO_GDT::SetControlNumber (int num)
{
  tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
  TR_DEBUG2( GDT, BIT_20, 0, "EVO_GDT::SetControlNumber (%d) to %d", 
	     m_control_number, num );
  m_control_number = num;
  
  int nn=0, nmax = NumGdt(); // walk cores, and broadcast control strings
  int pp=0, nprop = 0;       // since the cores dont know the strings
  EV_GDTCore *core = NULL;
  GDTPropertyRef* prop = NULL;
  for ( nn=0; nn<nmax; nn++)  
    {                         
      core = GetGDT ( nn ); // get core
      if ( core )
	{
 	  nprop = core->NumProperties(); // broadcast str
	  for ( pp=0; pp<nprop; pp++)
	    {
	      prop = core->GetProperty (pp); // get prop
	      if ( prop)
		prop->SetControlNumber( GetControlNumber() );
	    }
	}
    }
}

/** returns the format control string 
*/
int EVO_GDT::GetControlNumber() const 
{
  tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
  return m_control_number;
}

boolean EVO_GDT::ChangePinGroup (const char *str)
{
  tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
  TR_DEBUG1( GDT, BIT_16, 0, "EVO_GDT::ChangePinGroup (%s)", EV_NS(str) );
  
  EVO_PinGroupExpr *group = m_pingroup.dref ();
  if(group)
    return group->Change (str);
  return FALSE;
}

const char *EVO_GDT::GetPinGroupStr () const
{
  tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
  
  EVO_PinGroupExpr *group = m_pingroup.dref ();
  if (group)
    return group ->GetString();
  return NULL;
}

EVO_PinGroupExpr *EVO_GDT::GetPinGroupExprPtr()
{
  tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
  return m_pingroup.dref ();
}

const char *EVO_GDT::GetInstrumentNames() const
{
  tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
  return (const char*) m_instrument_names;
}


void EVO_GDT::set_execute_command( GDT_EXEC_COMMAND cmd, int arg1, int arg2, const std::string &sArg) 
{
  TR_DEBUG3( GDT, BIT_8, 0, "EVO_GDT::set_execute_command(%d,%d,%d)", (int)cmd, arg1, arg2);

  TR_DEBUG5( GDT, BIT_11, 0, "**debug EVO_GDT::set_execute_command(%s,%d,%d,%s) current cmd = %s",
	        GdtExecCommandName(cmd), arg1, arg2, sArg.c_str(), GdtExecCommandName(m_exec_command) );
  m_exec_command = cmd;
  m_exec_arg1 = arg1;
  m_exec_arg2 = arg2;
  if (!sArg.empty())
	  m_string_arg.strcpy(sArg.c_str(), BASE_SHARED_SHMINFO);
}

GDT_EXEC_COMMAND EVO_GDT::get_execute_command() const
{
  TR_DEBUG2( GDT, BIT_8, 0, "EVO_GDT::get_execute_command() = 0x%X %s", 
	     m_exec_command, GdtExecCommandName(m_exec_command) );
  return m_exec_command;
}

int EVO_GDT::get_execute_arg1() const
{
  TR_DEBUG1( GDT, BIT_8, 0, "EVO_GDT::get_execute_arg1() = 0x%X", m_exec_arg1 );
  return m_exec_arg1;
}

int EVO_GDT::get_execute_arg2() const
{
  TR_DEBUG1( GDT, BIT_8, 0, "EVO_GDT::get_execute_arg2() = 0x%X", m_exec_arg2 );
  return m_exec_arg2;
}

std::string EVO_GDT::get_string_arg() const
{
	std::string val;
	if (m_string_arg.dref())
		val = m_string_arg;
	TR_DEBUG1( GDT, BIT_8, 0, "EVO_GDT::get_string_arg() = %s", val.c_str());
	return val;
}

boolean EVO_GDT::IsDone() const
{ 
  return m_doneflag;
}

void EVO_GDT::ClearDoneFlag()
{
  m_doneflag = FALSE;
}

void EVO_GDT::SetDoneFlag()
{
  m_doneflag = TRUE;
}

const char* EVO_GDT::GetErrorString ( int num ) 
{
  if ( num < 0) return NULL;
  return m_string_errors[num];
}

int EVO_GDT::NumErrorStrings()
{
  return m_string_errors.GetSize();
}

void EVO_GDT::ClearErrorStrings() 
{
  int ii=0;
  for (ii = 0; ii < m_string_errors.GetSize(); ii++)
      m_string_errors[ii].free(); // free member checks for NULL
  m_string_errors.Zap();
}

void EVO_GDT::AppendErrorString ( const char *str )
{
  TR_DEBUG1( GDT, BIT_17, 0, "EVO_GDT::AppendErrorString (%s)", EV_NS(str) );
  if (str) {
      int at_index = m_string_errors.GetSize();
      m_string_errors[at_index].strcpy (str,BASE_SHARED_SHMINFO);
    }
}


#if defined(PHASE_EXEC_LIB)

extern int ev_i_am_evtc;
extern int ev_i_am_evrt;
extern int ev_i_am_utlrt;

boolean EVO_GDT::Execute__vtl ()
{
	GDT_EXEC_COMMAND theCmd(get_execute_command());
	TR_DEBUG4( GDT, BIT_17, 0, 
			   "EVO_GDT::Execute__vtl() PHASE_EXEC_LIB cmd = %s, arg = %d, gdt = %d entry, done = %s", 
			   EV_NS( GdtExecCommandName(theCmd)),
			   get_execute_arg1(), 
			   get_execute_arg2(),
			   IsDone()?"True":"FALSE" );  

	TR_DEBUG4( GDT, BIT_11, 0, 
			   "**debug EVO_GDT::Execute__vtl() PHASE_EXEC_LIBish cmd = %s, arg = %d, gdt = %d entry, done = %s", 
			   EV_NS( GdtExecCommandName(theCmd)),
			   get_execute_arg1(), 
			   get_execute_arg2(),
			   IsDone()?"True":"FALSE" );  

	//std::cout<<"  GDT_ExecLib::Exec_vtl: got here: "<<EV_NS( GdtExecCommandName(theCmd))<<std::endl;
	switch(theCmd) {
	case GDT_EXEC_SPECIAL_GetGdtType: {
		set_execute_command ( GDT_EXEC_SPECIAL_GetGdtType, -1, 
							  EVD_GdtManager::Reference().getGdtIndex(get_string_arg()));
		SetDoneFlag();  // were done syncing 
		return true;
	}
	case GDT_EXEC_SPECIAL_IsSysGdt: {
		EVD_GdtManager &gdtMngr(EVD_GdtManager::Reference());
		set_execute_command ( GDT_EXEC_SPECIAL_IsSysGdt, -1, 
							  gdtMngr.isSystemGdt(gdtMngr.getGdtIndex(get_string_arg())));
		SetDoneFlag();  // were done syncing 
		return true;
	}
	case GDT_EXEC_SPECIAL_GetSysGdts: {
		set_execute_command ( GDT_EXEC_SPECIAL_GetSysGdts, -1, -1, 
							  EVD_GdtManager::Reference().getSystemGdtNames());
		SetDoneFlag();  // were done syncing 
		return true;
	}
	case GDT_EXEC_SPECIAL_LoadGdtRow: {
		rtLoadGdtRow(get_execute_arg1(),get_string_arg());
		SetDoneFlag();  // were done syncing 
		set_execute_command ( GDT_EXEC_NONE, -1, -1 ); // clear the command
		return true;
	}
	case GDT_EXEC_SPECIAL_AddPinGrp:  {
		rtAddPinGroup(get_execute_arg1(),get_execute_arg2(),get_string_arg());
		SetDoneFlag();  // were done syncing 
		set_execute_command ( GDT_EXEC_NONE, -1, -1 ); // clear the command
		return true;
	}
	default: break; // Fall out to original execute command handling.
	}

	if (!(ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt))
		return false;

        // install new error router  
        UTL_InstallErrorHandler( GDTErrorHandler );
        currGDTObject = this;

	GDT_EXEC_COMMAND orig_exec_cmd = get_execute_command(); // do the pre execute actions on gdts
	TR_DEBUG0( GDT, BIT_17, 0, "EVO_GDT::Execute__vtl() GDT_EXEC_PRE" );
	m_exec_command = GDT_EXEC_PRE; 
	for(int nn(0), nmax(NumGdt()); nn<nmax; nn++ ) {
		EV_GDTCore *gdtx(GetGDT (nn));
		if ( gdtx != NULL) gdtx->rtExecute(); 
	}	
	m_exec_command = orig_exec_cmd;     // done with the pre execute actions on gdts

	boolean ret = FALSE;
	// operations are special, they are only performed on the pin 
	// shown in the block diagram, and the displayable site,
	if ( get_execute_command() == GDT_EXEC_DO_OPERATION ) { 
		EV_GDTCore *gdtx = GetGDT ( get_execute_arg2() ); 
		TR_DEBUG2( GDT, BIT_17, 0, "EVO_GDT::Execute__vtl() DO_OPERATION on core %d = %X",
				   get_execute_arg2(), gdtx );
		if (gdtx) {
			ev_SiteInfo old_opsites = EV_CURTP->GetActiveSites();  // cache site conditions
			// need to get the site from the diagram guid
			int dpin = get_diagram_pin(); // get guid
			const GDTPinId *px = gdtx->GuidToPin ( dpin ); // convert to pinid
			if (px) {
				int dsite = px->get_site(); // and finally get the site from pinid
				if ( dsite == GDT_INSTRUMENT_SITE) { // site not valid, pick 1st valid site
					ev_SiteIterator first (EV_CURTP->GetActiveSites());  
					dsite = first.Start(); 
				}
				set_active_sites (dsite); // tell the system which site is active
				set_execute_site (dsite); // this means it wont do site 0 instruments :(
				TR_DEBUG2( GDT, BIT_17, 0, "EVO_GDT::Execute__vtl() DO_OPERATION, guid%d, site%d",
						   dpin, dsite );

#ifdef UNUSED_CADENCE
				EV_CURTP->IncrementInCadence ();
#endif // UNUSED_CADENCE
				if ( !gdtx->UsesSites() ) {
					TR_DEBUG0( GDT, BIT_17, 0, "EVO_GDT::Execute__vtl() DO_OPERATION for GDT_INSTRUMENT_SITE" );
					set_execute_site (GDT_INSTRUMENT_SITE);
				}
				ret = gdtx->rtExecute();

#ifdef UNUSED_CADENCE
				EV_CURTP->DecrementInCadence ();
#endif // UNUSED_CADENCE
				set_active_sites (old_opsites); // restore old site conditions
				Notify (EV_CHANGE_USER_MODE, get_execute_command(), get_execute_arg1(), get_execute_arg2() );

				TR_DEBUG7( GDT, BIT_17, 0, 
						   "EVO_GDT::Execute__vtl() ev_i_am_evtc, EV_GDTCore[%d] = 0x%X, cmd%d arg%d gdt%d site%d returns %s for GDT_EXEC_DO_OPERATION",
						   get_execute_arg2(), gdtx,  
						   get_execute_command(), get_execute_arg1(), get_execute_arg2(), get_execute_site(),
						   ret? "True":"False" );
			}
		}
	}
	else { // not a gdt operation, eg. everything else.

		// handle sites 111933	    
		ev_SiteInfo old_conditions = EV_CURTP->GetActiveSites();  // cache site conditions
		ev_SiteIterator Iter (EV_CURTP->GetActiveSites());  

		boolean site0_done = FALSE;
		for(ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next() ) {
			set_active_sites (site); // tell the system which site is active
			set_execute_site (site); // tell the gdt execute downstream which site we are doing
			TR_DEBUG3( GDT, BIT_17, 0,
					   "EVO_GDT::Execute__vtl() engine doing active site %d site0_done = %s, %d cores",
					   (int)site, site0_done?"true":"false", NumGdt() );		

			for(int nn(0), nmax(NumGdt()); nn<nmax; nn++ ) {
				EV_GDTCore *gdtx = GetGDT (nn);
				if ( gdtx != NULL) {
          gdtx->Site0_Done = site0_done; //SPR 158393
#ifdef UNUSED_CADENCE
					EV_CURTP->IncrementInCadence ();
#endif // UNUSED_CADENCE
					if ( !site0_done && !gdtx->UsesSites() ) { // do site-less instruments at 1st enabled site
						set_execute_site (GDT_INSTRUMENT_SITE); // warp the local site to GDT_INSTRUMENT_SITE
						ret = gdtx->rtExecute();   // execute the GDT operation
						set_execute_site (site); // restore the site.
					}
					if (gdtx->UsesSites())
						ret = gdtx->rtExecute();
#ifdef UNUSED_CADENCE
					EV_CURTP->DecrementInCadence ();
#endif // UNUSED_CADENCE
					TR_DEBUG5( GDT, BIT_17, 0,
							   "EVO_GDT::Execute__vtl() EV_GDTCore[%d] = 0x%X, site %d returns %s as evtc, done = %s",
							   nn, gdtx, get_execute_site(), ret?"True":"False", IsDone()?"True":"FALSE");
          gdtx->Site0_Done = false; //SPR 158393
				}
			}
			site0_done = True; // were done with the 1st site, dont do non-sited instrments on all enabled sites.
		} // siteiter
		set_active_sites (old_conditions); // restore old site conditions
		set_execute_site (0); 
	} // end non-operation

	orig_exec_cmd = get_execute_command(); // do the post execute actions on gdts
	m_exec_command = GDT_EXEC_POST; 
	TR_DEBUG0( GDT, BIT_17, 0, "EVO_GDT::Execute__vtl() GDT_EXEC_POST" );
	for(int nn(0), nmax(NumGdt()); nn<nmax; nn++ ) {
		EV_GDTCore *gdtx = GetGDT (nn);
		if ( gdtx != NULL) gdtx->rtExecute(); 
	}	
	m_exec_command = orig_exec_cmd; 
      
	Notify (EV_CHANGE_USER_MODE, get_execute_command(), get_execute_arg1() ); // tell the tool

#ifdef UNUSED_CADENCE
	if (get_execute_command() == GDT_EXEC_APPLY_TO_PROPERTY  // now kick the status page
		|| get_execute_command() == GDT_EXEC_CHECK_PROPERTY  // under these conditions...
		|| get_execute_command() == GDT_EXEC_DO_OPERATION ) {
		// 111932 send message to led/status page to update      
		int test_head = ( EV_CURTP->GetHead() == 0 ? 1 : 2 );
		STS sts;
		IPC_MSG msg;
		sts.clear();
		SOCK_IPC *ledServerSock = MTP_Client::GetSocket( getCadenceSer(test_head), sts ); // == eCadence_h1 
		if ( ledServerSock && sts.ok() ) {
			TR_DEBUG1( GDT, BIT_17, 0, 
					   "EVO_GDT::Execute__vtl() ledsock = 0x%X, sending EVX_REF_STATUS_PAGE to getCadenceSer(test_head)",
					   ledServerSock );
			msg.write_msg( ledServerSock, 1, EVX_REF_STATUS_PAGE, 1, 1, sts);
			msg.close_write(sts);
			sts.clear();
		}
	}
#endif // UNUSED_CADENCE

	SetDoneFlag();  // were done syncing 
	set_execute_command ( GDT_EXEC_NONE, -1, -1 ); // clear the command

	// uninstall new error router
        UTL_UninstallErrorHandler();
        GDTErrorHandler();  // process any left over error messages

        TR_DEBUG2( GDT, BIT_17, 0, "EVO_GDT::Execute__vtl() PHASE_EXEC_LIB result = %s, done = %s",
                   ret? "True":"False",  IsDone()?"True":"FALSE" );
	return ret;
}

// note... hey Val, this return structure will not work as expected!
// it will only return the value of the last core.
#else
// add a non-execlib method to resolve v_table linking
boolean EVO_GDT::Execute__vtl()
{
  TR_DEBUG0( GDT, BIT_17, 0, "EVO_GDT::Execute__vtl() PHASE_EV_LIB " );  
  return false;
}
#endif

//
// This function is called from the object processor. We store the params in shared memory
// so that we can later add the rows to GDT after the object processor load is complete.
void EVO_GDT::LoadGdtRow (const std::string &gtype_str, const std::string &pingroup_str ) // aio load support
{
    SharedMemory::lock shmLock; // Assure we have the semaphore for writing shared memory.
    // store the params in shared memory. We will add these into the actual GDT later.
    int next_index = m_pingroupTypes.LargestDefined() + 1;
    m_pingroupTypes[next_index].strcpy (gtype_str.c_str(),BASE_SHARED_SHMINFO);
    m_pingroupRows[next_index].strcpy (pingroup_str.c_str(),BASE_SHARED_SHMINFO);
}

/// this method will only create and load the exact specifications and
/// not cause other gdts to be effected.
void EVO_GDT::LoadGdtRow (int gtype, const std::string &pingroup_str ) // aio load support
{
#if defined(PHASE_EV_LIB)
	TR_DEBUG3( GDT, BIT_19, 0, "EVO_GDT::LoadGdtRow (gtype%d,%s): Done=%s", 
			   gtype, pingroup_str.c_str(), IsDone()?"True":"FALSE" );  

	SharedMemory::lock shmLock; // Assure we have the semaphore for setting the command.
	set_execute_command ( GDT_EXEC_SPECIAL_LoadGdtRow, gtype, -1, pingroup_str);
	ClearDoneFlag();
	{
		SharedMemory::reverse_lock reverseShmMutex;
		EV_Command (EXEC_GDTTOOL, *this );
		int loopCnt(0);
		// wait a bit until the code has completed in evtc
		while( IsDone() == FALSE && tr_sp->reset_flag == EVs_RUN_MODE && ++loopCnt < 20) {
			TR_DEBUG1( GDT, BIT_8, 0, "EVO_GDT::LoadGdtRow() IsDone() == %s, reset not there, so sleeping... ",
					   IsDone()?"True":"FALSE" );  
			sleep(1); // use nanosleep if 1 second is too long...
		}
	}
#else // if defined(PHASE_EV_LIB)
	TR_DEBUG2( GDT, BIT_19, 0, "EVO_GDT::LoadGdtRow (gtype%d,%s)", 
			   gtype, pingroup_str.c_str());
	rtLoadGdtRow(gtype,pingroup_str);
#endif // else defined(PHASE_EV_LIB) 
}


int EVO_GDT::GetGdtType(const std::string &name)
{
#if defined(PHASE_EV_LIB)
	TR_DEBUG2( GDT, BIT_19, 0, "EVO_GDT::<ev_lib>GetGdtType(%s): Done=%s", name.c_str(), IsDone()?"True":"FALSE" );  

	SharedMemory::lock shmLock; // Assure we have the semaphore for setting the command.
	set_execute_command ( GDT_EXEC_SPECIAL_GetGdtType, -1, -1, name);
	ClearDoneFlag();
	{
		SharedMemory::reverse_lock reverseShmMutex;
		EV_Command (EXEC_GDTTOOL, *this );
		int loopCnt(0);
		// wait a bit until the code has completed in evtc
		while( IsDone() == FALSE && tr_sp->reset_flag == EVs_RUN_MODE ) {
			TR_DEBUG1( GDT, BIT_8, 0, "EVO_GDT::GetGdtType() IsDone() == %s, reset not there, so sleeping... ",
					   IsDone()?"True":"FALSE" );  
			sleep(1); // use nanosleep if 1 second is too long...
		}
	}
	int val(get_execute_arg2());
	set_execute_command ( GDT_EXEC_NONE, -1, -1 ); // clear the command we are done.
	return val;
#else // if defined(PHASE_EV_LIB)
	TR_DEBUG1( GDT, BIT_19, 0, "EVO_GDT::<exec_lib>GetGdtType(%s): Done=%s", name.c_str());
	return EVD_GdtManager::Reference().getGdtIndex(name);
#endif // else defined(PHASE_EV_LIB)
}


/// @warn You may not mix pins/pingroups with instrument names. 
/// this method will not only add to the intended core row, but also
/// append to mixed gdts, depending on pingroup content.
void EVO_GDT::AddPinGroup (int corenum, int row, const std::string &pingroup_str )  /// 114358 API to add more pins
{
#if defined(PHASE_EV_LIB)
	TR_DEBUG4( GDT, BIT_19, 0, "EVO_GDT::<ev_lib>AddPinGroup (corenum%d,row%d, %s): Done=%s", 
			   corenum, row, pingroup_str.c_str(), IsDone()?"True":"FALSE" );  

	set_execute_command ( GDT_EXEC_SPECIAL_AddPinGrp, corenum, row, pingroup_str);
	ClearDoneFlag();
	{
		SharedMemory::reverse_lock reverseShmMutex;
		EV_Command (EXEC_GDTTOOL, *this );

        // mmirzoya - SPR 144834 commented unnecessary incrementing of loopCnt variable.
		//int loopCnt(0);
		// wait a bit until the code has completed in evtc
		while( IsDone() == FALSE && tr_sp->reset_flag == EVs_RUN_MODE /*&& ++loopCnt < 10*/ ) {
			TR_DEBUG1( GDT, BIT_8, 0, "EVO_GDT::AddPinGroup() IsDone() == %s, reset not there, so sleeping... ",
					   IsDone()?"True":"FALSE" );  
			sleep(1); // use nanosleep if 1 second is too long...
		}
	}
#else // if defined(PHASE_EV_LIB)
	TR_DEBUG3( GDT, BIT_19, 0, "EVO_GDT::<ev_lib>AddPinGroup (corenum%d,row%d, %s)", 
			   corenum, row, pingroup_str.c_str());
	rtAddPinGroup(corenum,row,pingroup_str);
#endif // else defined(PHASE_EV_LIB)
}


#if defined(PHASE_EXEC_LIB)
/// this method will only create and load the exact specifications and
/// not cause other gdts to be effected.
void EVO_GDT::rtLoadGdtRow (int gtype, const std::string &pingroup_str ) // aio load support
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    TR_DEBUG2( GDT, BIT_19, 0, "EVO_GDT::rtLoadGdtRow(%d,%s) entry", 
               gtype, pingroup_str.c_str() );

    // do row check, due to new loading techniques, the row may not be as
    // valid as it once was - so find the next empty row, i.e. NumGdt()
    int real_row = NumGdt();

    EVD_GdtManager &gdtMgr(EVD_GdtManager::Reference());
    GDTPinId pinid;
    EV_GDTCore *core(rtObtainGDT(gtype)); // obtain core type -- believe what was sent...
    if (gdtMgr.isSystemGdt(gtype) )
    {// is it a System GDT object??
        if (core)
        {
            TR_DEBUG4( GDT, BIT_19, 0, "EVO_GDT::rtLoadGdtRow(%d,%s) [%d]core %s ", 
                       gtype, pingroup_str.c_str(), real_row, core->GetTypeName() );
            pinid.set_ids( pingroup_str.c_str(), GDT_INSTRUMENT_PGID, GDT_INSTRUMENT_SITE, GDT_INSTRUMENT_RESOURCE, "", NULL );
            core->SetUsesSites (SITES_NO); // these type of instruments dont use sites 
            core->rtSetRow (real_row, &pinid); // do a set operation
            TR_DEBUG4( GDT, BIT_19, 0, "EVO_GDT::rtLoadGdtRow(%s,%s) instrument sets row[%d] = %s", 
                       core->GetTypeName(), pingroup_str.c_str(),
                       real_row, EV_NS(pinid.to_string()) );
        }
        else
        {
            TR_DEBUG2( GDT, BIT_19, 0, "EVO_GDT::rtLoadGdtRow(%d,%s) -- failed, could not obtain core", 
                       gtype, pingroup_str.c_str() );
        }
    }
    else
    { // or regular gdt
        rtAddPinGroup (WhichGDT(core), real_row, pingroup_str );
        TR_DEBUG4( GDT, BIT_8, 0, "EVO_GDT::rtLoadGdtRow(%d,%s)sets row[%d] = %s\n", 
                   gtype, pingroup_str.c_str(), real_row, pingroup_str.c_str() );
    }
}
#endif // defined(PHASE_EXEC_LIB)


#if defined(PHASE_EXEC_LIB)
/// @warn You may not mix pins/pingroups with instrument names. 
/// this method will not only add to the intended core row, but also
/// append to mixed gdts, depending on pingroup content.
void EVO_GDT::rtAddPinGroup (int corenum, int row, const std::string &pingroup_str )  /// 114358 API to add more pins
{
    TR_DEBUG3( GDT, BIT_19, 0, "EVO_GDT::rtAddPinGroup (corenum%d,row%d %s)", 
	       corenum, row, pingroup_str.c_str() );
  
    if (pingroup_str.empty()) 
	return; // No input, nothing to do.

    UTL_RESOURCE_MANAGER *rMgr = UTL_RESOURCE_MANAGER::instance();
    UTL_DRIVER_MANAGER *dMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    // handle instrument strings on an exception basis
    int has_instruments = false;
    char *tbuff = strdup ( pingroup_str.c_str() ); // copy string because tokenizing it destroys it
    char* l;
    char *tok  = strtok_r ( tbuff, " ,+-", &l);
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVD_GdtManager &gdtMgr(EVD_GdtManager::Reference());
    while (tok != NULL) { // search the string tokens 
	int inx(gdtMgr.getGdtIndex(tok));
	if (gdtMgr.isSystemGdt(inx)) { // we matched a token to an systemGdt object.

	    has_instruments = true;
	    EV_GDTCore *gdtn(rtObtainGDT(inx)); 
	    if (gdtn) {
		const std::string gdtName(gdtn->GetTypeName());

		TR_DEBUG2( GDT, BIT_19, 0, "EVO_GDT::rtAddPinGroup (%s) matched instrument %s",
			   pingroup_str.c_str(), gdtName.c_str());

		GDTPinId tpinid; // construct a pinid to add to the core	  
		int offs((gdtName.substr(0,4) == "GDT_") ? 4 : 0);
		tpinid.set_ids( &gdtName.c_str()[offs], GDT_INSTRUMENT_PGID, GDT_INSTRUMENT_SITE, GDT_INSTRUMENT_RESOURCE, "", NULL );
		gdtn->SetUsesSites (SITES_NO); // these type of instruments dont use sites 
                if (row == GDT_ANY_ROW)
                {
                    if (WhichGDT(gdtn) == corenum || corenum == GDT_ANY_CORE) 
                         gdtn->rtAppendRow (&tpinid); // just append it
                }
                else if (WhichGDT(gdtn) == corenum || corenum == GDT_ANY_CORE)
                     gdtn->rtSetRow (row, &tpinid); // do a set operation
	    }
	}
	tok = strtok_r (NULL, " ,+-", &l); // next
    }
    free (tbuff); 
    if (has_instruments) {
	TR_DEBUG1( GDT, BIT_19, 0, "EVO_GDT::rtAddPinGroup(%s) matched instruments, were done", pingroup_str.c_str() );
	TR_DEBUG0( GDT, BIT_18, 0, "EVO_GDT::rtAddPinGroup() Instruments Notify" );  
	Notify(EV_GDT, EV_INTERTOOL, TOOL_INSTRUMENTS_CHANGE ); // call up the tools	  
	return; // dont even try to do anything else.
    }

    // get a list of gtd types present
    EVO_PinGroupExpr *group = m_pingroup.dref ();
    if(!group || !group->Change ( pingroup_str.c_str()) )
	return;

    // fix the group to continue
    EV_Pgid xpid = group->GetPgid(); // get the pgid to extract the single pins
    int pinz = xpid.NumPins(); // how many are in there...
    std::set <int> restypes;

    SetSiteMaster ( EV_CURTP->GetDisplayableSite() ); // establish master site
	  
    TR_DEBUG2( GDT, BIT_19, 0, "EVO_GDT::rtAddPinGroup() site = %d, pins = %d",
	       (int)GetSiteMaster(), pinz );  
	  
    int maxsite = 0; // 111933 get number of sites from the adapterboard
    Loadboard *active_adapter = (Loadboard *)EV_CURTP->GetActiveLoadboard();
    if (active_adapter) maxsite = active_adapter->GetMaxSite();
	  
    int num_no_gdt = 0; // 117317
    char_list *no_gdt_list = NULL;
    for(int nn = 0; nn<pinz; nn++) {
	EV_Pgid pgid = xpid.GetPgid(nn); // get the pins pgid
	if (!pgid.Valid()) 
	    continue;

	// determine what type of gdt goes with this pgid/site
	ev_RTLS_pin_type pptype = pgid.GetPinType(); //pintype is for the whole pgid. 121041 
	PackagePin *pakpin = EV_CURTP->GetPackagePin(pgid);
	if (!pakpin) 
	    continue;

	for(int mm=1; mm<maxsite+1; mm++) {
	    int rsrcId(pakpin->GetTC(mm));
	    if (rsrcId == NO_TESTER_CHANNEL )
		continue; // dont encode empties 

	    // resource to gdt mapping 
	    vector< UTL_GDT_INSTRUMENT *> gdts;
	    int hwType = rMgr->GetHardwareType (rsrcId);
	    if ( !dMgr->GetGDTInstrument( hwType, gdts ) || pptype == NULL_PIN ) // 121041 detect and disqualify pins with a NULL_PIN pintype
	    {
		if (!no_gdt_list)
		    no_gdt_list = new char_list (1, 128 ); // 128 for pinnames...

		bool found = false;
		for(int lnn(0), lmax(no_gdt_list->list_length()); lnn < lmax && !found; ++lnn) 
		    found = ( strcmp (EV_NS(pakpin->GetTCStr(mm)), // see if its in there already
				      EV_NS(no_gdt_list->get_entry(lnn))) == 0 );

		if (!found) {
		    no_gdt_list->set_entry ( num_no_gdt, pakpin->GetTCStr(mm) );
		    num_no_gdt++; // inc count
		}
	    }
	    else {		
		const std::vector<int> gdtIds(gdtMgr.getGdtIds()); // get array of gdt IDs in the gdt manager
		// iterate over GDT Instruments we got from the driver manager
		for(std::vector< UTL_GDT_INSTRUMENT* >::iterator itr(gdts.begin()); itr != gdts.end(); ++itr) {
		    // iterate over the GDT ids we got from the gdt manager
		    for(std::vector<int>::const_iterator sitr(gdtIds.begin()); sitr != gdtIds.end();  ++sitr)
		    {   // see if this GDT matches the GDT instrument in the list
			if (gdtMgr.getGdt (*sitr) == *itr)
			{   // it does, save the GDT Id corresponding to the GDT Instrument
			    restypes.insert (*sitr);
			}
		    }
		}
	    }
	}
    }
	  
    // now we know how many cores we will interact with (in restypes)
    // and how to deal with each cores row.
    GDTPinId pinid; //, *newpinid = NULL;
    for (std::set<int>::iterator itr(restypes.begin()); itr != restypes.end(); ++itr)
    {
	EV_GDTCore *core(rtObtainGDT(*itr));
	 if (!core) 
	     continue;

	TR_DEBUG5( GDT, BIT_19, 0, "EVO_GDT::rtAddPinGroup(%d,%d,%d) put into %s gdt[%d]",
		   corenum, row, pingroup_str.c_str(), core->GetTypeName(), WhichGDT(core) );

	bool dup_group = false; // duplicate pingroup check. 122281 
	if (xpid.IsGroup()) { //it is a group
	    // check for duplicate pingroup names in rows. 122281 
	    for(int nr = 0; nr < core->NumRows() && !dup_group; nr++) {
		const GDTPinId *rownx = core->GetRow(nr);  // get row
		if (rownx && // a valid row
		    rownx->get_name()) // both strings are valid
		    dup_group = (pingroup_str == rownx->get_name()); // tag duplicate
	    }
	    //newpinid = new (BASE_SHARED_SHMINFO) GDTPinId ();
	    pinid.set_ids( pingroup_str.c_str(), xpid, GDT_ANY_SITE, GDT_GROUP_RESOURCE, "", NULL );
	}
	else { // it is a pin
	    //newpinid = new (BASE_SHARED_SHMINFO) GDTPinId ();
	    pinid.set_ids( pingroup_str.c_str(), xpid, GDT_ANY_SITE, GDT_PIN_RESOURCE, "", NULL );
	}

        if (!dup_group)
        { // dont duplicate pingroup names in rows. 122281 
            // if the core arg matches, honor the insert row arg, otherwise append
            if (row == GDT_ANY_ROW)
            {
                if (WhichGDT(core) == corenum || corenum == GDT_ANY_CORE)
                {
                    core->rtAppendRow (&pinid); // just append it
                    Notify(EV_GDT, EV_INTERTOOL, TOOL_PINGROUP_CHANGE ); // call up the tools
                }
            }
            else if (WhichGDT(core) == corenum || corenum == GDT_ANY_CORE)
            {
                core->rtSetRow (row, &pinid); // do a set operation
                Notify(EV_GDT, EV_INTERTOOL, TOOL_PINGROUP_CHANGE ); // call up the tools
            }
	}
	// remove newpinid ?
    }
    if (num_no_gdt > 0) { // 117317
	char buf[8192];
	memset( buf, 0, sizeof(buf));
	sprintf (buf, "No GDT defined for pin%s: ", (num_no_gdt==1)? "":"s" );
	int lnn=0, lmax = no_gdt_list->list_length();
	for ( lnn=0; lnn<lmax; lnn++) {
	    strcat ( buf, no_gdt_list->get_entry(lnn));
	    strcat ( buf, " " );
	}
	AppendErrorString ( buf );
    }
    if (no_gdt_list)
	delete no_gdt_list;
}
#endif // defined(PHASE_EXEC_LIB)


void EVO_GDT::DecomposePins()  // take the pingroup expr, and sort, collate, discover.
{
  EV_GDTCore *core = NULL; 
  int nn=0, nmax = NumGdt();
  int needs_initialize = false;

  for ( nn=0; nn<nmax; nn++ )  // check to see if there are cores that have not
    {                          // been initialized yet. 
      if ( GetGDT (nn) && GetGDT(nn)->IsInitFailed() == GDT_INIT_CTOR )
	needs_initialize = true;
    }	
  
  TR_DEBUG3( GDT, BIT_19, 0, 
	     "EVO_GDT::DecomposePins() this = 0x%x, id = %s, GDT_EXEC_DISCOVERY needsinit=%s",
	     this,
	     Id(),
	     needs_initialize ?"true":"false"  );  
      
 
    // Talk to gdts, get properties and current values. Only if necesary
    if ( needs_initialize )
    {
#if defined(PHASE_EV_LIB)
        TR_DEBUG0( GDT, BIT_19, 0, "EVO_GDT::DecomposePins ()"); 

        SharedMemory::lock shmLock; // Assure we have the semaphore for setting the command.
        set_execute_command ( GDT_EXEC_DISCOVERY, 0, 0 ); 
        ClearDoneFlag();
        {
            SharedMemory::reverse_lock reverseShmMutex;
            EV_Command (EXEC_GDTTOOL, *this );
            int loopCnt(0);
            // wait a bit until the code has completed in evtc
            while ( IsDone() == FALSE && tr_sp->reset_flag == EVs_RUN_MODE && ++loopCnt < 20)
            {
                TR_DEBUG1( GDT, BIT_8, 0, "EVO_GDT::DecomposePins() IsDone() == %s, reset not there, so sleeping... ",
                           IsDone()?"True":"FALSE" );  
                sleep(1); // use nanosleep if 1 second is too long...
            }
        }
#else // if defined(PHASE_EV_LIB)
        TR_DEBUG0 ( GDT, BIT_19, 0, "EVO_GDT::DecomposePins ()"); 
        set_execute_command ( GDT_EXEC_DISCOVERY, 0, 0 ); 
        Execute(); // connect up system and gdt databases 
#endif // else defined(PHASE_EV_LIB) 
        set_execute_command ( GDT_EXEC_NONE, -1, -1 ); // clear the command we are done.
    }

  TR_DEBUG0( GDT, BIT_19, 0, "EVO_GDT::DecomposePins() exit" );  
}

int EVO_GDT::get_diagram_core() const
{
  return m_diagram_core;
}

int EVO_GDT::get_diagram_pin() const
{
  return m_diagram_pin;
}

void EVO_GDT::set_diagram_row( int core, int pin )
{
  if (m_diagram_core != core || m_diagram_pin != pin ) // 111563
    {
      TR_DEBUG0( GDT, BIT_18, 0, "EVO_GDT::set_diagram_row () Notify" );  
      Notify(EV_GDT, EV_INTERTOOL, TOOL_DIAGRAM_CHANGE); // call up the tools
    }
  m_diagram_core = core;
  m_diagram_pin = pin;
}

/// evaluate site selected/activated and report to core pinids
void EVO_GDT::CheckSiteCapabilities() 
{
  EV_GDTCore *core = NULL; 
  int nn=0, nmax = NumGdt();
  
  for( ev_SiteNumber site = 1; site <= ev_MaxSite; site++ )
    {
      // go thru cores
      for ( nn=0; nn<nmax; nn++ )
	{
	  core = GetGDT (nn); 
	  if ( core )
	    {
	      core->CheckSiteCapabilities ( (int)site, 
					    EV_CURTP->GetActiveSites().IsSiteSet(site), 
					    EV_CURTP->GetSelectedSites().IsSiteSet(site), 
					    EV_CURTP->GetLoadedSites().IsSiteSet(site)  );
	    }
	}
      
    }
} 

void EVO_GDT::ResolveGDT() // Add pin groups to the GDT if needed.
{
#if PHASE_EXEC_LIB
    SharedMemory::lock shmLock; // Assure we have the semaphore for writing shared memory.
    // Check for unadded pin groups
    int num_pin_groups = m_pingroupRows.LargestDefined() + 1;
    if (num_pin_groups > 0)
    {
        for (int pin_group_index = 0; pin_group_index < num_pin_groups; pin_group_index++)
        {
            const char *typeStr = m_pingroupTypes[pin_group_index].dref();
            int gdtType(GetGdtType(typeStr));                  // Get GDT type
            LoadGdtRow(gdtType, m_pingroupRows[pin_group_index].dref());  // Add pin group
        }
        // clear unadded pin groups
        for (int ii = 0; ii <= m_pingroupTypes.LargestDefined(); ii++)
        {
            if (!m_pingroupTypes[ii].IsNull())
                m_pingroupTypes[ii].free();
            if (!m_pingroupRows[ii].IsNull())
                m_pingroupRows[ii].free();
        }
        m_pingroupTypes.Zap();
        m_pingroupRows.Zap();

        DecomposePins();            // call Initialize and ExecLearnInstrument on the GDTs
        SetFreeze( UNFROZEN_GDT );  // clear the Freeze flag that was set during program load
    }
#endif
}

void EVO_GDT::ResolveAllGDTs() // invoke ResolveGDT on all GDTs
{
    static const int EV_MAX_OBJECT_LIST = 1024;
    tr_check_shm_sem_c CheckSem( __FILE__, __LINE__ );
    BaseSymbol *gdt_list[EV_MAX_OBJECT_LIST];
    int NumObjects = EV_GetObjectPtrList(gdt_list,
                                         EV_MAX_OBJECT_LIST,
                                         EV_GDT, NULL, TRUE);
    int ii = 0;
    for (ii = 0; ii < NumObjects; ii++)
    {
        ((EVO_GDT *)gdt_list[ii])->ResolveGDT();
    }
}


// ####### #     #          #####  ######  #######  #####
// #       #     #         #     # #     #    #    #     #   ####   #####   ######
// #       #     #         #       #     #    #    #        #    #  #    #  #
// #####   #     #         #  #### #     #    #    #        #    #  #    #  #####
// #        #   #          #     # #     #    #    #        #    #  #####   #
// #         # #           #     # #     #    #    #     #  #    #  #   #   #
// #######    #    #######  #####  ######     #     #####    ####   #    #  ######
 
 
EV_GDTCore::EV_GDTCore(BaseSymbol &obj, EVD_GDT_TYPE gdt_type, const std::string &gdt_name ) 
  : BaseSharedObject (), 
    m_parent (obj), 
    m_type (gdt_type),
    m_status (0),
    m_pindatabase (BASE_SHARED_SHMINFO), // 111933 all site write
    m_guidmap(BASE_SHARED_SHMINFO), 
    m_rows (BASE_SHARED_SHMINFO), 
    m_properties (BASE_SHARED_SHMINFO),
    m_operations (BASE_SHARED_SHMINFO),
    m_links (BASE_SHARED_SHMINFO),
    m_gtags (BASE_SHARED_SHMINFO), // 111565 
    m_error_string(),
    m_type_name(gdt_name.c_str(), BASE_SHARED_SHMINFO),
    m_diagram_name(),
    m_uses_sites(SITES_YES),    // default, gdt uses sites for execution
    m_init_fail(GDT_INIT_CTOR), ///< did the gdt fail to initialize? 
    m_bad_pins(0)               ///< did pins not verify because of ab change 123169  
{
  TR_DEBUG2( GDT, BIT_4, 0, "EV_GDTCore::EV_GDTCore(EVO_GDT) = %s, pins= %s", Id(), m_rows.Id() );
}


EV_GDTCore::~EV_GDTCore ()
{
  TR_DEBUG0( GDT, BIT_4, 0, "EV_GDTCore::~EV_GDTCore()" );
  if ( m_error_string.dref ()) m_error_string.free();
  if ( m_diagram_name.dref ()) m_diagram_name.free();
  if ( m_type_name.dref    ()) m_type_name.free();
  int nn = 0, size = m_properties.LargestDefined()+1;
  for ( nn=0; nn<size; nn++ )
    {
      delete m_properties[nn].dref();
      m_properties[nn].SetNull(); 
    }

  size = m_operations.LargestDefined()+1;
  for ( nn=0; nn<size; nn++ )
    {
    delete m_operations[nn].dref();
    m_operations[nn].SetNull(); 
   }
  
  size = m_links.LargestDefined()+1;
  for ( nn=0; nn<size; nn++ )
    {
      delete m_links[nn].dref();
      m_links[nn].SetNull();
    }

  size =  m_pindatabase.LargestDefined()+1;
  for ( nn=0; nn<size; nn++ )
    { 
      delete m_pindatabase[nn].dref();
       m_pindatabase[nn].SetNull();
    }
  
  m_guidmap.Zap();
  m_rows.Zap();
  m_bad_pins = 0;
  
  size = m_gtags.LargestDefined()+1;
  for ( nn=0; nn<size; nn++ )
    {
      delete m_gtags[nn].dref();
      m_gtags[nn].SetNull();
    }
}

 void EV_GDTCore::SetUsesSites( int value )
{
  m_uses_sites = value;  // does this gdt use sites ? 
}

int EV_GDTCore::UsesSites() const
{
  return m_uses_sites;  // does this gdt use sites ? 
}

/// did the gdt initialize fail for some reason 115466  
void EV_GDTCore::SetInitFailed( int value )  
{
  TR_DEBUG3( GDT, BIT_16, 0, "EV_GDTCore::SetInitFailed(%s) was %s in %s",
	     EV_NS(GdtInitStatusStr[value]), EV_NS(GdtInitStatusStr[m_init_fail]), GetTypeName() ); 
  m_init_fail = value;
}

int EV_GDTCore::IsInitFailed() const /// did the gdt initialize fail for some reason 115466  
{
  TR_DEBUG2( GDT, BIT_16, 0, "EV_GDTCore::IsInitFailed () = %s in %s",
	    EV_NS(GdtInitStatusStr[m_init_fail]), GetTypeName() ); 
  
  return m_init_fail;
}

void EV_GDTCore::clear_verify_count()  ///< did pins not verify because of ab change
{
  m_bad_pins = 0;
}

void EV_GDTCore::set_verify_count ( int value )
{
  m_bad_pins = value;
}


// how many rows in the core
int EV_GDTCore::NumRows() const
{
  TR_DEBUG2( GDT, BIT_18, 0, "EV_GDTCore::NumPins() = %d in %s",
	      m_rows.LargestDefined()+1, GetTypeName() );
  return m_rows.LargestDefined()+1; 
}


#if defined(PHASE_EXEC_LIB)
void EV_GDTCore::rtSetRow ( int row, GDTPinId *pinx )  // change row contents, rebuild heirarchy
{
	TR_DEBUG3( GDT, BIT_19 | BIT_12, 0, "EV_GDTCore::rtSetRow (%d, 0x%X) in %s", row, pinx, GetTypeName() );
	if( row < 0 || pinx == NULL ) return; // bad input 
  
	// 115015 fix pin, psr duplicates.
	if ( row >= 0 && row < m_rows.LargestDefined()+1 ) {
		guid remove_me = m_rows[row];  // get the old contents
		TR_DEBUG5( GDT, BIT_19 | BIT_12, 0, "EV_GDTCore::rtSetRow (%d, 0x%X) %s row[%d] = guid%d",
				   row, pinx, GetTypeName(), row, remove_me );
		if ( remove_me != INVALID_GUID ) { // safe to remove
			m_rows[row] = INVALID_GUID; // fix the row for now, may get set later
			int numdb = m_pindatabase.LargestDefined()+1; // remove from database  
			for(int nn(0); nn < numdb; nn++) {
				if (m_pindatabase[nn].dref() && 
					m_pindatabase[nn].dref()->get_guid() == remove_me ) { // found
					GDTPinId *outgoing = m_pindatabase[nn].dref();
					m_pindatabase.Squeeze(nn);
					delete outgoing;
					TR_DEBUG3( GDT, BIT_19, 0, "EV_GDTCore::rtSetRow() %s delete guid%d from pindb[%d]",
							   GetTypeName(), remove_me, nn );
				}
			}

			int numgm = m_guidmap.LargestDefined()+1;
			for(int nn(0); nn < numgm; nn++)  
				if(m_guidmap[nn] == remove_me)
					m_guidmap.Squeeze(nn);
		}
    }

	guid myguid = rtGenerateHeirarchy (pinx); // convert pg_str to pinid heirarchy, update guidmap
	if (myguid > INVALID_GUID) {
		m_rows[row] = myguid; // and replace what was once there
		TR_DEBUG5( GDT, BIT_19 | BIT_12, 0, "EV_GDTCore::rtSetRow (%d, 0x%X) %s sets m_rows[%d] = guid%d",
				   row, pinx, GetTypeName(), row, myguid );
    }
	else {
		TR_DEBUG3( GDT, BIT_19 | BIT_12, 0, "EV_GDTCore::rtSetRow (%d, 0x%X) gh returned guid%d -- failed", row, pinx, myguid );
    }
}
#endif // defined(PHASE_EXEC_LIB)


#if defined(PHASE_EXEC_LIB)
void EV_GDTCore::rtAppendRow ( GDTPinId *pinx )  // append pin to list of pins, build heirarchy
{
	TR_DEBUG3( GDT, BIT_19 | BIT_12, 0, "EV_GDTCore::rtAppendRow(0x%X) %s has %d rows", 
			   pinx, GetTypeName(), m_rows.LargestDefined()+1 );
	if( pinx == NULL ) return; // bad input 

	guid myguid = rtGenerateHeirarchy (pinx); // convert pg_str to pinid heirarchy, update guidmap
	if (myguid > INVALID_GUID) {
		int num = m_rows.LargestDefined()+1; // find the end
		m_rows[num] = myguid; // and tack it on there
		TR_DEBUG4( GDT, BIT_19 | BIT_12, 0, "EV_GDTCore::rtAppendRow(0x%X) %s appends m_rows[%d] = guid%d ", 
				   pinx, GetTypeName(), num, myguid );
    }
	else {
		TR_DEBUG2( GDT, BIT_19 | BIT_12, 0, "EV_GDTCore::rtAppendRow(0x%X) gh returned guid%d -- failed", 
				   pinx, myguid );
    }
}
#endif // defined(PHASE_EXEC_LIB)

void EV_GDTCore::DeleteRow ( int row ) ///< deletes the row at the target location
{
  int nn =0;
  for (nn=0; nn<m_rows.LargestDefined()+1; nn++ )
    TR_DEBUG4( GDT, BIT_19 | BIT_12, 0, 
	       "EV_GDTCore::DeleteRow (%d) %s m_rows[%d] = guid%d", row, GetTypeName(), nn,m_rows[nn] );
  
  if( row < 0 || row > m_rows.LargestDefined() ) return; // bad input 

  TR_DEBUG4( GDT, BIT_19 | BIT_12, 0, "EV_GDTCore::DeleteRow (%d) %s deleting m_rows[%d] = guid%d",
	     row, GetTypeName(), row, m_rows[row] );

  m_rows.Squeeze(row);  // fix the row array

  for (nn=0; nn<m_rows.LargestDefined()+1; nn++ )
    TR_DEBUG4( GDT, BIT_19 | BIT_12, 0, 
	       "EV_GDTCore::DeleteRow (%d) %s end m_rows[%d] = guid%d", row, GetTypeName(), nn, m_rows[nn] );

  EVO_GDT* parent = (EVO_GDT*)GetParent();
  if (parent) 
    {
      TR_DEBUG0( GDT, BIT_18, 0, "EV_GDTCore::DeleteRow() pingroup Notify " );  
      parent->Notify(EV_GDT, EV_INTERTOOL, TOOL_PINGROUP_CHANGE ); // call up the tools
    }
}

GDTPinId *EV_GDTCore::GetRow( int row ) ///< retrieve row contents
{
  if( row < 0 ) return NULL; // bad input 
  TR_DEBUG3( GDT, BIT_18 | BIT_12, 0, "EV_GDTCore::GetRow(%d) = guid%d, 0x%X", row,  m_rows[row], GuidToPin ( m_rows[row]));
  return GuidToPin ( m_rows[row] );
}

const GDTPinId *EV_GDTCore::GetRow( int row ) const ///< retrieve row contents
{
  if( row < 0 ) return NULL; // bad input 
  TR_DEBUG2( GDT, BIT_18 | BIT_12, 0, "EV_GDTCore::GetRow(%d) = 0x%X const", row, GuidToPin ( m_rows[row]));
  return GuidToPin ( m_rows[row] );
}

guid EV_GDTCore::GetRowGuid (int row) const  //  return native row information
{
  if( row < 0 ) return INVALID_GUID; // bad input 
  TR_DEBUG2( GDT, BIT_18 | BIT_12, 0, "EV_GDTCore::GetRowGuid(%d) = %d const", row, m_rows[row]);
  return m_rows[row];
}


#if defined(PHASE_EXEC_LIB)
/// fill out the guid heirarchy for the pin, i.e. unwind pg|pin+PSRs  
// returns base guid
int EV_GDTCore::rtGenerateHeirarchy ( GDTPinId *row_pinid )  
{
	TR_DEBUG3( GDT, BIT_19 | BIT_12, 0,
			   "EV_GDTCore::rtGenerateHeirarchy(0x%X) %s `%s`",
			   row_pinid, GetTypeName(), row_pinid?row_pinid->to_string():"" );
	if ( row_pinid == NULL ) return INVALID_GUID; // bad input 

	// suspect -- use the row_pinid->get_name() to generate a temp pgid
	//
	EV_Pgid xpid = row_pinid->get_pgid(); // get the pgid to extract the single pins
	//

	int pinz = xpid.NumPins(); // how many are in there...
	int maxsite = 0;
	EVD_GdtManager &gdtMgr(EVD_GdtManager::Reference());
	Loadboard *active_adapter(static_cast<Loadboard*>(EV_CURTP->GetActiveLoadboard()));
	if (active_adapter) maxsite = active_adapter->GetMaxSite();

	TR_DEBUG8( GDT, BIT_19 | BIT_12, 0, "EV_GDTCore::rtGenerateHeirarchy(0x%X) pins=%d pgid=%d absites=%d id=%s%s%s%s",
			   row_pinid, pinz, (int)xpid, maxsite,
			   row_pinid->IsPSR() ? "L" : ".",
			   row_pinid->IsPin() ? "P" : ".",
			   row_pinid->IsGroup() ? "G" : ".",
			   row_pinid->IsInstrument() ? "I" : "." );

	// stuff pg/pins/PSRs into the core 
	if ( xpid.IsGroup()) { // create a group pinid
		AllocPin ( row_pinid->get_guid(), row_pinid ); // add entry in pin database
    }
	else if ( row_pinid->IsInstrument() ) { // create an instrument row
		AllocPin ( row_pinid->get_guid(), row_pinid ); // add entry in pin database
    }
  
	for(int nn(0); nn<pinz; nn++) { // unroll pins, PSRs
		EV_Pgid pgid(xpid.GetPgid(nn)); // get a pin pgid      
		if (!pgid.Valid())
			continue;

		TR_DEBUG5( GDT, BIT_19 | BIT_12, 0,
				   "EV_GDTCore::rtGenerateHeirarchy(0x%X) check pin[%d of %d] = pgid %d %s for resource type",
				   row_pinid, nn, pinz, (int)pgid, pgid.GetName() );

		PackagePin *pakpin = EV_CURTP->GetPackagePin(pgid); // unpack PSR entries for a pin
		if (!pakpin)
			continue;

		bool anyRsrc = false; // does a pin have core gdt type in PSRs ?
		std::map<int,bool> siteMap; // Map of resources(sites) to valid GDTs
		for(int mm(1); mm<maxsite+1; mm++) { // determine if pin has any PSRs of the core gdt type
			if ( pakpin->GetTC(mm) != NO_TESTER_CHANNEL ) { //not an empty AB slot location
				bool hasRsrc = false; // does a pin have core gdt type in PSRs ?
				const std::vector<int> gdts(gdtMgr.getGdtsFromResource(pakpin->GetTC(mm)));
				for(int i(0); i<gdts.size() && !hasRsrc; ++i)
					hasRsrc = (gdts[i] == GetType());
				siteMap[mm] = hasRsrc;
				anyRsrc |= hasRsrc;
			}
		}
		if (!anyRsrc) // Nothing of this type, nothing to do.
			continue;

		GDTPinId pinid; // this pgid has 1 or more resources of the gdt type, continue
		pinid.set_ids( pgid.GetName(), pgid, GDT_ANY_SITE, GDT_PIN_RESOURCE, "", NULL ); // make pin
		AllocPin ( pinid.get_guid(), &pinid );  // add pin entry in core
		GDTPinId *hpin = GuidToPin( row_pinid->get_guid() );
		TR_DEBUG5( GDT, BIT_19 | BIT_12, 0,
				   "EV_GDTCore::rtGenerateHeirarchy(0x%X) pin[%d] has core resources, process %s, guid%d=0x%X",
				   row_pinid, nn, pgid.GetName(), row_pinid->get_guid(), hpin );

		// add heirarchy 
		if ( hpin && (row_pinid->get_guid() != pinid.get_guid()) ) { // but dont add self in pin case
			TR_DEBUG2( GDT, BIT_19 | BIT_12, 0,
					   "EV_GDTCore::rtGenerateHeirarchy() %s merging guid%d",
					   hpin->to_string(), pinid.get_guid() );
			hpin->MergePin ( pinid.get_guid() );  // merge instead of add to avoid dups. 115015
		}

		for(std::map<int,bool>::iterator itr(siteMap.begin()); itr!=siteMap.end(); ++itr) {
			int mm(itr->first);
			GDTPinId psrid;
			psrid.set_ids( pgid.GetName(), pgid, mm, pakpin->GetTC(mm), pakpin->GetTCStr(mm), NULL );
			psrid.SetAlien (!itr->second);   
			// do duplicate check ? naw
			AllocPin ( psrid.get_guid(), &psrid ); // add pin entry in core
			hpin = GuidToPin( pinid.get_guid() ); // add heirarchy 

			TR_DEBUG5( GDT, BIT_19 | BIT_12, 0,
					   "EV_GDTCore::rtGenerateHeirarchy(0x%X) pin[%d] site%d guid%d=0x%X",
					   row_pinid, nn, mm, psrid.get_guid(), hpin );

			if (hpin) {
				// dont add PSRs if already added!
				//  hpin->AddPin (psrid.get_guid()); 
				hpin->MergePin (psrid.get_guid()); 
			}
		}
	}

	TR_DEBUG2( GDT, BIT_19 | BIT_12, 0, "EV_GDTCore::rtGenerateHeirarchy(0x%X) returns guid%d",
			   row_pinid, row_pinid->get_guid() );
	return row_pinid->get_guid();
}
#endif // defined(PHASE_EXEC_LIB)


/// allocates a "slot" in the property database
/// @return returns index in m_guidmap array.
int EV_GDTCore::AllocPin(guid myguid, GDTPinId *pinx)  
{
	int num = m_guidmap.LargestDefined()+1;
	for(int nn(0); nn<num; nn++) //check for duplicates in database
		if ( m_guidmap[nn] == myguid ) {
			TR_DEBUG5( GDT, BIT_19, 0, 
					   "EV_GDTCore::AllocPin (%d, 0x%X) %s guidmap has %d entries, guid already present at %d",
					   myguid, pinx, GetTypeName(), num, nn );
			return nn;
		}

	// this guid/pin is new, proceed, add to both at the same index. 
	num = m_pindatabase.LargestDefined()+1;  
	m_guidmap[num] = myguid;  // add to guidmap
	m_pindatabase[num] = new (BASE_SHARED_SHMINFO) GDTPinId ( *pinx );// add to pin database 
	m_pindatabase[num].dref()->set_guid( myguid ); 
	TR_DEBUG4( GDT, BIT_19, 0, "EV_GDTCore::AllocPin (%d, 0x%X) guidmap[%d] allocs for guid%d",
			   myguid, pinx, num, myguid );
	return num;
}


/** this function removes a pin from the database. it is 
    told by the gdt that it this pin is not valid */
void EV_GDTCore::RemovePin ( GDTPinId *pinx )  //  113822 remove pin
{
  TR_DEBUG3( GDT, BIT_8, 0, "EV_GDTCore::RemovePin(0x%X guid%d ) %s",
	     pinx, pinx?pinx->get_guid():0, GetTypeName() );

  int nn = 0, num = m_rows.LargestDefined()+1;
   if ( pinx ) // find its instances in the cores rows, and remove them
    {
      int pinx_guid = pinx->get_guid();
      GDTPinId *searchpin = NULL, *searchchild = NULL;
      int l1 = 0;
      for ( nn=0; nn<num; nn++) // search thru rows
	{   
	  searchpin = GetRow(nn); 
	  if (searchpin)
	    {
	      if ( pinx == searchpin ) //its a row
		{
		  TR_DEBUG4( GDT, BIT_8, 0, "EV_GDTCore::RemovePin(0x%X) %s -- removing m_rows[%d] = guid%d",
			     pinx, GetTypeName(), nn, pinx_guid );
		  DeleteRow (nn); // remove the whole row
		}
	      else // remove from children, grandchildren
		{
		  searchpin->DeletePin( pinx_guid ); // fish for it
		  for ( l1=0; l1<searchpin->NumPins(); l1++)
		    {
		      searchchild = GuidToPin ( searchpin->GetGuid(l1));
		      if (searchchild) // and fish out the offending guid, if present
			searchchild->DeletePin( pinx_guid );
		    }
		}
	    }
	}

      // then take it out of the database
      num = m_pindatabase.LargestDefined()+1;  
      GDTPinId *outgoing = NULL;
      for ( nn=0; nn<num; nn++) // search thru rows
	{
	  if (m_pindatabase[nn].dref()->get_guid() == pinx_guid )
	    {
	      outgoing = m_pindatabase[nn].dref();
	      m_pindatabase.Squeeze(nn);
	      delete outgoing;
	      TR_DEBUG4( GDT, BIT_8, 0, "EV_GDTCore::RemovePin(0x%X) %s  delete guid%d from pindb[%d]",
			 pinx, GetTypeName(), pinx_guid, nn );
	    }
	}
    }
}

guid EV_GDTCore::PinToGuid( const GDTPinId *pinx )  // handles for access to apply database
{
  if ( pinx == NULL) return INVALID_GUID; // bail early
  return pinx->get_guid();
}

GDTPinId* EV_GDTCore::GetPin (int index) 
{
  if (index < 0)
    {
      TR_DEBUG1( GDT, BIT_18, 0, "EV_GDTCore::GetPin(%d) = NULL, bad index", index );
      return NULL;
    }
  TR_DEBUG4( GDT, BIT_18, 0, "EV_GDTCore::GetPin(%d) = 0x%X in %s guid%u",
	     index, m_pindatabase[index].dref(), GetTypeName(),
	     m_pindatabase[index].dref() ? m_pindatabase[index].dref()->get_guid():0 );

  return m_pindatabase[index].dref(); 
}

const GDTPinId* EV_GDTCore::GetPin (int index) const
{
  if (index < 0)
    {
      TR_DEBUG1( GDT, BIT_18, 0, "EV_GDTCore::GetPin(%d) = NULL, bad index", index );
      return NULL;
    }
  TR_DEBUG4( GDT, BIT_18, 0, "EV_GDTCore::GetPin(%d) = 0x%X in %s guid%u",
	     index, m_pindatabase[index].dref(), GetTypeName(),
	     m_pindatabase[index].dref()? m_pindatabase[index].dref()->get_guid():0 );
  return m_pindatabase[index].dref(); 
}

const GDTPinId *EV_GDTCore::GuidToPin( guid handle ) const  // lookup by guid
{
    if(handle == INVALID_GUID) return NULL;

    const GDTPinId* px = NULL;
    int nn = 0, len = m_pindatabase.LargestDefined()+1; // get length of pin_handles array... 
    
    // The previous implementation of search in list was like:
    // for ( nn = 0; nn<len; nn++ )
    // {
    //      if(SomeCondition)
    //           return nn;
    // }
    // That searching method caused the GDT work very slow because it was used
    // VERY intensive.
    // In 99% each call of this "list search" is returning the next of previous call's return
    //
    // This implementation of the "list search" continues search from previous search return position
    // and if not found then starts from the beginning of the list.
    
    int start = CORE_ListSearch_LastState;
    int stop = len;
    if( (start >= len) || (start < 0) ) //SPR 158393
        start = 0;

    while(1)
    {
        for ( nn = start; nn < stop; nn++ ) // walk down pins to find the index that hold the pinid
        {
            px = GetPin(nn);
            if ( px && px->get_guid() == handle )
            {
                CORE_ListSearch_LastState = nn;
                return px;
            }
        }
        if(start == 0)
            break;
        
        start = 0;
        stop = CORE_ListSearch_LastState;
    }
    
    CORE_ListSearch_LastState = 0;
    return NULL;
}

GDTPinId *EV_GDTCore::GuidToPin( guid handle )  // lookup by guid
{
    if(handle == INVALID_GUID) return NULL;

    GDTPinId* px = NULL;
    int nn = 0, len = m_pindatabase.LargestDefined()+1; // get length of pin_handles array... 
    
    int start = CORE_ListSearch_LastState;  //SPR 158393
    int stop = len;
    if( (start >= len) || (start < 0) )
        start = 0;

    while(1)
    {
        for ( nn = start; nn < stop; nn++ ) // walk down pins to find the index that hold the pinid
        {
            px = GetPin(nn);
            if ( px && px->get_guid() == handle )
            {
                CORE_ListSearch_LastState = nn;
                return px;
            }
        }
        if(start == 0)
            break;
        
        start = 0;
        stop = CORE_ListSearch_LastState;
    }
    
    CORE_ListSearch_LastState = 0;
    return NULL;
}  

#define GDT_PIN_LEN 256

const char* EV_GDTCore::GuidToString( guid handle ) const // create string from guid
{
  static char pin_string[GDT_PIN_LEN];
  memset( pin_string, 0, sizeof(pin_string));
  
  const GDTPinId *px = GuidToPin( handle );  // lookup by guid
  if (px)
    {
      if (px->get_site() == GDT_INSTRUMENT_SITE 
	  || px->get_resource() == GDT_GROUP_RESOURCE
	  || px->get_resource() == GDT_PIN_RESOURCE ) 
	sprintf (pin_string, "%s", 
		 px->get_name()?px->get_name():"" );
      else
	sprintf (pin_string, "%s:%d %s", 
		 px->get_name()?px->get_name():"",
		 px->get_site(),
		 px->get_resname()?px->get_resname():"" );
    }
  else sprintf (pin_string, "%s", "" ); 
  return pin_string;
}

boolean EV_GDTCore::IsGuidPin(guid handle) const 
{
  const GDTPinId *px = GuidToPin( handle );
  if (px) return px->IsPin(); 
  return false;
}


/// return all guids
int EV_GDTCore::GetAllGuids( guid targetpin, VIntArray &handles ) const  
{
  const GDTPinId* phand = GuidToPin(targetpin);  // lookup pin by handle
  return GetAllGuids( phand, handles );
}

/// return all editable guids 
int EV_GDTCore::GetEditableGuids( guid targetpin, VIntArray &handles ) const  
{
  const GDTPinId* phand = GuidToPin(targetpin);  // lookup pin by handle
  return GetEditableGuids( phand, handles );
}

/// return editable guids for a site
int EV_GDTCore::GetSiteGuids( guid targetpin, VIntArray &handles, int site ) const 
{
  const GDTPinId* phand = GuidToPin(targetpin);  // lookup pin by handle
  return GetSiteGuids( phand, handles, site );
}

/// return all guids
int EV_GDTCore::GetAllGuids( const GDTPinId* xpin, VIntArray &handles ) const 
{
  if ( xpin )
    {
      xpin->GetAllGuid(handles);
      int nn = 0, num = xpin->NumPins(); // get the whole heirachy
      const GDTPinId* ypin = NULL;
      int mm = 0, mum = 0; // get the whole heirachy
      for ( nn=0; nn<num; nn++) 
	{
	  GetAllGuids ( xpin->GetGuid(nn), handles );
	  if (( ypin = GuidToPin(xpin->GetGuid(nn)) )) // down 1 more level
	    {
	      mum = ypin->NumPins(); 
	      for ( mm=0; mm<mum; mm++) 
		GetAllGuids ( ypin->GetGuid(nn), handles );
	    }
	}
      return true;
    }
  return false;
}

/// fetch all editable guids 
int EV_GDTCore::GetEditableGuids( const GDTPinId* xpin, VIntArray &handles ) const  
{
  if ( xpin )
    {
      xpin->GetEditableGuid(handles);  // do self
      int nn = 0, num = xpin->NumPins(); // get the whole heirachy
      const GDTPinId* ypin = NULL;
      int mm = 0, mum = 0; // get the whole heirachy
      for ( nn=0; nn<num; nn++)
	{
	  GetEditableGuids ( xpin->GetGuid(nn), handles ); // do child pins
	  if (( ypin = GuidToPin(xpin->GetGuid(nn)) )) // down
	    {
	      mum = ypin->NumPins(); 
	      for ( mm=0; mm<mum; mm++) 
		GetEditableGuids ( ypin->GetGuid(nn), handles ); // do grandchildren
	    }
	}
      return true;
    }
  return false;
}

/// fetch editable guids for a site    
int EV_GDTCore::GetSiteGuids( const GDTPinId* xpin, VIntArray &handles, int site ) const 
{
  if ( xpin )
    {
      xpin->GetSiteGuid(handles,site);
      int nn = 0, num = xpin->NumPins(); // get the whole heirachy
      const GDTPinId* ypin = NULL;
      int mm = 0, mum = 0; // get the whole heirachy
      for ( nn=0; nn<num; nn++) 
	{
	  GetSiteGuids ( xpin->GetGuid(nn), handles, site );
	  if (( ypin = GuidToPin(xpin->GetGuid(nn)) )) // down
	    {
	      mum = ypin->NumPins(); 
	      for ( mm=0; mm<mum; mm++) 
		GetSiteGuids ( ypin->GetGuid(nn), handles, site );
	    }
	}
      return true;
    }
  return false;
}

///< return active site guids 116394
int EV_GDTCore::GetActiveGuids( guid targetpin, VIntArray &handles ) const 
{
  const GDTPinId* phand = GuidToPin(targetpin);  // lookup pin by handle
  return GetActiveGuids( phand, handles );
} 

///< return active site guids 116394
int EV_GDTCore::GetActiveGuids( const GDTPinId *xpin, VIntArray &handles ) const 
{
  if ( xpin )
    {
      const GDTPinId* ypin = NULL;
      int mm = 0, mum = 0, nn = 0, num = 0, site = 0;
      ev_SiteInfo asites = EV_CURTP->GetActiveSites();
      for ( site = 1; site < ev_MaxSite+1; site++ )
	{
	  if ( asites.IsSiteSet(site ) )
	    {
	      xpin->GetSiteGuid(handles,site);
	      num = xpin->NumPins(); 
 	      for ( nn=0; nn<num; nn++) 
		{
		  GetSiteGuids ( xpin->GetGuid(nn), handles, site );
		  if (( ypin = GuidToPin(xpin->GetGuid(nn)) ))  
		    {
		      mum = ypin->NumPins(); 
		      for ( mm=0; mm<mum; mm++) 
			GetSiteGuids ( ypin->GetGuid(nn), handles, site );
		    }
		}
	    }
	}
      return true;
    }
  return false;
} 

///< return shown site guids 116394
int EV_GDTCore::GetShownGuids( guid targetpin, VIntArray &handles ) const
{
  const GDTPinId* phand = GuidToPin(targetpin);  // lookup pin by handle
  return GetShownGuids ( phand, handles );
} 

///< return shown site guids 116394
int EV_GDTCore::GetShownGuids( const GDTPinId *xpin, VIntArray &handles ) const  
{
  if ( xpin )
    {
      const GDTPinId* ypin = NULL;
      int mm = 0, mum = 0, nn = 0, num = 0, site = 0;
      ev_SiteInfo asites = EV_CURTP->GetActiveSites();
      ev_SiteInfo vsites = EV_CURTP->GetViewableSites();
      for ( site = 1; site < ev_MaxSite+1; site++ )
	{
	  if ( asites.IsSiteSet(site) && vsites.IsSiteSet(site) )
	    {
	      xpin->GetSiteGuid(handles,site);
	      num = xpin->NumPins(); 
 	      for ( nn=0; nn<num; nn++) 
		{
		  GetSiteGuids ( xpin->GetGuid(nn), handles, site );
		  if (( ypin = GuidToPin(xpin->GetGuid(nn)) ))
		    {
		      mum = ypin->NumPins(); 
		      for ( mm=0; mm<mum; mm++) 
			GetSiteGuids ( ypin->GetGuid(nn), handles, site );
		    }
		}
	    }
	}
      return true;
    }
  return false;
} 




// gui support to color foreground if site data is not uniform. only in 
// site overlaymode? this only relates to PSRs on pins when there are
// more than 1 site. This information is not forwarded to the Pins 
// or Groups.
int EV_GDTCore::SiteDataUniform ( guid targetpin, int property_index ) 
{
  int uniform = True;
  const GDTPinId *phand = GuidToPin(targetpin);  // lookup pin by handle
  if (phand)
    {
      int myid = phand->get_pgid();
      TR_DEBUG4( GDT, BIT_18, 0, "EV_GDTCore::SiteDataUniform(guid%u, %d)=0x%X, pgid %d",
		 targetpin, property_index, phand, myid );
      
      if ( !phand->IsPSR() ) return true; // a group does not care about site differences
      
      const char *str1 = NULL, *str2 = NULL;
      int count = 0, nn = 0, num = m_pindatabase.LargestDefined(); // sort thru pin database
      const GDTPinId *ptest = NULL; // and only use relevant pgid/site psrs.
      GDTPropertyRef* prop = GetProperty (property_index);

      if (prop) // get the property
	str1 = prop->get_any_string( targetpin );  
      
      if (str1 == NULL ) return true; // no string - dont check
      
      for ( nn=0; nn<num; nn++) 
	{
	  ptest = GetPin(nn);  // lookup pin by index
 	  if ( ptest && ptest->get_pgid() == myid && ptest->IsPSR() && ptest->get_site() != phand->get_site() ) 
	    {	      
 	      if (prop) //compare handle data  using the 1st guid as the compare value
		{ 
		  str2 = prop->get_any_string( ptest->get_guid() );
		  if ( str1 && str2 ) // both valid?
		    {  
		      if ( strcmp ( str1, str2 ) != 0 ) // compare the strings
			{
			  uniform = False; 
			  break;  // we found a difference, bail
			}
		    }
		}
	    }
	}
    }
  return uniform;
}

EVD_GDT_TYPE EV_GDTCore::GetType() const 
{
  TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::GetType() = %d as %s",(int)m_type, EV_NS(GetTypeName ()) );
  return m_type;
}

const char* EV_GDTCore::GetTypeName () const 
{
  return static_cast<const char*>(m_type_name);
}

unsigned EV_GDTCore::GetStatus() const
{
  TR_DEBUG1( GDT, BIT_8, 0, "EV_GDTCore::GetStatus = 0x%X", m_status );
  return m_status;
}

BaseSymbol *EV_GDTCore::GetParent() const
{
  return m_parent.dref();
}

 // propagate selected/activated to pinids
void EV_GDTCore::CheckSiteCapabilities( int site, int activated, int selected, int loaded )  
{ 
  GDTPinId *pinx = NULL;
  GDT_SITE_STATUS status = GDT_SITE_XCARE;
  int nn = 0, num = m_pindatabase.LargestDefined() >=0 ? m_pindatabase.LargestDefined()+1 : 0;
  for ( nn=0; nn<num; nn++)
    {
      pinx = GetPin(nn);
      if ( pinx )
	{
	  status = GDT_SITE_XCARE;
	  if ( pinx->get_site() == site ) // only change afflicted sites
	    {
	      if ( loaded == false ) status = GDT_SITE_UNLOADED;
	      else if ( selected == false ) status = GDT_SITE_DESELECTED;
	      else if ( activated == false ) status = GDT_SITE_DEACTIVATED;
	      else
		status = GDT_SITE_GOOD;
	      pinx->SetSiteStatus (status);
	    }
	}
    }
}

void EV_GDTCore::DebugDump (FILE *the_file, unsigned int the_i, const char *subcommand ) const
{ // add more content here
  guid myhandle=0;
  int pp = 0, pm = 0;
  const GDTPinId *pinx = NULL;
   fprintf( the_file, "%sDebugDump of EV_GDTCore %s: %s \n",
            EV_NS( Indent( the_i )),  EV_NS( GetTypeName ()), subcommand?subcommand:"" );
   fprintf( the_file, "%sparent = %p\n", EV_NS( Indent( the_i )),GetParent() );
   fprintf( the_file, "%sstatus = 0x%X\n", EV_NS( Indent( the_i )), m_status );
   fprintf( the_file, "%serror_string = %s\n", EV_NS( Indent( the_i )), EV_NS( (const char*)m_error_string)  );
   fprintf( the_file, "%sdiagram_name = %s\n", EV_NS( Indent( the_i )), EV_NS( (const char*)m_diagram_name )  );
   fprintf( the_file, "%suses_sites = %d\n", EV_NS( Indent( the_i )), UsesSites() );
   fprintf( the_file, "%sIsInitFailed  = %d\n", EV_NS( Indent( the_i )), IsInitFailed() );

   fprintf( the_file, "%sm_rows has %d rows\n", EV_NS( Indent( the_i )), m_rows.LargestDefined()+1);
   pm = m_rows.LargestDefined()+1;
   for ( pp=0; pp<pm; pp++)
     {
       fprintf( the_file, "%sm_rows[%d] = ", EV_NS( Indent( the_i+4 )), pp );
       if (( pinx = GetRow(pp) ))
	 {  
	   fprintf( the_file, "GDTPinId %s p:%d s:%d r:%d %s guid %d, sstat %x, alien %d, hw %d, children = { ",
		    pinx->get_name()?pinx->get_name():"NULL",
		    pinx->get_pgid(),pinx->get_site(),pinx->get_resource(),
		    pinx->get_resname()?pinx->get_resname():"NULL",
		    pinx->get_guid(),
		    (int)pinx->GetSiteStatus(),
		    (int)pinx->IsAlien(),
		    (int)pinx->get_hwtype()
		    );
	   int chd = 0, cpins= pinx->NumPins();
	   for ( chd = 0; chd < cpins; chd++)
	     {
	       fprintf( the_file, "%d ",pinx->GetGuid(chd));
	     }
	   fprintf( the_file, "}\n" );
	 }
       else fprintf( the_file, "NULL\n" );
     }

   fprintf( the_file, "%sm_guidmap has %d elements\n", EV_NS( Indent( the_i )), m_guidmap.LargestDefined()+1);
   pm = m_guidmap.LargestDefined()+1;
   for ( pp=0; pp<pm; pp++)
     {
       fprintf( the_file, "%sm_guidmap[%d] = guid%d\n", EV_NS( Indent( the_i+4 )), pp,m_guidmap[pp] );
     }

   fprintf( the_file, "%sm_pindatabase, %d pins = %s\n", EV_NS( Indent( the_i )), m_pindatabase.LargestDefined()+1, m_pindatabase.Id());
   pm = m_pindatabase.LargestDefined()+1;
   for ( pp=0; pp<pm; pp++)
     {
       fprintf( the_file, "%sm_pindatabase[%d] = ", EV_NS( Indent( the_i+4 )), pp );
       if (( pinx = GetPin(pp) ))
	 {  
	   fprintf( the_file, "GDTPinId %s p:%d s:%d r:%d %s guid %d, sstat %x, alien %d, hw %d\n",
		    pinx->get_name()?pinx->get_name():"NULL",
		    pinx->get_pgid(),pinx->get_site(),pinx->get_resource(),
		    pinx->get_resname()?pinx->get_resname():"NULL",
		    pinx->get_guid(),
		    (int)pinx->GetSiteStatus(),
		    (int)pinx->IsAlien(),
		    (int)pinx->get_hwtype() );
	 }
       else fprintf( the_file, "NULL\n" );
     }

   fprintf( the_file, "%sproperties[%d]= %s\n",  EV_NS( Indent( the_i )),m_properties.LargestDefined()+1, m_properties.Id() );
   int nn=0, ne=0, nm=0, nprop = m_properties.LargestDefined()+1;
   VIntArray dummu;
   for ( nn=0; nn<nprop; nn++) // report property layout
     {
       if (m_properties[nn].dref())
	 {
	   fprintf( the_file, "%sName=%s, ", EV_NS( Indent( the_i+1 )), EV_NS(m_properties[nn].dref()->GetName()) );
	   fprintf( the_file, "T=%s ",  GDTPropertyTypeName( m_properties[nn].dref()->GetType()) );
	   fprintf( the_file, "US=%s ", EV_NS(m_properties[nn].dref()->GetUnitString ()));
	   fprintf( the_file, "TT=%s ", EV_NS(m_properties[nn].dref()->GetToolTip()));
	   fprintf( the_file, "Ed=%s ", m_properties[nn].dref()->getEditable()? "T":"F"); 
	   fprintf( the_file, "Ap=%d ", m_properties[nn].dref()->getApplied( dummu, true ) );
	   fprintf( the_file, "Ck=%s ", m_properties[nn].dref()->getChecked ()? "T":"F");
	   fprintf( the_file, "Dr=%s ", m_properties[nn].dref()->getDirty( dummu, true)? "T":"F");
	   fprintf( the_file, "N=%d\n", m_properties[nn].dref()->numResources() );
	   if (m_properties[nn].dref()->GetType() == GDT_PROPERTY_TYPE_TABLE ) 
	     {
	       int row=0, col = 0; 
	       int rows = m_properties[nn].dref()->get_table_rows (pinx->get_guid()); 
	       int cols = m_properties[nn].dref()->get_table_cols (pinx->get_guid()); 
	       fprintf( the_file, "%sTable = %dx%d for pin %s\n", 
			EV_NS( Indent( the_i+1)), rows, cols, pinx->get_name()?pinx->get_name():"NULL" );
	       for ( row = 0; row < rows; row++ ) 
		 {
		   fprintf( the_file, "%s\trow[%2d] ", EV_NS( Indent( the_i+1 )), row );
		   for ( col = 0; col < cols; col++ ) 
		     {
		       fprintf( the_file, "\t%s(0x%04X) ", 
				m_properties[nn].dref()->get_property_table ( pinx->get_guid(), row,col),
				m_properties[nn].dref()->get_property_tableattr ( pinx->get_guid(), row,col) );
		     }
		   fprintf( the_file, "\n" );
		 }
	     }
	 }
     }
   fprintf( the_file, "\n" );

   for ( nn=0; nn<nprop; nn++)
     {
       if (m_properties[nn].dref())
	 {
	   fprintf( the_file, "%sName=%s, ", EV_NS( Indent( the_i+1 )), EV_NS(m_properties[nn].dref()->GetName()) );
	   fprintf( the_file, "Type=%s, ",  GDTPropertyTypeName( m_properties[nn].dref()->GetType()) );
	   fprintf( the_file, "UnitString=%s, ", EV_NS(m_properties[nn].dref()->GetUnitString ()));
	   fprintf( the_file, "ToolTip=%s\n", EV_NS(m_properties[nn].dref()->GetToolTip()));
	   fprintf( the_file, "%sEditable=%s, ", EV_NS( Indent( the_i+2 )), m_properties[nn].dref()->getEditable()? "True ":"False"); 
	   fprintf( the_file, "Checked=%s, ", m_properties[nn].dref()->getChecked ()? "True ":"False");
	   fprintf( the_file, "Applied=%d, ", m_properties[nn].dref()->getApplied( dummu, true ) );
 	   fprintf( the_file, "Dirty=%s\n", m_properties[nn].dref()->getDirty(dummu, true )? "True ":"False");

	   pm = m_properties[nn].dref()->NumPropertyExists ();
 	   fprintf( the_file, "%sPropertyExists[%d] {\n", EV_NS( Indent( the_i+1 )), pm );
	   for ( pp=0; pp<pm; pp++)
	     {
	       fprintf( the_file, "%s [%d] hwtype %d = %s\n", EV_NS( Indent( the_i+2 )), pp,
			m_properties[nn].dref()->GetExistsHwtype (pp),
			m_properties[nn].dref()->GetExistsState(pp)?"true":"false"  );
	     }

 	   fprintf( the_file, "%s}\n", EV_NS( Indent( the_i+2 ))  );
	   
	   //  pm = m_pindatabase.LargestDefined()+1;
 	   pm = m_properties[nn].dref()->numResources();
	   for ( pp=0; pp<pm; pp++)
	     {
	       myhandle = m_properties[nn].dref()->IndexToGuid(pp);
	       fprintf( the_file, "%sslot[%d] guid%u enum index=%d ap=%d dr=%d vl=%d   data[0]= %s\n", EV_NS( Indent( the_i+3 )), 
			pp,
			myhandle,
			m_properties[nn].dref()->get_pin_enumeration(myhandle),
			m_properties[nn].dref()->get_property_applied(myhandle),
			m_properties[nn].dref()->get_property_dirty(myhandle),
			m_properties[nn].dref()->get_property_valid(myhandle),
			m_properties[nn].dref()->get_any_string(myhandle)?m_properties[nn].dref()->get_any_string(myhandle):"NULL" );
	     }
	   if (subcommand == NULL ) 
	     {
	       fprintf( the_file, "%sNumEnums=%d\n", EV_NS( Indent( the_i+2 )), m_properties[nn].dref()->numEnumerations());
	       nm = m_properties[nn].dref()->numEnumerations();
	       GDTEnumRef *erx = NULL;
	       int el=0, em = 0;
	       for ( ne=0; ne<nm; ne ++)
		 {
		   erx = m_properties[nn].dref()->getEnumeration(ne);
		   fprintf( the_file, "%sEnum[%d]=%p %s\n",EV_NS( Indent( the_i+3 )), ne, erx, erx?erx->get_name():"unnamed" );
		   if (erx)
		     {
		       em = erx->num_elements();
		       for ( el=0; el<em; el++)
			 fprintf( the_file, "%s[%d]=%s\n",EV_NS( Indent( the_i+4 )), el, erx->get_element(el)? erx->get_element(el) :"unnamed" );
		     }
		   
		 }
	     }    
	 }
     }
   
   fprintf( the_file, "%soperations[%d] = %s\n", EV_NS( Indent( the_i )), m_operations.LargestDefined()+1, m_operations.Id() );

   fprintf( the_file, "%slinks[%d] = %s\n", EV_NS( Indent( the_i )), m_links.LargestDefined()+1, m_links.Id() );    fprintf( the_file, "%sgtags[%d] = %s\n", EV_NS( Indent( the_i )), m_gtags.LargestDefined()+1, m_gtags.Id() );   

   // Print each link content.
   int ll = 0, lmax = NumLinks();
   for (ll=0; ll<lmax; ll++) {
	   fprintf( the_file, "%slink[%d] = name %s\n", EV_NS( Indent( the_i )), ll, EV_NS( GetLinkName(ll)) );
	   fprintf( the_file, "%slink[%d] = tab %s\n", EV_NS( Indent( the_i )), ll, EV_NS( GetLinkTab(ll)) );
	   fprintf( the_file, "%slink[%d] = display %s\n", EV_NS( Indent ( the_i )), ll, EV_NS( GetLinkDisplay(ll)) );
	   fprintf( the_file, "%slink[%d] = hwtype %d\n", EV_NS( Indent ( the_i )), ll,  GetLinkHwtype(ll) );
   }
}

void EV_GDTCore::DebugDump__vtl (FILE * the_file, unsigned int the_i, const char * ) const 
{
   fprintf( the_file, "%sDebugDump__vtl of EV_GDTCore %s:\n",
            EV_NS( Indent( the_i )),  EV_NS( GetTypeName ()) );
#ifdef NOTTHISONE_USETEHOTHER
 
#endif
}


#if defined(PHASE_EXEC_LIB)
boolean EV_GDTCore::rtExecute ()
{
  // lookup parent index in testprog
  EVO_GDT *parent = (EVO_GDT *)GetParent();
  int gdtindex = GetType(); // there is (now) a static array of gdts indexed by type.

  if(parent) 
    TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::rtExecute() cmd = %s, arg = %d PHASE_EXEC_LIB", 
	       EV_NS( GdtExecCommandName(parent->get_execute_command())), parent->get_execute_arg1() );
  
    TR_DEBUG2( GDT, BIT_11, 0, "**debug EV_GDTCore::rtExecute() cmd = %s, arg = %d PHASE_EXEC_LIB", 
	       EV_NS( GdtExecCommandName(parent->get_execute_command())), parent->get_execute_arg1() );

  EVD_GdtManager &gdtManager(EVD_GdtManager::Reference());
  // lookup virtual  memory instrument object
  EVD_GDTInstrument* instrument = NULL;
  if ( gdtindex >= 0 )
    {
      instrument = gdtManager.getGdt( GetType() );  // the type is the index into this array
      TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::rtExecute() got instrument[%d] = 0x%X", 
		 GetType(), instrument );
    }

  TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::rtExecute() instruments[%d]=0x%X", 
	      GetType(), instrument );
  
  if ( !( parent->get_execute_command() == GDT_EXEC_INITIALIZE
	  || parent->get_execute_command() == GDT_EXEC_DISCOVERY )
       &&  NumRows() == 0 )
    {
      TR_DEBUG2( GDT, BIT_8, 0,
		 "EV_GDTCore::rtExecute() instruments[%d]=0x%X, not init, no rows, dont execute.", 
		 GetType(), instrument );
	
      if ( instrument == NULL) 
	SetInitFailed (GDT_INIT_FAIL);

      return FALSE;
    }

  switch ( parent->get_execute_command() )
    {
    case GDT_EXEC_PROPERTY_TO_APPLY : // move GDT changed data into Core memory 
      ExecPropertyToApply(instrument);
      break;
    case GDT_EXEC_APPLY_TO_PROPERTY : // move Core Apply data into the GDT
      ExecApplyToProperty(instrument); 
      break;
    case GDT_EXEC_CHECK_PROPERTY : // move Property Check data into the GDT
      ExecCheckToProperty(instrument); 
      break;
    case GDT_EXEC_PROPERTY_TO_STORED : // get fresh GDT data, move it into Core stored memory
      ExecPropertyToStored(instrument); 
      break;
    case GDT_EXEC_STORED_TO_PROPERTY : // broadcast Core stored data into Core Apply memory 
      ExecStoredToProperty (instrument);  // and into the GDT 
      break;
    case GDT_EXEC_DISCOVERY:
    case GDT_EXEC_INITIALIZE:  // Conditions change, learn GDT configuration, send it to Core Memory
      {
	if ( gdtindex >= 0 )
	  {
	    if ( instrument == NULL ) // no instrument, create it
	      {
		// hook it up into the evtc cache array...
		instrument = ExecInitializeInstrument();
		TR_DEBUG1( GDT, BIT_8, 0, "EV_GDTCore::rtExecute() create instruments=0x%X ", 
			   instrument );
		
		gdtManager.stuffGdt( GetType(), instrument);
		TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::rtExecute() create instruments[%d] = 0x%X", 
				   GetType(), gdtManager.getGdt(GetType()));
	      }

	    if ( instrument )
	      {
		if (  instrument->num_properties() == 0      // it has no contents, has it not been  
		      && instrument->num_operations() == 0)   // initialized yet?
		  {
		    TR_DEBUG0( GDT, BIT_8, 0, "EV_GDTCore::rtExecute() do Initialize()" );
		    instrument->Initialize(); // call gdt initialize to create content

		    if ( instrument->num_properties() == 0    // if it still doesnt have contents, 
			 && instrument->num_operations() == 0) // then there is a problem, stop using this gdt. 115466
		      SetInitFailed (GDT_INIT_FAIL);
		    else SetInitFailed (GDT_INIT_PASS);
		  }
	      }
	    else // no instrument! this is bad...
	      {
		TR_DEBUG0( GDT, BIT_8, 0, "EV_GDTCore::rtExecute() do Initialize(), no instrument, fail." );
		SetInitFailed (GDT_INIT_FAIL);
	      }

	    // and talk turkey
	    ExecLearnInstrument(instrument);

	    if ( TR_DEBUG ( GDT, BIT_18, 0 ) ) // used for debug 9/22/06 VG
		{
			const std::vector<int> gdtIds(gdtManager.getGdtIds());
			for(std::vector<int>::const_iterator itr(gdtIds.begin()); itr != gdtIds.end();  ++itr)
				TR_DEBUG3( GDT, BIT_18, 0, " gdtManager[%d] %s = 0x%X", 
						   *itr, 
						   gdtManager.getGdtName(*itr).c_str(),
						   gdtManager.getGdt(*itr));  
		}
	  }
      }
      break;
    case GDT_EXEC_DO_OPERATION :  // call the indexed operation method in the GDT
      ExecDoOperation ( instrument, parent->get_execute_arg1() );
      break;                      // then resync GDT data into Core memory
    case GDT_EXEC_DO_LINK :       // 
      ExecDoLink ( instrument, parent->get_execute_arg1() );
      break;
    case GDT_EXEC_PRE : // pre site execution 111933
      PreExecute(instrument);  
      break;
    case GDT_EXEC_POST : // post site execution 111933
      PostExecute(instrument);  
      break;
    case GDT_EXEC_VERIFY_PINS : // add pgid validate action, to counter loadboard changes
      ExecVerifyPins(instrument);  
      break;
    case GDT_EXEC_NONE : // do nothing
    default :
      break;
    }

  TR_DEBUG0( GDT, BIT_8, 0, "EV_GDTCore::rtExecute() done, return FALSE" );

  return FALSE;
}
#endif // defined(PHASE_EXEC_LIB)


void EV_GDTCore::SetErrorString ( const char *str )
{
  TR_DEBUG1( GDT, BIT_20, 0, "EV_GDTCore::SetErrorString() = %s", str?str:"NULL" );
  m_error_string.strcpy(str, BASE_SHARED_SHMINFO); 
  EVO_GDT* parent = (EVO_GDT *)GetParent();
  if (parent && str)
    parent->AppendErrorString (str);
}

// property access 
int EV_GDTCore::NumProperties(void) const
{
  TR_DEBUG1( GDT, BIT_20, 0, "EV_GDTCore::NumProperties() = %d", m_properties.LargestDefined()+1 );
  return m_properties.LargestDefined()+1; 
} 

const char* EV_GDTCore::GetPropertyName(int nn) 
{
  if (nn < 0) return NULL;
  GDTPropertyRef* px = m_properties[nn].dref();
  if ( px )
    return px->GetName();
  return NULL; 
}

int EV_GDTCore::GetPropertyIndex(const char* str ) 
{
  if (str == NULL ) return -1; 
  GDTPropertyRef* px = NULL; 
  int nn=0, nmax = m_properties.LargestDefined()+1;
  for ( nn=0; nn<nmax; nn++)
    {
      px = m_properties[nn].dref();
      if (px)
	if ( px->GetName() )
	  if ( strcmp ( str, px->GetName()) == 0 ) return nn;
    }
  return -1;
}

GDTPropertyRef* EV_GDTCore::GetProperty (unsigned nn)
{
  return m_properties[nn].dref();
}

GDTPropertyRef* EV_GDTCore::ObtainProperty (unsigned nn )
{ 
  GDTPropertyRef* px = m_properties[nn].dref();
  if (px == NULL )
    {
      m_properties[nn] = new (BASE_SHARED_SHMINFO) GDTPropertyRef;
      px = m_properties[nn].dref();
    }
  TR_DEBUG2( GDT, BIT_20, 0, "EV_GDTCore::ObtainProperty(%d) = 0x%X",  nn, px );
  return px; 
}

int EV_GDTCore::GetOperationIndex (const char* str )
{
  if (str == NULL ) return -1; 
  GDTOperationRef * ox = NULL; 
  int nn=0, nmax = m_operations.LargestDefined()+1;
  for ( nn=0; nn<nmax; nn++)
    {
      ox = m_operations[nn].dref();
      if (ox)
	if ( ox->get_name() )
	  if ( strcmp ( str, ox->get_name()) == 0 ) return nn;
    }
  return -1; 
} 

int EV_GDTCore::NumLinks(void) const 
{
  TR_DEBUG1( GDT, BIT_20, 0, "EV_GDTCore::NumLinks() = %d", m_links.LargestDefined()+1);
  return m_links.LargestDefined()+1;
}

int EV_GDTCore::GetLinkIndex(const char* str) const
{ 
  if (str == NULL ) return -1;  // WRONG - this should return a -1 for not found
  GDTLinkRef *lx = NULL; 
  int nn=0, nmax =  m_links.LargestDefined()+1;
  for ( nn=0; nn<nmax; nn++)
    {
      lx = m_links [nn].dref();
      if (lx)
	if ( lx->get_name() )
	  if ( strcmp ( str, lx->get_name()) == 0 ) return nn;
    }
  return -1;
}

const char* EV_GDTCore::GetLinkName(int nn) const
{
  if ( nn < 0 ) return NULL;
  GDTLinkRef *lx = m_links[nn].dref(); 
  if (lx)
    return lx->get_name();
  return NULL; 
}

const char* EV_GDTCore::GetLinkDisplay(int nn ) const
{
  if ( nn < 0 ) return NULL;
  GDTLinkRef *lx = m_links[nn].dref(); 
  if (lx)
    return lx->get_link();
  return NULL; 
}

//  115248 get tab label by link index
const char* EV_GDTCore::GetLinkTab(int nn ) const
{
  if ( nn < 0 ) return NULL;
  GDTLinkRef *lx = m_links[nn].dref(); 
  if (lx)
    return lx->get_tab();
  return NULL; 
}

int EV_GDTCore::GetLinkHwtype(int nn) const  // 126603
{
  if ( nn < 0 ) return GDT_NULL_HANDLE; // -1 
  GDTLinkRef *lx = m_links[nn].dref(); 
  if (lx)
    return lx->get_hwtype();

  return GDT_NULL_HANDLE; 
}

int EV_GDTCore::NumGtags(void) const  
{
  TR_DEBUG1( GDT, BIT_20, 0, "EV_GDTCore::NumGtags() = %d", m_gtags.LargestDefined()+1);
  return m_gtags.LargestDefined()+1;
}

GDTGTagRef* EV_GDTCore::GetGtag (unsigned nn ) 
{
  return m_gtags[nn].dref();
}

GDTGTagRef* EV_GDTCore::ObtainGtag (unsigned nn )
{
  GDTGTagRef *lx = m_gtags[nn].dref();
  if (lx == NULL)
    {
      m_gtags[nn] = new (BASE_SHARED_SHMINFO) GDTGTagRef;
      lx = m_gtags[nn].dref();
    }
  return lx;
}


// move data around in gdt
#if PHASE_EXEC_LIB

void EV_GDTCore::ExecVerifyPins (EVD_GDTInstrument *myvmi) 
{ 
  char buffer[1024];
  int bad_flag = 0;
  EVO_GDT *parent = (EVO_GDT *)GetParent();
  memset (buffer, 0, sizeof(buffer));
  if (parent && myvmi)
    {
      // check all of the pgids used by this core, if they dont verify,
      // reload the whole GDT
      clear_verify_count();
      
      // get the rows, and get the pgids per row and feed them into EVe_VerifyPinGroup()      
      int nrx = 0, nres = NumRows();
      GDTPinId *ipinx = NULL; 
      TR_DEBUG2( GDT, BIT_9, 0, "EV_GDTCore::ExecVerifyPins(%p) %d rows", myvmi, nres );
      for ( nrx = 0; nrx< nres; nrx++ ) // look at all pins (backwards)
	{
	  ipinx = GetRow(nrx);
	  if(ipinx)
	    {
 	      if ( IS_PIN(ipinx->get_pgid()) || IS_PGID(ipinx->get_pgid()) ) // its a real pin/group
		{
		  if ( !EVe_VerifyPinGroup(ipinx->get_pgid()) )
		    {
		      sprintf ( buffer, "Pingroup %s is not currently valid.", EV_NS(ipinx->get_name()) );
		      SetErrorString(buffer); // accumulate bad pingroups
		      bad_flag++;
		    }
 		}
	      TR_DEBUG3( GDT, BIT_9, 0, "EV_GDTCore::ExecVerifyPins() row[%d] pgid %d, bf = %d",
			 nrx, (int)ipinx->get_pgid(), bad_flag );
	    }
	}
    }
  
  if (bad_flag > 0)
    {
      if (parent)
	parent->SetFreeze(FROZEN_GDT); // and freeze the gdt.
    }
  
  set_verify_count (bad_flag);
  TR_DEBUG2( GDT, BIT_9, 0, "EV_GDTCore::ExecVerifyPins(%X) bad_flag = %d", myvmi, bad_flag );
}

void EV_GDTCore::PreExecute (EVD_GDTInstrument *myvmi) 
{ 
  EVO_GDT *parent = (EVO_GDT *)GetParent();
  if (parent && myvmi)
    {
      int esite = parent->get_execute_site();
      TR_DEBUG2( GDT, BIT_9, 0, "EV_GDTCore::PreExecute (%X) esite = %d", myvmi, esite );
    }
}

// due to change in procedure to execute gdts by site, we need
// a place to handle cleaup of states and statuses outsite of
// the site execution.
void EV_GDTCore::PostExecute (EVD_GDTInstrument *myvmi)
{ 
  EVO_GDT *parent = (EVO_GDT *)GetParent();
  if (parent && myvmi) 
    {
      int esite = parent->get_execute_site();
      TR_DEBUG2( GDT, BIT_9, 0, "EV_GDTCore::PostExecute (%X) esite = %d", myvmi, esite );
      int nn = 0, numprop = myvmi->num_properties();
      EVD_GDTProperty *gprop = NULL;
      GDTPropertyRef* sprop = NULL;  

      for ( nn=0; nn<numprop; nn++)
	{
	  gprop = myvmi->get_property(nn);
	  if (gprop)
	    {
	      gprop->reset_status (PROPERTY_DIRTY_CHECK); // reset this too
	      gprop->reset_status (PROPERTY_DIRTY_GET );
	      gprop->reset_status (PROPERTY_DIRTY_APPLY);
	      sprop = GetProperty (nn);
	      if (sprop)
		{
		  sprop->setEditable ( gprop->get_state() & PROPERTY_STATE_EDITABLE ); // copy editable state
		  sprop->setChecked ( gprop->get_state() & PROPERTY_STATE_CHECKED ); // copy Checked start
		}
	    }
	}
       myvmi->clear_status();
      TR_DEBUG2( GDT, BIT_9, 0, "EV_GDTCore::PostExecute (%X) esite = %d Done", myvmi, esite );
    }
}

// this is the inital data transfer from the GDT into shared memory.
// from here, the shared memory starts to mirror the composition
// of the GDT, so the gui can start display valid contents.
// myvmi = my virtual memory instrument, i.e. the gdt that lives in evtc.
void EV_GDTCore::ExecLearnInstrument(EVD_GDTInstrument *myvmi) 
{ 
  EVO_GDT *paren = (EVO_GDT *)GetParent(); // get parent 
  if ( myvmi && paren ) // transfer all data into sm class
    {
      int esite = paren->get_execute_site();
      int nn = 0, num = myvmi->num_properties();
      VIntArray db_handles (INVALID_GUID);  // array of guids to process
       
      TR_DEBUG5( GDT, BIT_8, 0, 
		 "EV_GDTCore::ExecLearnInstrument(0x%X) %s rows = %d, site = %d, properties = %d", 
		 myvmi, GetTypeName(), NumRows(), esite, num );
      
      // 113822 walk thru and validate resources(pins) in the core vs gdt
      // 0 == resource is ok, > 0 there is a problem, remove pin from core pin list.
      int nrx = 0, nres = NumRows();
      GDTPinId *ipinx = NULL; 
      for ( nrx = nres-1; nrx >= 0; nrx-- ) // look at all pins (backwards)
	{
	  ipinx = GetRow(nrx);
	  if(ipinx)
	    {
	      if (  ( ipinx->IsPSR() || ipinx->IsInstrument() )
		  && ! myvmi->IsPinIdValid ( ipinx->get_resource() ) )
		{
		  TR_DEBUG2( GDT, BIT_9, 0, 
			     "EV_GDTCore::ExecLearnInstrument() deleting row[%d] resource %d failed", 
			     nrx, ipinx->get_resource() );
		  RemovePin ( ipinx ); // gdt says there is something wrong with the pin
		}
	    }
	}

      // the pins are known to the system GDT mirror object. The GDT is 
      // always passed the pins which are needed for a given operation.
      
      EVD_GDTPinIdArray *pinxs = new EVD_GDTPinIdArray; 
      int mm=0, msite=0, nrows = NumRows();
      GDTPinId *px = NULL;

      TR_DEBUG5( GDT, BIT_8, 0, 
		 "EV_GDTCore::ExecLearnInstrument(0x%X) myvmi properties%d rows%d, status=0x%X esite %d", 
		 myvmi, num, nrows, myvmi?myvmi->get_status() : 0, esite );

      if ( nrows > 0 )
	{ // do it site-less for now. should be sited + instruments (site 0)
          UpdateActivePins();
 	  for ( nn=0; nn< nrows; nn++)  
	    {
 	      GetSiteGuids( GetPin(nn), db_handles, esite );
	    }

	  // do it site-less for now. should be sited + instruments (site 0)
 	  for ( nn=0; nn< db_handles.LargestDefined()+1; nn++)  
	    {
	      px = GuidToPin( db_handles[nn] ); 
	      if ( px )
		{
                  if (!px->IsActive())
                  {
                      db_handles.Squeeze(nn--);
                      continue;
                  }
                  pinxs->add_pin( px->get_name(), px->get_pgid(), px->get_site(), px->get_resource(), px->get_hwtype() );
                  TR_DEBUG7( GDT, BIT_8, 0, 
                             "EV_GDTCore::ExecLearnInstrument() encode pin[%d] as { %s %d %d %d %s guid %d }", 
                             nn, EV_NS(px->get_name()), px->get_pgid(), px->get_site(), px->get_resource(),
                             EV_NS(px->get_resname()), px->get_guid() );
                }
	    }
	  
	}
      
      nrows = pinxs->get_num(); // now we only operate on the number of pinhandles that are used.  
      if ((nrows == 0) && UsesSites()) // if there are no channels and this is a GDT that uses channels, exit.
      {
          if (pinxs)
              delete pinxs;
          return;
      }
      
      TR_DEBUG4( GDT, BIT_8, 0, "EV_GDTCore::ExecLearnInstrument(0x%X), %d properties, %d guids, esite %d",
		 myvmi, num, nrows, esite );
      
      // retrieve properties loop, the number of properties is retrieved from
      // the GDT, and the system mirror creates and copies the contents of
      // the properties.
      GDTPropertyRef* lpr = NULL; 
      for ( nn=0; nn<num; nn++)  // learn properties
	{
	  lpr = ObtainProperty (nn); // obtain = return if created, otherwise create it.
	  if (lpr) // preserve unapplied edits or there will be heck to pay
	    {       // though it should only apply on a gdt re-load... 
	      EVD_GDTProperty *vmprop = myvmi->get_property (nn);
	      if (vmprop) // get the GDT property to copy...
		{
		  TR_DEBUG4( GDT, BIT_8, 0, 
			     "EV_GDTCore::ExecLearnInstrument(0x%X), prop[%d] sm=0x%X, vm=0x%X",
			     myvmi, nn, lpr, vmprop );
		  lpr->SetName ( vmprop->get_name() );
		  lpr->SetType( vmprop->get_type() );
		  lpr->setEditable ( vmprop->get_state() & PROPERTY_STATE_EDITABLE );
		  lpr->setChecked ( vmprop->get_state() & PROPERTY_STATE_CHECKED );

		  if ( lpr->GetType() == GDT_PROPERTY_TYPE_ENUM || lpr->GetType() == GDT_PROPERTY_TYPE_TABLE )
		    {
		      int ne = 0, nue = 0, ee = 0, enx = vmprop->num_enums(); // how many enums? 111929
		      EVD_GDTEnumeration *ex = NULL;

		      TR_DEBUG3( GDT, BIT_8, 0, 
				 "EV_GDTCore::ExecLearnInstrument(0x%X), prop[%d] vm has %d enums to copy",
				 myvmi, nn, enx );

		      for ( ee=0; ee<enx; ee++ ) // copy them all
			{
			  ex = vmprop->get_enumeration(ee); // get enum object
			  if (ex)  
			    {  
			      lpr->setEnum ( ex->get_name(), ee );  // create system enum container
			      nue = ex->get_num(); // how many elements
			      lpr->zapEnum(ee);   // clear out old data
			      for ( ne=0; ne<nue; ne++ ) // copy elements into system object
				lpr->setEnumElement (ne, ex->get_element_name(ne), ee );
			      ex->clear_status(); // were done, clear the dirty flag 
			    }
			}
		    }
                    // copy property exists records
                    int num_property_exists = vmprop->num_property_exists();
                    for (int pe = 0; pe < num_property_exists; pe++)
                    {
                        int hwtype = vmprop->get_exists_hwtype(pe);
                        int exists = vmprop->get_property_exists(hwtype);
                        lpr->SetPropertyExists(hwtype, exists);
                    }
		}
	    }
	}
      
      int vv = 0, vnum = 0, emax = myvmi->num_operations (); 
      // retrieve ops 
      EVD_GDTOperation *vm_op = NULL;
      GDTOperationRef *sm_op = NULL;
      for (nn=0; nn<emax; nn++)
	{
	  sm_op = m_operations[nn].dref();  //  get sm version 
	  if ( sm_op == NULL ) // do obtain operation 
	    {
	      m_operations[nn] = new (BASE_SHARED_SHMINFO) GDTOperationRef;
	      sm_op = m_operations[nn].dref();
	      TR_DEBUG3( GDT, BIT_8, 0, 
			 "EV_GDTCore::ExecLearnInstrument(0x%X), create operation[%d] sm=0x%X",
			 myvmi, nn, sm_op  );
	    }
	  vm_op = myvmi->get_operation(nn); // get vm version 
	  if ( sm_op && vm_op )
	    {
	      TR_DEBUG4( GDT, BIT_8, 0, 
			 "EV_GDTCore::ExecLearnInstrument(0x%X), operation[%d] sm=0x%X, vm=0x%X",
			 myvmi, nn, sm_op, vm_op );
	      sm_op->set_name( vm_op->get_name()); // do name
	    }
	}      
      
      // retrieve links
      EVD_GDTLink *vm_link = NULL;
      GDTLinkRef *sm_link = NULL;
      emax = myvmi->num_links(); 
      for (nn=0; nn<emax; nn++)
	{
	  sm_link = m_links[nn].dref();  // get sm version 
	  if ( sm_link == NULL ) // do obtain operation 
	    {
	      m_links[nn] = new (BASE_SHARED_SHMINFO) GDTLinkRef;
	      sm_link = m_links[nn].dref();
	      TR_DEBUG3( GDT, BIT_8, 0, 
			 "EV_GDTCore::ExecLearnInstrument(0x%X), create link[%d] sm=0x%X",
			 myvmi, nn, sm_link );
	    }
	  vm_link = myvmi->get_link (nn); // get vm version 
	  if ( sm_link && vm_link )
	    {
	      TR_DEBUG4( GDT, BIT_8, 0, 
			 "EV_GDTCore::ExecLearnInstrument(0x%X), link[%d] sm=0x%X, vm=0x%X",
			 myvmi, nn, sm_link, vm_link  );
	      sm_link->set_name( vm_link->get_name()); // do name
	      sm_link->set_link( vm_link->get_link()); // do link
	      sm_link->set_tab( vm_link->get_tab()); // do tab
	      sm_link->set_hwtype( vm_link->get_hwtype()); // do hwtype 126603
	    }
	}

      if (pinxs)
	delete pinxs;
    }
}

//
void EV_GDTCore::UpdateActivePins()
{
    if(Site0_Done) // Execute only once for all sites   //SPR 158393
        return;
    
    VIntArray db_handles (INVALID_GUID);  // array of guids to process
    GDTPinId *px;
    int nrows = NumRows();
    if ( nrows > 0 )
    {
        for ( int nn=0; nn< nrows; nn++)  
        {
            GetAllGuids( GetPin(nn), db_handles );
        }
        
        for ( int nn=0; nn< db_handles.LargestDefined()+1; nn++)  
        {
            px = GuidToPin( db_handles[nn] ); 
            if ( px )
                px->SetActive();
        }
    }
}

void EV_GDTCore::GdtToGlobal(EVD_GDTInstrument *myvmi) 
{ 
  TR_DEBUG1( GDT, BIT_8, 0, "EV_GDTCore::GdtToGlobal (0x%X)",  myvmi );
  if ( myvmi ) // transfer all data into sm class
    {
      int nn = 0, num = myvmi->num_properties();
      TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::GdtToGlobal (0x%X), status = 0x%X", 
		 myvmi, myvmi->get_status()  );
      
      if ( myvmi->get_status() & GDT_DIRTY_ERROR )  // error string has changed
	{
	  TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::GdtToGlobal (0x%X), error str = %s",
		     myvmi, myvmi->get_error_string()? myvmi->get_error_string() : "NULL"  );
	  SetErrorString( myvmi->get_error_string() );
	}

      int vv = 0, vnum = 0, emax = 0; 
      
      if (myvmi->get_status() & GDT_DIRTY_OPERATION ) // retrieve ops 
	{
	  EVD_GDTOperation *vm_op = NULL;
	  GDTOperationRef *sm_op = NULL;
	  emax = myvmi->num_operations (); 
	  TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::GdtToGlobal (0x%X), %d operations ",  myvmi, emax );
	  for (nn=0; nn<emax; nn++)
	    {
	      vm_op = myvmi->get_operation(nn); // get gdt version 
	      if (vm_op)  // has it valid?
		{
		  sm_op = m_operations[nn].dref();  //  get system version 
		  if ( sm_op == NULL ) // do obtain operation 
		    {
		      m_operations[nn] = new (BASE_SHARED_SHMINFO) GDTOperationRef;
		      sm_op = m_operations[nn].dref();
		    }
		  if ( sm_op && vm_op )
		    {
		      TR_DEBUG4( GDT, BIT_8, 0, 
				 "EV_GDTCore::GdtToGlobal(0x%X), operation[%d] sm=0x%X, vm=0x%X",
				 myvmi, nn, sm_op, vm_op );
		      sm_op->set_name( vm_op->get_name() ); // do name
		    }
		}
	    }      
	}

      if (myvmi->get_status() & GDT_DIRTY_LINK )   // retrieve links
	{
	  EVD_GDTLink *vm_link = NULL;
	  GDTLinkRef *sm_link = NULL;
	  emax = myvmi->num_links(); 
	  TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::GdtToGlobal (0x%X), %d links",  myvmi, emax );
	  for (nn=0; nn<emax; nn++)
	    {
	      vm_link = myvmi->get_link (nn); // get vm version 
	      sm_link = m_links[nn].dref();  // get sm version 
	      if ( sm_link == NULL ) // do obtain operation 
		{
		  m_links[nn] = new (BASE_SHARED_SHMINFO) GDTLinkRef;
		  sm_link = m_links[nn].dref();
		}
	      if ( sm_link && vm_link )
		{
		  TR_DEBUG4( GDT, BIT_8, 0, 
			     "EV_GDTCore::GdtToGlobal (0x%X), link[%d] sm=0x%X, vm=0x%X",
			     myvmi, nn, sm_link, vm_link  );
		  sm_link->set_name( vm_link->get_name()); // do name
		  sm_link->set_link( vm_link->get_link()); // do link
		  sm_link->set_tab( vm_link->get_tab()); // do tab
		  sm_link->set_hwtype( vm_link->get_hwtype()); // do hwtype 126603
		}
	    }
	}
    
      if ( myvmi->get_status() & GDT_DIRTY_GRAPHIC ) // gtag support 111565
	{	   // only do this for the selected "diagram" core(+pin?)
	  EVO_GDT *paren = (EVO_GDT *)GetParent(); // get parent 
	  TR_DEBUG2( GDT, BIT_8, 0, 
			 "EV_GDTCore::GdtToGlobal (0x%X) GDT_DIRTY_GRAPHIC paren=0x%X", 
			 myvmi, paren );
	  if ( paren ) // transfer all data into sm class
	    {
	      int dcore = paren->get_diagram_core(); // diagram is from this row
	      TR_DEBUG4( GDT, BIT_8, 0, 
			 "EV_GDTCore::GdtToGlobal (0x%X) doing GdtToGtags for core[%d] 0x%X==0x%X", 
			 myvmi, dcore, paren->GetGDT (dcore), this );
	      
	      if ( paren->GetGDT (dcore) == this )  // we are the diagram core
		{                    // only do this for the selected "diagram" 
		  TR_DEBUG2( GDT, BIT_8, 0, 
			     "EV_GDTCore::GdtToGlobal (0x%X) doing GdtToGtags for core [%d]", 
			     myvmi, dcore);
		  GdtToGtags(myvmi); 
		}
	    }
	}
    }
}

void EV_GDTCore::ExecPropertyToApply(EVD_GDTInstrument *myvmi ) 
{
  TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::ExecPropertyToApply(0x%X) myvmi status=0x%X", 
	     myvmi , myvmi?myvmi->get_status() : 0 );

  TR_DEBUG2( GDT, BIT_11, 0, "**debug EV_GDTCore::ExecPropertyToApply(0x%X) myvmi status=0x%X", 
	     myvmi , myvmi?myvmi->get_status() : 0 );

  EVO_GDT *paren = (EVO_GDT *)GetParent(); // get parent 
  if ( myvmi && paren ) // transfer all data into sm class
    {
      int esite = paren->get_execute_site();
      VIntArray db_handles (INVALID_GUID);  // array of guids to process
      //int dbn = 0; // keep pinhandle-pindatabase in sync (please)
      int spare = 0;
      int nn = 0, num = myvmi->num_properties();
      EVD_GDTPinIdArray *pinxs = new EVD_GDTPinIdArray;  
      int mm=0, msite=0, nrows = NumRows();
      TR_DEBUG3( GDT, BIT_18 | BIT_21, 0, "EV_GDTCore::ExecPropertyToApply(0x%X), %d rows, esite %d", 
		 myvmi,  nrows, esite );
      if ( nrows > 0 )
	{
          UpdateActivePins();

          GDTPinId *px = NULL;
	  for ( nn=0; nn< nrows; nn++)
	    {
	      px = GetRow( nn ); 
	      GetSiteGuids( px, db_handles, esite );
	    }
	  
 	  for ( nn=0; nn<db_handles.LargestDefined()+1; nn++) 
	    {
	      px = GuidToPin(db_handles[nn] ); 
	      if ( px )
		{
                  // Check if valid in segment
                  if (!px->IsActive())
                  {
                      db_handles.Squeeze(nn--);
                      continue;
                  }
                  pinxs->add_pin( px->get_name(), px->get_pgid(), px->get_site(), px->get_resource(), px->get_hwtype() );
		  TR_DEBUG7( GDT, BIT_8, 0, "EV_GDTCore::ExecPropertyToApply()  encode pin[%d] as { %s %d %d %d %s guid %d }", 
			     nn, EV_NS(px->get_name()), px->get_pgid(), px->get_site(), px->get_resource(),
			     EV_NS(px->get_resname()), px->get_guid() );
		}
	    }
	}
      if ((pinxs->get_num() == 0) && UsesSites()) // if there are no channels and this is a GDT that uses channels, exit.
      {
          if (pinxs)
              delete pinxs;
          return;
      }
      // allow gdt to collect current values
      myvmi->set_status (GDT_DIRTY_GET);  // tag it for an get operation
      myvmi->GetProperties(*pinxs);       // tell gdt to retrieve values
            
      // and transfer the properties from GDT to Core
      GdtToGlobal (myvmi);  // copy gdt global data 111929
      
      if ( myvmi ) // gtag support 111565
	{	   // only do this for the selected "diagram" core(+pin?)
 	  if ( myvmi && paren ) // transfer all data into sm class
	    {
 	      int dcore = paren->get_diagram_core(); // diagram is from this row
	      TR_DEBUG4( GDT, BIT_8, 0, 
			 "EV_GDTCore::ExecPropertyToApply(0x%X) doing GdtToGtags for core[%d] 0x%X==0x%X", 
			 myvmi, dcore, paren->GetGDT (dcore), this );
	      
	      if ( paren->GetGDT (dcore) == this )  // we are the diagram core
		{
		  // int get_diagram_pin() const;
		  TR_DEBUG2( GDT, BIT_8, 0, 
			     "EV_GDTCore::ExecPropertyToApply(0x%X) doing GdtToGtags for core [%d]", 
			     myvmi, dcore);
		  // only do this for the selected "diagram" 
		  GdtToGtags(myvmi); 
		}
	    }
	}
      
      GDTPropertyRef* lpr = NULL;
      for ( nn=0; nn<num; nn++) // copy data from GDT to system
	{
	  lpr = GetProperty (nn);
	  if (lpr)
	    {
	      lpr->GdtToSystem ( db_handles,
				 myvmi->get_property(nn),
				 GDT_BUFFER_APPLY,
				 TX_SWAT_APPLIES,
				 nrows,
				 spare ); 
	      ///      lpr->clearApplied(); // clean up apply states
	    }
	  
	}
        myvmi->clear_status(); // myvmi->set_status (GDT_DIRTY_NONE);

       if ( TR_DEBUG ( GDT, BIT_24, 0 ) ) 
	 { 
	   DebugDump (stderr, 2, "post ExecPropertyToApply()" ); 
	 }
       
      if ( pinxs)
	delete pinxs;
    }
}

void EV_GDTCore::ExecPropertyToStored (EVD_GDTInstrument *myvmi) 
{
  TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::ExecPropertyToStored(0x%X) myvmi status=0x%X", 
	     myvmi, myvmi?myvmi->get_status() : 0 );
  EVO_GDT *paren = (EVO_GDT *)GetParent(); // get parent 
  if ( myvmi && paren ) // transfer all data into sm class
    {
      int esite = paren->get_execute_site();
      VIntArray db_handles (INVALID_GUID);  // array of guids to process
      //int dbn = 0; // keep pinhandle-pindatabase in sync (please)
      int spare = 0;
      int nn = 0, num = myvmi->num_properties();
      EVD_GDTPinIdArray *pinxs = new EVD_GDTPinIdArray; 
      int mm=0, msite=0, nrows = NumRows();
      if ( nrows > 0 )
	{
	  GDTPinId *px = NULL;
	  for ( nn=0; nn< nrows; nn++)
	    {
	      px = GetPin(nn); 
	      if (px && px->get_site() == esite )
		{
                  // Check if valid in segment
                  UTL::PinM svPin(utl_PinMCast(px->get_pgid()));
                  if (!utl_DynamicPinValidator::getInstance().IsPinInContext(svPin))
                      continue;
                  /*dbn =*/ db_handles.StickIt( PinToGuid(px) ); // add to process array
                  pinxs->add_pin( px->get_name(), px->get_pgid(), px->get_site(), px->get_resource(), px->get_hwtype() );
		}
	    }
	}
      nrows = pinxs->get_num(); // now we only operate on the number of pinhandles that are used.     
      
      // allow gdt to collect current values
      myvmi->set_status (GDT_DIRTY_GET);  // tag it for an get operation
      myvmi->GetProperties(*pinxs); 

      // and transfer the properties from GDT to the Stored state buffer
       GDTPropertyRef* lpr = NULL;
      for ( nn=0; nn<num; nn++)
	{
	  lpr = GetProperty (num);
	  if (lpr)
	    {
	      lpr->GdtToSystem ( db_handles, 
				 myvmi->get_property(nn), 
				 GDT_BUFFER_STORED, 
				 TX_SWAT_APPLIES,
				 nrows, 
				 spare ); 
	    }
	}
      GdtToGlobal (myvmi);  // copy gdt global data 111929

      myvmi->clear_status(); //myvmi->set_status (GDT_DIRTY_NONE); 

      for ( nn=0; nn<num; nn++) // for debugging GDT BIT_31
	{
	  lpr = GetProperty (nn);
	  if (lpr)
	      lpr->Dump ( myvmi->get_property(nn) ); 
	}
     
      if(pinxs)
	delete pinxs;
    }
}



// for the transfer, build the list of visible pins (per site)
// to send to the gdts.

void EV_GDTCore::ExecApplyToProperty (EVD_GDTInstrument *myvmi)  
{
  EVO_GDT *paren = (EVO_GDT *)GetParent(); // get parent 
  if ( myvmi && paren ) // transfer all data into sm class
    {
      int esite = paren->get_execute_site();
      TR_DEBUG5( GDT, BIT_29, 0, "EV_GDTCore::ExecApplyToProperty(0x%X) myvmi status=0x%X AllSites=%s(%d) esite %d", 
		 myvmi,
		 myvmi->get_status(),
		 paren->GetSiteOverlay()?"T":"F",
		 paren->GetSiteMaster(),
		 esite );

      int spare = 0;
      VIntArray db_handles (INVALID_GUID);  // array of guids to process
      //int dbn = 0; // keep pinhandle-pindatabase in sync (please)
      int nn = 0, dirty = 0, numprop = myvmi->num_properties();
      int mm=0, nrows = NumRows(); // send all the pins in the core database.
      int guids = 0;
      EVD_GDTPinIdArray *pinxs = new EVD_GDTPinIdArray; // array of pins used for ApplyProperties(), GetProperties()
      GDTPinId *px = NULL;
      GDTPropertyRef* lpr = NULL;

      if ( nrows > 0 )
	{
	  for ( nn=0; nn< nrows; nn++)
	    {
	      px = GetRow( nn ); 
	      GetSiteGuids( px, db_handles, esite );
	    }
 	  for ( nn=0; nn<db_handles.LargestDefined()+1; nn++) 
	    {
	      px = GuidToPin(db_handles[nn] ); 
	      if ( px )
		{
                  // Check if valid in segment
                  UTL::PinM svPin(utl_PinMCast(px->get_pgid()));
                  if (!utl_DynamicPinValidator::getInstance().IsPinInContext(svPin))
                  {
                       db_handles.Squeeze(nn--);
                       continue;
                   }
                  pinxs->add_pin( px->get_name(), px->get_pgid(), px->get_site(), px->get_resource(), px->get_hwtype() );
		  TR_DEBUG7( GDT, BIT_8, 0, "EV_GDTCore::ExecApplyToProperty encode pin[%d] as { %s %d %d %d %s guid %d }", 
			     nn, EV_NS(px->get_name()), px->get_pgid(), px->get_site(), px->get_resource(),
			     EV_NS(px->get_resname()), px->get_guid() );
		}
	    }
	}

      guids = db_handles.LargestDefined()+1;

      if ( guids > 0 ) // make sure there are some pins....
	{
 	  for ( nn=0; nn<guids; nn++) // iterate thru core database pins
	    {
	      for ( mm=0; mm<numprop; mm++) // check to see if we should execute 10-12-06 VG
		{
		  lpr = GetProperty (mm);
		  if (lpr ) //look at all per handle data...   && lpr->getApplied() > 0 )
		    {
		      if ( lpr->get_property_applied ( db_handles[nn] ) > 0 )
			{
			  TR_DEBUG2( GDT, BIT_29, 0,
			   "EV_GDTCore::EATP() apply set on property[%d] guid%u", mm, db_handles[nn] );
			  dirty++;
			}
		    }
		}
	    }
	}

      //nrows = pinxs->get_num(); // now we only operate on the number of pinhandles that are used.     

      if ( guids == 0)  // we should not execute without pins 10-12-06 VG
	{
	  TR_DEBUG1( GDT, BIT_29, 0,
		     "EV_GDTCore::ExecApplyToProperty(0x%X), has 0 guids, -Do not execute.",  myvmi );
	  if(pinxs) delete pinxs;
	  db_handles.Zap(); 
	  return;
	}
            
      TR_DEBUG3( GDT, BIT_11, 0, 
          "**debug EV_GDTCore::ExecApplyToProperty(0x%X) myvmi status=0x%X %d applies", 
		 myvmi, myvmi?myvmi->get_status() : 0, dirty );
      
      if (dirty > 0)
	{
	  TR_DEBUG4( GDT, BIT_29 | BIT_11, 0,
		     "EV_GDTCore::ExecApplyToProperty(0x%X),has %d Applies, EXECUTING %s GDT SITE %d...", 
		     myvmi, dirty, EV_NS(GetTypeName()),  esite);

	  if ( TR_DEBUG ( GDT, BIT_24, 0 ) ) 
	    { 
	      DebugDump (stderr, 2, "apply pre SystemToGdt" ); 
	    }
	  
	  for ( nn=0; nn<numprop; nn++)
	    {
	      lpr = GetProperty (nn);
	      if (lpr)
		{
		  lpr->SystemToGdt ( db_handles, 
				     myvmi->get_property(nn), 
				     TX_SWAT_APPLIES, 
				     spare, 
				     spare ); 
		}
	    }
	  
	  //and let the GDT do its magic
	  myvmi->set_status (GDT_DIRTY_APPLY);  // tag it for an apply operation
	  myvmi->ApplyProperties(*pinxs); // copy data into gdt
	  myvmi->clear_status(); // do this here rather than try to call a pure virtual in a wrapper.	  
	  
	  // allow gdt to collect current values
	  myvmi->GetProperties(*pinxs); 
	  
	  // and transfer the properties from GDT to Core, same pinset, same order
	  numprop = myvmi->num_properties();
	  for ( nn=0; nn<numprop; nn++)
	    {
	      lpr = GetProperty (nn);
	      if (lpr)
		{
		  lpr->GdtToSystem ( db_handles, 
				     myvmi->get_property(nn), 
				     GDT_BUFFER_APPLY, 
				     TX_SWAT_APPLIES, 
				     spare, 
				     spare ); 
		  ///lpr->clearApplied(); // clean up apply states
		}
	    }   
	  
	  GdtToGlobal (myvmi);  // copy gdt global data 111929
	  myvmi->clear_status(); //myvmi->set_status (GDT_DIRTY_NONE);  // tag it for a
	  
	  if ( TR_DEBUG ( GDT, BIT_24, 0 ) ) 
	    { 
	      DebugDump (stderr, 2, "apply post GdtToSystem" ); 
	    }
      	}
      else
	{
	  TR_DEBUG1( GDT, BIT_29, 0,
		     "EV_GDTCore::ExecApplyToProperty(0x%X), No Applies, -Do not execute.", myvmi );
	}
      // complete the round trip
      if(pinxs) delete pinxs;
    }
  else
    {
      TR_DEBUG1( GDT, BIT_29, 0,
		 "EV_GDTCore::ExecApplyToProperty(0x%X), no instrument, -Do not execute.",  myvmi );
    }
}

void EV_GDTCore::ExecCheckToProperty (EVD_GDTInstrument *myvmi)  
{
  EVO_GDT *paren = (EVO_GDT *)GetParent(); // get parent to get the pin arg 110875
 
  if ( myvmi && paren ) // transfer all data into sm class
    {
      int esite = paren->get_execute_site();
      VIntArray db_handles (INVALID_GUID);  // array of guids to process
      //int dbn = 0; // keep pinhandle-pindatabase in sync (please)
 
      TR_DEBUG4( GDT, BIT_27, 0, "EV_GDTCore::ExecCheckToProperty(0x%X) status=0x%X, guid%u esite %d", 
		 myvmi, myvmi?myvmi->get_status() : 0, 
		 (guid)paren->get_execute_arg1(),
		 esite );

      int spare = -1;
      int nn = 0, dirty = 0, numprop = myvmi->num_properties(); 
      int mm=0, msite=0, nrows = NumRows();
      int my_pgid = 0;
      int guids = 0;
      GDTPropertyRef* lpr = NULL;
      GDTPinId *px = NULL;
      int target_index = -1;

      px = GuidToPin( (guid)paren->get_execute_arg1() ); // convert target guid to pin
      if (px) // conversion passed
	{
	  if ( px->get_site() != esite ) // site doesnt match
	    {
	      TR_DEBUG6( GDT, BIT_27, 0, 
			 "EV_GDTCore::ExecCheckToProperty(0x%X) status=0x%X, finds guid%u %s site %d, esite %d", 
			 myvmi, myvmi?myvmi->get_status() : 0, 
			 (guid)paren->get_execute_arg1(),
			 EV_NS(px->to_string()),
			 px->get_site(),  esite );

	      if ( px->get_site() < 1 ) // its an instrument, let it thru anyway  
		{
		  // ...
		}
	      else // its a pin/group on an off site, reject it
		return;
	    }
	}
      else // no pin, we failed
	return; 

      EVD_GDTPinIdArray *pinxs = new EVD_GDTPinIdArray;

      if ( nrows > 0 )  // do symmetrical site transfer
	{
          UpdateActivePins();

          for ( nn=0; nn< nrows; nn++) // walk thru rows and collect guids
	    {
	      px = GetRow( nn ); 
	      GetSiteGuids( px, db_handles, esite );
	    }
 	  for ( nn=0; nn<db_handles.LargestDefined()+1; nn++) // translate guids into form passed to gdts
	    {
	      px = GuidToPin( db_handles[nn] ); 
	      if ( px )
		{
                  if (!px->IsActive())
                  {
                       db_handles.Squeeze(nn--);
                       continue;
                   }
                  pinxs->add_pin( px->get_name(), px->get_pgid(), px->get_site(), px->get_resource(), px->get_hwtype() );
		  TR_DEBUG7( GDT, BIT_8, 0, "EV_GDTCore::ECTP encode pin[%d] as { %s %d %d %d %s guid %d }", 
			     nn, EV_NS(px->get_name()), px->get_pgid(), px->get_site(), px->get_resource(),
			     EV_NS(px->get_resname()), px->get_guid() );
		}
	      if ( db_handles[nn] == (guid)paren->get_execute_arg1() ) // translate guid to pinin relative row 
		target_index = nn;
	    }
	}

      guids = db_handles.LargestDefined()+1;
      if ( guids > 0 ) // make sure there are some pins....
	{
 	  for ( nn=0; nn<guids; nn++) // iterate thru core database pins
	    {
	      for ( mm=0; mm<numprop; mm++) // check to see if we should execute 10-12-06 VG
		{
		  lpr = GetProperty (mm);
		  if (lpr ) //look at all per handle data...   && lpr->getApplied() > 0 )
		    {
		      if ( lpr->get_property_applied ( db_handles[nn] ) > 0 )
			{
			  TR_DEBUG2( GDT, BIT_29, 0,
			   "EV_GDTCore::ECTP() apply set on property[%d] guid%u", mm, db_handles[nn] );
			  dirty++;
			}
		    }
		}
	    }
	}

      if ( guids == 0)  // we should not execute without pins 10-12-06 VG
	{
	  TR_DEBUG1( GDT, BIT_29, 0,
		     "EV_GDTCore::ExecCheckToProperty(0x%X), has 0 guids, -Do not execute.",  myvmi );
	  if(pinxs) delete pinxs;
	  db_handles.Zap(); 
	  return;
	}

      nrows = pinxs->get_num(); // now we only operate on the number of pinhandles that are used.
        
      TR_DEBUG3( GDT, BIT_27, 0,
		 "EV_GDTCore::ExecCheckToProperty(0x%X), has %d Apply+Dirty, %d pins", 
		 myvmi, dirty, nrows);
      
      if (dirty > 0)
	{
	  TR_DEBUG6( GDT, BIT_8 | BIT_27, 0,
		     "EV_GDTCore::ECTP(0x%X),has %d Apply+Dirty, EXECUTE %s guid%u at index %d PROPERTYCHECK SITE %d...", 
		     myvmi, dirty, EV_NS(GetTypeName()), (guid)paren->get_execute_arg1(), target_index, esite);
	  
	  if ( TR_DEBUG ( GDT, BIT_24, 0 ) ) 
	    { 
	      DebugDump (stderr, 2, "ECTP pre SystemToGdt" ); 
	    }
	  	     

	  myvmi->set_property_check_index ( target_index );

	  for ( nn=0; nn<numprop; nn++) // transfer data into GDT
	    {
	      lpr = GetProperty (nn);
	      if (lpr)
		{
		  lpr->SystemToGdt ( db_handles,
				     myvmi->get_property(nn),
				     TX_FORWARD_APPLIES, 
				     spare, 
				     spare ); // send down the check index 
		} 
	    }
	  
	  //and let the GDT do its magic
	  myvmi->set_status (GDT_DIRTY_CHECK);  // tag it for an apply operation
	  TR_DEBUG1( GDT, BIT_27, 0,
		     "EV_GDTCore::ExecCheckToProperty(0x%X) pre myvmi->PropertyCheck(*pinxs)", myvmi );

	  myvmi->PropertyCheck(*pinxs);
 
	  TR_DEBUG2( GDT, BIT_27, 0,
		     "EV_GDTCore::ExecCheckToProperty(0x%X) post myvmi->GetProperties(*pinxs) with %d handles",
		     myvmi, db_handles.LargestDefined()+1  );
	  
 	  // and transfer the properties from GDT to Core
	  EVD_GDTProperty *myvmprop = NULL;
	  numprop = myvmi->num_properties();
	  for ( nn=0; nn<numprop; nn++)
	    {
	      lpr = GetProperty (nn);
	      if (lpr)
		{
		  lpr->GdtToSystem ( db_handles, 
				     myvmi->get_property(nn), 
				     GDT_BUFFER_APPLY,
				     TX_FORWARD_APPLIES, 
				     spare, 
				     spare ); 
		}
	    }

	  GdtToGlobal (myvmi);  // copy gdt global data 111929
	  myvmi->clear_status(); // myvmi->set_status (GDT_DIRTY_NONE);  // tag it for a

	  if ( TR_DEBUG ( GDT, BIT_24, 0 ) ) 
	    { 
	      DebugDump (stderr, 2, "ECTP post GdtToSystem" ); 
	    }
 
	  TR_DEBUG1( GDT, BIT_27, 0,
		     "EV_GDTCore::ExecCheckToProperty(0x%X), end execute sequence.", myvmi );
      	}
      else
	{
	  TR_DEBUG1( GDT, BIT_27, 0,
		     "EV_GDTCore::ExecCheckToProperty(0x%X), No Applies, -Do not execute.", myvmi );
	}

      // complete the round trip
      if(pinxs) delete pinxs;
      db_handles.Zap();
    }
  else
    {
      TR_DEBUG1( GDT, BIT_27, 0,
		 "EV_GDTCore::ExecCheckToProperty(0x%X), no instrument, -Do not execute.",  myvmi );
    }
}

void EV_GDTCore::ExecStoredToProperty (EVD_GDTInstrument *myvmi)   
{
  TR_DEBUG2( GDT, BIT_8, 0, "EV_GDTCore::ExecStoredToProperty(0x%X) myvmi status=0x%X", 
	     myvmi, myvmi?myvmi->get_status() : 0 );
  if ( myvmi ) // transfer all data into sm class
    {
//       int nn = 0, num = myvmi->num_properties();
//       GDTPropertyRef* lpr = NULL;
//       for ( nn=0; nn<num; nn++)
// 	{
// 	  lpr = GetProperty (nn);
// // 	  if (lpr)
// // 	    lpr->MoveVMData ( myvmi->get_property(nn), GDT_BUFFER_STORED, GDT_BUFFER_PROPERTY );  
// fprintf ( stderr, "Need to refeature EV_GDTCore::ExecStoredToProperty() %s:%d\n", __FILE__, __LINE__ );
// 	}
    }
}


// an operation is sent from a block diagram push button for 
// operation[index] and should send for this EV_GDTCore, and 
// only the pin that is displaying the block diagram
// parent->get_execute_arg1() == the operation index in the gdt, also passed in as index
// parent->get_execute_arg2() == the instagator core number 
void EV_GDTCore::ExecDoOperation ( EVD_GDTInstrument *myvmi, int index ) 
{
    EVO_GDT *paren = (EVO_GDT *)GetParent(); // get parent 
    if ( myvmi && paren ) // transfer all data into sm class
    {
        int esite = paren->get_execute_site();
        int dcore = paren->get_diagram_core(); // diagram is from this row
        int dpin = paren->get_diagram_pin(); // diagram is from this row
        GDTPinId *px = NULL;
        int dpin_idx = -1;
        px = GuidToPin( dpin ); // 115466
        if (px)
        { // do operation relative to this site, its a special condition
            if ( px->get_site() > 0 ) // unless its a siteless instrument, then use the 
                esite = px->get_site(); // current execute site, since it dont matter. 115466
        }

        if ( this != paren->GetGDT(dcore) )
        {
            TR_DEBUG3( GDT, BIT_28, 0, "EV_GDTCore::ExecDoOperation() this 0x%X != gdt[%d] = 0x%X, bailing",
                       this, dcore, paren->GetGDT(dcore) );
            return; // nope, not me
        }

        int spare = 0;
        VIntArray db_handles (INVALID_GUID);  // array of guids to process
        //int dbn = 0; // keep pinhandle-pindatabase in sync (please)
        int nn = 0, numprop = myvmi->num_properties();
        int mm=0, nrows = NumRows(); // send all the pins in the core database.
        int guids = 0;
        EVD_GDTPinIdArray *pinxs = new EVD_GDTPinIdArray; // array of pins used for ApplyProperties(), GetProperties()
        GDTPropertyRef* lpr = NULL;

        if ( nrows > 0 )
        {
            UpdateActivePins();

            for ( nn=0; nn< nrows; nn++)
            {
                px = GetRow( nn ); 
                GetSiteGuids( px, db_handles, esite );
            }
            for ( nn=0; nn<db_handles.LargestDefined()+1; nn++)
            {
                if ( dpin == db_handles[nn] )
                    dpin_idx = nn;

                px = GuidToPin(db_handles[nn] ); 
                if ( px )
                {
                    if (!px->IsActive())
                    {
                        db_handles.Squeeze(nn--);
                        continue;
                    }
                    pinxs->add_pin( px->get_name(), px->get_pgid(), px->get_site(), px->get_resource(), px->get_hwtype() );
                    TR_DEBUG7( GDT, BIT_8, 0, "EV_GDTCore::ExecDoOperation encode pin[%d] as { %s %d %d %d %s guid %d }", 
                               nn, EV_NS(px->get_name()), px->get_pgid(), px->get_site(), px->get_resource(),
                               EV_NS(px->get_resname()), px->get_guid() );
                }
            }
        }

        guids = db_handles.LargestDefined()+1;

        if ( guids == 0 || dpin_idx == -1 )  // we should not execute without pins 10-12-06 VG
        {
            TR_DEBUG1( GDT, BIT_29, 0,
                       "EV_GDTCore::ExecDoOperation(0x%X), has 0 guids, -Do not execute.",  myvmi );
            if (pinxs) delete pinxs;
            db_handles.Zap(); 
            return;
        }

        TR_DEBUG2( GDT, BIT_11, 0, 
                   "**debug EV_GDTCore::ExecDoOperation(0x%X) myvmi status=0x%X %d", 
                   myvmi, myvmi?myvmi->get_status() : 0);

        ExecApplyToProperty (myvmi); 

        TR_DEBUG3( GDT, BIT_29 | BIT_11, 0,
                   "EV_GDTCore::ExecDoOperation(0x%X),EXECUTING %s GDT SITE %d...", 
                   myvmi, EV_NS(GetTypeName()),  esite);


        //and let the GDT do its magic
        myvmi->set_status (GDT_DIRTY_OPERATION);  // tag it for an operation
        myvmi->DoOperation(index, *pinxs, dpin_idx); // call the method

        // allow gdt to collect current values
        myvmi->GetProperties(*pinxs); 

        // and transfer the properties from GDT to Core, same pinset, same order
        numprop = myvmi->num_properties();
        for ( nn=0; nn<numprop; nn++)
        {
            lpr = GetProperty (nn);
            if (lpr)
            {
                lpr->GdtToSystem ( db_handles, 
                                   myvmi->get_property(nn), 
                                   GDT_BUFFER_APPLY, 
                                   TX_SWAT_APPLIES, 
                                   spare, 
                                   spare ); 
            }
        }   

        GdtToGlobal (myvmi);  // copy gdt global data 111929
        myvmi->clear_status(); //myvmi->set_status (GDT_DIRTY_NONE);  // tag it for a

        if ( TR_DEBUG ( GDT, BIT_24, 0 ) )
        {
            DebugDump (stderr, 2, "apply post GdtToSystem" ); 
        }

        // complete the round trip
        if (pinxs) delete pinxs;
    }
    else
    {
        TR_DEBUG1( GDT, BIT_29, 0,
                   "EV_GDTCore::ExecDoOperation(0x%X), no instrument, -Do not execute.",  myvmi );
    }
}  


void EV_GDTCore::ExecDoLink (EVD_GDTInstrument *, int)  
{ 
  ; 
} 


/** GdtToGtags - this method moves the gtags from the GDT into
    the core in shared memory to be used by the tool.
*/
void EV_GDTCore::GdtToGtags(EVD_GDTInstrument *target_gdt ) // gtag support 111565
{
  // clear out/check if current system tagset matches gdt set.
   int nn=0, num_gdt_gtags = 0;
  int num_core_gtags = NumGtags();

  TR_DEBUG3( GDT, BIT_8, 0, "EV_GDTCore::GdtToGtags(0x%X) myvmi status=0x%X core gtags=%d", 
	     target_gdt,  target_gdt ? target_gdt->get_status() : 0, num_core_gtags );

  if (target_gdt)
    {
      num_gdt_gtags = target_gdt->num_graphictags();

      TR_DEBUG3( GDT, BIT_8, 0, "EV_GDTCore::GdtToGtags(0x%X) sys=%d, gdt=%d gtags", 
		 target_gdt,num_core_gtags, num_gdt_gtags );

      if ( num_core_gtags > num_gdt_gtags ) // remove excess
	{ // do it backwards to relieve data structure thrashing
	  for ( nn=num_core_gtags; nn>num_gdt_gtags; nn-- )
	    if (m_gtags[nn].dref())
	      {
		delete m_gtags[nn].dref();
		m_gtags[nn].SetNull();
	      }
	}

      if ( num_gdt_gtags != 0 ) // we have work to do 
	{
 	  const EVD_GDTGraphicTag *ggtag = NULL;
	  GDTGTagRef* sgtag = NULL;
	  // copy the gtags from gdt->system
	  for ( nn=0; nn<num_gdt_gtags; nn++)
	    {
	      ggtag = target_gdt->read_graphictag (nn);
	      if (ggtag)
		{
		  sgtag = ObtainGtag ((unsigned)nn ); //obtain = get, if none, create.
		  sgtag->set_name ( ggtag->get_name() ); // copy contents
		  sgtag->set_visible ( ggtag->get_visible() );
		  sgtag->set_color ( ggtag->get_color() );
		  TR_DEBUG5( GDT, BIT_8, 0, "EV_GDTCore::GdtToGtags(0x%X) gtags[%d] = %s,%d,%d", 
			     target_gdt, nn, EV_NS(ggtag->get_name()),ggtag->get_visible(), ggtag->get_color() );
		  
		}
	    }
	}
    }
   // then effect changes to selected block diagram
}

#endif



//  #####  ######  ####### ######                    ###
// #     # #     #    #    #     #     #    #    #    #     #####
// #       #     #    #    #     #     #    ##   #    #     #    #
// #  #### #     #    #    ######      #    # #  #    #     #    #
// #     # #     #    #    #           #    #  # #    #     #    #
// #     # #     #    #    #           #    #   ##    #     #    #
//  #####  ######     #    #           #    #    #   ###    #####
 
GDTPinId::GDTPinId ( const char *iname, int id1, int id2, int id3, const char *rname  )
  :
  m_name(iname, BASE_SHARED_SHMINFO),
  m_pgid(id1),
  m_site(id2),
  m_resource(id3),
  m_hwtype(UTL_INVALID_HARDWARE_TYPE),
  m_resname(rname, BASE_SHARED_SHMINFO),   //111933 
  m_handle (INVALID_GUID),
  m_sitestatus(GDT_SITE_GOOD),
  m_alien(FALSE),
  m_duplicate(FALSE),
  m_pins( BASE_SHARED_SHMINFO),
  m_active(TRUE)
{
  UTL_RESOURCE_MANAGER_PORTAL *rMgr = UTL_RESOURCE_MANAGER_PORTAL::instance();
  if (rMgr && id3 != GDT_INSTRUMENT_RESOURCE && id3 != GDT_PIN_RESOURCE && id3 != GDT_GROUP_RESOURCE)
      m_hwtype=rMgr->GetHardwareType (id3);
}

GDTPinId::GDTPinId () 
  :
  m_name(),
  m_pgid(GDT_NULL_HANDLE),
  m_site(GDT_NULL_HANDLE),
  m_resource(GDT_NULL_HANDLE),
  m_hwtype(UTL_INVALID_HARDWARE_TYPE),
  m_resname(), //111933 
  m_handle (INVALID_GUID),
  m_sitestatus(GDT_SITE_GOOD),
  m_alien(FALSE),
  m_duplicate(FALSE),
  m_pins(BASE_SHARED_SHMINFO),
  m_active(TRUE)
{
}

GDTPinId::GDTPinId ( const GDTPinId &other ) 
  :
  m_name(other.m_name, BASE_SHARED_SHMINFO),
  m_pgid(other.m_pgid),
  m_site(other.m_site),
  m_resource(other.m_resource),
  m_hwtype(other.m_hwtype),
  m_resname (other.m_resname, BASE_SHARED_SHMINFO),  //111933 
  m_handle (INVALID_GUID),
  m_sitestatus(other.m_sitestatus),
  m_alien(other.m_alien),
  m_duplicate(other.m_duplicate),
  m_pins(other.m_pins, BASE_SHARED_SHMINFO),
  m_active(TRUE)
{
    get_signature(); // calc guid handle
}

GDTPinId::~GDTPinId ()
{
  if ( m_name.dref()) 
    m_name.free();
  if (m_resname.dref()) 
    m_resname.free();
  m_pins.Zap(); 
}

GDTPinId& GDTPinId::operator = (const GDTPinId& other) 
{
  m_name.strcpy( other.m_name, BASE_SHARED_SHMINFO);
  m_pgid = other.m_pgid;
  m_site = other.m_site;
  m_resource = other.m_resource;
  m_hwtype = other.m_hwtype,
  m_resname.strcpy( other.m_resname, BASE_SHARED_SHMINFO);
  m_handle = INVALID_GUID;
  m_sitestatus = other.m_sitestatus;
  m_alien = other.m_alien;
  m_duplicate = other.m_duplicate;
  m_pins = other.m_pins; 
  m_active = other.m_active;
  get_signature(); // calc guid handle
  return *this;
}

boolean GDTPinId::operator == ( const GDTPinId &other )
{
  TR_DEBUG2( GDT, BIT_18, 0, "GDTPinId::operator(%d) == %d", other.get_guid(), m_handle );
  if ( other.get_guid() == m_handle ) return TRUE;
  return FALSE;
} 

unsigned int RSHash(const std::string& str)
{
   unsigned int b    = 378551;
   unsigned int a    = 63689;
   unsigned int hash = 0;

   for(std::size_t i = 0; i < str.length(); i++)
   {
      hash = hash * a + str[i];
      a    = a * b;
   }

   return hash;
}

guid GDTPinId::get_signature()
{
  //127312 replacement cksum functionality using ev_Hash  12-9-09 VG 
  
  char* data = new char[1024];
  memset( data, 0, ( sizeof(char) * 1024 ));
  sprintf ( data, "%s %d %d %d", EV_NS(get_name()), get_pgid(), get_site(), get_resource() );
  
  guid myhash = RSHash( data ) & 0x7fffffff; // mask off sign bit, GDT must pass this as signed somewhere.
  
  TR_DEBUG2( GDT, BIT_30, 0, "GDTPinId::get_signature() hash=%d for %s",
	     (unsigned int)myhash, EV_NS(data) );
  
  delete [] data;
  data = NULL;

  set_guid (myhash); //127312 create session unique signature for the pin
                            //                      no, REALLY unique...
  return get_guid();
}

guid GDTPinId::set_ids( const char *iname, 
			int id1, 
			int id2, 
			int id3, 
			const char *rname,
			const char * ) // for pin guids, which may be duplicated.
{
  UTL_RESOURCE_MANAGER_PORTAL *rMgr = UTL_RESOURCE_MANAGER_PORTAL::instance();
  m_name.strcpy(iname, BASE_SHARED_SHMINFO);
  m_pgid=id1;
  m_site=id2;
  m_resource=id3;
  if (rMgr && id3 == GDT_INSTRUMENT_RESOURCE)
      m_hwtype=rMgr->GetHardwareType(m_name);
  else if (rMgr && id3 >= 0)
      m_hwtype=rMgr->GetHardwareType (id3);
  m_resname.strcpy(rname, BASE_SHARED_SHMINFO);

  return get_signature();
}

int GDTPinId::get_pgid() const
{
  return m_pgid;
}

int GDTPinId::get_site() const
{
  return m_site;
}

int GDTPinId::get_resource() const
{
  return m_resource;
}

int GDTPinId::get_hwtype() const
{
  return m_hwtype;
}

const char* GDTPinId::get_resname() const
{
  return m_resname;
}
 
const char* GDTPinId::get_name() const
{
  return m_name;
}

guid GDTPinId::get_guid() const 
{
  return m_handle;
}

void GDTPinId::set_guid ( guid id4 )
{
  m_handle = id4;
}

void GDTPinId::DumpPrint() const
{
  fprintf( stderr, "GDTPinId %s h:%u p:%d s:%d r:%d hw:%d %s %s, %d pins\n",
	   get_name()?get_name():"NULL", m_handle,
	   m_pgid, m_site, m_resource, m_hwtype, m_active?"Active":"",
	   get_resname()?get_resname():"NULL", NumPins() ); 
  
  int nn=0, num = NumPins();
  for ( nn=0; nn<num; nn++ )
    fprintf( stderr, "GDTPinId %s pin[%d] = guid%d\n",
	     get_name()?get_name():"NULL", nn, GetGuid(nn) );

}

const char *GDTPinId::to_string() const
{
  static char pin_string[GDT_PIN_LEN];
  memset( pin_string, 0, sizeof(pin_string));
  
  if (get_site() == 0 ) 
    sprintf (pin_string, "%s", 
	     get_name()?get_name():"" );
  else
    sprintf (pin_string, "%s:%d %s", 
	     get_name()?get_name():"",
	     get_site(),
	     get_resname()?get_resname():"" );

  return pin_string;
}

void GDTPinId::SetAlien ( boolean value)  ///< instrument is not of the type of this core.
{
  m_alien = value;
}
void GDTPinId::SetSiteStatus( GDT_SITE_STATUS value )  ///< the site usability status
{
  m_sitestatus = value; 
}

GDT_SITE_STATUS GDTPinId::GetSiteStatus() const
{
  return m_sitestatus;
}

void GDTPinId::SetActive ()  
{
    if (IsGroup())
    {
        bool active = false;
        UTL::PinML svPinList = UTL_GetPinMLFromPgid(get_pgid());
            int numPins = svPinList.GetNumPins();
            for (int ii = 0; ii < numPins; ii++)
                if (utl_DynamicPinValidator::getInstance().IsPinInContext(svPinList[ii]))
                    active = true;
        m_active = active;
    }
    else
    {
        // Check if valid in segment
        UTL::PinML svPin = utl_PinMCast(get_pgid());
        m_active = utl_DynamicPinValidator::getInstance().IsPinInContext(svPin);
    }
}

int GDTPinId::NumPins() const          ///< number of contained pins
{
  return m_pins.LargestDefined()+1;
}

guid GDTPinId::GetGuid(int num) const ///< returned contained guid
{
  if ( num >= 0 && num < NumPins() )
    return m_pins[num];
  return INVALID_GUID;
}

int GDTPinId::MergePin ( guid gid ) ///< merge a pin to the array, ignore if already present
{
  if (gid == INVALID_GUID) return -1; 
  int nn=0, num = m_pins.LargestDefined()+1;
  for ( nn=0; nn<num; nn++ )
    if ( m_pins[nn] == gid ) return nn; // bail early
  m_pins[num] = gid;
  return num;
}

int GDTPinId::DeletePin ( guid gid ) ///< delete a pin from the array
{
  if (gid == INVALID_GUID) return -1; 
  int nn=0, num = m_pins.LargestDefined()+1;
  for ( nn=0; nn<num; nn++ )
    if ( m_pins[nn] == gid )  
      m_pins.Squeeze(nn);  // found, squeezed out
  return num;
}

/// guid extraction returns true on success
/// return all guids contained in the pinid
int GDTPinId::GetAllGuid( VIntArray &handles ) const 
{
  int nn=0, num = handles.LargestDefined()+1;
  
  int start = PID_ListSearch_LastState[0];   //SPR 158393
  int stop = num;
  if( (start >= num) || (start < 0) )
      start = 0;

  while(1)
  {
    for ( nn = start; nn < stop; nn++ )
    {
      if (handles[nn] == get_guid() )
      {
        PID_ListSearch_LastState[0] = nn;
        return true; // in list already
      }
    }
    
    if(start == 0)
      break;
    
    start = 0;
    stop = PID_ListSearch_LastState[0];
    
  }
  PID_ListSearch_LastState[0] = 0;
  
  handles[num] = get_guid(); // add self to list
  return true;
}

/// return all editable guids contained in the pinid
int GDTPinId::GetEditableGuid( VIntArray &handles ) const 
{
  if ( GetSiteStatus() <= GDT_SITE_GOOD 
       && !IsAlien()
       && !IsGroup()
       && !IsPin()
       && IsActive() ) // 142224 VG
    {
      int nn=0, num = handles.LargestDefined()+1;
      
      int start = PID_ListSearch_LastState[1]; //SPR 158393
      int stop = num;
      if( (start >= num) || (start < 0) )
        start = 0;
 
      while(1)
      {
        for ( nn = start; nn < stop; nn++ )
        {
          if (handles[nn] == get_guid() ) 
          {
            PID_ListSearch_LastState[1] = nn;
            return true; // in list already
          }
        }
        if(start == 0)
          break;
        
        start = 0;
        stop = PID_ListSearch_LastState[1];
      }
      PID_ListSearch_LastState[1] = 0;
      
      handles[num] = get_guid(); // add self to list
      return true;
    }
  return false;
}

/// return editable guids for a site
int GDTPinId::GetSiteGuid( VIntArray &handles, int site ) const  
{
  if ( GetSiteStatus() <= GDT_SITE_GOOD 
       && ((get_site() == site ) || IsInstrument() ) // 116394
       && !IsAlien() 
       && !IsGroup()
       && !IsPin() )
    {
      int nn=0, num = handles.LargestDefined()+1;
      for ( nn=0; nn<num; nn++ )
	if (handles[nn] == get_guid() ) return true; // in list already
      handles[num] = get_guid(); // add self to list
      return true;
    }
  return false;
}


/// pinid generalizations
boolean GDTPinId::IsPSR() const 
{
  if ( get_pgid() >= 0 && get_resource() >= 0 ) return true;
  return false;
}

boolean GDTPinId::IsPin() const 
{
  if ( get_resource() == GDT_PIN_RESOURCE ) return true;
  return false;
}

boolean GDTPinId::IsGroup() const 
{
  if ( get_resource() == GDT_GROUP_RESOURCE ) return true;
  return false;
}

boolean GDTPinId::IsInstrument() const 
{
  if ( get_resource() == GDT_INSTRUMENT_RESOURCE ) return true;
  if ( get_pgid() == GDT_INSTRUMENT_PGID) return true;
  return false;
}

//  #####  ######  ####### ######
// #     # #     #    #    #     #  #####    ####   #####   ######  #####    ##### #   #Ref
// #       #     #    #    #     #  #    #  #    #  #    #  #       #    #     #    # # 
// #  #### #     #    #    ######   #    #  #    #  #    #  #####   #    #     #     #
// #     # #     #    #    #        #####   #    #  #####   #       #####      #     #
// #     # #     #    #    #        #   #   #    #  #       #       #   #      #     #
//  #####  ######     #    #        #    #   ####   #       ######  #    #     #     #

void GDTPropertyRef::Dump( EVD_GDTProperty *vmprop ) // dump state of the property
{
  VIntArray dummu;
  TR_DEBUG5( GDT, BIT_31, 0, "Dump PropertyRef %s =\t %s,AP%d,%s,%s ",
	     EV_NS(GetName()),
	     IsEditable()? "EDT" : "NED",
	     getApplied(dummu, true),
	     IsChecked() ? "CHK" : "NCK",
	     getDirty()   ? "DTY" : "NDT" );
  if (vmprop)
    {
      TR_DEBUG8( GDT, BIT_31, 0, "     Property =\t state=0x%X, dirty= 0x%X %s,%s,%s,%s,%s,%s ",
		vmprop->get_state(),
		vmprop->get_status(),
		vmprop->get_state()  & PROPERTY_STATE_EDITABLE?  "EDT":"NED",
		vmprop->get_state()  & PROPERTY_STATE_VALID?     "VAL":"NVL",
		vmprop->get_state()  & PROPERTY_STATE_CHECKED?   "CHK":"NCK",
		vmprop->get_status() & PROPERTY_DIRTY_APPLY ?    "APL":"NAP",
		vmprop->get_status() & PROPERTY_DIRTY_GET  ?     "GET":"NGT",
		vmprop->get_status() & PROPERTY_DIRTY_CHECK  ?   "DTY":"NDT" );
    }
  int nn=0, num = m_hwtype.LargestDefined()+1;
  for(nn=0; nn < num; nn++)
    {
      TR_DEBUG4( GDT, BIT_31, 0, "m_hwtype[%d] = %d, m_exists[%d] = %d",
		 nn, m_hwtype[nn], nn,  m_exists[nn]);
    }
  
}

GDTPropertyRef::GDTPropertyRef ()
  : BaseSharedObject(),
    m_name(),
    m_type(GDT_PROPERTY_TYPE_NULL),
    m_checked(false),
    m_editable(false),
    m_enum_array(BASE_SHARED_SHMINFO),
    m_unit_string(),
    m_tip_string(),
    m_apply_array(BASE_SHARED_SHMINFO),
    m_stored_array(BASE_SHARED_SHMINFO),
    m_hwtype (BASE_SHARED_SHMINFO),
    m_exists(BASE_SHARED_SHMINFO),
    m_control_number(3)
{
  SetControlNumber(3);
}

GDTPropertyRef::GDTPropertyRef (const char *name ) 
  : BaseSharedObject(),
    m_name(name, BASE_SHARED_SHMINFO),
    m_type(GDT_PROPERTY_TYPE_NULL),
    m_checked(FALSE),
    m_editable(FALSE),
    m_enum_array(BASE_SHARED_SHMINFO),
    m_unit_string(),
    m_tip_string(),
    m_apply_array(BASE_SHARED_SHMINFO),
    m_stored_array(BASE_SHARED_SHMINFO),
    m_hwtype (BASE_SHARED_SHMINFO),
    m_exists(BASE_SHARED_SHMINFO),
    m_control_number(3)
{
  SetControlNumber(3);
}
 

GDTPropertyRef::GDTPropertyRef (const GDTPropertyRef& other)
  : BaseSharedObject(),
    m_name(other.m_name, BASE_SHARED_SHMINFO),
    m_type(other.m_type),
    m_checked(other.m_checked),
    m_editable(other.m_editable),
    m_enum_array( other.m_enum_array, BASE_SHARED_SHMINFO ),
    m_unit_string(other.m_unit_string, BASE_SHARED_SHMINFO),
    m_tip_string(other.m_tip_string, BASE_SHARED_SHMINFO),
    m_apply_array(BASE_SHARED_SHMINFO),
    m_stored_array(BASE_SHARED_SHMINFO),
    m_hwtype (BASE_SHARED_SHMINFO),
    m_exists(BASE_SHARED_SHMINFO),
    m_control_number ( other.m_control_number )
{
    SetControlNumber( 3 );
}

GDTPropertyRef& GDTPropertyRef::operator = (const GDTPropertyRef &other ) 
{
  m_name = other.m_name;
  m_unit_string = other.m_unit_string;
  m_tip_string = other.m_tip_string;
  m_apply_array = other.m_apply_array;
  m_stored_array = other.m_stored_array;
  m_editable = other.m_editable;
  m_checked = other.m_checked; 
  m_type = other.m_type;
  m_enum_array = other.m_enum_array; 
  m_control_number = other.m_control_number;
  SetControlNumber(3);

  return *this;
}

GDTPropertyRef::~GDTPropertyRef ()
{
  int nn = 0, size = m_apply_array.LargestDefined()+1;
  for ( nn=0; nn<size; nn++ )
    {
      GDTPropertyData *ed = m_apply_array[nn].dref();
      if (ed)
	{
	  delete ed;
	  m_apply_array[nn].SetNull(); 
	}
    }

  size = m_stored_array.LargestDefined()+1;
  for ( nn=0; nn<size; nn++ )
    {
      GDTPropertyData *ded = m_stored_array[nn].dref();
      if (ded)
	{
	  delete ded;
	  m_stored_array[nn].SetNull(); 
	}
    }

  size = m_enum_array.LargestDefined()+1;
  for ( nn=0; nn<size; nn++ )
    {
      GDTEnumRef *eref = m_enum_array[nn].dref();
      if (eref)
	{
	  delete eref;
	  m_enum_array[nn].SetNull();
	}
    }

  if ( m_name.dref ()) m_name.free();
  if ( m_unit_string.dref()) m_unit_string.free();
  if ( m_tip_string.dref()) m_tip_string.free();

  m_hwtype.Zap();
  m_exists.Zap();

}

void GDTPropertyRef::SetPropertyExists ( int hwtype, int state ) // 126603 set for a hwtype
{
  int nn=0, num = m_hwtype.LargestDefined()+1;

  TR_DEBUG3( GDT, BIT_16, 0, "GDTPropertyRef::SetPropertyExists (%d, %d) num = %d",
	     hwtype, state, num );

  for(nn=0; nn < num; nn++)
    {
      if ( m_hwtype[nn] == hwtype )
	{
	  m_exists[nn] = state;
	  return;
	}
    }  

  TR_DEBUG4( GDT, BIT_16, 0, "GDTPropertyRef::SetPropertyExists (%d, %d) num = %d, create at %d",
	     hwtype, state, num, num );
  // if we got here, we need to create data
  m_hwtype[num] = hwtype;
  m_exists[num] = state;
}

int GDTPropertyRef::GetPropertyExists ( int hwtype ) // 126603 retrieve exists state 
{
  int nn=0, num = m_hwtype.LargestDefined()+1;
  for(nn=0; nn < num; nn++)
    {
      if ( m_hwtype[nn] == hwtype )
	return m_exists[nn];
    }
  return false;
}

int GDTPropertyRef::NumPropertyExists ()  // 126603 how many
{
  return m_hwtype.LargestDefined()+1;
}

int GDTPropertyRef::GetExistsHwtype ( int indx ) // 126603 retrieve exists hwtype 
{
  if ( indx >= 0 ) 
   return m_hwtype[indx];
  return -1;
}

int GDTPropertyRef::GetExistsState ( int indx ) // 126603 retrieve exists state 
{
  if ( indx >= 0 ) 
   return m_exists[indx];
  return -1;
}


void GDTPropertyRef::setEnum ( const char *name, int enum_index ) 
{
  if ( enum_index >= 0 && ( GetType() == GDT_PROPERTY_TYPE_ENUM || GetType() == GDT_PROPERTY_TYPE_TABLE ) )
    {
      GDTEnumRef *eref = m_enum_array[enum_index].dref();
      if (eref)
	{
	  delete eref;
	  m_enum_array[enum_index].SetNull();
	}
      m_enum_array[enum_index] = new(BASE_SHARED_SHMINFO) GDTEnumRef (name);  
      TR_DEBUG2( GDT, BIT_22, 0, "GDTPropertyRef::setEnum(%s %d)             create system enum", EV_NS(name), enum_index );
    }
}


void GDTPropertyRef::zapEnum( int enum_index ) 
{
  if ( GetType() == GDT_PROPERTY_TYPE_ENUM || GetType() == GDT_PROPERTY_TYPE_TABLE )
    {
      if ( enum_index >= 0 ) 
	{
	  GDTEnumRef *eref = m_enum_array[enum_index].dref();
	  if (eref)eref->Zap();
	}
      else // do'm all
	{
	  int ii = 0, size = m_enum_array.LargestDefined()+1;
	  for ( ii=0; ii<size; ii++ )
	    {
	      GDTEnumRef *eref = m_enum_array[ii].dref();
	      if (eref)
		{
		  delete eref;
		  m_enum_array[ii].SetNull();
		}
	    }
	}
    }
}

int GDTPropertyRef::getNumEnum(int enum_index)
{
  if ( enum_index>= 0 && (GetType() == GDT_PROPERTY_TYPE_ENUM || GetType() == GDT_PROPERTY_TYPE_TABLE ))
    {
      GDTEnumRef *eref = m_enum_array[enum_index].dref();
      if (eref)
	{
	  return eref->num_elements();
	}  
    }
  return 0;
}

const char *GDTPropertyRef::getEnumElement( int en, int enum_index )
{
  if ( enum_index>= 0 && (GetType() == GDT_PROPERTY_TYPE_ENUM || GetType() == GDT_PROPERTY_TYPE_TABLE ) )
    {
      GDTEnumRef *eref = m_enum_array[enum_index].dref();
      if (eref)
	{
	  return eref->get_element(en);
	}  
    }
  return 0;
}

void GDTPropertyRef::setEnumElement (int en, const char *str, int enum_index )
{
  if ( enum_index>= 0 && ( GetType() == GDT_PROPERTY_TYPE_ENUM || GetType() == GDT_PROPERTY_TYPE_TABLE ) )
    {
      GDTEnumRef *eref = m_enum_array[enum_index].dref();
      if (eref)
	{
	  eref->set_element( en,str );
	}
    }
}

int GDTPropertyRef::numEnumerations()  // 111929 GDT enumerations
{
  if ( GetType() == GDT_PROPERTY_TYPE_ENUM || GetType() == GDT_PROPERTY_TYPE_TABLE )
    return m_enum_array.LargestDefined()+1;
  return 0;
}

GDTEnumRef * GDTPropertyRef::getEnumeration(int enum_index) // 111929 GDT enumerations
{
  if ( enum_index>= 0 && (GetType() == GDT_PROPERTY_TYPE_ENUM || GetType() == GDT_PROPERTY_TYPE_TABLE) )
    return m_enum_array[enum_index].dref();
  return NULL;
}

void GDTPropertyRef::SetName (const char *value) 
{
  m_name.strcpy(value, BASE_SHARED_SHMINFO);
}

const char* GDTPropertyRef::GetName () 
{
  return m_name;
}

void GDTPropertyRef::SetUnitString (const char *value) 
{
  m_unit_string.strcpy(value, BASE_SHARED_SHMINFO);
}

const char* GDTPropertyRef::GetUnitString () 
{
  return m_unit_string;
}

// 127039 add signifigant digits control number.
// this is a little hackish because the GDTPropertyRef doesnt have a 
// direct path back to the EVO_GDT, so it will have to be set by
// process (EVO_GDT::SetControlNumber) instead of direct setting.
void GDTPropertyRef::SetControlNumber (int value)  
{
  m_control_number = value;
}  


void GDTPropertyRef::SetToolTip(const char *value) 
{
  m_tip_string.strcpy(value, BASE_SHARED_SHMINFO);
}

const char* GDTPropertyRef::GetToolTip() 
{
  return m_tip_string;
}

GDT_PROPERTY_TYPE GDTPropertyRef::GetType()
{
  return m_type;
}

void GDTPropertyRef::SetType(GDT_PROPERTY_TYPE gtype)
{
  m_type = gtype;
}

unsigned GDTPropertyRef::numResources()
{
  TR_DEBUG1( GDT, BIT_22, 0, "GDTPropertyRef::GDTPropertyRef::numResources(i.e. pinhandles)= %d", m_apply_array.LargestDefined()+1 );
  return m_apply_array.LargestDefined()+1;
}

int GDTPropertyRef::GuidToIndex( guid target ) const  // lookup the right things, could be a bottleneck...
{
  // search thru the prop datas to find the matching guid
  int nn = 0, len = m_apply_array.LargestDefined()+1;
  
  int start = PR_ListSearch_LastState; //SPR 158393  //Modification to this  loop speeds up GDT sctoll/resize
  int stop = len;
  if( (start >= len) || (start < 0) )
    start = 0;
  
  while(1)
  {
    for ( nn = start; nn < stop; nn++)
    {
      if ( m_apply_array[nn].dref() && m_apply_array[nn].dref()->get_guid() == target )
      {
        PR_ListSearch_LastState = nn;
        return nn;
      }
    }
    if(start == 0)
      break;
    
    start = 0;
    stop = PR_ListSearch_LastState;
  }
  
  PR_ListSearch_LastState = 0;
  
  return -1;
}

guid GDTPropertyRef::IndexToGuid( int index ) const 
{
  if (index < 0 ) return INVALID_GUID;
  if ( m_apply_array[index].dref() )
    return m_apply_array[index].dref()->get_guid();
 return INVALID_GUID;
}


// returns 1 on success, returns 0 on fail
int GDTPropertyRef::change_property_check ( guid handle )
{
  VIntArray dummu;
  TR_DEBUG2( GDT, BIT_22, 0, 
	     "GDTPropertyRef::GDTPropertyRef::change_property_check (guid%u) AP%d", 
	     handle, 
	     getApplied(dummu,true) );

  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return 0; // failed 

  int dataindex = GuidToIndex ( handle ); // convert guid to data location index
  if ( dataindex < 0 ) return 0; // failed 

  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      int mydirt = ed->getDirty(); 
      mydirt |= PROPERTY_DIRTY_CHECK;
      ed->setDirty (mydirt);
      return 1;
    }
  return 0;
}

void GDTPropertyRef::change_property_boolean ( VIntArray &pinhandles, char value, int arrayindex, int forward_applied )
{
  if ( getEditable() == FALSE ) return; 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  if ( num == 0 ) return; 
  
  // tag whole propertyref as user editted, ( pending applied )
  // setApplied ( 1 ); -- now detected only thru pin data

  TR_DEBUG4( GDT, BIT_22, 0, "GDTPropertyRef::change_property_boolean([%d],%s,%d,%x)",
	     num, value == 0?"false":"true", arrayindex, forward_applied );
  
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) //  while ( pinhandles[nn] ) // walk array until a NULL is found 
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22, 0, 
	    "GDTPropertyRef::change_property_boolean() create m_apply_array[%d] for guid%u", dataindex, target_handle );
	}
      
      ed = m_apply_array[dataindex].dref();
      if (ed) 
	{
	  ed->change_boolean ( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG6( GDT, BIT_22, 0,
		     "GDTPropertyRef::change_property_boolean(p%d guid%d m_apply_array[%d], value=%s, index%d, f%X)",
		     nn, target_handle, dataindex, value==0?"false":"true", arrayindex, forward_applied );
	}
    } 
}


//  pinhandle == -1 means write data to all pinids
void GDTPropertyRef::change_property_char ( VIntArray &pinhandles, char value, int arrayindex, int forward_applied ) 
{
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  if ( num == 0 ) return; 
  
  // tag whole propertyref as user editted, ( pending applied )
  // setApplied ( 1 ); -- now detected only thru pin data
 
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array 
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22, 0, 
            "GDTPropertyRef::change_property_char() create m_apply_array[%d] for guid%u", dataindex, target_handle);
	}
      ed = m_apply_array[dataindex].dref();
      if (ed) // now we can do it
	{
	  ed->change_char ( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG6( GDT, BIT_22, 0, "GDTPropertyRef::change_property_char(p%d g%d A%d v%d, i%d, f%X)",
		     nn, target_handle, dataindex, value, arrayindex, forward_applied );
	}
    }
}

void GDTPropertyRef::change_property_uchar ( VIntArray &pinhandles, unsigned char value, int arrayindex, int forward_applied ) 
{
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  if ( num == 0 ) return; 
 
  // tag whole propertyref as user editted, ( pending applied )
  // setApplied ( 1 ); -- now detected only thru pin data

  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array  
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22, 0, 
            "GDTPropertyRef::change_property_uchar() create m_apply_array[%d] for guid%u", dataindex, target_handle );
	}
      ed = m_apply_array[dataindex].dref();
      if (ed) // now we can do it
	{
	  ed->change_uchar ( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG6( GDT, BIT_22, 0, "GDTPropertyRef::change_property_uchar(p%d guid%d A%d, %u, %d, %X)",
		     nn, target_handle, dataindex, value, arrayindex, forward_applied );
	}
    }
}


void GDTPropertyRef::change_property_short ( VIntArray &pinhandles, short value, int arrayindex, int forward_applied )
{  
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  if ( num == 0 ) return; 
 
  // setApplied ( 1 ); -- now detected only thru pin data
  
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array  
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22, 0, "GDTPropertyRef::change_property_short() create m_apply_array[%d] for guid%u", dataindex, target_handle);
	}
      ed = m_apply_array[dataindex].dref();
      if (ed) // now we can do it
	{
	  ed->change_short( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG5( GDT, BIT_22, 0, "GDTPropertyRef::change_property_short(p%d guid%d, %d, %d, %X)",
		     nn, target_handle, value, arrayindex, forward_applied );
	}
    }
}

void GDTPropertyRef::change_property_ushort ( VIntArray &pinhandles, unsigned short value, int arrayindex, int forward_applied )
{  
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  if ( num == 0 ) return; 
   
  // setApplied ( 1 ); -- now detected only thru pin data
   
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array  
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22, 0, 
            "GDTPropertyRef::change_property_ushort() create m_apply_array[%d] for guid%u", dataindex,target_handle );
	}
      ed = m_apply_array[dataindex].dref();
      if (ed) // now we can do it
	{
	  ed->change_ushort( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG5( GDT, BIT_22, 0, "GDTPropertyRef::change_property_ushort(p%d guid%d, %u, %d, %X)",
		     nn, target_handle, value, arrayindex, forward_applied );
	}
    }
}

void GDTPropertyRef::change_property_int ( VIntArray &pinhandles, int value, int arrayindex, int forward_applied )
{  
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  if ( num == 0 ) return; 

  // setApplied ( 1 ); -- now detected only thru pin data
   
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array  
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22, 0, "GDTPropertyRef::change_property_int() create m_apply_array[%d] for guid%u", dataindex, target_handle );
	}
      ed = m_apply_array[dataindex].dref();
      if (ed) // now we can do it
	{
	  ed->change_int( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG5( GDT, BIT_22, 0, "GDTPropertyRef::change_property_int(p%d guid%d, %d, %d, %X)",
		     nn, target_handle, value, arrayindex, forward_applied );
	}
    }
}

void GDTPropertyRef::change_property_uint ( VIntArray &pinhandles, unsigned int value, int arrayindex, int forward_applied )
{  
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  if ( num == 0 ) return; 
 
  // setApplied ( 1 ); -- now detected only thru pin data
   
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array  
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22, 0, 
            "GDTPropertyRef::change_property_uint() create m_apply_array[%d] for guid%u", dataindex, target_handle );
	}
      ed = m_apply_array[dataindex].dref();
      if (ed) // now we can do it
	{
	  ed->change_uint( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG5( GDT, BIT_22, 0, "GDTPropertyRef::change_property_int(p%d guid%d, %u, %d, %X)",
		     nn, target_handle, value, arrayindex, forward_applied );
	}
    }
}

void GDTPropertyRef::change_property_float ( VIntArray &pinhandles, float value, int arrayindex, int forward_applied )
{
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  if ( num == 0 ) return; 

  // setApplied ( 1 ); -- now detected only thru pin data
   
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array  
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22, 0, "GDTPropertyRef::change_property_float() create m_apply_array[%d] for guid%u", dataindex, target_handle );
	}
      ed = m_apply_array[dataindex].dref();
      if (ed) // now we can do it
	{
	  ed->change_float( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG5( GDT, BIT_22, 0, "GDTPropertyRef::change_property_float(p%d guid%d, %f, %d, %X)",
		     nn, target_handle, value, arrayindex, forward_applied );
	}
    }
}

void GDTPropertyRef::change_property_double ( VIntArray &pinhandles, double value, int arrayindex, int forward_applied )
{
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  if ( num == 0 ) return; 
   
  // setApplied ( 1 ); -- now detected only thru pin data
   
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array  
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22, 0, 
            "GDTPropertyRef::change_property_double() create m_apply_array[%d] for guid%u", dataindex, target_handle );
	}
      ed = m_apply_array[dataindex].dref();
      if (ed) // now we can do it
	{
	  ed->change_double( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG5( GDT, BIT_22, 0, "GDTPropertyRef::change_property_double(p%d guid%d, %g, %d, %X)",
		     nn, target_handle, value, arrayindex, forward_applied );
	}
    }
}

void GDTPropertyRef::change_property_string ( VIntArray &pinhandles, const char* value, int arrayindex, int forward_applied )
{
  int num = pinhandles.LargestDefined() >= 0 ? pinhandles.LargestDefined()+1 : 0;
  
  TR_DEBUG5( GDT, BIT_22| BIT_28, 0, 
	     "GDTPropertyRef::change_property_string( ph[%d], `%s`, ai=%d, fa=%d) wr=%s",
	     num, EV_NS(value), arrayindex, forward_applied,
	     getEditable()?"T":"F" );
  
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  if ( num == 0 ) return; 
  
  // setApplied ( 1 ); -- now detected only thru pin data
  
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array  
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      TR_DEBUG4( GDT, BIT_22| BIT_28, 0, 
		 "GDTPropertyRef::change_property_string() pinhandles[%d]=%d, guid%d, di=%d",
		 nn, pinhandles[nn], target_handle, dataindex  );
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22| BIT_28, 0, 
           "GDTPropertyRef::change_property_string() create m_apply_array[%d] for guid%u", dataindex, target_handle );
	}
      ed = m_apply_array[dataindex].dref();
      TR_DEBUG3( GDT, BIT_22| BIT_28, 0, 
		 "GDTPropertyRef::change_property_string() guid%u di=%d, ed=0x%X", target_handle, dataindex, ed );
      if (ed) // now we can do it
	{
	  ed->change_string( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG6( GDT, BIT_22 | BIT_28, 0, "GDTPropertyRef::change_property_string(p%d guid%d A%d, %s, %d, %X)",
		     nn, target_handle, dataindex, EV_NS(value), arrayindex, forward_applied );
	}
    }
}

void GDTPropertyRef::change_property_enum ( VIntArray &pinhandles, const char* value, int arrayindex, int forward_applied )  
{
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  if ( num == 0 ) return; 

  // setApplied ( 1 ); -- now detected only thru pin data
   
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array  
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22, 0, 
            "GDTPropertyRef::change_property_enum() create m_apply_array[%d] for guid%u", dataindex, target_handle );
	}
      ed = m_apply_array[dataindex].dref();
      if (ed) // now we can do it
	{
	  ed->change_enum( value, arrayindex, forward_applied); 
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG6( GDT, BIT_22, 0, "GDTPropertyRef::change_property_enum(p%d guid%d A%d, %s, %d, %X)",
		     nn, target_handle, dataindex, EV_NS(value), arrayindex, forward_applied );
	}
    }
}

void GDTPropertyRef::change_property_table ( VIntArray &pinhandles, const char* value, int row, int col, int forward_applied )
{
  int num = pinhandles.LargestDefined() >= 0 ? pinhandles.LargestDefined()+1 : 0;
  
  TR_DEBUG6( GDT, BIT_22| BIT_28, 0, 
	     "GDTPropertyRef::change_property_table( ph[%d], `%s`, r=%d,c=%d, fa=%d) wr=%s",
	     num, EV_NS(value), row, col, forward_applied,
	     getEditable()?"T":"F" );
  
  // check to see if we are allowed to change this property
  if ( getEditable() == FALSE ) return; 
  if ( num == 0 ) return; 
  
  // setApplied ( 1 ); -- now detected only thru pin data
  
  GDTPropertyData *ed = NULL;
  int nn = 0, dataindex = -1;
  guid target_handle = 0;
  for ( nn=0; nn<num; nn++) // walk array  
    {
      target_handle = pinhandles[nn];
      dataindex = GuidToIndex(target_handle); // we may auto create/append new GDTPropertyDatas
      TR_DEBUG4( GDT, BIT_22| BIT_28, 0, 
		 "GDTPropertyRef::change_property_string() pinhandles[%d]=%d, guid%d, di=%d",
		 nn, pinhandles[nn], target_handle, dataindex );
      if ( dataindex == -1 ) //append a new data property
	{
	  dataindex = m_apply_array.LargestDefined()+1; // get append location 
	  m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
	  m_apply_array[dataindex].dref()->set_guid(target_handle); // tag it for guid lookup
	  TR_DEBUG2( GDT, BIT_22| BIT_28, 0, 
           "GDTPropertyRef::change_property_string() create m_apply_array[%d] for guid%u", dataindex, target_handle );
	}
      ed = m_apply_array[dataindex].dref();
      TR_DEBUG3( GDT, BIT_22| BIT_28, 0, 
		 "GDTPropertyRef::change_property_string() guid%u di=%d, ed=0x%X", target_handle, dataindex, ed );
      if (ed) // now we can do it
	{
	  ed->change_table ( value, row, col, forward_applied ); 
	  //add to GDT_TCELL_APPLY to sheet cell also!
	  int attrn = ed->get_table_attr (row, col);
	  ed->change_tableattr( attrn | GDT_TCELL_APPLY, row, col );
	  ed->change_applied( 1 ); 
	  ed->setDirty (PROPERTY_DIRTY_APPLY);
	  TR_DEBUG7( GDT, BIT_22 | BIT_28, 0, "GDTPropertyRef::change_property_string(p%d guid%d A%d, %s, %d, %d, %X)",
		     nn, target_handle, dataindex, EV_NS(value), row,col, forward_applied );
	}
    }
}




int GDTPropertyRef::get_pin_enumeration ( guid pinhandle ) const  // 111929 GDT enumerations
{
  int dataindex = GuidToIndex(pinhandle ); 
  if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_pin_enumeration (guid%d) m_apply_array[%d] = %d",
		 pinhandle, dataindex,  ed->get_enumeration_index() );
      return ed->get_enumeration_index();
    }
  return 0;
}


int GDTPropertyRef::get_property_applied ( guid pinhandle )  // 111921
{
  int dataindex = GuidToIndex(pinhandle ); 
  if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      TR_DEBUG3( GDT, BIT_22 | BIT_11, 0, 
		 "GDTPropertyRef::get_property_applied (guid%d) m_apply_array[%d] = %d",
		 pinhandle, dataindex, ed->get_applied() );
      return ed->get_applied();
    }
  return 0;
}

int GDTPropertyRef::get_property_dirty ( guid pinhandle )  // 111921
{
  int dataindex = GuidToIndex(pinhandle); 
  if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_property_dirty (guid%d) m_apply_array[%d] = %x",
		 pinhandle, dataindex, ed->getDirty() );
      return ed->getDirty();
    }
  return 0;
}

int GDTPropertyRef::get_property_valid ( guid pinhandle )  // 111933
{
  int dataindex = GuidToIndex(pinhandle ); 
  if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_property_valid (guid%d) m_apply_array[%d] = %d",
		 pinhandle, dataindex, ed->get_valid()  );
      return ed->get_valid();
    }
  return 0;
}


char GDTPropertyRef::get_property_boolean ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle ); 
   if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      TR_DEBUG4( GDT, BIT_22, 0, "GDTPropertyRef::get_property_boolean (guid%d,%d) m_apply_array[%d] = %s",
		 pinhandle, arrayindex,dataindex,ed->get_boolean(arrayindex)?"T":"F" );
      return ed->get_boolean(arrayindex);
    }
  return 0;
}

char GDTPropertyRef::get_property_char ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle ); 
   if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      TR_DEBUG4( GDT, BIT_22, 0, "GDTPropertyRef::get_property_char (guid%d,%d) m_apply_array[%d] = %d",
		 pinhandle, arrayindex, dataindex, ed->get_char(arrayindex) );
      return ed->get_char(arrayindex);
    }
  return 0;
}

unsigned char GDTPropertyRef::get_property_uchar ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle ); 
  TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_property_uchar (guid%d,%d) m_apply_array[%d]",pinhandle, arrayindex,dataindex  );
  if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      return ed->get_uchar(arrayindex);
    }
  return 0;
}

short GDTPropertyRef::get_property_short ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle); 
  TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_property_short (guid%d,%d) m_apply_array[%d]",pinhandle, arrayindex,dataindex );
  if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      return ed->get_short(arrayindex);
    }
  return 0;
}

unsigned short GDTPropertyRef::get_property_ushort ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle ); 
  TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_property_short (guid%d,%d) m_apply_array[%d]",pinhandle, arrayindex, dataindex );
  if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      return ed->get_ushort(arrayindex);
    }
  return 0;
}

int GDTPropertyRef::get_property_int ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle ); 
  TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_property_int(guid%d,%d) m_apply_array[%d]",pinhandle, arrayindex,dataindex  );
  if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      return ed->get_int(arrayindex);
    }
  return 0;
}

unsigned int GDTPropertyRef::get_property_uint ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle ); 
  TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_property_uint(guid%d,%d) m_apply_array[%d]",pinhandle, arrayindex, dataindex );
  if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      return ed->get_uint(arrayindex);
    }
  return 0;
}

double GDTPropertyRef::get_property_double ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle); 
  TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_property_double(guid%d,%d) m_apply_array[%d]",pinhandle, arrayindex, dataindex );
  if (dataindex < 0 ) return 0.0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      return ed->get_double(arrayindex);
    }
  return 0.0;
}

float GDTPropertyRef::get_property_float ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle); 
  TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_property_float(guid%d,%d) m_apply_array[%d]",pinhandle, arrayindex, dataindex );
  if (dataindex < 0 ) return 0.0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      return ed->get_float(arrayindex);
    }
  return 0.0;
}

const char* GDTPropertyRef::get_property_string ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle); 
   if (dataindex < 0 ) return NULL;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      TR_DEBUG4( GDT, BIT_22, 0, 
		 "GDTPropertyRef::get_property_string (guid%d,%d) m_apply_array[%d] = %s",
		 pinhandle, arrayindex, dataindex, EV_NS(ed->get_string(arrayindex)) );
      return ed->get_string(arrayindex);
    }
  return NULL;
}

const char* GDTPropertyRef::get_property_enum ( guid pinhandle, int arrayindex )
{
  int dataindex = GuidToIndex(pinhandle ); 
  TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_property_enum (guid%d,%d) m_apply_array[%d]",pinhandle, arrayindex, dataindex );
  if (dataindex < 0 ) return NULL;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      return ed->get_enum(arrayindex);
    }
  return NULL;
} 

const char* GDTPropertyRef::get_property_table ( guid pinhandle, int row, int col )
{
  int dataindex = GuidToIndex(pinhandle); 
   if (dataindex < 0 ) return NULL;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      TR_DEBUG5( GDT, BIT_22, 0, 
		 "GDTPropertyRef::get_property_table (guid%d,%d,%d) m_apply_array[%d] = %s",
		 pinhandle, row, col, dataindex, EV_NS(ed->get_table_string (row,col)) );
      return ed->get_table_string(row,col);
    }
  return NULL;
}

int GDTPropertyRef::get_property_tableattr ( guid pinhandle, int row, int col )
{
  int dataindex = GuidToIndex(pinhandle); 
  if ( dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    {
      TR_DEBUG5( GDT, BIT_22, 0, 
		 "GDTPropertyRef::get_property_tableattr (guid%d,%d,%d) m_apply_array[%d] = %x",
		 pinhandle, row, col, dataindex, ed->get_table_attr (row,col) );
      return ed->get_table_attr(row,col);
    }
  return 0;
}

int GDTPropertyRef::get_table_rows( guid pinhandle ) const 
{
  int dataindex = GuidToIndex(pinhandle); 
  TR_DEBUG2( GDT, BIT_22, 0, "GDTPropertyRef::get_table_rows (guid%d) m_apply_array[%d]", pinhandle, dataindex );
  if ( dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    return ed->num_table_rows ();
  return 0;
  
}
int GDTPropertyRef::get_table_cols( guid pinhandle ) const 
{
  int dataindex = GuidToIndex(pinhandle); 
  TR_DEBUG2( GDT, BIT_22, 0, "GDTPropertyRef::get_table_cols (guid%d) m_apply_array[%d]", pinhandle, dataindex );
  if (dataindex < 0 ) return 0;
  GDTPropertyData *ed = m_apply_array[dataindex].dref();
  if (ed)
    return ed->num_table_cols();
  return 0;
}
  
int GDTPropertyRef::get_any_applies ( VIntArray &pinhandles, int *nump )// does the range thing
{
  int results = false;
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  *nump = 0;
  if ( num == 0 ) return results; 
  TR_DEBUG1( GDT, BIT_22, 0, "GDTPropertyRef::get_any_applies() %d handles", num );
  int nn = 0, count = 0;
  for ( nn=0; nn<num; nn++) // walk array of guids
    {
      if ( pinhandles[nn] != INVALID_GUID ) 
	{
	  if ( get_property_applied( pinhandles[nn] )) 
	    {
	      results = true;
	      count++;
	    }
	}
    }
  *nump = count; // send it back
  return results;
}

// merged table attrs
/**
   When a table is used per resource, the tool will create a view for
   pins and pingroups my merging the attributes from all the resources
   on a cell by cell basis. If all the cells have the same attributes,
   then no merging occurs. The merge precedence follows this order :
   - Header - overrides ReadOnly, Empty, Enumeration, Foreground and Backgrounds.
   - ReadOnly - overrides Enumeration, Foreground and Backgrounds.
   - Enumeration - if there are different enumeration values, the result is set to None.
   - Foreground - the highest Foreground color is used. 
   - Background - the highest background color is used. 
   - if IsValue states are different, it defaults to non-value behavior. 
   - Empty - everything can override this.
*/
int GDTPropertyRef::get_table_attrs ( VIntArray &pinhandles, int row, int col, int *nump ) 
{
  int num = pinhandles.LargestDefined() >= 0 ? pinhandles.LargestDefined()+1 : 0;
  *nump = 0;
  TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_table_attrs(%d,%d) %d handles", row,col, num );
  if ( num == 0 ) return 0;
  int nn = 0, count = 0;
  GdtTableCell got, allbits;

  for ( nn=0; nn<num; nn++) // walk array of guids
    {
      if ( pinhandles[nn] != INVALID_GUID ) 
	{
	  if ( count == 0 ) // set the base attr
	    {
	      got.SetBits ( get_property_tableattr ( pinhandles[nn], row, col) );
	      count ++;
	    }
	  else // collect and merge
	    {
	      allbits.SetBits( get_property_tableattr ( pinhandles[nn], row, col) );
	      count ++;

	      // do merging of attrs
	      // - Header - overrides ReadOnly, Empty, Enumeration, Foreground and Backgrounds.
	      if ( allbits.GetHeader() ) got.SetHeader ( true );
	      // - ReadOnly - overrides Enumeration, Foreground and Backgrounds.
	      else if ( allbits.GetReadOnly() ) got.SetReadOnly ( true );
	      else 
		{
		  // - Enumeration - if there are different enumeration values, the result is set to None.
		  if ( allbits.GetEnumIndex() != got.GetEnumIndex() )
		    got.SetEnumIndex (GDTC_ENUMNONE );
		  // - Foreground - the highest Foreground color is used.
		  if ( allbits.GetForeground() > got.GetForeground() )
		    got.SetForeground( allbits.GetForeground() );
		  // - Background - the highest background color is used. 
		  if ( allbits.GetBackground() > got.GetBackground() )
		    got.SetBackground( allbits.GetBackground() );
		  // - if IsValue states are different, it defaults to non-value behavior. 
		  //    - Empty - everything can override this.
		}
	    }
	}
    }
  *nump = count; // send it back
  return got.GetBits();
}


#define GDT_ANYSTR_LEN 2048

#ifndef _char_list_hxx_
#endif


// does the table range string generation
const char* GDTPropertyRef::get_table_strings ( VIntArray &pinhandles, int row, int col, int *nump ) 
{
  int num = pinhandles.LargestDefined() >= 0 ? pinhandles.LargestDefined()+1 : 0;
  *nump = 0;
  TR_DEBUG3( GDT, BIT_22, 0, "GDTPropertyRef::get_table_strings(%d,%d) %d handles",row,col, num );
  if ( num == 0 ) return ""; 
  char_list strings (1, 256);  // CharPtrArray strings;
  char *gotstr = NULL;
  int nn = 0, mm = 0, count = 0;
  int isdup = false;

  for ( nn=0; nn<num; nn++) // walk array of guids
    {
      if ( pinhandles[nn] != INVALID_GUID ) 
	{
	  //11708 if pinhandle is a pin, parse the v1..v2 strings for content instead of re-gen ?
	  //11708 if IsValue is set, convert tcell string to a value before sorting...
	  
	  gotstr = (char*)get_property_table ( pinhandles[nn], row, col );
	  TR_DEBUG5( GDT, BIT_21, 0, "GDTPropertyRef::get_table_strings() cnt=%d [%d of %d] guid%d = %s", 
		     count, nn, num, pinhandles[nn], gotstr? gotstr:"NULL"  );
	  if ( gotstr && strlen(gotstr) > 0 )
	    {
	      if ( count == 0 )
		{
		  strings.set_entry(count, gotstr); // strings[count] = gotstr; 
		  count++;
		}
	      else // check for dups
		{
		  isdup = false; // initialize to false, we dont know if its a dup yet.
		  for ( mm=0; mm<count; mm++ ) //check if gotstr is a duplicate of something in the array
		    {
		      int got = -1000;
		      got = strcmp ( gotstr, strings.get_entry(mm)  );
 		      if ( got == 0 ) // found a duplicate in array
			{
			  isdup = true; // set this flag
			  break;        // and get out of the for loop
			}
		    }
		  if (isdup == false) // there was no duplicate strings, append gotstr
		    {
 		      strings.set_entry(count, gotstr); // strings[count] = gotstr; // get string
		      count ++; // increment count;
 		    }
		} 
	    }
	}
    }  
  *nump = count; // send it back

  static char buffy[GDT_ANYSTR_LEN]; // form return string
  
  if (count == 0 )
    {
      buffy[0] = '\0'; 
    }
  else if ( count == 1 )
    {
      sprintf (buffy, "%s", strings.get_entry(0) ); 
    }
  else
    {
      sprintf (buffy, "%s..%s", strings.get_entry(count-1), strings.get_entry(0) );
    }
  TR_DEBUG4( GDT, BIT_21, 0, "GDTPropertyRef::get_table_strings(%s %s) returns nump=%d, str=`%s`",
	     EV_NS(GetName()), Id(), *nump, buffy );
  
  return (const char*)buffy;
}

 
// does the range thing 
const char* GDTPropertyRef::get_any_strings ( VIntArray &pinhandles, int arrindex, int *nump ) 
{ 
  int num = pinhandles.LargestDefined() >=0 ? pinhandles.LargestDefined()+1 : 0;
  *nump = 0;
  if ( num == 0 ) return ""; 
  TR_DEBUG2( GDT, BIT_21, 0, "GDTPropertyRef::get_any_strings(%s) %d handles", EV_NS(GetName()), num );
  char_list strings (1, 256); // CharPtrArray strings;
  char *gotstr = NULL;
  int nn = 0, mm = 0, count = 0;
  int isdup = false;
  for ( nn=0; nn<num; nn++) // walk array of guids
    {
      if ( pinhandles[nn] != INVALID_GUID ) 
	{
	  gotstr = (char*)get_any_string( pinhandles[nn], arrindex );
 	  if ( gotstr && strlen(gotstr) > 0 )
	    {
	      if ( count == 0 ) // first str
		{
		  strings.set_entry(count, gotstr); // strings[count] = gotstr; 
		  count++;
		}
	      else // check for dups  
		{
		  isdup = false; // initialize to false, we dont know if its a dup yet.
		  for ( mm=0; mm<count; mm++ ) //check if gotstr is a duplicate of something in the array
		    {
		      int got = -1000;
		      got = strcmp ( gotstr, strings.get_entry(mm)  );
 		      if ( got == 0 ) // found a duplicate in array
			{
			  isdup = true; // set this flag
			  break;        // and get out of the for loop
			}
		    }
		  if (isdup == false) // there was no duplicate strings, append gotstr
		    {
 		      strings.set_entry(count, gotstr); // strings[count] = gotstr; // get string
		      count ++; // increment count;
 		    }
		} 

	    }
	}
    }

//   for ( mm=0; mm<count; mm++ )  
//     {
//       TR_DEBUG5( GDT, BIT_21, 0, "GDTPropertyRef::get_any_strings(%s %s) end report [%d of %d] =`%s`",
// 		 EV_NS(GetName()), Id(), mm, count, EV_NS(strings.get_entry(mm)));   // strings[mm]) );
//     }

  *nump = count; // send it back

  static char buffx[GDT_ANYSTR_LEN]; // form return string
  
  if (count == 0 )
    {
      buffx[0] = '\0'; 
    }
  else if ( count == 1 )
    {
      sprintf (buffx, "%s", strings.get_entry(0) ); 
    }
  else
    {
      sprintf (buffx, "%s..%s", strings.get_entry(count-1), strings.get_entry(0) );
      // sprintf (buffx, "%s..%s", strings[count-1], strings[0] );
    }
  TR_DEBUG4( GDT, BIT_21, 0, "GDTPropertyRef::get_any_strings(%s %s) returns nump=%d, str=`%s`",
	     EV_NS(GetName()), Id(), *nump, buffx );
  
  return (const char*)buffx;
}

// for ui to get a string out of any data type, 
// plus (ideally) conversion and units. 
const char* GDTPropertyRef::get_any_string ( guid pinhandle, int arrayindex, int   )
{
  static char buffr [128];

 int sigdig  = m_control_number; // 127039
 
  switch ( m_type )
    {
    case GDT_PROPERTY_TYPE_NULL: return (const char*)"";
    case GDT_PROPERTY_TYPE_BOOLEAN :
      {
	sprintf ( buffr, "%d", get_property_boolean ( pinhandle, arrayindex ) );
	TR_DEBUG3( GDT, BIT_22, 0,
		   "GDTPropertyRef::get_any_string (guid%d,%d) = `%s`", pinhandle, arrayindex, buffr );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_CHAR :
      {
	sprintf ( buffr, "%d", get_property_char ( pinhandle, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_UCHAR :
      {
	sprintf ( buffr, "%u", get_property_uchar ( pinhandle, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_SHORT :
      {
	sprintf ( buffr, "%d", get_property_short ( pinhandle, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_USHORT :
      {
	sprintf ( buffr, "%d", get_property_ushort ( pinhandle, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_INT:
      {
	sprintf ( buffr, "%d", get_property_int ( pinhandle, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_UINT:
      {
	sprintf ( buffr, "%u", get_property_uint ( pinhandle, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_FLOAT:
      {
	if (GetUnitString ())
	  sprintf ( buffr, "%s%s", 
		    f2eng ( get_property_float(pinhandle,arrayindex), sigdig ), GetUnitString() );
	else
	  sprintf ( buffr, "%s", f2eng (get_property_float( pinhandle, arrayindex ), sigdig ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_DOUBLE:
      {
	if (GetUnitString ())
	  sprintf ( buffr, "%s%s", 
		    f2eng ( get_property_double(pinhandle,arrayindex), sigdig ), GetUnitString() );
	else
	  sprintf ( buffr, "%s", f2eng (get_property_double( pinhandle, arrayindex ), sigdig ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_ENUM: // enumeration data, only enumeration strings are handled.
      return get_property_enum( pinhandle, arrayindex );

    case GDT_PROPERTY_TYPE_STRING :
      {
	TR_DEBUG3( GDT, BIT_22, 0,
		   "GDTPropertyRef::get_any_string (guid%d,%d) str = `%s`",
		   pinhandle, arrayindex, 
		   EV_NS(get_property_string( pinhandle, arrayindex )) );
	return get_property_string( pinhandle, arrayindex );
      }
    case GDT_PROPERTY_TYPE_TABLE :
      {
	// 	TR_DEBUG4( GDT, BIT_22, 0,
	// 		   "GDTPropertyRef::get_any_string (guid%d,%d,%d) table = %s",
	// 		   pinhandle, arrayindex, colindex, 
	// 		   EV_NS(get_property_table( pinhandle, arrayindex, colindex )) );
	
	//	return get_property_table( pinhandle, arrayindex, colindex );
	return (const char*)"";
      }
    }
  return NULL;
}

// move system data to gdt
int GDTPropertyRef::SystemToGdt ( VIntArray &handles,  // handles to data that is being transferred
				  EVD_GDTProperty *vm_prop, // property to change
				  int forward_apply,   // clear the apply state after transfer, site overlay flags
				  int ,                // spare1,     
				  int propcheckindex ) 
{
  int numpins = handles.LargestDefined() >=0 ? handles.LargestDefined()+1 : 0;
  if (vm_prop && numpins > 0 )
    {
      EVD_GDTPropertyData *gdt_pdata = NULL;
      GDTPropertyData *sys_pdata = NULL;
      int nn = 0; //, numpins = 0; //number of pins will be the same unless
      int copy = 0, array_size = 0;
      int dataindex = -1;
      
      //old numpins = numResources(); // how many pinids in propertydef
      for ( nn=0; nn<numpins; nn++)
	{
	  TR_DEBUG3( GDT, BIT_26 | BIT_12, 0, 
		     "GDTPropertyRef::SystemToGdt() input handles[%d] = guid%u %s      GDT->SYS",
		     nn, handles[nn], nn==propcheckindex ? "PCK" : "---" );

	} 
      
      TR_DEBUG7( GDT, BIT_26, 0, 
		 "GDTPropertyRef::SystemToGdt(0x%X,%x) %s has %d pins,   APS%x,%s,%s   ENTRY SYS->GDT",
		 vm_prop,
		 forward_apply,
		 GetName()?GetName():"NULL", 
		 numpins,
		 getApplied(handles,numpins),
		 getChecked ()?"CHK":"NoCK",
		 getDirty() ?"DTY":"NoDT" );
      // unneeded check, if we got here, we should br replicating data...
      // if ( getApplied ( handles, numpins ) > 0 ) // some part of this property has been edited, move changes
	{     
	  int vmres = 0; // result of the copy processing

	  for ( nn=0; nn<numpins; nn++) // iterate thru pins, copy only changed apply values 
	    {
	      if ( handles[nn] > INVALID_GUID ) // cap bad inputs
		{
		  dataindex = GuidToIndex( handles[nn] );  // on the sys side, the correct data slot must be fetched
		  if (dataindex > -1 )                     // this slot exists
		    sys_pdata = m_apply_array[dataindex].dref(); // access data slot
		  else sys_pdata = NULL;                   // there is a lookup (or programmer ) problem, 
		  gdt_pdata = vm_prop->obtain_property_data ( nn ); //get gdt handle data
		}
	      else // bad inputs.
		{
		  sys_pdata = NULL; 
		  gdt_pdata = NULL;
		}

	      vm_prop->set_status(PROPERTY_DIRTY_APPLY); // tag this property as changed by an apply
	      if ( getDirty() ) 
		vm_prop->set_status(PROPERTY_DIRTY_CHECK); // tag "checked" property as dirty

	      TR_DEBUG5( GDT, BIT_26, 0, 
			 "GDTPropertyRef::SystemToGdt() %s smdat[guid%u]=0x%X, gdtdat[%d]=0x%X, SYS->GDT",
			 GetName()?GetName():"NULL", handles[nn], sys_pdata, nn, gdt_pdata );
	      
	      if ( gdt_pdata && sys_pdata ) // both are valid, continue with data replication
		{
		  gdt_pdata->change_enumindex ( sys_pdata->get_enumeration_index() ); // copy per pin enum  

		  array_size = sys_pdata->Num(); // watch out for arrays...
		  if (array_size < 1) array_size = 1;
		  
		  TR_DEBUG6( GDT, BIT_26, 0, 
			     "GDTPropertyRef::SystemToGdt() %s arr=%d sap=%d gap=%d, ged=%d ei=%d  SYS->GDT",
			     GetName()?GetName():"NULL", array_size, sys_pdata->get_applied(),
			     gdt_pdata->get_applied(), gdt_pdata->get_editable(), sys_pdata->get_enumeration_index() );
		  
		  gdt_pdata->change_applied ( sys_pdata->get_applied() ); // copy per pin applied 111931
		  gdt_pdata->change_editable ( sys_pdata->get_editable() ); // copy per pin editable

		  for ( copy=0; copy<array_size; copy++ )
		    {
		      vmres = 0;
		      // if ( sys_pdata->getDirty() == PROPERTY_DIRTY_APPLY ) // is pinid data changed
		      {
			switch ( GetType() )
			  {
			  case GDT_PROPERTY_TYPE_BOOLEAN :  
			    vmres = gdt_pdata->change_boolean ( sys_pdata->get_boolean(copy), copy );
			    break;
			  case GDT_PROPERTY_TYPE_CHAR : 
			    vmres = gdt_pdata->change_char ( sys_pdata->get_char(copy), copy );
			    break;
			  case GDT_PROPERTY_TYPE_UCHAR : 
			    vmres = gdt_pdata->change_uchar ( sys_pdata->get_uchar(copy), copy );
			    break;
			  case GDT_PROPERTY_TYPE_SHORT : 
			    vmres = gdt_pdata->change_short ( sys_pdata->get_short(copy), copy );
			    break;
			  case GDT_PROPERTY_TYPE_USHORT : 
			    vmres = gdt_pdata->change_ushort ( sys_pdata->get_ushort(copy), copy );
			    break;
			  case GDT_PROPERTY_TYPE_INT: 
			    vmres = gdt_pdata->change_int ( sys_pdata->get_int(copy), copy );
			    break;
			  case GDT_PROPERTY_TYPE_UINT: 
			    vmres = gdt_pdata->change_uint ( sys_pdata->get_uint(copy), copy );
			    break;
			  case GDT_PROPERTY_TYPE_FLOAT: 
			    vmres = gdt_pdata->change_float ( sys_pdata->get_float(copy), copy );
			    break;
			  case GDT_PROPERTY_TYPE_DOUBLE: 
			    vmres = gdt_pdata->change_double ( sys_pdata->get_double(copy), copy );
			    break;
			  case GDT_PROPERTY_TYPE_ENUM: 
			    vmres = gdt_pdata->change_enum (sys_pdata->get_enum(copy), copy );
			    break;
			  case GDT_PROPERTY_TYPE_STRING: 
			    vmres = gdt_pdata->change_str ( sys_pdata->get_string(copy), copy );
			    break;

			  case GDT_PROPERTY_TYPE_TABLE: 
			    {
			      int row=0, rows = sys_pdata->num_table_rows();
			      for (row=0; row<rows; row++) // this will copy the contents by [row][copy(col)]....  
				{ 
				  vmres = gdt_pdata->change_tablestr ( sys_pdata->get_table_string(row, copy), row, copy );
				  vmres = gdt_pdata->change_tableattr ( sys_pdata->get_table_attr(row, copy), row, copy ); 
				  TR_DEBUG8( GDT, BIT_26, 0, 
				  "GDTPropertyRef::SystemToGdt() Table g%dx%d(s%dx%d) writing [%d][%d] = %s,0x%X    SYS->GDT",
					     gdt_pdata->num_table_rows(), gdt_pdata->num_table_cols(),
					     sys_pdata->num_table_rows(), sys_pdata->num_table_cols(),
					     row, copy, sys_pdata->get_table_string(row, copy),
					     (int)sys_pdata->get_table_attr(row, copy));
				}
			    }
			    break;

			  default: break;
			  }
			if (vmres > 0 )
			  {
			    TR_DEBUG2( GDT, BIT_26, 0, 
			   "GDTPropertyRef::SystemToGdt() %s FAILED to change data in handle[%d]  SYS->GDT",
				       GetName()?GetName():"NULL", handles[nn] );
			  }
			else
			  {
			    TR_DEBUG3( GDT, BIT_26 | BIT_12, 0, 
			    "GDTPropertyRef::SystemToGdt() %s change handle[%d] to %s  SYS->GDT",
				       GetName()?GetName():"NULL", 
				       handles[nn], EV_NS(get_any_string( handles[nn] )) );
			  }
 		      }
		    }
		  if ( forward_apply == TX_SWAT_APPLIES ) 
		    {
		      sys_pdata->change_applied(0); // clear pin data
		    }

		  sys_pdata->setDirty (PROPERTY_DIRTY_NONE); // clear flag after transfer 
		}
	    }
	}
      return 0;
    }
  return 1; 
}

 // move gdt data to system
int GDTPropertyRef::GdtToSystem ( VIntArray &handles,  // handles to the db slots  
				  EVD_GDTProperty *vm_prop, 
				  GDT_BUFFER_TYPE to_buffer, 
				  int forward_apply,
				  int , // spare1,
				  int ) // spare2 )
{
  int numpins = handles.LargestDefined() >=0 ? handles.LargestDefined()+1 : 0;
  if (vm_prop && numpins > 0 ) // property in the gdt
    {
      EVD_GDTPropertyData *gdt_pdata = NULL; // gdt per pin property data
      GDTPropertyData *sys_pdata = NULL;     // system per pin data
      int nn = 0; // numpins = vm_prop->num_pinids(); // number of pins will be the same unless
      int copy = 0, array_size = 0;
      int dataindex = -1;
      // numpins = sizeof(gdt_handle) / sizeof (int); // 111933

      for ( nn=0; nn<numpins; nn++)
	{
	  TR_DEBUG2( GDT, BIT_25 | BIT_12, 0, 
		     "GDTPropertyRef::GdtToSystem() input handles[%d] = guid%u        GDT->SYS",
		     nn, handles[nn] );
	} 

      // send gdt data into shared memory
      if ( to_buffer == GDT_BUFFER_APPLY        // copy GDT property to system propertydef
	   || to_buffer == GDT_BUFFER_STORED )  // copy GDT property to system stored state buffer
	{
	  TR_DEBUG6( GDT, BIT_25, 0, 
		     "GDTPropertyRef::GdtToSystem ([%d],0x%X,%d,%s) %s with %d pins of data    GDT->SYS",
		     numpins,
		     vm_prop, 
		     (int)to_buffer,
		     forward_apply ==0?"SWAT_APPLIES":"FORWARD_APPLIES", 
		     vm_prop?EV_NS(vm_prop->get_name()):"NULL",
		     numpins );

	  // iterate thru pins, copy only changed values if going to GDT_BUFFER_APPLY,
	  // copy ALL values if we are capturing the stored state with GDT_BUFFER_STORED.
	  for ( nn=0; nn<numpins; nn++) 
 	    {
	      // there is a 1:1 corespondence to the pinlist delivered and the contents of those pins
	      gdt_pdata = vm_prop->obtain_property_data ( nn ); // get our type dependent prop-pin data

	      dataindex = GuidToIndex( handles[nn] );  // on the sys side, the correct pin must be fetched
	      TR_DEBUG5( GDT, BIT_25, 0,
			 "GDTPropertyRef::GdtToSystem() processinghandle[%d] = gdt index %d, sys guid%u = index %d, gdat=0x%X",
			 nn, nn, handles[nn], dataindex, gdt_pdata );
	      if ( to_buffer == GDT_BUFFER_APPLY ) // transfer gdt property to apply buffer
		{ 
		  if ( dataindex > -1 ) // dont seg on bad data
		    {
		      sys_pdata = m_apply_array[dataindex].dref(); // obtain 
		      TR_DEBUG4( GDT, BIT_25, 0, 
				 "GDTPropertyRef::GdtToSystem(%d) using m_apply_array[%d] for guid%u, sdata = 0x%X",
				 nn, dataindex, handles[nn], sys_pdata );
		    }
		  else //sys_pdata = NULL;
		    //if ( sys_pdata == NULL && handles[nn] >= 0 ) // not created yet - do it 
		    {
		      dataindex = m_apply_array.LargestDefined()+1; // get append location
		      m_apply_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
		      sys_pdata = m_apply_array[dataindex].dref();
		      sys_pdata->set_guid ( handles[nn] );
		      TR_DEBUG5( GDT, BIT_25, 0,
				 "GDTPropertyRef::GdtToSystem(%d) %d slots, created m_apply_array[%d] 0x%X for guid%u",
				 nn, m_apply_array.LargestDefined()+1, dataindex, sys_pdata, handles[nn] );
		    }
		}
	      else if ( to_buffer == GDT_BUFFER_STORED ) // transfer gdt property to stored state buffer
		{ 
		  if ( dataindex > -1 ) // dont seg on bad data
		    sys_pdata = m_stored_array[dataindex].dref(); // obtain 
		  else sys_pdata = NULL;

		  if (sys_pdata == NULL && handles[nn] >= 0 ) // not created yet - do it 
		    {
		      dataindex = m_stored_array.LargestDefined()+1; //append location
		       m_stored_array[dataindex] = new (BASE_SHARED_SHMINFO) GDTPropertyData;
		      sys_pdata = m_stored_array[dataindex].dref();
		      sys_pdata->set_guid ( handles[nn] );
		    }
		}

	      TR_DEBUG10( GDT, BIT_25, 0, 
			 "GDTPropertyRef::GdtToSystem(-.-) for %s (0x%X) g[%d]=0x%X, s[guid%d]=0x%X  %s,%s,%s %s  GDT->SYS",
			  EV_NS(vm_prop->get_name()), vm_prop, 
			  nn, gdt_pdata, handles[nn], sys_pdata,
			  vm_prop->get_status() & PROPERTY_DIRTY_APPLY ? "APL":"NAP",
			  vm_prop->get_status() & PROPERTY_DIRTY_GET ?   "GET":"NGT",
			  vm_prop->get_status() & PROPERTY_DIRTY_CHECK ? "DCK":"NDC", 
			  (gdt_pdata)?( gdt_pdata->get_status() & PROPERTY_DIRTY_GET ? "PGET":"Nget"): "gdt_pdata NULL"
			 );
	      
	      if ( gdt_pdata && sys_pdata ) // both are valid, continue with data replication
		{                           // qualify copy operation ...

		  if (to_buffer == GDT_BUFFER_APPLY) // check if enum is dirty, i.e. has new contents 
		    {
		      // copy tooltip and unit string 
		      if (vm_prop->get_tooltip() ) SetToolTip  ( vm_prop->get_tooltip() );
		      if (vm_prop->get_unit_string() ) SetUnitString ( vm_prop->get_unit_string() );

		      if ( gdt_pdata->get_type() == GDT_PROPERTY_TYPE_ENUM || gdt_pdata->get_type() == GDT_PROPERTY_TYPE_TABLE ) //exception enum handling
			{
			  int ee = 0, enx = vm_prop->num_enums(); // how many enums? 111929
			  EVD_GDTEnumeration *ex = NULL;
			  TR_DEBUG2( GDT, BIT_25, 0, 
                "GDTPropertyRef::GdtToSystem() GDT_PROPERTY_TYPE_ENUM property %s has %d gdt enum to copy   GDT->SYS",
				     EV_NS(vm_prop->get_name()), enx );
			  for ( ee=0; ee<enx; ee++ ) // copy them all
			    {
			      ex = vm_prop->get_enumeration(ee);
			      if (ex) // && ex->get_status() != ENUMERATION_DIRTY_NONE )  
				{  
				  int ne = 0, nue = ex->get_num();
				  //zapEnum(ee); // clear out old data
				  setEnum ( ex->get_name(), ee );  // create system enum container
				  for ( ne=0; ne<nue; ne++ ) // copy in gdt data
				    {
				      setEnumElement (ne, ex->get_element_name(ne),ee );
				      TR_DEBUG5( GDT, BIT_22, 0, 
                "GDTPropertyRef::GdtToSystem() copy property %s enum[%d of %d] [%d]%s  GDT->SYS",
						 EV_NS(vm_prop->get_name()),ee, enx, ne, ex->get_element_name(ne) );
				    }
				  ex->clear_status(); // were done, clear the dirty flag 
				}
			    }
			} // end enum handling
		    } 
		  
		  if ( (to_buffer == GDT_BUFFER_STORED)  // if its a Stored state capture alway do it
		       || (to_buffer == GDT_BUFFER_APPLY && ( gdt_pdata->get_status() & PROPERTY_DIRTY_GET)))
		    {                                    // other wise only replicate changed datar
		      array_size = gdt_pdata->get_num(); // watch out for arrays... and tables!
		      sys_pdata->change_enumeration_index ( gdt_pdata->get_enumindex () ); //111929

		      TR_DEBUG6( GDT, BIT_25, 0, 
				     "GDTPropertyRef::GdtToSystem(copy) property %s guid%d, num=%d, ei=%d, gap=%d, ged=%d   GDT->SYS",
				 EV_NS(vm_prop->get_name()), handles[nn], 
				 array_size, gdt_pdata->get_enumindex (), gdt_pdata->get_applied(), gdt_pdata->get_editable() );

		      if ( forward_apply == TX_FORWARD_APPLIES ) // only allow gdt to set applied state, can not clear.
			if ( gdt_pdata->get_applied() )
			  {
			    TR_DEBUG4( GDT, BIT_25, 0, 
				       "GDTPropertyRef::GdtToSystem() fa property %s guid%d, sap=%d gap=%d   GDT->SYS",
				       EV_NS(vm_prop->get_name()), handles[nn], 
				       sys_pdata->get_applied(), gdt_pdata->get_applied() );

			    sys_pdata->change_applied ( gdt_pdata->get_applied() ); // 111931
 			  }
		      gdt_pdata->change_applied (0); // clear gdt apply after reading it
		      sys_pdata->change_editable ( gdt_pdata->get_editable() );

		      if ( array_size < 1 ) array_size = 1; // and DO at least 1... sheesh
		      for ( copy=0; copy<array_size; copy++ )
			{
			  TR_DEBUG4( GDT, BIT_25, 0, 
				     "GDTPropertyRef::GdtToSystem() copying property %s guid%d, %d/%d elements GDT->SYS",
				     EV_NS(vm_prop->get_name()), handles[nn], copy, array_size );

			  switch (gdt_pdata->get_type())
			    {
			    case GDT_PROPERTY_TYPE_BOOLEAN : 
			      sys_pdata->change_boolean ( gdt_pdata->get_boolean(copy), copy, forward_apply );
			      break;
			    case GDT_PROPERTY_TYPE_CHAR :
			      sys_pdata->change_char ( gdt_pdata->get_char(copy), copy, forward_apply );
			      break;
			    case GDT_PROPERTY_TYPE_UCHAR :
			      sys_pdata->change_uchar ( gdt_pdata->get_uchar(copy), copy, forward_apply );
			      break;
			    case GDT_PROPERTY_TYPE_SHORT :
			      sys_pdata->change_short ( gdt_pdata->get_short(copy), copy, forward_apply );
			      break;
			    case GDT_PROPERTY_TYPE_USHORT :
			      sys_pdata->change_ushort ( gdt_pdata->get_ushort(copy), copy, forward_apply );
			      break;
			    case GDT_PROPERTY_TYPE_INT:
			      sys_pdata->change_int ( gdt_pdata->get_int(copy), copy, forward_apply );
			      break;
			    case GDT_PROPERTY_TYPE_UINT:
			      sys_pdata->change_uint ( gdt_pdata->get_uint(copy), copy, forward_apply );
			      break;
			    case GDT_PROPERTY_TYPE_FLOAT:
			      sys_pdata->change_float ( gdt_pdata->get_float(copy), copy, forward_apply );
			      break;
			    case GDT_PROPERTY_TYPE_DOUBLE: 
			      sys_pdata->change_double ( gdt_pdata->get_double(copy), copy, forward_apply );
			      break;
			    case GDT_PROPERTY_TYPE_ENUM: // enumeration data, only enumeration strings are handled.
				sys_pdata->change_enum ( gdt_pdata->get_enum(copy), copy, forward_apply );
 			      break;
			    case GDT_PROPERTY_TYPE_STRING: // string data
			      sys_pdata->change_string ( gdt_pdata->get_str(copy), copy, forward_apply );
			      TR_DEBUG4( GDT, BIT_25|BIT_12, 0, 
			      "GDTPropertyRef::GdtToSystem() copy property %s guid%d, str[%d] = %s GDT->SYS",
					 EV_NS(vm_prop->get_name()), handles[nn], 
					 copy, EV_NS(gdt_pdata->get_str(copy)) );
			      break;
			    case GDT_PROPERTY_TYPE_TABLE: // string data
			      {
				int row=0, rows = gdt_pdata->num_table_rows();
 				for ( row=0; row<rows; row++)
				  {
				    sys_pdata->change_table ( gdt_pdata->get_tablestr (row,copy), row, copy, forward_apply );
				    sys_pdata->change_tableattr ( gdt_pdata->get_tableattr (row,copy), row, copy );
 				    TR_DEBUG10( GDT, BIT_25|BIT_12, 0, 
			     "GDTPropertyRef::GdtToSystem(--) copy property %s guid%d, g%dx%d s%dx%d, table[%d,%d] = %s,0x%X  GDT->SYS",
					       EV_NS(vm_prop->get_name()), handles[nn], 
					       gdt_pdata->num_table_rows(), gdt_pdata->num_table_cols(),
					       sys_pdata->num_table_rows(), sys_pdata->num_table_cols(),
						row, copy, EV_NS(gdt_pdata->get_tablestr(row,copy)),
						(int)gdt_pdata->get_tableattr (row,copy)  );
 				  }
			      }
			      break;
			    default: break;
			    }
			}
		    }
		  // copy valid state, for the gdt its property global, for sys its per guid
		  sys_pdata->change_valid ( ( vm_prop->get_state() & PROPERTY_STATE_VALID )?1:0 ); 

		  // clear apply state if not forwarded
		  if ( forward_apply == TX_SWAT_APPLIES )
		    sys_pdata->change_applied (0);

		  // clear dirty
		  sys_pdata->setDirty (PROPERTY_DIRTY_NONE); 

		  TR_DEBUG7( GDT, BIT_25, 0, 
			     "GDTPropertyRef::GdtToSystem %s (0x%X) guid%d fa=%s,   %s,%s,%s GDT->SYS ",
			     EV_NS(vm_prop->get_name()), vm_prop, handles[nn],
			     forward_apply ==0?"SWAT_APPLIES":"FORWARD_APPLIES",
			     vm_prop->get_status() & PROPERTY_DIRTY_APPLY ? "APL":"NAP",
			     vm_prop->get_status() & PROPERTY_DIRTY_GET ?   "GET":"NGT",
			     vm_prop->get_status() & PROPERTY_DIRTY_CHECK ? "DCK":"NDC" );
		  
 		} // both gdt_pdata and sys_pdata are valid
	    } // end of per-pin action
  	  
 	  //  HEY! this is a property attribute! you cant reset it per site!!! moved to PostExecute
	  // vm_prop->reset_status (PROPERTY_DIRTY_CHECK); // reset this too
	  // vm_prop->reset_status (PROPERTY_DIRTY_GET );
	  // vm_prop->reset_status (PROPERTY_DIRTY_APPLY);	  
	  // setEditable ( vm_prop->get_state() & PROPERTY_STATE_EDITABLE ); // copy editable state
	  // setChecked ( vm_prop->get_state() & PROPERTY_STATE_CHECKED ); // copy Checked start
	  return 0;
	}
    }
  return 1;
}

int GDTPropertyRef::getApplied( VIntArray& handles, int doall ) 
{
  int applies = 0;
  int nn = 0, nslots = 0;
  if ( doall == true ) // do all
    {
      nslots = m_apply_array.LargestDefined()+1; 
      GDTPropertyData *ed = NULL;
      for ( nn=0; nn<nslots; nn++)  // lookup all m_pindatabase
	{
	  ed = m_apply_array[nn].dref();
	  if (ed && ed->get_guid() > 0 )
	    applies += ed->get_applied();  
	}
    }
  else // we want apply information on a specific site
    {
      int num = handles.LargestDefined() >=0 ? handles.LargestDefined()+1 : 0;
      for (nn=0; nn<num; nn++)
	{
	  applies += get_property_applied ( handles[nn] );
	}  
    }
  return applies;
}

int GDTPropertyRef::getDirty( VIntArray& handles, int doall )  
{
  int dirties = 0;
  int nn = 0, nslots = 0;

  if ( doall == true ) // do all  
    {
      nslots = m_apply_array.LargestDefined()+1; 
      GDTPropertyData *ed = NULL;
      for ( nn=0; nn<nslots; nn++)  // lookup all m_pindatabase
	{
	  ed = m_apply_array[nn].dref();
	  if (ed && ed->get_guid() > 0 && ed->getDirty() > 0 )
	    dirties++;  
	}
    }
  else // we want apply information on a specific site
    {
      int num = handles.LargestDefined() >=0 ? handles.LargestDefined()+1 : 0;
      for (nn=0; nn<num; nn++)
	{
	  dirties |= get_property_dirty ( handles[nn] );
	}  
    }
  return dirties;
}

boolean GDTPropertyRef::getDirty () 
{
  VIntArray dummu;
  return ( getDirty(dummu, true) > 0 );
}

void GDTPropertyRef::setChecked ( boolean  value) { m_checked = value; }
boolean GDTPropertyRef::getChecked()  { return m_checked; }
boolean GDTPropertyRef::IsChecked ()
{
  return (m_checked == TRUE);
}

void GDTPropertyRef::setEditable ( boolean  value){ m_editable = value; }
boolean GDTPropertyRef::getEditable() { return m_editable; } 
boolean GDTPropertyRef::IsEditable ()
{
  return (m_editable == TRUE);
}

 

//  #####  ######  ####### #######
// #     # #     #    #    #     #  #####   ######  #####     ##     #####     # onRef
// #       #     #    #    #     #  #    #  #       #    #   #  #      #       #
// #  #### #     #    #    #     #  #    #  #####   #    #  #    #     #       #
// #     # #     #    #    #     #  #####   #       #####   ######     #       #
// #     # #     #    #    #     #  #       #       #   #   #    #     #       #
//  #####  ######     #    #######  #       ######  #    #  #    #     #       #
 
GDTOperationRef::GDTOperationRef() 
  : BaseSharedObject(),
    m_name()
{
}

GDTOperationRef::GDTOperationRef(const char *name) 
  : BaseSharedObject(),
    m_name(name,BASE_SHARED_SHMINFO)
{
}

GDTOperationRef::~GDTOperationRef()
{
  if ( m_name.dref()) m_name.free();
}

void GDTOperationRef::set_name( const char*value )
{
  m_name.strcpy(value, BASE_SHARED_SHMINFO);
}

const char* GDTOperationRef::get_name() { return (const char*)m_name; }


//  #####  ######  ####### #                               ######
// #     # #     #    #    #           #    #    #  #    # #     #  ######  ######
// #       #     #    #    #           #    ##   #  #   #  #     #  #       #
// #  #### #     #    #    #           #    # #  #  ####   ######   #####   #####
// #     # #     #    #    #           #    #  # #  #  #   #   #    #       #
// #     # #     #    #    #           #    #   ##  #   #  #    #   #       #
//  #####  ######     #    #######     #    #    #  #    # #     #  ######  #
 

GDTLinkRef::GDTLinkRef() 
  : BaseSharedObject(),
    m_name(), 
    m_link(),
    m_tab(), // 115248 tab label 
    m_hwtype(-1)
{
}

GDTLinkRef::GDTLinkRef(const char *name, const char *link, const char *tab, int hwtype ) 
  : BaseSharedObject(),
    m_name(name, BASE_SHARED_SHMINFO),
    m_link(link, BASE_SHARED_SHMINFO),
    m_tab(tab, BASE_SHARED_SHMINFO),
    m_hwtype ( hwtype )
{
}

GDTLinkRef::~GDTLinkRef()
{
  if ( m_name.dref()) m_name.free();
  if ( m_link.dref()) m_link.free();
  if ( m_tab.dref()) m_tab.free();
}

void GDTLinkRef::set_name( const char *value ) 
{
   m_name.strcpy(value, BASE_SHARED_SHMINFO);
}

const char* GDTLinkRef::get_name()
{
   return (const char*)m_name;
}

void GDTLinkRef::set_link( const char *value ) 
{
   m_link.strcpy(value, BASE_SHARED_SHMINFO);
}

const char* GDTLinkRef::get_link()
{
   return (const char*)m_link;
}

void GDTLinkRef::set_tab( const char *value )  // 115248 tab label  
{
  m_tab.strcpy(value, BASE_SHARED_SHMINFO);
}

const char* GDTLinkRef::get_tab() // 115248 tab label 
{
  return (const char*)m_tab;
}

void GDTLinkRef::set_hwtype(int value )
{
  m_hwtype = value;
} 

int GDTLinkRef::get_hwtype()
{
  return m_hwtype;
}


//
/// GDTGTagRef
//

GDTGTagRef::GDTGTagRef() 
  : BaseSharedObject(),
    m_name(),
    m_visible(-1),
    m_color(-1)
{
}

GDTGTagRef::GDTGTagRef(const char*name,int vis, int col )
  : BaseSharedObject(),
    m_name(name, BASE_SHARED_SHMINFO),
    m_visible(vis),
    m_color(col)
{
}

GDTGTagRef::~GDTGTagRef()
{
  if ( m_name.dref()) m_name.free();
}

void GDTGTagRef::set_name( const char *value ) 
{
   m_name.strcpy(value, BASE_SHARED_SHMINFO);
}

const char* GDTGTagRef::get_name()
{
   return (const char*)m_name;
}



//  #####  ######  ####### #######                         ######
// #     # #     #    #    #        #    #  #    #  #    # #     #  ######  ######
// #       #     #    #    #        ##   #  #    #  ##  ## #     #  #       #
// #  #### #     #    #    #####    # #  #  #    #  # ## # ######   #####   #####
// #     # #     #    #    #        #  # #  #    #  #    # #   #    #       #
// #     # #     #    #    #        #   ##  #    #  #    # #    #   #       #
//  #####  ######     #    #######  #    #   ####   #    # #     #  ######  #

GDTEnumRef::GDTEnumRef () 
  : BaseSharedObject(),
    m_name(),
    m_elements (BASE_SHARED_SHMINFO),
    m_dirty(0)
{
}

GDTEnumRef::GDTEnumRef (const char *name) 
  : BaseSharedObject(),
    m_name(name, BASE_SHARED_SHMINFO),
    m_elements (BASE_SHARED_SHMINFO),
    m_dirty(0) 
{
}

GDTEnumRef::~GDTEnumRef()
{
  if ( m_name.dref()) m_name.free();
  int ii = 0;  //  DESTRUCT the Elements
  for (ii = 0; ii < m_elements.GetSize(); ii++)
    if (!m_elements[ii].IsNull()) 
      m_elements[ii].free();
}

 
void GDTEnumRef::Zap() // 111561 enums arent updated
{
  int ii = 0;  //  DESTRUCT the Elements
  for (ii = 0; ii < m_elements.GetSize(); ii++)
    if (!m_elements[ii].IsNull()) 
      m_elements[ii].free();
} 

void GDTEnumRef::set_element(int element, const char *estr )
{
  if ( element >= 0 )
    {
      m_elements[element].strcpy(estr, BASE_SHARED_SHMINFO);
    }
}

const char* GDTEnumRef::get_name()
{
  return m_name.dref();
}

const char* GDTEnumRef::get_element( int nn)
{
  if ( nn >= 0 )
    return m_elements[nn];
  return 0;
}

unsigned GDTEnumRef::num_elements()
{
  return m_elements.LargestDefined()+1;
}


//  #####  ######  ####### ######
// #     # #     #    #    #     #  #####    ####   #####   ######  #####    ##### yData
// #       #     #    #    #     #  #    #  #    #  #    #  #       #    #     #
// #  #### #     #    #    ######   #    #  #    #  #    #  #####   #    #     #
// #     # #     #    #    #        #####   #    #  #####   #       #####      #
// #     # #     #    #    #        #   #   #    #  #       #       #   #      #
//  #####  ######     #    #        #    #   ####   #       ######  #    #     #

GDTPropertyData::GDTPropertyData() 
  : BaseSharedObject(),
    m_type(GDT_PROPERTY_TYPE_NULL),
    m_handle(0),
    m_enum_index(0),
    m_dirty(0),
    m_apply_data(0),
    m_valid_data(1),
    m_spare(0),
    m_double_data(BASE_SHARED_SHMINFO),
    m_int_data(BASE_SHARED_SHMINFO),
    m_string_data (BASE_SHARED_SHMINFO)
{
}

GDTPropertyData::~GDTPropertyData()	
{
  m_double_data.Zap();
  m_int_data.Zap();
  int ii = 0;  //  DESTRUCT the rows
  for (ii = 0; ii < m_string_data.GetSize(); ii++)
      m_string_data[ii].Clear(ii);
}

GDT_PROPERTY_TYPE GDTPropertyData::GetType(){ return m_type; }
void GDTPropertyData::SetType(GDT_PROPERTY_TYPE gtype) { m_type = gtype; }
void GDTPropertyData::setDirty ( int value ) { m_dirty = (char)value; }
int GDTPropertyData::getDirty() const { return (int)m_dirty; }
 
guid GDTPropertyData::get_guid() const 
{
  return m_handle;
}

void GDTPropertyData::set_guid (guid value) 
{
  m_handle = value;
}

void GDTPropertyData::change_enumeration_index ( int nn )  // api for 111929 GDT enumerations
{
  TR_DEBUG3( GDT, BIT_23, 0, "GDTPropertyData::change_enumeration_index (%d) was %d, guid%u ", nn, m_enum_index, get_guid() );
  m_enum_index = nn;
}

int GDTPropertyData::get_enumeration_index () const  // api for 111929 GDT enumerations
{
  TR_DEBUG2( GDT, BIT_23, 0, "GDTPropertyData::get_enumeration_index()=%d, guid%u", m_enum_index, get_guid() ); 
  return m_enum_index;
}

void GDTPropertyData::change_applied ( int nn )  // api for 111931
{
  TR_DEBUG3( GDT, BIT_21 | BIT_11, 0, "GDTPropertyData::change_applied (%d) was %d, guid%u", nn, m_apply_data, get_guid());
  m_apply_data = (char)nn;
  if ( m_type == GDT_PROPERTY_TYPE_TABLE && nn == 0 ) // clear table applied also
    {
      int rr=0, rows = num_table_rows();
      int cc=0, cols = num_table_cols();
      int value = 0;
      for ( rr=0; rr<rows; rr++)
	{
	  for ( cc=0; cc<cols; cc++)
	    {
	      value = m_int_data[rr][cc];
	      m_int_data[rr][cc] = value & ~GDT_TCELL_APPLY; // set the table cell string
	    }
	}
    } 
}

int GDTPropertyData::get_applied () const // api for 111931
{
  if ( m_type == GDT_PROPERTY_TYPE_TABLE ) // clear table applied also
    {
      //       int rr=0, rows = num_table_rows();
      //       int cc=0, cols = num_table_cols();
      //       for ( rr=0; rr<rows; rr++)
      // 	for ( cc=0; cc<cols; cc++)
      // 	  if ( m_int_data[rr][cc] & GDT_TCELL_APPLY ) 
      // 	    {
      // 	      if ( m_apply_data == False ) // if any cell is set to apply, then the 
      // 		m_apply_data = True;       // control, by association is applied.
      return m_apply_data; // whoa, checking the table data is unnecessary.
      // 	    }
    }
  return (int)m_apply_data;
}

void GDTPropertyData::change_editable ( int nn )
{
    m_editable_data = (char)nn;
}

int GDTPropertyData::get_editable () const
{
    return (int)m_editable_data;
}

void GDTPropertyData::change_valid ( int nn )  // api for 111931
{
  TR_DEBUG3( GDT, BIT_21, 0, "GDTPropertyData::change_valid (%d) was %d, guid%u", nn, m_valid_data, get_guid());
  m_valid_data = (char)nn;
}

int GDTPropertyData::get_valid () const // api for 111931
{
  return m_valid_data;
}

int GDTPropertyData::Num() const 
{
  switch ( m_type )
    {
    case GDT_PROPERTY_TYPE_NULL: return 0;
    case GDT_PROPERTY_TYPE_BOOLEAN :    // 
    case GDT_PROPERTY_TYPE_CHAR :    // 
    case GDT_PROPERTY_TYPE_UCHAR :   // 
    case GDT_PROPERTY_TYPE_SHORT :   // 
    case GDT_PROPERTY_TYPE_USHORT :  // 
    case GDT_PROPERTY_TYPE_INT:      //
    case GDT_PROPERTY_TYPE_UINT:     // 
      return m_int_data.LargestDefined()+1;
    case GDT_PROPERTY_TYPE_FLOAT:     // double data
    case GDT_PROPERTY_TYPE_DOUBLE:     // double data
      return m_double_data.LargestDefined()+1;
    case GDT_PROPERTY_TYPE_ENUM:      // enumeration data, only enumeration strings are handled.
    case GDT_PROPERTY_TYPE_STRING :  // only check row 0... table will have more rows
      {
	const ShmStringArray &row0 = m_string_data[0];
	return row0.GetSize(); // dont add +1; 
      }
    case GDT_PROPERTY_TYPE_TABLE :  // table will have more rows, will need to use get_table_rows(),
      {                             // and get_table_cols() to know the true(r) extents.
	const ShmStringArray &row0 = m_string_data[0];
	return row0.GetSize(); // dont add +1; 
      }
    }
  return 0;
}

void GDTPropertyData::change_boolean ( char value, int arrayindex, int forward_applied  )
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_BOOLEAN);

  TR_DEBUG4( GDT, BIT_23, 0, "GDTPropertyData::change_boolean (%s,%d,%x) guid%u", 
	     value?"true":"false", arrayindex, forward_applied, get_guid() );

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY ); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied ( 0 );
      m_int_data[0][arrayindex] = (int)value; // row is hard coded to 0 for non-table use
    }
}

void GDTPropertyData::change_char ( char value, int arrayindex, int forward_applied )
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_CHAR);

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied (0 );
      m_int_data[0][arrayindex] = (int)value; // row is hard coded to 0 for non-table use
    }
}
void GDTPropertyData::change_uchar ( unsigned char value, int arrayindex, int forward_applied )
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_UCHAR);

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied (0 );
      m_int_data[0][arrayindex] = (int)value; // row is hard coded to 0 for non-table use
    }
}
void GDTPropertyData::change_short ( short value, int arrayindex, int forward_applied )
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_SHORT);

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied (0 );
      m_int_data[0][arrayindex] = (int)value; // row is hard coded to 0 for non-table use
    }
}
void GDTPropertyData::change_ushort ( unsigned short value, int arrayindex, int forward_applied )
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_USHORT);

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied (0 );
      m_int_data[0][arrayindex] = (int)value; // row is hard coded to 0 for non-table use
    }
}

void GDTPropertyData::change_int ( int value, int arrayindex, int forward_applied ) 
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_INT );

  TR_DEBUG4( GDT, BIT_23, 0, "GDTPropertyData::change_int (%d,%d,%x) guid%u", 
	     value, arrayindex, forward_applied, get_guid() );

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied (0);
      m_int_data[0][arrayindex] = value; // row is hard coded to 0 for non-table use
    }
}

void GDTPropertyData::change_uint ( unsigned int value, int arrayindex, int forward_applied ) 
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_UINT );

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied (0);
      m_int_data[0][arrayindex] = (int)value; // row is hard coded to 0 for non-table use
    }
}

void GDTPropertyData::change_double ( double value, int arrayindex, int forward_applied ) 
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_DOUBLE );

  TR_DEBUG4( GDT, BIT_23, 0, "GDTPropertyData::change_double (%g,%d,%x) guid%u", 
	     value, arrayindex, forward_applied, get_guid() );

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied (0);
      m_double_data[arrayindex] = value;
    }
}
void GDTPropertyData::change_float ( float value, int arrayindex, int forward_applied ) 
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_FLOAT );

  TR_DEBUG4( GDT, BIT_23, 0, "GDTPropertyData::change_float (%f,%d,%x) guid%u", 
	     value, arrayindex, forward_applied, get_guid() );

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied (0);
      m_double_data[arrayindex] = (double)value;
    }
}

void GDTPropertyData::change_string ( const char* value, int arrayindex, int forward_applied  ) 
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_STRING );

  TR_DEBUG4( GDT, BIT_23, 0, "GDTPropertyData::change_string (%s,%d,%x) guid%u", 
	     EV_NS(value), arrayindex, forward_applied, get_guid() );

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied (0);
      
      const char *junk = m_string_data[0][0]; // m_string_data.Get(0,0); // hack to make it usable
      m_string_data.Submit(0, arrayindex, value ); // row is hard coded to 0 for non-table use
    }
}

void GDTPropertyData::change_enum ( const char* value, int arrayindex, int forward_applied )
{
  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_ENUM );

  TR_DEBUG4( GDT, BIT_23, 0, "GDTPropertyData::change_enum (%s,%d,%x) guid%u", 
	     EV_NS(value), arrayindex, forward_applied, get_guid() );

  if ( arrayindex >= 0 ) 
    {
      setDirty (PROPERTY_DIRTY_APPLY); 
      if (forward_applied == TX_SWAT_APPLIES) change_applied (0);
      const char *junk = m_string_data[0][0]; // m_string_data.Get(0,0); // hack to make it usable
      m_string_data.Submit(0, arrayindex, value); // row is hard coded to 0 for non-table use BORKEN
    }
}

void GDTPropertyData::change_table ( const char* value, // table cell string  117084 
		      int row, int col,      // cell coords
		      int forward_applied )  // forward apply
{
 
  TR_DEBUG5( GDT, BIT_23, 0, "GDTPropertyData::change_table (%s, R%d, C%d  F%x) guid%u", 
	     EV_NS(value), row, col, forward_applied, get_guid() );
  
  if ( row < 0 || col < 0 ) return; // protect the array

  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_TABLE );

  setDirty (PROPERTY_DIRTY_APPLY); // tag property as changed
  
  const char *junk = m_string_data[row][col]; // hack to make it usable
  m_string_data.Submit(row, col, value); // set the table cell string
 
  ///@note if the string does indeed change, it should flag the attr's apply,dirty bit.

  if (forward_applied == TX_SWAT_APPLIES) // entire sheet is marked applied on propcheck without this... 
    {
      int unset = m_int_data[row][col];
      unset = unset & ~GDT_TCELL_APPLY; 
      m_int_data[row][col] = unset;
    }
  else
    m_int_data[row][col] = m_int_data[row][col] | GDT_TCELL_APPLY ; // set the table cell attribute

  TR_DEBUG6( GDT, BIT_23, 0, "GDTPropertyData::change_table (%s, R%d, C%d  F%x) guid%u, attr=0x%X  eom.", 
	     EV_NS(value), row, col, forward_applied, get_guid(),  m_int_data[row][col] );
}

void GDTPropertyData::change_tableattr (int value, // table cell string  117084 
		      int row, int col )           // cell coords
{
   TR_DEBUG4( GDT, BIT_23, 0, "GDTPropertyData::change_tableattr (%x, R%d, C%d ) guid%u", 
	      value, row, col, get_guid() );

  if ( row < 0 || col < 0 ) return; // protect the array

  if ( GetType() == GDT_PROPERTY_TYPE_NULL ) // auto type
    SetType(GDT_PROPERTY_TYPE_TABLE );
  
  // mask off unsettable data?

  // we'll turn off this for now...
  m_int_data[row][col] = value; // | GDT_TCELL_APPLY; // set the table cell string
}


char GDTPropertyData::get_boolean ( int arrayindex ) const
{
  if ( arrayindex < 0 ) return FALSE;
  else
    {
      TR_DEBUG3( GDT, BIT_23, 0, "GDTPropertyData::get_boolean (%d) = %s, guid%u", 
		 arrayindex, m_int_data[0][arrayindex]?"true":"false", get_guid() );
      return m_int_data[0][arrayindex];
    }
}

char GDTPropertyData::get_char ( int arrayindex ) const
{
  if ( arrayindex < 0 ) return FALSE;
  else
    return m_int_data[0][arrayindex];
}

unsigned char GDTPropertyData::get_uchar ( int arrayindex ) const
{
  if ( arrayindex < 0 ) return FALSE;
  else
    return (unsigned char)m_int_data[0][arrayindex];
}

short GDTPropertyData::get_short ( int arrayindex ) const
{
  if ( arrayindex < 0 ) return FALSE;
  else
    return (short)m_int_data[0][arrayindex];
}

unsigned short GDTPropertyData::get_ushort ( int arrayindex ) const
{
  if ( arrayindex < 0 ) return FALSE;
  else
    return (unsigned short)m_int_data[0][arrayindex];
}

int GDTPropertyData::get_int ( int arrayindex) const
{
  if (arrayindex < 0) return 0;
  else
    return m_int_data[0][arrayindex];
}

unsigned int GDTPropertyData::get_uint ( int arrayindex) const
{
  if (arrayindex < 0) return 0;
  else
    return (unsigned int)m_int_data[0][arrayindex];
}

float GDTPropertyData::get_float ( int arrayindex ) const
{
  if (arrayindex < 0) return 0.0;
  else
    return (float)m_double_data[arrayindex];
}

double GDTPropertyData::get_double ( int arrayindex ) const
{
  if (arrayindex < 0) return 0.0;
  else
    return m_double_data[arrayindex];
}

const char* GDTPropertyData::get_string ( int arrayindex ) const
{ 
  if ( arrayindex < 0) return NULL;
  else
    {
      TR_DEBUG3( GDT, BIT_23, 0, "GDTPropertyData::get_string (%d) = %s, guid%u", 
		 arrayindex, 
		 (const char*) m_string_data.Get(0,arrayindex) ?(const char*)m_string_data.Get(0,arrayindex)  : "NULL",
		 get_guid() );
      return m_string_data.Get(0,arrayindex);
    }
}

const char* GDTPropertyData::get_enum ( int arrayindex ) const
{ 
  if ( arrayindex < 0) return NULL;
  else
    {
      TR_DEBUG3( GDT, BIT_23, 0, "GDTPropertyData::get_enum (%d) = %s, guid%u", 
		 arrayindex, 
		 (const char*) m_string_data.Get(0,arrayindex) ?(const char*)m_string_data.Get(0,arrayindex)  : "NULL",
		 get_guid() );
      return m_string_data.Get(0,arrayindex);
    }
}

const char* GDTPropertyData::get_table_string ( int row, int col ) const  // 117084 table property
{ 
  if ( row < 0) return NULL;
  if ( col < 0) return NULL;
  
  TR_DEBUG4( GDT, BIT_23, 0, "GDTPropertyData::get_table_string (%d %d) = %s, guid%u", 
	     row, col, 
	     (const char*) m_string_data.Get(row,col) ?(const char*)m_string_data.Get(row,col) : "NULL",
	     get_guid() );
  return m_string_data.Get(row,col);
}

int GDTPropertyData::get_table_attr ( int row, int col ) const  // 117084 table property
{
  if ( row < 0 ) return 0;
  if ( col < 0 ) return 0;

  TR_DEBUG4( GDT, BIT_23, 0, "GDTPropertyData::get_table_attr (%d %d) = %X, guid%u", 
	     row, col,
	     (int)m_int_data[row][col],
	     get_guid() );
   
  return m_int_data[row][col];
}


int GDTPropertyData::num_table_rows () const  // 117084 table property
{
  return m_string_data.GetSize() == 0 ? 0 : m_string_data.GetSize(); // +1;   dont add 1 here
}

int GDTPropertyData::num_table_cols () const  // 117084 table property
{
  const ShmStringArray &row0 = m_string_data[0];
  return row0.GetSize() == 0 ? 0 : row0.GetSize(); // +1; dont add 1 here
}
