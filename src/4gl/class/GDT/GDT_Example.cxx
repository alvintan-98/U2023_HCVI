// an example an gdt instrument

#include <time.h>
 
#ifndef GDT_INSTRUMENT_HXX
#endif

#ifndef GDT_EXAMPLE_HXX
#include <GDT_Example.hxx>
#endif
 
#include "cosmlib/numeric/Random.h"


// enumeration support, they can either be described statically, like this
// or build as necessary.
static const char *ExaEnum3Str[] = { "Enum3_1","Enum3_2","Enum3_3","Enum3_4" }; 
static const char *ExaEnum4Str[] = { "Enum4_1","Enum4_2","Enum4_3" }; 
static const char *defaultStrs[] = { "NULL","FALSE","0","0.0","enumX", "StringX" }; 
static const char *ExaEnum4aStr[] = { "Enum4_A","Enum4_B","Enum4_C", "Enum4_D","Enum4_E","Enum4_F","Enum4_G","Enum4_H" }; 

ExampleInstrument::ExampleInstrument()
  :EVD_GDTInstrument () 
{
}

ExampleInstrument::~ExampleInstrument()
{
}

int ExampleInstrument::Initialize() 
{   
  int nn = 0, num = 0, pen = 0;
  fprintf( stderr, "ExampleInstrument::initialize()\n" );

  // properties
  //                                         Name of Property, data type,                unitstr ed,  tooltip, pcheck
  insert_property ( 0, new EVD_GDTProperty ("GDT_EXA_BOOL1",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "GDT Bool1"));
  insert_property ( 1, new EVD_GDTProperty ("GDT_EXA_BOOL2",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "GDT Bool2" ));
  insert_property ( 2, new EVD_GDTProperty ("GDT_EXA_BOOL3",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL, 1,  "GDT Bool3" ));
  insert_property ( 3, new EVD_GDTProperty ("GDT_EXA_CHAR1",   GDT_PROPERTY_TYPE_CHAR,     NULL, 1,  "GDT Char1" ));
  insert_property ( 4, new EVD_GDTProperty ("GDT_EXA_INT1",    GDT_PROPERTY_TYPE_INT,      NULL, 1,  "GDT Int1" ));
  insert_property ( 5, new EVD_GDTProperty ("GDT_EXA_INT2",    GDT_PROPERTY_TYPE_INT,      NULL, 1,  "GDT Int2" ));
  insert_property ( 6, new EVD_GDTProperty ("GDT_EXA_UINT1",   GDT_PROPERTY_TYPE_UINT,     NULL, 1,  "GDT UInt1" ));
  insert_property ( 7, new EVD_GDTProperty ("GDT_EXA_UINT2",   GDT_PROPERTY_TYPE_UINT,     NULL, 1,  "GDT UInt2" ));
  insert_property ( 8, new EVD_GDTProperty ("GDT_EXA_DOUBLE1", GDT_PROPERTY_TYPE_DOUBLE,    "V", 1,  "GDT Double1" ));
  insert_property ( 9, new EVD_GDTProperty ("GDT_EXA_DOUBLE2", GDT_PROPERTY_TYPE_DOUBLE,    "A", 1,  "GDT Double2" ));
  insert_property (10, new EVD_GDTProperty ("GDT_EXA_FLOAT1",  GDT_PROPERTY_TYPE_FLOAT,     "F", 1,  "GDT Float1" ));
  insert_property (11, new EVD_GDTProperty ("GDT_EXA_ENUM1",   GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "GDT Enum1",1 ));
  insert_property (12, new EVD_GDTProperty ("GDT_EXA_ENUM2",   GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "GDT Enum2" ));
  insert_property (13, new EVD_GDTProperty ("GDT_EXA_ENUM3",   GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "GDT Enum3" ));
  insert_property (14, new EVD_GDTProperty ("GDT_EXA_ENUM4",   GDT_PROPERTY_TYPE_ENUM,     NULL, 1,  "GDT Enum4",1 ));
  insert_property (15, new EVD_GDTProperty ("GDT_EXA_STRING1", GDT_PROPERTY_TYPE_STRING,   NULL, 1,  "GDT String1" ));
  insert_property (16, new EVD_GDTProperty ("GDT_EXA_STRING2", GDT_PROPERTY_TYPE_STRING,   NULL, 1,  "GDT String2" ));
  insert_property (17, new EVD_GDTProperty ("GDT_EXA_STRING3", GDT_PROPERTY_TYPE_STRING,   NULL, 1,  "GDT String3" ));
  insert_property (18, new EVD_GDTProperty ("GDT_EXA_STRING4", GDT_PROPERTY_TYPE_STRING,   NULL, 1,  "GDT String4" ));
    
  // operations
  insert_operation( 0, new EVD_GDTOperation ("Adjust Enumeration 2") );
  insert_operation( 1, new EVD_GDTOperation ("Change Enumeration 2") );
  insert_operation( 2, new EVD_GDTOperation ("Set Editable") );
  insert_operation( 3, new EVD_GDTOperation ("Set Readonly") );
  insert_operation( 4, new EVD_GDTOperation ("Set Valid") );
  insert_operation( 5, new EVD_GDTOperation ("Set Error") );
  insert_operation( 6, new EVD_GDTOperation ("Change Tooltips") );
  insert_operation( 7, new EVD_GDTOperation ("Change Error String") );
  insert_operation( 8, new EVD_GDTOperation ("Dump Pins") );
  insert_operation( 9, new EVD_GDTOperation ("Dump Values") );
  insert_operation( 10, new EVD_GDTOperation ("Change Values 0") );
  insert_operation( 11, new EVD_GDTOperation ("IncColorGraphics") );
  insert_operation( 12, new EVD_GDTOperation ("ShowHideGraphics") );
  insert_operation( 13, new EVD_GDTOperation ("Change Values 3") );
  
  // links     
  insert_link ( 0, new EVD_GDTLink( "GDT_EXA_LINK1", "Example.xml") );
  insert_link ( 1, new EVD_GDTLink( "GDT_EXA_LINK2", "Sample.xml") );
 
  insert_graphictag ( 0, new EVD_GDTGraphicTag( "TAG1", -1, -1 ) ); //make some tags... 111565
  insert_graphictag ( 1, new EVD_GDTGraphicTag( "TAG2", -1, -1 ) ); 
  insert_graphictag ( 2, new EVD_GDTGraphicTag( "TAG3", -1, -1 ) );

  // enumerations
  EVD_GDTProperty *epropx = get_property ("GDT_EXA_ENUM1" );
  if (epropx)
    {
      epropx->change_enum_int ( 0, "Enum1_1", 0 );
      epropx->change_enum_int ( 1, "Enum1_2", 1 ); 
      epropx->change_enum_int ( 2, "Enum1_3", 2 );
      epropx->change_enum_int ( 3, "Enum1_4", 3 );
      epropx->change_enum_int ( 4, "Enum1_5", 4 );
    }
  
  pen = find_property ("GDT_EXA_ENUM2");
  epropx = get_property (pen);
  if (epropx)
    {
      epropx->change_enum_int ( 0, "None", 0 );
      epropx->change_enum_int ( 1, "K1", 0x01 );
      epropx->change_enum_int ( 2, "K2", 0x02 );
      epropx->change_enum_int ( 3, "K3", 0x10 );
      epropx->change_enum_int ( 4, "K4", 0x20 );
    }
  
  pen = find_property ("GDT_EXA_ENUM3");
  epropx = get_property (pen);
  if (epropx)
    {
      num = sizeof(ExaEnum3Str)/sizeof(const char*);
      for ( nn=0; nn<num; nn++)
	epropx->change_enum_int ( nn, ExaEnum3Str[nn], nn );
    }
  
  pen = find_property ("GDT_EXA_ENUM4");
  epropx = get_property (pen);
  if (epropx)
    {
      EVD_GDTEnumeration *ex3 = epropx->obtain_enumeration("ExaEnum4");
      num = sizeof(ExaEnum4Str)/sizeof(const char*);
      for ( nn=0; nn<num; nn++)
	ex3->set_element_int( nn, ExaEnum4Str[nn], nn );
    }
  
  return 1;
}

