//
// Copyright (C) LTX Credence 2009
//               ALL RIGHTS RESERVED
//
// Author: Mylene Marquez
// Module: utlSupport.cxx
// Created: April 28, 2009
// Description: Encapsulates the utl support needed in the flow tool.
//
//

#ifndef UTL_FLOW_SUPPORT_HXX
#include <utlSupport.hxx>
#include "include/SuspendState.hxx"
#endif
#ifndef _ev_motif_common_hxx_
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif
#include "bfNode.hxx"
#ifndef _motif_common_hxx_
#endif
#include <UNO_TestGroup.hxx>
#include "UtlObjectFinder.h"

#include <X11/keysym.h>
#include <Xm/ComboBox.h>
#include <X11/XKBlib.h>

#include <fnmatch.h>

extern EV_Comm *bin_comm;
extern Gcm *gcm;
#define RED_COLOR_INDEX 2 // make the default created bin color red.

//x  test_pix 		GCM_BLACK,		GCM_WHITE
const char *cell_test_xpm[]={
"16 16 2 1",
". c None",
"# c #000000",
"................",
".......##.......",
"......####......",
".....######.....",
"....########....",
"....########....",
".....######.....",
"......####......",
".......##.......",
"................",
"....###..###....",
".....#..#...#...",
".....#..#.##....",
".....#..#...#...",
".....#...###....",
"................"};

const char *cell_lock_xpm[]={
"16 16 2 1",
". c None",
"# c #000000",
"................",
"......####......",
"....###..###....",
"...###....###...",
"..###......###..",
"..###......###..",
"..###......###..",
"..############..",
".##############.",
".######..######.",
".#####....#####.",
".######..######.",
".######..######.",
".######..######.",
".##############.",
"................"};


const char * cell_exec_xpm[]={
"16 16 16 1",
"c c #11120d",
"d c #2a2b26",
"g c #453c2b",
"b c #4b4d40",
"h c #6f695d",
"n c #7b5e32",
"i c #9b8d72",
"j c #b6a182",
"m c #c2c2ba",
"e c #c4b49d",
"k c #d2bd9e",
"f c #ddd5c8",
"a c #dee0df",
". c #e4e5ea",
"# c #edf1f0",
"l c #f1e2c5",
"...#aa#aa#aa#...",
"#aaa#.abba.#aaa#",
"..#ca#deed##c#a.",
"..cfghijjihgfca#",
"a##beiijjiikb##.",
"#flhjjjkkkkjhlf.",
"biieijjggkkjeiig",
"gmmejknllnlkkffd",
"acdjkeknnllledca",
"#aabkkkflllfh#a.",
"..dmjjllllmemd..",
".chmhdheeidhfhc.",
".agbd#bemb.dbbaa",
"a#aaa#mjjm#.ff.#",
"#aaa###dd#...#aa",
"..a#aaa...#a#a#."};


// replace this icon with real one.
const char *cell_cct_xpm[]=
{
"16 16 4 1",
". c None",
"b c #005680",
"# c #a8dcff",
"a c #c00000",
"......###.......",
"....#######.....",
"...#########....",
"..###########...",
".#aaaaaaaaaaa#..",
"##aaaaaaaaaaa##.",
"##bbbbbbbb#####.",
"##bbbbbbbbaaa###",
"##bbbbbbbbaaa##.",
"###bbbbbbbbbb##.",
".##bbbbbbbbbb#..",
"..###########...",
"...#########....",
"....#######.....",
"......###.......",
"................"};

#define CREAT_NONE 0  //141355 make some defines for more readable code
#define CREAT_FN   1
#define CREAT_TG   2
#define CREAT_SF   3
#define CREAT_BIN  4
#define CREAT_CTG  5
#define CREAT_OTHR 6

// sbadalya 149918 11-26-2013
#define NAME_COL_MIN_WIDTH 215
#define TYPE_COL_MIN_WIDTH 150

int creation_intent = CREAT_NONE; // 0=none, Flownode=1, TestGroup=2, Subflow=3, Bin=4, ConcurrentTG = 5, Other=6
extern int_resource *NumOfPorts;
extern ev_type LastEvType;
extern int text_toggles[ITXT_LAST];  // 2-21-95 VG
extern Widget finder_tests;
extern moObjectFinderDialog *moObjFinder;
extern int g_last_mouse_pop_x;
extern int g_last_mouse_pop_y;
extern EVO_SubFlow* get_selected_subflow();
extern bfNode *unpackFlowNode ( EVO_FlowNode *flownode );
extern bfNode* attempt_object_paste( char *text, int at_x, int at_y );  // 1-26-95 VG
extern bfNode *get_known_flownode (); // caching mechanism 6-9-95 VG
extern EVO_Flow *get_selected_flow();
extern void AlertStatus ( const char* string );
utlObjectFinderDialog* finder_subflows = nullptr;
utlObjectFinderDialog* finder_bins = nullptr;

// stops a creation intent when a cancel button is activated in
// and of the object creation dialog boxes.
void CancelIntentCallback ( Widget wid, XtPointer, XtPointer  )
{
  //  fprintf ( stderr, "CancelIntentCallback() creation_intent = 0\n"  );
  creation_intent = CREAT_NONE; // 0=none
  XtRemoveCallback( wid, XmNcancelCallback, (XtCallbackProc)CancelIntentCallback, NULL);
}


