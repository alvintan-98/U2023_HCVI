#define HORZ_THUMB_HEIGHT 10
#define HORZ_THUMB_WIDTH 32
#define TB_CHILD_OFFSET 1

#ifndef EV_TOOLBAR_HXX
#include <evm_toolbar.hxx>
#endif


// Making Netscape-style Toolbars     http://www.motifzone.net/tnt/#ToolbarIcon
//------------------------------------------------------------------------------------------------
//  Netscape Navigator version 4 displays a toolbar with several icons for common operations (Back,
//  Forward, etc.). The icons gain shadows only when the mouse is over them. 
//    My first impressions of the style were that it was "gimmicky" but after using it for a while
//  I quite like it. I feel the advantages are that it keeps the toolbar less cluttered with shadows 
//  and that there is distinctive feedback when the button has focus. This distinctive feedback seems
//  to be appearing in many programs now, usually with buttons and other controls that change color 
//  when they have mouse-focus (Netscape additionally changes the lighting of the icons). 
//    The code here accomplishes the shadowing. Making a toolbar behave in the "new" fashion with
//  buttons that only gain shadows when the mouse is over them is fairly easy using translations. 
//  The translations name a specific set of actions which handles the shadowing. 

void shadowsAC( Widget w, XEvent *ev, String *args, Cardinal *numargs);
void mapAC(Widget w, XEvent *ev, String *args, Cardinal *numargs);

static XtActionsRec actions[] =
{
  {(String)"CustomShadows", (XtActionProc)shadowsAC },
  {(String)"MapCheck", (XtActionProc)mapAC }
};
namespace
{

//Translations for new style toolbar buttons (and toggles).
// add Arm() to EnterWindow and Disarm() to LeaveWindow if you 
// want the selection to follow the cursor.
static String butt_trans =
(String)"#override \n\
<EnterWindow>: CustomShadows(on) \n\
<LeaveWindow>: CustomShadows(off)";

static String togg_trans =  // NOT USED! makes the indicator shadows change!!!
(String)"#override \n\
<EnterWindow>: CustomShadows(on) Arm()\n\
: Select() Disarm() CustomShadows(check)\n\
:  CustomShadows(on) Enter()\n\
<LeaveWindow>:  CustomShadows(off) Leave()\n\
: MapCheck()";
}
//  The action function for CustomShadows uses the first argument to either turn the shadows on or
//  off, and for the special case of a toggle button that has radio behaviour, a check argument to take
//  the radio behavior into account. This function looks like: 

void shadowsAC ( Widget w, XEvent *, String *args, Cardinal *numargs)
{
  WidgetList kids;
  Cardinal numkids, i;
  Pixel bg, top, btm;
  Colormap cmap;
  Boolean is_radio;
  
  if (*numargs != 1)
    {
      XtWarning("Incorrect number of parameters to the \"custom_shadows\" action");
      return;
    }
  XtVaGetValues(w, XmNbackground, &bg, XmNcolormap, &cmap, NULL);
  XmGetColors(XtScreen(w), cmap, bg, NULL, &top, &btm, NULL);
  if (strcmp(args[0], "off") == 0)
    {
      /* If it's a toggle button and set then don't turn it off. */
      if (XmIsToggleButton(w) && XmToggleButtonGetState(w))
	{
	  /* Make sure shadows are right. */
	  XtVaSetValues(w, XmNbottomShadowColor, btm, XmNtopShadowColor, top, NULL);
	}
      else
	{
	  /* Make top & bottom shadow colors the same as background.  */
	  XtVaSetValues(w, XmNbottomShadowColor, bg, XmNtopShadowColor, bg, NULL);
	}
    } 
  else if (strcmp(args[0], "on") == 0)
    {
      /* Recalculate proper shadow colors. */
      XtVaSetValues(w, XmNbottomShadowColor, btm, XmNtopShadowColor, top, NULL);
    }
  else if (strcmp(args[0], "check") == 0)
    {
      if (XmIsToggleButton(w) && XmToggleButtonGetState(w))
	{
	  /* Make sure shadows are right. */
	  XtVaSetValues(w, XmNbottomShadowColor, btm, XmNtopShadowColor, top, NULL);
	}
      /* Check for radio behaviour & make sure other buttons are right  */
      XtVaGetValues(XtParent(w), XmNradioBehavior, is_radio, NULL);
      if (XmIsRowColumn(XtParent(w)) && is_radio)
	{
	  XtVaGetValues(XtParent(w), XmNnumChildren, &numkids, XmNchildren, &kids, NULL);
	  for (i = 0; i < numkids; i++)
	    {
	      if (XmIsToggleButton(w))
		{
		  if (!XmToggleButtonGetState(kids[i]))
		    {
		      XtVaSetValues(kids[i], XmNbottomShadowColor, bg, XmNtopShadowColor, bg, NULL);
		    }
		  else
		    {
		      XtVaSetValues(kids[i], XmNbottomShadowColor, btm, XmNtopShadowColor, top, NULL);
		    }
		}
	    }
	}
    } 
  else
    {
      XtWarning( "Unrecognised parameter to the \"custom_shadows\" action");
    }
}

// The MapCheck action is used to set the initial state of "shadowness" of
// the buttons & toggles. The function looks like: 

void mapAC(Widget w, XEvent *, String *, Cardinal * )
{
  Colormap cmap;
  Pixel bg, top, btm;
  
  XtVaGetValues(w, XmNbackground, &bg, XmNcolormap, &cmap, NULL);
  XmGetColors(XtScreen(w), cmap, bg, NULL, &top, &btm, NULL);
  
  if (XmIsToggleButton(w) && XmToggleButtonGetState(w))
    {
      /* Make sure shadows are right. */
      XtVaSetValues(w, XmNbottomShadowColor, btm, XmNtopShadowColor, top, NULL);
    } 
  else
    {
      /* Make top & bottom shadow colors the same as background. */
      XtVaSetValues(w, XmNbottomShadowColor, bg, XmNtopShadowColor, bg, NULL);
    }
}


// include <X11/cursorfont.h>
// Cursor dock_cursor = (Cursor)0;

//   ####   #    #    ##    #####    ####   #    #          #####     ##    #####
//  #       #    #   #  #   #    #  #    #  #    #          #    #   #  #   #    #
//   ####   ######  #    #  #    #  #    #  #    #          #####   #    #  #    #
//       #  #    #  ######  #    #  #    #  # ## #          #    #  ######  #####
//  #    #  #    #  #    #  #    #  #    #  ##  ##          #    #  #    #  #   #
//   ####   #    #  #    #  #####    ####   #    # #######  #####   #    #  #    #
/// derive to add ability to create different kinds of buttons (xrt)

evm_shadow_bar::evm_shadow_bar ( char* nname, XtCallbackProc cb,
				 XtPointer iinfo, evm_toolbar *pop, int number, int form ) 
  : evm_shadow_menu ( nname, cb, iinfo ), parent_widget (NULL),
    parent_object (pop), hider_toggle(NULL), row_frame(NULL), visual_state(EvmTOOLBAR_NA),
    form_variation (form)
{
  for( int ii = 0; ii < MULTIMENU_ARG_SIZE; ii++ ) Anchor[ii] = 0; 
  set_active ( number ); // encode self toolbar number
}

