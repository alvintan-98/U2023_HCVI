// Revision History: (most recent first)
//
//    yyyy-mm-dd  engineer comments
//    2001-02-22  ming     LTXun06485: created.


#include <spec_finder.hxx>


void spec_obj_select_action ( Widget , XtPointer, XmListCallbackStruct * );
void spec_par_select_action ( Widget , XtPointer, XmListCallbackStruct * );
void dump_finder_dialog(Widget, XtPointer, XtPointer);
void finder_cancel_callback(Widget, XtPointer, XtPointer);
static EVO_Spec * env_spec ( char* spec_name );


/************************************************************************
 *  function : resize_handler                                           * 
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *  fixed "finder growth" LTXun25416 05-12-03                           *
 ************************************************************************/
static void  resize_handler( Widget, XtPointer client_data, XEvent *event ) 
{   
    spec_finder* finder = ( spec_finder* )client_data;

    switch( event->type ) {
        case ConfigureNotify : 
            {
                Dimension height = 0;
                if ( finder ) {
                    Widget main_form = finder->GetWidget( spec_finder::FINDER_MAIN );
                    XtVaGetValues( main_form, XmNheight, &height, NULL );

                    height = ((event->xconfigure.height - 90) > 0) 
                                ? event->xconfigure.height - 90
                                : height;
                    XtVaSetValues( main_form, XmNheight, height, NULL );                    
                }
            }
            break;
        default:
            break;
    }
}

void spec_obj_select_action ( Widget , XtPointer user_data, XmListCallbackStruct *callback_data )
{

   spec_finder * finder = ( spec_finder * ) user_data;
 
   char *string = NULL, *text = NULL;
   XmStringGetLtoR( callback_data->item, XmSTRING_DEFAULT_CHARSET, &string );
   strncpy ( finder->local_spec_obj_name, string, OBJECT_NAME_LENGTH );
   finder->fill_spec_par_list ( string);
   if ( ! finder->first_round )
       XmTextSetString ( finder->spec_val_text, (char *)"" );
   if (string) XtFree ( (char*)string );
}


void spec_par_select_action ( Widget , XtPointer user_data, XmListCallbackStruct *callback_data )
{

   spec_finder * finder = ( spec_finder * ) user_data;
 
   char buffer[1024]; //99182 
   char *string = NULL, *text = NULL;
   XmStringGetLtoR( callback_data->item, XmSTRING_DEFAULT_CHARSET, &string );
   strncpy ( finder->local_spec_par_name, string, OBJECT_NAME_LENGTH );
   if (string) XtFree ( string );
   sprintf ( buffer, "%s", EV_NS(finder->local_spec_par_name )); 
   XmTextSetString ( finder->spec_val_text, buffer );
}


void dump_finder_dialog(Widget, XtPointer user_data, XtPointer)
{
   spec_finder * finder = ( spec_finder * ) user_data;
 
   if ( finder->finder_dialog )
       {
       XtUnrealizeWidget ( finder->finder_dialog );
       finder->finder_dialog = NULL;
       finder->main_form = NULL;
       finder->selector_form = NULL;
       finder->spec_obj_form = NULL;
       finder->spec_obj_title = NULL;
       finder->spec_obj_list = NULL;
       finder->spec_par_form = NULL;
       finder->spec_par_title = NULL;
       finder->spec_par_list = NULL;
       finder->spec_val_label = NULL;
       finder->spec_val_text = NULL;
       finder->type_unit_label = NULL;
       finder->type_unit_value = NULL;
       finder->local_spec_obj_name[0] = '\0';
       finder->local_spec_par_name[0] = '\0';
       }
}

void finder_cancel_callback(Widget, XtPointer , XtPointer)
{
    // do_nothing    
}

EVO_Spec * env_spec ( char* spec_name )
{
    SharedMemory::lock shmLock;
    return ( ( spec_name && strlen( spec_name ) ) ? (EVO_Spec*) TR_FindSymbol ( spec_name, EV_SPEC ) : NULL );
}


spec_finder::spec_finder()
    {
    finder_dialog = NULL;
    main_form = NULL;
    selector_form = NULL;
    spec_obj_form = NULL;
    spec_obj_title = NULL;
    spec_obj_list = NULL;
    spec_par_form = NULL;
    spec_par_title = NULL;
    spec_par_list = NULL;
    spec_val_label = NULL;
    spec_val_text = NULL;
    type_unit_label = NULL;
    type_unit_value = NULL;

    expression = NULL;
    first_round = TRUE;
    screening_method = 0;
    }


void spec_finder::destroy()
    {
    dump_finder_dialog ( NULL, this, NULL );
    }