// result of object creation dialogs when you intend to add
// objects to your (sub)flow
void CreateIntentCallback ( Widget wid, XtPointer client_data, XtPointer acb )
{
  XmSelectionBoxCallbackStruct *callback_data = (XmSelectionBoxCallbackStruct *)acb;
  TR_DEBUG5 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback(%s, 0x%X)1 creation intent = %d, mouse at %d,%d",
	      wid?XtName( wid ):"None", reinterpret_cast<std::intptr_t>(client_data),
	      creation_intent,g_last_mouse_pop_x, g_last_mouse_pop_y );

  char *string = NULL;
  if ( XmStringGetLtoR( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
      TR_DEBUG1 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()2 string = `%s`", string?string:"NULL" );

      EVO_FlowNode *myfn = NULL; // create or get the flownode
      EVO_SubFlow *mysf = get_selected_subflow();  // get the current subflow


      if ( mysf == NULL ) // fix crash if new testprog is used
	{
        SharedMemory::lock shmLock;
	  TR_DEBUG0 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()3 subflow is null, make a new one, et al." );
	  if ( get_selected_flow() == NULL ) // create flow, make this sub for OnStart
	    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly


      EVO_Flow *flow = new(BASE_SHMINFO) EVO_Flow (getUniqueName(EV_FLOW));

      XFlush(gcm->get_display());            // now flush that message out quickly
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
      // Note that we're sort of hacking this but, we want the flow tool
      // to reread the subflow when this message is recieved

	      mysf = establish_subflow ( getUniqueName(EV_SUBFLOW) );
              flow->PutEntryPoint ( mysf, EVOF_ON_START );
              flow_holder->object_change_tool_own ( (BaseSymbol *)flow );
	    }
	  else // just create a tool own subflow
	    {
	       mysf = establish_subflow ( getUniqueName(EV_SUBFLOW) );
	      subflow_holder->object_change_tool_own ( (BaseSymbol *)mysf );
	    }
	}

      switch (creation_intent) // 0=none, Flownode=1, TestGroup=2, Subflow=3, Bin=4, CCTG = 5, Other=6
	{
	case CREAT_TG: //TestGroup
	case CREAT_CTG: //ConcurrentTestGroup
	  {
      // 144788 MEM 9/26/2012 Rewrote this entire case becuase the whole handling of TestGroups and
      // concurren TestGroups was incorrect.

	    SharedMemory::lock shmLock;
      bool inheritIt = false;

      // tasatrya, SPR152074, 10/14/2014
      if( string && (strlen(string) == 0 || !EV_CheckNameSyntax(string, NULL, ERR_EVERROR)) )  // there was no name or name was invalid, abort!
      {
        creation_intent = CREAT_NONE; // were done, 0=none
        XtFree ( string );
        TR_DEBUG1 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()9 TestGroup is `%s`, no name, no service, aborting...",
                    string?string:"NULL" );
        return;
      }

      BaseSymbol * sanityCheck = TR_FindSymbol(string); // does an object with the name we want to use
                                                        // already exist?
      if(sanityCheck)
      {
        // this name is already used.
        creation_intent = CREAT_NONE; // were done, 0=none
         XtFree ( string );
         AlertStatus("An object with this name already exists" );
         return;
      }

      const char *existing_name = NULL; // this will be the name of an object we are cloning or we a using as an exec object
      if(moObjFinder)
      {
        existing_name = moObjFinder->GetSelectedDefault(); // returns the text for the current selection in the objects list
        inheritIt = moObjFinder->IsInherit(); // 144993
      }

      //check if the string exists as something usable
      BaseSymbol* source_obj = TR_FindSymbol( existing_name ); // get the (alleged) testgroup, perhaps func or method
      TR_DEBUG4 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()4 TestGroup `%s` and `%s` and `%s` entry = 0x%X",
                  string?string:"NULL", string?string:"NULL", existing_name?existing_name :"NULL", source_obj );

       if(source_obj &&
          (source_obj->GetType() == EV_MID_TM_FAMILY // only handle UTLTestMethod
               || source_obj->GetType() == EV_MID_FUNC_DESCRIPTOR  )) // and UTLFunction
       {

         // in this case we have an exec object to deal with

         TR_DEBUG3 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()5 TestGroup `%s` = `%s` type=%d",
                     string?string:"NULL", ev_GetTypeStr(source_obj->GetType() ), source_obj->GetType() );
         // need to grab the testgroup name from moObjFinder to gen the flownode...
         TR_DEBUG4 ( FLOW_TOOL, BIT_9, 0,  "CreateIntentCallback()6 TestGroup `%s` = %s %d creat TG `%s`",
                     string?string:"NULL", ev_GetTypeStr(source_obj->GetType()), source_obj->GetType(),
                     string?string:"NULL" );

         EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
         EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
         XFlush(gcm->get_display());            // now flush that message out quickly

         // 143919 MEM 2012-07-24 constructor for TestGroup and ConcurrentTestGroup has been changed
         myfn = new(BASE_SHMINFO) EVO_FlowNode ( (creation_intent == CREAT_CTG) ? EV_CTESTGROUP : EV_TESTGROUP,string ); // create the flownode

         if(myfn)
         {
           if(creation_intent == CREAT_CTG)
           {
             myfn->CreateCTestGroup();
           }
           else
           {
             myfn->CreateTestGroup( existing_name ); // in this case the existing name
                                                     // is the exec object name
           }

           TR_DEBUG3 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()7 TestGroup `%s` with `%s` created `%s`",
                       string?string:"NULL",  string?string:"NULL",  myfn->GetDisplayName() );

           if(mysf)
           {
             mysf->PutFlowNode(myfn);
             // removed port setup since the object is now doing it  MEM 145097 2012-10-19
           }
           // so move it to where the user clicked the mouse.
           myfn->Move( g_last_mouse_pop_x, g_last_mouse_pop_y );
         }

         XFlush(gcm->get_display());            // now flush that message out quickly
         EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
         EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
         // Note that we're sort of hacking this but, we want the flow tool
         // to reread the subflow when this message is recieved

       }
      else
      {
        // it's either an empty node creation or it's a clone or inheritance

        TR_DEBUG2 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()8 TestGroup `%s` not created - do it. %X\n",
                    string?string:"NULL", moObjFinder );

        // we'll have to reach into the moObjFinder and pull out the
        // last settings used. since the name of the testgroup (flownode)
        // is given, what we need is the "selected" entry in the right
        // list, and feed that into the CreateTestGroup(const char *midName = NULL);


        // 144788 MEM 2012-09-24
        EVO_SharedFlowNode * cloneeSFN = NULL;
        EVO_FlowNode * cloneeFN = NULL;

        // if we have an object to clone & it's a testgroup and our intent is to create a test group
        if(source_obj && source_obj->GetType() == EV_TESTGROUP && creation_intent == CREAT_TG)
        {
          cloneeSFN = (EVO_SharedFlowNode*)source_obj;
          cloneeFN = cloneeSFN->GetFirstFlowNode();
        }
         // if we have an object to clone & it's a concurrent test group and our intent is to create a concurrent test group
         else if(source_obj && source_obj->GetType() == EV_CTESTGROUP && creation_intent == CREAT_CTG)
        {
          cloneeSFN = (EVO_SharedFlowNode*)source_obj;
          cloneeFN = cloneeSFN->GetFirstFlowNode();
        }


        // if we can clone something, then clone it.
        if(cloneeSFN && !inheritIt)
        {
          EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
          EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
          XFlush(gcm->get_display());            // now flush that message out quickly

          myfn = cloneeFN->CloneTestGroup(string, false); // false is to not put the cloned to the subflow of cloneeFN

          // so move it to where the user clicked the mouse.
          if (myfn)
          {
            if(mysf) //  145097 MEM stops crashing and allows cloned test group to properly appear in current subflow
            {
              mysf->PutFlowNode(myfn);
            }

            myfn->Move( g_last_mouse_pop_x, g_last_mouse_pop_y ); // never forget...
          }
          TR_DEBUG2 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()10 TestGroup `%s` copied from `%s`",
                      string?string:"NULL", existing_name?existing_name:"NULL" );

          XFlush(gcm->get_display());            // now flush that message out quickly
          EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
          EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
          // Note that we're sort of hacking this but, we want the flow tool
          // to reread the subflow when this message is recieved
          break;
        }
        // if we can inherit something, then inherit it.
        else if(source_obj && inheritIt && source_obj->GetType() == EV_TESTGROUP)
         {
          EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
          EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
          XFlush(gcm->get_display());            // now flush that message out quickly

           UNO_TestGroup * inheritFrom = (UNO_TestGroup*)source_obj;
           myfn =  new (BASE_SHMINFO) EVO_FlowNode(EV_TESTGROUP, string );
           if(myfn )
           {
             myfn->CreateTestGroup();
             UNO_TestGroup * tgroup = (UNO_TestGroup*)myfn->GetSharedFlowNode();
             tgroup->Inherit(inheritFrom);

             if(mysf)
             {
               mysf->PutFlowNode(myfn);
             }

             // so move it to where the user clicked the mouse.
             myfn->Move( g_last_mouse_pop_x, g_last_mouse_pop_y ); // never forget...


             TR_DEBUG2 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()10.5 TestGroup `%s` copied from `%s`",
                         string?string:"NULL", existing_name?existing_name:"NULL" );
           }

           XFlush(gcm->get_display());            // now flush that message out quickly
           EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
           EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
           // Note that we're sort of hacking this but, we want the flow tool
           // to reread the subflow when this message is recieved

          break; // don't do the PutFlowNode since CloneTestGroup does it for us
        }
        else  // otherwise just create an empty one.
        { // new content

          EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
          EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
          XFlush(gcm->get_display());            // now flush that message out quickly

          // 143919 MEM 2012-07-24 constructor for TestGroup and ConcurrentTestGroup has been changed
          myfn = new(BASE_SHMINFO) EVO_FlowNode ((creation_intent == 5) ? EV_CTESTGROUP: EV_TESTGROUP, string); // create the flownode

          if(myfn)
          {
            // const char *fname = moObjFinder->GetSelectedDefault();
            if(creation_intent == 5) myfn->CreateCTestGroup();
            else myfn->CreateTestGroup(); // MEM 145097 2012-10-19
            TR_DEBUG3 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()10a TestGroup `%s` created `%s` and `%s`",
                        string?string:"NULL", myfn->GetDisplayName(), string?string:"NULL" );

            TR_DEBUG1 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()11 TestGroup `%s` housekeeping\n",
                        string?string:"NULL" );
            myfn->Move( g_last_mouse_pop_x, g_last_mouse_pop_y ); // never forget...
            if(mysf)
            {
              mysf->PutFlowNode(myfn);
            }
            XFlush(gcm->get_display());            // now flush that message out quickly
            EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
            // Note that we're sort of hacking this but, we want the flow tool
            // to reread the subflow when this message is recieved

            // removed port setup since the object is now doing it  MEM 145097 2012-10-19
            break;
          }
        } // end of new content
      }
      TR_DEBUG1 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()11a TestGroup `%s` PROBLEM -- NOTHING CREATED\n",
                    string?string:"NULL" );
    }
	  break;
	case CREAT_SF: //Subflow
	  {
	    SharedMemory::lock shmLock;

        // 158966   KM   9/15/2015
        if (mysf->IsSameName(string))
            break;

          // check mysf is same as string, if it is send error and do execute follow code in this case

          EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
          EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
          XFlush(gcm->get_display());            // now flush that message out quickly

          BaseSymbol* exec_obj = TR_FindSymbol( string ); // get the (alleged) subflowname
          TR_DEBUG2 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()12 Subflow `%s` = 0x%X",
                      string?string:"NULL", exec_obj );
          if( exec_obj == NULL )  // autocreate subflow
          {
            exec_obj = (BaseSymbol*) new(BASE_SHMINFO) EVO_SubFlow(string); // create
          }

          myfn = new(BASE_SHMINFO) EVO_FlowNode (); // create the flownode


          if(mysf && myfn)
          {
            if( exec_obj )
            {
              myfn->PutExecuteObj ( exec_obj );  // put the child subflow into the flownode
            }
            myfn->Move( g_last_mouse_pop_x, g_last_mouse_pop_y ); // never forget...
            mysf->PutFlowNode(myfn);  // put the flownode into the current subflow
            int epn = 0;
            for( epn = 0; epn <NumOfPorts->GetValue(); epn++)
              myfn->ObtainExitPort(epn);
          }
          EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
          EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
          // Note that we're sort of hacking this but, we want the flow tool
          // to reread the subflow when this message is recieved
          XFlush(gcm->get_display());            // now flush that message out quickly

    }
	  break;
	case CREAT_BIN: // Bin
	  {
      SharedMemory::lock shmLock;
      // don't let them type in the NullBin either!
      if(string && EVO_Bin::NullBinName && strcmp(string, EVO_Bin::NullBinName) == 0)
      {
        UpdateStatus("Cannot assign NullBin");
        XtFree ( string );
        return;
      }

      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      BaseSymbol* exec_obj = TR_FindSymbol( string ); // get the (alleged) bin name
      TR_DEBUG2 ( FLOW_TOOL, BIT_9, 0, "CreateIntentCallback()13 Bin `%s` = 0x%X",
                  string?string:"NULL", exec_obj );
      if(exec_obj == NULL )  // autocreate
      {

        exec_obj = (BaseSymbol*) new(BASE_SHMINFO) EVO_Bin(string);

        if(exec_obj) //131274 point 2, make default color red (index 2)
          ((EVO_Bin*)exec_obj)->PutXColorMapIndex(RED_COLOR_INDEX);

        if( bin_comm ) // tell the bintool, if up, to sync up
          if( bin_comm->get_child_wid() > 0 ) // sync up spreadsheet 4-18-95 VG
            bin_comm->notify_child ( EV_BIN, EV_INTERTOOL, EV_GLOBAL_REFRESH );
      }
      myfn = new(BASE_SHMINFO) EVO_FlowNode (); // create the flownode, named? Yes, named.
      if(mysf && myfn)
      {
        myfn->UpdateName();
        if( exec_obj )
          myfn->PutExecuteObj ( exec_obj );  // put the child subflow into the flownode
        myfn->Move( g_last_mouse_pop_x, g_last_mouse_pop_y ); // never forget...
        mysf->PutFlowNode(myfn);  // put the flownode into the current subflow
      }

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
      // Note that we're sort of hacking this but, we want the flow tool
      // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly
    }
	  break;
	case CREAT_OTHR: // other --- ?
	case CREAT_NONE: // none
	case CREAT_FN: // Flownode
	default :
	  TR_DEBUG2 ( FLOW_TOOL, BIT_9, 0,  "CreateIntentCallback()14 intent=%d for `%s` unhandled\n",
		      creation_intent, string?string:"NULL" );
	  break;
	}

      if ( myfn ) // a flownode is accessable, create some ui
  	{
	  SharedMemory::lock shmLock;
	  bfNode *node = unpackFlowNode ( myfn ); // create it in ui land
	  node->updateText ( &text_toggles[0] );
	  node->paint();
  	}

      creation_intent = CREAT_NONE; // were done, 0=none
      XtFree ( string );
    }
}

void selNewUnisonTest( int which_test )
{
  if (moObjFinder == NULL)  moObjFinder = utl_create_object_finder(main_window, gcm);
  if(moObjFinder)
    {
      creation_intent = CREAT_TG; // create TestGroup=2
      int allowedTypes[] = { EV_TESTGROUP, EV_MID_TM_FAMILY, EV_MID_FUNC_DESCRIPTOR };
      bool selectedTypes[sizeof(allowedTypes)/sizeof(int)];
      memset(selectedTypes, true, sizeof(selectedTypes)/sizeof(bool));

      moObjFinder->ShowFinder( allowedTypes,
			       selectedTypes,
			       sizeof(selectedTypes)/sizeof(bool),
			       CreateIntentCallback);
      XtAddCallback( moObjFinder->GetSelectionBox(), XmNcancelCallback, (XtCallbackProc)CancelIntentCallback, NULL );
    }
}

