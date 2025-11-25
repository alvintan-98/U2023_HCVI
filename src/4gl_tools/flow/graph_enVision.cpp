////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#define SEMICON_1998 1
#define ICON_WH 48
#define IOFF 9            // was 5
#define RED_COLOR_INDEX 2 // make the default created bin color red.

#include <Xm/Scale.h>
#ifndef EVO_ICON_HXX // NEW! IMPROVED! color pixmap 10-30-90 VG
#endif
#include <SuspendState.hxx>

#include "bfWindow.hxx"
#include "include/pm_cache.hxx"
#include "UtlObjectFinder.h"

#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"
#include "4gl/privacy_wrappers/Wrap_EVO_SubFlow.h"

extern bfWindow* graphicsObj;
extern pm_cache* pmcache; // 7-9-98 evo_icon replacement VG
extern Pixmap    get_icon_for(BaseSymbol*);

#define COSU_AREA 15
#define UIPORT_MAX 370 ////// testtool is limited to 50 output expressions.
#define INPORT_MARKER 7777
#define FREE_MARKER -1

static int startConnectorX, startConnectorY;
static int currentConnectorX, currentConnectorY;
static int noXScroll, noYScroll;

#ifdef SEMICON_1998
extern char_list *test_semicon, *icon_semicon; // list of test, icon (ph) names
#endif


ShapeType getFlownodeShapeType(EVO_FlowNode* flownode, int&, int&);

static struct move_list
{
    EVO_FlowNode*     fn;
    Boolean           moved;
    struct move_list* next;
} *MoveList = NULL, *MoveLast = NULL;

int                     degree_sort(const void* n1, const void* n2);
void                    do_port_menu(Widget, XtPointer client_data, XtPointer); // 7-11-96  VG
extern double_resource* ScaleSize;
extern int_resource*    ViewState; // 3-2-95 VG

static struct port_degrees_cache
{
    char                       name[128];
    int                        numpts;
    double*                    degrees;
    struct port_degrees_cache* next;
}* PortDegreesCache;


static int             seedx, seedy;             // starting location
static int             originx, originy;         // starting location
static int             magx, magy;               // starting location
static int             in_action        = False; // should we be scrolling
int                    cosu_vector      = -1;    // direction to move, based on rectangloid starting locus
Widget                 finder_pinstates = NULL;
utlObjectFinderDialog* finder_levels    = nullptr;
utlObjectFinderDialog* finder_funccall  = nullptr;
int                    text_toggles[ITXT_LAST];  // 2-21-95 VG
int                    inserting_object = False; // 3-25-95 VG
// BB double port_degrees[UIPORT_MAX];  // 3-5-95 VG
double         port_map[UIPORT_MAX]; // 4-20-95 VG
static bfNode* well_known_flownode = NULL;
static Widget  horz_sb, vert_sb;
static Boolean outsideWindow = False;

extern int            blink_rate;   // semicon95
extern int            TypeAutoLink; // Type of automatic Link
extern Gcm*           gcm;
extern EV_Comm*       bin_comm;
extern evm_multimenu* menu_control;
extern ev_SiteNumber  siteNumber; // 2-22-95 VG
extern int_resource*  NumOfPorts;
extern int            first_expose;
extern Boolean        loox_blink_enabled;
extern int            HadToLoad;

Boolean      load_subflow_complete = FALSE;
int          get_selected_entry_point(); // 1-4-94 VG
void         map_subflow_list(EVO_Flow* flow);
EVO_Flow*    obtain_flow(); // get or create the current flow
EVO_SubFlow* get_selected_subflow();
EVO_Flow*    get_selected_flow(); // 1-11-95 VG

// in loox_utility.cxx
char*    exec_obj_to_name(BaseSymbol* object);
char*    loox_user_class_to_name(int user_class);
int      evConnectFlownodes(int from_state, int port_number, int to_state); //  1-11-95 VG
bfLabel* createBackgroundLabel(int xx, int yy, char* text_string, int fg_pixel, int bg_pixel, int dtype, int font_index, int sm_key);
void     reset_line_color(Boolean);
bfNode*  unpackFlowNode(EVO_FlowNode* flownode);
void     reset_tool_cursor();                                                    // 1-27-95 VG
void     watch_cursor();                                                         // 1-27-95 VG
void     put_object_cursor();                                                    // 1-27-95 VG
void     link_cursor();                                                          // 1-27-95 VG
void     simp_multitrace_subflow(bool updateIcon = false);                       // 1-28-95 VG 3/96 BB
void     evDisconnectFlownode(int from_state, int port_number);                  // 1-28-95 VG
ev_type  getFlowNodeExecType(EVO_FlowNode* flownode);                            // 1-28-95 VG
void     manage_alignDialog();                                                   // 1-30-95 VG
void     reattach_arc_texts(Boolean);                                            // 2-7-95 VG
void     manage_exitexpr();                                                      // 2-10-95 VG
void     manage_nodecal();                                                       // 2-10-95 VG
void     backup_subflow();                                                       // 2-7-95 VG
void     apply_flownode_text_changes();                                          // 1-23-95 VG
void     user_create_background(int atx, int aty);                               // 2-22-95 VG
void     manage_portNumberBox();                                                 // 2-22-95 VG
int      get_selected_suspend_index();                                           //  3-21-95 VG
void     put_suspend_levels(Widget, XtPointer, XmSelectionBoxCallbackStruct*);   // 3-21-95 VG
void     put_suspend_pinstate(Widget, XtPointer, XmSelectionBoxCallbackStruct*); // 3-21-95 VG
// void put_suspend_microflow ( Widget, XtPointer,  XmSelectionBoxCallbackStruct * );   // 3-21-95 VG
void  put_suspend_functioncall(Widget, XtPointer, XmSelectionBoxCallbackStruct*); // 3-21-95 VG
void  map_suspend_list(EVO_SuspendState* sstate);
char* xevent_to_str(int event_type);           // 4-4-95 VG
void  manage_actionexpr();                     // 2-10-95 VG
void  change_start_node_colors(int new_state); // fixes old color, sets new color 7-21-95 VG
void  AlertStatus(char* string);               // 86643 5/12/2004 VG


// "fix" dialog box fn context when there are
// multiple or no selection...
static bfNode* fn_ecom = NULL; // map_ecomment
static bfNode* fn_exex = NULL; // map_exit_expression
static bfNode* fn_cats = NULL; // manage_catsel
static bfNode* fn_ncal = NULL; // nodeCalibrationBox
static bfNode* fn_maji = NULL; // MajorIdDlog
static bfNode* fn_cals = NULL; // calSelectionDialog

// clear all cached bfNode pointers when subflow changes
void clear_view_bfns() // clear all the watched fns
{
    fn_ecom = NULL;
    fn_exex = NULL;
    fn_cats = NULL;
    fn_ncal = NULL;
    fn_maji = NULL;
    fn_cals = NULL;
}