int ExampleInstrument::PropertyCheck(const EVD_GDTPinIdArray &pins ) 
{
  int pr = 0, props = num_properties(); 
  int pi = 0, pinn = pins.get_num(); 
  const char *xname = NULL;
  GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
  const EVD_GDTProperty *propx = NULL; 
  const EVD_GDTPinId *pinx = NULL;
  const EVD_GDTPropertyData *datax = NULL;
  
  int target_pin_index = get_property_check_index();  // look for the pin in the set passed in
  
  fprintf( stderr, "ExampleInstrument::PropertyCheck() called, target index = %d, %d pins, stat=0x%X\n",
	   target_pin_index, pinn, get_status()); 
  
  for ( pr = 0; pr<props; pr++ ) // iterate thru properties 
    {
      propx = read_property (pr); // get property
      if ( propx )
	{
	  if ( propx->has_checked_values() )  
	    fprintf( stderr, "ExampleInstrument::PropertyCheck() ALLPINS, property %s has checked values\n", 
		     propx->get_name() ); 
	}
    }

  for (pi=0; pi<pinn; pi++)
    {
      for ( pr = 0; pr<props; pr++ ) // iterate thru properties 
	{
	  propx = get_property ( pr );
	  if (propx)
	    {
	      if ( propx->has_checked_values(pi) )  
		fprintf( stderr, "ExampleInstrument::PropertyCheck() pin[%d], property %s has checked values\n",
			 pi, propx->get_name() ); 	      
	    }
	}
    }

  return 0;
}

int ExampleInstrument::IsPinIdValid ( int pinid )  // report if PinId resolves to a usable instrument
{
  fprintf( stderr, "ExampleInstrument IsPinIdValid(%d) called\n", pinid );
  return true; // return true if valid, 0 if invalid 
}

// Properties have been updated with new data, do required actions
int ExampleInstrument::ApplyProperties(const EVD_GDTPinIdArray &pins) 
{
  fprintf( stderr, "\nExampleInstrument ApplyProperties() called\n" );

  report_changes(pins); // report new data

  return 0;
}

static int ecount = 0;

// method to capture the current state of the instrument
int ExampleInstrument::GetProperties(const EVD_GDTPinIdArray &pins)  
{
  fprintf( stderr, "\nExampleInstrument GetProperties() called\n" );

  op_dump_values(pins); // report state of the properties

  return 0;
}

 // perform requested operation
int ExampleInstrument::DoOperation( int which, const EVD_GDTPinIdArray &pins ) 
{
  fprintf( stderr, "ExampleInstrument DoOperation(%d) called \n", which );
  switch ( which )
    {
    case 0: op_adjust_enum (pins); break;
    case 1: op_change_enum (pins); break;
    case 2: op_set_editable (pins); break;
    case 3: op_unset_editable (pins); break;
    case 4: op_set_valid (pins); break;
    case 5: op_unset_valid (pins); break;
    case 6: op_set_tooltip (pins); break;
    case 7: op_set_errorstring (pins); break;
    case 8: op_dump_pins (pins); break;
    case 9: op_dump_values(pins); break;
    case 10: op_change_values(pins); break; 
    case 11: operation_1(pins); break; 
    case 12: operation_2(pins); break;
    case 13: operation_3(pins); break;
    default:
      break;
    }
  return 0;
} 
 

// this example swaps a single enumeration element
void ExampleInstrument::op_adjust_enum(const EVD_GDTPinIdArray &)
{
  EVD_GDTProperty *propx = get_property ("GDT_EXA_ENUM2" );
  if (propx)
    {
      if ( propx->get_enum_int(4) == 0x80 ) // what is the value now?
	propx->change_enum_int ( 4, "K4", 0x20 ); // put back the default setting
      else // conditions have changed, modify one element in the enumeration
	propx->change_enum_int ( 4, "K6", 0x80 );
    } 
}

// this example changes the entire contents of an enumeration
void ExampleInstrument::op_change_enum(const EVD_GDTPinIdArray &)
{
  EVD_GDTProperty *propx = get_property ("GDT_EXA_ENUM2" );
  if (propx)
    {
      propx->enum_zap(); // clear out old contents 
      propx->change_enum_int ( 0, "None", 0 );
      propx->change_enum_int ( 1, "K4", 0x04 );
      propx->change_enum_int ( 2, "K5", 0x08 );
      propx->change_enum_int ( 3, "K6", 0x80 );
    }
}

