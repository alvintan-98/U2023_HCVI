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
/////////////////////////////////////////////////////////LabelBuilder.cpp
///////////////////////////
// started 4-8-93 VG, with bquinn bug fixes

#include <stdio.h>
#ifndef __stdlib_h
#include <stdlib.h>
#endif
#ifndef __string_h
#include <string.h>
#endif
#ifndef __signal_h
#include  <signal.h>
#endif
#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif
#ifndef _XmText_h
#include <Xm/Text.h>
#endif
#ifndef _XmForm_h
#include <Xm/Form.h>
#endif
#ifndef _XmPButton_h
#include <Xm/PushB.h>
#endif
#ifndef _XmRowColumn_h
#include <Xm/RowColumn.h>
#endif
#ifndef _XmSelectionBox_h
#include <Xm/SelectioB.h>
#endif
#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif
#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif
#ifndef _XmSeparator_h
#include <Xm/Separator.h>
#endif
#ifndef _XmFSelect_h
#include <Xm/FileSB.h>
#endif
#ifndef _XmList_h
#include <Xm/List.h>
#endif
#ifndef _XmScrolledWindow_h
#include <Xm/ScrolledW.h>
#endif
#ifndef TR_TYPEDEFS
#endif
#ifndef PRIMITIVES_H
#endif
#ifndef PATNAMES_HXX
#endif
#ifndef EV_REGEXPR_HXX
#include<EVRegExpr.hxx>  // 4-17-93 VG
#endif

#include <tool_globals.hxx>

#ifndef TESTPROG_TRIL_HXX
#endif

#ifndef TIPATTERN_HXX
#include  "TIPattern.hxx"
#endif


#define EV_SELECT_SUPER_SUB_LABEL 0   // 4-15-93
#define EV_SELECT_SUPER_SUB       1
#define EV_SELECT_SUPER           2

static int label_builder_mode = EV_SELECT_SUPER_SUB_LABEL;
static char local_super_name[80];
static char local_sub_name[80];
static char local_label_name[80];  // 4-14-93 VG

Widget label_builder_dialog = NULL;  // labelBuilderDialog
Widget main_form = NULL;             // mainLabelForm
Widget showall_toggle = NULL;        // showAllToggleButton
Widget selector_form = NULL;         // selectorForm
Widget super_form = NULL;            // superForm
Widget super_title = NULL;           // superTitleLabel
Widget super_filter = NULL;          // filterLabel
Widget super_text = NULL;            // superFilterText
Widget super_apply = NULL;           // applyButton
Widget super_list = NULL;            // superList
Widget sub_form = NULL;              // subForm
Widget sub_title = NULL;             // subTitleLabel
Widget sub_filter = NULL;            // filterLabel
Widget sub_text = NULL;              // subFilterText
Widget sub_apply = NULL;             // applyButton
Widget sub_list = NULL;              // subList
Widget label_form = NULL;            // labelForm
Widget label_title = NULL;           // labelTitleLabel
Widget label_filter = NULL;          // filterLabel
Widget label_text = NULL;            // labelFilterText
Widget label_apply = NULL;           // applyButton
Widget label_list = NULL;            // labelList
Widget pat_expr_label = NULL;        // patternExprLabel
Widget pat_expr_text = NULL;         // patternExprText
Widget pat_type_label = NULL, pat_type_text = NULL; // 6-9-93
bool bSetShowAllNamesp = false; //AA. SPR 148562

void label_builder_ok ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *callback_data ); // in ThreadActions.cxx
void fill_lists( const char *, int );
void init_sub_list( const char *, const char * );
void init_label_list( char *, const char * );

void set_selection_in_super_list ( const char *super_name );//AA.
void set_selection_in_sub_list ( const char *sub_name );//AA.

void pat_type_to_label() // 6-9-93 VG
{
   SharedMemory::lock shmLock;  // added 2-8-94 VG
   char string[40];
   string[0] = '\0';
   EVO_TIPattern *pat_ptr = ( EVO_TIPattern*)TR_FindSymbol ( local_sub_name, EV_TI_PATTERN );
   if ( pat_ptr )
   {
      const char *PatTypeName = pat_ptr->GetPatternTypeName();     /* Here's the Cpm, Dpm, etc. thing */
      if ( PatTypeName )
        sprintf( string, "(%s)", EV_NS(PatTypeName ));
      else strcpy ( string, "(None)");
   }
   else strcpy ( string, "(None)");

   XmString xmstring = XmStringCreateSimple( string );
   XtVaSetValues( pat_type_text, XmNlabelString, xmstring, NULL );
   XmStringFree( xmstring );
}