// set bfNode pointer cache to make dialog box update be more efficient
void set_view_bfn(int which, bfNode* fn)
{
    switch (which)
    {
    case FT_ECOM: fn_ecom = fn; break;
    case FT_EXEX: fn_exex = fn; break;
    case FT_CATS: fn_cats = fn; break;
    case FT_NCAL: fn_ncal = fn; break;
    case FT_MAJI: fn_maji = fn; break;
    case FT_CALS: fn_cals = fn; break;
    default: break;
    }
}

// get bfNode pointer cache to make dialog box update be more efficient
bfNode* get_view_bfn(int which)
{
    switch (which)
    {
    case FT_ECOM: return fn_ecom; break;
    case FT_EXEX: return fn_exex; break;
    case FT_CATS: return fn_cats; break;
    case FT_NCAL: return fn_ncal; break;
    case FT_MAJI: return fn_maji; break;
    case FT_CALS: return fn_cals; break;
    default: return NULL;
    }
    return NULL;
}


void reset_known_flownode() // caching mechanism 6-9-95 VG
{
    TR_DEBUG0(FLOW_TOOL, BIT_9, 0, "reset_known_flownode()");
    well_known_flownode = NULL;

    // 10-03-2012 144665 MEM clear out our copy of the selected flownode name
    if (g_selected_flowname)
    {
        delete[] g_selected_flowname;
        g_selected_flowname = NULL;
    }

    if (ViewState->GetValue() == 0) // FT_VIEW_GRAPHICS //LTXsj20368 6-11-98 VG
        XmTextSetString(commandText, NULL);
}

void set_known_flownode(bfNode* known_fn) // caching mechanism 6-9-95 VG
{
    TR_DEBUG1(FLOW_TOOL, BIT_9, 0, "set_known_flownode (0x%X)", known_fn);
    well_known_flownode = known_fn;
    if (ViewState->GetValue() == 0) // FT_VIEW_GRAPHICS )  //LTXsj20368 6-11-98 VG
    {
        // find the exec-object, send it's name to the command line as per Ellen's request
        SharedMemory::lock shmLock;
        EVO_FlowNode*      fn = known_fn->flownode();

        // 10-03-2012 144665 MEM Part of the save of the name of the selected flownode so we can tell if this
        // is the object that was deleted or not.
        if (g_selected_flowname)
        {
            delete[] g_selected_flowname;
            g_selected_flowname = NULL;
        }
        const char* tmp_flowname = NULL; // 10-03-2012 144665 MEM pointer to the name
        if (fn && fn->GetExecuteObj())
        {
            if (EVT_OBJ_IS_TEST(fn->GetExecuteObj()))
            {
                tmp_flowname = EV_NS(fn->GetDisplayName()); // 139715
            }
            else
            {
                tmp_flowname = EV_NS(fn->GetExecuteObjName());
            }
        }
        XmTextSetString(commandText, (char*)EV_NS(tmp_flowname));

        // 10-03-2012 144665 MEM The actual save of the name of the selected flownode so we can tell if this
        // is the object that was deleted or not.
        if (tmp_flowname && *tmp_flowname)
        {
            int name_len        = strlen(tmp_flowname);
            g_selected_flowname = new char[name_len + 1];
            memset(g_selected_flowname, 0, name_len + 1);
            strcpy(g_selected_flowname, tmp_flowname);
        }
    }
}

bfNode* get_known_flownode() // caching mechanism 6-9-95 VG
{
    TR_DEBUG1(FLOW_TOOL, BIT_9, 0, "get_known_flownode() = 0x%X", well_known_flownode);
    return (well_known_flownode);
}


void cancel_object_selection() // 1-27-95 VG
{
    TR_DEBUG0(FLOW_TOOL, BIT_9, 0, "cancel_object_selection()");
    XmTextSetString(iconNameText, NULL);
    reset_tool_cursor();
    inserting_object = False; // 3-25-95 VG
}


