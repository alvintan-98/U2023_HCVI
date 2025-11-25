////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author:      Mylene Marquez (MEM)
// Module:      XrdbInterface.cxx
// Created:     7 26, 2002
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//     a capital letter
//   * Member variables begin with m_
//   * Local variables begin with a lowercase letter
//   * Constants are all-caps
//
//    2) Function names
//   * Global functions and public member functions begin with a capital
//     letter
//   * module-local functions and private and protected member functions
//         begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//     code or complete code block below them
//   * Floating comments (no-contiguous code) apply generally to more
//     than the first commented code section below them
//   * Extended comments (blank // comment lines before and after) apply
//     to entire routine or line groups until next extended comment
//
// This file contains the code necessary to support envision preferences.
///////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ***********************************************
// X Includes


#ifndef XRDB_INTERFACE_HXX
#include <XrdbInterface.hxx>
#endif

#include <strings.h>
#include <spreadsheet.hxx>
#include <ctype.h>

// CONSTANT DECLARATION *******************************************************

// MODULE DATA STRUCTURES DECLARATIONS ****************************************

// GLOBAL DECLARATIONS ********************************************************
Boolean XrdbInterface::bInitialized = False;


static RESOURCE_MAP defaultList[] = {
    // display resource defaultValue
    { xrdb_RTYPE_PIXEL,"", "default.colorname.0", "#000000"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.1", "#000080"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.2", "#0000FF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.3", "#003300"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.4", "#003366"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.5", "#0066CC"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.6", "#008000"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.7", "#008080"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.8", "#00CCFF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.9", "#00FF00"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.10", "#00FFFF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.11", "#333300"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.12", "#333333"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.13", "#333399"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.14", "#3366FF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.15", "#339966"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.16", "#33CCCC"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.17", "#546288"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.18", "#660066"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.19", "#666699"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.20", "#70A56C"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.21", "#75E524"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.22", "#76A79F"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.23", "#7E8BA9"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.24", "#800000"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.25", "#800080"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.26", "#808000"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.27", "#808080"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.28", "#909071"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.29", "#969696"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.30", "#993300"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.31", "#993366"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.32", "#999999"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.33", "#9999FF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.34", "#99CC00"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.35", "#99CCFF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.36", "#1E90FF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.37", "#A5C596"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.38", "#B76669"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.39", "#BBAE76"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.40", "#C0C0C0"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.41", "#CC99FF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.42", "#CCCCCC"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.43", "#CCCCFF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.44", "#CCFFCC"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.45", "#CCFFFF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.46", "#D1B587"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.47", "#DFBB00"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.48", "#E5E5E5"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.49", "#E6BFA9"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.50", "#E8DF96"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.51", "#F3F386"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.52", "#FF0000"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.53", "#FF00FF"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.54", "#FF6600"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.55", "#FF8080"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.56", "#FF9900"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.57", "#FF99CC"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.58", "#FFCC00"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.59", "#FFCC99"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.60", "#FFFF00"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.61", "#FFFF99"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.62", "#FFFFCC"},
    { xrdb_RTYPE_PIXEL,"", "default.colorname.63", "#FFFFFF"},
};

// PROTOTYPES *****************************************************************

inline int   max( int a, int b ) { return (a>b)? a:b; }


XFontStruct *NameToFont ( Widget parent, char *name )
{
    return XLoadQueryFont(XtDisplay(parent), name );
}


Pixel NameToPixel (Widget parent, const char *name )
{
    XColor colorDef, exact;
    XAllocNamedColor( XtDisplay(parent),
                      DefaultColormapOfScreen(XtScreen(parent)),
                      name,
                      &colorDef,
                      &exact);
    return colorDef.pixel;
}


/*
 * FUNCTION:    XrdbValueBlob
 * PURPOSE:     Base constructor
 */
XrdbValueBlob::XrdbValueBlob( xrdb_RESOURCE_TYPE resource_type ) :
m_Object(NULL), m_ResourceType(resource_type)
{
}

/*
 * FUNCTION:    XrdbValuePixel
 * PURPOSE:     Constructor - given a pixel name, store the resolved pixel value
 *
 * NOTE:        We own the pixel pointer now and are responsible for disposing.
 */
XrdbValuePixel::XrdbValuePixel( Widget parent, const char *colorString ):
XrdbValueBlob(xrdb_RTYPE_PIXEL)
{
    Pixel *p = new Pixel;
    *p = NameToPixel( parent, colorString);
    m_Object = (void*)p;
}

/*
 * FUNCTION:    XrdbValuePixel
 * PURPOSE:     Constructor - given a pixel, store a copy of the pixel
 */
XrdbValuePixel::XrdbValuePixel( Pixel orig ):
XrdbValueBlob(xrdb_RTYPE_PIXEL)
{
    Pixel *p = new Pixel;
    *p =  orig;
    m_Object = (void*)p;
}

/*
 * FUNCTION:    nativeDelete
 * PURPOSE:     Delete the native data that has been allocated.
 */
void XrdbValuePixel::nativeDelete()
{
    if (m_Object != NULL) {
      //  delete m_Object;   @bug LEAK ALERT, find another solution...
        m_Object = NULL;
    }
}

/*
 * FUNCTION:    XrdbValueFont
 * PURPOSE:     Constructor - given a font name, store the resolved font value
 *
 * NOTE:        No memory was allocated for the font struct so don't worry about
 *              disposing of it.
 */
XrdbValueFont::XrdbValueFont( Widget parent, const char *font_string ):
XrdbValueBlob(xrdb_RTYPE_FONT)
{
    XFontStruct *f = NameToFont(parent, (char*)font_string);
    m_Object = (void*)f;
    font_name = SHStrDup(font_string);
}

/*
 * FUNCTION:    XrdbValueFont
 * PURPOSE:     Constructor - given a Font, store a copy of the Font
 *
 * NOTE:        No memory was allocated for the font struct so don't worry about
 *              disposing of it.
 */
XrdbValueFont::XrdbValueFont( XrdbValueFont* orig ):
XrdbValueBlob(xrdb_RTYPE_FONT)
{
    m_Object = orig->GetValue();
    font_name = SHStrDup(orig->GetFontName());
}

/*
 * FUNCTION:    nativeDelete
 * PURPOSE:     Delete the native data that has been allocated.
 */
void XrdbValueFont::nativeDelete()
{
    // m_Object is not allocated, so don't delete it!
    if (font_name != NULL) {
        delete [] font_name;
        font_name = NULL;
    }
}

/*
 * FUNCTION:    resolve_value
 * PURPOSE:     Convenience function to create the appropriate value blob from
 *              the provided resource type and value string
 */
XrdbValueBlob * resolve_value( xrdb_RESOURCE_TYPE type, XrdbValueBlob *value )
{
    XrdbValueBlob *object = NULL;
    if (value != NULL) {
        switch(type) {
            case xrdb_RTYPE_REFERENCE:
                break;
            case xrdb_RTYPE_PIXEL:
                object = new XrdbValuePixel( *(Pixel*)value->GetValue() );
                break;
            case xrdb_RTYPE_INT:
                break;
            case xrdb_RTYPE_STRING:
                break;
            case xrdb_RTYPE_FONT:
                object = new XrdbValueFont( (XrdbValueFont*)value );
                break;
        }
    }
    return object;
}


/*
 * FUNCTION:    resolve_value_string
 * PURPOSE:     Convenience function to create the appropriate value blob from
 *              the provided resource type and value string
 */
XrdbValueBlob * resolve_value_string( Widget parent, xrdb_RESOURCE_TYPE type,
                                      const char *value )
{
    XrdbValueBlob *object = NULL;

    switch(type) {
        case xrdb_RTYPE_REFERENCE:
            break;
        case xrdb_RTYPE_PIXEL:
            {
                object = new XrdbValuePixel(parent, value );
            }
            break;
        case xrdb_RTYPE_INT:
            break;
        case xrdb_RTYPE_STRING:
            break;
        case xrdb_RTYPE_FONT:
            {
                object = new XrdbValueFont( parent, value );
            }
            break;
    }
    return object;
}

/*
 * FUNCTION:    XrdbResource
 * PURPOSE:     Constructor  - Given another resource, copy it all
 */
XrdbResource::XrdbResource( XrdbResource& orig )  :
    m_ResolvedValue(NULL),
    m_DisplayString(NULL),
    m_ResourceString(NULL),
    m_ValueString(NULL),
    m_UserValueString(NULL),
    m_MaxSize(0)
{

    if ( orig.m_ResourceString != NULL ) {

        m_ResourceString =  SHStrDup( orig.m_ResourceString );
        if ( orig.m_ValueString != NULL ) {

            m_ValueString = SHStrDup( orig.m_ValueString );
        }
        if ( orig.m_DisplayString != NULL ) {

            m_DisplayString = SHStrDup( orig.m_DisplayString );
        }
        if ( orig.m_UserValueString != NULL ) {

            m_UserValueString =  SHStrDup( orig.m_UserValueString );
        }
        m_MaxSize = orig.GetMaxSize();

        // if we can, make a copy of the resolved value rather than
        // re-evaluating it
        if ( orig.m_ResolvedValue != NULL ) {

            m_ResolvedValue = resolve_value( orig.GetResourceType(),
                                             orig.m_ResolvedValue );
        }
    }
}

/*
 * FUNCTION:    XrdbResource
 * PURPOSE:     Constructor   : m_UserValueString remains NULL until overwritten.
 */
XrdbResource::XrdbResource( Widget parent, PRESOURCE_MAP map )  :
    m_ResolvedValue(NULL),
    m_DisplayString(NULL),
    m_ResourceString(NULL),
    m_ValueString(NULL),
    m_UserValueString(NULL),
    m_MaxSize(0)
{
    if (( map != NULL ) && ( map->resourceString != NULL )) {
        m_ResourceString =  SHStrDup( map->resourceString );
        m_MaxSize = strlen( m_ResourceString );
        if ( map->valueString != NULL ) {

            m_ValueString = SHStrDup( map->valueString );
            m_MaxSize = max( m_MaxSize, strlen( m_ValueString ));
        }
        if ( map->displayString != NULL ) {

            m_DisplayString = SHStrDup( map->displayString );
            m_MaxSize = max( m_MaxSize, strlen( m_DisplayString ));
        }
        m_ResolvedValue = resolve_value_string( parent, map->resourceType,
                                                m_ValueString );
    }
}


/*
 * FUNCTION:    ~XrdbResource
 * PURPOSE:     Destructor
 */
XrdbResource::~XrdbResource( )
{
    if (m_ResolvedValue != NULL)  delete m_ResolvedValue;
    if (m_UserValueString != NULL) delete [] m_UserValueString;

    if (m_DisplayString != NULL) {

        delete []  m_DisplayString;
    }
    if (m_ValueString != NULL) {

        delete []  m_ValueString;
    }
    if (m_ResourceString != NULL) {

        delete []  m_ResourceString;
    }
}


/*
 * FUNCTION:    DumpDebug
 * PURPOSE:     What do we have?
 */
void XrdbResource::DumpDebug()
{
    if (m_UserValueString != NULL){
         fprintf(stderr, "\tXrdbResource::m_UserValueString= %s\n",
                 m_UserValueString);
    }
    else {
        fprintf(stderr, "\tXrdbResource::m_UserValueString=NULL\n");
    }

    if (m_DisplayString != NULL){
         fprintf(stderr, "\tXrdbResource::displayString= %s\n",
                 m_DisplayString);
    }
    else {
        fprintf(stderr, "\tXrdbResource::displayString=NULL\n");
    }
    if (m_ValueString != NULL) {
        fprintf(stderr, "\tXrdbResource::valueString= %s\n",
                m_ValueString);
    }
    else {
        fprintf(stderr, "\tXrdbResource::valueString=NULL\n");
    }
    if (m_ResourceString != NULL) {
        fprintf(stderr, "\tXrdbResource::resourceString= %s\n",
                m_ResourceString);
    }
    else {
        fprintf(stderr, "\tXrdbResource::resourceString=NULL\n");
    }
    if (m_ResolvedValue != NULL) {
        m_ResolvedValue->DumpDebug();
    }
}
/*
 * FUNCTION:    GetValueString
 * PURPOSE:     Return the resource string if found. We  return NULL otherwise.
 */
const char * XrdbResource::GetValueString()
{
    // if the user string is available, then we return that. Otherwise,
    // we return the default value string
    if (GetUserValueString() != NULL) {

        return GetUserValueString();
    }
    return GetDefaultValueString();
}

/*
 * FUNCTION:    SetValueString
 * PURPOSE:     Set the resource string
 */
void XrdbResource::SetValueString( Widget parent, xrdb_RESOURCE_TYPE type,
                                   const char *value,
                                   XrdbValueBlob *resolvedValue )
{
    if ((value != NULL)
        && ((GetResourceType() == type)
                || (GetResourceType() == xrdb_RTYPE_REFERENCE))){

        // check if value == user string first. If it matches, then we do nothing
        if (m_UserValueString != NULL) {

            if (strcmp(m_UserValueString, value) != 0) {
                // it doesn't match, so we need to release the old string
                delete [] m_UserValueString;
                m_UserValueString = NULL;

                // make sure we don't match the default either
                if (strcmp(m_ValueString, value) != 0) {
                    // copy the new string
                    m_UserValueString = SHStrDup( value );
                }

            }
            // resolve the string
            if ( m_ResolvedValue != NULL ) {

                delete m_ResolvedValue;
                m_ResolvedValue = NULL;
            }
            if ( resolvedValue != NULL ) {
                m_ResolvedValue = resolve_value( type, resolvedValue );
            }
            else if ( type != xrdb_RTYPE_REFERENCE ) {
                m_ResolvedValue = resolve_value_string( parent, type, value );
            }
        }
        else if ( m_ValueString != NULL ) {

            // check if value == default string. it it matches, then we do nothing
            if ( strcmp(m_ValueString, value ) != 0) {

                // copy the new string
                m_UserValueString = SHStrDup(value);
            }
            // resolve the string
            if ( m_ResolvedValue != NULL ) {

                delete m_ResolvedValue;
                m_ResolvedValue = NULL;
            }
            if ( resolvedValue != NULL ) {
                m_ResolvedValue = resolve_value( type, resolvedValue );
            }
            else if ( type != xrdb_RTYPE_REFERENCE ) {
                m_ResolvedValue = resolve_value_string( parent, type, value );
            }
        }
        else {
            SetDefaultValueString(parent, type, value, resolvedValue);
        }
    }
}

/*
 * FUNCTION:    SetDefaultValueString
 * PURPOSE:     Set the resource string
 */
void XrdbResource::SetDefaultValueString( Widget parent,
                                          xrdb_RESOURCE_TYPE type,
                                          const char *value,
                                          XrdbValueBlob *resolvedValue)
{
    if ((value != NULL)
        && ((GetResourceType() == type)
                || (GetResourceType() == xrdb_RTYPE_REFERENCE))){
        // check if value == default string. it it matches, then we do nothing
        if ((m_ValueString != NULL) && (strcmp(m_ValueString, value) != 0)) {
            delete [] m_ValueString;
            m_ValueString = NULL;
        }
        // we may have deleted the value string above, so check again!
        if (m_ValueString == NULL) {
            // copy the new string
            m_ValueString = SHStrDup(value);

            // resolve the string
            if ( m_ResolvedValue != NULL ) {

                delete m_ResolvedValue;
                m_ResolvedValue = NULL;
            }
            if ( resolvedValue != NULL ) {
                m_ResolvedValue = resolve_value( type, resolvedValue );
            }
            else if ( type != xrdb_RTYPE_REFERENCE ) {
                m_ResolvedValue = resolve_value_string( parent, type, value );
            }
        }
    }
}
/*
 * FUNCTION:    GetResourceType
 * PURPOSE:     Returns the resolved value type. If not resolved, then it
 *              returns REFERENCE as its resource type.
 */
xrdb_RESOURCE_TYPE XrdbResource::GetResourceType()
{
    if (m_ResolvedValue != NULL) {
        return m_ResolvedValue->GetResourceType();
    }
    return xrdb_RTYPE_REFERENCE;
}
/*
 * FUNCTION:    GetResourceString
 * PURPOSE:     Returns the resource string. If not resolved, then it
 *              returns NULL.
 */
const char * XrdbResource::GetResourceString()
{
    return m_ResourceString;
}

/*
 * FUNCTION:    XrdbInterface
 * PURPOSE:     Constructor
 */
XrdbInterface::XrdbInterface(Widget         parent,
                             const char     *filename,
                             const char     *toolName,
                             PRESOURCE_MAP  tool_defaultlist,
                             int            tool_default_list_size ) :
    m_Resources(NULL),
    m_MaxSize(0),
    m_Parent(parent),
    m_ToolName(NULL)
{
    int ii = 0;
    int default_list_size = sizeof(defaultList)/sizeof(RESOURCE_MAP);
    XrdbResource *resource = NULL;
    m_Resources = new PointerKeeper<XrdbResource>;

    if (m_Resources != NULL) {
        // first add the envision constants
        for (ii = 0; ii < default_list_size; ii++) {

            resource = new XrdbResource(parent, &defaultList[ii] );
            if (resource != NULL) {

                m_MaxSize = max(m_MaxSize, resource->GetMaxSize());
                m_Resources->add_pointer_address(resource);
            }
        }

        // now add our tool defaults
        for (ii = 0; ii < tool_default_list_size; ii++) {

            resource = new XrdbResource( parent,&tool_defaultlist[ii] );
            if (resource != NULL) {

                m_MaxSize = max(m_MaxSize, resource->GetMaxSize());
                m_Resources->add_pointer_address(resource);
            }
        }
    }

    if (toolName != NULL) {
        m_ToolName = SHStrDup(toolName);
    }

    // open the xrdb file
    // for each item in our resource list, locate it from the xrdb and
    // add the current value to the CurrentValues list
    ReadXrdb(filename, m_ToolName);
}


/*
 * FUNCTION:    XrdbInterface
 * PURPOSE:     Copies the input interface into this.
 */
XrdbInterface::XrdbInterface( XrdbInterface& orig ) :
    m_Resources(NULL),
    m_MaxSize(0),
    m_ToolName(NULL)
{
    int ii = 0, numResources = 0;
    XrdbResource *resource = NULL;
    XrdbResource *originalResource = NULL;

    m_Parent = orig.m_Parent;

    if (orig.m_ToolName != NULL) {
        m_ToolName = SHStrDup(orig.m_ToolName);
    }

    if (orig.m_Resources != NULL) {

        m_Resources = new PointerKeeper<XrdbResource>;
        numResources = orig.NumResources();
        if (m_Resources != NULL) {

            m_MaxSize = orig.GetMaxSize();
            for (ii = 0; ii < numResources; ii++) {

                originalResource = orig.m_Resources->get_pointer_address(ii);
                if (originalResource != NULL) {

                    resource = new XrdbResource(*originalResource);
                    if (resource != NULL) {

                        m_Resources->add_pointer_address(resource);
                    }
                }
            }
        }
    }
}


/*
 * FUNCTION:    ~XrdbInterface
 * PURPOSE:     Destructor
 */
XrdbInterface::~XrdbInterface()
{
    if (m_Resources != NULL) {
        delete m_Resources;
    }
    if (m_ToolName != NULL) {
        delete [] m_ToolName;
    }
}


/*
 * FUNCTION:    GetResourceType
 * PURPOSE:     Queries the targeted resource and return its value. If not
 *              resolved, then it returns UNKNOWN as its resource type.
 */
xrdb_RESOURCE_TYPE XrdbInterface::GetResourceType(int index)
{
    XrdbResource *tmp = NULL;
    if (m_Resources != NULL) {
        tmp = m_Resources->get_pointer_address(index);
        if (tmp) {
           return tmp->GetResourceType();
        }
    }
    return xrdb_RTYPE_UNKNOWN;
}

/*
 * FUNCTION:    GetValue
 * PURPOSE:     Given the resource index, returns the resolved value object. If not
 *              resolved, then it returns NULL.
 */
XrdbValueBlob *XrdbInterface::GetValue(int index)
{
    XrdbResource *tmp = NULL;
    if (m_Resources != NULL) {
        tmp = m_Resources->get_pointer_address(index);
        if (tmp) {
            return tmp->GetValue();
        }
    }
    return NULL;
}

/*
 * FUNCTION:    get_xrdb_filename
 * PURPOSE:     Determines the full path and file name for the envision resource
 *              file.
 *
 * NOTE:        Calling function is responsible for disposing of the xrdbfile string
 *              pointer.
 */
char * XrdbInterface::get_xrdb_filename(const char* filename)
{
    char * home = NULL;
    int   count = 0;
    char * xrdbfile = NULL;

    // find out the path
    home = getenv("HOME");
    if (home != NULL) {
        count = strlen(home);
    }
    count += strlen(filename) + 10;

    xrdbfile = new char[ count ];
    if (xrdbfile) {
        memset(xrdbfile, 0, count ); // zero out the buffer
        if (home != NULL) {
            sprintf( xrdbfile, "%s/", home);
        }
        strncat(xrdbfile, filename, count);
    }
    return xrdbfile;
}


/*
 * FUNCTION:    ReadXrdb
 * PURPOSE:     Treats the supplied filename as an Xrdb file. It reads the
 *              contents of the file into a memory resident xrdb database. It
 *              parses through the database and loads the XrdbInterface with
 *              all of the strings that match the current resources strings in
 *              the XrdbInterface.
 */
void  XrdbInterface::ReadXrdb( const char * filename, const char * )
{
    // get full path and filename
   char * xrdbfile = get_xrdb_filename(filename);
   XrmDatabase xrmdb = NULL;

   if (xrdbfile != NULL) {
       if (!bInitialized) {
           XrmInitialize();
           bInitialized = True;
       }
       // see if we can get the file.
       xrmdb = XrmGetFileDatabase(xrdbfile);

       // may be it doesn't exist, so try creating it.
       if (xrmdb == NULL) {
           FILE * fout = fopen( xrdbfile, "a+");
           if (fout) {
               fclose(fout);
               xrmdb = XrmGetFileDatabase(xrdbfile);
           }
       }

        if (xrmdb == NULL) {
            // if it is still NULL, then we can't do anything.
            // we should pop-up and error indicating we're stuck
        }
        else {
            // for each item in our resource list, get the current
            // value from the file. If it doesn't appear in the file,
            // then move on to the next resource item.
            char * valString = NULL;
            int ii = 0;
            XrdbResource *tmp_resource = NULL;
            int max_nums = NumResources ();

            for (ii = 0; ii < max_nums; ii++) {

                tmp_resource = m_Resources->get_pointer_address(ii);
                valString = getResourceOption( xrmdb,
                                               tmp_resource->GetResourceString() );
                if (valString != NULL) {

                    tmp_resource->SetValueString( m_Parent,
                                                  tmp_resource->GetResourceType(),
                                                  valString );
                    delete [] valString;
                    valString = NULL;
                }
            }
            XrmDestroyDatabase(xrmdb);
        }
   }
   if (xrdbfile != NULL) {
       delete [] xrdbfile;
   }
}

/*
 * FUNCTION:    NumResources
 * PURPOSE:     Returns the number of resources contained in the list.
 */
int  XrdbInterface::NumResources()
{
      if ( m_Resources ) {
          return m_Resources->total_pointer_address();
      }
     return 0;
}
/*
 * FUNCTION:    getResourceOption
 * PURPOSE:     Reads the given value from the xrdb database. If key is not
 *              found, then it returns NULL.
 *
 * NOTE:        key is required to be fully qualified
 * NOTE:        Calling function is responsible for disposing of the returned
 *              resource string
 */
char *XrdbInterface::getResourceOption(XrmDatabase db, const char *key)
{
  XrmValue value;
  char *type,  keyClass[200], *p;
  char * string = NULL;

  /* Make the class key */
  sprintf(keyClass, "%s", key);
  for(p = keyClass; *p; p++) {

    if(*p == '.' && *(p+1))  {

        *(p+1) = toupper(*(p+1));
    }
  }

  if(XrmGetResource(db, key, keyClass, &type, &value)) {

      string = SHStrDup(value.addr);
  }
  return string;
}


/*
 * FUNCTION:    DumpDebug
 * PURPOSE:     What do we have?
 */
void XrdbInterface::DumpDebug()
{
    if (m_Resources != NULL) {
        m_Resources->DebugDump();
        int num = m_Resources->total_pointer_address();

        XrdbResource *tmp_resource = NULL;
        for (int ii = 0; ii < num; ii++) {
            fprintf(stderr, "\t=======  Entry %d of %d.\n",ii, num);
            tmp_resource = m_Resources->get_pointer_address(ii);
            if (tmp_resource != NULL) {
                tmp_resource->DumpDebug();
            }
        }
    }
    else {
        fprintf(stderr, "XrdbInterface::DumpDebug(): Interface is empty.\n");
    }

}

/*
 * FUNCTION:    FindResourceEntry
 * PURPOSE:     Given a resource string to find, we cycle through all of the
 *              stored resouces until we either find it or have exhausted the
 *              list. We return the index where found or -1 if not found
 */
int XrdbInterface::FindResourceEntry(const char* resource)
{
    int ii = 0, index = -1;
    XrdbResource *tmp_resource = NULL;

    if ((m_Resources != NULL) && (resource != NULL)) {

        int num = NumResources();
        for(ii = 0; ii< num; ii++) {

            tmp_resource = m_Resources->get_pointer_address(ii);
            if (tmp_resource != NULL) {

                if (strcmp(tmp_resource->GetResourceString(), resource) == 0) {

                    index = ii;
                    break;
                }
            }
        }
    }
    return index;
}
/*
 * FUNCTION:    GetValueString
 * PURPOSE:     Given an index, we return the value string if found. We
 *              return NULL otherwise.
 */
const char * XrdbInterface::GetValueString(int index)
{
    if ((index >= 0) && (m_Resources != NULL) && (index < NumResources())) {

        XrdbResource *tmp_resource = m_Resources->get_pointer_address(index);
        if (tmp_resource != NULL) {
            return tmp_resource->GetValueString();
        }
    }
    return NULL;
}



/*
 * FUNCTION:    SetValueString
 * PURPOSE:     Copies the given value string into the resource found at the
 *              index.
 *
 * NOTE:        This implementation requires that the resource type match
 *              the resources current type. Otherwise, nothing happens.
 */
void XrdbInterface::SetValueString( int index, xrdb_RESOURCE_TYPE type,
                                    const char *value,  XrdbValueBlob *resolvedValue )
{
    if ((index >= 0) && (m_Resources != NULL) && (index < NumResources())) {

        XrdbResource *tmp_resource = m_Resources->get_pointer_address(index);
        if (tmp_resource != NULL) {
            tmp_resource->SetValueString( m_Parent, type, value, resolvedValue );
        }
    }
}