void dump_label_builder()
{
   TR_DEBUG0(PSEQ_TOOL,BIT_12,0,"dump_label_builder()" );
   XtUnrealizeWidget (label_builder_dialog);
   label_builder_dialog = NULL;
   main_form = NULL;
   selector_form = NULL;
   super_form = NULL;
   super_title = NULL;
   super_filter = NULL;
   super_text = NULL;
   super_apply = NULL;
   super_list = NULL;
   sub_form = NULL;
   sub_title = NULL;
   sub_filter = NULL;
   sub_text = NULL;
   sub_apply = NULL;
   sub_list = NULL;
   label_form = NULL;
   label_title = NULL;
   label_filter = NULL;
   label_text = NULL;
   label_apply = NULL;
   label_list = NULL;
   pat_expr_label = NULL;
   pat_expr_text = NULL;
   pat_type_text = NULL;
}


void clear_xxx_list ( Widget list_widget )
{
  TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"clear_xxx_list ( %s ) ", XtName( list_widget) );

//  XmListDeleteAllItems ( list_widget );
// These calls below were added to attempt to stop a realloc problem that causes
// core like problems. 6-14-93 VG
   XmStringTable rex = NULL;
   XtVaSetValues ( list_widget, XmNitems, rex, XmNitemCount, 0, NULL );

   if ( list_widget == sub_list )
       pat_type_to_label(); // 6-16-93 VG
}
/*
EVP_PatternGroup *getStupidPatternGroup ( const char *pat_name ) // thanks boys 10-1-93 VG
{
   SharedMemory::lock shmLock;
   EV_GenericIDArray &Groups = EV_CURTP ->Stage2()->GetPatternGroupList ();
   int pgnum = Groups.LargestDefined() + 1;
   for (int group_num = 0; group_num < pgnum; group_num++)
   {
      EVP_PatternGroup *PatGroup = (EVP_PatternGroup *)Groups.GetCell(group_num);
      if (PatGroup != NULL)
      {
         if ( PatGroup->GetName() )
         {
           if ( strcmp ( pat_name, PatGroup->GetName() ) == 0 )
              return ( PatGroup );
         }
      }
   }
   return ( NULL );
}
*/
void fill_super_list ( char *filter )
{
   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"ENTER void fill_super_list(%s)", filter );
   int num = 0, count = 0;
   char_list_xt *SuperItems = NULL;  // char list object for converting char** list to motif
   SharedMemory::lock shmLock;
   EVRegExpr qualify ( ".*" ); // 4-17-93 VG

   if ( filter != NULL ) qualify.Change ( filter );

   XmListDeleteAllItems ( super_list );      // just clear it out, no items


  bool bBurst = !bSetShowAllNamesp;


  EVO_PatSetup* evoPatSetup = EV_CURTP->GetActivePatSetup();
  std::vector<std::string> nmsp_vector;

  if ( bBurst)
  {
      if (evoPatSetup != NULL)
      {
          std::string burstNamespace = evoPatSetup->GetActiveBurstNamespace();
          nmsp_vector.push_back(burstNamespace);
      }
  }
  else
  {
      nmsp_vector = evoPatSetup->GetNamespaceList();
  }

   num = nmsp_vector.size();

   if ( num > 0 ) // lets fill it up, its got contents
   {
    SuperItems = new char_list_xt ( num, 80 );   // create str container
    std::vector<std::string>::iterator it;
    for ( it = nmsp_vector.begin(); it != nmsp_vector.end(); ++it)
    {
      const char *NmspName = it->c_str();
      if ( qualify.ExactMatch ( NmspName ) )
      {
        SuperItems->set_entry ( count, NmspName );
        count++;
      }
    }
      SuperItems->sort_list();  // 6-9-93 VG
      XmListAddItems ( super_list, SuperItems->create_string_table(), count, 0 );  // send it to list widget
      delete SuperItems;
      SuperItems = NULL;  // destroy transport data structures
   }
   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"EXIT void fill_super_list(%s)", filter );
}