void selNewUnisonCCTest( int which_test )
{
  if (moObjFinder == NULL)  moObjFinder = utl_create_object_finder(main_window, gcm);
  if(moObjFinder)
    {
      creation_intent = CREAT_CTG; // create ConcurrentTestGroup=5
      int allowedTypes[] = { EV_CTESTGROUP }; //, EV_MID_TM_FAMILY, EV_MID_FUNC_DESCRIPTOR
      bool selectedTypes[sizeof(allowedTypes)/sizeof(int)];
      memset(selectedTypes, true, sizeof(selectedTypes)/sizeof(bool));

      moObjFinder->ShowFinder( allowedTypes,
			       selectedTypes,
			       sizeof(selectedTypes)/sizeof(bool),
			       CreateIntentCallback);
      XtAddCallback( moObjFinder->GetSelectionBox(), XmNcancelCallback, (XtCallbackProc)CancelIntentCallback, NULL );
    }
}

void selNewSubflow()
{
  creation_intent = CREAT_SF; //create Subflow=3
  LastEvType = EV_SUBFLOW; //EV_SHARED_SUBFLOW;
  if (!finder_subflows)
      finder_subflows = utlCreateObjectFinder(main_window, gcm);
  finder_subflows->ShowFinder(EV_SUBFLOW, (XtCallbackProc)CreateIntentCallback);
  XtAddCallback(finder_subflows->GetSelectionBox(), XmNcancelCallback, (XtCallbackProc)CancelIntentCallback, NULL);
}


void selNewBin()
{
  creation_intent = CREAT_BIN; //create Bin=4
  LastEvType = EV_BIN;
  if (!finder_bins)
  {
      finder_bins = utlCreateObjectFinder(main_window, gcm);
      const char* nullbin = remove_null_bin();
      if (nullbin)
          finder_bins->SetExclude(nullbin);
  }
  finder_bins->ShowFinder(EV_BIN, (XtCallbackProc)CreateIntentCallback);
  XtAddCallback(finder_bins->GetSelectionBox(), XmNcancelCallback, (XtCallbackProc)CancelIntentCallback, NULL);
}

// replace/create bin object in existing flownode
void ReplaceBinCallback ( Widget wid, XtPointer client, XtPointer acs )
{
  XmSelectionBoxCallbackStruct *callback_data = ( XmSelectionBoxCallbackStruct *)acs;
  char *string = NULL;
  if ( XmStringGetLtoR( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
      bfNode *bn = get_known_flownode();
      if (bn)
	{
	  EVO_FlowNode *fn = bn->flownode();
	  if ( fn )
	    {
	      SharedMemory::lock shmLock;
              // don't let them type in the NullBin either!
              if(string && EVO_Bin::NullBinName && strcmp(string, EVO_Bin::NullBinName) == 0)
              {
                 UpdateStatus("Cannot assign NullBin");
                 XtFree ( string );
                 return;
              }
	      BaseSymbol* exec_obj = TR_FindSymbol( string );
	      if( exec_obj == NULL ) // didnt find it, create it with last known ev_type
		{
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

		  exec_obj = (BaseSymbol*) new(BASE_SHMINFO) EVO_Bin(string);

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
      // Note that we're sort of hacking this but, we want the flow tool
      // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

		  if (exec_obj) //131274 point 2, make default color red (index 2)
		    ((EVO_Bin*)exec_obj)->PutXColorMapIndex(RED_COLOR_INDEX);

		  if( bin_comm ) // tell the bintool, if up, to sync up
		    if( bin_comm->get_child_wid() > 0 ) // sync up spreadsheet 4-18-95 VG
		      bin_comm->notify_child ( EV_BIN, EV_INTERTOOL, EV_GLOBAL_REFRESH );
		}
	      fn->PutExecuteObj ( exec_obj );
	    }
	  // there needs to be more here, the text changes, but the
	  // color doesnt
	  bn->updateText ( &text_toggles[0] );
	  bn->paint();
	}
      XtFree(string);
    }
}

// replace/create  suspend object in existing flownode
void ReplaceSuspendCallback (  Widget wid, XtPointer client, XtPointer acs )
{
  XmSelectionBoxCallbackStruct *callback_data = ( XmSelectionBoxCallbackStruct *)acs;
  char *string = NULL;
  if ( XmStringGetLtoR( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string ) )
    {
      bfNode *bn = get_known_flownode();
      if (bn)
	{
	  EVO_FlowNode *fn = bn->flownode();
	  if ( fn )
	    {
	      SharedMemory::lock shmLock;
	      BaseSymbol* exec_obj = TR_FindSymbol( string );
	      if( exec_obj == NULL ) // didnt find it, create it with last known ev_type
		{
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

		  exec_obj = (BaseSymbol*) new(BASE_SHMINFO) EVO_SuspendState (string);

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
      // Note that we're sort of hacking this but, we want the flow tool
      // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly
 		}
	      fn->PutSuspendObj ( exec_obj );
	    }
	  bn->updateText ( &text_toggles[0] );
	  bn->paint();
	}
      XtFree(string);
    }
}


// utility function that knows how to deal with our synthetic
// testgroup ids
char * getUniqueRName(int otype)
{
    int ii = 0;
    int max_iterations = 10000; // one would imagine this would be enough
    int prefix_len = 0;
    char * str = NULL;
    const char * prefix = NULL;


    // 143919 2012-0808 MEM removed unneeded hybrid code

      {
	prefix = ev_GetTypeStr((ev_type)otype);
	if(prefix == NULL) {
	  prefix = "Unknown_Type"; // got to give it something!
	}
      }
    // allocate enough space to hold the prefix and 20 characters
    // for uniqueness
    prefix_len = strlen(prefix);
    str = new char[prefix_len + 20];

    if(str == NULL) {
        return str; // out of memory?
    }

    SharedMemory::lock shmLock;
    for(ii = 0; ii < max_iterations; ii++) {
        sprintf(str, "%s_%d", prefix, ii);
        if ( !TR_SymbolExists ( str ) ) {
            break; // we're done when we find a string that doesn't already exist.
        }
    }
    // at least we tried
    if(ii == max_iterations) {
        sprintf(str, "%s__", prefix);
    }
    return str;
}


moObjectFinderDialog * utl_create_object_finder(Widget parent, Gcm* gcm)
{
  moObjectFinderDialog * finder = new moObjectFinderDialog(parent, gcm);
  if(finder && !finder->IsOk())
  {
    delete finder;
    finder = NULL;
  }
  return finder;
}

/************************************************************************
 *  function : resize_handler                                           *
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *  fixed "finder growth" LTXun25416 05-12-03                           *
 ************************************************************************/
#define RESIZEH 200
static void resize_handler ( Widget, XtPointer client_data, XEvent *event)
{
  if(client_data == NULL){return;}

  moObjectFinderDialog * dlog = (moObjectFinderDialog*)client_data;

  switch( event->type ) {
    case ConfigureNotify :
    {
      static unsigned int last_serial = 0;

      XConfigureEvent * configEvent = (XConfigureEvent*)event;
      if (configEvent->serial >= last_serial+1000 && configEvent->window == XtWindow( dlog->GetSelectionBox()))
      {
        Dimension height = 0;
        Widget form = dlog->GetMainForm();
        if (form) {
          XtVaGetValues(form, XmNheight, &height, NULL);

          height = ((event->xconfigure.height - RESIZEH ) > 0)
                      ? event->xconfigure.height - RESIZEH
                      : height;
          XtVaSetValues( form, XmNheight, height, NULL);
          last_serial = configEvent->serial;
        }
      }
    }
    break;
    default:
        break;
  }
}


void moObjectFinderDialog::CallUserCb()
{
  if(_user_callback)
  {
    Widget txtw = GetSelectionText(); // get the name of the testgroup, NOT the name of the default.
    char *tgname = XmTextGetString (txtw);

    TR_DEBUG3 ( FLOW_TOOL, BIT_9, 0, "moObjectFinderDialog::CallUserCb() 0x%X name=%s vs %s",
		_user_callback, GetSelectedDefault()?GetSelectedDefault(): "NULL", tgname?tgname:"NULL" );

    // make a XmSelectionBoxCallbackStruct
    // and fill it up with the right stuff
    // otherwise its now crash code, Mylene.
    XmSelectionBoxCallbackStruct *mycbs = new XmSelectionBoxCallbackStruct;

    mycbs->reason = XmCR_OK;
    mycbs->event = NULL;
    // mycbs->value = XmStringCreateSimple( (char *)GetSelectedDefault() );
    mycbs->value = XmStringCreateSimple( tgname );
    mycbs->length = 1;

    _user_callback( m_selection_box, this, mycbs );

    XtFree(tgname);
  }
  Hide();
}

 // 143919 2012-0808 MEM This code was removed from use when we converted to TestGroups/ConcurrentTestGroups since it no
// longer made sense from a use model standpoint

//138372 convienence func to get this widget
Widget moObjectFinderDialog::GetSelectionText()
{
  return XmSelectionBoxGetChild(m_selection_box, XmDIALOG_TEXT);
}


void moObjectFinderDialog::EnableOKButton ( bool ena )  // 138994 API to manage OK button
{
  Widget okb = XmSelectionBoxGetChild( m_selection_box, XmDIALOG_OK_BUTTON);
  XtSetSensitive( okb, ena );
}
bool moObjectFinderDialog::IsInherit() const  // 144993 returns true if the inherit button is selected else false
{
  return XtIsSensitive( m_radioBox) && EVM_get_radio(m_radioBox) == 1;
}

bool moObjectFinderDialog::IsOkEnabled() const  // 138994 manage OK button
{
  Widget okb = XmSelectionBoxGetChild( m_selection_box, XmDIALOG_OK_BUTTON);
  return XtIsSensitive( okb );
}

//138994 change testgroup name to see if the ok button should be enabled
void moObjectFinderDialog::change_tgname ( Widget wid, XtPointer clientd, XtPointer )
{
  moObjectFinderDialog *mofd = (moObjectFinderDialog *)clientd;
  char *tgname = XmTextGetString (wid);
  if ( tgname && strlen(tgname) == 0 )
    {
      if ( mofd && mofd->IsOkEnabled() )
	mofd->EnableOKButton (false ); // 138994 API to manage OK button
    }
  else
    {
      if ( mofd && !mofd->IsOkEnabled() )
	mofd->EnableOKButton ( true ); // 138994 API to manage OK button
    }
  XtFree(tgname);
}

const char * objectColHeading[] = {"Name", "Type", NULL};
const char * typeColHeading[] = {"Allowed Types", NULL};

int moObjectFinderDialog::GetCreateType() const
{
  return m_create_type;
}

void moObjectFinderDialog::SetCreateType (int myt )
{
  m_create_type = myt;
}
extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);

