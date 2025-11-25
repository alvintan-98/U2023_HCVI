// Program Resource objects  
// started 5-26-91 VG
// The purpose of these objects is to better handle global program
// resources so that the can be handled more consistantly and elegantly.
// If there are similarities in these objects to expressions, that is intentional,
// at least I think it is. The current working theory is that these objects will
// make our programs more portable when we deceide that Open Dialog is a little too
// old for us, and we are forced to move to a younger, more agile UIMS.
//
// ...We'll see if this works.
//
//  ***** DO NOT EDIT WITHOUT REVIEW FROM enVision UI DEPT. ( Yeah, right. ) ******
//

#ifndef _program_resource_object_hxx_
#define _program_resource_object_hxx_

#ifndef _stdio_h
#include <stdio.h>
#endif

#ifndef _stdlib_h
#include <stdlib.h>
#endif

#ifndef _string_h
#include <string.h>
#endif

#ifndef _XLIB_H_
#include  <X11/Xlib.h>
#endif

#ifndef _XUTIL_H_
#include  <X11/Xutil.h>
#endif

#ifndef DO_SAUILIB
#ifndef PRIMITIVES_H
#include <primitives.h> 
#endif // PRIMITIVES_H         
#ifndef TR_ERROR_HANDLER_H
#include  <tr_error_handler.h>
#endif // TR_ERROR_HANDLER_H
#else
#ifndef sighandler_t
#define sighandler_t SIG_PF
#endif // sighandler_t
#endif // DO_SAUILIB


#define PRO_BASE_CLASS     100100
#define PRO_INT_CLASS      PRO_BASE_CLASS + 1
#define PRO_DOUBLE_CLASS   PRO_BASE_CLASS + 2
#define PRO_STRING_CLASS   PRO_BASE_CLASS + 3
#define PRO_COLOR_CLASS    PRO_BASE_CLASS + 4
#define PRO_FONT_CLASS     PRO_BASE_CLASS + 5
#define PRO_BITMAP_CLASS   PRO_BASE_CLASS + 6
#define PRO_UNUSED2_CLASS  PRO_BASE_CLASS + 7
#define PRO_UNUSED3_CLASS  PRO_BASE_CLASS + 8
#define PRO_UNUSED4_CLASS  PRO_BASE_CLASS + 9
               
#define PRO_FONT_POINT_8  0
#define PRO_FONT_POINT_10 1
#define PRO_FONT_POINT_12 2
#define PRO_FONT_POINT_14 3
#define PRO_FONT_POINT_18 4
#define PRO_FONT_POINT_24 5
#define PRO_FONT_WEIGHT_NORMAL 0
#define PRO_FONT_WEIGHT_BOLD   1
#define PRO_FONT_ANGLE_NORMAL  0
#define PRO_FONT_ANGLE_ITALIC  1
#define PRO_FONT_ANGLE_OBLIQUE 2

#define PRO_XDEF_DYNAMIC 0
#define PRO_XDEF_STARTUP 1
#define PRO_XDEF_X       2 
#define PRO_XDEF_APP     3
#define PRO_XDEF_FYI     4

class base_program_resource_object // mother of all objects...
{
   private :

	int program_resource_type;   // the type of the resource object
	char *xdefault_string;       // its xdefault search string
	char *default_value;         // string for default resource value
	char *current_value;         // string for current resource value
        int  ok_to_update_app;       // is it ok to update application ?
        int  value_delta;            // is current value == default value 6-8-92 VG
        int  change_status;          // when does the changed xdef take place 6-15-92 VG

   protected :

        void (*app_update)();        // function pointer for application update
                                     //   when resource changes
   public :

	void SetType ( int resource_type );      // handle resource type
	int  GetType ();
	void SetXdefaultString ( const char *string ); // string to search for
	char *GetXdefaultString ();              // in xrdb.
	void SetDefaultValue( const char *string );    // handle initial ( and Default ) value
	char *GetDefaultValue ();
	int  SetCurrentValue( const char *string );    // handle current value
	char *GetCurrentValue ();
	char *ProcessXdefaults( Display *dP, const char* program_name );  // check X resource database
	int  RestoreDefaultValue ();             // go back to initial value
        void assign_app_update ( void (*app_function)() );
        void set_enable_app_update ( int ok_to_update ) { ok_to_update_app = ok_to_update; }
        int  get_enable_app_update () { return (ok_to_update_app); }
        virtual int UpdateData();                // update data in derived class
	void set_value_delta ( int value ); // 6-8-92 VG
	int  get_value_delta ();            // 6-8-92 VG
	void change_xrdb_state ( char *prog_name );  // 6-8-92 VG
	void set_change_status ( int value ); // 6-15-92 VG
	int  get_change_status ();            // 6-15-92 VG

	base_program_resource_object
	(
	  int resource_type,     // set resource type ?
	  const char *XdefaultString,  // set xdefault resource match string
	  const char *DefaultString,   // otherwise default value
	  const char *CurrentString    // the objects current value.
	);