void fill_sub_list ( const char *super_name, const char *filter )
{

  TR_DEBUG2(PSEQ_TOOL,BIT_12,0,"ENTER void fill_sub_list( %s,%s)", super_name, filter );
  int num = 0, count = 0, entry = 0;
  char_list_xt *SubItems = NULL;  // char list object for converting char** list to motif
  SharedMemory::lock shmLock;
  EVRegExpr qualify ( ".*" ); // 4-17-93 VG

  if ( filter != NULL ) qualify.Change ( filter );

  bool bBurst = !bSetShowAllNamesp;

  EVO_PatSetup* evoPatSetup = EV_CURTP->GetActivePatSetup();
  std::vector<std::string> pats_vector;

  if(bBurst)
  {
      if (evoPatSetup != NULL)
      {
          pats_vector = evoPatSetup->GetActiveBurstPatternList();
      }
  }
  else
  {
      std::string namespaceName( super_name );
      pats_vector = evoPatSetup->GetNamespacePatternList(namespaceName);
  }

  num = pats_vector.size();
  XmListDeleteAllItems ( sub_list );      // just clear it out, no items

  if ( num > 0 ) // lets fill it up, its got contents
  {
    SubItems = new char_list_xt ( num, 80 );   // create str container
    int pat_num = 0;

    std::vector<std::string>::iterator it;
    //int i = 0;
    for ( it = pats_vector.begin(); it != pats_vector.end(); ++it)
    {
      const char *PatName = it->c_str();                    /* Here's the second column's info */
      EVO_TIPattern *pat_ptr = ( EVO_TIPattern*)TR_FindSymbol ( PatName, EV_TI_PATTERN );

      // SPR 155166
      // if pattern is not compiled  pat_ptr is NULL
      if (pat_ptr == NULL)
      {
        continue;
      }

      const PatternLV *Pat = pat_ptr->GetGenericPatternLVI();

      //if ( Pat != NULL && Pat->GetPatternType().GetDataRatio() == EVP_ExecuteNormal)
      {
        if ( qualify.ExactMatch ( PatName ) )
        {
          SubItems->set_entry ( count, PatName );
          count++;
        }
      }
    }

    for (pat_num = count; pat_num < num; pat_num++) {
      SubItems->delete_entry(count);      // remove excess entries
    }

    SubItems->sort_list();  // 6-9-93 VG
    XmListAddItems ( sub_list, SubItems->create_string_table(), count, 0 );  // send it to list widget
    delete SubItems;
    SubItems = NULL;  // destroy transport data structures
  }

   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"EXIT void fill_sub_list( %s )", super_name );
}

void fill_label_list ( char *filter )
{
   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"ENTER void fill_label_list(%s)", filter );
   int num = 0, count = 0, entry = 0;
   char_list_xt *LabelItems = NULL;
   SharedMemory::lock shmLock;
   EVRegExpr qualify ( ".*" ); // 4-17-93 VG

   if ( filter != NULL ) qualify.Change ( filter );

    EVO_TIPattern *pat_ptr = ( EVO_TIPattern*)TR_FindSymbol ( local_sub_name, EV_TI_PATTERN);
    if ( pat_ptr )
    {
         num = pat_ptr->GetNumLabels ();
         TR_DEBUG3(PSEQ_TOOL,BIT_12,0,"ENTER void fill_list_list(%s) = 0x%X, %d labels", local_sub_name, pat_ptr, num );
         XmListDeleteAllItems ( label_list );      // just clear it out, no items
         if ( num > 0 ) // lets fill it up, its got contents
         {
            LabelItems = new char_list_xt ( num, 80 );   // create str container
            for ( entry = 0; entry<num; entry++ )
                if ( qualify.ExactMatch (  pat_ptr-> GetLabelName (entry ) ) )
                {
                  LabelItems->set_entry ( count, pat_ptr->GetLabelName( entry ) );
                  count++;
                }
            LabelItems->sort_list();  // 6-9-93 VG
            XmListAddItems ( label_list, LabelItems->create_string_table(), count, 0 );  // send it to list widget
            delete LabelItems;
            LabelItems = NULL;  // destroy transport data structures
         }
   }
   TR_DEBUG0(PSEQ_TOOL,BIT_12,0,"EXIT void fill_label_list()" );
}

void builder_map_callback()  // in LabelBuilder.cxx 6-16-93 VG
{
}

void label_builder_map ( Widget FOR_DEBUG( widget ), XtPointer, XmAnyCallbackStruct * )
{
  TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"label_builder_map( %s ) ", XtName( widget) );
  builder_map_callback();
}

