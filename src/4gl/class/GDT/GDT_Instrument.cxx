////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title an interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//    This is the base class for a gdt instrument.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/01/06       Initial implementation, val_PMOS_107227
//______________________________________________________________________________
//
////////////////////////////////////////////////////////////////////////////////
//
// Header: /vobs/src/include/GDT_Instrument.hxx
//
////////////////////////////////////////////////////////////////////////////////
/**
   @mainpage
   The EVD_GDTInstrument is a data collection module. For the GDT (EVD_GDTInstrument) 
   developer, it is an interface where instrument values (via driver calls or 
   other means) are stored and also where new values from the user are sent 
   and processed.

   The GraphicalDebugTool uses the GDT modules as data sources for pins it has 
   selected to debug. In the simplest case, there is a single pin selected which
   will utilize one GDT. In the case of many pins, multiple types of GDTs may 
   be used at one time, The user then presented with a spreadsheet containing 
   all the pins and properties sorted by GDT type, which are editable in this 
   form, and there is a control to select which pin entry will supply the block 
   diagram, when switched to that view.

*/

#ifndef GDT_INSTRUMENT_HXX
#include <GDT_Instrument.hxx>
#endif
#include <iostream>

const char *GDTBufferTypeStrings[] = { "Property", "Edit", "Stored" };
const char *PropertyTypeStrings[] = { "NULL", "BOOLEAN",
				      "CHAR",  "UCHAR",
				      "SHORT", "USHORT",
				      "INT",   "UINT",
				      "FLOAT", "DOUBLE",
				      "ENUM",  "STRING",
                                      "TABLE" };

/**
   type to string conversion function
   @param GDT_PROPERTY_TYPE  to convert to a string
   @return  string for given type
*/
const char* GDTPropertyTypeName( GDT_PROPERTY_TYPE gpt ) 
{
  if (gpt >= GDT_PROPERTY_TYPE_NULL && gpt <= GDT_PROPERTY_TYPE_TABLE )
    return PropertyTypeStrings[gpt];
  return "UNKNOWNTYPE";
}

//========================================================================
// class EVD_GDTInstrument 
//========================================================================

/// EVD_GDTInstrument constructor, all args default values
EVD_GDTInstrument::EVD_GDTInstrument()  
  :
  gdt_properties(),
  gdt_operations(),
  gdt_links(),
  gdt_gtags(),
  error_string(NULL),
  last_write()  ///< record the time of the last write to the instrument
{
	//std::cout << "EVD_GDTInstrument() constructed abc"<<std::endl;
}

///  EVD_GDTInstrument copy constructor
EVD_GDTInstrument::EVD_GDTInstrument( const EVD_GDTInstrument &other )
  :
  gdt_properties(other.gdt_properties),
  gdt_operations(other.gdt_operations),
  gdt_links(other.gdt_links),
  gdt_gtags(other.gdt_gtags),
  error_string(NULL),
  last_write()  ///< record the time of the last write to the instrument
{
  set_error_string(other.error_string);
  //std::cout << "EVD_GDTInstrument(copy) constructed abc"<<std::endl;
}

/// EVD_GDTInstrument destructor 
EVD_GDTInstrument::~EVD_GDTInstrument()
{						
	//std::cout << "EVD_GDTInstrument() destructed"<<std::endl;
  if (error_string)
    {
      delete [] error_string;
      error_string = NULL;
    }
  // zap the arrays
  EVD_GDTProperty *ptrp = NULL;
  int nn=0, num = gdt_properties.get_last()+1;
  for ( nn=0; nn<num; nn++)
    {
      ptrp = gdt_properties[nn];
      delete ptrp;
      ptrp = NULL;
      gdt_properties.nullout_pointer_address(nn);
    }
  EVD_GDTOperation *ptro = NULL;
  num = gdt_operations.get_last()+1;
  for ( nn=0; nn<num; nn++)
    {
      ptro = gdt_operations[nn];
      delete ptro;
      ptro = NULL;
      gdt_operations.nullout_pointer_address(nn);
    }
  EVD_GDTLink *ptrl = NULL;
  num = gdt_links.get_last()+1;
  for ( nn=0; nn<num; nn++)
    {
      ptrl = gdt_links[nn];
      delete ptrl;
      ptrl = NULL;
      gdt_links.nullout_pointer_address(nn);
    } 
  EVD_GDTGraphicTag  *ptrgt = NULL;
  num = gdt_gtags.get_last()+1;
  for ( nn=0; nn<num; nn++)
    {
      ptrgt = gdt_gtags[nn];
      delete ptrgt;
      ptrgt = NULL;
      gdt_gtags.nullout_pointer_address(nn);
    } 
}

//
// This is for legacy compatability. For Unison this function gets overridden in the
// UTL_GDT_Instrument wrapper.
int EVD_GDTInstrument::DoOperation(int op, const EVD_GDTPinIdArray &pins, int pinIdx)
{
    EVD_GDTPinIdArray onePin;
    const EVD_GDTPinId *px = pins.get_pin(pinIdx);
    onePin.add_pin (px->get_name(), px->get_pgid(), px->get_site(), px->get_resource(), px->get_hwtype() );
    return DoOperation (op, onePin);
}
                                                                        
                                                                        
timeval EVD_GDTInstrument::get_tnow() ///< returns evtc relative current time. 
{
  timeval nowish = { 0,0 };
  /// dont require this service at this time // gettimeofday(&nowish, NULL);
  return nowish;
}

void EVD_GDTInstrument::set_last_write( timeval tvx )  ///< sets the time of the last write in the instrument
{
  last_write = tvx;
}

int EVD_GDTInstrument::get_property_check_index() // 114358 propertycheck api addition
{ 
  return property_check_index;
}

void EVD_GDTInstrument::set_property_check_index(int value) // 114358 propertycheck api addition
{
  property_check_index = value;
}

/**
   @param value  status value to set, the value is OR-ed to the existing value
*/
void EVD_GDTInstrument::set_status(GDT_DIRTY_FLAGS value)
{
  dirty = GDT_DIRTY_FLAGS  ( dirty | value ); 
  if (value != GDT_DIRTY_NONE)
    set_last_write( get_tnow() );
}

/**
   @return  status for the instrument
*/
GDT_DIRTY_FLAGS EVD_GDTInstrument::get_status() const
{
  return dirty;
}

/**
   @return  returns true if a property check operation has occured.
*/
int EVD_GDTInstrument::is_property_checked() const 
{
  return dirty & GDT_DIRTY_CHECK;
}

/**
   @param str  sets an error string that will be shown in the
   graphicalDebugTools status area as an error. This string 
   may include '\n' to separate lines of text.
*/
void EVD_GDTInstrument::set_error_string ( const char *str ) 
{
  if (error_string)
    {
      delete []error_string;
      error_string = NULL;
    }
  if ( str )
    {
      error_string = new char [strlen(str)+1 ];
      strcpy ( error_string, str );
      set_status ( GDT_DIRTY_ERROR );
    }
}

/**
   @return  returns a const version of the current error string
*/
const char *EVD_GDTInstrument::get_error_string() const 
{
  return error_string;
}

/**
   Clears the instrument status, and iterates
   thru the properties and clears their status.
*/
void EVD_GDTInstrument::clear_status()
{
  dirty = GDT_DIRTY_NONE;  // clears ALL status
  EVD_GDTProperty *propx = NULL;
  int nn=0, num = num_properties();
  for ( nn=0; nn<num; nn++)
    {
      propx = get_property ( nn );
      if (propx)
	propx->clear_status();
    }
}

/**
   inserts a property into the instrument
   
   @param nn  is the index to insert the property at.
   @param ptr  is a pointer to a property. If the property pointer
   is NULL, the insert will be silently ignored.
*/
void EVD_GDTInstrument::insert_property ( int nn, EVD_GDTProperty *ptr )
{
  if (nn>= 0 && ptr) 
    {
      gdt_properties.insert_pointer_address( nn, ptr );
      ptr->set_parent (this); 
      set_status ( GDT_DIRTY_STRUCTURE ); // number of objects has changed
    }
}

/**
   inserts an operation into the instrument
   
   @param nn  is the index to insert the operation at.
   @param ptr  is a pointer to a property. If the operation pointer
   is NULL, the insert will be silently ignored.
*/
void EVD_GDTInstrument::insert_operation ( int nn, EVD_GDTOperation *ptr ) 
{
  if (nn>= 0 && ptr) 
    {
      gdt_operations.insert_pointer_address( nn, ptr );
      ptr->set_parent (this); 
      set_status ( GDT_DIRTY_STRUCTURE ); // number of objects has changed
    }
}

/**
   inserts an link into the instrument
   
   @param nn  is the index to insert the link at.
   @param ptr  is a pointer to a property. If the link pointer
   is NULL, the insert will be silently ignored.
*/
void EVD_GDTInstrument::insert_link ( int nn, EVD_GDTLink *ptr ) 
{
  if (nn>= 0 && ptr) 
    {
      gdt_links.insert_pointer_address( nn, ptr );
      ptr->set_parent (this); 
      set_status ( GDT_DIRTY_STRUCTURE ); // number of objects has changed
    }
}

/**
   inserts an graphictag into the instrument
   
   @param nn  is the index to insert the graphictag at.
   @param ptr  is a pointer to a property. If the graphictag pointer
   is NULL, the insert will be silently ignored.
*/
void EVD_GDTInstrument::insert_graphictag ( int nn, EVD_GDTGraphicTag *ptr ) 
{
  if (nn>= 0 && ptr) 
    {
      gdt_gtags.insert_pointer_address( nn, ptr );
      ptr->set_parent (this); 
      set_status ( GDT_DIRTY_STRUCTURE ); // number of objects has changed
    }
}

/**
   read a const EVD_GDTProperty pointer from an instrument by index
   
   @param nn  is the index of the property to return
   @return  is a const pointer to a property. If the index for the property
   is not valid, it will return NULL.
*/
const EVD_GDTProperty *EVD_GDTInstrument::read_property ( int nn ) const
{
  if ( nn < 0 ) return NULL;
  return gdt_properties[nn];
}

/**
   read a const EVD_GDTGraphicTag pointer from an instrument by index
   
   @param nn  is the index of the graphictag to return
   @return  is a const pointer to a graphictag. If the index for the graphictag
   is not valid, it will return NULL.
*/
const EVD_GDTGraphicTag *EVD_GDTInstrument::read_graphictag ( int nn ) const
{
  if ( nn < 0 ) return NULL;
  return gdt_gtags[nn];
}

/**
   read a const EVD_GDTPropertyData pointer from an instrument by indexing
   
   @param nn  is the index of the property to get the data from.
   @param mm  is the pinid index for the data
   @return  is a const pointer to a EVD_GDTPropertyData. If either the indexes  
   are not valid, it will return NULL.
*/
const EVD_GDTPropertyData *EVD_GDTInstrument::read_property_data ( int nn, int mm ) const
{
  if ( nn < 0 || mm < 0 ) return NULL;
  const EVD_GDTProperty *propx = read_property ( nn );
  if ( propx )
    return propx->read_property_data (mm);
  return NULL;
}

/**
   get an editable EVD_GDTProperty pointer from an instrument by index
   
   @param nn  is the index of the property to return
   @return  returns a pointer to a property. If the index for the property 
   is not valid, it will return NULL.
*/
EVD_GDTProperty *EVD_GDTInstrument::get_property ( int nn )
{
  if ( nn < 0 ) return NULL;
  return gdt_properties[nn];
}

/**
   get an editable EVD_GDTProperty pointer from an instrument by name
   
   @param nn  is the name of the property to return
   @return  returns a pointer to a property. If the name is not found,
   it will return NULL. 
*/
EVD_GDTProperty *EVD_GDTInstrument::get_property ( const char *nam  )
{
  int nn = find_property ( nam );
  if ( nn < 0 ) return NULL;
  return gdt_properties[nn];
}

/**
   get an editable EVD_GDTOperation pointer from an instrument by index
   
   @param nn  is the index of the operation to return
   @return  returns a pointer to an operation. If the index for the property 
   is not valid, it will return NULL.
*/
EVD_GDTOperation *EVD_GDTInstrument::get_operation ( int nn )
{
  if ( nn < 0 ) return NULL;
  return gdt_operations[nn];
}

/**
   get an editable EVD_GDTLink pointer from an instrument by index
   
   @param nn  is the index of the link to return
   @return  returns a pointer to a link. If the index for the property 
   is not valid, it will return NULL.
*/
EVD_GDTLink *EVD_GDTInstrument::get_link ( int nn )
{
  if ( nn < 0 ) return NULL;
  return gdt_links[nn];
}

/**
   get an editable EVD_GDTGraphicTag pointer from an instrument by name
   
   @param nn  is the name of the GraphicTag to return
   @return  returns a pointer to a GraphicTag. If the name is not found,
   it will return NULL. 
*/
EVD_GDTGraphicTag *EVD_GDTInstrument::get_graphictag ( const char *name )
{
  int nn = find_graphictags( name );
  if ( nn < 0 ) return NULL;
  return gdt_gtags[nn];
}

/**
   get an editable EVD_GDTGraphicTag pointer from an instrument by index
   
   @param nn  is the index of the GraphicTag to return
   @return  returns a pointer to a GraphicTag. If the index for the property 
   is not valid, it will return NULL.
*/
EVD_GDTGraphicTag *EVD_GDTInstrument::get_graphictag ( int nn )
{
  if ( nn < 0 ) return NULL;
  return gdt_gtags[nn];
}


/**
   finds the index of a named property in an instrument.
   
   @param nn  is the name of the property to find 
   @return  returns the index to the property. If the name is not found,
   it will return -1. 
*/
int EVD_GDTInstrument::find_property ( const char* name )
{
  EVD_GDTProperty *propx = NULL;
  int nn = 0, num = num_properties();
  for ( nn=0; nn<num; nn++)
    {
      propx = gdt_properties[nn];
      if ( name && propx && propx->get_name() )
	if ( strcmp ( name, propx->get_name() ) == 0 ) return nn;
    } 
  return -1;
}

/**
   finds the index of a named GraphicTag in an instrument.
   
   @param name  is the name of the GraphicTag to find 
   @return  returns the index to the GraphicTag. If the name is not found,
   it will return -1. 
*/
int EVD_GDTInstrument::find_graphictags ( const char* name )
{
  EVD_GDTGraphicTag *xx = NULL;
  int nn = 0, num = num_graphictags();
  for ( nn=0; nn<num; nn++)
    {
      xx = gdt_gtags[nn];
      if ( name && xx->get_name() )
	if ( strcmp ( name, xx->get_name() ) == 0 ) return nn;
    } 
  return -1;
}

/**
   @return  returns the number of properties in the instrument
*/
int EVD_GDTInstrument::num_properties() const
{
  int num = gdt_properties.get_last();
  return (num >=0 ? num+1 : 0);
}

/**
   @return  returns the number of operations in the instrument
*/
int EVD_GDTInstrument::num_operations() const
{
  int num = gdt_operations.get_last();
  return (num >=0 ? num+1 : 0);
}

/**
   @return  returns the number of links in the instrument
*/
int EVD_GDTInstrument::num_links() const
{
  int num = gdt_links.get_last();
  return (num >=0 ? num+1 : 0);
}

/**
   @return  returns the number of GraphicTags in the instrument
*/
int EVD_GDTInstrument::num_graphictags() const
{
  int num = gdt_gtags.get_last();
  return (num >=0 ? num+1 : 0);
}


