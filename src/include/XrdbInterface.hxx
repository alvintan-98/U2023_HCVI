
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
// Copyright (C) LTX 2002


#ifndef XRDB_INTERFACE_HXX
#define XRDB_INTERFACE_HXX


#ifndef _POINTER_BASE_
#include <pointer_base.hxx>
#endif
#include <X11/Intrinsic.h>

#define MAX_XRDB_LENGTH 512

enum xrdb_RESOURCE_TYPE
{
    xrdb_RTYPE_UNKNOWN,
    xrdb_RTYPE_REFERENCE,
    xrdb_RTYPE_PIXEL,
    xrdb_RTYPE_INT,
    xrdb_RTYPE_STRING,
    xrdb_RTYPE_FONT
};

typedef struct {
    xrdb_RESOURCE_TYPE  resourceType;
    const char                *displayString;
    const char          *resourceString;
    const char                *valueString;
} RESOURCE_MAP, *PRESOURCE_MAP;


extern XFontStruct *NameToFont ( Widget parent, char *name );
extern Pixel NameToPixel ( Widget parent, const char *name );

// base value blob: hide the native data type inside
class XrdbValueBlob
{
protected:
    void                *m_Object;
    xrdb_RESOURCE_TYPE   m_ResourceType;
    virtual void         nativeDelete() {};
public:
    XrdbValueBlob ( xrdb_RESOURCE_TYPE );
    ~XrdbValueBlob () { nativeDelete (); };

    void               *GetValue () { return m_Object; };
    xrdb_RESOURCE_TYPE GetResourceType () { return m_ResourceType; };

    virtual   void     DumpDebug () { fprintf( stderr, "m_Object %0*tX of type %d\n",
                                             int(sizeof(void*)<<1), (uintptr_t)m_Object, m_ResourceType ); }; // 32_to_64_porting
};

// derive a native type version for each of the native types
class XrdbValuePixel :   public XrdbValueBlob
{

    virtual void         nativeDelete();
public:
    XrdbValuePixel ( Widget parent, const char *pixel_name );
    XrdbValuePixel ( Pixel orig );

    ~XrdbValuePixel () { nativeDelete(); };
};


class XrdbValueFont :   public XrdbValueBlob
{
    char *font_name;
    virtual void         nativeDelete();
public:
    XrdbValueFont ( Widget parent, const char *font_string );
    XrdbValueFont ( XrdbValueFont* orig );
    ~XrdbValueFont () { nativeDelete(); };

    const char *GetFontName () { return font_name; };
};
class XrdbResource
{
    xrdb_RESOURCE_TYPE  resourceType;
    int                 m_MaxSize;
    char                *m_DisplayString;
    char                *m_ResourceString;
    char                *m_ValueString;
    char                *m_UserValueString;
    XrdbValueBlob       *m_ResolvedValue;

public:
    XrdbResource( Widget parent, PRESOURCE_MAP );
    XrdbResource( XrdbResource& );
    ~XrdbResource ();

    const char      *GetDefaultValueString (){ return m_ValueString; };

    void            SetDefaultValueString ( Widget parent, xrdb_RESOURCE_TYPE type,
                                            const char *value,
                                            XrdbValueBlob *resolvedValue = NULL);
    int             GetMaxSize () { return m_MaxSize; };
    const char      *GetResourceString ();
    xrdb_RESOURCE_TYPE GetResourceType ();
    const char      *GetUserValueString (){ return m_UserValueString; };
    XrdbValueBlob   *GetValue () { return m_ResolvedValue; };
    const char      *GetValueString ();
    void            SetValueString ( Widget parent, xrdb_RESOURCE_TYPE,
                                     const char *,
                                     XrdbValueBlob *resolvedValue = NULL );

    void            DumpDebug();
};

class XrdbInterface
{
    PointerKeeper<XrdbResource>* m_Resources;
    int          m_MaxSize;       // max string size of all resources/displays/values
    char         *m_ToolName;     // tool name to be used in filtering resource lines
    Widget       m_Parent;        // everything is resolved from this value!
                                  // widget must exist for the lifetime of the xrdb
    char         *getResourceOption ( XrmDatabase db, const char *key );
    char         *get_xrdb_filename ( const char *filename );
public:

  XrdbInterface ( Widget parent, const char *filename, const char *toolName,
                  RESOURCE_MAP  *defaultlist, int default_list_size );
   XrdbInterface ( XrdbInterface& original );
  ~XrdbInterface ();

  static       Boolean bInitialized; // tracks whether XrmInitialized was called.
  int           FindResourceEntry ( const char *resource );
  int           GetMaxSize () { return m_MaxSize; };
  xrdb_RESOURCE_TYPE GetResourceType ( int index );
  const char    *GetToolName () { return m_ToolName; };
  XrdbValueBlob *GetValue ( int index );
  const char    *GetValueString ( int index );
  int           NumResources();

  void          ReadXrdb ( const char  *filename, const char *filter );
  void          SetValueString ( int index, xrdb_RESOURCE_TYPE type, const char *value,
                                 XrdbValueBlob *resolvedValue = NULL);

  void      DumpDebug();
};
#endif