/************************************************************************
 *  function : create_dlog                                              *
 *  Purpose:   This function will create a motif dialog box with the    *
 *             appropriate widgets and callbacks needed to allow for    *
 *             Unison object  selection.                                *
 ************************************************************************/
#define DWIDTH 350
#define DHEIGHT 356
#define IHEIGHT 556 //240

bool moObjectFinderDialog::create_dlog(Widget parent)
{
  if(parent == NULL || m_selection_box != NULL){return false;}

  int argcnt = 0;
  Arg args[52];
  XmString xmstr[5];

  XtInitializeWidgetClass(xmDialogShellWidgetClass);
  argcnt = 0;
  XtSetArg(args[argcnt], XmNtitle, "Object Finder"); argcnt++;
  XtSetArg(args[argcnt], XmNwidth, DWIDTH ); argcnt++;
  XtSetArg(args[argcnt], XmNheight, DHEIGHT ); argcnt++;
  Widget dlog = XtCreatePopupShell("enVisionMoObjectFinder",xmDialogShellWidgetClass,parent,args,argcnt);

  XtInitializeWidgetClass(xmSelectionBoxWidgetClass);
  argcnt = 0;

  XtSetArg(args[argcnt], XmNcancelLabelString, (xmstr[0]=XmStringCreateLtoR(
  (char *)"Cancel", XmSTRING_DEFAULT_CHARSET))); argcnt++;

  // This is the list on the left
  XtSetArg(args[argcnt], XmNdialogType, XmDIALOG_PROMPT); argcnt++;
  XtSetArg(args[argcnt], XmNwidth, 700 ); argcnt++; // sbadalya 149918 11-26-2013
  XtSetArg(args[argcnt], XmNheight, 356); argcnt++;
  XtSetArg(args[argcnt], XmNnoResize, False ); argcnt++;
  XtSetArg(args[argcnt], XmNresizePolicy, XmRESIZE_NONE ); argcnt++;
  m_selection_box = XtCreateWidget("moObjectFinderSelBox",xmSelectionBoxWidgetClass,dlog,args,argcnt);
  XtRealizeWidget(m_selection_box);

  XmStringFree( xmstr[0] );

  XtAddEventHandler ( m_selection_box, StructureNotifyMask, False, (XtEventHandler)resize_handler, (XtPointer)this );

  Widget selectionLabel = XmSelectionBoxGetChild(m_selection_box, XmDIALOG_SELECTION_LABEL);
  if(selectionLabel)
  {
    // XtUnmanageChild(selectionLabel);
    xmstr[0]=XmStringCreateLtoR((char *)"TestGroup Name:", XmSTRING_DEFAULT_CHARSET);
    XtVaSetValues( selectionLabel, XmNlabelString, xmstr[0], NULL);
    XmStringFree( xmstr[0] );
  }

  Widget selectionfield = XmSelectionBoxGetChild(m_selection_box, XmDIALOG_TEXT);
  if(selectionfield)
   {
     XtVaGetValues (selectionfield, XmNbackground, &_bg_color, XmNforeground, &_fg_color, XmNhighlightColor, &_sel_color, NULL );
     //  XtUnmanageChild(selectionfield);
     XtAddCallback ( selectionfield, XmNvalueChangedCallback, (XtCallbackProc)moObjectFinderDialog::change_tgname, (XtPointer)this );
   }

  XtUnmanageChild ( XmSelectionBoxGetChild ( m_selection_box, XmDIALOG_HELP_BUTTON ));
  XtManageChild ( XmSelectionBoxGetChild ( m_selection_box,XmDIALOG_APPLY_BUTTON ));

  Widget applyButton = XmSelectionBoxGetChild(m_selection_box, XmDIALOG_APPLY_BUTTON);
  if(applyButton)
  {
    XtUnmanageChild ( applyButton );
    //     xmstr[0]=XmStringCreateLtoR((char *)"New...", XmSTRING_DEFAULT_CHARSET);
    //     XtVaSetValues( applyButton, XmNlabelString, xmstr[0], NULL);
    //     XmStringFree( xmstr[0] );
    //     XtAddCallback( m_selection_box, XmNapplyCallback, (XtCallbackProc)do_new_dlog, this);
  }

  XtInitializeWidgetClass(xmFormWidgetClass);
  argcnt = 0;
  XtSetArg(args[argcnt], XmNheight, IHEIGHT); argcnt++;
  XtSetArg(args[argcnt], XmNresizable, True ); argcnt++; // fixed "finder growth" LTXun25416 05-12-03 MEM
  XtSetArg(args[argcnt], XmNwidth, 5000 ); argcnt++;
  XtSetArg(args[argcnt], XmNnoResize, False ); argcnt++; // fixed "finder growth" LTXun25416 05-12-03 MEM
  XtSetArg(args[argcnt], XmNresizePolicy, XmRESIZE_GROW ); argcnt++; // fixed "finder growth" LTXun25416 05-12-03
  m_main_form = XtCreateWidget("moObjectFinderForm",xmFormWidgetClass,m_selection_box,args,argcnt);
  XtManageChild(m_main_form);

  Boolean  argok = False;
  argcnt = 0;
  {
      XmString    tmp0;

      tmp0 = (XmString) BX_CONVERT(m_main_form, "Creation Policy:",
              XmRXmString, 0, &argok);
      XtSetArg(args[argcnt], XmNlabelString, tmp0); if (argok) argcnt++;
      XtSetArg(args[argcnt], XmNx, 27); argcnt++;
      XtSetArg(args[argcnt], XmNy, 268); argcnt++;
      XtSetArg(args[argcnt], XmNwidth, 100); argcnt++;
      XtSetArg(args[argcnt], XmNheight, 27); argcnt++;
      XtSetArg(args[argcnt],XmNtopAttachment, XmATTACH_NONE);argcnt++;
      XtSetArg(args[argcnt],XmNrightAttachment, XmATTACH_NONE); argcnt++;
      XtSetArg(args[argcnt],XmNbottomAttachment, XmATTACH_FORM); argcnt++;
      XtSetArg(args[argcnt],XmNleftAttachment, XmATTACH_FORM); argcnt++;
      m_createPolicyLabel = XmCreateLabel(m_main_form,
          (String)"m_createPolicyLabel",
          args,
          argcnt);
      XtManageChild(m_createPolicyLabel);

      /*
       * Free any memory allocated for resources.
       */
      XmStringFree((XmString)tmp0);
  }

  argcnt = 0;
  XtSetArg(args[argcnt], XmNorientation, XmHORIZONTAL); argcnt++;
  XtSetArg(args[argcnt], XmNx, 146); argcnt++;
  XtSetArg(args[argcnt], XmNy, 194); argcnt++;
  XtSetArg(args[argcnt], XmNwidth, 178); argcnt++;
  XtSetArg(args[argcnt], XmNheight, 30); argcnt++;
  XtSetArg(args[argcnt], XmNtopAttachment, XmATTACH_NONE);argcnt++;
  XtSetArg(args[argcnt], XmNrightAttachment, XmATTACH_FORM); argcnt++;
  XtSetArg(args[argcnt], XmNbottomAttachment, XmATTACH_FORM); argcnt++;
  XtSetArg(args[argcnt], XmNleftAttachment, XmATTACH_WIDGET); argcnt++;
  XtSetArg(args[argcnt], XmNleftWidget, m_createPolicyLabel); argcnt++;
  XtSetArg(args[argcnt], XmNleftOffset, 20); argcnt++;
  XtSetArg(args[argcnt], XmNisHomogeneous, False); argcnt++;
  m_radioBox = XmCreateRadioBox(m_main_form,
      (String)"m_radioBox",
      args,
      argcnt);
  XtManageChild(m_radioBox);

  argcnt = 0;
  {
      XmString    tmp0;

      tmp0 = (XmString) BX_CONVERT(m_radioBox, "Clone",
              XmRXmString, 0, &argok);
      XtSetArg(args[argcnt], XmNlabelString, tmp0); if (argok) argcnt++;
      XtSetArg(args[argcnt], XmNwidth, 172); argcnt++;
      XtSetArg(args[argcnt], XmNheight, 21); argcnt++;
      XtSetArg(args[argcnt], XmNset, True); argcnt++;
      m_cloneButton = XmCreateToggleButton(m_radioBox,
          (String)"m_cloneButton",
          args,
          argcnt);
      XtManageChild(m_cloneButton);

      /*
       * Free any memory allocated for resources.
       */
      XmStringFree((XmString)tmp0);
  }

  argcnt = 0;
  {
      XmString    tmp0;

      tmp0 = (XmString) BX_CONVERT(m_radioBox, "Inherit",
              XmRXmString, 0, &argok);
      XtSetArg(args[argcnt], XmNlabelString, tmp0); if (argok) argcnt++;
      XtSetArg(args[argcnt], XmNwidth, 172); argcnt++;
      XtSetArg(args[argcnt], XmNheight, 21); argcnt++;
      m_inheritButton = XmCreateToggleButton(m_radioBox,
          (String)"m_inheritButton",
          args,
          argcnt);
      XtManageChild(m_inheritButton);

      /*
       * Free any memory allocated for resources.
       */
      XmStringFree((XmString)tmp0);
  }

  Widget scrolledWindowType = XtVaCreateManagedWidget("scrolledWindowType", xmScrolledWindowWidgetClass, m_main_form,
                                  XmNscrollingPolicy, XmAPPLICATION_DEFINED,XmNrefigureMode, False, XmNallowResize, False,
                                  XmNwidth, 350,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_POSITION,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, m_radioBox,
                                  XmNbottomOffset, 5,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightPosition, 40,
                                  NULL );
  Widget hscrollBar = XtVaCreateManagedWidget ("selHScroll",xmScrollBarWidgetClass, scrolledWindowType,
                                  XmNorientation, XmHORIZONTAL,XmNheight, 16,NULL );
  Widget vscrollBar  = XtVaCreateManagedWidget ("selVScroll",xmScrollBarWidgetClass, scrolledWindowType,
                                  XmNorientation, XmVERTICAL,XmNwidth, 16,NULL );
  Widget selectionTypeSheet = XtVaCreateManagedWidget("selectionTypeSheet", spreadsheetWidgetClass, scrolledWindowType,NULL);

  XmScrolledWindowSetAreas( scrolledWindowType, hscrollBar, vscrollBar, selectionTypeSheet );

  m_typeSelectionSheet = new TypeSelectionSheet(m_global_gcm, this, typeColHeading, selectionTypeSheet, hscrollBar, vscrollBar);

 // XtAddEventHandler ( selectionTypeSheet, StructureNotifyMask, False, (XtEventHandler)TypeSelectionSheet::sheet_structure_handler,
 //                     (XtPointer)m_typeSelectionSheet );

//  XtAddCallback ( spreadsheet, XmNlosingFocusCallback, (XtCallbackProc)EditorSheet::focus_cb, m_calSelectionSheet );


  {
    argcnt = 0;
    XmString tmp0;
    tmp0 = (XmString) BX_CONVERT(m_main_form, "Filter:", 
            XmRXmString, 0, &argok);
    XtSetArg(args[argcnt], XmNlabelString, tmp0); if (argok) argcnt++;
    XtSetArg(args[argcnt], XmNx, 0); argcnt++;
    XtSetArg(args[argcnt], XmNy, 6); argcnt++;
    XtSetArg(args[argcnt], XmNleftWidget, scrolledWindowType); argcnt++;
    XtSetArg(args[argcnt], XmNleftAttachment, XmATTACH_WIDGET); argcnt++;
    Widget filterLabel = XmCreateLabel(m_main_form,
        (String) "filterLabel" /* Fix for -Wwrite-strings */,
        args, 
        argcnt);
    XtManageChild(filterLabel);
    
    /*
    * Free any memory allocated for resources.
    */
    XmStringFree((XmString)tmp0);

    argcnt = 0;
    XtSetArg(args[argcnt], XmNtopAttachment, XmATTACH_FORM); argcnt++;
    XtSetArg(args[argcnt], XmNrightAttachment, XmATTACH_FORM); argcnt++;
    XtSetArg(args[argcnt], XmNleftWidget, filterLabel); argcnt++;
    XtSetArg(args[argcnt], XmNleftAttachment, XmATTACH_WIDGET); argcnt++;
    XtSetArg(args[argcnt], XmNbottomAttachment, XmATTACH_NONE); argcnt++;
    m_filter_box = XmCreateTextField(m_main_form,
        (String) "filterTextField" /* Fix for -Wwrite-strings */,
        args, 
        argcnt);
    XtManageChild(m_filter_box);
    XtAddCallback(m_filter_box, XmNvalueChangedCallback, (XtCallbackProc)moObjectFinderDialog::filterItems_CB, (XtPointer)this);
  }

  Widget scrolledWindowObj = XtVaCreateManagedWidget("scrolledWindowObj", xmScrolledWindowWidgetClass, m_main_form,
                                  XmNscrollingPolicy, XmAPPLICATION_DEFINED,XmNrefigureMode, False, XmNallowResize, False,
                                  XmNwidth, 350,
                                  XmNtopAttachment, XmATTACH_WIDGET,
                                  XmNtopWidget, m_filter_box,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, m_radioBox,
                                  XmNleftAttachment, XmATTACH_POSITION,
                                  XmNbottomOffset, 5,
                                  XmNleftPosition, 40,
                                  NULL );
  Widget hscrollBarObj = XtVaCreateManagedWidget ("selHScrollObj",xmScrollBarWidgetClass, scrolledWindowObj,
                                  XmNorientation, XmHORIZONTAL,XmNheight, 16,NULL );
  Widget vscrollBarObj  = XtVaCreateManagedWidget ("selVScrollObj",xmScrollBarWidgetClass, scrolledWindowObj,
                                  XmNorientation, XmVERTICAL,XmNwidth, 16,NULL );
  Widget selectionObjectSheet = XtVaCreateManagedWidget("selectionObjectSheet", spreadsheetWidgetClass, scrolledWindowObj,NULL);

  XmScrolledWindowSetAreas( scrolledWindowObj, hscrollBarObj, vscrollBarObj, selectionObjectSheet );

  m_objectSelectionSheet = new ObjectSelectionSheet(m_global_gcm, this, objectColHeading, selectionObjectSheet, hscrollBarObj, vscrollBarObj);

  makeIcons(m_global_gcm);

  XtManageChild(m_selection_box);

  EnableOKButton (false);
  return( true );
}