// this example sets all properties editable
void ExampleInstrument::op_set_editable(const EVD_GDTPinIdArray &)
{
  int nn=0, np = num_properties();
  EVD_GDTProperty *propx = NULL;
  for ( nn=0; nn<np; nn++)
    {
      propx = get_property (nn );
      if (propx)
	propx->set_editable(1);
    }
}

// this example sets all properties read-only
void ExampleInstrument::op_unset_editable(const EVD_GDTPinIdArray &)
{
  int nn=0, np = num_properties();
  EVD_GDTProperty *propx = NULL;
  for ( nn=0; nn<np; nn++)
    {
      propx = get_property (nn );
      if (propx)
	propx->set_editable(0);
    }
}

// this example set all properties valid
void ExampleInstrument::op_set_valid(const EVD_GDTPinIdArray &)
{
  int nn=0, np = num_properties();
  EVD_GDTProperty *propx = NULL;
  for ( nn=0; nn<np; nn++)
    {
      propx = get_property (nn );
      if (propx)
	propx->set_valid(1);
    }
}

// this example set all properties invalid (has error)
void ExampleInstrument::op_unset_valid(const EVD_GDTPinIdArray &)
{
  int nn=0, np = num_properties();
  EVD_GDTProperty *propx = NULL;
  for ( nn=0; nn<np; nn++)
    {
      propx = get_property (nn );
      if (propx)
	propx->set_valid(0);
    }
}

// this example changes all properties tooltips
void ExampleInstrument::op_set_tooltip(const EVD_GDTPinIdArray &)
{
  int nn=0, np = num_properties();
  EVD_GDTProperty *propx = NULL;
  char tooltip[1024];
  for ( nn=0; nn<np; nn++)
    {
      propx = get_property (nn);
      if (propx)
	{
	  sprintf ( tooltip, "This is property %s of type %s",
		    propx->get_name()?propx->get_name():"???",
		    GDTPropertyTypeName(propx->get_type()) );
	  propx->set_tooltip(tooltip);
	}
    }
}

// example of how to set the error string
void ExampleInstrument::op_set_errorstring(const EVD_GDTPinIdArray &)
{
  set_error_string("Error. ExampleInstrument has a redundancy Error." ); 
}

// example to change all pin/property values
void ExampleInstrument::op_change_values (const EVD_GDTPinIdArray &pins) 
{
  int pn=0, numpin = 0, pr = 0, numprop = num_properties();
  EVD_GDTProperty *prop = NULL;
  numpin = pins.get_num();  
  
  for (pr=0; pr<numprop; pr++)
    {
      prop = get_property ( pr );
      if (prop)
	{
	  for (pn=0; pn<numpin; pn++)
	    {
	      switch ( prop->get_type() )
		{
		case GDT_PROPERTY_TYPE_BOOLEAN : // boolean data 
		  prop->change_property_boolean ( pn, (ecount+pn)%2 ); break;	      
		case GDT_PROPERTY_TYPE_CHAR : //  char 
		  prop->change_property_char ( pn,  (ecount+pn) %255 ); break;	   
		case GDT_PROPERTY_TYPE_UCHAR : // uchar 
		  prop->change_property_uchar ( pn, (ecount+pn) %255 ); break;	   
		case GDT_PROPERTY_TYPE_SHORT: // integer data
		  prop->change_property_short ( pn, ecount+pn ); break;
		case GDT_PROPERTY_TYPE_USHORT: // integer data
		  prop->change_property_ushort ( pn, ecount+pn ); break;
		case GDT_PROPERTY_TYPE_INT: // integer data
		  prop->change_property_int ( pn, ecount+pn ); break;
		case GDT_PROPERTY_TYPE_UINT: // integer data
		  prop->change_property_uint ( pn, ecount+pn ); break;
		case GDT_PROPERTY_TYPE_FLOAT: // float data
		  prop->change_property_float ( pn, (ecount+pn)*3.14  ); break;
		case GDT_PROPERTY_TYPE_DOUBLE: // double data
		  prop->change_property_double ( pn, (ecount+pn)*666.666 ); break;
		case GDT_PROPERTY_TYPE_ENUM: // enumeration data, only enumeration strings are handled.
		  prop->change_property_string ( pn, "fred" ); break;
		case GDT_PROPERTY_TYPE_STRING :
		  prop->change_property_enum ( pn, "derf"); break;
        default: break;
		}
	    }
	}
    }

  ecount++; // change it up for the next time thru
}

int color_gtag_example = -1;

void ExampleInstrument::operation_1(const EVD_GDTPinIdArray & )  // do some stuff in the GDT
{
  int nn=0, num = 0;
  EVD_GDTGraphicTag *gtn = NULL;
  
  //   int pin0 = 0;  
  //   EVD_GDTProperty *intp = NULL;
  
  fprintf( stderr, "ExampleInstrument operation_1() called\n" );
  set_error_string("operation_1 - recolor graphics" );   
  
  num = num_graphictags(); 
  
  for ( nn=0; nn<num; nn++)
    {
      gtn = get_graphictag (nn);
      if ( gtn )
	{
	  gtn->set_color (color_gtag_example);
	  fprintf( stderr, "ExampleInstrument operation_1() setting color %d on EVD_GDTGraphicTag[%d] \n",
		   color_gtag_example, nn );
	}
    }
  
  color_gtag_example++;
  if (color_gtag_example > 5 )
    color_gtag_example = -1;
  
  //   fprintf( stderr, "ExampleInstrument operation_1() called\n" );
  //   int start = find_property ("GDT_EXA_INT1");
  //   int end = find_property ("GDT_EXA_INT4");
  //   for ( nn=start; nn<=end; nn++)
  //     {
  //       intp = get_property (nn );
  //       if (intp)
  // 	{
  // 	  intp->change_property_int ( pin0, nn );
  // 	}
  //       else fprintf( stderr, "ExampleInstrument write to property %d failed\n", nn );
  //     }
}


int show_gtag_example = 0;
 