bfNode* attempt_object_paste(char* text, int at_x, int at_y) // 1-26-95 VG
{
    // check to see whats in the selection area ( iconNameText )
    // see if we should clone if an existing test object
    // and should it stay selected ?? (keepselectionToggleButton)
    TR_DEBUG3(FLOW_TOOL, BIT_9, 0, "attempt_object_paste( '%s', %d, %d)",
              text ? text : "NULL", at_x, at_y);
    bfNode* node = NULL;
    // char *text = XmTextGetString( iconNameText );   // what did we get ???

    if (text == NULL)
        return NULL;
    if (strcmp(text, "") == 0)
    {
        return NULL;
    }

    SharedMemory::lock shmLock; // get semaphore
    EVO_SubFlow*       subflow = get_selected_subflow();
    EVO_Test*          obj     = NULL;
    EVO_FlowNode*      fn      = NULL;
    int                num = 0, i = 0, epn = 0;

    if (subflow == NULL) // no subflow, we gotta create on, do we create a flow too ? 3-28-95 VG
    {
        TR_DEBUG0(FLOW_TOOL, BIT_9, 0, "attempt_object_paste() subflow is null, make a new one.");
        if (get_selected_flow() == NULL) // create flow, make this sub for OnStart
        {
            EVO_Flow* flow = new (BASE_SHMINFO) EVO_Flow();
            subflow        = establish_subflow(NULL);
            flow->PutEntryPoint(subflow, EVOF_ON_START);
            flow_holder->object_change_tool_own((BaseSymbol*)flow);
        }
        else // just create a tool own subflow
        {
            subflow = establish_subflow(NULL);
            subflow_holder->object_change_tool_own((BaseSymbol*)subflow);
            UpdateVerifyBinDisplay();
        }
    }

    if (strcmp(get_fn_dictionary(EMPTY_BACKGROUND), text) == 0)
    {
        TR_DEBUG0(FLOW_TOOL, BIT_9, 0, "attempt_object_paste() making a text");
        user_create_background(at_x, at_y); // 2-22-95 VG
        if (XmToggleButtonGetState(keepselectionToggleButton) == False)
            cancel_object_selection();
        return NULL;
    }
    else if (strcmp(get_fn_dictionary(EMPTY_FLOWNODE), text) == 0)
    {
        TR_DEBUG0(FLOW_TOOL, BIT_9, 0, "attempt_object_paste() making an empty fn");
        if (subflow)
        {
            EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
            EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
            XFlush(gcm->get_display());            // now flush that message out quickly

            fn = new (BASE_SHMINFO) EVO_FlowNode();           // create fn
            fn->UpdateName();                                 // SPR146483 01-17-2013 MEM We need to tell it to get its automatic name
            fn->Move(UNSCALED_INT(at_x), UNSCALED_INT(at_y)); // update SM
            for (epn = 0; epn < NumOfPorts->GetValue(); epn++)
            {
                fn->ObtainExitPort(epn);
            }
            subflow->PutFlowNode(fn);  // tell the subflow
            node = unpackFlowNode(fn); // create it in ui land
            node->updateText(&text_toggles[0]);

            XFlush(gcm->get_display());                             // now flush that message out quickly
            EV_CURTP->SetDoNotify(TRUE);                            // MEM 146032 02-25-2013 So no other messages are sent
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST); // MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                    // Note that we're sort of hacking this but, we don't want the flow tool
                                                                    // to do any further processing when this message is recieved
        }
        if (XmToggleButtonGetState(keepselectionToggleButton) == False)
            cancel_object_selection();
        return node;
    }
    else if ((strcmp(get_fn_dictionary(EMPTY_TEST), text) == 0)
             || (strcmp(get_fn_dictionary(EMPTY_CXX_TEST), text) == 0)
             || (strcmp(get_fn_dictionary(EMPTY_U_TEST), text) == 0)
             || (strcmp(get_fn_dictionary(EMPTY_CC_TEST), text) == 0))

    {
        TR_DEBUG0(FLOW_TOOL, BIT_9, 0, "attempt_object_paste() making an empty test");
        if (subflow)
        {
            fn = new (BASE_SHMINFO) EVO_FlowNode(); // create fn
            if (strcmp(get_fn_dictionary(EMPTY_CC_TEST), text) == 0)
                obj = new (BASE_SHMINFO) EVO_CTest(); // create empty concurrent test
            else if (strcmp((char*)get_fn_dictionary(EMPTY_U_TEST), text) == 0)
                obj = new (BASE_SHMINFO) UTL_UTest(); // create empty unison test
            else
                obj = new (BASE_SHMINFO) EVO_ETest(); // create empty test
            fn->PutExecuteObj(obj);                   // assign test to fn
            num = obj->GetNumOfPortExprs();
            if (num == 0)
                num = 1;
            for (i = 0; i < num; i++)
                fn->ObtainExitPort(i);                        // put on the ports 1-28-95 VG
            fn->Move(UNSCALED_INT(at_x), UNSCALED_INT(at_y)); // update SM
            subflow->PutFlowNode(fn);                         // tell the subflow
            node = unpackFlowNode(fn);                        // create it in ui land
            node->updateText(&text_toggles[0]);
            node->paint();
        }
        if (XmToggleButtonGetState(keepselectionToggleButton) == False)
            cancel_object_selection();
        return node;
    }
    else if (strcmp(get_fn_dictionary(EMPTY_SUBFLOW), text) == 0) // found a keyword, handle it
    {
        TR_DEBUG0(FLOW_TOOL, BIT_9, 0, "attempt_object_paste() making an empty sf");
        if (subflow)
        {
            fn = new (BASE_SHMINFO) EVO_FlowNode(); // create fn
            fn->UpdateName();                       // SPR146483 01-17-2013 MEM We need to tell it to get its automatic name
                                                    // at the time of this SPR, nothing in the FlowTool calls this.
                                                    // The EMPTY_SUBFLOW stuff in bfWindow is greyed out

            fn->Move(UNSCALED_INT(at_x), UNSCALED_INT(at_y)); // update SM
            subflow->PutFlowNode(fn);                         // tell the subflow
            node = unpackFlowNode(fn);                        // create it in ui land
            node->updateText(&text_toggles[0]);
        }
        if (XmToggleButtonGetState(keepselectionToggleButton) == False)
            cancel_object_selection();
        return node;
    }
    else if (strcmp(get_fn_dictionary(EMPTY_BIN), text) == 0) // found a keyword, handle it
    {
        TR_DEBUG0(FLOW_TOOL, BIT_9, 0, "attempt_object_paste() making an empty bin");
        if (subflow)
        {
            fn          = new (BASE_SHMINFO) EVO_FlowNode(); // create fn
            EVO_Bin* bo = new (BASE_SHMINFO) EVO_Bin();      // create empty bin
            if (bo)                                          // 131274 point 2, make default color red (index 2)
                bo->PutXColorMapIndex(RED_COLOR_INDEX);
            fn->PutExecuteObj(bo);                            // assign bin to fn
            fn->Move(UNSCALED_INT(at_x), UNSCALED_INT(at_y)); // update SM
            subflow->PutFlowNode(fn);                         // tell the subflow
            node = unpackFlowNode(fn);                        // create it in ui land
            node->updateText(&text_toggles[0]);
            if (bin_comm) // tell the bintool, if up, to sync up
                if (bin_comm->get_child_wid() > 0)
                    bin_comm->notify_child(EV_BIN, EV_INTERTOOL, EV_GLOBAL_REFRESH); // sync up spreadsheet 4-18-95 VG
        }
        if (XmToggleButtonGetState(keepselectionToggleButton) == False)
            cancel_object_selection();
        return node;
    }

    if (subflow)
    {
        fn = new (BASE_SHMINFO) EVO_FlowNode();

        switch (paletteFlavorForm->GetType())
        {
        case FlavorFinder::OBJECTS:
            if (envisionSessionType == UNISON_SESSION_TYPE)
            {
                obj = (EVO_Test*)TR_FindSymbol(text, EV_UTEST);
            }
            else
            {
                obj = (EVO_Test*)TR_FindSymbol(text, EV_ETEST);
                if (obj == NULL)
                    obj = (EVO_CTest*)TR_FindSymbol(text, EV_CTEST);
            }
            if (obj && XmToggleButtonGetState(useclonedtestToggleButton))
                obj = obj->Clone();
            break;

        default:
            obj = new (BASE_SHMINFO) EVO_ETest();
            if (obj)
            {
                EVO_ETest*  et_obj = (EVO_ETest*)obj;
                EVET_Block* et_blk = et_obj->AppendBlock();
                if (et_blk)
                    et_blk->PutMid(text);
            }
            break;
        }

        if (obj)
        {
            num = obj->GetNumOfPortExprs();
            for (i = 0; i < num; i++)
                fn->ObtainExitPort(i); // put on the ports 1-28-95 VG
            fn->PutExecuteObj(obj);
        }
        else // test name not found - create an empty w/1 port !
        {
            fn->ObtainExitPort(0); // put on the ports 1-28-95 VG
            fn->UpdateName();      // SPR146483 01-17-2013 MEM We need to tell it to get its automatic name
        }

        fn->Move(UNSCALED_INT(at_x), UNSCALED_INT(at_y));
        subflow->PutFlowNode(fn);
        bfNode* node_inner = unpackFlowNode(fn);
        node_inner->updateText(&text_toggles[0]); // looks at stats and fills in the dotted lines
        node_inner->paint();                      // 8-21-97 VG
    }

    if (XmToggleButtonGetState(keepselectionToggleButton) == False) // stop doing it 1-27-95 VG
    {
        cancel_object_selection();
    }

    return node;
}

void cancel_lib_selection(Widget, XtPointer, XEvent* event) // 1-27-95 VG
{
    switch (event->type)
    {
    case ButtonPress:
        if (event->xbutton.button == 3)
        {
            cancel_object_selection();
        }
    }
}