void moObjectFinderDialog::filterItems_CB(Widget filterWidget, XtPointer dlogPointer, XtPointer)
{
    moObjectFinderDialog *finderDialog = (moObjectFinderDialog *)dlogPointer;
    if (!filterWidget || !finderDialog)
        return;

    finderDialog->filterSyncObjectList();
}

void moObjectFinderDialog::filterSyncObjectList()
{
    syncObjectList();
}

moObjectFinderDialog::moObjectFinderDialog(Widget parent, Gcm *gcm)
: m_global_gcm(gcm), m_selection_box(NULL), m_main_form(NULL), m_is_inited(false), _user_callback(NULL),
  m_typeSelectionSheet(NULL), m_objectSelectionSheet(NULL), m_icons(NULL),
  m_radioBox(NULL), m_inheritButton(NULL), m_cloneButton(NULL), m_filter_box(nullptr)
{
  m_is_inited = create_dlog(parent);

  m_allowed_types = new char_list_xt(0, OBJECT_NAME_LENGTH);
  m_object_names = new char_list_xt(0, OBJECT_NAME_LENGTH);
  m_object_types = new char_list_xt(0, OBJECT_NAME_LENGTH);
}

moObjectFinderDialog::~moObjectFinderDialog()
{
  if(m_allowed_types)
  {
    delete m_allowed_types;
    m_allowed_types = NULL;
  }
  if(m_object_types)
  {
   delete m_object_types;
   m_object_types = NULL;
  }
  if(m_object_types)
  {
   delete m_object_types;
   m_object_types = NULL;
  }
  if(m_icons)
  {
    delete [] m_icons;
    m_icons = NULL;
  }
}

void moObjectFinderDialog::makeIcons(Gcm * g_gcm)
{
  int planes = XDisplayPlanes ( g_gcm->get_display(), DefaultScreen( g_gcm->get_display()) );

  m_icons = new pm_cache(XtParent(m_selection_box));

  // this is short featured. I have four icons
  m_icons->load_xpm_data ((char**) cell_test_xpm, MINI_UTEST_ICON );
  m_icons->load_xpm_data ((char**) cell_cct_xpm, MINI_CTEST_ICON );
  m_icons->load_xpm_data((char**)cell_exec_xpm, MINI_EXEC_ICON);
  m_icons->load_xpm_data ((char**) cell_lock_xpm, MINI_LOCK_ICON );
}


int moObjectFinderDialog::GetPixmapIndex(int the_type, bool privateObj)
{
  switch(the_type)
 {
    case EV_MID_TM_FAMILY:
    case EV_MID_FUNC_DESCRIPTOR:
    {
      return MINI_EXEC_ICON;
    }
 case EV_TESTGROUP:
    case EV_UTEST:
    {
      return (privateObj ? MINI_LOCK_ICON : MINI_UTEST_ICON);
    }
   case EV_CTESTGROUP:
    case EV_CTEST:
    {
      return MINI_CTEST_ICON;
    }
  }
  return -1;
}

Pixmap moObjectFinderDialog::GetPixmap( int which )
{
  if(m_icons)
  {
    // if which is greater than the number of icons the cache holds or is less than 0,
    // get_pm_at will return None.
    return m_icons->get_pm_at(which);
  }
  return None;
}

///<update the m_allowed_types string list with these types
void moObjectFinderDialog::updateTypeList(int * allowedTypes, int num_allowed, bool *selectedTypes, int num_selected)
{
  m_allowed_types->destroy_string_table();
  m_allowed_types->destroy_compound_string();
  m_allowed_types->clear_list();

  bool enable = false;
  bool foundUTLTestMethod = false;
  if(allowedTypes)
  {
    for(int ii = 0; ii < num_allowed; ii++)
    {
      if (allowedTypes[ii] != EV_MID_TM_FAMILY  && allowedTypes[ii] != EV_MID_FUNC_DESCRIPTOR)
      {
        // we should have some thing other than this hack
        enable = true;
      }
      const char * typeString = ev_GetTypeStr((ev_type) allowedTypes[ii] );
      if (allowedTypes[ii] == EV_TESTGROUP ) typeString = TESTGROUP_NAME; //138372 exception
      if ( allowedTypes[ii] == EV_CTESTGROUP ) typeString = CTESTGROUP_NAME; //138372 exception

      if (std::string(typeString) == "UTLTestMethod")
          foundUTLTestMethod = true;

      m_allowed_types->set_entry (ii, typeString);
    }

    // add SureTest if UTLTestMethod is found since SureTest do not have their own ev_type
    if (foundUTLTestMethod)
        m_allowed_types->set_entry (num_allowed, "SureTest");
  }

  // deal with the structure changes, but don't redraw yet
  m_typeSelectionSheet->Reset(NULL, true);

  // now we have to deal with the selections
  if(selectedTypes)
  {
    int max_types_row = m_typeSelectionSheet->GetNumOfDisplayRows();
    int data_row;
    for(data_row = 0; data_row < num_selected && data_row < max_types_row; data_row++)
    {
      m_typeSelectionSheet->SetSelection(data_row+1, selectedTypes[data_row], true);
    }

    if (foundUTLTestMethod)
    {
        // Can't use bool *selectedTypes that is passed in constructor due to SureTest and UTLTestMethods being the same EV_TYPE
        m_typeSelectionSheet->SetSelection(data_row+1, true, true);
    }

    m_typeSelectionSheet->RedrawAll();
  }
  enableNewButton(enable);
}

void moObjectFinderDialog::enableNewButton(bool enable)
{
  if(m_selection_box)
  {
    Widget new_button = XmSelectionBoxGetChild(m_selection_box, XmDIALOG_APPLY_BUTTON);
    if(new_button)
    {
      XtSetSensitive(new_button, enable);
    }
  }
}