char * spec_finder::get_spec_value()
    {

    return ( spec_val_text? XmTextGetString ( spec_val_text ) : NULL );
    
    }


void spec_finder::fill_spec_obj_list ()
{

   SharedMemory::lock shmLock;
   char_list_xt *SuperItems = NULL;
   int count = TR_GetNumOfNames ( EV_SPEC );
   boolean found_value = FALSE;
   
   XtVaSetValues ( spec_obj_list, XmNitems, NULL, XmNitemCount, 0, NULL );

   if ( count > 0 )
       {
       SuperItems = new char_list_xt ( count, OBJECT_NAME_LENGTH );
       TR_GetNameList ( SuperItems->get_list(), count, OBJECT_NAME_LENGTH, EV_SPEC );
       
       SuperItems->sort_list();
       XmListAddItems ( spec_obj_list, SuperItems->create_string_table(), count, 0 );
       XmListDeselectAllItems( spec_obj_list );
       
       char * spec_obj_name = NULL;
       for (int i = 0 ; i < count ; i ++ )
           {
           spec_obj_name = SuperItems->get_entry (i);
           if ( has_value ( spec_obj_name ) )
               {
               XmListSelectPos ( spec_obj_list, i + 1, TRUE );
               XmListSetPos ( spec_obj_list, i + 1 );
               found_value = TRUE;
               break;
               }
           }
       delete SuperItems;
       SuperItems = NULL;
       }

   if (!found_value)
       {
       const char* expr_expr = NULL;
       const char* expr_value = NULL;
       char buffer[1024];
       if ( expression )
           {
           expr_expr = expression->DisplayCell(ev_ShowExpr);
           expr_value = expression->DisplayCell(ev_ShowValue);
           if ( expr_expr == NULL )
               expr_expr = "";
           if ( expr_value == NULL )
               expr_value = "";
           sprintf ( buffer,"%s %s",EV_NS( expr_expr ), EV_NS( expr_value ) );
           XmTextSetString ( spec_val_text,  buffer );
           }
       }
}


boolean spec_finder::has_value ( char *spec_obj_name)
{
   SharedMemory::lock shmLock;
   int count = 0;
   
   EVO_Spec *obj_spec = NULL;
   int list_param = 0;
   EVO_Parameter *parm_spec = NULL;
   Expr *expr_spec = NULL;
   ExprType expr_type_spec;
   const char *type_spec = NULL;
   const char *our_type = NULL;
   
   const char* parm_expr_expr = NULL;
   const char* parm_expr_value = NULL;
   
   const char* expr_expr = NULL;
   const char* expr_value = NULL;
   if ( expression )
       {
       expr_expr = expression->DisplayCell(ev_ShowExpr);
       expr_value = expression->DisplayCell(ev_ShowValue);
       if ( ( expr_expr == NULL ) || ( expr_value == NULL ) )
           return FALSE;
       
       ExprType expr_type = expression->GetExprType();
       if ( expr_type != 0 )
           our_type = expr_type.PrintType();
       
       }
   else
       return FALSE;
   
      
  
   obj_spec = env_spec ( spec_obj_name );
   count = obj_spec->NumberOfParameters();
   if ( (count > 0) && ( our_type != NULL) )
       {
       for ( list_param = 0; list_param < count; list_param ++ )
           {
           parm_spec = obj_spec->GetParameter(list_param);
           // If the user leaves a blank row in the spec sheet,
           // the EVO_Parameter for that row will be NULL.  2004-01-26 jhj
           expr_spec = parm_spec ?
               parm_spec->GetExpr ( EVO_Parameter::SELECTED ) :
               NULL;
           if ( expr_spec )
               {
               expr_type_spec = expr_spec->GetExprType();
               type_spec = expr_type_spec.PrintType();
               parm_expr_value = expr_spec->DisplayCell(ev_ShowValue);
               if (( strcmp ( EV_NS(parm_spec->GetName()), EV_NS(expr_expr) ) == 0 )
                   && ( strcmp ( EV_NS(parm_expr_value), EV_NS(expr_value) ) == 0 ) )
                   {
                   switch (screening_method)
                       {
                       case 1:
                           if ( expr_type_spec.IsAnyRealCompatible() ) return TRUE;
                           break;
                       case 2:
                           if ( expr_spec->IsIntegerScalar() ) return TRUE;
                           break;
                       default:
                           if ( strcmp ( EV_NS(type_spec), EV_NS(our_type) ) == 0 ) return TRUE;
                       }
                   }
               }
           }
       
       }
   return FALSE;
}