void showall_toggle_action ( Widget widget, XtPointer, XmToggleButtonCallbackStruct *state )//AA.
{
  bSetShowAllNamesp = state->set;

  //fill_lists(string, column);
  fill_super_list ( XmTextGetString ( super_text) );
  clear_xxx_list ( sub_list );
  clear_xxx_list ( label_list );
  pat_type_to_label(); // 6-16-93 VG
}

void super_apply_action ( Widget FOR_DEBUG( widget ), XtPointer, XmAnyCallbackStruct * )
{
  TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"super_apply_action( %s )", XtName( widget) );
  fill_super_list ( XmTextGetString ( super_text) );
  clear_xxx_list ( sub_list );
  clear_xxx_list ( label_list );
  pat_type_to_label(); // 6-16-93 VG
}

void sub_apply_action ( Widget FOR_DEBUG( widget ), XtPointer, XmAnyCallbackStruct * )
{
  TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"sub_apply_action( %s )", XtName( widget) );
  if ( label_builder_mode != EV_SELECT_SUPER  )
    fill_sub_list ( local_super_name, XmTextGetString ( sub_text )  );
  clear_xxx_list ( label_list );
  pat_type_to_label(); // 6-16-93 VG
}

void label_apply_action ( Widget FOR_DEBUG( widget ), XtPointer, XmAnyCallbackStruct * )
{
  TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"label_apply_action( %s )", XtName( widget) );
  if ( label_builder_mode == EV_SELECT_SUPER_SUB_LABEL )
    fill_label_list ( XmTextGetString ( label_text ) );
}

void super_select_action ( Widget, XtPointer, XmListCallbackStruct *callback_data )
{
   char *string = NULL;
   XmStringGetLtoR( callback_data->item, XmSTRING_DEFAULT_CHARSET, &string );
   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"super_select_action( %s ) ", string );
   snprintf ( local_super_name, sizeof(local_super_name), "%s", string );

   switch ( label_builder_mode )
   {
     case EV_SELECT_SUPER :
     case EV_SELECT_SUPER_SUB :
     case EV_SELECT_SUPER_SUB_LABEL :
       clear_xxx_list ( label_list );
       fill_sub_list ( string, XmTextGetString ( sub_text )  );
       pat_type_to_label(); // 6-16-93 VG
       break;
   }
   XmTextReplace( pat_expr_text, (XmTextPosition) 0, XmTextGetLastPosition(pat_expr_text), (char *)"" );
   if (string) XtFree ( string );
}

void sub_select_action ( Widget, XtPointer, XmListCallbackStruct *callback_data )
{
   char buffer[132];
   char *string = NULL;
   XmStringGetLtoR( callback_data->item, XmSTRING_DEFAULT_CHARSET, &string );
   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"sub_select_action( %s ) ", string );
   snprintf ( local_sub_name, sizeof(local_sub_name), "%s", string );
   if (string) XtFree ( string );
   switch ( label_builder_mode )
   {
     case EV_SELECT_SUPER :
     case EV_SELECT_SUPER_SUB :
          sprintf ( buffer, "%s", EV_NS(local_sub_name ));
          XmTextReplace( pat_expr_text, (XmTextPosition) 0, XmTextGetLastPosition(pat_expr_text), buffer );
        break;
     case EV_SELECT_SUPER_SUB_LABEL :
        fill_label_list ( XmTextGetString ( label_text ) );
        XmTextReplace( pat_expr_text, (XmTextPosition) 0, XmTextGetLastPosition(pat_expr_text), (char *)"" );
        break;
   }
   SharedMemory::lock shmLock;
   pat_type_to_label(); // 6-9-93 VG
}

void label_select_action ( Widget, XtPointer, XmListCallbackStruct *callback_data )
{
   char buffer[162];
   char *string = NULL;
   XmStringGetLtoR( callback_data->item, XmSTRING_DEFAULT_CHARSET, &string );
   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"label_select_action( %s ) ", string );
   snprintf ( local_label_name, sizeof(local_label_name), "%s", string );
   if (string) XtFree ( string );
   switch ( label_builder_mode )
   {
     case EV_SELECT_SUPER :
     case EV_SELECT_SUPER_SUB :
     case EV_SELECT_SUPER_SUB_LABEL :
        sprintf ( buffer, "%s.%s", EV_NS(local_sub_name), EV_NS(local_label_name ));
        XmTextReplace( pat_expr_text, (XmTextPosition) 0, XmTextGetLastPosition(pat_expr_text), buffer );
        break;
   }
}