void ExampleInstrument::operation_2(const EVD_GDTPinIdArray &) 
{
//   int nn=0, num = 0;
  EVD_GDTGraphicTag *gtn = NULL;
  
  set_error_string("operation_1 - show/hide graphics" );   
  
  
  if (show_gtag_example == 0)
    {
      gtn = get_graphictag (0);
      if ( gtn ) gtn->set_visible (0);
      fprintf( stderr, "ExampleInstrument operation_2() setting visible %d on EVD_GDTGraphicTag[%d]\n",
	       0, 0);
    }
  else if (show_gtag_example == 1)
    {
      gtn = get_graphictag (1);
      if ( gtn ) gtn->set_visible (0);
      fprintf( stderr, "ExampleInstrument operation_2() setting visible %d on EVD_GDTGraphicTag[%d]\n",
	       0, 1);
    }
  else if (show_gtag_example == 2)
    {
      gtn = get_graphictag (2);
      if ( gtn ) gtn->set_visible (0);
      fprintf( stderr, "ExampleInstrument operation_2() setting visible %d on EVD_GDTGraphicTag[%d]\n",
	       0, 2);
    }
  else if (show_gtag_example == 3)
    {
      gtn = get_graphictag (0);
      if ( gtn ) gtn->set_visible (1);
      fprintf( stderr, "ExampleInstrument operation_2() setting visible %d on EVD_GDTGraphicTag[%d]\n",
	       1, 0 );
    }
  else if (show_gtag_example == 4)
    {
      gtn = get_graphictag (1);
      if ( gtn ) gtn->set_visible (1);
      fprintf( stderr, "ExampleInstrument operation_2() setting visible %d on EVD_GDTGraphicTag[%d]\n",
	       1, 1 );
    }
  else if (show_gtag_example == 5)
    {
      gtn = get_graphictag (2);
      if ( gtn ) gtn->set_visible (1);
      fprintf( stderr, "ExampleInstrument operation_2() setting visible %d on EVD_GDTGraphicTag[%d]\n",
	       1, 21 );
    }
  
  show_gtag_example++;
  if ( show_gtag_example > 5 )
    show_gtag_example = 0;
  
  
  //   int nn=0;
  //   int pin0 = 0, pinn = pins.get_num();  
  //   EVD_GDTProperty *intp = NULL;
  //   fprintf( stderr, "ExampleInstrument operation_2() called\n" );
  //   int start = find_property ("GDT_EXA_DOUBLE1");
  //   int end = find_property ("GDT_EXA_DOUBLE3");
  //   for ( nn=start; nn<=end; nn++)
  //     {
  //       intp = get_property (nn);
  //       if (intp)
  // 	{
  // 	  intp->change_property_double ( pin0, (double)nn * 3.145678 );
  // 	  if ( nn == start ) intp->reset_state( PROPERTY_STATE_VALID ); 
  // 	  if ( nn == start+1 ) intp->reset_state( PROPERTY_STATE_EDITABLE ); 
  // 	}
  //       else fprintf( stderr, "ExampleInstrument write to property %d failed\n", nn );
  //     }
  //   set_error_string ( "The property GDT_EXA_DOUBLE1 has an error." );
  //   int enx = find_property ("GDT_EXA_ENUM3");
  //   intp = get_property (enx);
  //   if (intp)
  //     {
  //       // change an enumeration on the fly
  //       EVD_GDTEnumeration *enum4a = intp->get_enumeration();
  //       if (enum4a)
  // 	{
  // 	  enum4a->Zap(); // remove current contents
  // 	  pin0 = sizeof(ExaEnum4aStr)/sizeof(const char*);
  // 	  for ( nn=0; nn<pin0; nn++)
  // 	    enum4a->set_element_int( nn, ExaEnum4aStr[nn], nn ); // insert new strings, values
  // 	}
  //     }
}

void ExampleInstrument::operation_3(const EVD_GDTPinIdArray &pins) 
{
  fprintf( stderr, "ExampleInstrument operation_3() called\n" );
  int pin0 = 0, pinn = pins.get_num(); 
  // put the current time in a property
  time_t the_time = time(NULL);
  tm t;
  struct tm *clock= localtime_r (&the_time, &t);
  char acb[32];
  char *atm = asctime_r( clock, acb );
  
  EVD_GDTProperty *intp = get_property ( "GDT_EXA_INT3" );
  if (intp)
    {
       intp->change_property_int ( pin0,(int)the_time );
    }
  else fprintf( stderr, "ExampleInstrument write to GDT_EXA_INT2 failed\n" );
  
  EVD_GDTProperty *str1 = get_property ( "GDT_EXA_STRING2" );
  if (str1)
    {
      if (atm)
	{
	  int nn = strlen (atm);
	  atm[nn] = '\0';
	  atm[nn-1] = '\0';
	}
      str1->change_property_string ( pin0, atm );
    }
  else fprintf( stderr, "ExampleInstrument write to GDT_EXA_STRING1 failed\n" );
  
  intp = get_property ( "GDT_EXA_DOUBLE1");
  if (intp)
    intp->set_state( PROPERTY_STATE_VALID ); 
  intp = get_property ("GDT_EXA_DOUBLE2");
  if (intp)
    intp->set_state( PROPERTY_STATE_EDITABLE ); 
}

int ExampleInstrument::OnLoad() 
{
  //dont spam the console... fprintf( stderr, "ExampleInstrument::OnLoad() called\n" );
  return true;
}

int ExampleInstrument::OnUnload() 
{
  //dont spam the console... fprintf( stderr, "ExampleInstrument::OnUnload() called\n" );
  return true;
}



// example instrument 1

#define TABLE_ROWS 18
#define TABLE_COLS  5


//simp persistant storage
char e1_bool = 0;
short int e1_short = 0;
int e1_count = 0;
int e1_enum = 0;

int trow = TABLE_ROWS;
int tcol = TABLE_COLS;

ExampleInstrument1::ExampleInstrument1()
  :EVD_GDTInstrument () 
{
}

ExampleInstrument1::~ExampleInstrument1()
{
}

int ExampleInstrument1::IsPinIdValid ( int pinid )  
{ // report if PinId resolves to a usable instrument
  fprintf( stderr, "ExampleInstrument1 IsPinIdValid(%d) called stat=0x%X\n", pinid, get_status() );
  return 1; // return true if valid, 0 if invalid  
}