void spec_finder::fill_spec_par_list ( char *spec_obj_name)
{
   SharedMemory::lock shmLock;
   int count = 0, entry = 0;
   char_list_xt *SubItems = NULL;

   char buffer[1024];
   EVO_Spec *obj_spec = NULL;
   int list_param = 0;
   EVO_Parameter *parm_spec = NULL;
   Expr *expr_spec = NULL;
   ExprType expr_type_spec;
   const char *type_spec = NULL;
   const char *our_type = NULL;
   const char* parm_expr_expr = NULL;
   const char* parm_expr_value = NULL;
   
   XmString spec_par_name_comp = NULL;
   
   const char* expr_expr = NULL;
   const char* expr_value = NULL;
   //const char *expr_type_name = NULL;
           
   if ( expression )
       {
       expr_expr = expression->DisplayCell(ev_ShowExpr);
       expr_value = expression->DisplayCell(ev_ShowValue);
       if ( expr_expr == NULL )
           expr_expr = "";
       if ( expr_value == NULL )
           expr_value = "";
       
       ExprType expr_type = expression->GetExprType();
       if ( expr_type != 0 )
           {
           our_type = expr_type.PrintType();
           //expr_type_name = FundementalTypeName ( expr_type.GetType() );
           }
       }
   
      
   XtVaSetValues ( spec_par_list, XmNitems, NULL, XmNitemCount, 0, NULL );
  
   obj_spec = env_spec ( spec_obj_name );
   count = obj_spec->NumberOfParameters();
   if (count > 0)
       {
       
       SubItems = new char_list_xt ( 0, OBJECT_NAME_LENGTH );
       
       for ( list_param = 0; list_param < count; list_param ++ )
           {
           parm_spec = obj_spec->GetParameter(list_param);
           // If the user leaves a blank row in the spec sheet,
           // the EVO_Parameter for that row will be NULL.  2004-01-26 jhj
           expr_spec = parm_spec ?
               parm_spec->GetExpr ( EVO_Parameter::SELECTED ) :
               NULL;
           if ( expr_spec )
               {
                    if (std::string(expr_spec->DisplayCell(ev_ShowExpr)) == "????")
                        continue;
               expr_type_spec = expr_spec->GetExprType();
               //               printf ("[%s]: ", FundementalTypeName ( expr_type_spec.GetType()) );
               type_spec = expr_type_spec.PrintType();
                if ( type_spec == NULL )
                   type_spec = "";
                //               printf ("[%s}\n ", type_spec);
               
               parm_expr_value = expr_spec->DisplayCell(ev_ShowValue);
               if ( our_type == NULL )
                   {
                   sprintf (buffer,"%s %s",EV_NS(parm_spec->GetName()), EV_NS((char*)expr_spec->DisplayCell(ev_ShowValue) ));
                   SubItems->grow_list( entry + 1 );
                   SubItems->set_entry ( entry, buffer);
                   entry++;
                   }
               else
                   {
                   boolean match = FALSE;
                   switch ( screening_method )
                       {
                       case 1: // ANY_REAL: defined in /vobs/ltx_ui/mtplib/expr_fundemental_type.hxx
                           match = expr_type_spec.IsAnyRealCompatible();
                           break;
                       case 2: // INTEGER: defined in /vobs/ltx_ui/mtplib/expr_fundemental_type.hxx
                           match = expr_spec->IsIntegerScalar();
                           break;
                       default:
                           match = ( strcmp ( EV_NS(type_spec), EV_NS(our_type) ) == 0 );
                       }
                   if ( match )
                       {
                       sprintf (buffer,"%s %s",EV_NS(parm_spec->GetName()), EV_NS((char*)expr_spec->DisplayCell(ev_ShowValue) ));
                       SubItems->grow_list( entry + 1 );
                       SubItems->set_entry ( entry, buffer);
                       entry++;

                       if  ( first_round && (spec_par_name_comp == NULL)
                             && ( strcmp ( EV_NS(parm_spec->GetName()), EV_NS(expr_expr) ) == 0 )
                             && ( strcmp ( EV_NS(parm_expr_value), EV_NS(expr_value) ) == 0 ) )
                           spec_par_name_comp = XmStringCreateSimple ( buffer );
                       }
                   }
               }
           }
       
       if (entry > 0)
           {
           SubItems->sort_list();
           XmListAddItems ( spec_par_list, SubItems->create_string_table(), entry, 0 );
           XmListDeselectAllItems( spec_par_list );
           if ( spec_par_name_comp )
               {
               XmListSelectItem ( spec_par_list, spec_par_name_comp, TRUE );
	       XmListSetPos ( spec_par_list, XmListItemPos( spec_par_list, spec_par_name_comp ) );
               XmStringFree( spec_par_name_comp );
               }
           }
       
       delete SubItems;
       SubItems = NULL;
       
       }
}