// construct UIF, setup callbacks
void create_label_builder_ui( Widget parent, const char *string, int column ) // construct UIF, setup callbacks in LabelBuilder.cxx
{
    Arg wargs[7];
    if ( label_builder_dialog == NULL )
    {
      Arg args[1];
      XtSetArg(args[0], XmNinitialFocus, XmDIALOG_APPLY_BUTTON);
      label_builder_dialog = XmCreatePromptDialog( parent, (String)"labelBuilderDialog", args, 1 );
      XtManageChild( XmSelectionBoxGetChild( label_builder_dialog, XmDIALOG_APPLY_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild( label_builder_dialog, XmDIALOG_HELP_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild( label_builder_dialog, XmDIALOG_TEXT) );
      XtUnmanageChild( XmSelectionBoxGetChild( label_builder_dialog, XmDIALOG_SELECTION_LABEL ));
      XtAddCallback ( label_builder_dialog, XmNmapCallback, (XtCallbackProc)label_builder_map, NULL );
      XtAddCallback ( label_builder_dialog, XmNokCallback, (XtCallbackProc)label_builder_ok, NULL );
      XtAddCallback ( label_builder_dialog, XmNapplyCallback, (XtCallbackProc)label_builder_ok, NULL );
      XtAddCallback ( label_builder_dialog, XmNcancelCallback, (XtCallbackProc) dump_label_builder, NULL );
      main_form = XtCreateManagedWidget ("mainLabelForm", xmFormWidgetClass, label_builder_dialog, NULL, 0 );

      int ac = 0;
      XtSetArg ( wargs[ac], XmNtopAttachment,    XmATTACH_FORM ); ac++;
      XtSetArg ( wargs[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
      XtSetArg ( wargs[ac], XmNrightAttachment,  XmATTACH_NONE); ac++;
      XtSetArg ( wargs[ac], XmNleftAttachment,   XmATTACH_FORM ); ac++;
      XtSetArg ( wargs[ac], XmNindicatorSize, 16); ac++;
      if( bSetShowAllNamesp ){
          XtSetArg ( wargs[ac], XmNindicatorOn, True); ac++;
      }
      showall_toggle = XtCreateManagedWidget ("showAllToggleButton", xmToggleButtonWidgetClass, main_form, wargs,  ac );
      XtVaSetValues(showall_toggle, XmNset, bSetShowAllNamesp, NULL);
      XtAddCallback ( showall_toggle, XmNvalueChangedCallback, (XtCallbackProc)showall_toggle_action, NULL);

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET);//XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNtopWidget,        showall_toggle );
      selector_form = XtCreateManagedWidget ("selectorForm", xmFormWidgetClass, main_form, wargs, 5 );

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_POSITION );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNrightPosition,    33 );
      super_form = XtCreateManagedWidget ("superForm", xmFormWidgetClass, selector_form, wargs, 5 );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      super_title = XtCreateManagedWidget ("namespaceTitleLabel", xmLabelWidgetClass, super_form, wargs, 4 );

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNtopWidget,        super_title );
      super_filter = XtCreateManagedWidget ("filterLabel", xmLabelWidgetClass, super_form, wargs, 5 );

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
      XtSetArg ( wargs[4], XmNtopWidget,        super_title );
      XtSetArg ( wargs[5], XmNleftWidget,       super_filter );
      super_text = XtCreateManagedWidget ("superFilterText", xmTextWidgetClass, super_form, wargs,6 );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
      XtSetArg ( wargs[4], XmNtopWidget,        super_title );
      XtSetArg ( wargs[5], XmNleftWidget,       super_text );
      super_apply = XtCreateManagedWidget ("applyButton", xmPushButtonWidgetClass, super_form, wargs, 6 );
      XtAddCallback ( super_apply, XmNactivateCallback, (XtCallbackProc)super_apply_action, NULL );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNtopWidget,        super_text );
      super_list = XmCreateScrolledList( super_form, (String)"superList", wargs, 5 );
      XtManageChild ( super_list );
      XtAddCallback( super_list, XmNbrowseSelectionCallback,(XtCallbackProc)super_select_action, NULL);

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_POSITION );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_POSITION );
      XtSetArg ( wargs[4], XmNrightPosition,    66 );
      XtSetArg ( wargs[5], XmNleftPosition,     33 );
      sub_form = XtCreateManagedWidget ("subForm", xmFormWidgetClass, selector_form, wargs, 6 );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      sub_title = XtCreateManagedWidget ("subTitleLabel", xmLabelWidgetClass, sub_form, wargs, 4 );

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
      XtSetArg ( wargs[4], XmNleftWidget,       sub_title );
      pat_type_text = XtCreateManagedWidget ("patternTypeText", xmLabelWidgetClass, sub_form, wargs, 5 );

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNtopWidget,        sub_title );
      sub_filter = XtCreateManagedWidget ("filterLabel", xmLabelWidgetClass, sub_form, wargs, 5 );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
      XtSetArg ( wargs[4], XmNtopWidget,        sub_title );
      XtSetArg ( wargs[5], XmNleftWidget,       sub_filter );
      sub_text = XtCreateManagedWidget ("subFilterText", xmTextWidgetClass, sub_form, wargs,6 );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
      XtSetArg ( wargs[4], XmNtopWidget,        sub_title );
      XtSetArg ( wargs[5], XmNleftWidget,       sub_text );
      sub_apply = XtCreateManagedWidget ("applyButton", xmPushButtonWidgetClass, sub_form, wargs, 6 );
      XtAddCallback ( sub_apply, XmNactivateCallback, (XtCallbackProc)sub_apply_action, NULL );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNtopWidget,        sub_text );
      sub_list = XmCreateScrolledList( sub_form, (String)"subList", wargs, 5 );
      XtManageChild ( sub_list );
      XtAddCallback( sub_list, XmNbrowseSelectionCallback,(XtCallbackProc)sub_select_action, NULL);

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_POSITION );
      XtSetArg ( wargs[4], XmNleftPosition,     66 );
      label_form = XtCreateManagedWidget ("labelForm", xmFormWidgetClass, selector_form, wargs, 5 );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      label_title = XtCreateManagedWidget ("labelTitleLabel", xmLabelWidgetClass, label_form, wargs, 4 );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNtopWidget,        label_title );
      label_filter = XtCreateManagedWidget ("filterLabel", xmLabelWidgetClass, label_form, wargs, 5 );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
      XtSetArg ( wargs[4], XmNtopWidget,        label_title );
      XtSetArg ( wargs[5], XmNleftWidget,       label_filter );
      label_text = XtCreateManagedWidget ("labelFilterText", xmTextWidgetClass, label_form, wargs,6 );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
      XtSetArg ( wargs[4], XmNtopWidget,        label_title );
      XtSetArg ( wargs[5], XmNleftWidget,       label_text );
      label_apply = XtCreateManagedWidget ("applyButton", xmPushButtonWidgetClass, label_form, wargs, 6 );
      XtAddCallback ( label_apply, XmNactivateCallback, (XtCallbackProc)label_apply_action, NULL );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNtopWidget,        label_text );
      label_list = XmCreateScrolledList( label_form, (String)"labelList", wargs, 5 );
      XtManageChild ( label_list );
      XtAddCallback( label_list, XmNbrowseSelectionCallback,(XtCallbackProc)label_select_action, NULL);

      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_NONE );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNtopWidget,        selector_form );
      pat_expr_label = XtCreateManagedWidget ("patternExprLabel", xmLabelWidgetClass, main_form, wargs, 5 );
      XtSetArg ( wargs[0], XmNtopAttachment,    XmATTACH_WIDGET );
      XtSetArg ( wargs[1], XmNbottomAttachment, XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[3], XmNleftAttachment,   XmATTACH_WIDGET );
      XtSetArg ( wargs[4], XmNtopWidget,        selector_form );
      XtSetArg ( wargs[5], XmNleftWidget,       pat_expr_label );
      pat_expr_text = XtCreateManagedWidget ("patternExprText", xmTextWidgetClass, main_form, wargs,6 );

      XmTextReplace( super_text, (XmTextPosition) 0, XmTextGetLastPosition(super_text), (char *)".*" );
      XmTextReplace( sub_text, (XmTextPosition) 0, XmTextGetLastPosition(sub_text), (char *)".*" );
      XmTextReplace( label_text, (XmTextPosition) 0, XmTextGetLastPosition(label_text), (char *)".*" );

   }

   fill_lists(string, column);
   XtManageChild ( label_builder_dialog );
}