int ExampleInstrument1::Initialize() 
{   
  int nn = 0, num = 0;
  fprintf( stderr, "ExampleInstrument1::initialize()\n" );

  // properties
  //                                       Name of Property, data type,               unitstr, ed,  tooltip,    propcheck
  insert_property (0, new EVD_GDTProperty ("GDT_BOOLEAN",    GDT_PROPERTY_TYPE_BOOLEAN, NULL, 1, "GDT Boolean", 1 ));
  insert_property (1, new EVD_GDTProperty ("GDT_SHORT",      GDT_PROPERTY_TYPE_SHORT,   NULL, 1, "GDT Short" ));
  insert_property (2, new EVD_GDTProperty ("NUM in ARRAY",   GDT_PROPERTY_TYPE_INT,     NULL, 1, "select the number of array elements" )); 
  insert_property (3, new EVD_GDTProperty ("TableRows",     GDT_PROPERTY_TYPE_INT,     NULL, 1, " number of rows in table" ));
  insert_property (4, new EVD_GDTProperty ("TableCols",     GDT_PROPERTY_TYPE_INT,     NULL, 1, " number of cols in table" ));
  insert_property (5, new EVD_GDTProperty ("INT Array",      GDT_PROPERTY_TYPE_INT,     NULL, 1, "an array of ints" ));
  insert_property (6, new EVD_GDTProperty ("FLOAT array",    GDT_PROPERTY_TYPE_FLOAT,    "V", 1, "an array of float" ));
  insert_property (7, new EVD_GDTProperty ("DOUBLE array",   GDT_PROPERTY_TYPE_DOUBLE,   "A", 1, "an array of Double" ));
  insert_property (8, new EVD_GDTProperty ("GdtTable",       GDT_PROPERTY_TYPE_TABLE,   NULL, 1, "this is a sample of a table"  ));
  insert_property (9, new EVD_GDTProperty ("GDT_EXA_STRING", GDT_PROPERTY_TYPE_STRING,  NULL, 1, "GDT String", 1 ));

  insert_property (10, new EVD_GDTProperty ("multi-enum",     GDT_PROPERTY_TYPE_ENUM,    NULL, 1, "english"));
  insert_property (11, new EVD_GDTProperty ("which-enum",     GDT_PROPERTY_TYPE_ENUM,    NULL, 1, "which enum is in multi-enum", 1 ));
   insert_property (12, new EVD_GDTProperty ("shorty",        GDT_PROPERTY_TYPE_SHORT,   NULL, 1, "another GDT Short" ));

  // links     
  insert_link ( 0, new EVD_GDTLink( "EX1_LINK1", "Example1.xml") );
  insert_link ( 1, new EVD_GDTLink( "EX2_LINK2", "Sample2.xml") );
 

  e1_bool = 0;    // my edit state simulation
  e1_short = 0;
  e1_count = 0;
  trow = TABLE_ROWS;
  tcol = TABLE_COLS;

  EVD_GDTProperty *penum = get_property ("multi-enum");  // create the multiple enumerations
  if (penum)
    {
      // obtain_enumeration() always returns a valid object,
      // it will create the object if the requested named
      // object does not exist.
      EVD_GDTEnumeration *ex3 = penum->obtain_enumeration("english");
      ex3->set_element_int( 0, "one", 0 );
      ex3->set_element_int( 1, "two", 1 );
      ex3->set_element_int( 2, "three", 2 );
 
      EVD_GDTEnumeration *ex4 = penum->obtain_enumeration("spanish");
      ex4->set_element_int( 0, "uno", 0 );
      ex4->set_element_int( 1, "dos", 1 );
      ex4->set_element_int( 2, "tres", 2 );

      EVD_GDTEnumeration *ex5 = penum->obtain_enumeration("french");
      //ex5->set_element_int( 0, "", 0 ); // failure mode for 122182, a single empty enum string
      ex5->set_element_int( 0, "un", 0 );
      ex5->set_element_int( 1, "deux", 1 );
      ex5->set_element_int( 2, "trois", 2 );

      EVD_GDTEnumeration *ex6 = penum->obtain_enumeration("number");
      ex6->set_element_int( 0, "1", 0 );
      ex6->set_element_int( 1, "2", 1 );
      ex6->set_element_int( 2, "3", 2 );
    }
  
  penum = get_property ("which-enum");  // create the multiple enumerations
  if (penum)
    {
      EVD_GDTEnumeration *ex7 = penum->obtain_enumeration("language");
      ex7->set_element_int( 0, "english", 0 );
      ex7->set_element_int( 1, "spanish", 1 );
      ex7->set_element_int( 2, "french",  2 );
      ex7->set_element_int( 3, "numeric", 3 );
      e1_enum = 0;
    }

  penum = get_property ( "GdtTable" ); // fill in a table
  if (penum)
    {
      int row=0, col=0;
      int rows=trow, cols=tcol;
      char str[40];
      for ( row=0; row<rows; row++)
	for ( col=0; col<cols; col++)
	  {
	    sprintf ( str, "initcell [%d][%d]", row, col );
	    penum->change_property_tableall ( 0, str, 0,  row, col );  
	  }

      EVD_GDTEnumeration *exn = penum->obtain_enumeration("0"); // 0
      exn->set_element_int( 0, "enum0_0", 0 );
      exn->set_element_int( 1, "enum0_1", 1 );
      exn->set_element_int( 2, "enum0_2", 2 );
         
      exn = penum->obtain_enumeration("1");  
      exn->set_element_int( 0, "enum1_0", 0 );
      exn->set_element_int( 1, "enum1_1", 1 );
      exn->set_element_int( 2, "enum1_2", 2 );
      exn->set_element_int( 3, "enum1_3", 3 );
      exn->set_element_int( 4, "enum1_4", 4 );
      
      exn = penum->obtain_enumeration("2");  
      exn->set_element_int( 0, "enum2_0", 0 );
      exn->set_element_int( 1, "enum2_1", 1 );
      exn->set_element_int( 2, "enum2_2", 2 );
      exn->set_element_int( 3, "enum2_3", 3 );
      exn->set_element_int( 4, "enum2_4", 4 );
      
      exn = penum->obtain_enumeration("3");  
      exn->set_element_int( 0, "enum3_0", 0 );
      exn->set_element_int( 1, "enum3_1", 1 );
      
      exn = penum->obtain_enumeration("fore");  
      exn->set_element_int( 0, "enum4_0", 0 );
      exn->set_element_int( 1, "enum4_1", 1 );
      exn->set_element_int( 2, "enum4_2", 2 );
      exn->set_element_int( 3, "enum4_3", 3 );
      
      exn = penum->obtain_enumeration("5");  
      exn->set_element_int( 0, "enum5_0", 0 );
      exn->set_element_int( 1, "enum5_1", 1 );
      exn->set_element_int( 2, "enum5_2", 2 );
      exn->set_element_int( 3, "enum5_3", 3 );

      exn = penum->obtain_enumeration("6");  
      exn->set_element_int( 0, "enum6_0", 0 );
      exn->set_element_int( 1, "enum6_1", 1 );
      exn->set_element_int( 2, "enum6_2", 2 );
      exn->set_element_int( 3, "enum6_3", 3 );
      exn->set_element_int( 4, "enum6_4", 4 );
      exn->set_element_int( 5, "enum6_5", 5 );
      exn->set_element_int( 6, "enum666", 6 );

      exn = penum->obtain_enumeration("7");  
      exn->set_element_int( 0, "enum7_0", 0 );
      exn->set_element_int( 1, "enum7_1", 1 );
      exn->set_element_int( 2, "enum7_2", 2 );
      exn->set_element_int( 3, "enum7_3", 3 );
      exn->set_element_int( 4, "enum7_4", 4 );
      exn->set_element_int( 5, "enum7_5", 5 );
      exn->set_element_int( 6, "enum7_6", 6 );
      exn->set_element_int( 7, "enum7_7", 7 );
      exn->set_element_int( 8, "enum7_8", 8 );
      exn->set_element_int( 9, "enum7_9", 9 );

      exn = penum->obtain_enumeration("8");  
      exn->set_element_int( 0, "enum8_0", 0 );
      exn->set_element_int( 1, "enum8_1", 1 );
      exn->set_element_int( 2, "enum8_2", 2 );
      exn->set_element_int( 3, "enum8_3", 3 );

      exn = penum->obtain_enumeration("9er");  
      exn->set_element_int( 0, "enum9_0", 0 );
      exn->set_element_int( 1, "enum9_1", 1 );
      exn->set_element_int( 2, "enum9_2", 2 );

      exn = penum->obtain_enumeration("10");  
      exn->set_element_int( 0, "enum10_0", 0 );
      exn->set_element_int( 1, "enum10_1", 1 );
      exn->set_element_int( 2, "enum10_2", 2 );
      exn->set_element_int( 3, "enum10_3", 3 );

      exn = penum->obtain_enumeration("11");  
      exn->set_element_int( 0, "enum11_0", 0 );
      exn->set_element_int( 1, "enum11_1", 1 );
      exn->set_element_int( 2, "enum11_2", 2 );

      exn = penum->obtain_enumeration("12");  
      exn->set_element_int( 0, "enum12_0", 0 );
      exn->set_element_int( 1, "enum12_1", 1 );
      exn->set_element_int( 2, "enum12_2", 2 );
      exn->set_element_int( 3, "enum12_3", 3 );
      
      exn = penum->obtain_enumeration("13");  
      exn->set_element_int( 0, "enum13_0", 0 );
      exn->set_element_int( 1, "enum13_1", 1 );

      exn = penum->obtain_enumeration("14");  
      exn->set_element_int( 0, "enum14_0", 0 );
      exn->set_element_int( 1, "enum14_1", 1 );
      exn->set_element_int( 2, "enum14_2", 2 );
    }
  
  return 1;
}