/**
   OnLoad() is a service that allows the developer to perform a GDT
   specific action before a test program is loaded. By default, no 
   action is defined.
   @return true is returned for a successful operation. false if
   there was a failure
*/
int EVD_GDTInstrument::OnLoad() 
{ 
  return true; 
} 

/**
   OnUnload() is a service that allows the developer to perform a GDT
   specific action while the test program is being unloaded. By default,
   no action is defined.
   @return true is returned for a successful operation. false if
   there was a failure
*/
int EVD_GDTInstrument::OnUnload()  
{ 
  return true; 
} 

// Dump the pins parameter passed into the method for diagnostic purposes
void EVD_GDTInstrument::op_dump_pins(const EVD_GDTPinIdArray &pins, const char* idString)
{
  if (idString)
    fprintf( stderr, idString );
  int nn=0, np = 0;
  const EVD_GDTPinId *pinx = NULL;
  np = pins.get_num();
  for (nn=0; nn<np; nn++)
    {
      pinx = pins.get_pin(nn);
      fprintf ( stderr, 
		"pin[%d] name %s, pgid %d, site %d, resource %d hwtype %d\n",
		nn,
		pinx->get_name(),
		pinx->get_pgid(),
		pinx->get_site(),
		pinx->get_resource(),
		pinx->get_hwtype());
    }
}

// dump all values in the GDT for diagnostic purposes.
void EVD_GDTInstrument::op_dump_values(const EVD_GDTPinIdArray &pins, const char* idString)
{
  if (idString)
    fprintf( stderr, idString );
  int pr = 0, props = num_properties(); 
  int pi = 0, pinmax = pins.get_num(); 
  const char *xname = NULL;
  GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
  const EVD_GDTProperty *propx = NULL; 
  const EVD_GDTPinId *pinx = NULL;
  const EVD_GDTPropertyData *datax = NULL;

  fprintf( stderr, "EVD_GDTInstrument::op_dump_values() of %d pins\n", pinmax );
  
  for ( pr = 0; pr<props; pr++ ) // iterate thru all properties 
    {
      propx = read_property (pr); // get property object
      if ( propx )
	{
	  xname = propx->get_name();  // get the name of the property 
	  xtype = propx->get_type();  // get the data type of the property

	  fprintf ( stderr, "[%2d] ", pr ); // start the report ... 
	  fprintf ( stderr, "%20s ", xname );
	  fprintf ( stderr, "%20s ", GDTPropertyTypeName(xtype) );
	  fprintf ( stderr, "%6s ",  propx->get_status() != PROPERTY_DIRTY_NONE ? "DIRTY" : " --- " );

	  for ( pi = 0; pi<pinmax; pi++ )   // iterate thru all the per-pin data 
	    {
	      pinx = pins.get_pin(pi);  // read a pin object 

	      datax = read_property_data ( pr, pi );  // read per-pin data
	      if ( pi != 0) fprintf ( stderr, "%53s ", " " );
          
	      fprintf ( stderr, "[%2d]  ", pi );
	      if (pinx)   // report the pin name od this index
          {
              //32_to_64 porting
              if(pinx->get_name())
                fprintf ( stderr, "%12s ", pinx->get_name());
              else
                  fprintf ( stderr, "pin%d", pi );
          }
	      else fprintf ( stderr, "pin%d ", pi );

	      if (datax)  // if there is per-pin data to report
		{     // output a string version of the data, and its status.
		  fprintf ( stderr, "%12s ", propx->get_any_string (pi)?propx->get_any_string (pi) : "NULL"  );
		  fprintf ( stderr, "%6s ", datax->get_status() != PROPERTY_DIRTY_NONE ? "DIRTY" : " --- " );
		  fprintf ( stderr, "%s", propx->get_property_applied (pi)==0 ? "NAP":"APL" );
		  fprintf ( stderr, " enum(%d)", propx->get_pin_enumeration(pi) );
		}
	      else fprintf ( stderr, "%16s ", "NULL " );
	      

	      fprintf ( stderr, "\n" );
	    }
	  if(xtype == GDT_PROPERTY_TYPE_ENUM || xtype == GDT_PROPERTY_TYPE_TABLE ) // do additional reporting
	    {
	      int ee=0, ef=0, en=propx->num_enums();
	      const EVD_GDTEnumeration *ex = NULL;
	      for ( ee=0; ee<en; ee++ )
		{
		  ex = propx->read_enumeration(ee);
		  if (ex)
		    {
		      fprintf ( stderr, "\t\t%s Enumeration[%d,%d] = %s\n", 
				xname, ee, ex->get_num(), ex->get_name()?ex->get_name():"Unnamed" );
		      for ( ef=0; ef< ex->get_num(); ef++ )
			{
			  fprintf ( stderr, "\t\t\tElement[%d] = %s\n", 
				    ef, ex->get_element_name(ef)?ex->get_element_name(ef) :"Unnamed" );
			}
		    }
 		}
	    }
	}
    }
}

// report only changed values for diagnostic purposes
void EVD_GDTInstrument::report_changes (const EVD_GDTPinIdArray &pins, const char* idString) 
{
  if (idString)
    fprintf( stderr, idString );
  int pr = 0, props = num_properties(); 
  int pi = 0, pinn = pins.get_num(); 
  const char *xname = NULL;
  GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
  const EVD_GDTProperty *propx = NULL; 
  const EVD_GDTPropertyData *datax = NULL;
  const EVD_GDTPinId *pinx = NULL;
  
  fprintf( stderr, "EVD_GDTInstrument::report_changes() New Data list\n" );
  
  for ( pr = 0; pr<props; pr++ ) // iterate thru properties 
    {
      propx = read_property (pr); // get property
      if ( propx )
	{
	  if ( propx-> has_new_values() )  // data has been changed from an APPLY operation.
	    {
	      xname = propx->get_name();  // get name 
	      xtype = propx->get_type();   // data type
	      for ( pi = 0; pi<pinn; pi++ ) // iterate thru pin-property data 
		{
		  datax = read_property_data ( pr, pi );
		  pinx = pins.get_pin(pi);
		  if ( datax && datax->get_status() != PROPERTY_DIRTY_NONE )
		    {
		      fprintf ( stderr, "property %s ", xname?xname:"Unknown" );
		      fprintf ( stderr, "(%s), ", GDTPropertyTypeName(xtype) );
		      if (pinx)
              {
                  //32_to_64 porting
                  if (pinx->get_name())
                     fprintf ( stderr, "pin %s ", pinx->get_name());
                  else
                      fprintf ( stderr, "pin %d", pi );
              }
		      fprintf ( stderr, "= %s %s\n", propx->get_any_string(pi)?propx->get_any_string(pi) : "NULL",
			 propx->get_property_applied(pi)==0 ? "nap":"apl" );
		    }
		}
	    }
	}
    }
  fprintf( stderr, "\n" );
}



//========================================================================
/**
   @class  EVD_GDTProperty 
   @param nme  is the name of the property
   @param typ  is the type of the property
   @param unitstr  is the unit string for the float, double properties
   @param tip  the tooltip 
   @param propchk  tags a property to do PropertyCheck
*/
//========================================================================
EVD_GDTProperty::EVD_GDTProperty(const char *nme, 
				 GDT_PROPERTY_TYPE typ,
				 const char *unitstr,
				 int editable,
				 const char *tip,
				 int propchk )
    : name (NULL),
      tooltip (NULL),
      unit_string (NULL),
      type(typ),
      property_data(),
      dirty(PROPERTY_DIRTY_NONE),
      state (PROPERTY_STATE_VALID),
      enumeration_cache(),
      IParent (NULL),
      m_hwtype()
{
    set_name(nme);
    set_tooltip(tip);
    set_unit_string(unitstr);
    set_valid (1);
    set_read_only(editable == 0);
    set_editable (editable);
    set_check ( propchk );
}

/**
   @class  EVD_GDTProperty 
   @param str  is the name of the property
*/
EVD_GDTProperty::EVD_GDTProperty(const char* str) 
  : name (NULL),
    tooltip (NULL),
    unit_string (NULL),
    type(GDT_PROPERTY_TYPE_NULL),
    property_data(),
    dirty(PROPERTY_DIRTY_NONE),
    state (PROPERTY_STATE_VALID),
    enumeration_cache(),
    IParent (NULL),
    m_hwtype()
{
  set_name(str);
}

/**
   @class  EVD_GDTProperty 
*/
EVD_GDTProperty::EVD_GDTProperty()
  : name (NULL),
    tooltip (NULL),
    unit_string (NULL),
    type(GDT_PROPERTY_TYPE_NULL),
    property_data(),
    dirty(PROPERTY_DIRTY_NONE),  
    state (PROPERTY_STATE_VALID),
    enumeration_cache(),
    IParent (NULL),
    m_hwtype()
{
}

/** destructor */
EVD_GDTProperty::~EVD_GDTProperty()
{
  IParent = NULL;
  EVD_GDTPropertyData *ptr = NULL;
  int nn = 0, num = property_data.get_last()+1;
  for ( nn=0; nn<num; nn++)
    {
      ptr = property_data[nn];
      delete ptr;
      ptr = NULL;
      property_data.nullout_pointer_address(nn);
    }
  EVD_GDTEnumeration *eptr = NULL;
  num = enumeration_cache.get_last()+1;
  for ( nn=0; nn<num; nn++)
    {
      eptr = enumeration_cache[nn];
      delete eptr;
      eptr = NULL;
      enumeration_cache.nullout_pointer_address(nn);
    }
  if ( name )
    {
      delete [] name;
      name = NULL;
    }
  if ( tooltip )
    {
      delete [] tooltip;
      tooltip = NULL;
    }
  if ( unit_string)
    {
      delete [] unit_string;
      unit_string = NULL;
    }

  EVD_HwExist *hptr = NULL;
  num = m_hwtype.get_last()+1;
  for ( nn=0; nn<num; nn++)
    {
      hptr = m_hwtype[nn];
      delete hptr;
      hptr = NULL;
      m_hwtype.nullout_pointer_address(nn);
    }
}

/** 
    sets the parent EVD_GDTInstrument, which is used to
    update the parents status and access times
    @param iparent pointer
*/
void EVD_GDTProperty::set_parent (EVD_GDTInstrument *iparent ) 
{
  IParent = iparent;
}

/** set_property_exists
    @param hwtype  set for a hwtype 
    @param state   state for the hwtype
*/
void EVD_GDTProperty::set_property_exists ( int hwtype, int state ) // 126603 set for a hwtype
{
  int nn=0, num = num_property_exists();
  for ( nn=0; nn<num; nn++)
    {
      if ( m_hwtype[nn] && m_hwtype[nn]->GetHwtype() == hwtype )
	{
	  m_hwtype[nn]->SetExist(state);
	  return;
	}
    }
  // if we got here create something
  EVD_HwExist *he = new EVD_HwExist ( hwtype, state );
  m_hwtype.insert_pointer_address( num, he ); 
  // printf ( "set_property_exists (%d,%d) added at %d\n",  hwtype, state, num );  
  if (IParent) IParent->set_status (GDT_DIRTY_PROPERTY);
  
}

int EVD_GDTProperty::get_property_exists ( int hwtype ) // 126603 retrieve exists state 
{
  int nn=0, num = num_property_exists();
 
  // printf ( "get_property_exists (%d) %d avaliable\n", hwtype, num );  

   for ( nn=0; nn<num; nn++)
    {
      if ( m_hwtype[nn] && m_hwtype[nn]->GetHwtype() == hwtype )
	{
	  return m_hwtype[nn]->GetExist();
	}
    }
  return false;
}

int EVD_GDTProperty::num_property_exists()  // 126603 how many hwtypes are encoded
{
  int num = m_hwtype.get_last();  
  return ( num >= 0 ? num+1 : 0 );
}

int EVD_GDTProperty::get_exists_hwtype ( int indx ) // 126603 retrieve exists hwtype 
{
  if ( indx >= 0 && indx < num_property_exists() )
    {
      return m_hwtype[indx]->GetHwtype(); 
    }
  return -1;
}

/**
   @param nn  is the index to the data 
   @return  returns const pin data 
*/
const EVD_GDTPropertyData *EVD_GDTProperty::read_property_data ( int nn ) const
{
  return property_data[nn];
}

/**
   @param nn  is the index to the data 
   @return  returns pin data 
*/
EVD_GDTPropertyData *EVD_GDTProperty::get_property_data ( int nn )
{
  return property_data[nn];
}

/**
   Obtain will return already created data, if the data doesnt exist, it
   will be created then returnd.
   @param nn  is the index to the data 
   @return  returns pin data 
*/
EVD_GDTPropertyData *EVD_GDTProperty::obtain_property_data ( int nn )
{
  if ( property_data[nn] == NULL )
    {
      EVD_GDTPropertyData *ptr = new EVD_GDTPropertyData(type);
      property_data.insert_pointer_address( nn, ptr );
      if (IParent) IParent->set_status (GDT_DIRTY_PROPERTY);
      return ptr;
    }
  else
    return property_data[nn];
}


/**
   @param str  sets the name of the property
 */
void EVD_GDTProperty::set_name ( const char *str )
{
  if (name)
    {
      delete [] name;
      name = NULL;
    }
  if ( str )
    {
      name = new char [strlen(str)+1 ];
      strcpy ( name, str );
      if (IParent) IParent->set_status (GDT_DIRTY_PROPERTY);
    }  
}

/**
   @return  returns the name of the property
 */
const char *EVD_GDTProperty::get_name() const
{
  return name;
}

/**
@param str  sets the string for the tooltip
 */
void EVD_GDTProperty::set_tooltip ( const char *str )
{
  if (tooltip)
    {
      delete [] tooltip;
      tooltip = NULL;
    }
  if ( str )
    {
      tooltip = new char [strlen(str)+1 ];
      strcpy ( tooltip, str );
      if (IParent) IParent->set_status (GDT_DIRTY_PROPERTY);
    }  
}

/**
   @return returns the property tooltip string
 */
const char *EVD_GDTProperty::get_tooltip () const
{
  return tooltip;
}

/**
   @return returns the unit string for float, double properties
 */
const char *EVD_GDTProperty::get_unit_string()
{
  return unit_string;
}

/**
   sets the unit string for float, double properties
 */
void EVD_GDTProperty::set_unit_string ( const char *str )
{
  if (unit_string)
    {
      delete [] unit_string;
      unit_string = NULL;
    }
  if ( str )
    {
      unit_string  = new char [strlen(str)+1 ];
      strcpy ( unit_string, str );
      if (IParent) IParent->set_status (GDT_DIRTY_PROPERTY);
    }  
}

/**
   sets or changes the type of a property
   @param itype set the type of property
 */
void EVD_GDTProperty::set_type ( GDT_PROPERTY_TYPE itype )
{
  type = itype;
  int nn =0, num = 1;   // also type the data storage
  EVD_GDTPropertyData *pdata = NULL;
  for ( nn=0; nn<num; nn++)
    {
      pdata = get_property_data ( nn );
      if ( pdata)
	{
	  pdata->set_type (itype);
	  if (IParent) IParent->set_status (GDT_DIRTY_PROPERTY);
	}
    }
}

/**
   @return returns the type of property
 */
GDT_PROPERTY_TYPE EVD_GDTProperty::get_type() const
{
  return type;
}

/**
   @param value  OR bitwise the status 
 */