evm_shadow_bar::~evm_shadow_bar() 
{
  parent_object = NULL;
  parent_widget = NULL;
}

Widget evm_shadow_bar::get_parent () { return parent_widget; }
evm_toolbar *evm_shadow_bar::get_parent_object() { return parent_object; }
int evm_shadow_bar::get_visual_state() { return visual_state; }

void evm_shadow_bar::DebugDump()
{
    fprintf ( stderr, "DebugDump() for evm_shadow_bar %s, parent widget = %tX, menu widget = %tX\n",
	      menu_name ? menu_name: "" ,
	      (uintptr_t)parent_widget, 
	      (uintptr_t)menu_widget ); // 32_to_64_porting
    fprintf ( stderr, "%d entries, Active = %d, callback = 0x%tX, local_ptr = 0x%tX ",
      num_entries, active_menu, (uintptr_t)menu_callback_pointer, (uintptr_t)local_info_pointer ); // 32_to_64_porting
    
    if ( visual_state == EvmTOOLBAR_NA ) fprintf ( stderr, " vstate = EvmTOOLBAR_NA\n" );
    if ( visual_state == EvmTOOLBAR_HIDE  ) fprintf ( stderr, " vstate =  EvmTOOLBAR_HIDE\n" );
    if ( visual_state ==  EvmTOOLBAR_MIN ) fprintf ( stderr, " vstate =  EvmTOOLBAR_MIN\n" );
    if ( visual_state ==  EvmTOOLBAR_MAX ) fprintf ( stderr, " vstate =  EvmTOOLBAR_MAX\n" );  
    fprintf ( stderr, "form = %d\n", form_variation );
    for ( int n=0; n<num_entries; n++)
    {
      fprintf ( stderr, 
	"   entry %d : gray=%d, set=%d, type=%d, %d.Menu=0x%tX, Pix = 0x%lX, optname = %s, Anchor = %d\n",
           n, Gray[n], Set[n], Entry[n], Cascade[n], (uintptr_t)Pull[n], Pix[n],
           wname[n] ? wname[n] : "NULL", Anchor[n] ); // 32_to_64_porting
    }
    fprintf ( stderr, "\n" );
}

static Widget GetLeftChild ( Widget container )
{
  if (container )
    {
      Widget *childern = NULL;
      int nn = 0, number = 0;
      XtVaGetValues ( container, XmNchildren, &childern, XmNnumChildren, &number, NULL);
     
      if (!childern) return NULL;

      return childern[number-1]; // get the last child
    }
  return NULL;
}