int ExampleInstrument1::ApplyProperties(const EVD_GDTPinIdArray &) 
{ // Properties have been updated with new data, do required actions

  fprintf( stderr, "\nExampleInstrument1 ApplyProperties() called stat=0x%X\n", get_status());
  int pn = 0; 

  // collect applied values and send into the driver/edit state simulator

  EVD_GDTProperty *nump = get_property ( "GDT_BOOLEAN" );
  if (nump && nump->has_new_values(ALL_GDT_PINIDS) )
    e1_bool = nump->get_property_boolean (pn);
  
  nump = get_property ( "GDT_SHORT" );
  if (nump && nump->has_new_values(ALL_GDT_PINIDS))
    e1_short = nump->get_property_short(pn);
  
  nump = get_property ( "NUM in ARRAY" );
  if (nump && nump->has_new_values(ALL_GDT_PINIDS))
    e1_count = nump->get_property_int(pn);

  nump = get_property ( "TableRows" );
  if ( nump && nump->has_new_values(ALL_GDT_PINIDS))
    trow = nump->get_property_int(pn);

  nump = get_property ( "TableCols" );
  if (nump && nump->has_new_values(ALL_GDT_PINIDS))
    tcol = nump->get_property_int(pn);

  nump = get_property ( "which-enum" );
  if (nump && nump->has_new_values(ALL_GDT_PINIDS))
    {
      const EVD_GDTEnumeration *en1 = nump->read_enumeration();
      if (en1) // find out which enum is set
	e1_enum = en1->element_to_index ( nump->get_property_enum (0) ); 
      
      fprintf( stderr, "ExampleInstrument1 ApplyProperties which-enum = %d %s\n", 
	       e1_enum, nump->get_property_enum (0)?nump->get_property_enum (0) : "NULL" );
    }
  nump = get_property ( "multi-enum" );
  if (nump && nump->has_new_values(ALL_GDT_PINIDS))
    {
      fprintf( stderr, "ExampleInstrument1 ApplyProperties multi-enum = %s\n", 
	       nump->get_property_enum (0) ? nump->get_property_enum (0) : "NULL" );
    }  

  return 0;
}


