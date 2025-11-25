/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1994.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       xproplib.h                                                    */
/* Purpose:     Include file for LabWindows/CVI X Property Library            */
/*                                                                            */
/*============================================================================*/

#ifndef _XPROPLIB_H
#define _XPROPLIB_H


/*- Defines ------------------------------------------------------------------*/

#define MAX_X_DISPLAYS 10       /* maximum number of displays that can be
                                 * open at a time
                                 */

#define ANY_X_PROPERTY  0       /* specifies any X property for function
                                 * InstallXPropertyCallback()
                                 */

/* Error codes returned by the library functions */
typedef enum {
    NoXErr                      =   0, /* no error */

    InvalidParamXErr            =  -1, /* NULL or otherwise invalid parameter */

    InvalidDisplayXErr          =  -2, /* display not result of
                                        * ConnectToXDisplay
                                        */

    InvalidWindowXErr           =  -3, /* not a valid X window */

    InvalidPropertyXErr         =  -4, /* property not created by
                                        * CreateXProperty()
                                        */

    InvalidPropTypeXErr         =  -5, /* invalid property type handle */

    TooManyConnectionsXErr      =  -6, /* more than MAX_X_DISPLAYS opened */

    CannotConnectXErr           =  -7, /* XOpenDisplay() failed */

    DupPropertyXErr             =  -8, /* duplicate property exists with
                                        * different type
                                        */

    DupPropTypeXErr             =  -9, /* duplicate property type exists with
                                        * different size, unit or name
                                        */

    PropertyInUseXErr           = -10, /* property used by a callback */

    PropTypeInUseXErr           = -11, /* property type used by property */

    TypeMismatchXErr            = -12, /* actual X property type is not the
                                        * same as property type name
                                        */

    UnitMismatchXErr            = -13, /* actual X format does not correspond
                                        * to property type unit
                                        */

    InvalidIndexXErr            = -14, /* index is greater than actual number
                                        * of property items on window
                                        */

    SizeMismatchXErr            = -15, /* actual number of bytes in property
                                        * value is not a multiple of property
                                        * item size
                                        */

    OverflowXErr                = -16, /* property item too large or number
                                        * of items specified too large
                                        */

    InvalidCallbackXErr         = -17, /* function specified not installed as
                                        * a Property callback
                                        */

    MissingPropertyXErr         = -18, /* no property value on window */

    InsuffMemXErr               = -19, /* insufficient memory */

    GeneralXErr                 = -20, /* an Xlib function failed */

    BrokenConnectionXErr        = -21, /* X server crashed or exited */

    _unusedPropLibXErrType      = 0x10000000 /* makes this type equivalent to int */

} PropLibXErrType;


/* Values passed to the 'state' parameter of property callbacks to indicate
 * how the property changed.
 */
enum {
    NewValueX = 0,              /* Xlib: PropertyNewValue */
    DeleteX   = 1               /* Xlib: PropertyDelete */
};


/* Modes used by PutXWindowPropertyValue() */
enum {
    ReplaceXPropMode = 0,       /* Xlib: PropModeReplace */
    PrependXPropMode = 1,       /* Xlib: PropModePrepend */
    AppendXPropMode  = 2        /* Xlib: PropModeAppend */
};

/* Predefined property types */
#define WINDOW_X_PROP_TYPE      ((PropTypeHandleX) 0)
#define INTEGER_X_PROP_TYPE     ((PropTypeHandleX) 1)
#define STRING_X_PROP_TYPE      ((PropTypeHandleX) 2)


/*- Typedefs -----------------------------------------------------------------*/

typedef void *   DisplayPtrX;           /* Xlib type:  Display *              */
typedef unsigned WindowX;               /* Xlib type:  Window                 */
typedef int      PropertyHandleX;
typedef int      PropTypeHandleX;

typedef void (PropertyCallbackTypeX)(DisplayPtrX display,
                                     WindowX win,
                                     PropertyHandleX property,
                                     int state,
                                     void *userData);

#ifndef _CVI_
typedef void *   EventPtrX;             /* Xlib type:  XPropertyEvent *       */
#endif



/*- Variables ----------------------------------------------------------------*/

extern DisplayPtrX CVIXDisplay;
extern WindowX     CVIXHiddenWindow;
extern WindowX     CVIXRootWindow;


#ifndef _CVI_
void _InitXPropertyLib(DisplayPtrX display, WindowX rootWin, WindowX hiddenWin);
#endif


/*- Accessing Remote Hosts ---------------------------------------------------*/

PropLibXErrType ConnectToXDisplay(const char *displayName, DisplayPtrX *display,
                                  WindowX *rootWindow);
PropLibXErrType DisconnectFromXDisplay(DisplayPtrX display);



/*- Managing Property Types --------------------------------------------------*/

PropLibXErrType CreateXPropType(const char *typeName, unsigned typeSize,
                                unsigned typeUnit, PropTypeHandleX *propType);

PropLibXErrType GetXPropTypeName(PropTypeHandleX propType, char **name);

PropLibXErrType GetXPropTypeSize(PropTypeHandleX propType, unsigned *size);

PropLibXErrType GetXPropTypeUnit(PropTypeHandleX propType, unsigned *unit);

PropLibXErrType DestroyXPropType(PropTypeHandleX propType);



/*- Managing Property Information --------------------------------------------*/

PropLibXErrType CreateXProperty(const char *propertyName,
                                PropTypeHandleX propertyType,
                                PropertyHandleX *property);

PropLibXErrType GetXPropertyName(PropertyHandleX property, char **name);

PropLibXErrType GetXPropertyType(PropertyHandleX property,
                                 PropTypeHandleX *type);

PropLibXErrType DestroyXProperty(PropertyHandleX property);



/*- Accessing Window Properties ----------------------------------------------*/

PropLibXErrType GetXWindowPropertyItem(DisplayPtrX display,
                                       WindowX window,
                                       PropertyHandleX property,
                                       void *propertyItem);

PropLibXErrType PutXWindowPropertyItem(DisplayPtrX display,
                                       WindowX window,
                                       PropertyHandleX property,
                                       void *propertyItem);

PropLibXErrType GetXWindowPropertyValue(DisplayPtrX display, WindowX window,
                                        PropertyHandleX property,
                                        unsigned index, unsigned numItems,
                                        int delete, unsigned *numItemsReturned,
                                        unsigned *numItemsRemaining,
                                        void *propertyValue);

PropLibXErrType PutXWindowPropertyValue(DisplayPtrX display, WindowX window,
                                        PropertyHandleX property,
                                        unsigned numItems, int mode,
                                        const void *propertyValue);

PropLibXErrType RemoveXWindowProperty  (DisplayPtrX display, WindowX window,
                                        PropertyHandleX property);



/*- Handling Property Events -------------------------------------------------*/

PropLibXErrType InstallXPropertyCallback(DisplayPtrX display,
                                         const WindowX *windowList,
                                         unsigned numWindows,
                                         const PropertyHandleX *propertyList,
                                         unsigned numProperties,
                                         const void *userData,
                                         PropertyCallbackTypeX *callbackFun);

PropLibXErrType UninstallXPropertyCallback(PropertyCallbackTypeX *callbackFun);

#ifndef _CVI_
void HandlePropertyNotifyEvent(EventPtrX event);
#endif

char *GetXPropErrorString(PropLibXErrType errorNum);

#endif /* ndef _XPROPLIB_H */