void EVD_GDTProperty::set_status ( PROPERTY_DIRTY_FLAGS value )
{
  dirty = PROPERTY_DIRTY_FLAGS  ( dirty | value ); 
}

/**
   @param istatus resets bitwise the status value
 */
void EVD_GDTProperty::reset_status ( PROPERTY_DIRTY_FLAGS istatus ) 
{
  dirty = PROPERTY_DIRTY_FLAGS ( dirty & ~istatus );
}

/**
   @return returns the status of the property
 */
PROPERTY_DIRTY_FLAGS EVD_GDTProperty::get_status() const
{
  return dirty;
}

/**
   Clears the property status, also clears the data status, and the 
   enumeration(s) status if used.
*/
void EVD_GDTProperty::clear_status ()
{
  dirty = PROPERTY_DIRTY_NONE;
  int nn =0, num = num_pinids(), exn = num_enums();   // also type the data storage
  EVD_GDTEnumeration *ex = NULL;
  for ( nn=0; nn<exn; nn++)
    {
      ex = get_enumeration(nn);
      if (ex) ex->clear_status();
    }
  EVD_GDTPropertyData *pdata = NULL;
  for ( nn=0; nn<num; nn++)
    {
      pdata = get_property_data ( nn );
      if (pdata)
	pdata->clear_status();
    }
}

/**
   number of pins that are in the data area
   @return number of pinids in the property data 
*/
int EVD_GDTProperty::num_pinids() const
{
  int num = property_data.get_last();  
  return (num >=0 ? num+1 : 0);
}

/**
   number of enumerations that are in the property.
   @return number of enumerations 
*/
int EVD_GDTProperty::num_enums() const
{
  int num = enumeration_cache.get_last();  
  return (num >=0 ? num+1 : 0);
}

/**
   returns a read-only EVD_GDTEnumeration from the Property
   @param num  is the index of the wanted enumeration. 
   @return  returns the EVD_GDTEnumeration pointer, or NULL if the index was invalid
   or there is no enumeration at the index.
*/
const EVD_GDTEnumeration* EVD_GDTProperty::read_enumeration(int num) const
{
  if ( num < 0 ) return NULL;
  return enumeration_cache[num]; //enumeration;
}  

/**
   returns an editable EVD_GDTEnumeration from the Property
   @param num  is the index of the wanted enumeration
   @return  returns the EVD_GDTEnumeration pointer, or NULL if the index was invalid
   or there is no enumeration at the index.
*/
EVD_GDTEnumeration* EVD_GDTProperty::get_enumeration(int num)
{
  if ( num < 0 ) return NULL;
  return enumeration_cache[num]; //enumeration;
}  

/**
   returns an editable EVD_GDTEnumeration from the Property. If the 
   requested index does not contain an EVD_GDTEnumeration, it will be 
   created and returned.
   @param namex  is the name for the enumeration, if it needs to be created.
   @return  (always) returns the EVD_GDTEnumeration pointer 
*/
EVD_GDTEnumeration* EVD_GDTProperty::obtain_enumeration( const char *namex )
{
  int nn = 0, inum = 0;
  // if there are no enumeration(s) defined, just create it and return
  if ( enumeration_cache[inum] == NULL ) 
    { 
      enumeration_cache.insert_pointer_address( inum, new EVD_GDTEnumeration(namex)); 
      if (IParent) IParent->set_status ( GDT_DIRTY_FLAGS (GDT_DIRTY_PROPERTY | GDT_DIRTY_ENUM) );
      return enumeration_cache[inum];  
    }
   
   // find out if there is an enum created by that name in this property
  inum = num_enums();
  for ( nn=0; nn<inum; nn++ ) 
    {
      if ( namex && enumeration_cache[nn] && enumeration_cache[nn]->get_name() )
	if ( strcmp (namex, enumeration_cache[nn]->get_name()) == 0 ) // its here
	  {
              return enumeration_cache[nn];
	  }
    }

  // we fell off the end, create and return it
  if ( enumeration_cache[inum] == NULL )
    { 
      enumeration_cache.insert_pointer_address( inum, new EVD_GDTEnumeration(namex)); 
      if (IParent) IParent->set_status (  GDT_DIRTY_FLAGS (GDT_DIRTY_PROPERTY | GDT_DIRTY_ENUM) );
    }
  return enumeration_cache[inum];
}  

/**
   changes the enumeration index 
   @param pinindex  index of the PinId the PinId array.
   @param enumeration_index index of the enumeration as defined in the Property.
   @return returns 0 on success and 1 on failure. 
*/
int EVD_GDTProperty::change_pin_enumeration ( int pinindex, int enumeration_index )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_enumindex ( enumeration_index );
  set_status (PROPERTY_DIRTY_GET);
  return ret;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex  index of the data for PinId.
    @return returns enumeration index for the requested location, will return -1 on failure.
*/
int EVD_GDTProperty::get_pin_enumeration ( int pinindex  ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_enumindex();
  return -1;
}

/**
   @return returns the state of the property
*/
PROPERTY_STATE_FLAGS EVD_GDTProperty::get_state() const
{
  return state;
}



/**
   Values are bit-wise ORed with the current property state.
   PROPERTY_STATE_NONE       meaning the property has no state
   PROPERTY_STATE_EDITABLE   meaning the property can be edited by the user
   PROPERTY_STATE_VALID      meaning the property value is valid/good 
   PROPERTY_STATE_CHECKED    meaning the property value needs to be checked by GDT
   @param istate is the state to be set.
*/
void EVD_GDTProperty::set_state (PROPERTY_STATE_FLAGS istate ) 
{
  state = PROPERTY_STATE_FLAGS (state | istate ); 
}


/**
  @param istate  resets bitwise the state
*/
void EVD_GDTProperty::reset_state (PROPERTY_STATE_FLAGS istate ) 
{
  state = PROPERTY_STATE_FLAGS (state & ~istate );
}


/**
   Method to determine if the property contains new pin specific data.
   @param pinid  is the pin index in the current pinidarray. The value 
   of ALL_GDT_PINIDS may be passed in to check all pins at once.
   @return returns 0 if no data has changed, non-zero if there is new data.
*/
int EVD_GDTProperty::has_new_values( int pinid ) const
{
  if (pinid <= ALL_GDT_PINIDS)
    return get_status() & PROPERTY_DIRTY_APPLY;
  else
    {
      const EVD_GDTPropertyData *datax = read_property_data(pinid);
      if ( datax && datax->get_applied() )  // 114120
	return 1;
    }
  return 0;
}

/**
   @param statex sets the apply state for the property
 */
void EVD_GDTProperty::set_apply ( int statex )
{
  if ( !get_check() ) // 111931 programming model
    {
      if ( statex ) set_status (PROPERTY_DIRTY_APPLY);
      else reset_status (PROPERTY_DIRTY_APPLY);
    }
}
    
/**
   @return returns if the apply state is set.
 */
int EVD_GDTProperty::get_apply() const
{
  return get_status () & PROPERTY_DIRTY_APPLY;
}

/**
   @param statex sets the valid state for the property
 */
void EVD_GDTProperty::set_valid ( int statex )
{
  if ( statex ) set_state (PROPERTY_STATE_VALID);
  else reset_state (PROPERTY_STATE_VALID);
}
    
/**
   @return returns if the valid state is set.
 */
int EVD_GDTProperty:: get_valid() const
{
  return get_state() & PROPERTY_STATE_VALID;
}

/**
   @param statex sets the editable state for the property
 */
void EVD_GDTProperty::set_editable ( int statex )
{
    if ( statex )
	set_state (PROPERTY_STATE_EDITABLE);
    else
	reset_state (PROPERTY_STATE_EDITABLE);	

    for (int ii = 0; ii < num_pinids(); ii++)
	change_property_editable ( ii, statex );
}

/**
   @return returns if the editable state is set.
 */
int EVD_GDTProperty::get_editable() const
{
    int editable = 1;

    if (get_state() & PROPERTY_STATE_ALWAYS_READ_ONLY)
	editable = 0;
    else if (num_pinids() >= 1)
	editable = get_property_editable(0);

    return editable;
}


/**
   @param statex sets the read_only state for the property
 */
void EVD_GDTProperty::set_read_only ( int statex )
{
    if ( statex )
	set_state (PROPERTY_STATE_ALWAYS_READ_ONLY);
    else
	reset_state (PROPERTY_STATE_ALWAYS_READ_ONLY);
}
/**
   @param value sets the valid state for the property
 */
void EVD_GDTProperty::set_check ( int value )
{
  if ( value ) set_state (PROPERTY_STATE_CHECKED );
  else reset_state (PROPERTY_STATE_CHECKED );  
}

/**
   @return returns if the check state is set.
 */
int EVD_GDTProperty::get_check() const
{
  return get_state() & PROPERTY_STATE_CHECKED;
}

/**
   @param which identifies which pin index has checked values
   if ALL_GDT_PINIDS is passed in, the property is checked.

   Note : if a pin/pingroup row is instigating this call, 
   get_property_check_index() will return -1, causing all
   pin indexes to return false. it is recommended that
   get_property_check_index() be used to detect this
   condition.
 
   @return returns 1 if the property or data is checked, 0 if not.
 */
int EVD_GDTProperty::has_checked_values( int which ) const
{
  if (which <= ALL_GDT_PINIDS)
    return get_status() & PROPERTY_DIRTY_CHECK;
  else
    {
      if ( IParent && IParent->get_property_check_index() == which   // 123080
	  && (get_status() & PROPERTY_DIRTY_CHECK) ) //fix for 123981 
	return 1;
    }
  return 0;
}

/**
   @param pinindex  is the pin index to set the boolean on
   @param value  is the boolean data to set
   @param arrayindex  what array index, this value is defaulted to 0.
   @return returns 1 on success, 0 on failure 
 */
int EVD_GDTProperty::change_property_boolean ( int pinindex, char value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_boolean ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;
}