void evm_shadow_bar::build_bar_entry ( int entry_number, 
				       int wtype,
				       int gray, 
				       int set,
#if XmCASCADEBUTTON_WORKS
				       evm_shadow_menu *pullright_menu, 
#else
				       evm_shadow_menu * , 
#endif
				       Pixmap pix,
				       char *oname,
				       int anchor ) 
{
  Arg wargs[24];
  int num_args = 0;
  char local_name[80];
  Widget entry = NULL;
  
  // generate widget name as menuname_entryN
  if ( oname == NULL )
    sprintf ( local_name, "%s_entry%d", menu_name?menu_name:"", entry_number );
  else
    sprintf ( local_name, "%s",  oname?oname :"" );

  if ( form_variation > EvmROWCOLMODE ) // build for EvmFORMMODE 12-8-05 VG
    {
      Widget lefty = GetLeftChild (menu_widget);
      if ( lefty != NULL )
	{
	  XtSetArg(wargs[num_args], XmNleftAttachment, XmATTACH_WIDGET);  num_args++;
	  XtSetArg(wargs[num_args], XmNleftWidget, lefty );  num_args++;
	  XtSetArg(wargs[num_args], XmNleftOffset, 2);  num_args++;
	}
      else
	{
	  XtSetArg(wargs[num_args], XmNleftAttachment, XmATTACH_FORM);  num_args++;
	}
      XtSetArg(wargs[num_args], XmNrightAttachment, XmATTACH_POSITION);  num_args++;
      XtSetArg(wargs[num_args], XmNrightPosition, anchor>100?100:anchor );  num_args++;
      XtSetArg(wargs[num_args], XmNtopAttachment, XmATTACH_FORM);  num_args++;
      XtSetArg(wargs[num_args], XmNbottomAttachment, XmATTACH_FORM);  num_args++;
      if (wtype == XmTITLE || wtype == XmPUSHBUTTON  // left justify text
         || wtype == XmCHECKBUTTON || wtype == XmRADIOBUTTON)
        XtSetArg(wargs[num_args], XmNalignment, XmALIGNMENT_BEGINNING );
      num_args++;
    }

  switch ( wtype )
  {
    case XmSEPARATOR:
      XtSetArg ( wargs[num_args], XmNorientation, XmVERTICAL ); num_args++;
      entry = XmCreateSeparator ( menu_widget, local_name, wargs, num_args ); 
      break;
      case XmTITLE:
          if ( pix != 0 ) // 12-09-2005 MEM
          {
             XtSetArg ( wargs[num_args], XmNlabelType, XmPIXMAP ); num_args++;
             XtSetArg ( wargs[num_args], XmNlabelPixmap, pix); num_args++;
          }
      entry = XmCreateLabel( menu_widget, local_name, wargs, num_args );
      break;
    case XmPUSHBUTTON: 
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      if ( pix != 0 ) // 5-5-9 VG
      {
         XtSetArg ( wargs[num_args], XmNlabelType, XmPIXMAP ); num_args++;
         XtSetArg ( wargs[num_args], XmNlabelPixmap, pix); num_args++;
      }
      XtSetArg ( wargs[num_args], XmNtraversalOn, False ); num_args++; // make it ignored for cut/copy/paste
      entry = XmCreatePushButton ( menu_widget, local_name, wargs, num_args); 
      XtOverrideTranslations(entry, XtParseTranslationTable(butt_trans));  
      if ( menu_callback_pointer != NULL )
        XtAddCallback ( entry, XmNactivateCallback,
          (XtCallbackProc)menu_callback_pointer, reinterpret_cast<XtPointer>(entry_number));
      mapAC ( entry, NULL, NULL, NULL );  // frickin thing wont do it automatically!!!
      break;
    case XmCHECKBUTTON:
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      XtSetArg ( wargs[num_args], XmNset, set );  num_args++;
      XtSetArg ( wargs[num_args], XmNindicatorType, XmN_OF_MANY );  num_args++;
      entry = XmCreateToggleButton ( menu_widget, local_name,
         wargs, num_args ); 
      // XtOverrideTranslations(entry, XtParseTranslationTable(togg_trans)); -- ewww ugly and wrong!
      if ( menu_callback_pointer != NULL )
         XtAddCallback ( entry, XmNvalueChangedCallback,
           (XtCallbackProc)menu_callback_pointer, reinterpret_cast<XtPointer>(entry_number));
       break;
    case XmValDRAWNBUTTON:
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      XtSetArg ( wargs[num_args], XmNhighlightThickness, 0 ); num_args++;
      XtSetArg ( wargs[num_args], XmNheight, 30 ); num_args++;
      XtSetArg ( wargs[num_args], XmNwidth, 24 ); num_args++;
      XtSetArg ( wargs[num_args], XmNrecomputeSize, False ); num_args++;

      entry = XmCreateDrawnButton( menu_widget, local_name, wargs, num_args );

      // XtOverrideTranslations(entry, XtParseTranslationTable(togg_trans)); -- ewww ugly and wrong!
      if ( menu_callback_pointer != NULL )
         XtAddCallback ( entry, XmNactivateCallback,
           (XtCallbackProc)menu_callback_pointer, reinterpret_cast<XtPointer>(entry_number));
    //  mapAC ( entry, NULL, NULL, NULL );  // frickin thing wont do it automatically!!!

       break;
    case XmRADIOBUTTON:
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      XtSetArg ( wargs[num_args], XmNset, set );  num_args++;
      XtSetArg ( wargs[num_args], XmNindicatorType, XmONE_OF_MANY ); num_args++;
      entry = XmCreateToggleButton ( menu_widget, local_name,
         wargs, num_args ); 
      //  XtOverrideTranslations(entry, XtParseTranslationTable(togg_trans));  
      if ( menu_callback_pointer != NULL )
         XtAddCallback ( entry, XmNvalueChangedCallback,
           (XtCallbackProc)menu_callback_pointer, reinterpret_cast<XtPointer>(entry_number));
      break;
#if XmCASCADEBUTTON_WORKS
    case XmCASCADEBUTTON: // added cascade-menu 9-12-93 VG
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      if ( pix != NULL ) // 5-5-9 VG
      {
         XtSetArg ( wargs[num_args], XmNlabelType, XmPIXMAP ); num_args++;
         XtSetArg ( wargs[num_args], XmNlabelPixmap, pix); num_args++;
      }
      entry = XmCreateCascadeButton ( menu_widget, local_name, wargs, num_args );
      if ( pullright_menu )
      {
         pullright_menu->create_pullright ( entry ); // create menu
         XtVaSetValues ( entry, XmNsubMenuId, pullright_menu->get_menu_widget(), NULL );
      }
      break;
#endif

  case XmValTEXTFIELD:
    
//     fprintf ( stderr, "Creat XmValTEXTFIELD set = %d\n", set );
    
    XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
    if ( set < 2 )   // LTXun23289 allow text with to be specified and provide
      XtSetArg( wargs[num_args], XmNwidth, 300 ); // the default behavior also
    else if ( set > 1280 )  // get it coming and going. 10-23-02 VG
      XtSetArg( wargs[num_args], XmNwidth, 300 ); 
    else  // Hey, I know! lets make it work too! 10-25-02 VG
      XtSetArg( wargs[num_args], XmNcolumns, set ); 
    num_args++;
    entry = XmCreateTextField( menu_widget, local_name, wargs, num_args );
    break;
      
  case XmValCOMBOBOX:
    XtSetArg (wargs[num_args], XmNuserData, local_info_pointer ); num_args++;
    XtSetArg (wargs[num_args], XmNcomboBoxType, XmDROP_DOWN_COMBO_BOX); num_args++;
    XtSetArg (wargs[num_args], XmNarrowSpacing, 5); num_args++;
    XtSetArg (wargs[num_args], XmNitems, NULL ); num_args++;
    XtSetArg (wargs[num_args], XmNitemCount, 0 ); num_args++; 
    entry = XmCreateComboBox ( menu_widget, local_name, wargs, num_args ); 
    break;
    
  case XmValCOMBOLIST:
    XtSetArg (wargs[num_args], XmNuserData, local_info_pointer ); num_args++;
    XtSetArg (wargs[num_args], XmNcomboBoxType, XmDROP_DOWN_LIST ); num_args++;
    XtSetArg (wargs[num_args], XmNarrowSpacing, 5); num_args++;
    XtSetArg (wargs[num_args], XmNitems, NULL ); num_args++;
    XtSetArg (wargs[num_args], XmNitemCount, 0 ); num_args++; 
    entry = XmCreateComboBox ( menu_widget, local_name, wargs, num_args ); 
    break;
    
  case XmValSPINBOX:
    {
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      XtSetArg ( wargs[num_args], XmNspinBoxChildType, XmSTRING ); num_args++;
      entry = XmCreateSimpleSpinBox ( menu_widget, local_name, wargs, num_args ); 
//       num_args = 0;  // now this part is ROYALLY STUPID! make the user add parts to it! cheeze.
//       XtSetArg (wargs[num_args], XmNvalues, NULL ); num_args++;
//       XtSetArg (wargs[num_args], XmNnumValues, 0 ); num_args++;   
//       XtSetArg( wargs[num_args], XmNposition, 0 ); num_args++; 
//       Widget text = XmCreateTextField( entry, "fu_osf", wargs, num_args ); 
//       XtManageChild(text);
    }
  break;
  case XmValOPTIONMENU:
    {
      XmString booya = NULL;
      XtSetArg ( wargs[num_args], XmNuserData, local_info_pointer); num_args++;
      if (oname )  // set labelString
	{
	  booya = XmStringCreateLtoR( oname, XmSTRING_DEFAULT_CHARSET);
	  XtSetArg ( wargs[num_args], XmNlabelString, booya ); num_args++;
	}
      entry = XmCreateOptionMenu ( menu_widget, local_name, wargs, num_args );
      if ( booya ) XmStringFree (booya);
    }
  break;
  
  default:  // 6-10-99 VG 
    entry = XmCreateLabel( menu_widget, (String)"N.A.", wargs, num_args );
    break;
  }
  if ( entry != NULL )
    {
      XtSetSensitive ( entry, gray );  // apply sensitivity
      XtManageChild ( entry );
    }
}