int ExampleInstrument1::PropertyCheck(const EVD_GDTPinIdArray &pins ) 
{
  int propnum = 0, props = num_properties(); 
  int pi = 0, pinn = pins.get_num(); 
  const char *xname = NULL;
  GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
  const EVD_GDTProperty *propx = NULL;
  EVD_GDTProperty  *propn = NULL; 
  const EVD_GDTPinId *pinx = NULL;
  const EVD_GDTPropertyData *datax = NULL;
    
 
  // dump(pins); // report state of the properties

  int target_pin_index = get_property_check_index();  // look for the pin in the set passed in
  fprintf( stderr, "ExampleInstrument1::PropertyCheck() called, target index = %d, %d pins, stat=0x%X\n",
	   target_pin_index, pinn, get_status()); 
  
  for (  propnum = 0;  propnum<props;  propnum++ ) // iterate thru properties 
    {
      propx = read_property (propnum ); // get property
      if ( propx )
	{
	  if ( propx->has_checked_values() )  
	    fprintf( stderr, "ExampleInstrument1::PropertyCheck() ALLPINS, property[%d] %s has checked values\n", 
		     propnum, propx->get_name() ); 
	}
    }
  
  for (pi=0; pi< pinn; pi++)
    {
      for ( propnum = 0; propnum<props; propnum++ ) // iterate thru properties 
	{
	  propx = get_property ( propnum );
	  if (propx)
	    {
	      if ( propx->has_checked_values(pi) )  
		fprintf( stderr, "ExampleInstrument1::PropertyCheck() pin[%d], property[%d] %s has checked values\n",
			 pi, propnum, propx->get_name() ); 	      
	    }
	}
    }

  for ( propnum = 0; propnum<props; propnum++ ) // iterate thru properties 
    {
      propx = read_property (propnum); // get property
      if ( propx )  // this is the property that triggered the Property Check 
	{           // (there should should only be one property with this set) 
	  
	  if ( propx->has_checked_values() )  // on this pinindex  
	    {    
	      
	      //
	      // Property Rule check simulation 
	      //
	      
	      if (propnum == 0) // it was our bool, change the property value next door
		{
		  // get current value from teh checked property....
		  e1_bool = propx->get_property_boolean(target_pin_index);  // get value from pinindex
		  
		  // fetch a writable property next door...
		  propn = get_property (1);  
		  if (propn)
		    {
		      e1_short = propn->get_property_short(target_pin_index); // what is its current value?
		      // fprintf( stderr, "ExampleInstrument1 PropertyCheck property[1] = 0x%X = %d\n", 
		      //    propn, e1_short );
		      
		      if ( e1_bool && e1_short > 666 ) // change the value based on the state of bool
			e1_short = 666;
		      else
			e1_short = 999; // save in persistant store, for next GetProperties()
		      
		      propn->change_property_short(target_pin_index, e1_short); // get value from "edit state"
		      propn->change_property_applied(target_pin_index, 1); // Value has changed, set Apply Status for gui
		    }
		}
	      else if ( propnum == find_property ( "which-enum" )) 
		{
		  const EVD_GDTEnumeration *en1 = propx->read_enumeration(); 
		  if (en1)  // find out which enum (i.e. by the string) is set
		    e1_enum = en1->element_to_index ( propx->get_property_enum(target_pin_index) );
		  
		  fprintf( stderr, "ExampleInstrument1 PropertyCheck property which-enum set to [%d] %s\n", 
			   e1_enum, propx->get_property_enum(target_pin_index) ? propx->get_property_enum(target_pin_index) : "NULL" );
		  
		  // now switch the enum in "multi-enum" and apply
		  propn = get_property ("multi-enum");  
		  if (propn)
		    {
		      const char *estr = NULL;
		      const EVD_GDTEnumeration *ee1 = propn->read_enumeration(e1_enum);
		      if ( ee1 )
			estr = ee1->get_element_name(0); // get 0th string in enum
		      
		      propn->change_pin_enumeration (target_pin_index, e1_enum);
		      propn->change_property_enum (target_pin_index, estr);
		      propn->change_property_applied(target_pin_index, 1);
		      
		      fprintf( stderr,
			       "ExampleInstrument1 PropertyCheck pin index %d sets multi-enum to enum %d, str %s \n", 
			       target_pin_index, e1_enum, estr?estr : "NULL" );
		    }
		}
	    }
	}
    }
  return 0;
}

int ExampleInstrument1::GetProperties(const EVD_GDTPinIdArray &pins ) // capture the current state of the instrument
{
  fprintf( stderr, "\nExampleInstrument1::GetProperties() called stat=0x%X\n",  get_status() ); 

  int pn=0;
  EVD_GDTProperty *nump = NULL;
    
  nump = get_property ( "GDT_BOOLEAN" );
  if (nump)
    nump->change_property_boolean (pn, e1_bool);
  
  nump = get_property ("GDT_SHORT" );
  if (nump)
    {
      if (e1_short > 777 ) nump->set_valid(0); // user must change to make it usable
      else nump->set_valid(1);
      nump->change_property_short(pn,e1_short);
    }

  nump = get_property ("NUM in ARRAY" );
  if (nump)
    nump->change_property_int(pn,e1_count);
 
  nump = get_property ( "TableRows" );
  if (nump )
    nump->change_property_int( pn, trow );

  nump = get_property ( "TableCols" );
  if (nump )
    nump->change_property_int(pn, tcol);

  nump = get_property ( "which-enum" );
  if ( nump )
    {
      if ( nump->get_enumeration()->get_element_name(e1_enum) ) 
	nump->change_property_enum(pn, nump->get_enumeration()->get_element_name(e1_enum)); 
    }

  nump = get_property ( "multi-enum" );
  if ( nump )
    {
      if (nump->get_enumeration(e1_enum))
	if (nump->get_enumeration(e1_enum)->get_element_name(0)) 
	  nump->change_property_enum ( pn /* pin index */, nump->get_enumeration(e1_enum)->get_element_name(0) );
    }
  
  int rand_res;
  EVD_GDTProperty *a1 = get_property ( "INT Array" );
  EVD_GDTProperty *a2 = get_property ( "FLOAT array" );
  EVD_GDTProperty *a3 = get_property ( "DOUBLE array" ); 
  if ( a1 && a2 && a3 )
    {
      int nn = 0; 
      for ( nn=0; nn<e1_count; nn++ )
	{
          LTXC::Cosmos::random_r(&rand_res);
	  if ( a1->change_property_int ( pn, (rand_res % 512), nn ) > 0 ) 
	    fprintf( stderr, "ExampleInstrument1 a1->change_property_int(%d,???,%d) failed\n", pn, nn );
          LTXC::Cosmos::random_r(&rand_res);
	  if ( a2->change_property_float ( pn, (rand_res * 1e2), nn ) > 0 )  
	    fprintf( stderr, "ExampleInstrument1 a2->change_property_float(%d,???,%d) failed\n", pn, nn );
          LTXC::Cosmos::random_r(&rand_res);
	  if ( a3->change_property_double ( pn, (rand_res / 3.14567), nn ) > 0 )  
	    fprintf( stderr, "ExampleInstrument1 a3->change_property_double(%d,???,%d) failed\n", pn, nn );
	}
    }
  
  nump = get_property ( "GdtTable" ); // fill in a table
  if (nump)
    {
      int row=0, col=0;
      int rows=trow, cols=tcol;
      char str[40];
      GdtTableCell gtc;

      for ( row=0; row<rows; row++)
	for ( col=0; col<cols; col++)
	  {
	    sprintf ( str, "cell [%d][%d]", row, col );
	    nump->change_property_tablestr (pn, str, row, col );  
	    
	    if (row == 0 ) // header 
	      nump->change_property_tableattr (pn, GDT_TCELL_HEADER, row, col ); 
	    else if ( row > 0 && row < 8 ) // do fg/bg combos
	      {
		gtc.Zap();
		gtc.SetForeground ( row-1 );
		gtc.SetBackground ( col );
		nump->change_property_tableattr (pn, gtc.GetBits(), row, col ); 
	      }
	    else if ( row == 8 ) // GDT_TCELL_READONLY
	      nump->change_property_tableattr (pn, GDT_TCELL_READONLY, row, col ); 
	    else if ( row == 9 ) // GDT_TCELL_EMPTY
	      nump->change_property_tableattr (pn, GDT_TCELL_EMPTY, row, col ); 
	    else if ( row == 10 ) // GDT_TCELL_ISVALUE
	      nump->change_property_tableattr (pn, GDT_TCELL_ISVALUE, row, col ); 
	    else // do enums
	      {
		gtc.Zap();
		gtc.SetEnumIndex ( row-11 );
		nump->change_property_tableattr (pn, gtc.GetBits(), row, col ); 
	      }
	  }
    }

  dump(pins); // report state of the properties

  return 0;
}