int EVD_GDTProperty::change_property_char ( int pinindex, char value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_char ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_uchar ( int pinindex, unsigned char value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_uchar ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_short ( int pinindex, short value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_short ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_ushort (int pinindex, unsigned short value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_ushort ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_int ( int pinindex, int value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_int ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_uint (int pinindex,unsigned  int value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_uint ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_float ( int pinindex, float value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_float ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_double ( int pinindex, double value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_double ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_string ( int pinindex, const char* value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_str ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}
 
int EVD_GDTProperty::change_property_enum ( int pinindex, const char* value, int arrayindex )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_enum ( value, arrayindex );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_tableall ( int pinindex, const char* value, int attr, int row, int col )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_tableall ( value, attr, row, col );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_tablestr ( int pinindex, const char* value, int row, int col )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_tablestr ( value, row, col );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_tableattr ( int pinindex, int value, int row, int col )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    ret = propx->change_tableattr ( value, row, col );
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_applied ( int pinindex, int value )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    {
      ret = propx->change_applied ( value );
      if (value) set_apply (value);
    }
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

int EVD_GDTProperty::change_property_editable ( int pinindex, int value )
{
  int ret = 1;
  EVD_GDTPropertyData *propx = obtain_property_data(pinindex);
  if ( propx )
    {
      ret = propx->change_editable ( value );
    }
  set_status (PROPERTY_DIRTY_GET);
  return ret;  
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns (char) boolean data for the requested location, will return 1 on failure. 
*/
char EVD_GDTProperty::get_property_boolean ( int pinindex, int arrayindex ) const
{  
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_boolean ( arrayindex );
  return 1;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns char data for the requested location, will return 1 on failure. 
*/
char EVD_GDTProperty::get_property_char ( int pinindex, int arrayindex ) const
{  
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_char ( arrayindex );
  return 1;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns unsigned char data for the requested location, will return 1 on failure. 
*/
unsigned char EVD_GDTProperty::get_property_uchar ( int pinindex, int arrayindex ) const
{  
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_uchar ( arrayindex );
  return 1;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns short data for the requested location, will return -1 on failure.
*/
short EVD_GDTProperty::get_property_short ( int pinindex, int arrayindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_short ( arrayindex );
  return -1;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns unsigned short data for the requested location, will return 0 on failure.
*/
unsigned short EVD_GDTProperty::get_property_ushort ( int pinindex, int arrayindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_ushort ( arrayindex );
  return 0;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns int data for the requested location, will return -1 on failure.
*/
int EVD_GDTProperty::get_property_int ( int pinindex, int arrayindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_int ( arrayindex );
  return -1;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns  unsigned int data for the requested location, will return 0 on failure. 
*/
unsigned int EVD_GDTProperty::get_property_uint ( int pinindex, int arrayindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_uint ( arrayindex );
  return 0;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns float data for the requested location, will return 0.0 on failure.
*/
float EVD_GDTProperty::get_property_float ( int pinindex, int arrayindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_float ( arrayindex );
  return 0.0;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns double data for the requested location, will return 0.0 on failure.
*/
double EVD_GDTProperty::get_property_double ( int pinindex, int arrayindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_double ( arrayindex );
  return 0.0;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns string data for the requested location, will return NULL on failure.
*/
const char* EVD_GDTProperty::get_property_string ( int pinindex, int arrayindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_str ( arrayindex );
  return NULL;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param arrayindex   index of the datat for PinId.
    @return returns enum string data for the requested location, will return NULL on failure.
*/
const char* EVD_GDTProperty::get_property_enum ( int pinindex, int arrayindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_enum ( arrayindex );
  return NULL;
}

/** 
    @param pinindex  index of the PinId the PinId array.
    @param row   index of the data row for PinId.
    @param col   index of the data col for PinId.
    @return returns string data for the requested location, will return NULL on failure.
*/
const char* EVD_GDTProperty::get_property_tablestr ( int pinindex, int row, int col ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_tablestr( row, col );
  return NULL;
}


int EVD_GDTProperty::num_property_table_rows(int pinindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->num_table_rows();
  return 0;
}


/**
   @param pinindex  index of the PinId the PinId array
   @return returns the size of the data for a pin. If it is
   an array, the number will be > 0
*/
int EVD_GDTProperty::get_property_num ( int pinindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_num(); 
  return 0;
}

/**
   @param pinindex  index of the PinId the PinId array
   @return returns the applied data for a pin.
*/
int EVD_GDTProperty::get_property_applied ( int pinindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_applied(); 
  return 0;
}

/**
   @param pinindex  index of the PinId the PinId array
*  @return returns the editable data for a pin.
*/
int EVD_GDTProperty::get_property_editable ( int pinindex ) const
{
  const EVD_GDTPropertyData *propx = read_property_data(pinindex);
  if ( propx )
    return propx->get_editable(); 
  return 0;
}


/**
   Convience method to return a string form from any data type value.
   @param pinindex  the pin index in the array of passed in pins.
   @param arrayindex  which index to get the data from ( if an array )
   @return a string form of any datatype
   @todo may want to pass in token for the array index that will return
   single value if not an array and the entire array contents if an 
   array.
*/
const char* EVD_GDTProperty::get_any_string ( int pinindex, int arrayindex, int colindex ) const 
{
  static char buffr [128];
  switch ( type )
    {
    case GDT_PROPERTY_TYPE_NULL: return 0;
    case GDT_PROPERTY_TYPE_BOOLEAN :    // boolean data 
      {
	if (get_property_boolean ( pinindex, arrayindex ) ) strcpy ( buffr, "TRUE" );
	else strcpy ( buffr, "FALSE" );
 	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_CHAR :    //  char 
      {
	sprintf ( buffr, "%d", get_property_char ( pinindex, arrayindex ) );
 	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_UCHAR :    // uchar 
      {
	sprintf ( buffr, "%u", get_property_uchar ( pinindex, arrayindex ) );
 	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_SHORT:        // integer data
      {
	sprintf ( buffr, "%d", get_property_short ( pinindex, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_USHORT:        // integer data
      {
	sprintf ( buffr, "%u", get_property_ushort ( pinindex, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_INT:        // integer data
      {
	sprintf ( buffr, "%d", get_property_int ( pinindex, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_UINT:        // integer data
      {
	sprintf ( buffr, "%u", get_property_uint ( pinindex, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_FLOAT:     // float data
      {
	sprintf ( buffr, "%g", get_property_float( pinindex, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_DOUBLE:     // double data
      {
	sprintf ( buffr, "%g", get_property_double( pinindex, arrayindex ) );
	return (const char*) buffr;
      }
    case GDT_PROPERTY_TYPE_ENUM: // enumeration data, only enumeration strings are handled.
      return get_property_enum( pinindex, arrayindex );
    case GDT_PROPERTY_TYPE_STRING :
      return get_property_string( pinindex, arrayindex );
    case GDT_PROPERTY_TYPE_TABLE :
      return get_property_tablestr( pinindex, arrayindex, colindex );
    }
  return NULL;
}


void EVD_GDTProperty::enum_zap()
{
  if (enumeration_cache[0])
    enumeration_cache[0]->Zap();
  if (IParent) IParent->set_status(GDT_DIRTY_ENUM);
}

unsigned EVD_GDTProperty::get_enum_num() const
{
  if (enumeration_cache[0])
    return enumeration_cache[0]->get_num();
  return 0;
}

GDT_PROPERTY_TYPE EVD_GDTProperty::get_enum_type()
{
  if (enumeration_cache[0])
    return enumeration_cache[0]->get_type();  
  return GDT_PROPERTY_TYPE_NULL;
}

void EVD_GDTProperty::change_enum_int (int ii, const char* str, int nn )
{
  if ( (get_type() == GDT_PROPERTY_TYPE_ENUM || get_type() == GDT_PROPERTY_TYPE_TABLE) && (get_enumeration() == NULL) )
    {
      enumeration_cache.insert_pointer_address( 0, new EVD_GDTEnumeration );  // auto create
      if (IParent) IParent->set_status(GDT_DIRTY_ENUM);
    }

  if (enumeration_cache[0])
    {
      enumeration_cache[0]->set_element_int (ii, str, nn );
      if (IParent) IParent->set_status(GDT_DIRTY_ENUM);
    }
}

const char *EVD_GDTProperty::get_enum_name(int nn) // name of the element
{
  if (enumeration_cache[0])
    return enumeration_cache[0]->get_element_name(nn);
  return NULL;
}

int EVD_GDTProperty::get_enum_int(int nn) const
{
  if (enumeration_cache[0])
    return enumeration_cache[0]->get_element_int (nn);
  return 0;
}

 
//========================================================================
// class EVD_GDTPinId
//========================================================================

EVD_GDTPinId::EVD_GDTPinId () 
  :
  name(NULL),
  lookup1(-1),
  lookup2(-1),
  lookup3(-1),
  lookup4(-1)
{
}

EVD_GDTPinId::EVD_GDTPinId ( const char*iname, int l1, int l2, int l3, int l4 )
  :
  name(NULL),
  lookup1(l1),
  lookup2(l2),
  lookup3(l3),
  lookup4(l4)
{
  set_name(iname);
}

EVD_GDTPinId::~EVD_GDTPinId ()
{
  if ( name )
    {
      delete [] name;
      name = NULL;
    }
}

EVD_GDTPinId & EVD_GDTPinId::operator = (const EVD_GDTPinId & other)
{
  if (this==&other) return *this;
  set_name(other.name);
  lookup1 = other.lookup1;
  lookup2 = other.lookup2;
  lookup3 = other.lookup3;
  lookup4 = other.lookup4;
  return *this;
}

void EVD_GDTPinId::set_ids(const char*iname, int l1, int l2, int l3, int l4)
{
  set_name (iname);
  lookup1=l1;
  lookup2=l2;
  lookup3=l3;
  lookup4=l4;
}

int EVD_GDTPinId::get_pgid() const
{
  return lookup1;
}

int EVD_GDTPinId::get_site() const
{
  return lookup2;
}  

int EVD_GDTPinId::get_resource() const
{
  return lookup3;
}  

int EVD_GDTPinId::get_hwtype() const
{
  return lookup4;
}  

const char *EVD_GDTPinId::get_name() const
{
  return name;
}

void EVD_GDTPinId::set_name ( const char *str )
{
  if (name)
    {
      delete [] name;
      name = NULL;
    }
  if ( str )
    {
      name = new char [strlen(str)+1 ];
      strcpy ( name, str );
    }  
}


//========================================================================
// class array of EVD_GDTPinId
//========================================================================

EVD_GDTPinIdArray::EVD_GDTPinIdArray() : pointer_lite()
{
}

EVD_GDTPinIdArray::~EVD_GDTPinIdArray() 
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

EVD_GDTPinId *EVD_GDTPinIdArray::alloc_node (  const char *nm, int i1, int i2, int i3, int i4 )
{
    return new EVD_GDTPinId ( nm, i1, i2, i3, i4 );
}

void EVD_GDTPinIdArray::dealloc_node ( int at_index )  
{
  if ( get_index ( at_index ) != NULL )
    {
      EVD_GDTPinId *temp = ( EVD_GDTPinId *)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

int EVD_GDTPinIdArray::get_num() const
{
  return ((get_non_null()) > 0 ? (get_last() + 1) : 0);
}

void EVD_GDTPinIdArray::add_pin(const char*nna, int ii1, int ii2, int ii3, int ii4 )
{
  int nn = 0, wanted = 0;
  for ( nn=0; nn<void_ptr_length; nn++ )
    if ( get_pin( nn ) == NULL )
      {
	wanted = nn;
	break;
      }
  insert_index ( wanted, alloc_node( nna, ii1, ii2, ii3, ii4 ) ); // apply new 
  calculate_internals(); // fix stats 
}

EVD_GDTPinId * EVD_GDTPinIdArray::get_pin(int nn )
{
  return (EVD_GDTPinId *) get_index (nn);
}

const EVD_GDTPinId *EVD_GDTPinIdArray::get_pin(int nn) const
{
  return (const EVD_GDTPinId *)get_index (nn);
}




//========================================================================
// class  data_holder 
//========================================================================


data_holder::data_holder()
{
  type = GDT_PROPERTY_TYPE_NULL;
  data.strv = NULL; 
}
 
data_holder::~data_holder() 
{ 
  if (type == GDT_PROPERTY_TYPE_STRING )
    free_string(); 
}

void data_holder::set_str ( const char* nn )
{
  type = GDT_PROPERTY_TYPE_STRING;
  free_string();
  data.strv = strdup(nn); 
}

void data_holder::free_string()
{
  if (type == GDT_PROPERTY_TYPE_STRING )
    {
      if (data.strv != NULL)
	free ( (char*)data.strv );
      data.strv = NULL;
    }
}


//========================================================================
// class EVD_GDTPropertyData  
//========================================================================
EVD_GDTPropertyData::EVD_GDTPropertyData() 
  :
  pointer_lite(),                ///< initialize data container
  type (GDT_PROPERTY_TYPE_NULL), ///< has no type yet
  dirty (PROPERTY_DIRTY_NONE),   ///< not dirty
  enumIndex(0),                  ///< initialize to 0 for single enum property 
  applied(0),                    ///< per pin apply data 111931
  editable(1),			 ///< per pin editable data
  presizeRow(0),                 ///< table presize 117084
  presizeCol(0)                  ///< table presize 117084
{
  if (presizeRow > 0 ) 
    set_index ( presizeRow, NULL );
}

EVD_GDTPropertyData::EVD_GDTPropertyData ( GDT_PROPERTY_TYPE itype ) 
  :
  pointer_lite(),
  type (itype),
  dirty (PROPERTY_DIRTY_NONE),
  enumIndex(0), 
  applied(0), 
  editable(1), 
  presizeRow(0), 
  presizeCol(0) 
{
  if (presizeRow > 0 ) 
    set_index ( presizeRow, NULL );
}

EVD_GDTPropertyData::~EVD_GDTPropertyData()
{
  Zap();
}

void *EVD_GDTPropertyData::alloc_char ( char value ) // type specific allocators
{
  data_holder *temp = new data_holder ( value );
  return ( (void*) temp );
}

void *EVD_GDTPropertyData::alloc_uchar ( unsigned char value ) // type specific allocators
{
  data_holder *temp = new data_holder ( value );
  return ( (void*) temp );
}

void *EVD_GDTPropertyData::alloc_short ( short value ) // type specific allocators
{
  data_holder *temp = new data_holder ( value );
  return ( (void*)temp );
}

void *EVD_GDTPropertyData::alloc_ushort( unsigned short value ) // type specific allocators
{
  data_holder *temp = new data_holder ( value );
  return ( (void*)temp );
}

void *EVD_GDTPropertyData::alloc_int ( int value ) // type specific allocators
{
  data_holder *temp = new data_holder ( value );
  return ( (void*)temp );
}

void *EVD_GDTPropertyData::alloc_uint (unsigned int value ) // type specific allocators
{
  data_holder *temp = new data_holder ( value );
  return ( (void*)temp );
}

void *EVD_GDTPropertyData::alloc_float ( float value ) // type specific allocators
{
  data_holder *temp = new data_holder ( value );
  return ( (void*)temp );
}

void *EVD_GDTPropertyData::alloc_double ( double value ) // type specific allocators
{
  data_holder *temp = new data_holder ( value );
  return ( (void*)temp );
}

void *EVD_GDTPropertyData::alloc_string ( const char* value ) // type specific allocators
{
  data_holder *temp = new data_holder ( value?value:"" );
  return ((void*) temp );
}

void EVD_GDTPropertyData::dealloc_node ( int at_index )  // type specific remover
{
  if ( get_index ( at_index ) != NULL )
    {
      data_holder *temp = ( data_holder*)get_index ( at_index );
      if ( temp )
	{
	  if (type == GDT_PROPERTY_TYPE_STRING || type == GDT_PROPERTY_TYPE_ENUM )
	    temp->free_string();
	}
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

void EVD_GDTPropertyData::Zap()
{
  int ii = 0;
  
  for( ii = 0; ii < void_ptr_length ; ii++ )
    {
      if (type == GDT_PROPERTY_TYPE_TABLE )
	dealloc_tablerow(ii);
      else
	dealloc_node(ii);
    } 
  calculate_internals();
}

void EVD_GDTPropertyData::set_type ( GDT_PROPERTY_TYPE itype )
{
  Zap(); // clear any previous data
  type = itype;
}

GDT_PROPERTY_TYPE EVD_GDTPropertyData::get_type() const
{
  return type;
}

void EVD_GDTPropertyData::set_status ( PROPERTY_DIRTY_FLAGS value )
{
  dirty = value;  
}

PROPERTY_DIRTY_FLAGS EVD_GDTPropertyData::get_status () const
{
  return dirty;
}

void EVD_GDTPropertyData::clear_status ()
{
  dirty = PROPERTY_DIRTY_NONE;
}

int EVD_GDTPropertyData::get_num() const
{
  int num = get_last();
  
  if (type == GDT_PROPERTY_TYPE_TABLE )
    return( num_table_cols() );
  
  return (num >=0 ? num+1 : 0);
}

int EVD_GDTPropertyData::change_enumindex ( int eindex ) 
{
  enumIndex = eindex;
  return 1;
}

int EVD_GDTPropertyData::get_enumindex () const
{
  return enumIndex;
}

int EVD_GDTPropertyData::change_applied ( int eindex ) 
{
  if (eindex) // 114120
    set_status( PROPERTY_DIRTY_FLAGS( get_status() | PROPERTY_DIRTY_APPLY));
  else set_status( PROPERTY_DIRTY_FLAGS( get_status() & ~PROPERTY_DIRTY_APPLY));
  applied = eindex;
  return 1;
}

int EVD_GDTPropertyData::change_editable ( int editable_arg )
{
    editable = editable_arg;
    return 1;
}

int EVD_GDTPropertyData::get_applied () const
{
  return applied;
}

int EVD_GDTPropertyData::get_editable () const
{
  return editable;
}

int EVD_GDTPropertyData::change_boolean ( char value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_BOOLEAN; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_BOOLEAN )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_char (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;
    }
  
  return 1;
}

int EVD_GDTPropertyData::change_char ( char value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_CHAR; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_CHAR )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_char (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;
    }
  return 1;
}

int EVD_GDTPropertyData::change_uchar ( unsigned char value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_UCHAR; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_UCHAR )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_uchar (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;
    }
  return 1;
}

int EVD_GDTPropertyData::change_short (short value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_SHORT; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_SHORT )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_short (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;
    }
  return 1;
}

int EVD_GDTPropertyData::change_ushort (unsigned short value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_USHORT; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_USHORT )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_ushort (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;
    }
  return 1;
}

int EVD_GDTPropertyData::change_int ( int value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_INT; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_INT )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_int (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;      
    }
  return 1;
}

int EVD_GDTPropertyData::change_uint (unsigned int value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_UINT; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_UINT )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_uint (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;      
    }
  return 1;
}

int EVD_GDTPropertyData::change_float (float value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_FLOAT; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_FLOAT )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_float (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;      
    }
  return 1;
}

int EVD_GDTPropertyData::change_double ( double value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_DOUBLE; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_DOUBLE )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_double (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;      
    }
  return 1;
}

int EVD_GDTPropertyData::change_str ( const char* value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_STRING; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_STRING )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_string (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;      
    }
  return 1;
}

int EVD_GDTPropertyData::change_enum ( const char* value, int arrayindex )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_ENUM; // auto-type data

  if ( type == GDT_PROPERTY_TYPE_ENUM )
    {
      dealloc_node (arrayindex); // remove old contents, if any
      set_index ( arrayindex, alloc_string (value) ); // apply new 
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;      
    }
  return 1;
}

// table 117084
int EVD_GDTPropertyData::change_tableall ( const char* value, int attr, int row, int col )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_TABLE; // auto-type data
  
  GdtTableCell *mycell = GetCell( row, col); // table has its own container, access routines.
  if (mycell == NULL)
    {
      mycell = new GdtTableCell;
      mycell->SetString( value );
      mycell->SetBits ( attr | GDT_TCELL_DIRTY );
      SetCell( mycell, row, col);
      calculate_internals(); // fix stats we added to the table
      set_status(PROPERTY_DIRTY_GET);
      return 0;
     }
  else 
    {
      mycell->SetString( value );
      mycell->SetBits ( attr | GDT_TCELL_DIRTY );
      set_status(PROPERTY_DIRTY_GET);
      return 0;
    }
}

int EVD_GDTPropertyData::change_tablestr ( const char* value, int row, int col )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_TABLE; // auto-type data
  
  GdtTableCell *mycell = GetCell( row, col);
  if (mycell == NULL)
    {
      mycell = new GdtTableCell;
      mycell->SetString( value );
      SetCell( mycell, row, col);
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0;
    }
  else
    { 
      mycell->SetString( value );   
      set_status(PROPERTY_DIRTY_GET);
      return 0; 
    }
}

int EVD_GDTPropertyData::change_tableattr ( int value, int row, int col )
{
  if (type == GDT_PROPERTY_TYPE_NULL)
    type = GDT_PROPERTY_TYPE_TABLE; // auto-type data

  GdtTableCell *mycell = GetCell( row, col );
  if (mycell == NULL)
    {
      mycell = new GdtTableCell;
      mycell->SetBits( value | GDT_TCELL_DIRTY ); 
      SetCell( mycell, row, col);
      calculate_internals(); // fix stats
      set_status(PROPERTY_DIRTY_GET);
      return 0; 
    }
  else
    {
      mycell->SetBits( value | GDT_TCELL_DIRTY );  // and add the dirty bit
      set_status(PROPERTY_DIRTY_GET);
      return 0; 
    }
}   
 
char EVD_GDTPropertyData::get_boolean ( int arrayindex) const
{
  if ( type == GDT_PROPERTY_TYPE_BOOLEAN )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_boolean();
    }
  return 1;
}

char EVD_GDTPropertyData::get_char ( int arrayindex) const
{
  if ( type == GDT_PROPERTY_TYPE_CHAR )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_char();
    }
  return 1;
}

unsigned char EVD_GDTPropertyData::get_uchar ( int arrayindex) const
{
  if ( type == GDT_PROPERTY_TYPE_UCHAR )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_uchar();
    }
  return 1;
}

short EVD_GDTPropertyData::get_short ( int arrayindex ) const
{
  if ( type == GDT_PROPERTY_TYPE_SHORT )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_short();
    }
  return 0;
}

unsigned short EVD_GDTPropertyData::get_ushort ( int arrayindex ) const
{
  if ( type == GDT_PROPERTY_TYPE_USHORT )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_ushort();
    }
  return 0;
}

int EVD_GDTPropertyData::get_int ( int arrayindex ) const
{
  if ( type == GDT_PROPERTY_TYPE_INT )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_int();
    }
  return 0;
}

unsigned int EVD_GDTPropertyData::get_uint ( int arrayindex ) const
{
  if ( type == GDT_PROPERTY_TYPE_UINT )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_uint();
    }
  return 0;
}

float EVD_GDTPropertyData::get_float ( int arrayindex ) const
{
  if ( type == GDT_PROPERTY_TYPE_FLOAT )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_float();
    }
  return 0.0;
}

double EVD_GDTPropertyData::get_double ( int arrayindex ) const
{
  if ( type == GDT_PROPERTY_TYPE_DOUBLE )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_double();
    }
  return 0.0;
}

const char* EVD_GDTPropertyData::get_str ( int arrayindex ) const
{
  if ( type == GDT_PROPERTY_TYPE_STRING )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_str();
    }
  return NULL;
}

const char* EVD_GDTPropertyData::get_enum ( int arrayindex ) const
{
  if ( type == GDT_PROPERTY_TYPE_ENUM )
    {
      data_holder *temp = (data_holder *)get_index(arrayindex);
      if (temp)
	return temp->get_str();
    }
  return NULL;
}


// table 117084
const char* EVD_GDTPropertyData::get_tablestr ( int row, int col ) const
{
  const GdtTableCell *mycell = GetCell( row, col);
  if (mycell)
    return mycell->GetString();

  return NULL;
}

int EVD_GDTPropertyData::get_tableattr ( int row, int col ) const
{
  const GdtTableCell *mycell = GetCell( row, col);
  if (mycell)
    return mycell->GetBits();

  return 0;
}

const GdtTableItem *EVD_GDTPropertyData::get_tablerow(int item) const
{
  return (GdtTableItem*)get_index(item);
}

GdtTableItem *EVD_GDTPropertyData::get_tablerow(int item)
{
  return (GdtTableItem*)get_index(item);
}

void EVD_GDTPropertyData::dealloc_tablerow( int item )
{
  GdtTableItem* it = get_tablerow(item);
  if( it )
    {
      delete it;
      clear_index(item);
    }
}

const GdtTableCell *EVD_GDTPropertyData::GetCell(int ss_row, int ss_col) const 
{
  GdtTableCell* cell = NULL;  
  GdtTableItem *it = (GdtTableItem *)get_tablerow(ss_row);
  if(it)
    cell = it->GetCell(ss_col );
  return(cell);
}

GdtTableCell *EVD_GDTPropertyData::GetCell(int ss_row, int ss_col)
{
  GdtTableCell* cell = NULL;
  GdtTableItem *it = (GdtTableItem *)get_tablerow(ss_row);
  if(it)
    cell = it->GetCell(ss_col);
  return(cell);
}

void EVD_GDTPropertyData::SetCell( GdtTableCell* cell, int ss_row, int ss_col)
{

//   fprintf ( stderr, "EVD_GDTPropertyData::SetCell( GdtTableCell `%s`, row %d, col %d )\n",
// 	    cell? ( cell->GetString()?cell->GetString():"NULL"  ):"NULL", ss_row, ss_col);
  
  GdtTableItem *it = get_tablerow(ss_row);
  if(it == NULL && cell) // create the new row/column here
    {
      it = new GdtTableItem();  // make a new row structure
      if (it && presizeCol > 0 ) it->insert_index ( presizeCol, NULL ); // do presizing, if wanted
      set_index( ss_row, (void *)it );
      calculate_internals(); // fix stats
      it = get_tablerow(ss_row);
    }
  if(it) // now set the cell into the item
    it->SetCell( cell, ss_col );
}


void EVD_GDTPropertyData::ZapCell(int ss_row, int ss_col) 
{ 
  SetCell(NULL, ss_row, ss_col);
}

int EVD_GDTPropertyData::num_table_rows() const 
{
  int num = get_last();  //get_array_length(); // size of the pointer array
  return (num >=0 ? num+1 : 0); 
}

int EVD_GDTPropertyData::num_table_cols() const 
{
  int num = 0;
  const GdtTableItem *tablecol = get_tablerow(0);
  if (tablecol)
    num = tablecol->get_last(); // NumCols();
  return (num >=0 ? num+1 : 0); 
}

/// table methods




//========================================================================
// class EVD_GDTEnumElement 
//========================================================================


EVD_GDTEnumElement::EVD_GDTEnumElement() : 
  name (NULL),
  data()
{
}


EVD_GDTEnumElement::~EVD_GDTEnumElement() 
{
  if ( name )
    {
      delete [] name;
      name = NULL;
    }
}

 
void EVD_GDTEnumElement::set_name ( const char *str )
{
  if (name)
    {
      delete [] name;
      name = NULL;
    }
  if ( str )
    {
      name = new char [strlen(str)+1 ];
      strcpy ( name, str );
    }
}

const char *EVD_GDTEnumElement::get_name() const
{
  return name;
} 

GDT_PROPERTY_TYPE EVD_GDTEnumElement::get_type()
{
  return data.get_type();
} 



void EVD_GDTEnumElement::set_int ( const char* str, int nn )
{
  set_name ( str );
  data.set_int(nn);
}


int EVD_GDTEnumElement::get_int() const
{
  return data.get_int();
}





//========================================================================
// class EVD_GDTEnumeration
//========================================================================

 
EVD_GDTEnumeration::EVD_GDTEnumeration() 
  :
  name (NULL),
  elements(),
  dirty(ENUMERATION_DIRTY_NONE)
{
}
 
EVD_GDTEnumeration::EVD_GDTEnumeration( const char *str ) 
  :
  name (NULL),
  elements(),
  dirty(ENUMERATION_DIRTY_NONE)
{
  set_name (str);
}

 
EVD_GDTEnumeration::~EVD_GDTEnumeration()
{
  if (name)
    {
      delete [] name;
      name = NULL;
    }
   
  // whack the element array
  EVD_GDTEnumElement *ptr = NULL;
  int nn = 0, num = elements.get_last()+1;
  for ( nn=0; nn<num; nn++)
    {
      ptr = elements[nn];
      delete ptr;
      ptr = NULL;
      elements.nullout_pointer_address(nn);
    }
}

 
void EVD_GDTEnumeration::Zap()
{
  // whack the element array
  EVD_GDTEnumElement *ptr = NULL;
  int nn = 0, num = elements.get_last()+1;
  for ( nn=0; nn<num; nn++)
    {
      ptr = elements[nn];
      delete ptr;
      ptr = NULL;
      elements.nullout_pointer_address(nn);
    }
  set_status ( ENUMERATION_DIRTY_CHANGE );
}

 
void EVD_GDTEnumeration::set_name ( const char *str )
{ 
  if (name)
    {
      delete [] name;
      name = NULL;
    }
  if ( str )
    {
      name = new char [strlen(str)+1 ];
      strcpy ( name, str );
    }  
}
 
 
const char *EVD_GDTEnumeration::get_name() const 
{
  return name;
}

 
unsigned EVD_GDTEnumeration::get_num() const
{
  int num = elements.get_last();
  return (num >=0 ? num+1 : 0);
}
 
void EVD_GDTEnumeration::set_status ( ENUMERATION_DIRTY_FLAGS value) 
{
  dirty = value;
} 


void EVD_GDTEnumeration::clear_status () 
{
   dirty = ENUMERATION_DIRTY_NONE;
} 
 
EVD_GDTEnumElement *EVD_GDTEnumeration::obtain_element ( int indx )
{
  if ( indx >= 0 )
    {
      EVD_GDTEnumElement *eptr = elements[indx];
      if ( eptr ) return eptr;
      else
	{
	  eptr = new EVD_GDTEnumElement();
	  elements.insert_pointer_address ( indx, eptr );
	  return eptr;
	}
    }
  return NULL;
}

const EVD_GDTEnumElement *EVD_GDTEnumeration::read_element ( int indx ) const
{
  if ( indx >= 0 )
    {
      return ( const EVD_GDTEnumElement *) elements[indx];
    }
  return NULL;
}

GDT_PROPERTY_TYPE EVD_GDTEnumeration::get_type()
{
  EVD_GDTEnumElement *elem = obtain_element(0);
  if ( elem ) return elem->get_type();
  
  return  GDT_PROPERTY_TYPE_NULL;
} 

void EVD_GDTEnumeration::set_element_int (int indx, const char* str, int nn )
{
  EVD_GDTEnumElement *elem = obtain_element(indx);
  if ( elem ) elem->set_int (str, nn );
  set_status ( ENUMERATION_DIRTY_CHANGE );
}

int EVD_GDTEnumeration::get_element_int(int indx) const
{
  const EVD_GDTEnumElement *elem = read_element(indx);
  if ( elem ) return elem->get_int();
  return 0;
}

const char *EVD_GDTEnumeration::get_element_name(int indx) const
{
  const EVD_GDTEnumElement *elem = read_element(indx);
  if ( elem ) return elem->get_name();
  return 0;
}

/** 
    converts element name into it index in the enum
    @param ename  is the element string
    @return returns the element index on success, it will return -1 if
    the string does not match any element names.
*/
int EVD_GDTEnumeration::element_to_index ( const char *ename ) const  
{
  if (ename == NULL ) return -1;
  int nn = 0, num = get_num();
  if (num==0)  return -1;
  const EVD_GDTEnumElement *eptr = NULL;
  for ( nn=0; nn<num; nn++)
    {
      eptr = elements[nn];
      if (eptr)
	if ( eptr && eptr->get_name() && ename) 
	  if ( strcmp (eptr->get_name(), ename ) == 0 ) 
	    return nn;
    }
  return -1;
}




//========================================================================
// class EVD_GDTOperation  
//========================================================================

EVD_GDTOperation::EVD_GDTOperation()
  : 
  name (NULL),
  IParent (NULL)
{
}

EVD_GDTOperation::EVD_GDTOperation(const char *str)
  : 
  name (NULL),
  IParent (NULL)
{
  set_name (str);
}

EVD_GDTOperation::~EVD_GDTOperation() 
{
  IParent = NULL;
  if (name)
    {
      delete [] name;
      name = NULL;
    }
}

void EVD_GDTOperation::set_name ( const char *str )
{
  if (name)
    {
      delete [] name;
      name = NULL;
    }
  if ( str )
    {
      name = new char [strlen(str)+1 ];
      strcpy ( name, str );
      if (IParent) IParent->set_status(GDT_DIRTY_OPERATION );
    }
}

const char *EVD_GDTOperation::get_name() const
{
  return name;
} 

/** 
    sets the parent EVD_GDTInstrument, which is used to
    update the parents status and access times
    @param parent pointer
*/
void EVD_GDTOperation::set_parent (EVD_GDTInstrument *iparent ) 
{
  IParent = iparent;
}

//========================================================================
// class EVD_GDTLink  
//========================================================================

EVD_GDTLink::EVD_GDTLink(const char *str,const char *str2,const char *str3, int hwtype ) 
  :
  name(NULL),
  link_string(NULL),
  tab_string(NULL),
  IParent (NULL),
  m_hwtype(hwtype)
{
  set_name (str);
  set_link (str2);
  set_tab (str3);
}

EVD_GDTLink::EVD_GDTLink() 
  :
  name(NULL),
  link_string(NULL),
  tab_string(NULL),
  IParent (NULL),
  m_hwtype(-1)
{
}

EVD_GDTLink::~EVD_GDTLink() 
{
  IParent = NULL;
  if (name)
    {
      delete [] name;
      name = NULL;
    }
  if ( link_string )
    {
      delete []  link_string;
      link_string = NULL;
    } 
  if ( tab_string )
    {
      delete []  tab_string;
      tab_string = NULL;
    } 
}

void EVD_GDTLink::set_name ( const char *str )
{
  if (name)
    {
      delete [] name;
      name = NULL;
    }
  if ( str )
    {
      name = new char [strlen(str)+1 ];
      strcpy ( name, str );
      if (IParent) IParent->set_status( GDT_DIRTY_LINK );
    }  
}

const char *EVD_GDTLink::get_name() const
{
  return name;
} 

void EVD_GDTLink::set_link ( const char *str ) 
{
  if ( link_string )
    {
      delete [] link_string;
      link_string = NULL;
    }
  if ( str )
    {
      link_string = new char [strlen(str)+1 ];
      strcpy ( link_string, str );
      if (IParent) IParent->set_status(GDT_DIRTY_LINK );
    }  
}

const char *EVD_GDTLink::get_link() const 
{
  return link_string;
}

void EVD_GDTLink::set_tab ( const char *str ) 
{
  if ( tab_string )
    {
      delete [] tab_string;
      tab_string = NULL;
    }
  if ( str )
    {
      tab_string = new char [strlen(str)+1 ];
      strcpy ( tab_string, str );
      if (IParent) IParent->set_status(GDT_DIRTY_LINK );
    }  
}

const char *EVD_GDTLink::get_tab() const 
{
  return tab_string;
}

/** 
    sets the parent EVD_GDTInstrument, which is used to
    update the parents status and access times
    @param parent pointer
*/
void EVD_GDTLink::set_parent (EVD_GDTInstrument *iparent ) 
{
  IParent = iparent;
}


int EVD_GDTLink::get_hwtype() //126603 
{
  return m_hwtype;
}


//========================================================================
// class  EVD_GDTGraphicTag 
//========================================================================

EVD_GDTGraphicTag::EVD_GDTGraphicTag(const char *str, int vx, int cx )
  : name (NULL),
    visible(vx),
    color (cx),
    IParent (NULL)
{
  set_name (str);
}

EVD_GDTGraphicTag::EVD_GDTGraphicTag() 
  : name (NULL),
    visible(-1),
    color (-1),
    IParent (NULL)
{
}

EVD_GDTGraphicTag::~EVD_GDTGraphicTag()
{
  IParent = NULL;
  if (name)
    {
      delete [] name;
      name = NULL;
    }
}

void EVD_GDTGraphicTag::set_name ( const char *str )
{
  if (name)
    {
      delete [] name;
      name = NULL;
    }
  if ( str )
    {
      name = new char [strlen(str)+1 ];
      strcpy ( name, str );
      if (IParent) IParent->set_status( GDT_DIRTY_GRAPHIC );
    }  
}

const char *EVD_GDTGraphicTag::get_name() const
{
  return name; 
}

void EVD_GDTGraphicTag::set_visible ( int value )
{
  if (visible != value)
    if (IParent) IParent->set_status( GDT_DIRTY_GRAPHIC );
  visible = value;
}

int EVD_GDTGraphicTag::get_visible() const
{
  return visible;
}

void EVD_GDTGraphicTag::set_color ( int value )
{
  if ( color != value )
    if (IParent) IParent->set_status( GDT_DIRTY_GRAPHIC );
  color = value;
}

int EVD_GDTGraphicTag::get_color() const
{
  return color;
}

/** 
    sets the parent EVD_GDTInstrument, which is used to
    update the parents status and access times
    @param iparent pointer
*/
void EVD_GDTGraphicTag::set_parent (EVD_GDTInstrument *iparent ) 
{
  IParent = iparent;
}

////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//  started 9-17-93 VG
// This is the base class for an array of pointers to "things". To make it really
// useful, it has to be derived, so that a specific type "thing" can be created and
// destroyed by the array. This class will contain the "thing" independent services.
// 

/**
   This is used for casting static methods that are being pass in
   function do_sort(int, extern "C" int(*)(const void*, const void*))
*/
extern "C" {
  typedef int(*Compare_Pointer)(const void*, const void*, void*);
}

/**
   constructor
*/
pointer_lite::pointer_lite()
{
  void_ptr = NULL;
  void_ptr_length = 0;
  last_used = 0;
  number_valid = 0;
  grow_by = 5;
}

/**
   @param  the_increment sets the incrent value for resizes.
*/
pointer_lite::pointer_lite( int the_increment )
  : void_ptr( NULL ),
    void_ptr_length( 0 ),
    last_used( 0 ),
    number_valid( 0 ),
    grow_by( the_increment )
{}

/**
   destructor
*/
pointer_lite::~pointer_lite()
{
  if ( void_ptr )
    {
      for ( int i=0; i<void_ptr_length; i++ )
        if ( void_ptr[i] ) void_ptr[i] = NULL;  // dereference
      delete[] void_ptr;
    }
  void_ptr = NULL;
  void_ptr_length = 0;
  last_used = 0;
  number_valid = 0;
}

/**
   find the last valid index in the array, and the number of elements used.
*/
void pointer_lite::calculate_internals()
{
  last_used = 0;
  number_valid = 0;  // reset these
  for ( int i=0; i<void_ptr_length; i++ ) // scan array, collect stats
    if ( void_ptr[i] != NULL )
      {
	number_valid++;
	last_used = i;
      }
}

/**
   swaps pointers
   @param index1  the first index to swap
   @param index2  the second index to swap 
*/
void pointer_lite::swap_index ( int index1, int index2 ) 
{
  void *temp = void_ptr[index1];          // get ptr 1
  void_ptr[index1] = void_ptr[index2];    // move ptr 2
  void_ptr[index2] = temp;                // move ptr 1
}

/**
   @param increment  sets the grow_by resizing increment value
   @note value must be greater than 0 in order to be replaced.
*/
void pointer_lite::set_grow_size ( int increment )
{
  if (increment > 0 ) 
    grow_by = increment; 
}

/**
   @return  returns pointer array size, this is the actual size 
   including the resize buffer area
*/
int pointer_lite::get_array_length() const 
{
  return void_ptr_length;
}

/**
   @return  get last non-NULL pointer index
*/
int pointer_lite::get_last() const 
{
  return last_used;
}

/**
   @return  returns grow_by value
*/
int pointer_lite::get_grow_size() const 
{
  return grow_by;
}

/**
   @return  returns number of non-null indexes
*/
int pointer_lite::get_non_null() const 
{
  return number_valid;
}

/**
   request the array array change size.
   @param needed_size  how many indexes are required.
   @return  returns 0 if successful, != 0 on failure.
   @note the array will only grow in size. Passing in a 
   value that is less than the current size of the array 
   will be ignored.
*/
int pointer_lite::grow_array ( int needed_size ) 
{   // factor in grow_by
  int i;
  int return_status = 0;  // no resize occured
  if ( void_ptr == NULL ) // handle trivial case #1, no array created
    {
      void_ptr_length = needed_size + grow_by;  // calc size
      void_ptr = new void* [ void_ptr_length ]; // create pointer array
      memset( void_ptr, 0, sizeof( void* ) * void_ptr_length );
      last_used = 0;
      number_valid = 0;
      return_status = ~0;  // resize did occured
    }
  else if ( needed_size + grow_by > void_ptr_length ) // need to resize ?
    {
      void **temp = new void *[ needed_size + grow_by ]; // create new
      memset( temp, 0, sizeof( void* ) * ( needed_size + grow_by ));
      for ( i = 0; i < void_ptr_length - 1 ; i++ ) // transfer & unzip; LTXun16069 -SH	
	{
	  temp[i] = void_ptr[i];  // transfer contents
	  void_ptr[i] = NULL;     // dreference old pointer
	}
      delete[] void_ptr;  // dump old pointer array
      void_ptr = temp;  // take new array
      void_ptr_length = needed_size + grow_by; // update end count
      return_status = ~0;    // resize did occured
    }
  // else nothing needs to occur, fall thru
  return ( return_status );
}

/**
   Gets rid of empties at the end of the array, if possible.
   @return 0 if no resize occured, != 0 if the array size changed.
*/
int pointer_lite::contract_array ()
{
  int return_status = 0;  // no resize occured
  if ( last_used + grow_by < void_ptr_length ) // can we contract ?
    {
      void **temp = new void *[ last_used + grow_by ]; // create new
      memset( temp, 0, sizeof( void* ) * ( last_used + grow_by ));
      for ( int i = 0; i< void_ptr_length; i++ ) // transfer & unzip
	{
	  if( i < ( last_used + grow_by )) temp[i] = void_ptr[i]; // transfer contents
	  void_ptr[i] = NULL;    // dreference old pointer
	} 
      delete[] void_ptr;  // dump old pointer array
      void_ptr = temp;  // take new array
      void_ptr_length = last_used + grow_by; // update end count
      calculate_internals(); // fix other stats
      return_status = ~0;    // resize did occured
    }
  return ( return_status );
}

/**
   Readjusts indexes so there are no NULLs.
*/
void pointer_lite::compress_array() 
{
  int search = 0, current = 0;
  while ( current < void_ptr_length )  // scan array
    {
      if ( void_ptr[current] == NULL )  // find next non-null, if exists.
	{
	  for ( search=current+1; search<void_ptr_length; search++ )
	    if ( void_ptr[search] != NULL ) break;  // scan for non-null
	  if ( search < void_ptr_length )    // if we didnt fall off the world
	    swap_index ( current, search );  // swap it with the null position
	}
      current++; // do the next index
    }
  calculate_internals(); // fix other stats
} 

/**
   Flips valid index smallest to largest.
*/
void pointer_lite::invert_array() 
{
  int last = get_last();            // get last valid pointer
  int half_last = int ( last / 2 ); // rotation point
  for ( int i= 0; i<half_last; i++) // do active ptrs
    swap_index ( i, last-i );       // just swap'm
}

/**
   Searches array for duplicate pointers  and removes duplicates if any are found
   @return ~0 if it found 
*/
int pointer_lite::remove_duplicates() 
{      
  int return_status = 0;         // any, then internal stats will be updated.
  int search = 0, current = 0;
  while ( current < void_ptr_length )  // scan array
    {
      if ( void_ptr[current] != NULL )  // find next non-null, if exists.
	{
	  for ( search=current+1; search<void_ptr_length; search++ )
	    {
	      if ( void_ptr[search] != NULL )  // scan for non-null
		{
		  if ( void_ptr[current] ==  void_ptr[search] ) // match
		    {
		      clear_index ( search ); // swat dupe index
		      return_status = ~0;     // found dupe flag set
		    }
		}
	    }
	}
      current++;  // onward
    }
  if ( return_status ) calculate_internals(); // fix other stats, if ness.
  return ( return_status );
}

/**
   Append entire array at the end of the local array.
   @param append_array  the array to append
   @return 0 if no append occured
*/
int pointer_lite::append_array ( pointer_lite *append_array ) 
{                                
  int return_status = 0;  // no append occured
  if ( append_array )  // check pointer, if none, bail
    {
      int alast = append_array->get_last()+1; // get last valid
      for ( int i = 0; i < alast; i++ ) // insert them on
        insert_index ( get_last()+1+i, append_array->get_index(i) ); 
      return_status = ~0;  // append did occured
    }
  return ( return_status );
}

/**
   @param append_array  array to append
   @param start_index  statring index in the append array
   @param end_index  ending index in the append array
   @param place_at  starting location in the local array
   @return 0 = no merge occured
*/
int pointer_lite::merge_array ( pointer_lite *append_array, int start_index, 
				int end_index, int place_at )     // more options to merge two arrays
{                           // start_index, end_index refer to append array.
  int return_status = 0;  // no merge occured
  if ( append_array ) // check pointer, if none, bail
    {
      for ( int i = start_index; i < end_index; i++ )
        insert_index ( place_at+i, append_array->get_index(i) ); 
      return_status = ~0;  // merge did occured
    }
  return ( return_status );
}

/**
   @param from_index  starting location of the array to return
   @param to_index  ending location of the array to return
   @return returns a subsection of the list, copies pointers values only. 
*/
pointer_lite *pointer_lite::sub_array ( int from_index, int to_index ) 
{                        
  pointer_lite *temp = new pointer_lite( get_grow_size() );
  for ( int i = from_index; i < to_index; i++ )
    temp->insert_index ( i - from_index, get_index(i) ); 
  return temp;
}

/**
   @param at_index  index to return
   @return returns void pointer for at_index
*/
void *pointer_lite::get_index ( int at_index )
{
  if ( at_index >= 0 && at_index < void_ptr_length )
    return void_ptr[at_index];
  return NULL;
}

/**
   @param at_index  index to return
   @return returns const void pointer for at_index
*/
const void *pointer_lite::get_index ( int at_index ) const
{
  if ( at_index >= 0 && at_index < void_ptr_length )
    return void_ptr[at_index];
  return NULL;
}

/**
   replaces "at_index" with the passed pointer, old contents is overwritten ( lost )
   @param at_index  where to set the input pointer  
   @param pointer  pointer to set.
*/
void pointer_lite::set_index ( int at_index, void* pointer )     
{  
  if ( at_index >= void_ptr_length - 1 ) grow_array ( at_index );  //LTXun16069 - SH
  void_ptr[at_index] = pointer;
}

/**
   inserts pointer at index with the passed pointer, moves following entries down 1 
   @param at_index  where to insert the input pointer  
   @param pointer  pointer to insert.
*/
void pointer_lite::insert_index ( int at_index, void* pointer )
{
  int last = get_last();
  for ( int i = last; i >= at_index; i-- ) // move thre rest down
    {
      void *tmp = get_index(i);
      set_index ( i+1, tmp );
    }
  set_index ( at_index, pointer );
  calculate_internals(); // fix other stats
}

/**
 */
void pointer_lite::clear_index ( int at_index )  // disappears "at_index" and
{  // doesnt make any index adjustments. Old contents is overwritten ( lost )
  if ( at_index >= 0 && at_index < void_ptr_length )
    void_ptr[at_index] = NULL;
}

/**
 */ 
void pointer_lite::remove_index ( int at_index )  // disappears "at_index" and
{  // adjusts all following entries up one index. 
  if ( at_index >= 0 && at_index < void_ptr_length )
    {
      for ( int i = at_index; i < void_ptr_length-1; i++ )
	set_index ( i, get_index( i+1 ) );
      clear_index ( void_ptr_length-1 );
    }
  calculate_internals(); // fix other stats
}

/**
 */
void pointer_lite::move_index ( int at_index, int to_index )  // takes "at_index"
{   // and it inserts it at "to_index", then the array is adjusted to fill holes.
  // and pushes all entries down by 1.
  void *temp = get_index (at_index);
  clear_index ( at_index );
  insert_index ( to_index, temp );
  compress_array();
}



/**
 */
void pointer_lite::append_tail( void* the_ptr, int the_duplicate )
{
  if( !the_duplicate && the_ptr )   // request a no duplicate in the pointer
    {
      int found = find_index( the_ptr );
      if(( 0 <= found ) && ( found <= get_last())) return;
    }
  int index = (( get_non_null() <= 0 ) ? 0 : ( get_last() + 1 ));

  // appending tail, so all the item is just increment if the ptr is not NULL
  set_index( index, the_ptr );
  if( void_ptr[index] )
    {
      last_used = index;
      number_valid++;
    }
  else calculate_internals();
} // pointer_lite::append_tail */

/**
 */
int pointer_lite::insert_at_empty( void* the_ptr, int the_duplicate )
{
  if( !the_duplicate && the_ptr )   // request a no duplicate in the pointer
    {
      int found = find_index( the_ptr );
      if(( 0 <= found ) && ( found <= get_last())) return found;
    }

  if( get_non_null() < ( get_last() + 1 ))  // all is filled
    for( int ii = 0; ii <= get_last(); ii++ )
      if( get_index( ii ) == NULL )
	{
	  set_index( ii, the_ptr );
	  calculate_internals(); // fix other stats
	  return ii;
	}

  append_tail( the_ptr, 1 ); // 2nd parameter == 1, since we don't 
  //want to repeat the duplicate checks again
  return get_last();
} // pointer_lite::insert_at_empty */


/**
 */
int pointer_lite::insert_at( int the_index, void* the_ptr, int the_duplicate )
{
  if(( the_index < 0 ) || ( the_ptr == 0 )) return -1;
  if( !the_duplicate && the_ptr )   // request a no duplicate in the pointer
    {
      int found = find_index( the_ptr );
      if(( 0 <= found ) && ( found <= get_last()))
	return found;
    }

  set_index( the_index, the_ptr );
  calculate_internals(); // fix other stats
  return the_index;
} // pointer_lite::insert_at */


/**
 */
void* pointer_lite::get_N_null_out_index( int the_index )
{
  void* ptr = get_index( the_index );
  null_out_index( the_index );
  return ptr;
} // pointer_lite::get_N_null_out_index */


/**
 */
void pointer_lite::move_to_head_of_array( int the_index )
{
  if( number_valid <= 0 ) return;
  if( the_index > get_last() ) return;

  void** ary = new void*[void_ptr_length];
  memset( ary, 0, sizeof( void* ) * void_ptr_length );
  int ii = 0; 
  for(  ii = 0; ii <= ( get_last() - the_index ); ii++ )
    {
      ary[ii]                = void_ptr[ii + the_index];
      void_ptr[ii+the_index] = NULL;
    }

  int jj = 0;
  for(  jj = 0; jj < the_index; jj++, ii++ )
    {
      ary[ii]      = void_ptr[jj];
      void_ptr[jj] = NULL;
    }

  delete[] void_ptr;
  void_ptr = ary;
  calculate_internals();
} // pointer_lite::move_to_head_of_array */


/**
 */
void pointer_lite::null_out_index( int the_index )
{
  clear_index( the_index );
  calculate_internals(); // fix other stats
} // pointer_lite::null_out_index */


/**
 */
int pointer_lite::find_index( const void* the_ptr ) const
{
  if (( the_ptr == NULL ) || ( void_ptr == NULL )) return -1;
  int last_index = get_last();
  for( int ii = 0; ii <= last_index; ii++ )
    {
      const void* ptr = void_ptr[ii];
      if( ptr && ( the_ptr == ptr )) return ii;
    }
  return -1;
} // pointer_lite::find_index */


/**
 */
void** pointer_lite::get_void_ptr( void ) const
{
  return void_ptr;
} // pointer_lite::get_void_ptr */


/**
 */
void pointer_lite::do_sort ( int (*compar)(const void *, const void *, void*), void* sort )  // 7-10-02 VG
{
  if (compar)
    {
      calculate_internals(); // just to make sure
      qsort_r ( (void*)void_ptr, last_used+1, sizeof (void*), (Compare_Pointer)compar, sort );
    }
}

/**
   
*/
void pointer_lite::DebugDump() const
{
  fprintf ( stderr, "pointer_lite::DebugDump(), void_ptr = 0x%p\n", void_ptr );
  fprintf ( stderr, "void_ptr_length = %d, last_used = %d\n", 
	    void_ptr_length, last_used );
  fprintf ( stderr, "number_valid = %d, grow_by = %d\n", 
	    number_valid, grow_by );
  fprintf ( stderr, "pointer array : \n" );
  for ( int i=0; i<void_ptr_length; i++ )
    fprintf ( stderr, "\tvoid_ptr[%3d] = 0x%p\n", i, void_ptr[i] );
  fprintf ( stderr, "\n" );
}  
 



/// table cell class 117084
// class GdtTableCell
//  private :
//   int bits;
//   char *String;      // user : string for cell
GdtTableCell::GdtTableCell () 
  : bits(0),
    String(NULL)
{
}


GdtTableCell::GdtTableCell ( int value )
  : bits(value),
    String(NULL)
{
}

GdtTableCell::GdtTableCell ( const GdtTableCell &other )
  : bits(0),
    String(NULL)
{
  bits = other.bits;
  if ( other.String )
    {
      String = new char [strlen(other.String)+1 ];
      strcpy ( String,other.String );
    }   
}

GdtTableCell::GdtTableCell ( const char *str, int value )
  : bits(value),
    String(NULL)
{
  if ( str )
    {
      String = new char [strlen(str)+1 ];
      strcpy ( String, str );
    }    
}

GdtTableCell::~GdtTableCell ()
{
  bits = 0;
  if (String)
    {
      delete [] String;
      String = NULL;
    }
}

void GdtTableCell::Zap()
{
  bits = 0;
  if (String)
    {
      delete [] String;
      String = NULL;
    }
}
 
int GdtTableCell::GetBits() const
{
  return bits; 
}

void GdtTableCell::SetBits ( int value )
{
  bits = value;
} 

void GdtTableCell::SetHeader ( bool value )
{
  if (value)
    bits |= GDT_TCELL_HEADER;
  else 
     bits &= ~GDT_TCELL_HEADER;
}

void GdtTableCell::SetReadOnly ( bool value )
{
  if (value)
    bits |= GDT_TCELL_READONLY;
  else 
     bits &= ~GDT_TCELL_READONLY;
}


void GdtTableCell::SetEnumIndex ( int value )
{
  unsigned char eval = (unsigned char)(value & 0x0f); // lop off possible bad bits
  unsigned int moved = eval << 7; // move the bits to the proper position
  bits = bits & ~GDTC_ENUM14; // clear out any previous values
  bits |= moved; // and put value in its place
}

void GdtTableCell::SetForeground ( int value )
{
  unsigned char eval = (unsigned char)(value & 0x0f); // lop off possible bad bits
  unsigned int moved = eval << 11;
  bits = bits & ~GDTC_FG15; // clear out area 1st?
  bits |= moved;
}

void GdtTableCell::SetBackground ( int value )
{
  unsigned char eval = (unsigned char)(value & 0x0f); // lop off possible bad bits
  unsigned int moved = eval << 15;
  bits = bits & ~GDTC_BG15;   // clear out area 1st?
  bits |= moved;
}

void GdtTableCell::SetString ( const char *str )
{
  if (String)
    {
      delete [] String;
      String = NULL;
    }  
  
  if ( str )
    {
      String = new char [strlen(str)+1 ];
      strcpy ( String, str );
    }  
}

bool GdtTableCell::GetHeader() const {  return  (bits & GDT_TCELL_HEADER)? true : false; }
bool GdtTableCell::GetReadOnly() const { return (bits & GDT_TCELL_READONLY )? true : false; } 
bool GdtTableCell::GetEmpty() const { return (bits & GDT_TCELL_EMPTY )? true : false; } 
bool GdtTableCell::GetApplied () const { return (bits & GDT_TCELL_APPLY )? true : false; }  
void GdtTableCell::Dump() const // returns a string representation of a cell.   
{
  fprintf ( stderr, "`%s` (0x%X)", String?String:"(null)", bits );
}

int GdtTableCell::GetEnumIndex() const 
{
  unsigned int masked = bits & GDTC_ENUM14; // get just the value
  masked = masked >> 7;  // shift it 
  return masked; 
} 

int GdtTableCell::GetForeground() const 
{
  unsigned int masked = bits & GDTC_FG15; // get just the value
  masked = masked >> 11;  // shift it 
  return masked; 
} 
int GdtTableCell::GetBackground() const 
{
  unsigned int masked = bits & GDTC_BG15; // get just the value
  masked = masked >> 15;  // shift it 
  return masked; 
} 

// TableItem represents a single set of cells. Depending 
// upon table orientation, those cells are either a row 
//of cells going across in columns
// class GdtTableItem : public pointer_lite 
GdtTableItem::GdtTableItem() 
{
  set_grow_size(10);
}

GdtTableItem::~GdtTableItem() 
{
  ZapItem();
  calculate_internals(); // fix stats
}

void GdtTableItem::dealloc_cell ( int element ) 
{
  GdtTableCell *cell = GetCell(element);
  if( cell )
    {
      delete cell;
      clear_index(element);
    }
}

GdtTableCell *GdtTableItem::GetCell(int element ) 
{
  return( GdtTableCell*)get_index(element);
}

void GdtTableItem::SetCell( GdtTableCell *cell, int element ) // cell==NULL deletes current cell, it owns cell now    
{
  dealloc_cell(element);
  if(cell)
    {
      set_index( element, (void*)cell ); 
      calculate_internals(); // fix stats
    }  
}

void GdtTableItem::ZapItem()  // deletes all cells in the item 
{
  int last = get_array_length();
  for( int ii = 0; ii < last; ii++ )
    dealloc_cell(ii);
}


// 126603 read XML file to get property exists data
// returns 0 for success, 1 for error
int EVD_GDTInstrument::read_link_data ( int linknumber ) 
{
  EVD_GDTLink *link = get_link ( linknumber );
  
  if ( link == NULL ) return 1; // error link not present

  int m_hwtype = link->get_hwtype(); // get hwtype context 
 
//   fprintf(stderr, "EVD_GDTInstrument::read_link_data(%d) for %s\n", linknumber, 
// 	  link->get_link()?link->get_link():"(NULL)" );

  if (link->get_link() == NULL ) return 1; // error link panel not present

  int nn=0;
  XML_Node *node = new XML_Node( link->get_link() );
  if (node)
    {
      XML_Node *controls = node->fetchChild( "controls" );
      if (controls)
	{
	  std::vector<XML_Node*>control = controls->fetchChildren( "control" );
	  for ( nn=0; nn<controls->numChildren(); nn++)
	    {
	      XML_Node *cx = control[nn]->fetchChild("name");
	      if (cx)
		{
// 		  printf ( "control[%d] get_property ( %s )", nn, cx->fetchText().c_str() );
		  EVD_GDTProperty *prop = get_property ( cx->fetchText().c_str() );
		  if (prop) 
		    {
		      prop->set_property_exists ( m_hwtype, true );
// 		      printf ( ", found, set to true.\n" );
		    } 
// 		  else 
// 		    {
// 		      printf ( ", missing. \n" );
// 		    }
		}
	      XML_Node *ex = control[nn]->fetchChild("type");
	      if ( ex )
		{
		  std::string ptype = ex->fetchText().c_str();
		  if ( ptype.compare( "Choice" ) == 0 || ptype.compare( "Combo" ) == 0 )
		    {
		      XML_Node *sx = control[nn]->fetchChild("strings");
		      if (sx)
			{
			  // printf ( "control[%d] %s strings = %s \n", nn, ptype.c_str(), sx->fetchText().c_str() );
			  //
			  // encode into EVD_GDTEnumeration, if required
			  //
			}
		    }
		}
	    }
	}
    }
  else 
    return 1; // did not load file

  delete node;
  node=NULL;
  
  return 0; // we were successful
}





/*
  Copyright (c) 2003 Daniel W. Howard

  Permission is hereby granted, free of charge, to any
  person obtaining a copy of this software and associated
  documentation files (the "Software"), to deal in the
  Software without restriction, including without
  limitation the rights to use, copy, modify, merge,
  publish, distribute, sublicense, and/or sell copies of the
  Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice
  shall be included in all copies or substantial portions of
  the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
  KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
  WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
  PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS
  OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR
  OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
  OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
  SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE. IN
  NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE
  FOR ANY SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
  DAMAGES, OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF
  USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
  NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
  CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/

#include <stdio.h>
#include <string.h>

/* deletebasicxmlnode: frees all memory for xml tree */
void deletebasicxmlnode( struct basicxmlnode * node )
{
  int ii; if (!node) return;
  for (ii=0; node->children[ii]; ++ii)
    deletebasicxmlnode(node->children[ii]);
  delete [] node->tag; /*free(node->tag);   --fixed VG */
  delete [] node->text; /*free(node->text); --fixed VG */
  for (ii=0; node->attrs[ii]; ++ii) {
    delete [] node->attrs[ii]; /*free(node->attrs[ii]);*/
    delete [] node->values[ii]; /*free(node->values[ii]);*/
  }
  delete [] node->attrs; /*free(node->attrs);*/
  delete [] node->values; /*free(node->values);*/
  delete [] node->children; /*free(node->children);*/
  delete [] node->childreni; /*free(node->childreni);*/
  delete node; /*free(node);*/
}

/* readbasicxmlnode: reads simple XML file */
struct basicxmlnode * readbasicxmlnode( FILE * fpi )
{
  int bufinc=500, textinc=50, childinc=50; /* tuning */
  char * buf=0; int nbuf=0;
  char * ibuf=0, * buftmp=0, * wspos=0, * ps=0, * pe=0, * pe2=0;
  int phase=0, ch=0, err=0, ii=0, ia=0, natts=0, * nodeitmp=0;
  int itex=0, ntex=textinc, ichi=0, nchi=childinc, square=0;
  typedef /*struct*/ basicxmlnode nodetype;
  nodetype * node=0, * child=0, * * nodetmp=0;
  size_t so_c = sizeof(char), so_cp = sizeof(char *);
  size_t so_i = sizeof(int);
  size_t so_n = sizeof(struct basicxmlnode);
  size_t so_np = sizeof(struct basicxmlnode *);
  if (!err && !fpi) err=1; /* bad arg */
  /* get chars between < and >; strip most whitespace */
  while (1) {
    int isws=0, issl=0, islt=0, isgt=0, iseq=0, isqu=0;
    int isqs=0, isex=0, isda=0, issi=0, isun=0, ispe=0;
    int islb=0, isrb=0, isn1=0, isn2=0;
    if ((ibuf-buf+5) > nbuf) { /* realloc buf */
      nbuf += bufinc;
      buftmp = new char[nbuf]; /*(char*)malloc(so_c*nbuf);*/
      if (!buftmp) {
	err=2; break; /* out of memory */
      }
      if (buf) {
        ii = ibuf-buf;
        strncpy(buftmp, buf, ii);
        delete [] buf; /*free(buf);*/
      }
      buf = buftmp;
      ibuf = buf + ii;
    }
    if (phase != 100) ch = fgetc(fpi);
    if (err || feof(fpi) || (phase == 100)) break;
    /* analyze char */ /* /<>="?!-'12*/
    if ((ch == ' ') || ((ch > 8) && (ch < 14))) isws = 1;
    if (ch == '/') issl = 1;
    if (ch == '<') islt = 1;
    if (ch == '>') isgt = 1;
    if (ch == '=') iseq = 1;
    if (ch == '"') isqu = 1;
    if (ch == '?') isqs = 1;
    if (ch == '!') isex = 1;
    if (ch == '-') isda = 1;
    if (ch == '\'') issi = 1;
    if (ch == '_') isun = 1;
    if (ch == '[') islb = 1;
    if (ch == ']') isrb = 1;
    if (ch == '.') ispe = 1;
    if ((ch >= 'a') && (ch <= 'z')) isn1 = 1;
    if ((ch >= 'A') && (ch <= 'Z')) isn1 = 1;
    if (isun) isn1 = 1;
    if (isn1 || isda || ispe) isn2 = 1;
    if ((ch >= '0') && (ch <= '9')) isn2 = 1;
    /* err=3, bad xml file (parsing error) */
    switch (phase) {
    case 0: /* eat whitespace before < */
      if (isws) { } /* */
      else if (islt) { ++phase; *ibuf=ch; ++ibuf; } /*<*/
      else { err=3; } /**/ /*/>="?!-'t1*/
        break;
    case 1: /* handle the first char after < */
      if (issl) { phase=10; *ibuf=ch; ++ibuf; } /*</*/
      else if (isqs) { phase=14; --ibuf; } /*<?*/
      else if (isex) { phase=15; --ibuf; } /*<!*/
      else if (isn1) { ++phase; *ibuf=ch; ++ibuf; } /*<t*/
      else { err=3; } /*<*/ /* <>="-'1*/
      break;
    case 2: /* store tag name and a single space after it */
      if (isws) { ++phase; *ibuf = ' '; ++ibuf; } /*<t */
      else if (issl) { phase=13; strncpy(ibuf," /",2); ibuf+=2; } /*<t/*/
      else if (isgt) { phase=100; strncpy(ibuf," >",2); ibuf+=2; } /*<t>*/
      else if (isn2) { *ibuf=ch; ++ibuf; } /*<t*/ /*-1*/
      else { err=3; } /*<t*/ /*<="?!'*/
      break;
    case 3: /* eat whitespace after tag name */
      if (isws) { } /*<tag  */
      else if (issl) { phase=13; *ibuf=ch; ++ibuf; } /*<tag /*/
      else if (isgt) { phase=100; *ibuf=ch; ++ibuf; } /*<tag >*/
      else if (isn1) { ++phase; *ibuf=ch; ++ibuf; } /*<tag t*/
      else { err=3; } /*<tag */ /*<="?!-'1*/
      break;
    case 4: /* store attribute name */
      if (isws) { ++phase; } /*<tag a */
      else if (iseq) { phase=6; *ibuf=ch; ++ibuf; } /*<tag a=*/
      else if (isn2) { *ibuf=ch; ++ibuf; } /*<tag a*/ /*-t1*/
      else { err=3; } /*<tag a*/ /*/<>"?!'t*/
				   break;
    case 5: /* eat whitespace after attribute name */
      if (isws) { } /*<tag attr */
      else if (iseq) { ++phase; *ibuf=ch; ++ibuf; } /*<tag attr =*/
      else { err=3; } /*<tag attr */ /*/<>"?!-'t1*/
				      break;
    case 6: /* eat whitespace after = */
      if (isws) { } /*<tag attr= */
      else if (isqu) { ++phase; *ibuf=ch; ++ibuf; } /*<tag attr="*/
      else if (issi) { phase=8; *ibuf=ch; ++ibuf; } /*<tag attr='*/
      else { err=3; } /*<tag attr=*/ /*/<>=?!-t1*/
					      break;
    case 7: /* store the attribute value ("value") */
      if (isws) { *ibuf=' '; ++ibuf; } /*tag attr=" */
      else if (islt) { err=3; } /*<tag attr="<*/
      else if (isqu) { phase=9; *ibuf=ch; ++ibuf; } /*<tag attr=""*/
      else { *ibuf=ch; ++ibuf; } /*tag attr="*/ /*/>=?!-'t1*/
							 break;
    case 8: /* store the attribute value ('value') */
      if (isws) { *ibuf=' '; ++ibuf; } /*<tag attr=' */
      else if (islt) { err=3; } /*<tag attr='<*/
      else if (issi) { ++phase; *ibuf=ch; ++ibuf; } /*<tag attr=''*/
      else { *ibuf=ch; ++ibuf; } /*tag attr='*/ /*/>="?!-t1*/
				    break;
    case 9: /* eat whitespace after attribute value */
      if (isws) { phase=3; *ibuf=' '; ++ibuf; } /*<tag attr="value" */
      else if (issl) { phase=13; strncpy(ibuf," /",2); ibuf+=2; } /*..."/*/
      else if (isgt) { phase=100; strncpy(ibuf," >",2); ibuf+=2; } /*...">*/
      else { err=3; } /*tag attr="value"*/ /*<="?!-'t1*/
      break;
    case 10: /* handle the first char after </ */
      if (isn1) { ++phase; *ibuf=ch; ++ibuf; } /*</t*/
      else { err=3; } /*</*/ /* /<>="?!-'1*/
      break;
    case 11: /* store tag name and a single space after it */
      if (isws) { ++phase; *ibuf=' '; ++ibuf; } /*</t */
      else if (isgt) { phase=100; strncpy(ibuf," >",2); ibuf+=2; } /*</t>*/
      else if (isn2) { *ibuf=ch; ++ibuf; } /*</t*/ /*-t*/
      else { err=3; } /*</t*/ /*/<="?!'*/
						 break;
    case 12: /* eat whitespace before > */
      if (isws) { } /*</tag */
      else if (isgt) { phase=100; *ibuf=ch; ++ibuf; } /*</tag >*/
      else { err=3; } /*</tag */ /*/<="?!-'t1*/
				      break;
    case 13: /* ensure final > */
      if (isgt) { phase=100; *ibuf=ch; ++ibuf; } /*<tag />*/
      else { err=3; } /*<tag /*/ /* /<="?!-'t1*/
      break;
    case 14: /* skip tag (<? tag) */
      if (isgt) { phase=0; } /*<?>*/
      else { } /*<?*/ /* /<="?!-'t1*/
      break;
    case 15: /* find first - (<! tag) */
      if (isgt) { phase=0; } /*<!>*/
      else if (isda) { ++phase; } /*<!-*/
      else if (islb) { ++square; phase=20; } /*<![*/
      else { phase=14; } /*<!*/ /* /<="?!'t1*/
      break;
    case 16: /* find second - (<!- tag) */
      if (isgt) { phase=0; } /*<!->*/
      else if (isda) { ++phase; } /*<!--*/
      else { phase=14; } /*<!-*/ /* /<="?!'t1*/
      break;
    case 17: /* skip comment */
      if (isda) { ++phase; } /*-*/
      else { } /**/ /* /<>="?!'t1*/
      break;
    case 18: /* find second - in --> */
      if (isda) { ++phase; } /*--*/
      else { phase=17; } /*-*/ /* /<>="?!'t1*/
      break;
    case 19: /* find > in --> */
      if (isgt) { phase=0; } /*-->*/
      else { err=3; } /*--*/ /* /<="?!-'t1*/
      break;
    case 20: /* find ] in <![ */
      if (islb) { ++square; }
      if (isrb) { if (--square==0) ++phase; }
      else { } /**/ /* /<>="?!'t1*/
      break;
    case 21: /* find > in (<![CDATA[]] tag) */
      if (isgt) { phase=0; } /*<?>*/
      else { } /*<?*/ /* /<="?!-'t1*/
      break;
    };
  if (err) break;
  }
 if (!err && (phase != 100)) {
   err=4; /* incomplete xml file */
 }
 if (!err) *ibuf = 0;
 /* buf is now in one of these formats: */
 /* <tag > or </tag > or <tag /> or */
 /* <tag attr="value" ... attr="value" > or */
 /* <tag attr="value" ... attr="value" /> */
 /* allocate memory for a node */
 node = new nodetype; /*(nodetype*)malloc(so_n);*/
 if (node) {
   node->tag = node->text = 0;
   node->attrs = node->values = 0;
   node->children = 0;
   node->childreni = 0;
 }
 if (!err) {
   if (!node) {
     err=5; /* out of memory */
   } else {
     memset(node, 0, sizeof(*node));
   } }
 /* put tag name into node */
 if (!err) {
   wspos = strchr(buf, ' ');
   node->tag = new char[wspos-buf]; /*(char*)malloc(so_c*(wspos-buf));*/
   if (!node->tag) err=6; /* out of memory */
 }
 if (!err) {
   strncpy(node->tag, buf+1, wspos-buf-1);
   node->tag[wspos-buf-1] = 0;
   if (buf[1] == '/') { /* end tag (not err) */
     delete [] buf; /*free(buf);*/
     return node;
   }
   /* estimate # of attrs and values (maybe too much) */
   pe = strstr(wspos, "\" ");
   pe2 = strstr(wspos, "' ");
   for (natts=0; pe || pe2; ++natts) {
     if (!pe || (pe2 && (pe2 < pe))) pe = pe2;
     pe2 = strstr(pe+1, "' "); pe = strstr(pe+1, "\" ");
   }
   node->attrs = new char *[natts+1]; /*(char**)malloc(so_cp*(natts+1));*/
   node->values = new char *[natts+1]; /*(char**)malloc(so_cp*(natts+1));*/
   if (!node->attrs||!node->values) {
     if (node->attrs) delete [] node->attrs; /*free(node->attrs);*/
     if (node->values) delete [] node->values; /*free(node->values);*/
     node->attrs=node->values=0; err=7; /* out of memory */
   } }
 /* put attrs and values into node (and recount #) */
 if (!err) { ps = wspos+1;
   pe = strstr(wspos, "=\""); pe2 = strstr(wspos, "='");
 }
 for (natts=0, ia=0; !err && (pe||pe2); ++ia, ++natts) {
   if (!pe || (pe2 && (pe2 < pe))) pe = pe2;
   node->attrs[ia] = new char[pe-ps+1]; /*(char*)malloc(so_c*(pe-ps+1));*/
   if (!node->attrs[ia]) {
     node->values[ia]=0; err=8; break; /* out of memory */
   }
   strncpy(node->attrs[ia], ps, pe-ps);
   node->attrs[ia][pe-ps] = 0;
   node->attrs[ia+1] = 0;
   ps = pe + 2;
   if (pe == pe2) pe = strstr(ps, "' ");
   else pe = strstr(ps, "\" ");
   node->values[ia] = new char[pe-ps+1]; /*(char*)malloc(so_c*(pe-ps+1));*/
   if (!node->values[ia]) { err=9; break; } /* out of memory */
   strncpy(node->values[ia], ps, pe-ps);
   node->values[ia][pe-ps] = 0;
   node->values[ia+1] = 0;
   ps = pe + 2;
   pe2 = strstr(ps, "='"); pe = strstr(ps, "=\"");
 }
 if (!err) {
   node->attrs[natts] = node->values[natts] = 0;
   /* no children for self-contained tag, save memory */
   if (buf[strlen(buf)-2] == '/') {
     ntex = 1; nchi = 1;
   }
   /* no body or children yet */
   node->text = new char[ntex]; /*(char*)malloc(so_c*ntex);*/
   node->children = new nodetype *[nchi]; /*(nodetype**)malloc(so_np*nchi);*/
   node->childreni = new int [nchi]; /*(int*)malloc(so_i*nchi);*/
   if (!node->text || !node->children || !node->childreni) {
     err=10; /* out of memory */
   } else {
     node->text[0] = 0; node->children[0] = 0; node->childreni[0] = 0;
   } }
 if (!err) {
   if (ntex == 1) { /* end tag, no children (not err) */
     delete [] buf; /*free(buf);*/
     return node;
   } }
 /* read child tags */
 for (ichi=0; !err; ++ichi) {
   /* add more text to node (between child tags) */
   for (ch=fgetc(fpi); ch != '<'; ch=fgetc(fpi)) {
     if (feof(fpi)) {
       err=11; /* incomplete xml file */
       break;
     }
     if ((itex+2) == ntex) { /* realloc text */
       ntex += textinc;
       buftmp = new char[ntex]; /*(char*)malloc(so_c*ntex);*/
       if (!buftmp) { err=12; break; } /* out of memory */
       strncpy(buftmp, node->text, itex);
       delete [] node->text; /*free(node->text);*/
       node->text = buftmp;
     }
     node->text[itex++] = ch;
   }
   if (err) continue;
   node->text[itex] = 0;
   ungetc(ch, fpi); /* oops, put back next tag's "<" */
   child = readbasicxmlnode(fpi);
   if (child) {
     if (child->tag[0] == '/') {
       if (strcmp(child->tag+1, node->tag)) {
	 err=13; /* end tag mismatch */
       }
       delete [] child->tag; /*free(child->tag);*/
       delete child; /*free(child);*/
       child=0;
     } } else if (!err) {
     err=14; /* bad child */
   }
   if (err || !child) break;
   node->children[ichi] = child;
   node->childreni[ichi] = itex;
   if ((ichi+2) == nchi) { /* realloc child tags array */
     nchi += childinc;
     nodetmp = new nodetype *[nchi]; /*(nodetype**)malloc(so_np*nchi);*/
     if (!nodetmp) { err=15; continue; } /* out of memory */
     nodeitmp = new int [nchi]; /*(int*)malloc(so_i*nchi);*/
     if (!nodeitmp) {
       delete [] nodetmp; /*free(nodetmp);*/
       nodetmp=0; err=16; continue; /* out of memory */
     }
     for (ii=0; ii <= ichi; ++ii) { /* copy */
       nodetmp[ii] = node->children[ii];
       nodeitmp[ii] = node->childreni[ii];
     }
     delete [] node->children; /*free(node->children);*/
     delete [] node->childreni; /*free(node->childreni);*/
     node->children = nodetmp;
     node->childreni = nodeitmp;
   } }
 if (node) {
   if (node->children) {
     node->children[ichi] = 0;
     node->childreni[ichi] = 0;
     if (err) { /* delete complete node */
       deletebasicxmlnode(node); node = 0;
     } } else { /* delete partial node */
     if (node->tag) delete [] node->tag; /*free(node->tag);*/
     if (node->text) delete [] node->text; /*free(node->text);*/
     if (node->attrs) {
       for (ii=0; node->attrs[ii]; ++ii) {
	 delete [] node->attrs[ii]; /*free(node->attrs[ii]);*/
       } }
     if (node->values) {
       for (ii=0; node->values[ii]; ++ii) {
	 delete [] node->values[ii]; /*free(node->values[ii]);*/
       } }
     if (node->attrs) delete []node->attrs; /*free(node->attrs);*/
     if (node->values) delete []node->values; /*free(node->values);*/
     delete node; /*free(node);*/
     node = 0;
   } }
 if (buf) delete [] buf; /*free(buf);*/
 return node; /* whew! return complete node */
}


/* 
   Copyright (c) 2009 Eddie Lee

   Permission is hereby granted, free of charge, to any
   person obtaining a copy of this software and associated
   documentation files (the "Software"), to deal in the
   Software without restriction, including without
   limitation the rights to use, copy, modify, merge,
   publish, distribute, sublicense, and/or sell copies of the
   Software, and to permit persons to whom the Software is
   furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice
   shall be included in all copies or substantial portions of
   the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
   KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
   WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
   PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS
   OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR
   OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
   OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
   SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE. IN
   NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE
   FOR ANY SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
   DAMAGES, OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF
   USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
   NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
   CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/

#include <string>
#include <list>

XML_Node::XML_Node()
{
  this->tag = std::string("");
  this->text = std::string("");
}

XML_Node::XML_Node( const std::string & file_name )
{
  // open file and read..
  FILE *fp = fopen(file_name.c_str(), "rt");
  if( fp ) // fixed VG
    {
      // uses the basicxmlnode structure to read..  
      basicxmlnode *bxmlnode = readbasicxmlnode(fp);
      if ( bxmlnode ) // fixed VG
	{
	  // initialize node
	  this->initNode(bxmlnode);
	  deletebasicxmlnode( bxmlnode );
	}
      fclose(fp);
    }
}

XML_Node::XML_Node(basicxmlnode *bxmlnode)
{
  this->initNode(bxmlnode);
}

void XML_Node::initNode(basicxmlnode *bxmlnode)
{
  // save tag/text
  this->tag = std::string(bxmlnode->tag);
    
  // depending if there is text or not. if not, text = ""
  if (!bxmlnode->text[0] || !this->isValidText( std::string(bxmlnode->text) )) this->text = std::string("");
  else { this->text = std::string(bxmlnode->text); }
    
  // save attributes/values
  for (int ii=0; bxmlnode->attrs[ii]; ++ii) {  
        
    this->attr.push_back( std::string(bxmlnode->attrs[ii]) );
    this->vals.push_back( std::string(bxmlnode->values[ii]) );
  }
    
  // create children..
  if (bxmlnode->children[0]) { // if has children..
        
    // go thru each children and create a node..
    for (int ii=0; bxmlnode->children[ii]; ++ii) { 
      this->children.push_back( new XML_Node(bxmlnode->children[ii]) );
    }
  }
}

bool XML_Node::isValidText( const std::string &str ) const
{
  // if non-empty character not found..
  return str.find_first_not_of(" \t\n\r") != std::string::npos;
}

XML_Node::~XML_Node()
{
  // delete self and children..
  for (unsigned i = 0; i < this->children.size(); i++) {
    delete this->children.at(i);    
  }
}

XML_Node * XML_Node::fetchChild( const std::string & tag, int index )
{
  int index_count = -1;
    
  for ( unsigned i = 0; i < this->children.size(); i++) {
    XML_Node *current = this->children.at(i);
        
    // if the tag matches..
    if ( current->fetchTag().compare(tag) == 0 ) {
            
      // increment index count..
      index_count++;
            
      // if the index num matches, return
      if (index == index_count) return current;
    }
  }
  return NULL;
}

std::vector<XML_Node*> XML_Node::fetchChildren( const std::string & tag )
{
  std::vector<XML_Node*> nodes;
    
  for ( unsigned i = 0; i < this->children.size(); i++) {
    XML_Node *current = this->children.at(i);
        
    // if the tag matches..
    if ( current->fetchTag().compare(tag) == 0 ) 
      nodes.push_back(current);
  }
    
  return nodes;
}