void evm_shadow_bar::build_container ( Widget parent, Pixmap thumb_pixmap ) 
{
  parent_widget = parent; // so we know
  
  // this needs to be 'menu_widget' because thats what build_bar_entry() expects.
  if ( menu_widget == NULL )
    {
      XtAppAddActions ( XtWidgetToApplicationContext(parent), actions, XtNumber(actions) );
      row_frame = XtVaCreateWidget( "row_frame", xmFrameWidgetClass, parent,
				    XmNshadowType, XmSHADOW_OUT, 
				    XmNshadowThickness, 1,
				    NULL );
      
      XmString booya = XmStringCreateLtoR((char *)"", XmSTRING_DEFAULT_CHARSET);
      if ( form_variation == EvmROWCOLMODE ) 
	{
	  menu_widget = XtVaCreateManagedWidget( "menu_name", xmRowColumnWidgetClass, row_frame,
						 XmNmarginHeight, 0, 
						 XmNmarginWidth, 1,
						 // XmNresizeHeight, False, // try to stop wrapping
						 XmNorientation, XmHORIZONTAL, NULL );
	  
	  hider_toggle = XtVaCreateManagedWidget( "undocker", xmToggleButtonWidgetClass, menu_widget,
						  XmNselectPixmap, thumb_pixmap,
						  XmNlabelType, (thumb_pixmap)? XmPIXMAP : XmSTRING,
						  XmNshadowThickness,(thumb_pixmap)?0 : 2,
						  XmNwidth,(thumb_pixmap)?8:12,
						  XmNlabelString, booya,
						  XmNindicatorOn, False,
						  XmNmarginHeight, 1, 
						  XmNmarginWidth, 1,
						  XmNheight, 30,
						  XmNset, True,
						  NULL );
	}
      else // EvmFORMMODE form toolbar 12-8-05 VG
	{
	  menu_widget = XtVaCreateManagedWidget( "menu_name", xmFormWidgetClass, row_frame,
						 XmNmarginHeight, 0, 
						 XmNmarginWidth, 1,
						 NULL );
	  
	  hider_toggle = XtVaCreateManagedWidget( "undocker", xmToggleButtonWidgetClass, menu_widget,
						  XmNselectPixmap, thumb_pixmap,
						  XmNlabelType, (thumb_pixmap)? XmPIXMAP : XmSTRING,
						  XmNshadowThickness,(thumb_pixmap)?0 : 2,
						  XmNwidth,(thumb_pixmap)?8:12,
						  XmNlabelString, booya,
						  XmNindicatorOn, False,
						  XmNmarginHeight, 1, 
						  XmNmarginWidth, 1,
						  XmNheight, 30,
						  XmNset, True,
						  XmNtopAttachment, XmATTACH_FORM,
						  XmNbottomAttachment, XmATTACH_FORM,
						  XmNleftAttachment, XmATTACH_FORM,
						  XmNrightAttachment, XmATTACH_NONE,
						  NULL );
	}
 
      XtAddCallback( hider_toggle, XmNvalueChangedCallback, evm_shadow_bar::toolbar_changed, (XtPointer)this);  
      
      for ( int i = 0; i<num_entries; i++ )  // populate it
	build_bar_entry ( i, Entry[i], Gray[i], Set[i], Pull[i], Pix[i], wname[i], Anchor[i] ); 

      // cant do this until the widget is realized!!!
      //// XDefineCursor (XtDisplay (undocker), XtWindow (undocker), dock_cursor);

      visual_state = EvmTOOLBAR_HIDE;

      XmStringFree( booya );
    }
}

void evm_shadow_bar::toolbar_hide()  // make the toolbar disappear
{
  if ( row_frame != NULL )
    {
      if ( XtIsManaged (row_frame) )
 	{
 	  XtUnmanageChild ( row_frame );
  	}
      visual_state = EvmTOOLBAR_HIDE;
    }
  else visual_state = EvmTOOLBAR_NA;
}

void evm_shadow_bar::toolbar_min() // make the toolbar disappear
{
  if ( row_frame != NULL )
    {
      if ( XtIsManaged (row_frame) )
 	{
 	  XtUnmanageChild ( row_frame );
  	}
      visual_state = EvmTOOLBAR_MIN;
    }
  else
    visual_state = EvmTOOLBAR_NA;
}

void evm_shadow_bar::toolbar_max() // make the toolbar visible
{
  if ( row_frame != NULL ) // sanity check
    {
      if (! XtIsManaged (row_frame) )
	{
	  XtManageChild ( row_frame ); // bring it up
	  
	  Widget *children = NULL;    // also "set" the thumb toggle
	  XtVaGetValues ( menu_widget, XmNchildren, &children, NULL ); 
	  if (children)
	    if (XmIsToggleButton (children[0])) // always in position 0!
	      XmToggleButtonSetState( children[0], True, False ); // set the toggle
	}
      visual_state = EvmTOOLBAR_MAX; // update state
    }
  else
    visual_state = EvmTOOLBAR_NA; // things are NOT as expected...
}

void evm_shadow_bar::bar_entry ( int XmVaType,
				 int is_sensitive, 
				 int is_set, 
				 int pullright_entry, 
				 Pixmap label_pixmap,
				 const char *optname,
				 int anchor ) 
{
  if ( num_entries < MULTIMENU_ARG_SIZE )
    {
      Entry[num_entries] = XmVaType;
      Gray[num_entries] = is_sensitive;
      Set[num_entries] = is_set;
      Cascade[num_entries] = pullright_entry;
      Pull[num_entries] = NULL;
      Pix[num_entries] = label_pixmap;
      if ( optname != NULL ) // create the space, if required.
	{
	  int ll = strlen ( optname);
	  wname[num_entries] = new char[ll+1];
	  strcpy ( wname[num_entries], optname );
	}
      else
	wname[num_entries] = NULL;
      Anchor[num_entries] = anchor;
      num_entries++;
    }
}

void evm_shadow_bar::toolbar_changed ( Widget, XtPointer in_object, XtPointer call_data)
{
  XmToggleButtonCallbackStruct *tcx = (XmToggleButtonCallbackStruct *)call_data;
  evm_shadow_bar *toolbar = (evm_shadow_bar *)in_object;
  if ( tcx->set == False )
    {
      if ( toolbar )
	{
	  toolbar->toolbar_min(); // unmanage container
	  evm_toolbar *paren = toolbar->get_parent_object();
	  if (paren)
	    {
	      paren->min_toolbar( toolbar->get_active() ); // do the proxie buttons
	      ///102899 for linux drawing issues 9-15-05 VG
	      XtUnmanageChild ( XtParent(toolbar->get_parent()) );
	      XtUnmanageChild ( toolbar->get_parent() );
	      XtManageChild ( toolbar->get_parent() );
	      XtManageChild (  XtParent(toolbar->get_parent() ) );
	    }
	}
    }
}

Widget evm_shadow_bar::get_widget( int entry_number )
{
  if ( entry_number == WIDGET_FRAME ) return row_frame;

  if ( entry_number >= WIDGET_THUMB && entry_number < num_entries )
    {
      if (menu_widget)
        {
	  Widget *childern = NULL;
	  int number = 0;
	  XtVaGetValues ( menu_widget, XmNchildren, &childern,  XmNnumChildren, &number, NULL);
	  if (entry_number > number) return NULL;
	  if (!childern) return NULL;
	  if ( childern[entry_number+TB_CHILD_OFFSET] )
	    return (childern[entry_number+TB_CHILD_OFFSET]);
          return NULL;
        }  
      else return NULL;
    } 
  else return NULL;
}

/// overrides to insulate the embedded toggle widget...

void evm_shadow_bar::enable_entry ( int entry_number )
{
    if ( entry_number >= 0 && entry_number < num_entries )
    {
      Gray[entry_number] = True;  // do the data structure 1st
      if ( menu_widget )  // go get the offending widget
      {
          Widget *children = NULL;
          int number = 0;
          XtVaGetValues ( menu_widget, XmNchildren, &children,
             XmNnumChildren, &number, NULL );
          if ( entry_number < 0 || entry_number > number ) return;
          if ( children == NULL ) return;
          if ( children[entry_number+TB_CHILD_OFFSET] != NULL )
             XtSetSensitive ( children[entry_number+TB_CHILD_OFFSET], True );
      }
   }
}

