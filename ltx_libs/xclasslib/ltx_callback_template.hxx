#ifndef _HXX_LTX_CALLBACK_TEMPLATE
#define _HXX_LTX_CALLBACK_TEMPLATE

#include "X11/StringDefs.h"
#include <X11/Intrinsic.h>

/** !File
 * 
 *  Provides a C++ template that will auto-generate necessary
 *  callbacks and structures to link a C++ object to an Xt
 *  callback function.
 * 
 *  This can relieve much of the tedium of connecting C++
 *  methods to motif C code.
 * 
 * Example:
 * 
 * <code>
 * class Hello {
 *   public:
 *      void hello(Widget, XtPointer) ; // required signature
 *   }   ;
 * 
 * InstallCallbackMethod(push_button,   // widget
 *                       XmNactivateCallback, // callback
 *                       new Hello, // object
 *                       &Hello::hello) ;  // method
 * </code>
 * 
 */


/**
 * structure used to contain the object, widget and method
 * with which a callback is made
 */
template<class T>
class  callbackTemplate_cbData {
public:
  Widget w ;
  T *object ;
  void (T::*method)(Widget w, XtPointer cb_data) ;
  bool delete_on_destroy ;
} ;

/**
 * 
 * @param T
 * @param w
 * @param client_data
 * @param cb_data
 */
template<class T>
void callback_template_cb(Widget w, XtPointer client_data, XtPointer cb_data)
{
  callbackTemplate_cbData<T> *rec = (callbackTemplate_cbData<T> *)client_data ;
  void (T::*method)(Widget w, XtPointer cb_data) = rec->method ;
  T *object = rec->object ;

  (object->*method)(w,cb_data) ;
}

template<class T>
void callback_template_destroy_cb(Widget, XtPointer client_data, XtPointer)
{
  callbackTemplate_cbData<T> *rec = (callbackTemplate_cbData<T> *)client_data ;

  if( rec->delete_on_destroy ) 
    delete rec->object ;

  delete rec ;
}

/**
 * Instantiates an object and method to invoke when the
 * specified callback is invoked.
 * 
 * 
 * @param T
 * @param w
 * @param callback_name
 * @param T
 * @param method
 * @param deleteObjectOnDestroy
 */
template<class T>
void InstallCallbackMethod(Widget w, String callback_name, T *obj, void (T::*method)(Widget w, XtPointer cb_data), bool delete_on_destroy = false)
{
  callbackTemplate_cbData<T> *client_data = new callbackTemplate_cbData<T> ;

  client_data->method = method ;
  client_data->object = obj ;
  client_data->w = w ;
  client_data->delete_on_destroy = delete_on_destroy ;

  /*
  * Add the callback
  */
  XtAddCallback(w, callback_name, (XtCallbackProc)callback_template_cb<T>, client_data) ;

  /*
  * Add a callback to clean up when the widget is destroyed
  */
  XtAddCallback(w, XtNdestroyCallback, (XtCallbackProc)callback_template_destroy_cb<T>, client_data) ;
}


template<class T>
class eventhandlerTemplate_cbData {
public:
  Widget w ;
  T *object ;
  void (T::*method)(Widget, XEvent *event_data, Boolean *continue_to_dispatch) ;
  bool delete_on_destroy ;
  /**
   * Invoked if the instantiating caller has requested the object
   * be deleted when the widget is destroyed.
   * @param w
   */
  void cleanup_event_handler(Widget, XtPointer) { delete object ; }
  /**
   * Invoked when the widget is destroyed to clean up our callback
   * data.
   */
  void cleanup_self(Widget, XtPointer) { delete this ; }
} ;

template<class T>
void eventhandler_template_cb(Widget w, XtPointer client_data, XEvent *event_data, Boolean *continue_to_dispatch)
{
  eventhandlerTemplate_cbData<T> *rec = (eventhandlerTemplate_cbData<T> *)client_data ;
  T *object = rec->object ;
  void (T::*method)(Widget w, XEvent *, Boolean *) = rec->method ;

  (object->*method)(w, event_data, continue_to_dispatch) ;
}

template<class T>
void InstallEventHandlerMethod(Widget w, 
                               EventMask mask, 
                               Boolean nonmaskable, 
                               T *object, 
                               void (T::*method)(Widget w, XEvent *event_data, Boolean *continue_to_dispatch),
                               bool delete_on_destroy = false)
{
  eventhandlerTemplate_cbData<T> *rec = new eventhandlerTemplate_cbData<T> ;

  rec->object = object;
  rec->method = method ;

  if( delete_on_destroy ) {
    InstallCallbackMethod(w, XtNdestroyCallback, rec, &eventhandlerTemplate_cbData<T>::cleanup_event_handler) ;
  }

  InstallCallbackMethod(w, XtNdestroyCallback, rec, &eventhandlerTemplate_cbData<T>::cleanup_self) ;

  XtAddEventHandler(w, mask, nonmaskable, eventhandler_template_cb<T>, rec) ;
}


#endif