/// gets the lists of objects of this type - caller must delete returned memory
char_list_xt * moObjectNames(const char *objtypname ) //ev_type objtype)
{
  TR_DEBUG1 ( FLOW_TOOL, BIT_19, 0, "moObjectNames ( `%s` )", objtypname ?objtypname :"NULL" );
  if ( objtypname == NULL ) return NULL;

  ev_type objtype = EV_NOTHING;

  if (strcmp ( objtypname, TESTGROUP_NAME ) == 0 )
    {
      objtype = EV_TESTGROUP; //EV_FLOWNODE;
    }
  else if ( strcmp ( objtypname, CTESTGROUP_NAME ) == 0 )
    {
      objtype = EV_CTESTGROUP; //EV_FLOWNODE;
    }
  else objtype = ev_GetType( objtypname );

  TR_DEBUG1 ( FLOW_TOOL, BIT_19, 0, "moObjectNames() type is %d", objtype );

  if(objtype == EV_NOTHING) return NULL;

  SharedMemory::lock shmLock;
  int nn = 0, num = TR_GetNumOfNames ( objtype ); // get number of SM objects
  TR_DEBUG1 ( FLOW_TOOL, BIT_19, 0, "moObjectNames() %d named objects", num );

      // make the transport structure...
      char_list_xt *Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );
      TR_GetDisplayNameList ( Items->get_list(), num, OBJECT_NAME_LENGTH, objtype );
      return Items;
    }


void moObjectFinderDialog::updateCreationPolicy()
{
  SharedMemory::lock shmLock;

  if(m_typeSelectionSheet && m_radioBox && m_createPolicyLabel)
  {
    int num_types = m_typeSelectionSheet->GetNumOfDisplayRows();
    //    fprintf ( stderr, "mOFD::syncObjectList(%s) num_types=%d\n", seed?seed:"NULL",num_types );
    for(int ii = 0; ii < num_types; ii++)
    {
      if(m_typeSelectionSheet->IsSelected(ii, 0))
      {
        char * typeString = m_typeSelectionSheet->FetchCellText(ii, 0, false, false);
        if(typeString && *typeString)
        {
          int objtype = (int)ev_GetType(typeString);
          if( objtype == EV_TESTGROUP ||  strcmp ( typeString, TESTGROUP_NAME ) == 0 )
          {
            XtSetSensitive(m_radioBox, true);
            XtSetSensitive(m_createPolicyLabel, true);
            return;
          }
        }
      }
    }
    XtSetSensitive(m_createPolicyLabel, false);
    XtSetSensitive(m_radioBox, false);
  }
}

extern bool isPrivate(BaseSymbol*);
void moObjectFinderDialog::syncObjectList(const char * seed)
{
  SharedMemory::lock shmLock;
  m_object_names->destroy_string_table();
  m_object_names->destroy_compound_string();
  m_object_names->clear_list();

  m_object_types->destroy_string_table();
  m_object_types->destroy_compound_string();
  m_object_types->clear_list();

  m_privates.clear();

  if(m_typeSelectionSheet)
  {
    int num_types = m_typeSelectionSheet->GetNumOfDisplayRows();
    //    fprintf ( stderr, "mOFD::syncObjectList(%s) num_types=%d\n", seed?seed:"NULL",num_types );
    for(int ii = 0; ii < num_types; ii++)
    {
      if (m_typeSelectionSheet->IsSelected(ii, 0))
      {
        char * typeString = m_typeSelectionSheet->FetchCellText(ii, 0, false, false);
         if(typeString && *typeString)
        {
            bool isSureTestSelect = (std::string(typeString) == "SureTest");
            int objtype = 0;
            if (!isSureTestSelect)
                objtype = (int)ev_GetType(typeString);
            else
                objtype = (int)ev_GetType("UTLTestMethod");

	   // exception for testgroup 138372
	   if ( objtype == -1 &&  strcmp ( typeString, TESTGROUP_NAME ) == 0 ) objtype = EV_TESTGROUP;
	   else if (  objtype == -1 &&strcmp ( typeString, CTESTGROUP_NAME ) == 0 ) objtype = EV_CTESTGROUP;
	   char_list_xt * items = nullptr;

        // Have to force SureTest's to get same objects as UTLTestMethod since they are the same EV_TYPE
        if (!isSureTestSelect)
	        items = moObjectNames(typeString);
        else
	        items = moObjectNames("UTLTestMethod");

           bool testGrp = (objtype == EV_TESTGROUP);
           if(items && items->list_length() > 0)
           {
             int num_items = items->list_length();
             for(int nn = 0; nn < num_items; nn++)
             {
                char * itemString = items->get_entry(nn);
                if(itemString && *itemString)
                {
                    // if is sure test and exec object name DOES NOT contain the string "SureTest"
                    // OR
                    // if is not sure test and exec object contains "SureTest" string
                    // we want to skip these as they are mutually exclusive
                    if (
                        (isSureTestSelect && std::string(itemString).find("SureTest") == std::string::npos)
                        || (!isSureTestSelect && std::string(itemString).find("SureTest") != std::string::npos)
                    )
                        continue;
                    if (!DoRegexFilter(itemString))
                        continue;

                    m_object_names->set_entry(m_object_names->list_length(), itemString);
                    m_object_types->set_entry(m_object_types->list_length(), typeString);
                    m_privates.push_back(testGrp ? isPrivate(TR_FindSymbol(itemString)) : false);
                }
             }

             // clean up the memory allocated by moObjectNames
             delete items;
             items = NULL;
           }
        }
        if(typeString)
        {
          delete [] typeString;
          typeString = NULL;
        }
      }
    }
  }
  m_objectSelectionSheet->Reset(seed, true);
  m_objectSelectionSheet->RedrawAll();
}

bool moObjectFinderDialog::DoRegexFilter(const char* objName)
{
    if (!m_filter_box || XmTextGetString(m_filter_box) == nullptr || std::string(XmTextGetString(m_filter_box)).empty() || objName == nullptr)
        return true;

    // filter item
    std::string searchFilterString = XmTextGetString(m_filter_box);
    // If the beginning and the end of the string do not contain the character '*',
    // add it for the "glob" search behavior
    if (searchFilterString[0] != '*')
        searchFilterString = '*' + searchFilterString;
    if (searchFilterString[searchFilterString.length() - 1] != '*')
        searchFilterString += '*';
    return (fnmatch(searchFilterString.c_str(), objName, FNM_CASEFOLD) == 0);
}

//138372 support for testgroup name
void moObjectFinderDialog::SetTestGroupName( const char *nuobj)
{
  Widget selectionfield = GetSelectionText();
  if(selectionfield)
    {
      XmTextSetString( selectionfield, (char *)nuobj );
      if ( nuobj && strlen (nuobj) > 0 ) EnableOKButton( true );
      else  EnableOKButton( false );
    }
}


void moObjectFinderDialog::SelectionChanged(SelectionSheet* whichSheet)
{
  if(whichSheet == m_typeSelectionSheet)
  {
    syncObjectList();
    updateCreationPolicy();
  }
}


/// cause the dialog to be redirected at the given allowed types and the supplied call back.
/// the supplied call back will be called when the user clicks the OK button or does a double click in the
/// object list. (legacy -- may be removed )
// void moObjectFinderDialog::Show(int *allowedTypes, int num_allowed, bool *selectedTypes, int num_selected, XtCallbackProc user_callback)
// {
//   if(m_selection_box)
//   {
//     // in the event that this dialog had already been used, then remove the previous callbacks and
//     if(_user_callback)
//     {
//       XtRemoveCallback( m_selection_box, XmNokCallback, (XtCallbackProc)_user_callback, this);
//     }
//     _user_callback = user_callback;

//     // add the new ones.
//     if(_user_callback)
//     {
//       XtAddCallback( m_selection_box, XmNokCallback, (XtCallbackProc)_user_callback, this);
//     }
//   }

//   updateTypeList(allowedTypes, num_allowed, selectedTypes, num_selected);
//   syncObjectList();

//   m_objectSelectionSheet->ResizeEvent();
//   m_typeSelectionSheet->ResizeEvent();

//   // manage the dlog
//   XtManageChild(m_selection_box);
// }


/// cause the dialog to be redirected at the given allowed types and the supplied call back.
/// the supplied call back will be called when the user clicks the OK button or does a double click in the
/// object list.
void moObjectFinderDialog::ShowFinder( int* myType, bool *selectedTypes, int num_selected, XtCallbackProc user_callback)
{
  if(m_selection_box)
  {
    // in the event that this dialog had already been used, then remove the previous callbacks and
    if(_user_callback)
    {
      XtRemoveCallback( m_selection_box, XmNokCallback, (XtCallbackProc)_user_callback, this);
    }
    _user_callback = user_callback;

    // add the new ones.
    if(_user_callback)
    {
      XtAddCallback( m_selection_box, XmNokCallback, (XtCallbackProc)_user_callback, this);
    }
  }
  SetCreateType ( myType[0] );

  updateTypeList( myType, num_selected, selectedTypes, num_selected);
  syncObjectList();
  updateCreationPolicy();

  m_objectSelectionSheet->ResizeEvent();
  m_typeSelectionSheet->ResizeEvent();

  m_objectSelectionSheet->ScrollVertically(0); // reset scroll positions 139715
  m_typeSelectionSheet->ScrollVertically(0);

  SetTestGroupName ( getUniqueRName(GetCreateType()) ); // and install a default name

  // manage the dlog
  XtManageChild(m_selection_box);
  if (m_filter_box)
  {
    // If displayed and anytime we show the finder, clear out the filter selection
    XmTextSetString(m_filter_box, (char*)"");
    XtManageChild(m_filter_box);
  }
}

void moObjectFinderDialog::Hide()
{
  // unmanage the dlog
  XtUnmanageChild(m_selection_box);
}

CacheCell *SelectionSheet::makeHeadingCell(const char * heading)
{
    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));

    builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_READ_ONLY));
    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_HEADING_SHADOWS|SH_NO_SELECT
                                                        |SH_READ_ONLY|SH_NO_TEXT_EDIT));

    Pixel bg = _global_gcm->get_color(GCM_CELL_HEADER); //HEADING_COLUMN_COLOR); // gooder header color 139715
    builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(bg));

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(-1));

    return builder.MakeCacheCell();
}

CacheCell * SelectionSheet::makeGridCell(const char * string, int icon_index)
{
  CacheCellBuilder builder;

  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(string)));
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(string)));

  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_GRAPHIC));   // so we get the behavior
  builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT));
  builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(SH_GRAPHICS_MODE));

  if(icon_index >= 0)
  {
    // indentation is mod 16.
    int * rect = new int[4];
    rect[0] = 16 + 3; rect[1] = 0; rect[2] = 0; rect[3] = 0;
    builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));

  }
  builder.SetAttribute(ATTR_SPARE_1, new IntAData(icon_index));

  builder.SetAttribute(ATTR_BG_COLOR, new PixelAData(_parent_dlog->_bg_color));
  builder.SetAttribute(ATTR_FG_COLOR, new PixelAData(_parent_dlog->_fg_color));

  return builder.MakeCacheCell();
}