// member function to make a menu entry insensitive ( grayed )
void  evm_shadow_bar::disable_entry ( int entry_number )
{
    if ( entry_number >= 0 && entry_number < num_entries )
    {
      Gray[entry_number] = False;  // do the data structure 1st
      if ( menu_widget )  // go get the offending widget
      {
          Widget *children = NULL;
          int number = 0;
          XtVaGetValues ( menu_widget, XmNchildren, &children,
             XmNnumChildren, &number, NULL );
          if ( entry_number < 0 || entry_number > number ) return;
          if ( children == NULL ) return;
          if ( children[entry_number+TB_CHILD_OFFSET] != NULL )
            XtSetSensitive ( children[entry_number+TB_CHILD_OFFSET], False );
      }
   }
}
void  evm_shadow_bar::show_entry ( int entry_number )
{
    if ( entry_number >= 0 && entry_number < num_entries)
    {
        if (menu_widget)
        {
            Widget *childern = NULL;
            int number = 0;
            XtVaGetValues ( menu_widget, XmNchildren, &childern,
                            XmNnumChildren, &number, NULL);
            if (entry_number > number)    return;
            if (!childern)    return;
            if (childern[entry_number] && !XtIsManaged(childern[entry_number+TB_CHILD_OFFSET]))
                XtManageChild(childern[entry_number+TB_CHILD_OFFSET]);
        }
    }
}

void evm_shadow_bar::hide_entry ( int entry_number )
{
    if ( entry_number >= 0 && entry_number < num_entries)
    {
        if (menu_widget)
        {
            Widget *childern = NULL;
            int number = 0;
            XtVaGetValues ( menu_widget, XmNchildren, &childern,
                            XmNnumChildren, &number, NULL);
            if (entry_number > number)    return;
            if (!childern)    return;
            if (childern[entry_number+TB_CHILD_OFFSET] && XtIsManaged(childern[entry_number+TB_CHILD_OFFSET]))
                XtUnmanageChild(childern[entry_number+TB_CHILD_OFFSET]);
        }
    }
}

// sets the toggle state for a given widget
void evm_shadow_bar::set_toggle ( int entry_number, int set_state ) // added 1-15-93 VG
{
    if ( entry_number >= 0 && entry_number < num_entries ) 
    {
      Set[entry_number] = set_state;  // do the data structure 1st
      if ( menu_widget )  // go get the offending widget
      {
          Widget *children = NULL;
          int number = 0;
          XtVaGetValues ( menu_widget, XmNchildren, &children,
             XmNnumChildren, &number, NULL );
          if ( entry_number < 0 || entry_number > number ) return;
          if ( children == NULL ) return;
          if ( children[entry_number] != NULL )
          if ( !XmIsToggleButton(children[entry_number+TB_CHILD_OFFSET] )  ) return;
          XtVaSetValues ( children[entry_number+TB_CHILD_OFFSET], // widget
             XmNset, set_state, NULL ); // get sens.
      }
   }
}

void evm_shadow_bar::set_text_callback ( int entry_number, XtCallbackProc callback )
{
  Widget text = get_widget( entry_number );
  if ( XmIsTextField( text ) ) // continue
    {
      // should we remove any callbacks that may have been present ? - no.
      XtAddCallback( text, XmNactivateCallback, 
		     (XtCallbackProc) callback, reinterpret_cast<XtPointer>(entry_number));
    }
}

void evm_shadow_bar::set_spinbox_callback ( int entry_number, XtCallbackProc callback ) 
{
  Widget spin = get_widget( entry_number );
  if ( XtIsSubclass( spin, xmSimpleSpinBoxWidgetClass ) ) // continue
      XtAddCallback( spin, XmNvalueChangedCallback, 
		     (XtCallbackProc) callback, reinterpret_cast<XtPointer>(entry_number));
}

void evm_shadow_bar::set_combobox_callback ( int entry_number, XtCallbackProc callback )
{
  Widget combo = get_widget( entry_number );
  if ( XmIsComboBox(combo) ) // continue
      XtAddCallback( combo, XmNselectionCallback, 
		     (XtCallbackProc) callback, reinterpret_cast<XtPointer>(entry_number));
}  

void evm_shadow_bar::set_label ( int entry_number, char *value )
{
  Widget labelish = get_widget( entry_number );
  if ( XmIsLabel( labelish ) ) // continue
    {
      change_motif_label ( labelish, value );
    }
}

void evm_shadow_bar::set_text_value ( int entry_number, const char *value )
{
  Widget text = get_widget( entry_number );
  if ( XmIsTextField( text ) ) // continue
    {
      if ( value == NULL ) value = "";
      XmTextFieldSetString (text, (char*)value ); 
    }
}
 
void evm_shadow_bar::set_spinbox_list ( int entry_number, char_list_xt *contents, int init_value, int do_sort )
{
  Widget spin = get_widget( entry_number );
  if ( XtIsSubclass( spin, xmSimpleSpinBoxWidgetClass ) ) // continue
    {
      if ( contents )
	{
	  if (do_sort != 0) contents->sort_list(); // dogma!
	  XmStringTable st = contents->create_string_table();
	  
	  //get the freeking text widget!!!!
	  Widget textf = NULL;
	  XtVaGetValues (spin, XmNtextField, &textf, NULL );  
	  if ( textf )
	    {
	      XtVaSetValues( spin,
			     XmNspinBoxChildType, XmSTRING, 
			     XmNnumValues, contents->list_length(),
			     XmNvalues, st, 
			     XmNposition, 0,
			     NULL );
	    }
	  contents->destroy_string_table();
	  if ( init_value >= 0 ) // initialize the d--n thing 3-28-02 VG
	    {
	      char *init_str = contents->get_entry (init_value);
	      if ( init_str )
		{
		  XmString istr = XmStringCreateLtoR( init_str, XmSTRING_DEFAULT_CHARSET);
		  XmSimpleSpinBoxSetItem (spin, istr);
		  XmStringFree ( istr );
		}
	    }
	}
    }
}

void evm_shadow_bar::set_combobox_list ( int entry_number, char_list_xt *contents, int init_value, int do_sort )
{ 
  Widget combo = get_widget( entry_number );
  int num_vis = 0;
  if ( XmIsComboBox(combo) ) // continue
    {
      if ( contents )
	{
	  if (do_sort != 0) contents->sort_list(); // elective sort 3-28-02 VG
	  num_vis = contents->list_length();
	  XmStringTable st = contents->create_string_table();
	  XtVaSetValues( combo, XmNitems, st, 
			 XmNitemCount, num_vis,
			 XmNvisibleItemCount, num_vis >= 10 ? 10 : num_vis,
			 NULL );
	  
	  contents->destroy_string_table();
	  if ( init_value >= 0 ) // initialize the d--n thing 3-28-02 VG
	    {
	      char *init_str = contents->get_entry (init_value);
	      if ( init_str )
		{
		  XmString istr = XmStringCreateLtoR( init_str, XmSTRING_DEFAULT_CHARSET);
		  XmComboBoxSelectItem (combo, istr);
		  XmStringFree ( istr );
		}
	    }
	}
    }
}