int ExampleInstrument1::DoOperation( int which, const EVD_GDTPinIdArray & )  // perform requested operation
{
  fprintf( stderr, "ExampleInstrument1::DoOperation (%d) called stat=0x%X\n", 
	   which, get_status() );  
  switch ( which )
    {
      // no operations
    default:
      break;
    }
  return 0;
} 

void ExampleInstrument1::dump(const EVD_GDTPinIdArray &pins) 
{
  int pr = 0, props = num_properties(); 
  int pi = 0, pinn = pins.get_num(); 
  const char *xname = NULL;
  GDT_PROPERTY_TYPE xtype = GDT_PROPERTY_TYPE_NULL; 
  const EVD_GDTProperty *propx = NULL; 
  const EVD_GDTPinId *pinx = NULL;
  const EVD_GDTPropertyData *datax = NULL;
  
  fprintf( stderr, "ExampleInstrument1() dump  stat=0x%X\n", get_status() );
  for ( pr = 0; pr<props; pr++ ) // iterate thru properties 
    {
      propx = read_property (pr); // get property
      if ( propx )
	{
	  xname = propx->get_name();  // get name 
	  xtype = propx->get_type();   // data type
	  for ( pi = 0; pi<pinn; pi++ ) // iterate thru pin-property data 
	    {
	      pinx = pins.get_pin(pi);
	      datax = read_property_data ( pr, pi );
	      if ( pi == 0)
		{
		  fprintf ( stderr, "[%2d] ", pr );
		  fprintf ( stderr, "%20s ", xname?xname:"Unknown" );
		  fprintf ( stderr, "%20s ", GDTPropertyTypeName(xtype) );
		  fprintf ( stderr, "%s,", propx->get_state() & PROPERTY_STATE_EDITABLE?"EDT" :"NET" );
		  fprintf ( stderr, "%s,", propx->get_state() & PROPERTY_STATE_VALID?"VAL" :"NVL" );
		  fprintf ( stderr, "%s,", propx->get_state() & PROPERTY_STATE_CHECKED?"CHK" :"NCK" );
		  fprintf ( stderr, "%s,", propx->get_status() & PROPERTY_DIRTY_APPLY ? "APL":"NAP" );
		  fprintf ( stderr, "%s,", propx->get_status() & PROPERTY_DIRTY_GET ? "GET":"NGT" );
		  fprintf ( stderr, "%s ", propx->get_status() & PROPERTY_DIRTY_CHECK  ? "DCK":"NDC" );
 		}
	      else fprintf ( stderr, "%53s ", " " );

	      fprintf ( stderr, "[%2d]  ", pi );
	      if (pinx)
		fprintf ( stderr, "%12s:%d:%d:%d ", 
			  pinx->get_name()?pinx->get_name():"?pin",
			  pinx->get_pgid(), pinx->get_site(), pinx->get_resource() );
	      else fprintf ( stderr, "pin%d ", pi );
	      if (datax)
		{
		  fprintf ( stderr, "%12s ", propx->get_any_string (pi)?propx->get_any_string (pi) : "NULL"  );
		  fprintf ( stderr, "%6s ", datax->get_status() != PROPERTY_DIRTY_NONE ? "DIRTY" : " --- " );
		  fprintf ( stderr, "%s", propx->get_property_applied(pi)==0 ? "NAP":"APl" );
		  fprintf ( stderr, " enum(%d)", propx->get_pin_enumeration(pi) );
		}
	      else fprintf ( stderr, "%12s ", "NULL " );
	      fprintf ( stderr, "\n" );


	      if( xtype == GDT_PROPERTY_TYPE_TABLE && datax ) // do additional table reporting
		{
		  int row=0, col=0;
		  if ( pinx )
		    fprintf ( stderr, "\t\t%s Table %dx%d\n", 
			      pinx->get_name()?pinx->get_name():"?pin", datax->num_table_rows(), datax->num_table_cols() );
		  else
		    fprintf ( stderr, "\t\tUNKNOWN Table %dx%d\n", datax->num_table_rows(), datax->num_table_cols() );

		  for ( row=0; row<datax->num_table_rows(); row++ )
		    {
		      fprintf ( stderr, "\t\trow[%d] = ", row );
		      for ( col=0; col<datax->num_table_cols(); col++ )
			{
			  fprintf ( stderr, "%s(%04X=f%d,b%d,e%d)\t",
				    datax->get_tablestr(row, col)?datax->get_tablestr(row, col):"NULL",
				    datax->get_tableattr(row, col),
				    datax->GetCell(row, col)?datax->GetCell(row, col)->GetForeground() : -1,
				    datax->GetCell(row, col)?datax->GetCell(row, col)->GetBackground() : -1,
				    datax->GetCell(row, col)?datax->GetCell(row, col)->GetEnumIndex() : -1 );
			}
		      fprintf ( stderr, "\n" );
		    }
		}
	      
	    }

	  if( xtype == GDT_PROPERTY_TYPE_ENUM || xtype == GDT_PROPERTY_TYPE_TABLE ) // do additional reporting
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