SelectionSheet::SelectionSheet( Gcm *gcm, moObjectFinderDialog *parent, bool multiselect, const char ** columnHeadings, Widget spreadsheet, Widget hscrollBar, Widget vscrollBar )
: _global_gcm(gcm), _parent_dlog(parent), _column_headings(columnHeadings), m_selections{}, m_multi_selection(multiselect),
  m_lastClick(0), m_clickRow(-1), m_clickCol(-1)
{
  m_sheet_adapter = new SheetAdapter();


  XtVaGetValues ( spreadsheet, XmNbackground, &parent->_bg_color, NULL );

  XtVaSetValues ( spreadsheet, spreadsheetNinterface, this,
                  spreadsheetNhScrollBar, hscrollBar,
                  spreadsheetNvScrollBar, vscrollBar,
                  spreadsheetNgridColor, parent->_bg_color,
                  spreadsheetNplainFont, _global_gcm->get_font (GCM_CELL_FONT),
                  spreadsheetNheadingFont, _global_gcm->get_font (GCM_CELL_FONT),
                  spreadsheetNboldHeadingFont, _global_gcm->get_font (GCM_CELL_FONT),
                  NULL);


  SetColHeading(SH_NO_HEADING);
  SetRowHeading(SH_NO_HEADING);
  EnableListMode(True);

}
SelectionSheet::~SelectionSheet()
{
}
void SelectionSheet::SelectionChange()
{
}

// returns True if the cell has been clicked on again
// within the double click time
Boolean SelectionSheet::is_double_click(int row, int col, Time currentTime)
{
  if( currentTime <= (m_lastClick +
                      XtGetMultiClickTime(XtDisplay(GetWidget()))) )
  {
      // find out if we clicked in the same cell before (we only
      // get this call if it was a mixed cell) we do the double
      // click spawn
      if( m_clickRow == row && m_clickCol == col )
      {
          // we truely have a double click
          m_lastClick = 0; // prevent a triple click!
          m_clickRow = -1;
          m_clickCol = -1;
          return(True);
      }
  }
  m_lastClick = currentTime;
  m_clickCol = col;
  m_clickRow = row;
  return(False);
}

Pixmap SelectionSheet::GetPixmap(int row, int col)
{
  int which = getPixmapIndex(row, col);
  return _parent_dlog->GetPixmap(which);
}

void SelectionSheet::DrawCell(int ss_row, int ss_col)
{
  // should cause the spreadsheet to use its own drawing code to do this
  DrawListText(ss_row, ss_col);

  Widget wid = GetWidget();
  Display *display = XtDisplay( wid );
  Window window = XtWindow(wid);
  GC gc = GetGC(ss_row, ss_col, True);

  int left= 0, top=0, right=0, bottom=0;
  GetCellLocation(ss_row, ss_col, left, top, right, bottom);

  // we'll have to draw the icon here
  Pixmap pixmap = GetPixmap(ss_row, ss_col);
  if (pixmap != None)
  {
    int width = 0, height = 0;
    if (getIconDimensions(pixmap, (unsigned int *)&width, (unsigned int *)&height))
    {
        width = height = 16;
    }
    XCopyArea( display, pixmap, window, gc, 0, 0, width, height, left, top );  // do icon
  }
}

// returns true if it could determine the dimensions of the pixmap. otherwise false
bool SelectionSheet::getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height)
{
    if( pm != None )
    {
        Window ignore;
        int x = 0, y = 0;
        unsigned int border = 0, depth = 0;

        // XGetGeometry returns a status of 0 on failure
        if( XGetGeometry(XtDisplay(GetWidget()),pm, &ignore, &x, &y, width, height, &border, &depth ) )
        {
            return(true);
        }
    }
    return(false);
}

void SelectionSheet::clearSelections()
{
    int size = m_selections.size();
    for (int ii = 0; ii < size; ++ii)
        m_selections[ii] = false;
}
bool SelectionSheet::IsMultiSelection()
{
  return m_multi_selection;
}


int SelectionSheet::FindString(const char * str, int col)
{
  int row = -1;
  if(col < GetNumOfDisplayCols() && str && *str)
  {
    int max_rows = GetNumOfDisplayRows();
    // skip the heading row
    for(int rr = 1; rr < max_rows; rr++)
    {
      const char * text = fetchCellText(rr, col);
      if(text && *text && strcmp(text, str) == 0)
      {
        row = rr;
        break;
      }
    }
  }
  return row;
}

void SelectionSheet::SetSelection(const char * seed, bool suppressRedraw)
{
  int row = FindString(seed);
  if(row > 0)
  {
    SetSelection(row, true, suppressRedraw);
  }
}

void SelectionSheet::SetSelection(int row, bool selectIt, bool suppressRedraw)
{
  if(row < m_selections.size())
  {
    if(!IsMultiSelection())
    {
      clearSelections();
    }
    m_selections[row] = selectIt;

    if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());
  }
}
void SelectionSheet::ToggleSelection(int row, int col, bool suppressRedraw)
{
  if(row < m_selections.size())
  {
    bool currentState = IsSelected(row, col);
    if(!IsMultiSelection())
    {
      clearSelections();
    }
    m_selections[row] = !currentState;
    if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());
  }
}

bool SelectionSheet::IsSelected(int row, int )
{
  if(row < m_selections.size())
  {
    return m_selections[row];
  }
  return false;
}

Boolean SelectionSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
  switch( event->type ) {
    case ButtonPress:
    {
      if( event->xbutton.button == 1 )
	{
	  if (can_double_click() &&  is_double_click(ss_row, ss_col, event->xbutton.time) && ss_row > 0)
	    {
	      SetSelection(ss_row,true,true); // set the selection, but don't bother redrawing.
	      _parent_dlog->CallUserCb();
	    }
	  else
	    {
	      ToggleSelection(ss_row, ss_col );
	      _parent_dlog->SelectionChanged(this);
	      ChangeEntryCell(ss_row, 0);
	    }
	}
    }
    break;
  }
  return TRUE;
}

// The actions _SpreadsheetRec::processUpAP and _SpreadsheetRec::processDownAP have already been applied
// by the time we get here. So we need to deal with the aftermath
Boolean SelectionSheet::KeyEvent(int entry_row, int, const char *keyChars, XEvent *event)
{
  if(event && event->type == KeyRelease)
  {
    XKeyEvent * keyEvent = (XKeyEvent*)event;
    KeySym keySym = XkbKeycodeToKeysym(keyEvent->display, keyEvent->keycode, 0, event->xkey.state & ShiftMask ? 1 : 0);

    switch (keySym)
    {
      case XK_Up:
        if(entry_row > SelectionSheet::HEADING_ROW)
        {
          SetSelection(entry_row, true);
        }
        break;
      case XK_Down:
        if(entry_row < GetNumOfDisplayRows())
        {
          SetSelection(entry_row, true);
        }
        break;
    }
  }
  return True;
}
int SelectionSheet::getPixmapIndex(int ss_row, int ss_col)
{
  CacheCell * cell = m_sheet_adapter->GetCell(ss_row, ss_col);
  if(cell)
  {
    return cell->GetSpare1();
  }
  return -1;
}

void SelectionSheet::Reset(const char * seed, bool suppressRedraw)
{
  //suppress the redraw until the end
  SetDimensions(GetNumOfDisplayRows(),GetNumOfDisplayCols(), true);
  makeCache();
  SetSelection(seed, true);

  SetRowHeight(20, True, 0,INT_MAX, True, True);

  // redraw suppression is caller's choice
  ResizeEvent(suppressRedraw); // because SetDimensions resets the column widtsh
}

char *SelectionSheet::FetchCellText( int ss_row, int ss_col, Boolean , Boolean )
{
  return SHStrDup(fetchCellText(ss_row, ss_col));
}
void SelectionSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
  fetchCellStyle(ss_row, ss_col, style);
}


TypeSelectionSheet::TypeSelectionSheet( Gcm *gcm, moObjectFinderDialog *parent, const char ** columnHeadings,
                                        Widget spreadsheet, Widget hscrollBar, Widget vscrollBar )
: SelectionSheet(gcm, parent, true, columnHeadings, spreadsheet, hscrollBar, vscrollBar)
{
  SetDimensions(1, 1);
  ChangeEntryCell(0,0);
  SetScrollRow(1); // dont scroll the header 139715
  DisableResizeDragging(true, true);
}


TypeSelectionSheet::~TypeSelectionSheet()
{
}

/// clean out the current cache and rebuild it based upon strings held in the parent dlog
void TypeSelectionSheet::makeCache()
{
  m_sheet_adapter->Zap();

  CacheCell * cell = makeHeadingCell(_column_headings[0]);
  m_sheet_adapter->SetCell(cell, 0,0);

  char_list_xt * allowedTypes = _parent_dlog->GetAllowdTypes();

  SharedMemory::lock shmLock;

  if(allowedTypes)
  {
    for(int obj_row = 0; obj_row < allowedTypes->list_length(); obj_row++)
    {
      const char * typeString = allowedTypes->get_entry(obj_row);
      if(typeString && *typeString)
      {
	// 138372 exception

        int icon_index;
        if (std::string(typeString) != "SureTest")
            icon_index = _parent_dlog->GetPixmapIndex(ev_GetType(typeString));
        else
            icon_index = _parent_dlog->GetPixmapIndex(ev_GetType("UTLTestMethod"));

	// 138372 exception -- weve mangled the flownode string somewhat
	if ( strcmp ( typeString, TESTGROUP_NAME ) == 0 )
	   icon_index = _parent_dlog->GetPixmapIndex(EV_TESTGROUP);
	if ( strcmp ( typeString, CTESTGROUP_NAME ) == 0 )
	   icon_index = _parent_dlog->GetPixmapIndex(EV_CTESTGROUP);

        // the TypeSelection only has the first column so make sure we add the icon
        cell = makeGridCell(typeString, icon_index);
        m_sheet_adapter->SetCell(cell, obj_row+1, 0 );
      }
    }
  }

  m_selections.clear();

  int num_rows = GetNumOfDisplayRows();
  if(num_rows)
    m_selections.resize(num_rows, false);
}

int TypeSelectionSheet::GetNumOfDisplayRows()
{
  return GetNumOfObjectRows() + 1 ;
}

int TypeSelectionSheet::GetNumOfObjectRows()
{
  char_list_xt * allowedTypes = _parent_dlog->GetAllowdTypes();
  if(allowedTypes)
  {
    return allowedTypes->list_length()> 0 ? allowedTypes->list_length() : 0;
  }
  return 0;
}