void evm_shadow_bar::set_optionmenu_popup ( int entry_number, Widget menu ) 
{
  Widget omb = get_widget( entry_number );
  if ( XmIsRowColumn (omb) ) // continue
    {
      if ( menu )
	{
	  XtVaSetValues ( omb, XmNsubMenuId, menu, NULL );
	}
    }
}

int evm_shadow_bar::type_entry( int entry_number )  // what type of thing is it
{
  if ( entry_number >= 0 && entry_number < num_entries ) 
    {
      return ( Entry[entry_number] ); 
    }
  else return -1;
}

void evm_shadow_bar::insert_pixmap ( int entry_number, char *resource, Pixmap pix )
{
  if ( entry_number >= 0 && entry_number < num_entries ) 
    {
      Widget wid = get_widget( entry_number );
      if ( wid )
	{  // note that there is no error checkinon arg_resource to ensure the type matches the widget
	  XtVaSetValues( wid, XmNlabelType, XmPIXMAP, resource, pix, NULL );
	}
    }  
}




//   #####   ####    ####   #       #####     ##    #####
//     #    #    #  #    #  #       #    #   #  #   #    #
//     #    #    #  #    #  #       #####   #    #  #    #
//     #    #    #  #    #  #       #    #  ######  #####
//     #    #    #  #    #  #       #    #  #    #  #   #
//     #     ####    ####   ######  #####   #    #  #    #

evm_toolbar::evm_toolbar ( Widget parent, int numof ) :
  evm_multimenu ( parent, numof ), config_box (NULL),
  control_widget (0), toolbar_proxy(0),
  bars(NULL), num_bars(numof),
  thumb1(None), thumb2(None), enter_notify_callback(NULL)
{
  toolbar_proxy = new Widget [numof];  // thumbs
  bars = new evm_shadow_bar *[numof];  // array of shadow toolbars
  if (menus == NULL)  menus = new evm_shadow_menu *[numof];  // array of shadow menus
  num_bars = numof;    // note that the # you create with is the
  
  current_active = -2;  // REALLY nobody active
  creation_parent =  parent;
  info_pointer = NULL;  int nn;
  for ( nn=0; nn<num_bars; nn++)
    {
      toolbar_proxy[nn] = NULL;
      bars[nn] = NULL;
      menus[nn] = NULL;
    }
  if (dummy) {
      delete dummy;
      dummy = NULL; // delete the old dummy from evm_multimenu
  }
  dummy = new evm_shadow_menu( "Default", (XtCallbackProc)NULL, NULL );
  dummy->menu_entry ( 0, False, False, 0, None );
  
  dock_widget = parent;
  
  if ( !XmIsRowColumn( dock_widget) )
    fprintf ( stderr, "evm_toolbar constructor - parent widget is not Motif RowColumn\n" );
  
  XtVaSetValues( dock_widget,  
		 XmNresizeWidth, True,
		 XmNspacing, 0,
		 XmNmarginHeight, 0,
		 XmNisAligned, False,
		 XmNorientation, XmVERTICAL,
		 XmNmarginWidth, 0, NULL);
  
  //   dock_cursor = XCreateFontCursor (XtDisplay(dock_widget), XC_double_arrow );
}

evm_toolbar::~evm_toolbar()
{
    if( menus ) {
        for ( int i = 0; i<num_menus; i++ ) { // de-populate it
            delete menus[i];
            menus[i] = NULL;
        }
        delete[] menus;
     }
     menus = NULL;

     if( dummy ) delete dummy;
     dummy = NULL;
     if (toolbar_proxy) delete[] toolbar_proxy;
     toolbar_proxy = NULL;
     if (bars)
     {
         for ( int nn=0; nn<num_bars; nn++)
         {
             if (bars[nn]) 
             {
                 delete bars[nn];
                 bars[nn] = NULL;
             }
         }

         delete [] bars;
         bars = NULL;
     }
     XFreePixmap ( XtDisplay(dock_widget), thumb1 ); 
     XFreePixmap ( XtDisplay(dock_widget), thumb2 );
//   XFreeCursor ( XtDisplay(dock_widget), dock_cursor );
}