int evConnectFlownodes(int from_state, int port_number, int to_state) //  1-11-95 VG
{
    SharedMemory::lock shmLock;
    TR_DEBUG3(FLOW_TOOL, BIT_9, 0, "evConnectFlownodes ( %d, %d, %d )", from_state, port_number, to_state);
    EVO_SubFlow* sub = get_selected_subflow();
    if (sub)
    {
        EVO_FlowNode* flonode = sub->GetFlowNode(from_state);
        if (flonode && to_state > -1)
            flonode->PutNode(port_number, to_state);
        if (flonode->GetNextStateByPort(port_number) == to_state)
            return True;
        else
            return False;
    }
    return False;
}

void evDisconnectFlownode(int from_state, int port_number) // 1-28-95 VG
{
    SharedMemory::lock shmLock;
    TR_DEBUG2(FLOW_TOOL, BIT_9, 0, "evDisconnectFlownodes ( %d, %d )", from_state, port_number);
    EVO_SubFlow* sub = get_selected_subflow();
    if (sub && from_state > -1)
    {
        EVO_FlowNode*       flonode  = sub->GetFlowNode(from_state);
        EVO_SharedFlowNode* sflonode = flonode->GetSharedFlowNode();
        if (flonode && port_number > -1)
        {
            // SPR LTXun14325 [dls] Keep Exit Port UIF location
            if (sflonode->GetExitPortMap(port_number) != NULL) // if someone zapped it -BB 1/26/98
            {
                ev_InstanceExitPort* oldPort     = flonode->ObtainExitPort(port_number);
                int                  keepUIFPort = oldPort->GetUIFPort();
                flonode->CutNode(port_number);
                ev_InstanceExitPort* newPort = flonode->ObtainExitPort(port_number); // cut un-attaches THEN removes the exit port 1-30-95 VG
                newPort->PutUIFPort(keepUIFPort);
                // end SPR LTXun14325 [dls]
            }
        }
    }
}


void suspend_menu_action(Widget, XtPointer client_data, XtPointer) // 3-16-95 VG
{
    std::intptr_t dataCast = reinterpret_cast<std::intptr_t>(client_data);
    TR_DEBUG1(FLOW_TOOL, BIT_9, 0, "suspend_menu_action ( %d )", dataCast);
    switch (dataCast)
    {
    case 0: // levels...
        if (!finder_levels)
            finder_levels = utlCreateObjectFinder(mainWindow, gcm);
        finder_levels->ShowFinder(EV_LEVELS, (XtCallbackProc)put_suspend_levels);
        break;
    case 1: // method...
        finder_pinstates = enVision_object_list(finder_pinstates, mainWindow, EV_PIN_STATE,
                                                (XtCallbackProc)put_suspend_pinstate, NULL, "PinState_enVisionObjectDialog"); // 88916
        break;
    case 2: // was subflow...(microflow) now function call
            //              finder_uflows = enVision_object_list ( finder_uflows, mainWindow, EV_MICRO_FLOW,
            //                    (XtCallbackProc)put_suspend_microflow, NULL, "UFlow_enVisionObjectDialog" );//88916
        if (!finder_funccall)
            finder_funccall = utlCreateObjectFinder(mainWindow, gcm);
        finder_funccall->ShowFinder(EV_FUNCTION_CALL, (XtCallbackProc)put_suspend_functioncall);
        break;
    case 3: // clear
    {
        int at_indy = get_selected_suspend_index(); //  3-21-95 VG
        if (at_indy > -1)                           // something was selected, clear it.
        {
            bfNode* bn = get_known_flownode(); // change context...
            if (bn)
            {                                           // prevent a crash
                EVO_FlowNode*      fn = bn->flownode(); // change context...
                SharedMemory::lock shmLock;             // get semaphore
                if (fn)
                {
                    EVO_SuspendState* suspended = (EVO_SuspendState*)fn->GetSuspendObj();
                    if (suspended)
                    {
                        if (suspended->GetSetupObj(at_indy)) // 4-6-95 VG
                        {
                            suspended->RemoveSetupObj(at_indy); // 3-26-95 VG
                            suspended->SqueezeSuspendObjs(at_indy);
                        }
                        map_suspend_list(suspended);
                    }
                }
            }
        }
    }

    break;
    default:
        break;
    }
}


void pan_to(int xposition, int yposition) // general purpose pan function  2-16-95 VG
{
    int    v1 = 0, v2 = 0, s1 = 0, s2 = 0, i1 = 0, i2 = 0, p1 = 0, p2 = 0;
    int    low = 0, hi = 0;
    Widget horz_sb_local, vert_sb_local;
    XtVaGetValues(mainGraphicsWindow, XmNhorizontalScrollBar, &horz_sb_local, XmNverticalScrollBar, &vert_sb_local, NULL);
    XmScrollBarGetValues(horz_sb_local, &v1, &s1, &i1, &p1);
    XmScrollBarGetValues(vert_sb_local, &v2, &s2, &i2, &p2);
    v1 = xposition;
    v2 = yposition;
    XtVaGetValues(horz_sb_local, XmNminimum, &low, XmNmaximum, &hi, NULL);
    if (v1 < low)
        v1 = low;
    if (v1 >= hi - s1)
        v1 = hi - s1;
    XtVaGetValues(vert_sb_local, XmNminimum, &low, XmNmaximum, &hi, NULL);
    if (v2 < low)
        v2 = low;
    if (v2 >= hi - s2)
        v2 = hi - s2;
    XmScrollBarSetValues(horz_sb_local, v1, s1, i1, p1, True);
    XmScrollBarSetValues(vert_sb_local, v2, s2, i2, p2, True);
}


void user_create_background(int atx, int aty)
{
    SharedMemory::lock shmLock;
    int                i = 0, sm_key = -1;

    EVO_SubFlow* flowhead = get_selected_subflow();
    if (flowhead)
    {
        sm_key = flowhead->AllocBack();
        if (sm_key >= 0)
        {
            char buff[80];
            sprintf(buff, "%s%d", EV_NS(get_fn_dictionary(0)), sm_key);
            TR_DEBUG2(FLOW_TOOL, BIT_9, 0, " user_create_background  ( %d,%d )", atx, aty);
            int zoomIndex = graphicsObj->currentScale() + BACK_TEXT_FONT;
            if (zoomIndex < 0)
                zoomIndex = 0;
            else if (zoomIndex > MAX_SCALE_VALUES)
                zoomIndex = MAX_SCALE_VALUES;
            for (i = 0; i < 16; i++)
                flowhead->PutBackInt(sm_key, i, 0); // clear it out
            flowhead->PutBackInt(sm_key, BGO_X, UNSCALED_INT(atx));
            flowhead->PutBackInt(sm_key, BGO_Y, UNSCALED_INT(aty));
            flowhead->PutBackInt(sm_key, BGO_FG, FT_TXT_COLOR_0);
            flowhead->PutBackInt(sm_key, BGO_BG, GCM_WHITE);
            flowhead->PutBackInt(sm_key, BGO_FONT, zoomIndex);
            flowhead->PutBackInt(sm_key, BGO_I12, 1);
            flowhead->PutBackStr(sm_key, buff);
            createBackgroundLabel(atx, aty, buff, FT_TXT_COLOR_0, GCM_WHITE, 1, zoomIndex, sm_key);
        }
    }
}