bool
PatternInCurrentBurst(const char *pattern_name)//AA.
{
  SharedMemory::lock shmLock;
  EVO_PatSetup* evoPatSetup = EV_CURTP->GetActivePatSetup();

  if(evoPatSetup != NULL)
  {
    std::vector<std::string> pats_vector;
    pats_vector = evoPatSetup->GetActiveBurstPatternList();

    std::vector<std::string>::iterator itPat;
    for(itPat = pats_vector.begin(); itPat != pats_vector.end(); ++itPat)
    {
      if(strcmp(itPat->c_str(), pattern_name)==0)
      {
        return true;
      }
    }
  }
  return false;
}

bool
get_namespace_of_pattern(const char *pattern_name, std::string& namespace_name)//AA.
{
  SharedMemory::lock shmLock;
  EVO_PatSetup* evoPatSetup = EV_CURTP->GetActivePatSetup();
  if(evoPatSetup)
  {
    std::vector<std::string> nmsp_vector = evoPatSetup->GetNamespaceList();
    std::vector<std::string>::iterator itNmsp;
    for(itNmsp = nmsp_vector.begin(); itNmsp != nmsp_vector.end(); ++itNmsp)
    {
      std::string namespaceName = *itNmsp;
      std::vector<std::string> pat_vector = evoPatSetup->GetNamespacePatternList(namespaceName);
      std::vector<std::string>::iterator itPat;
      for(itPat = pat_vector.begin(); itPat != pat_vector.end(); ++itPat)
      {
        if(strcmp(itPat->c_str(), pattern_name)==0)
        {
          namespace_name = namespaceName;
          return true;
        }
      }
    }
  }
  return false;
}