	virtual ~base_program_resource_object()    // destructor, free allocated memory
         { 
  	    if ( xdefault_string ) free (xdefault_string );
	    if ( default_value )   free (default_value);
	    if ( current_value )   free (current_value);
         }
};

class int_resource : public base_program_resource_object
{
   private :

	int actual_value;  // data for int class.

   public :

        int_resource ( int resource_type, // set resource type ?
	  const char *XdefaultString,  // set xdefault resource match string
	  const char *DefaultString,   // otherwise default value
	  const char *CurrentString    // the objects current value.
         ) : base_program_resource_object ( resource_type, XdefaultString,
                DefaultString, CurrentString  )
         {  
           SetType ( PRO_INT_CLASS );
           actual_value = 0;
         }

      ~int_resource( void ) {};

	int GetValue();                      // returns current int value
	void SetValue ( int current_value ); // jam in value, backfill string
        int UpdateData();                    // update data in derived class
};

class double_resource : public base_program_resource_object
{
   private :

	double actual_value;

   public :

        double_resource ( int resource_type, // set resource type ?
	  const char *XdefaultString,  // set xdefault resource match string
	  const char *DefaultString,   // otherwise default value
	  const char *CurrentString    // the objects current value.
         ) : base_program_resource_object ( resource_type, XdefaultString,
                    DefaultString, CurrentString  )
         {  
           SetType ( PRO_DOUBLE_CLASS );
           actual_value = 0.0;
         }

      ~double_resource( void ) {};

	double GetValue(); // returns current double value
        int  UpdateData();      // update data in derived class
};

class string_resource : public base_program_resource_object
{
   private :

	char* actual_value;

   public :

        string_resource ( int resource_type, // set resource type ?
	  char *XdefaultString,  // set xdefault resource match string
	  char *DefaultString,   // otherwise default value
	  char *CurrentString    // the objects current value.
         ) : base_program_resource_object ( resource_type, XdefaultString,
               DefaultString, CurrentString  )
         {  
           SetType ( PRO_STRING_CLASS );
           actual_value = NULL;
         }

      ~string_resource( void ) {};

	char* GetValue(); // returns current char* value
        int  UpdateData();      // update data in derived class
};

class color_resource : public base_program_resource_object
{
   private :

	signed int actual_color;    // global colormap index, suitable for entry in XSetForeground call.
        int Gcm_index;        // where it lives when inside a Gcm object
	int black_white_mode; // are we initialized in mono mode ?
        Colormap cmap;        // colormap reference
        Display *dp;          // display reference

   public : 

       color_resource ( int resource_type, // set resource type ?
	  const char *XdefaultString,  // set xdefault resource match string
	  const char *DefaultString,   // otherwise default value
	  const char *CurrentString    // the objects current value.
          ); 

        ~color_resource ()
        {    
           release_color();  // deallocs x color from cmap.
        }

	signed int GetValue();                                   // returns current int value
        int  UpdateData();                                 // update data in derived class
	int  initialize ( Display *display, Colormap colormap, int mono_preference );   // additional initialization
        void release_color();                              // deallocs x color from cmap.
        void SetGcmIndex( int value );
};

class font_resource : public base_program_resource_object
{
   private :

        Display *dp;
	XFontStruct* actual_font;  // font actual value 
        int Gcm_index;     // where it lives when inside a Gcm object
	int font_height;   // how tall this font is
	int font_decent;   // how far below the line is goes
	int total_height;  // how tall totally...

   public :

       font_resource ( int resource_type, // set resource type ?
	  const char *XdefaultString,  // set xdefault resource match string
	  const char *DefaultString,   // otherwise default value
	  const char *CurrentString    // the objects current value.
          ); 

        ~font_resource()            // destructor
        {
	   release_font();
        }

        XFontStruct* GetFont(); 
	int GetFontHeight(); 
	int GetFontDecent();
	int GetTotalHeight(); 
	int initialize ( Display *display );  // additional initialization
        void release_font();                   // deallocs x font
        int  UpdateData();                     // update data in derived class
        void SetGcmIndex( int value );
        int  GetGcmIndex();
};

class bitmap_resource : public base_program_resource_object
{
   private :

        Pixmap actual_bitmap;       // the actual bitmap data
        unsigned int actual_width;  // size, when created
        unsigned int actual_height;
        int Gcm_index;              // where it lives when inside a Gcm object
        Display *dp;                // display reference
        Window wn;                  // a window ID for creation

   public : 

       bitmap_resource ( int resource_type, // set resource type ?
	        char *XdefaultString,  // set xdefault resource match string
	        char *DefaultString,   // otherwise default value
	        char *CurrentString    // the objects current value.
          ); 

        ~bitmap_resource ()
        {    
           release_bitmap();  // deallocs x color from cmap.
        }

        Pixmap GetValue();
	int  UpdateData();                     // update data in derived class
        void release_bitmap();     
        int width();
        int height();
};


#endif
