#ifndef _MENUS_HXX_
#define _MENUS_HXX_

//
// Revision History
// ----------------
// 96-10-15    sgorin  Created.


#include <Xm/Xm.h>

/* code values */
#define HelpButton     (1L<<0)  /* set menubar's XmNhelpWidget resource   */
#define ActivateHelpCB (1L<<2)  /* set widget's XmNactivateCallback to HelpCB */
#define UnSensitive    (1L<<3)  /* set widget insensitive                 */

typedef struct _button_data
    {
    String filename;        /* help file name                         */
    String title;           /* title displayed with help file         */
    void *menubar_context;  /* data common to all Widgets in the menu bar */
    void *user_data;
    } ButtonData;

typedef struct _menu_item
    {
    Boolean is_ptr;            /* True if ptr member contains a pointer  */
    struct _menu_item *ptr;    /* pointer to actual menu item            */
    char *label;               /* the label for the item                 */
    WidgetClass *obj_class;    /* pushbutton, label, separator...        */
    ButtonData button_data;    /* help file name and help title          */
    char mnemonic;             /* XmNmnemonic; '\0' if none              */
    char *accelerator;         /* XmNaccelerator; NULL if none           */
    char *accel_text;          /* XmNacceleratorText                     */
    void (*activate_cb)(Widget,/* pointer to XmNactivateCallback         */
                        XtPointer,
                        XtPointer);
    XtPointer activate_data;   /* client_data for XmNactivateCallback    */
    XmFontList *fontlist;      /* font to use; NULL if default           */
    Widget (*create_cb)(Widget,  /* routine called when the widget is created */
                        struct _menu_item *);
    struct _menu_item *subitems; /* pullright menu items, if not NULL      */
    unsigned code;             /* special cases */
    } MenuItem;

#define MenuItemDataWithContext(label, class, help_file, help_title, context,\
                                mnem, accel, accel_text, cb, cb_data, font,\
                                create, subitems, code) {\
/* is_ptr        */ False,\
/* ptr           */ NULL,\
/* label         */ label,\
/* class         */ class,\
/* button_data   */ {help_file, help_title, context, NULL},\
/* mnemonic      */ mnem,\
/* accelerator   */ accel,\
/* accel_text    */ accel_text,\
/* activate_cb   */ cb,\
/* activate_data */ cb_data,\
/* fontlist      */ font,\
/* create_cb     */ create,\
/* subitems      */ subitems,\
/* code          */ code,\
}

#define MenuItemData(label, class, help_file, help_title, mnem, accel,\
                     accel_text, cb, cb_data, font, create, subitems, code) {\
/* is_ptr        */ False,\
/* ptr           */ NULL,\
/* label         */ label,\
/* class         */ class,\
/* button_data   */ {help_file, help_title, NULL, NULL},\
/* mnemonic      */ mnem,\
/* accelerator   */ accel,\
/* accel_text    */ accel_text,\
/* activate_cb   */ cb,\
/* activate_data */ cb_data,\
/* fontlist      */ font,\
/* create_cb     */ create,\
/* subitems      */ subitems,\
/* code          */ code,\
}

#define MenuItemBrief(label, class, cb, cb_data, create) {\
/* is_ptr        */ False,\
/* ptr           */ NULL,\
/* label         */ label,\
/* class         */ class,\
/* button_data   */ {NULL, NULL, NULL, NULL},\
/* mnemonic      */ '\0',\
/* accelerator   */ NULL,\
/* accel_text    */ NULL,\
/* activate_cb   */ cb,\
/* activate_data */ cb_data,\
/* fontlist      */ NULL,\
/* create_cb     */ create,\
/* subitems      */ NULL,\
/* code          */ 0,\
}

#define MenuItemPtr(ptr) {\
/* is_ptr        */ True,\
/* ptr           */ ptr,\
/* label         */ NULL,\
/* class         */ NULL,\
/* help_data     */ {NULL, NULL, NULL, NULL},\
/* mnemonic      */ '\0',\
/* accelerator   */ NULL,\
/* accel_text    */ NULL,\
/* activate_cb   */ NULL,\
/* activate_data */ 0,\
/* fontlist      */ NULL,\
/* save_address  */ NULL,\
/* subitems      */ NULL,\
/* code          */ 0\
}

#define MenuItemListEnd {\
/* is_ptr        */ True,\
/* ptr           */ NULL,\
/* label         */ NULL,\
/* class         */ NULL,\
/* help_data     */ {NULL, NULL, NULL, NULL},\
/* mnemonic      */ '\0',\
/* accelerator   */ NULL,\
/* accel_text    */ NULL,\
/* activate_cb   */ NULL,\
/* activate_data */ 0,\
/* fontlist      */ NULL,\
/* save_address  */ NULL,\
/* subitems      */ NULL,\
/* code          */ 0\
}
Widget BuildMenu(Widget parent,
                 int menu_type,
                 char *menu_title,
                 char menu_mnemonic,
                 MenuItem * items,
                 void *create_data);

#endif  // _MENUS_HXX_