void
fill_lists(const char *string, int column)
{

   SharedMemory::lock shmLock;
   char subPattern[1024];
   char pattern_name[1024];
   const char *patternLabel = NULL;

   snprintf(pattern_name, sizeof(pattern_name), "%s", EV_NS(string));
   snprintf(subPattern, sizeof(subPattern), "%s", EV_NS(string));
   if (column == 1) {
      patternLabel = strchr(string, '.');
      if (patternLabel)
        ++patternLabel;
      else
        patternLabel = string;
      if (strlen(subPattern) - strlen(patternLabel) - 1 > 0) {
	 subPattern[strlen(subPattern) - strlen(patternLabel) - 1] = '\0';
	 sprintf(pattern_name, "%s", EV_NS(subPattern));
      }
   }

   clear_xxx_list ( super_list );
   clear_xxx_list ( sub_list );
   clear_xxx_list ( label_list );
   if (column == 1) {
      XtSetSensitive ( sub_form, True );
      XtSetSensitive ( label_form, True );
   }
   else {
      XtSetSensitive ( sub_form, True );
      XtSetSensitive ( label_form, False );
   }

  EVO_TIPattern *pat_ptr = ( EVO_TIPattern*)TR_FindSymbol ( pattern_name, EV_TI_PATTERN);
  bool bFoundPattern = (pat_ptr != NULL);

  if(bFoundPattern)//dialog will be opened with the label filled in
  {
    if ( bSetShowAllNamesp == false && !PatternInCurrentBurst(pattern_name))//dialog in burst mode, pattern is not from burst's context
    {
      bSetShowAllNamesp = true;//switch the dialog to namespace mode
      XtVaSetValues(showall_toggle, XmNset, true, NULL);//SetToggle( showall_toggle, true);
    }

  }

  fill_super_list ( XmTextGetString ( super_text ) );

  if ( pat_ptr )
  {
      std::string namespace_name;
      if( true == get_namespace_of_pattern(pattern_name, namespace_name) ) //PatGroup->GetName()
      {
        set_selection_in_super_list( namespace_name.c_str());//init_super_list( namespace_name.c_str() );
        //init_sub_list(namespace_name.c_str(), pattern_name);
        fill_sub_list(namespace_name.c_str(), XmTextGetString ( sub_text ));
        set_selection_in_sub_list(pattern_name);
        if (column == 1)
        {
          init_label_list(pattern_name, patternLabel);
        }
      }
  }
   snprintf( local_sub_name, sizeof( local_sub_name ), "%s", pattern_name );
   pat_type_to_label(); // 6-9-93 VG
   XmTextReplace( pat_expr_text, (XmTextPosition) 0, XmTextGetLastPosition(pat_expr_text), (char*)(string) );

}