void spec_finder::set_unit_value_name( const char *expr_type_name, const char *our_type )
{
    char type_unit_value_name[1024];
    XmString s1 = NULL;

    sprintf (type_unit_value_name, "%s / %s", ( expr_type_name ? (char*) expr_type_name
                                             : "Any Type"), (our_type ? (char*) our_type : "Any Unit") );
    XtVaSetValues( type_unit_value, XmNlabelString, s1=XmStringCreateSimple(type_unit_value_name), NULL );
    if ( s1 ) {
        XmStringFree( s1 );
    }

}

void spec_finder::create_dialog( Widget parent, XtCallbackProc usercallback )
{
    Arg wargs[20];
    if ( finder_dialog == NULL ) {

        XtSetArg ( wargs[0], XmNnoResize, False );
        XtSetArg ( wargs[1], XmNresizePolicy, XmRESIZE_NONE );
    
        finder_dialog = XmCreatePromptDialog( parent, (String)"enVisionSpecFinder", wargs, 2 );
        XtManageChild( XmSelectionBoxGetChild( finder_dialog, XmDIALOG_APPLY_BUTTON));
        XtUnmanageChild( XmSelectionBoxGetChild( finder_dialog, XmDIALOG_HELP_BUTTON));
        XtUnmanageChild( XmSelectionBoxGetChild( finder_dialog, XmDIALOG_TEXT) );
        XtUnmanageChild( XmSelectionBoxGetChild( finder_dialog, XmDIALOG_SELECTION_LABEL ));
        
        XtAddCallback ( finder_dialog, XmNokCallback, (XtCallbackProc) usercallback, this );
        XtAddCallback ( finder_dialog, XmNapplyCallback, (XtCallbackProc) usercallback, this );
        XtAddCallback ( finder_dialog, XmNcancelCallback, (XtCallbackProc) finder_cancel_callback, this );
        
    
        XtSetArg ( wargs[0], XmNwidth, 400 );
        XtSetArg ( wargs[1], XmNfractionBase,   6 );
        XtSetArg ( wargs[2], XmNnoResize, False );
        XtSetArg ( wargs[3], XmNresizePolicy, XmRESIZE_ANY );
        XtSetArg ( wargs[4], XmNy, 0 );
        XtSetArg ( wargs[5], XmNheight, 250 );
    
        main_form = XtCreateManagedWidget ("mainLabelForm", xmFormWidgetClass,
                                           finder_dialog, wargs, 6 );

        XtAddEventHandler ( finder_dialog, StructureNotifyMask, False, 
                            (XtEventHandler)resize_handler, (XtPointer)this );  
    
        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_NONE );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
        XtSetArg ( wargs[4], XmNbottomOffset,    2 );
        XtSetArg ( wargs[5], XmNresizePolicy, XmRESIZE_NONE );
        spec_val_label = XtCreateManagedWidget ("Spec Value",
                                                xmLabelWidgetClass, main_form,
                                                wargs, 5 );
        
        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_NONE );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
        XtSetArg ( wargs[4], XmNleftWidget,       spec_val_label );
        XtSetArg ( wargs[5], XmNbottomOffset,    2 );
        spec_val_text = XtCreateManagedWidget ("patternExprText", xmTextWidgetClass, 
                                               main_form, wargs,6 );
        
        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
        XtSetArg ( wargs[4], XmNtopOffset,   1 );
        type_unit_label = XtCreateManagedWidget ("Type / Unit To Look For: ",
                                                xmLabelWidgetClass, main_form,
                                                wargs, 5 );
        
        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
        XtSetArg ( wargs[4], XmNleftWidget,       type_unit_label );
        XtSetArg ( wargs[5], XmNtopOffset,   1 );
        char type_unit_value_name[132];
        sprintf (type_unit_value_name, "%s / %s", "Any Type", "Any Unit" );
        type_unit_value = XtCreateManagedWidget ( type_unit_value_name,
                                                  xmLabelWidgetClass, main_form,
                                                  wargs, 6 );
        XtManageChild ( type_unit_value ); 

        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_WIDGET );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
        XtSetArg ( wargs[4], XmNfractionBase,   16 );
        XtSetArg ( wargs[5], XmNtopWidget,         type_unit_label);
        XtSetArg ( wargs[6], XmNbottomWidget,      spec_val_text);
        XtSetArg ( wargs[7], XmNbottomOffset,   1 );
        XtSetArg ( wargs[8], XmNtopOffset,    1 );
        XtSetArg ( wargs[9], XmNresizePolicy, XmRESIZE_ANY );
        selector_form = XtCreateManagedWidget ("selectorForm", xmFormWidgetClass, 
                                               main_form, wargs, 10 );
        
        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_POSITION );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_POSITION );
        XtSetArg ( wargs[4], XmNleftPosition,    0 );
        XtSetArg ( wargs[5], XmNtopOffset,    1 );
        XtSetArg ( wargs[6], XmNtopWidget,    type_unit_label );
        XtSetArg ( wargs[7], XmNrightPosition,    8 );
        XtSetArg ( wargs[8], XmNresizePolicy, XmRESIZE_ANY );
        spec_obj_form = XtCreateManagedWidget ("superForm", xmFormWidgetClass, 
                                               selector_form, wargs, 9 );
        
        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
        spec_obj_title = XtCreateManagedWidget ("Spec Objects", xmLabelWidgetClass, 
                                                spec_obj_form, wargs, 5 );
        
        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
        XtSetArg ( wargs[4], XmNtopWidget,        spec_obj_title );
        XtSetArg ( wargs[5], XmNscrollBarDisplayPolicy, XmSTATIC );
	XtSetArg ( wargs[6], XmNlistSizePolicy,XmRESIZE_IF_POSSIBLE);
        spec_obj_list = XmCreateScrolledList( spec_obj_form, (String)"superList", wargs, 7);
        XtManageChild ( spec_obj_list );
        XtAddCallback( spec_obj_list, XmNbrowseSelectionCallback,
                       (XtCallbackProc)spec_obj_select_action, this);
        
        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_POSITION );
        XtSetArg ( wargs[4], XmNleftPosition,     8 );
        XtSetArg ( wargs[5], XmNbottomOffset,   1 );
        XtSetArg ( wargs[6], XmNtopOffset,    1 );
        XtSetArg ( wargs[7], XmNresizePolicy, XmRESIZE_ANY );
        spec_par_form = XtCreateManagedWidget ("subForm", xmFormWidgetClass,
                                          selector_form, wargs, 8 );
        
        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
        spec_par_title = XtCreateManagedWidget ("Parameter Values", 
                                                xmLabelWidgetClass, spec_par_form, wargs, 4 );
        
        XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
        XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
        XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
        XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
        XtSetArg ( wargs[4], XmNtopWidget,        spec_par_title );
        XtSetArg ( wargs[5], XmNscrollBarDisplayPolicy, XmSTATIC );
	XtSetArg ( wargs[6], XmNlistSizePolicy,XmRESIZE_IF_POSSIBLE);
        spec_par_list = XmCreateScrolledList( spec_par_form, (String)"subList", wargs, 7 );
        XtManageChild ( spec_par_list );
        XtAddCallback( spec_par_list, XmNbrowseSelectionCallback,
                       (XtCallbackProc)spec_par_select_action, this);
    }
}