void TypeSelectionSheet::ResizeEvent(bool suppressRedraw)
{
  int sheet_width = 0;
  Widget sb;
  XtVaGetValues( GetWidget(), XmNwidth, &sheet_width, spreadsheetNvScrollBar, &sb, NULL);

  // if vertical scroll bar is visible, then knock of that width
  if(sb && XtIsManaged(sb))
  {
    int sb_width = 15;
    XtVaGetValues(sb, XmNwidth, &sb_width, NULL);
    sheet_width -= sb_width;
  }

  int column_widths[1];
  column_widths[0] = sheet_width;
  SetColMinWidths(column_widths, True, 0, INT_MAX, suppressRedraw, True);
}

const char *TypeSelectionSheet::fetchCellText( int ss_row, int ss_col)
{
  CacheCell * cell = m_sheet_adapter->GetCell(ss_row, ss_col);
  if(cell)
  {
    return cell->FetchCellDisplayStr();
  }
  return NULL;
}

void TypeSelectionSheet::fetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
  CacheCell * cell = m_sheet_adapter->GetCell(ss_row, ss_col);
  if(cell)
  {
    const SHStyleData *cellStyle = cell->FetchCellStyle();
    *style = *cellStyle;

    if(IsSelected(ss_row, ss_col))
    {
      style->changeBackground(_parent_dlog->_sel_color);
      style->changeForeground(_global_gcm->get_color(GCM_WHITE));
    }
  }
}

ObjectSelectionSheet::ObjectSelectionSheet( Gcm *gcm, moObjectFinderDialog *parent, const char ** columnHeadings,
                                            Widget spreadsheet, Widget hscrollBar, Widget vscrollBar )
: SelectionSheet(gcm, parent, false, columnHeadings, spreadsheet, hscrollBar, vscrollBar)
{
  SetDimensions(2, 2);
  ChangeEntryCell(0,0);
  SetScrollRow(1); // dont scroll the (fake) header 139715
  DisableResizeDragging(true, false);
}

ObjectSelectionSheet::~ObjectSelectionSheet()
{
}

int ObjectSelectionSheet::GetNumOfObjectRows()
{
  char_list_xt * objecNames = _parent_dlog->GetObjectNames();
  if(objecNames)
  {
    return objecNames->list_length()>0 ? objecNames->list_length() : 0;
  }
  return 0;
}

int ObjectSelectionSheet::GetNumOfDisplayRows()
{
  return GetNumOfObjectRows() + 1 ;
}

void ObjectSelectionSheet::ResizeEvent(bool suppressRedraw)
{
  int sheet_width = 0;
  Widget sb;
  XtVaGetValues( GetWidget(), XmNwidth, &sheet_width, spreadsheetNvScrollBar, &sb, NULL);

  int column_widths[2];
  GetColWidths(column_widths);

  // sbadalya 149918 11-26-2013
  // Make "Name" column increasing instead of "Type" column
  // leave the second column alone
  sheet_width -= column_widths[1];

  // if vertical scroll bar is visible, then knock of that width
  if(sb && XtIsManaged(sb))
  {
    int sb_width = 15;
    XtVaGetValues(sb, XmNwidth, &sb_width, NULL);
    sheet_width -= sb_width;
  }
  // sbadalya 149918 11-26-2013
  column_widths[0] = sheet_width > NAME_COL_MIN_WIDTH ? sheet_width : NAME_COL_MIN_WIDTH;
  SetColMinWidths(column_widths, True, 0, INT_MAX, suppressRedraw,True);
}

// sbadalya 149918 11-26-2013
// Set "Name" and "Type" columns widths
void ObjectSelectionSheet::Reset(const char * seed, bool suppressRedraw)
{
    SelectionSheet::Reset(seed, suppressRedraw);

    int columnWidths[2] = { NAME_COL_MIN_WIDTH, TYPE_COL_MIN_WIDTH };
    SetColMinWidths(columnWidths, True, 0, INT_MAX, suppressRedraw,True);

    ResizeEvent(suppressRedraw);
}

const char *ObjectSelectionSheet::fetchCellText( int ss_row, int ss_col )
{
  CacheCell * cell = m_sheet_adapter->GetCell(ss_row, ss_col);
  if(cell)
  {
    return cell->FetchCellDisplayStr();
  }
  return NULL;
}
void ObjectSelectionSheet::fetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
  CacheCell * cell = m_sheet_adapter->GetCell(ss_row, ss_col);
  if(cell)
  {
    const SHStyleData *cellStyle = cell->FetchCellStyle();
    *style = *cellStyle;

    if(IsSelected(ss_row, ss_col))
    {
      if(IsSelected(ss_row, ss_col))
      {
        style->changeBackground(_parent_dlog->_sel_color);
        style->changeForeground(_global_gcm->get_color(GCM_WHITE));
      }
    }

  }
}
/// clean out the current cache and rebuild it based upon strings held in the parent dlog
void ObjectSelectionSheet::makeCache()
{
  m_sheet_adapter->Zap();

  char_list_xt * objectNames = _parent_dlog->GetObjectNames();
  char_list_xt * objectTypes = _parent_dlog->GetObjectTypes();
  std::vector<bool> privates = _parent_dlog->GetPrivates();

  CacheCell * cell = makeHeadingCell(_column_headings[0]);
  m_sheet_adapter->SetCell(cell, 0,0);

  cell = makeHeadingCell(_column_headings[1]);
  m_sheet_adapter->SetCell(cell, 0,1);

  if(objectNames && objectTypes)
  {
    for(int obj_row = 0; obj_row < objectNames->list_length(); obj_row++)
    {
      const char * typeString = objectTypes->get_entry(obj_row);
      if(typeString && *typeString)
      {
        int icon_index;
        if (std::string(typeString) != "SureTest")
            icon_index = _parent_dlog->GetPixmapIndex(ev_GetType(typeString));
        else
            icon_index = _parent_dlog->GetPixmapIndex(ev_GetType("UTLTestMethod"));

	// 138372 exception -- weve mangled the flownode string somewhat
	if ( strcmp ( typeString, TESTGROUP_NAME ) == 0 )
	   icon_index = _parent_dlog->GetPixmapIndex(EV_TESTGROUP, privates[obj_row]);
	if ( strcmp ( typeString, CTESTGROUP_NAME ) == 0 )
	   icon_index = _parent_dlog->GetPixmapIndex(EV_CTESTGROUP);

        // align the text to make space for an icon
        cell = makeGridCell(objectNames->get_entry(obj_row), icon_index);
        m_sheet_adapter->SetCell(cell, obj_row+1, 0);

        // don't align the text to make space for an icon
        cell = makeGridCell(typeString);
        m_sheet_adapter->SetCell(cell, obj_row+1, 1);
      }
    }
  }

  m_selections.clear();

  int num_rows = GetNumOfDisplayRows();
  if(num_rows)
    m_selections.resize(num_rows, false);

  // the selection is cleared, swat the selected object 138372
  if ( _parent_dlog )
    _parent_dlog-> SetTestGroupName("");
}


// 138372
void ObjectSelectionSheet::SetSelection(int row, bool selectIt, bool suppressRedraw)
{
  if(row < m_selections.size())
  {
    if(!IsMultiSelection())
    {
      clearSelections();
    }
    m_selections[row] = selectIt;

    if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());

    // get the testgroup name ( or potential tg name if a method or function )
    // and drop it in the textfield
    if ( _parent_dlog )
      {
	int realrow = row - 1;
	char_list_xt * objectNames = _parent_dlog->GetObjectNames();
	char_list_xt * objectTypes = _parent_dlog->GetObjectTypes();
	const char *som = NULL;
	const char *typeString = objectTypes->get_entry(realrow);
	if(typeString && *typeString)
	  {
	    // 138372 exception -- weve mangled the flownode string somewhat
	    // no always mangle
#if 0
 	    if ( ( strcmp ( typeString, TESTGROUP_NAME ) == 0 )
		 ||  ( strcmp ( typeString, CTESTGROUP_NAME ) == 0 ) ) // just us the name
	      {
		som = objectNames->get_entry(realrow);
	      }
	    else
#endif
	      // fabricate the next TestGroup name
	      {
		som = getUniqueRName( _parent_dlog->GetCreateType());
	      }
	    _parent_dlog-> SetTestGroupName( som?som:"");
	  }
      }
  }
}


// 138372
void  ObjectSelectionSheet::ToggleSelection(int row, int col, bool suppressRedraw)
{
  if(row < m_selections.size())
  {
    bool currentState = IsSelected(row, col);
    if(!IsMultiSelection())
    {
      clearSelections();
    }
    m_selections[row] = !currentState;
    if (!suppressRedraw) RedrawCells(0, 0, GetNumOfDisplayRows(), GetNumOfDisplayCols());

    // get the testgroup name ( or potential tg name if a method or function )
    // and drop it in the textfield
    if ( _parent_dlog )
      {
	int realrow = row - 1;
	char_list_xt * objectNames = _parent_dlog->GetObjectNames();
	char_list_xt * objectTypes = _parent_dlog->GetObjectTypes();
	const char *som = NULL;
	const char *typeString = objectTypes->get_entry(realrow);
	if(typeString && *typeString)
	  {
	    // 138372 exception -- weve mangled the flownode string somewhat
	    // no, always mangle...
#if 0
	    if ( ( strcmp ( typeString, TESTGROUP_NAME ) == 0 )
		 ||  ( strcmp ( typeString, CTESTGROUP_NAME ) == 0 ) ) // just us the name
	      {
		som = objectNames->get_entry(realrow);
	      }
	    else
#endif
 // fabricate the next TestGroup name
	      {
		som = getUniqueRName(_parent_dlog->GetCreateType());
	      }
	    _parent_dlog->SetTestGroupName( som?som:"");
	  }
      }
  }
}


//138372 returns the text for the current selection in the objects list
const char *moObjectFinderDialog::GetSelectedDefault()
{
  ObjectSelectionSheet *olist = GetObjectList();
  int rows = olist->GetNumOfDisplayRows(); // 154261 - Use display rows to stay in sync with selections. 
  for (int display_row=0; display_row <rows; display_row++ )
    {
      if ( olist->IsSelected( display_row, 0) ) // found the selected row
	{
	  int realrow = display_row - 1;
	  char_list_xt *objectNames = GetObjectNames();
	  char *got = objectNames->get_entry(realrow);
	  return (const char *)got;
	}
    }
  return NULL;
}