//AA. init_super_list is the same as fill_super_list except selection
void set_selection_in_super_list ( const char *super_name )//AA.
{
   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"ENTER void set_selection_in_super_list(%s)", super_name );
   XmString xmstr=XmStringCreateLtoR((char*)super_name, XmSTRING_DEFAULT_CHARSET);
   XmListSelectItem( super_list , xmstr, False );

   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"EXIT void set_selection_in_super_list(%s)", super_name );
}
//AA. init_sub_list is the same as fill_sub_list, except name selection
void set_selection_in_sub_list ( const char *sub_name )//AA.
{
   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"ENTER void set_selection_in_sub_list( %s)", sub_name );
   XmString xmstr=XmStringCreateLtoR((char*)sub_name, XmSTRING_DEFAULT_CHARSET);
   XmListSelectItem( sub_list , xmstr, False );

   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"EXIT void set_selection_in_sub_list( %s )", sub_name );
}

/*
void init_sub_list ( const char *super_name, const char *sub_name )
{
   TR_DEBUG2(PSEQ_TOOL,BIT_12,0,"ENTER void init_sub_list( %s,%s)", super_name, sub_name );
   XmString xmstr=XmStringCreateLtoR((char*)sub_name, XmSTRING_DEFAULT_CHARSET);
   int num = 0, count = 0, entry = 0;
   char_list_xt *SubItems = NULL;  // char list object for converting char** list to motif
   SharedMemory::lock shmLock;
   EVRegExpr qualify ( ".*" ); // 4-17-93 VG

   EVP_PatternGroup *pat_group = getStupidPatternGroup ( super_name ); // thanks boys 10-1-93 VG

   if ( pat_group )
   {
         num = pat_group->GetNumDependents ();
         XmListDeleteAllItems ( sub_list );      // just clear it out, no items
         if ( num > 0 ) // lets fill it up, its got contents
         {
            SubItems = new char_list_xt ( num, 80 );   // create str container
            for (int pat_num = 0; pat_num < num; pat_num++)
            {
                const PatternLV *Pat = pat_group->GetDependent (pat_num);
                if ( Pat != NULL)
                {
                   const char *PatName = Pat->GetName ();                    // Here's the second column's info
                   if ( qualify.ExactMatch ( PatName ) )
                   {
                      SubItems->set_entry ( count, PatName );
                      count++;
                   }
                }
            }
            SubItems->sort_list();  // 6-9-93 VG
            XmListAddItems ( sub_list, SubItems->create_string_table(), count, 0 );  // send it to list widget
            XmListSelectItem( sub_list , xmstr, False );
            delete SubItems;
            SubItems = NULL;  // destroy transport data structures
      }
   }
   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"EXIT void init_sub_list( %s )", super_name );
}
*/
void init_label_list ( char *pattern_name, const char *label_name )
{
   TR_DEBUG1(PSEQ_TOOL,BIT_12,0,"ENTER void init_label_list(%s)", label_name );
   XmString xmstr=XmStringCreateLtoR((char*)(label_name), XmSTRING_DEFAULT_CHARSET);
   int num = 0, count = 0, entry = 0;
   char_list_xt *LabelItems = NULL;
   SharedMemory::lock shmLock;
   EVRegExpr qualify ( ".*" ); // 4-17-93 VG

    EVO_TIPattern *pat_ptr = ( EVO_TIPattern*)TR_FindSymbol ( pattern_name, EV_TI_PATTERN);
    if ( pat_ptr )
    {
         num = pat_ptr->GetNumLabels ();
         TR_DEBUG3(PSEQ_TOOL,BIT_12,0,"ENTER void init_list_list(%s) = 0x%X, %d labels", local_sub_name, pat_ptr, num );
         XmListDeleteAllItems ( label_list );      // just clear it out, no items
         if ( num > 0 ) // lets fill it up, its got contents
         {
            LabelItems = new char_list_xt ( num, 80 );   // create str container
            for ( entry = 0; entry<num; entry++ ) {
                if ( qualify.ExactMatch (  pat_ptr-> GetLabelName (entry ) ) )
                {
                  LabelItems->set_entry ( count, pat_ptr->GetLabelName( entry ) );
                  count++;
                }
            }
            LabelItems->sort_list();  // 6-9-93 VG
            XmListAddItems ( label_list, LabelItems->create_string_table(), count, 0 );  // send it to list widget
            XmListSelectItem( label_list , xmstr, False );
            delete LabelItems;
            LabelItems = NULL;  // destroy transport data structures
         }
   }
   TR_DEBUG0(PSEQ_TOOL,BIT_12,0,"EXIT void init_label_list()" );
}