void evm_toolbar::finalize()
{
  Arg args[25];
  Cardinal ac = 0;
  XmString xmstr = NULL;
  int nn = 0, tbp = 0, menu_number = 0;
  char proxyname[80];
  
  
  Pixmap mask;
  XpmAttributes attributes;
  //int xpmstatus = 0;
  
  XtVaGetValues ( dock_widget, XmNdepth, &attributes.depth, XmNcolormap, &attributes.colormap,  NULL);
  
  // Specify the visual to be used and set the XpmAttributes mask.  
  attributes.visual = DefaultVisual ( XtDisplay(dock_widget), DefaultScreen (XtDisplay(dock_widget)));
  attributes.valuemask = XpmDepth | XpmColormap | XpmVisual;
  
  // Create the pixmap  
  /*xpmstatus =*/ XpmCreatePixmapFromData ( XtDisplay(dock_widget),
					DefaultRootWindow (XtDisplay(dock_widget)), 
					const_cast<char**>(thumbh_xpm), &thumb1, &mask, 
					&attributes );
  // The mask isn't used, so free it if one was created.  
  if ( mask )
    XFreePixmap( XtDisplay(dock_widget), mask );
  
  // Create the pixmap  
  /*xpmstatus =*/ XpmCreatePixmapFromData ( XtDisplay(dock_widget),
					DefaultRootWindow (XtDisplay(dock_widget)), 
					const_cast<char**>(thumbv_xpm), &thumb2, &mask,  
					&attributes );  
  
  // The mask isn't used, so free it if one was created.  
  if ( mask ) XFreePixmap( XtDisplay(dock_widget), mask );

  evm_shadow_menu *numenu = NULL; // make menus 1st, they may be used
  for ( nn=0; nn< num_bars; nn++) // in toolbars components
    {
      if ( menus[nn] )
	{
	  numenu = get_menu ( nn );  // get new menu
	  if ( numenu )
	    {
	      numenu->create_pullright ( dock_widget );  // and install it.create_menu
	    }
	}
    }

  for ( nn=0; nn< num_bars; nn++)
    {
      if ( bars[nn] ) 
	{
	    bars[nn]->build_container ( dock_widget, thumb1 );  

        // 100136 05-16-2005 MEM - begin
        // attach the enter_notify handler on the shadow bar's undocker
        Widget undocker = bars[nn]->get_undocker();
        if (undocker && enter_notify_callback)
        {
            XtVaSetValues(undocker,  XmNuserData, reinterpret_cast<XtPointer>(nn), NULL);
            XtAddEventHandler(undocker, EnterWindowMask|LeaveWindowMask, False, 
                              (XtEventHandler)enter_notify_callback, (XtPointer)this);
        }
        // 100136 05-16-2005 MEM - end
 	    for ( tbp=0; tbp < bars[nn]->get_num_entries(); tbp++) // scan contents for ombs..
	      {
		if ( bars[nn]->type_entry(tbp) == XmValOPTIONMENU ) // found
		  {
		    menu_number = bars[nn]->get_cascade_menu(tbp); // hook up menu
		    if ( menu_number>= 0 )
		      bars[nn]->set_optionmenu_popup ( tbp, get_menu (menu_number)->get_menu_widget() ); // eek
		  }
	      }
	}
    }

  ac = 0;  // make the container for the toggles
  XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
  XtSetArg(args[ac], XmNresizeHeight, False ); ac++;
  XtSetArg(args[ac], XmNresizeWidth, False ); ac++;
  XtSetArg(args[ac], XmNmarginHeight, 0); ac++;
  XtSetArg(args[ac], XmNmarginWidth, 0); ac++;
  XtSetArg(args[ac], XmNheight, HORZ_THUMB_HEIGHT ); ac++;
  control_widget = XmCreateRowColumn( dock_widget, (String)"toolbar_proxy", args, ac);
  for ( nn=0; nn<num_bars; nn++ ) // make proxy toggles for toolbars.
    {
      if ( bars[nn] ) 
	{
	  sprintf ( proxyname, "tbproxy%d", nn );
	  ac = 0;
	  xmstr = XmStringCreateLtoR( (char *)" ", XmSTRING_DEFAULT_CHARSET); // no strings!
	  XtSetArg(args[ac], XmNlabelString, xmstr );  ac++;
	  if ( thumb2 )
	    {
	      XtSetArg(args[ac], XmNselectPixmap, thumb2 ); ac++;
	      XtSetArg(args[ac], XmNlabelType, XmPIXMAP ); ac++;
	      XtSetArg(args[ac], XmNwidth, 30 ); ac++;
	      XtSetArg(args[ac], XmNheight, 10 ); ac++;
	      XtSetArg(args[ac], XmNshadowThickness, 0); ac++;
	    }
	  else
	    {
	      XtSetArg(args[ac], XmNwidth, HORZ_THUMB_WIDTH ); ac++;
	      XtSetArg(args[ac], XmNheight, HORZ_THUMB_HEIGHT ); ac++;
	      XtSetArg(args[ac], XmNshadowThickness, 2 ); ac++;
	    }
	  XtSetArg(args[ac], XmNindicatorSize, HORZ_THUMB_HEIGHT ); ac++;
	  XtSetArg(args[ac], XmNrecomputeSize, False ); ac++;
	  XtSetArg(args[ac], XmNindicatorOn, False ); ac++;
	  XtSetArg(args[ac], XmNset, True ); ac++;
	  XtSetArg(args[ac], XmNuserData, reinterpret_cast<XtPointer>(nn)); ac++;
	  XtSetArg(args[ac], XmNmarginHeight, 0 ); ac++;
	  XtSetArg(args[ac], XmNmarginWidth, 1); ac++;
	  toolbar_proxy[nn] = XmCreateToggleButton( control_widget, proxyname, args, ac);
	  //   XtManageChild( toolbar_proxy[nn] );  // -- dont do this...
	  XtAddCallback( toolbar_proxy[nn], XmNvalueChangedCallback, 
			 evm_toolbar::toggle_changed, (XtPointer)this );

      // 95700 05-07-2005 MEM this is only a partial solution b/c we don't
      // have access to the close thumbs which are internal to the shadowmenu
      // user can add a callback to handle getting this information
      if (enter_notify_callback)
      {
          // 100136 05-16-2005 MEM - added the leave window mask so we get notified
          // when the pointer has moved off the widget.
          XtAddEventHandler(toolbar_proxy[nn], EnterWindowMask|LeaveWindowMask, False, // 12-6-04 VG
                            (XtEventHandler)enter_notify_callback, (XtPointer)this);
      }
	  XmStringFree((XmString)xmstr );

	}
    }
  XtManageChild( control_widget );
}


// 95700 05-07-2005 MEM this is only a partial solution b/c we don't
// have access to the close thumbs which are internal to the shadowmenu
void evm_toolbar::set_thumb_entry_callback(XtCallbackProc callback)
{
    enter_notify_callback = callback;
}

Widget evm_toolbar::get_toolbar_proxy( int which ) 
{
  if ( which >= 0 && which < num_bars )
    return toolbar_proxy[which];
  else return NULL; 
}

evm_shadow_bar *evm_toolbar::get_toolbar ( int bar_number )  // gets the toolbar recipe 
{
  if ( bar_number >= 0 && bar_number < num_bars )
    return bars[bar_number];
  else return NULL; 
}
  
Widget evm_toolbar::get_toolbar_widget( int which, int entry ) // widgets in toolbars 4-8-02 VG
{
  evm_shadow_bar *target = get_toolbar ( which ); 
  if ( target )
    {
      return  ( target->get_widget (entry) );
    }
  return NULL;
}

void evm_toolbar::bar_insert_pixmap ( int bar_number, int entry_number, char *resource, Pixmap pix )
{
  evm_shadow_bar *target = get_toolbar ( bar_number ); 
  if ( target )
    {
      target->insert_pixmap ( entry_number, resource, pix );
    }
}

void evm_toolbar::create_toolbar_entry ( int bar_number, int XmVaType, 
					 int is_sensitive, int is_set,
					 int pullright_entry, Pixmap label_pix,
					 const char *optname, int anchor  )
{
  evm_shadow_bar *tmenu = get_toolbar ( bar_number );
  if ( tmenu )
    tmenu->bar_entry ( XmVaType, is_sensitive, is_set, pullright_entry, label_pix, optname, anchor );
}

void evm_toolbar::create_toolbar ( int bar_number, const char* name, XtCallbackProc callback, int form )
{
  char gen_name[20];
  if ( bar_number >= 0 && bar_number < num_bars )
    {
      if ( bars[bar_number] != NULL ) // dump old, if exists
	{
	  delete bars[bar_number];
	  bars[bar_number] = NULL;
	}
      if ( name == NULL ) // make name if none given
	{
          sprintf ( gen_name, "toolbar%d", bar_number ); 
          bars[bar_number] = new evm_shadow_bar( gen_name, callback, get_info_pointer(), this, bar_number, form );
	}
      else 
	{
	  bars[bar_number] = new evm_shadow_bar( (char*)name, callback, get_info_pointer(), this, bar_number,form );
	}
    }
}

void evm_toolbar::hide_toolbar ( int tb_number ) // hides toolbar, thumb.
{
  evm_shadow_bar *target = get_toolbar ( tb_number ); // get the toolbar recipe 
  if ( target )
    {
      target->toolbar_hide();  // un-visualize...
    }
  if ( toolbar_proxy[tb_number] )  // hide the restore button too
    {
      XtVaSetValues( toolbar_proxy[tb_number], XmNset, True, NULL ); // set the toggle
      if ( XtIsManaged ( toolbar_proxy[tb_number] ) )
	XtUnmanageChild ( toolbar_proxy[tb_number] );
    }
  if (config_box) // update config box 
    if (XtIsManaged(config_box)) // if up
      {
	XtCallCallbacks ( config_box, XmNmapCallback, (XtPointer)this ); 
      }
}