void spec_finder::manage(Widget parent, Expr *expr, XtCallbackProc usercallback)
{

    const char *our_type = NULL;
    const char *expr_type_name = NULL;
    if ( expr )
        {
        expression = expr;
        ExprType expr_type = expr->GetExprType();
        if ( expr_type != 0 )
            {
            // New filters added here
            if ( expr_type.HasTheAnyRealType() )
                {
                expr_type = ExprType( EXPR_ANY_REAL );
                screening_method = 1;
                }
            else if ( expr_type.GetType() == EXPR_INTEGER ||  expr_type.GetType() == EXPR_UNSIGNED)
                screening_method = 2;
            else
                screening_method = 0;

            our_type = expr_type.PrintType();
            expr_type_name = FundementalTypeName ( expr_type.GetType() );
            }
        }
    // create dialog if necessary
    create_dialog( parent, usercallback );
    set_unit_value_name( expr_type_name, our_type );

    SharedMemory::lock shmLock;
    XtVaSetValues ( spec_obj_list, XmNitems, NULL, XmNitemCount, 0, NULL );
    XtVaSetValues ( spec_par_list, XmNitems, NULL, XmNitemCount, 0, NULL );
    
    //    XmTextSetString ( spec_val_text, "" );
    first_round = TRUE;
    fill_spec_obj_list ();
    first_round = FALSE;
    
    XtManageChild ( finder_dialog );
}


Widget spec_finder::GetWidget( int which )
{
    switch ( which ) {
        case FINDER_DLOG:
            return  finder_dialog;
        case FINDER_MAIN:
            return main_form;
        case FINDER_OBJ_LIST:
            return spec_obj_list;
        case FINDER_PAR_LIST:
            return spec_par_list;
        default: 
            return None;            
    }
}