extern bool isPrivate(BaseSymbol*);
const char* getSubflowIcon(EVO_FlowNode* flownode)
{
    auto exeObj = flownode->GetExecuteObj();
    if (exeObj != nullptr)
        return (isPrivate(flownode->GetExecuteObj()) ? "subflow_locked.xpm" : "subflow.pm");

    return (isPrivate(flownode) ? "subflow_locked.xpm" : "subflow.pm");
}

bfNode* unpackFlowNode(EVO_FlowNode* flownode)
{
    TR_DEBUG1(FLOW_TOOL, BIT_14, 0, "unpackFlowNode (0x%X )", reinterpret_cast<std::intptr_t>(flownode));
    XPoint xp = XPoint(), pp = XPoint();
    int    is_start_state = False;
    int    handle_count   = 0;
    if (flownode != NULL) // fix assert code
    {
        int children = flownode->NumOfChildren(); // find out the max output port number

        // EV_ASSERT0 ( flownode, "flownode = NULL" );

        pp.x = xp.x = SCALED_INT(flownode->GetX());
        pp.y = xp.y = SCALED_INT(flownode->GetY());

        //-----------------
        //-----------------
        // create a flow node

        // figure out what canvas we are displaying
        auto canvas = graphicsObj->canvas();

        NodeData nodeData;
        nodeData.x = pp.x;
        nodeData.y = pp.y;
        // figure out initial width and height based on number of children and type
        nodeData.shape = getFlownodeShapeType(flownode, nodeData.width, nodeData.height);


        EVO_SubFlow* subflow = flownode->GetSubFlowParent(); //  145097 MEM stops crashing

        if (getFlowNodeExecType(flownode) == EV_BIN)
        {
            EVO_Bin* binn = (EVO_Bin*)flownode->GetExecuteObj();
            if (binn)
                nodeData.color = gcm->get_color(FT_BIN_COLOR_0 + binn->GetXColorMapIndex());
            else
                nodeData.color = gcm->get_color(FT_BIN_COLOR_0);
        }
        //  145097 MEM stops crashing - check that subflow isn't NULL
        else if (subflow && flownode->GetState() == subflow->GetStartState())
        {
            nodeData.color = gcm->get_color(ICON_SELECT_COLOR);
            is_start_state = True;
        }
        else
            nodeData.color = gcm->get_color(ICON_BACKGROUND_COLOR);


        bfNode* node = new bfNode(flownode, *canvas, nodeData);

        //---------- set the icon ----------------
        // enVison->get_pwidth() may return 0 if the icon is not
        // completely constructed by operatorTool
#ifdef SEMICON_1998

        int         listdo = 0, listlen = 0, iconW_2 = 24;
        EVO_Test*   test       = NULL;
        const char* tname      = NULL;
        char*       photo_name = NULL;

        if (EVT_IS_TEST(getFlowNodeExecType(flownode)))
        {
            test  = (EVO_Test*)flownode->GetExecuteObj();
            tname = test->GetDisplayName();
            if (tname && test_semicon) // do the semicon scramble
            {
                listlen = test_semicon->list_length();
                while (listdo < listlen) // find test-icon match string
                {
                    if (strcmp(EV_NS(test_semicon->get_entry(listdo)), tname) == 0)
                    {
                        if (icon_semicon->get_entry(listdo))
                            photo_name = icon_semicon->get_entry(listdo); // install new icon instead of TM
                        break;
                    }
                    listdo++;
                }
            }

            Pixmap pm = photo_name ? ft_find_icon(photo_name) : get_icon_for(test);
            if (pm != None)
            {
                if ((iconW_2 = ICON_WH / 2) == 0)
                    iconW_2 = 24;
                node->setIcon(pm, 1.0,
                              (graphicsObj->canvas()->currentScale() > .9 ? nodeData.width / 2 - iconW_2 : 5), 5);
            }
        }
        else if (getFlowNodeExecType(flownode) == EV_SUBFLOW)
        {
            Pixmap po = ft_find_icon(getSubflowIcon(flownode));
            if ((iconW_2 = ICON_WH / 2) == 0)
                iconW_2 = 24;
            node->setIcon(po, 1.0,
                          (graphicsObj->canvas()->currentScale() > .5 ? nodeData.width / 2 - iconW_2 : IOFF), IOFF);
            if (!is_start_state)
                node->setBackground(gcm->get_color(FT_SUBFLOW_BACKGROUND));
        }

#else
        int iconW_2 = 24;
        if (EVT_IS_TEST(getFlowNodeExecType(flownode)))
        {
            Pixmap enVicon = get_icon_for(flownode->GetExecuteObj());
            if ((iconW_2 = ICON_WH / 2) == 0)
                iconW_2 = 24;
            node->setIcon(enVicon, 1.0,
                          (graphicsObj->canvas()->currentScale() > .9 ? nodeData.width / 2 - iconW_2 : 5), 5);
        }
        else if (getFlowNodeExecType(flownode) == EV_SUBFLOW)
        {
            Pixmap xx = ft_find_icon("subflow.pm");
            if ((iconW_2 = ICON_WH / 2) == 0)
                iconW_2 = 24;
            node->setIcon(xx, 1.0,
                          (graphicsObj->canvas()->currentScale() > .5 ? nodeData.width / 2 - iconW_2 : 5), 5);
            if (!is_start_state)
                node->setBackground(gcm->get_color(FT_SUBFLOW_BACKGROUND));
        }
#endif

        //----------------


        //-------------- input port --------------

        PortData inPortData;
        inPortData.angle             = flownode->GetUIF(); /// get input port location encoded on flownode.
        inPortData.shape             = FilledDiamond3D;
        inPortData.color             = gcm->get_color(INPORT_COLOR);
        inPortData.width             = SCALED_INT(PORT_WIDTH);
        inPortData.height            = SCALED_INT(PORT_HEIGHT);
        inPortData.borderColor       = gcm->get_color(INPORT_COLOR);
        inPortData.borderWidth       = 0;
        inPortData.maxConnections    = -1;
        inPortData.label.labelString = NULL;

        if (inPortData.angle == -1)
            inPortData.angle = 0;

        node->addPort(Input, 0, inPortData);


        //------------ output ports -----------------
        // font_resource *fnx = NULL;
        // fnx = gcm->get_font_resource( PORT_TEXT_FONT );    // new access methods
        font_resource* fnx = gcm->get_font_resource(graphicsObj->zoomFontIndex(PORT_TEXT_FONT));

        PortData outPortData;
        outPortData.shape          = FilledCircle3D;
        outPortData.color          = gcm->get_color(PORT_COLOR); // what about pass / fail ???
        outPortData.maxConnections = 1;
        outPortData.width          = SCALED_INT(PORT_WIDTH);
        outPortData.height         = SCALED_INT(PORT_HEIGHT);
        outPortData.borderWidth    = 0;
        outPortData.borderColor    = gcm->get_color(PORT_COLOR);
        LabelData labelData;
        memset(&labelData, 0, sizeof(labelData));
        labelData.x               = 0;
        labelData.y               = 0;
        labelData.maxLabelWidth   = -1;
        labelData.backgroundPixel = gcm->get_color(PORT_COLOR);
        labelData.foregroundPixel = gcm->get_color(PORT_TEXT_COLOR);
        labelData.fontP           = fnx->GetFont();
        labelData.labelString     = new char[5];
        memset(labelData.labelString, 0, sizeof(char[5]));
        labelData.userData    = False;
        labelData.imageString = False;
        labelData.zoomIndex   = graphicsObj->zoomFontIndex(PORT_TEXT_FONT);
        outPortData.label     = labelData;

        // here we need to do something more elaborate to figure
        // out how many ports to make.  children is not going to
        // be reliable, it just is the largest port number.
        if (getFlowNodeExecType(flownode) == EV_SUBFLOW)
        {
            // iterate output ports and match up with reality.
            BaseSymbol*  obj     = flownode->GetExecuteObj();
            EVO_SubFlow* subflow = (EVO_SubFlow*)obj;
            if (subflow)
            {
                SharedMemory::lock shmLock; // get semaphore
                if (subflow->GetType() == EV_SUBFLOW)
                {
                    EVO_FlowNode*            holder_fn = NULL;
                    const EVO_FlowNodeArray* fred      = subflow->GetFlowNodeArray();
                    int                      num       = (fred ? fred->GetSize() : 0);

                    for (int fn_state = 0; fn_state < num; fn_state++)
                    {
                        if (holder_fn = subflow->GetFlowNode(fn_state))
                        {
                            int port_num = holder_fn->GetPortNumber();
                            if (port_num >= 0)
                            {
                                outPortData.angle = flownode->GetPortUIF(port_num);
                                if (outPortData.angle == -1)
                                    outPortData.angle = 160 + (fn_state * 20);

                                snprintf(labelData.labelString, 5, "%d", port_num); // label it

                                node->addPort(Output, port_num, outPortData);
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (handle_count = 0; handle_count < children; handle_count++)
            {
                outPortData.angle = flownode->GetPortUIF(handle_count);
                if (outPortData.angle == -1)
                    outPortData.angle = 160 + (handle_count * 20);

                snprintf(labelData.labelString, 5, "%d", handle_count); // label it

                node->addPort(Output, handle_count, outPortData);
            }
        }

        node->updateText(&text_toggles[0]);
        delete[] labelData.labelString; // 104427 10-18-2005 MEM

        TR_DEBUG1(FLOW_TOOL, BIT_11, 0, "unpackFlowNode(%s) exit. ", flownode->GetFullName());
        return node;
    }

    return NULL;
}


void collect_text_selection_state() // 2-21-95 VG
{
    TR_DEBUG0(FLOW_TOOL, BIT_9, 0, "collect_text_selection_state()()");
    text_toggles[ITXT_SYNC]      = XmToggleButtonGetState(iconTextSyncButton);
    text_toggles[ITXT_ALIGNMENT] = XmToggleButtonGetState(iconTextAlignButton);
    text_toggles[ITXT_PNUM]      = XmToggleButtonGetState(iconTextPNumberButton);
    text_toggles[ITXT_START]     = XmToggleButtonGetState(iconTextStartButton);
    text_toggles[ITXT_EXITE]     = XmToggleButtonGetState(iconTextExitExprButton);
    text_toggles[ITXT_TGNAME]    = XmToggleButtonGetState(iconTextGroupNameToggleButton);
    //  text_toggles[ITXT_TNAME]   = XmToggleButtonGetState( iconTextTestNameToggleButton );
    text_toggles[ITXT_MNAME] = XmToggleButtonGetState(iconTextMethodToggleButton);
    text_toggles[ITXT_TIME]  = XmToggleButtonGetState(iconTextTimeToggleButton);
    text_toggles[ITXT_CTIME] = XmToggleButtonGetState(iconTextCumulativeToggleButton);
    text_toggles[ITXT_TIDE]  = XmToggleButtonGetState(iconTextTestIDExprToggleButton);
    text_toggles[ITXT_TIDV]  = XmToggleButtonGetState(iconTextTestIDValueToggleButton);
    text_toggles[ITXT_EXITV] = XmToggleButtonGetState(iconTextFnPortExprToggleButton);
    text_toggles[ITXT_BNAME] = XmToggleButtonGetState(binTextSoftwareNameToggleButton);
    text_toggles[ITXT_HBIN]  = XmToggleButtonGetState(binTextHardwareNumberToggleButton);
    text_toggles[ITXT_COUNT] = XmToggleButtonGetState(binTextCountToggleButton);
    text_toggles[ITXT_IPORT] = XmToggleButtonGetState(showiconportToggleButton);
    // SPR152088 11.03.2014 Lidia Remove Count and Cumulative ToggleButton
    text_toggles[ITXT_ATIME]   = XmToggleButtonGetState(arcTextElapsedToggleButton);
    text_toggles[ITXT_ACTIONE] = XmToggleButtonGetState(arctextactionexprvaluetopToggleButton);
    text_toggles[ITXT_ACTIONV] = XmToggleButtonGetState(arcTextActionValueToggleButton);
    text_toggles[ITXT_MTRACE]  = XmToggleButtonGetState(siteTraceButton);
    text_toggles[ITXT_CTRACE]  = XmToggleButtonGetState(tracelineToggleButton);

    text_toggles[ITXT_SP1] = XmToggleButtonGetState(iconTextSuspendButton); // 3-21-95 VG
    text_toggles[ITXT_SP2] = XmToggleButtonGetState(binTextSoftwareNumberButton);

    text_toggles[ITXT_TRACER] = XmToggleButtonGetState(tracerButton);                  // demo-ware 6-16-95 VG
    text_toggles[ITXT_SP4]    = XmToggleButtonGetState(iconTextCalButton);             // 11-20-95 VG
    text_toggles[ITXT_TGE]    = XmToggleButtonGetState(iconTextTestGroupEnableButton); // 145634 vsargsya 2013-06-04

    text_toggles[ITXT_SAT] = XmToggleButtonGetState(siteCountButton);
}

void apply_flownode_text_changes() // 1-23-95 VG
{
    SharedMemory::lock shmLock;

    TR_DEBUG0(FLOW_TOOL, BIT_9, 0, "apply_flownode_text_changes()");

    collect_text_selection_state();

    // toggle all of these guys in the canvas...
    // need to iterate the current canvas here for all flow nodes
    baseCanvasIterator iter(graphicsObj->canvas().get());
    iter.setType(baseGraphic::NodeType);

    bfNode* node = NULL;
    while (node = (bfNode*)iter())
    {
        node->updateText(&text_toggles[0]);
    }
}

void load_subflow(PrivacyWrapper<EVO_SubFlow> subflow) // 1-10-95 VG
{
    SharedMemory::lock shmLock;
    // char buff[80];
    // sprintf ( buff, "loading subflow %s", EV_NS((subflow->GetDisplayName() ? subflow->GetDisplayName() : "(NULL)")));
    // UpdateStatus( buff );
    load_subflow_complete = FALSE;
    TR_DEBUG1(FLOW_TOOL, BIT_9, 0, "load_subflow( 0x%X )", (EVO_SubFlow*)subflow->GetBasePointer());

    if (subflow) // build the "tree" !
    {
        // if we have loaded this subflow before, then the canvas is already set,
        // don't load it again

        graphicsObj->canvas()->setPaintEnabled(False);

        if (graphicsObj->canvas()->numGraphics() == 0) // nope, load it.
        {
            char                     buff_inner[132];
            EVO_FlowNode*            holder_fn = NULL;
            const EVO_FlowNodeArray* fred      = subflow->GetFlowNodeArray();
            int                      fn_state  = 0;
            int                      counter   = 0;
            int                      num       = (fred ? fred->GetSize() : 0);

            bfNode* node = NULL;

            graphicsObj->indexTable(subflow); // create a new lookup table

            reset_known_flownode();
            clear_view_bfns(); // clear all the watched fns

            for (fn_state = 0; fn_state < num; fn_state++) // scan flownodes, create
            {
                if (holder_fn = subflow->GetFlowNode(fn_state))
                {
                    node = unpackFlowNode(holder_fn);
                    if (node)
                    {
                        graphicsObj->addNodeToIndexTable(fn_state, node);
                        counter++;
                    }
                }
            }
            if (subflow && subflow->IsDisplayAccessAllowed())
            {
                sprintf(buff_inner, "Subflow %s loaded %d flownodes, %d texts",
                        EV_NS((subflow->GetDisplayName() ? subflow->GetDisplayName() : "(NULL)")), counter, subflow->NumOfBacks());
                UpdateStatus(buff_inner);
            }
            else
            {
                std::string privacyStatus = std::string(subflow->GetDisplayName()) + " is private and unviewable.";
                UpdateStatus(privacyStatus.c_str());
            }

            // need to iterate the current canvas here for all flow nodes
            baseCanvasIterator iter(graphicsObj->canvas().get());
            iter.setType(baseGraphic::NodeType);

            while (node = (bfNode*)iter())
            {
                node->connectOutputs();
            }


            int         xx = 0, yy = 0, fg = 0, bg = 0, ft = 0, ba = 0;
            const char* text = NULL;
            num              = subflow->NumOfBacks(); // do background graphics  1-17-95 VG
            for (int i = 0; i < num; i++)             // scan flownodes, linkup
            {
                xx   = subflow->GetBackInt(i, BGO_X);
                yy   = subflow->GetBackInt(i, BGO_Y);
                fg   = subflow->GetBackInt(i, BGO_FG);
                bg   = subflow->GetBackInt(i, BGO_BG);
                ft   = subflow->GetBackInt(i, BGO_FONT);
                ba   = subflow->GetBackInt(i, BGO_I12);
                text = subflow->GetBackStr(i);

                createBackgroundLabel(SCALED_INT(xx), SCALED_INT(yy), (NC_CHAR)text, fg, bg, ba, ft, i);
            }
        }
        else // need to do resync's on subflows
        {
            baseCanvasIterator iter(graphicsObj->canvas().get());
            iter.setType(baseGraphic::NodeType);
            bfNode* node = NULL;

            while (node = (bfNode*)iter())
            {
                if (getFlowNodeExecType(node->flownode()) == EV_SUBFLOW)
                {
                    node->match_ports_to_object();
                }
            }
        }
    }
    simp_multitrace_subflow(true);
    reset_tool_cursor(); // 4-1-95 VG

    if (subflow == nullptr || (subflow && subflow->IsDisplayAccessAllowed()))
        graphicsObj->canvas()->setPaintEnabled(True);
    else
    {
        graphicsObj->canvas()->eraseCanvas();
        graphicsObj->canvas()->setPaintEnabled(false);
    }

    if (XtIsRealized(graphicsDrawingArea)) // BB 2/96
        graphicsObj->canvas()->refreshCanvas();


    load_subflow_complete = TRUE;
}

void rescan_bins() // 4-18-95 VG
{
    SharedMemory::lock shmLock;
    // need to iterate the current canvas here for all flow nodes
    baseCanvasIterator iter(graphicsObj->canvas().get());
    iter.setType(baseGraphic::NodeType);
    bfNode* node = NULL;
    while (node = (bfNode*)iter())
    {
        ev_type type = getFlowNodeExecType(node->flownode());
        if (type == EV_BIN)
        {
            node->updateText(&text_toggles[0]);
            EVO_Bin* binn = (EVO_Bin*)node->flownode()->GetExecuteObj();
            if (binn)
                node->setBackground(gcm->get_color(FT_BIN_COLOR_0 + binn->GetXColorMapIndex()));
            else
                node->setBackground(gcm->get_color(FT_BIN_COLOR_0));
        }
    }
    if (XtIsRealized(graphicsDrawingArea)) // BB 2/96
        graphicsObj->canvas()->refreshCanvas();
}

void change_start_node_colors(int new_state) // fixes old color, sets new color 7-21-95 VG
{
    SharedMemory::lock shmLock;
    int                srtstate = -1;
    EVO_SubFlow*       subflow  = get_selected_subflow();
    if (subflow)
        srtstate = subflow->GetStartState();
    if (srtstate == new_state)
        return; // it the same, dont do anything.

    // need to iterate the current canvas here for all flow nodes
    baseCanvasIterator iter(graphicsObj->canvas().get());
    iter.setType(baseGraphic::NodeType);
    bfNode* node = NULL;
    while (node = (bfNode*)iter())
    {
        if (srtstate == node->index()) // found the old start state !!!
        {
            EVO_FlowNode* fnode = node->flownode();
            if (fnode) // LTXun04675 restore correct subflow color too.
            {
                if (getFlowNodeExecType(fnode) == EV_SUBFLOW)
                    node->setBackground(gcm->get_color(FT_SUBFLOW_BACKGROUND));
                // The color of flownode become gray if Enable field is FALSE
                // SPR152143 11.03.2014 Lidia
                else if (EVT_IS_TEST(getFlowNodeExecType(fnode)))
                {
                    const Expr& exp    = fnode->GetEnableExpr();
                    const char* enable = exp.GetValue(NATURAL_FORMAT);

                    if (strcmp(enable, "FALSE") == 0)
                    {
                        node->setBackground(gcm->get_color(HEADING_COLUMN_COLOR));
                    }
                    else
                        node->setBackground(gcm->get_color(ICON_BACKGROUND_COLOR));
                }
                else
                    node->setBackground(gcm->get_color(ICON_BACKGROUND_COLOR));
            }
            else
                node->setBackground(gcm->get_color(ICON_BACKGROUND_COLOR));
        }
        if (new_state == node->index()) // found the new start state !!!
            // The color of flownode become gray if Enable field is FALSE
            // SPR152143 11.03.2014 Lidia
            if (EVT_IS_TEST(getFlowNodeExecType(node->flownode())))
            {
                const Expr& exp    = node->flownode()->GetEnableExpr();
                const char* enable = exp.GetValue(NATURAL_FORMAT);

                if (strcmp(enable, "FALSE") == 0)
                {
                    node->setBackground(gcm->get_color(HEADING_COLUMN_COLOR));
                }
                else
                    node->setBackground(gcm->get_color(ICON_SELECT_COLOR));
            }
            else
                node->setBackground(gcm->get_color(ICON_SELECT_COLOR));
    }
}

void simp_multitrace_subflow(bool updateIcon) // 1-28-95 VG
{
    TR_DEBUG1(FLOW_TOOL, BIT_9, 0, "simp_multitrace_subflow() enable = %d", text_toggles[ITXT_MTRACE]);
    PrivacyWrapper<EVO_SubFlow> subflow  = get_selected_subflow();
    bfNode*                     node     = NULL;                                      // SPR152143 11.03.2014 Lidia
    int                         lastsite = EV_CURTP->GetSelectedSites().GetMaxSite(); // get largest selected site number
    int                         range1 = 2, range2 = 3;                               // dot scaling ranges 3-16-95 VG
    if (lastsite > 8)
    {
        float dr = (float)lastsite;
        range1   = (int)(dr * .33);
        range2   = (int)(dr * .66);
    }
    TR_DEBUG1(FLOW_TOOL, BIT_10, 0, "simp_multitrace_subflow() sites = %d", lastsite);
    if (subflow) // build the "tree" !
    {
        if (graphicsObj->canvas()->numGraphics() == 0) // nope, load it.   //Create indexTable and add flow objects to the indexTable SPR144420
        {
            SharedMemory::lock shmLock;
            graphicsObj->canvas()->setPaintEnabled(False);
            EVO_FlowNode*            holder_fn = NULL;
            const EVO_FlowNodeArray* fred      = subflow->GetFlowNodeArray();
            int                      fn_state  = 0;
            int                      counter   = 0;
            int                      num       = (fred ? fred->GetSize() : 0);

            graphicsObj->indexTable(subflow); // create a new lookup table

            reset_known_flownode();
            clear_view_bfns(); // clear all the watched fns

            for (fn_state = 0; fn_state < num; fn_state++) // scan flownodes, create
            {
                if (holder_fn = subflow->GetFlowNode(fn_state))
                {
                    node = unpackFlowNode(holder_fn);
                    if (node)
                    {
                        graphicsObj->addNodeToIndexTable(fn_state, node);
                    }
                }
            }
            // need to iterate the current canvas here for all flow nodes
            baseCanvasIterator iter(graphicsObj->canvas().get());
            iter.setType(baseGraphic::NodeType);

            while (node = (bfNode*)iter())
            {
                node->connectOutputs();
            }
            graphicsObj->canvas()->setPaintEnabled(True);
        }

        if (subflow->IsDisplayAccessAllowed())
        {

            // The color of flownode become gray if Enable field is FALSE
            // SPR152143 11.03.2014 Lidia
            baseCanvasIterator iter1(graphicsObj->canvas().get());
            iter1.setType(baseGraphic::NodeType);

            while (node = (bfNode*)iter1())
            {
                if (updateIcon)
                {
                    EVO_FlowNode* flownode = node->flownode();
                    if (flownode)
                    {
                        if (EVT_IS_UTEST(getFlowNodeExecType(flownode)))
                            node->setIcon(get_icon_for(flownode->GetExecuteObj()));
                        else if (getFlowNodeExecType(flownode) == EV_SUBFLOW)
                            node->setIcon(ft_find_icon(getSubflowIcon(flownode)));
                    }
                }

                if (EVT_IS_TEST(getFlowNodeExecType(node->flownode())))
                {
                    SharedMemory::lock shmLock;
                    const Expr&        exp    = node->flownode()->GetEnableExpr();
                    const char*        enable = exp.GetValue(NATURAL_FORMAT);

                    if (strcmp(enable, "FALSE") == 0)
                    {
                        node->setBackground(gcm->get_color(HEADING_COLUMN_COLOR));
                    }
                    else
                    {
                        if (subflow && node->flownode()->GetState() == subflow->GetStartState())
                        {
                            node->setBackground(gcm->get_color(ICON_SELECT_COLOR));
                        }
                        else
                        {
                            node->setBackground(gcm->get_color(ICON_BACKGROUND_COLOR));
                        }
                    }
                }
            }
            baseCanvasIterator iter2(graphicsObj->canvas().get());
            iter2.setType(baseGraphic::PortType);
            bfPort* port = NULL;

            while (port = (bfPort*)iter2())
            {
                if (port->isInput())
                    port->parentNode()->refreshText();
                else
                    port->multiTrace(range1, range2);
            }
        }
        else if (!subflow->IsDisplayAccessAllowed())
        {
            graphicsObj->canvas()->eraseCanvas();
            graphicsObj->canvas()->setPaintEnabled(false);
        }
    }
}

// return a shape type defined in bfShape.hxx and a proper size
ShapeType
getFlownodeShapeType(EVO_FlowNode* flownode, int& width, int& height)
{
    SharedMemory::lock shmLock;
    width           = 80;
    height          = 60;
    ShapeType shape = ShapeType();
    // default size for a filled box
    BaseSymbol* obj = flownode->GetExecuteObj();
    if (obj == NULL)
        shape = FilledBox3D;
    int ports = flownode->NumOfChildren();

    if (obj != NULL)
    {
        ev_type xtype = obj->GetType();
        switch (xtype)
        {
        case EV_UTEST:
        case EV_ETEST:
        case EV_CTEST:
            width  = 60;
            height = 80;
            if (ports > 10)
            {
                float zoom = 1.0;
                while (ports-- > 10)
                    zoom += .15;
                width  = (int)(((float)width * zoom) + .5);
                height = (int)(((float)height * zoom) + .5);
            }
            shape = FilledBox3D;
            break;
        case EV_SUBFLOW:
        case EV_SHARED_SUBFLOW:
            width  = 80;
            height = 80;
            if (ports > 15)
            {
                float zoom = 1.0;
                while (ports-- > 15)
                    zoom += .15;
                width  = (int)(((float)width * zoom) + .5);
                height = (int)(((float)height * zoom) + .5);
            }
            shape = FilledOctagon3D;
            break;
        case EV_BIN:
            width  = 64;
            height = 36;
            shape  = FilledBin3D;
            break;
        case EV_PLOT:
            width  = 80;
            height = 60;
            if (ports > 10)
            {
                float zoom = 1.0;
                while (ports-- > 10)
                    zoom += .15;
                width  = (int)(((float)width * zoom) + .5);
                height = (int)(((float)height * zoom) + .5);
            }
            shape = FilledBox3D;
            break;
        case EV_NULL_SYMBOL:
            width  = 80;
            height = 60;
            shape  = FilledBox3D;
            break;
        default:
            width  = 80;
            height = 60;
            shape  = FilledBox3D;
            break;
        }
    }
    width  = SCALED_INT(width);
    height = SCALED_INT(height);
    return shape;
}