void evm_toolbar::min_toolbar ( int tb_number ) // minimizes toolbar view.
{
  evm_shadow_bar *target = get_toolbar ( tb_number ); // get the toolbar  
  if ( target )
    {
      target->toolbar_min();  // directive to unmanage toolbar
    }
  if ( toolbar_proxy[tb_number] ) // and display the restore button
    {
      XtVaSetValues( toolbar_proxy[tb_number], XmNset, True, NULL ); // set the toggle
      XtManageChild ( toolbar_proxy[tb_number] ); // make it show up
    }
  if (config_box) // update config box 
    if (XtIsManaged(config_box)) // if up
      {
	XtCallCallbacks ( config_box, XmNmapCallback, (XtPointer)this ); 
      }
}

void evm_toolbar::max_toolbar ( int tb_number ) // maximizes the toolbar
{
  evm_shadow_bar *target = get_toolbar ( tb_number ); // get the toolbar   
  if ( toolbar_proxy[tb_number] ) // hide the retore button
    {
      XtUnmanageChild ( toolbar_proxy[tb_number] );
      XtVaSetValues( toolbar_proxy[tb_number], XmNset, True, NULL ); // set the toggle
    }  
  if ( target )
    {
      target->toolbar_max(); // directive to manage the toolbar
    }
  if (config_box) // update config box 
    if (XtIsManaged(config_box)) // if up
      XtCallCallbacks ( config_box, XmNmapCallback, (XtPointer)this ); 
} 

int evm_toolbar::state_toolbar ( int tb_number ) // what is it doing...
{
  int vstate = EvmTOOLBAR_NA;
  evm_shadow_bar *target = get_toolbar ( tb_number );  
  if ( target )
    {
      vstate = target->get_visual_state();
    } 
  return vstate;
} 

void evm_toolbar::DebugDump()
{
  int i;

  fprintf ( stderr, "DebugDump() for evm_toolbar  0x%tX, dockw = %s,  \n",
	    (uintptr_t)this,
	     dock_widget? XtName(dock_widget):"None" );
  fprintf ( stderr, "%d menu slots, active menu = %d, info_ptr = 0x%tX\n",
	    num_menus, current_active, (uintptr_t)info_pointer ); // 32_to_64_porting
  fprintf ( stderr, "Creation parent widget = 0x%tX ( %s )\n", 
	    (uintptr_t)creation_parent, creation_parent? XtName(creation_parent):"" ); // 32_to_64_porting
  for (  i=0; i< num_bars; i++)
    if ( bars[i] == NULL ) fprintf ( stderr, "bar[%d] = NULL\n", i );
    else
      {
	fprintf ( stderr, " ----  bar[%d] = 0x%tX\n",i, (uintptr_t)bars[i] ); // 32_to_64_porting
	if ( bars[i] )
	  bars[i]->DebugDump();
      }
  for (  i=0; i< num_menus; i++)
    if ( menus[i] == NULL ) fprintf ( stderr, "menu[%d] = NULL\n", i );
    else
      {
	fprintf ( stderr, " ----  menu[%d] = 0x%tX\n",i, (uintptr_t)menus[i] ); // 32_to_64_porting
	if ( menus[i] )
	((evm_shadow_bar *)menus[i])->DebugDump();
      }
   fprintf ( stderr, " ----  menu[dummy] = 0x%tX\n", (uintptr_t)dummy );
   if ( dummy ) dummy->DebugDump();
}
void evm_toolbar::toggle_changed ( Widget widget, XtPointer cdata, XtPointer call_data  )
{
  evm_toolbar *control = ( evm_toolbar *)cdata;
  XmToggleButtonCallbackStruct *tcx = (XmToggleButtonCallbackStruct *)call_data;
  
  if ( tcx->set == False )
    {
      int toolbar_number = 0;
      XtVaGetValues( widget, XmNuserData, &toolbar_number, NULL );
      control->max_toolbar ( toolbar_number );
      ///102899 for linux drawing issues 9-15-05 VG
      XtUnmanageChild ( XtParent(XtParent(widget)) );
      XtManageChild (  XtParent(XtParent(widget)) );
    }
}

void evm_toolbar::set_bar_callback ( int bar_number, XtCallbackProc callback )
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->set_callback ( callback );
}

void evm_toolbar::enable_bar_entry ( int bar_number, int entry_number )  
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->enable_entry( entry_number );
}

void evm_toolbar::disable_bar_entry ( int bar_number, int entry_number )
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->disable_entry(entry_number);
}

void evm_toolbar::show_bar_entry ( int bar_number, int entry_number )
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if (tbar)
    tbar->show_entry(entry_number);
}

void evm_toolbar::hide_bar_entry( int bar_number, int entry_number )
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if (tbar)
    tbar->hide_entry(entry_number);
}

void evm_toolbar::set_bar_toggle ( int bar_number, int entry_number, int set_state )
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->set_toggle( entry_number, set_state );
}

int evm_toolbar::bar_entry_sensitive ( int bar_number, int entry_number ) 
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    return ( tbar->is_entry_sensitive( entry_number) );
  else return ( False );
}

int evm_toolbar::bar_toggle_set ( int bar_number, int entry_number ) 
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    return ( tbar->is_toggle_set(entry_number) );
  else return ( False );
}

void evm_toolbar::set_bar_text_callback ( int bar_number, int entry_number, XtCallbackProc callback ) 
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->set_text_callback ( entry_number, callback );
}

void evm_toolbar::set_bar_spinbox_callback ( int bar_number, int entry_number, XtCallbackProc callback ) 
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->set_spinbox_callback ( entry_number, callback );
}

void evm_toolbar::set_bar_combobox_callback ( int bar_number, int entry_number, XtCallbackProc callback )
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->set_combobox_callback ( entry_number, callback );
}

void evm_toolbar::set_bar_label ( int bar_number, int entry_number, char *value ) 
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->set_label ( entry_number, value );
}

void evm_toolbar::set_bar_text_value ( int bar_number, int entry_number, char *value ) 
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->set_text_value ( entry_number, value );
}

void evm_toolbar::set_bar_spinbox_list ( int bar_number, int entry_number,  char_list_xt *contents, int init_value, int do_sort ) 
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->set_spinbox_list ( entry_number, contents, init_value, do_sort );
}

void evm_toolbar::set_bar_combobox_list ( int bar_number, int entry_number, char_list_xt *contents, int init_value, int do_sort ) 
{
  evm_shadow_bar *tbar = get_toolbar ( bar_number );
  if ( tbar )
    tbar->set_combobox_list ( entry_number, contents, init_value, do_sort );
}
 

void evm_toolbar::set_bar_optionmenu (  int  , int  , int   )
{
}

void evm_toolbar::set_bar_optionmenu_callback ( int  , int  , XtCallbackProc   )
{
}

