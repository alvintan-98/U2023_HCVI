//
// started 9-18-93 VG

#include <support_arrays.hxx>
#include "bfWindow.hxx"
extern Gcm*      gcm;
extern bfWindow* graphicsObj;
// 143634 vsargsya 2013-06-04
extern ev_type getFlowNodeExecType(EVO_FlowNode* flownode);

extern int text_toggles[ITXT_LAST];

extern void apply_flownode_text_changes();

typedef struct
{
    char* photo_file;
    char* photo_name;
    int   library_index;
} image_data;

extern image_data standard_image_data[];

char*        get_calid_name(int caltable_id);              // in calibration_action.cxx
char*        get_cal_state_string(EVM_FocusCal cal_state); // in calibration_action.cxx
EVM_FocusCal string_to_cal_state(char* string);            // 9-22-93 VG
void         spawn_calname_selector();                     // in object_operations.cxx 3-21-94 VG
void         AlertStatus(const char* string);              //86643 5/12/2004 VG

flow_col* header_array::alloc_flow_col(int col_reason) // create a node
{
    flow_col* temp = new flow_col(col_reason);
    return temp;
}

void header_array::dealloc_flow_col(int at_index)
{
    if (get_index(at_index) != NULL)
    {
        flow_col* temp = (flow_col*)get_index(at_index);
        delete temp;
        clear_index(at_index);
    }
}

header_array::header_array()
    : pointer_base()
{
}

header_array::~header_array()
{
    for (int i = 0; i < void_ptr_length; i++)
        dealloc_flow_col(i);
}

void header_array::clear_array()
{
    for (int i = 0; i < void_ptr_length; i++)
        dealloc_flow_col(i);
}

void header_array::set_flow_col(int position, int col_reason, const char* title, int portnumber)
{
    flow_col* temp = alloc_flow_col(col_reason);
    temp->set_title(title);
    temp->set_portnumber(portnumber);
    set_index(position, (void*)temp);
    calculate_internals();
}

void header_array::select_flow_col(int position, int sel)
{
    if (get_index(position) != NULL)
    {
        flow_col* temp = (flow_col*)get_index(position);
        temp->set_select(sel);
    }
}


void header_array::set_flow_col_basesymbol(int position, BaseSymbol* bs)
{
    if (get_index(position) != NULL)
    {
        flow_col* temp = (flow_col*)get_index(position);
        temp->set_basesymbol(bs);
    }
}

int header_array::get_flow_col_reason(int position)
{
    if (get_index(position) != NULL)
    {
        flow_col* temp = (flow_col*)get_index(position);
        return (temp->get_reason());
    }
    else
        return -2;
}

char* header_array::get_flow_col_title(int position)
{
    if (get_index(position) != NULL)
    {
        flow_col* temp = (flow_col*)get_index(position);
        return (temp->get_title());
    }
    else
        return NULL;
}

int header_array::get_flow_col_portnumber(int position)
{
    if (get_index(position) != NULL)
    {
        flow_col* temp = (flow_col*)get_index(position);
        return (temp->get_portnumber());
    }
    else
        return -1;
}

BaseSymbol* header_array::get_flow_col_basesymbol(int position)
{
    if (get_index(position) != NULL)
    {
        flow_col* temp = (flow_col*)get_index(position);
        return (temp->get_basesymbol());
    }
    else
        return NULL;
}

void header_array::DebugDump() const
{
    fprintf(stderr, "view_array::DebugDump(), void_ptr = 0x%tX, size = %zd bytes\n", (uintptr_t)void_ptr, sizeof(header_array)); // 32_to_64_porting
    fprintf(stderr, "void_ptr_length = %d, last_used = %d\n",
            void_ptr_length, get_last());
    fprintf(stderr, "number_valid = %d, grow_by = %d\n",
            get_non_null(), grow_by);
    fprintf(stderr, "flow_col pointer array : \n");
    SharedMemory::lock shmLock;
    for (int i = 0; i < void_ptr_length; i++)
    {
        char*     text = NULL;
        flow_col* temp = (flow_col*)get_index(i);
        if (temp)
        {
            text = temp->get_title();
        }
        fprintf(stderr, "\tvoid_ptr[%3d] = 0x%tX text = %s\n",
                i, (uintptr_t)void_ptr[i], EV_NS(text)); // 32_to_64_porting
    }
    fprintf(stderr, "\n");
}

// started 9-18-93 VG

void flow_row::set_node_string(int column, int portnumber, const char* string, BaseSymbol* basesym, int FOR_DEBUG(site_number))
{
    if (internal_fn == NULL)
        return;
    SharedMemory::lock shmLock;
    //ev_type xtype = EV_NOTHING;
    BaseSymbol* object = internal_fn->GetExecuteObj();
    /*if ( object )
        xtype = object->GetType();*/

    TR_DEBUG5(FLOW_TOOL, BIT_25, 0, "flow_row::set_node_string( %d,%d,%s,0x%X,%d)",
              column, portnumber, EV_NS(string), basesym, site_number);
    switch (column)
    {
    case FT_COL_FLOWNODE_NAME:
        if (string != NULL) // LTXun03611 4-14-99 VG
        {                   // note : do not appear to have the ability to unname object.
            if (string[0] != '\0')
                internal_fn->Rename(string);
        }
        else //notify the user what to do...
            AlertStatus("Can not rename without valid name for entry.");
        break;
    case FT_COL_EPORT_ACTION:
        internal_fn->SetAction(portnumber, string == NULL ? "" : string); // LTXun03611
        break;
    case FT_COL_MAJOR_ID:
        internal_fn->SetTestID(string == NULL ? "" : string); // LTXun03611
        break;
    case FT_COL_SPECS: {
        if (internal_fn->GetCatNum((EVO_Spec*)basesym) != -1) // free up spec pair if need be...
            internal_fn->DeleteSpecPair((EVO_Spec*)basesym);
        if (string)
            internal_fn->AddSpecPair((EVO_Spec*)basesym, string);
    }
    break;
    case FT_COL_BIN_NAME: {
        BaseSymbol* obj = TR_FindSymbol(string); // turn obj_name into base symbol,
        if (obj)
        {
            if (obj->GetType() == EV_BIN)
                internal_fn->PutExecuteObj(obj); //  assign it to fn
        }
    }
    break;
    case FT_COL_SW_BIN: // 3-23-94 VG, happy birthday Nancy!
    {
        if (object)
        {
            if (object->GetType() == EV_BIN)
            {
                EVO_Bin* binn = (EVO_Bin*)object;
                if (string) // LTXtr13283, 9-30-97 VG
                    binn->PutSoftBinNumber(atoi(EV_NS(string)));
                else //notify the user what to do... LTXtr13283, 9-30-97 VG
                    AlertStatus("Can not cut this entry.");
            }
        }
    }
    break;
    case FT_COL_HW_BIN: // 1-27-95 VG
    {
        if (object)
        {
            if (object->GetType() == EV_BIN)
            {
                int      newnum = 0;
                EVO_Bin* binn   = (EVO_Bin*)object;
                if (string)
                    newnum = atoi(EV_NS(string));
                if (newnum >= 0 && newnum < 1000)
                    binn->PutHWBin(newnum);
                else
                    binn->PutHWBin(0); //  LTXtr13283, 9-30-97 VG
            }
        }
    }
    break;
    case FT_COL_FLOWNODE_EXIT_EXPR: // 1-27-95 VG
    {
        internal_fn->SetPortSelect(string == NULL ? "" : string); // LTXun03611
    }
    break;
    case FT_COL_CAL_STATE: // this will be the cal object name place  11-21-95 VG
    {
        EVO_Calibration *calj = NULL, *calobj = internal_fn->GetCalObj();
        TR_DEBUG2(FLOW_TOOL, BIT_25, 0, "flow_row::set_node_string(FT_COL_CAL_STATE ),str = %s, co = 0x%X",
                  EV_NS(string), calobj);
        if (calobj)                                // found one, attempt rename ?Is the wrong behavior?
        {                                          // so I guess we'll make it a replace operation...
                                                   //          calobj->Rename ( string );
            EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
            EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
            XFlush(gcm->get_display());            // now flush that message out quickly


            if (string == NULL) // no string, attempt to clear it
            {
                calj = new (BASE_SHMINFO) EVO_Calibration();
            }
            else if (*string == '\0') // no string, attempt to clear it
            {
                calj = new (BASE_SHMINFO) EVO_Calibration();
            }
            else if (!TR_SymbolExists(string)) // its not used in enVision
            {
                calj = new (BASE_SHMINFO) EVO_Calibration(string);
            }
            else // it a symbol, find it, if its a cal object...
            {
                calj = (EVO_Calibration*)TR_FindSymbol(string, EV_CALIBRATION);
            }
            internal_fn->PutCalObj(calj);
            XFlush(gcm->get_display());                             // now flush that message out quickly
            EV_CURTP->SetDoNotify(TRUE);                            // MEM 146032 02-25-2013 So no other messages are sent
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST); // MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                    // Note that we're sort of hacking this but, we don't want the flow tool
                                                                    // to do any further processing when this message is recieved
        }
        else // didnt find it, if its free, create it ?
        {
            if (string == NULL) // no string, attempt to clear it
            {
                internal_fn->PutCalObj(NULL);
            }
            else if (*string == '\0') // no string, attempt to clear it
            {
                internal_fn->PutCalObj(NULL);
            }
            else // its a name potentially, deceipher it. LTXtr06545 ?
            {
                if (!TR_SymbolExists(string)) // its not used in enVision
                {
                    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
                    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
                    XFlush(gcm->get_display());            // now flush that message out quickly


                    calobj = new (BASE_SHMINFO) EVO_Calibration(string);
                    internal_fn->PutCalObj(calobj);
                    XFlush(gcm->get_display());                             // now flush that message out quickly
                    EV_CURTP->SetDoNotify(TRUE);                            // MEM 146032 02-25-2013 So no other messages are sent
                    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST); // MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                            // Note that we're sort of hacking this but, we don't want the flow tool
                                                                            // to do any further processing when this message is recieved
                }
                else // it a symbol, find it, if its a cal object...
                {
                    calobj = (EVO_Calibration*)TR_FindSymbol(string, EV_CALIBRATION);
                    if (calobj)
                        internal_fn->PutCalObj(calobj);
                }
            }
        }
    }
    break;
        // 145634 vsargsya 2013-06-04
    case FT_COL_ENABLE_ID:
        if (EVT_IS_TEST(getFlowNodeExecType(internal_fn)))
            internal_fn->SetEnableExpr(string == NULL ? "" : string);
        else
            AlertStatus("Can not change this entry.");
        break;
    case FT_COL_SYNC_POINT: // add Sync Point column SPR146034 Lidia 30.10.2013
    case FT_COL_ALIGNMENT_POINT: {
        bool on = strcmp(string, "on") == 0;
        if (FT_COL_SYNC_POINT == column)
            internal_fn->SetSyncPoint(on);
        else
            internal_fn->SetAlignmentAnchor(on);
        if (text_toggles[ITXT_SYNC] || text_toggles[ITXT_ALIGNMENT])
            apply_flownode_text_changes();
        graphicsObj->canvas()->paintCanvas();
    }
    break;
    case FT_COL_CAL_FILE:
    case FT_COL_CAL_ID:
    case FT_COL_STATE: // 1-13-94 VG
    case FT_COL_CUM_TIME:
    case FT_COL_METHOD:
    case FT_COL_CAL_MODE:
    case FT_COL_EXIT_PORTS:
    case FT_COL_EPORT_SITECOUNT: //SPR152088 11.03.2014 Lidia Remove Count and Cumulative ToggleButton
    case FT_COL_EPORT_INTERVAL:
    case FT_COL_EPORT_LOCAL_RUN:
    case FT_COL_COUNT:
    case FT_COL_EXITED_PORT:
    case FT_COL_NAME:
    case FT_COL_ENTRY_TYPE:
    case FT_COL_INTERNAL_TIME:
    case FT_COL_NODE_TYPE:
    default:
        AlertStatus("Can not change this entry.");
        break; // no action, these enteries are not writable.
    }
}

const char* flow_row::get_node_string(int column, int expr_value, int portnumber, BaseSymbol* basesym, int site_number)
{
    static char buffer[132];
    if (internal_fn == NULL)
        return (NULL);
    SharedMemory::lock shmLock;
    ev_type            xtype  = EV_NOTHING;
    BaseSymbol*        object = internal_fn->GetExecuteObj();
    if (object)
        xtype = object->GetType();
    TR_DEBUG5(FLOW_TOOL, BIT_25, 0, "flow_row::get_node_string( %d,%d,%d,0x%X,%d)", column, expr_value, portnumber, basesym, site_number);
    switch (column)
    {
    case FT_COL_NODE_TYPE:
        switch (xtype)
        {
        case EV_UTEST: return ("UnisonTest");
        case EV_CTEST: return ("Concurrent Test");
        case EV_SUBFLOW: return ("SubFlow");
        case EV_SHARED_SUBFLOW: return ("SubFlow");
        case EV_BIN: return ("Bin");
        case EV_PLOT: return ("Plot");
        case EV_NULL_SYMBOL: return ("ForwardRef");
        default: return ("Empty");
        }
    case FT_COL_INTERNAL_TIME: {
        Expr* expr = internal_fn->GetLastExecTimeExpr();
        if (expr == NULL)
            return (NULL);
        return (expr->DisplayCell((ev_ExprDisplayMode)expr_value)); // do the mulitsite thing 4-6-95 VG
    }
    case FT_COL_CUM_TIME: {
        Expr* expr = internal_fn->GetCumulativeTimeExpr();
        if (expr == NULL)
            return (NULL);
        return (expr->DisplayCell((ev_ExprDisplayMode)expr_value)); // do the mulitsite thing 4-6-95 VG
    }
    case FT_COL_MAJOR_ID: {
        const Expr* expr = internal_fn->GetTestIDExpr();
        if (expr == NULL)
            return (NULL);
        return (expr->DisplayCell((ev_ExprDisplayMode)expr_value)); // do the mulitsite thing 1-12-95 VG
    }
    case FT_COL_NAME:
        if (object)
        {
            return (object->GetDisplayName());
        }
        else
            return (NULL);
    case FT_COL_CAL_STATE: // name of claibration object, 11-21-95 VG
    {
        EVO_Calibration* calobj = internal_fn->GetCalObj();
        if (calobj) // found one
        {
            return (calobj->GetDisplayName());
        }
        else
            return (NULL);
    }
    case FT_COL_CAL_FILE: // file name in calibration object, 11-21-95 VG
    {
        EVO_Calibration* calobj = internal_fn->GetCalObj();
        if ((calobj) && (calobj->GetType() == EV_CALIBRATION)) // found one
        {
            return (calobj->GetFileName());
        }
        else
            return (NULL);
    }
    case FT_COL_CAL_ID: // local calid in calibration object, 11-21-95 VG
    {
        EVO_Calibration* calobj = internal_fn->GetCalObj();
        if ((calobj) && (calobj->GetType() == EV_CALIBRATION)) // found one
        {
            sprintf(buffer, "%d", calobj->GetLocalCalID());
            return (buffer);
        }
        else
            return (NULL);
    }
    case FT_COL_CAL_MODE: // global calid in calibration object, 11-21-95 VG
    {
        EVO_Calibration* calobj = internal_fn->GetCalObj();
        if ((calobj) && (calobj->GetType() == EV_CALIBRATION)) // found one
        {
            sprintf(buffer, "%d", calobj->GetCalID());
            return (buffer);
        }
        else
            return (NULL);
    }
    case FT_COL_BIN_NAME: // 9-24-93 VG
        if (object)
        {
            return (object->GetDisplayName());
        }
        else
            return (NULL);
    case FT_COL_SW_BIN: {
        if (object)
        {
            if (object->GetType() == EV_BIN)
            {
                EVO_Bin* binn = (EVO_Bin*)object;
                sprintf(buffer, "%d", binn->GetSoftBinNumber());
                return (buffer);
            }
        }
        else
            return (NULL);
    }
    break;
    case FT_COL_HW_BIN:
        if (object)
        {
            if (object->GetType() == EV_BIN)
            {
                EVO_Bin* binn = (EVO_Bin*)object;
                sprintf(buffer, "%d", binn->GetHWBin());
                return (buffer);
            }
        }
        else
            return (NULL);
    case FT_COL_COUNT:
        if (object)
        {
            if (object->GetType() == EV_BIN)
            {
                EVO_Bin* binn = (EVO_Bin*)object;
                sprintf(buffer, "%d", binn->GetCount());
                return (buffer);
            }
        }
        else
            return (NULL);
    case FT_COL_EXITED_PORT: {
        int eport = internal_fn->GetPortSelect(site_number); // need to pass in REAL site number 2-15-95 VG
        if (eport < 0)
            return (NULL);
        sprintf(buffer, "%d", eport);
        return (buffer);
    }
    case FT_COL_EXIT_PORTS: {
        sprintf(buffer, "%d", internal_fn->NumOfChildren());
        return (buffer);
    }
    case FT_COL_STATE: {
        sprintf(buffer, "%d", internal_fn->GetState());
        return (buffer);
    }
    case FT_COL_EPORT_SITECOUNT: // sprs 1564,1568  5-3-94 VG
    {
        if (portnumber < internal_fn->NumOfChildren())
        {
            //SPR152088 11.03.2014 Lidia
            int count    = 0;
            int lastsite = EV_CURTP->GetSelectedSites().GetMaxSite();
            for (int sitei = 1; sitei <= lastsite; sitei++)
            {
                if (internal_fn->GetPortSelect(sitei) == portnumber)
                    ++count;
            }
            if (expr_value == 0 || expr_value == 1)
            {
                sprintf(buffer, "%d", count);
            }
            else if (expr_value == 2 || expr_value == 3)
            {
                int nn = 0, ns = EV_CURTP->GetSelectedSites().GetMaxSite();
                if (ns > 0)
                {
                    int  num        = 0;
                    char buffs[132] = {0};
                    char buff[16]   = {0};
                    for (nn = 1; nn <= ns; nn++)
                    {
                        if (internal_fn->GetPortSelect(nn) == portnumber)
                        {
                            sprintf(buff, "%d", nn);
                            strcat(buffs, buff);
                            if (num < count - 1)
                                strcat(buffs, ", ");
                            ++num;
                        }
                    }
                    strcpy(buffer, buffs);
                }
            }
            return (buffer);
        }
        else
            return (NULL);
    }
    case FT_COL_EPORT_LOCAL_RUN: // sprs 1564,1568  5-3-94 VG
    {
        if (portnumber < internal_fn->NumOfChildren())
        {
            sprintf(buffer, "%d", internal_fn->GetLocalRunNumber(portnumber));
            return (buffer);
        }
        else
            return (NULL);
    }
    case FT_COL_EPORT_INTERVAL:        // sprs 1564,1568  5-3-94 VG
        if (expr_value == ev_ShowExpr) //tasatrya, SPR152033
        {
            expr_value = ev_ShowValue;
        }
        if (portnumber < internal_fn->NumOfChildren())
        {
            const Expr* expr = internal_fn->GetIntervalTimeExpr(portnumber);
            if (expr == NULL)
                return (NULL);
            return (expr->DisplayCell((ev_ExprDisplayMode)expr_value)); // do the mulitsite thing 1-12-95 VG
        }
        else
            return (NULL);
    case FT_COL_EPORT_ACTION: // sprs 1564,1568  5-3-94 VG
        if (portnumber < internal_fn->NumOfChildren())
        {
            const Expr* expr = internal_fn->GetActionExpr(portnumber);
            if (expr == NULL)
                return (NULL);
            return (expr->DisplayCell((ev_ExprDisplayMode)expr_value)); // do the mulitsite thing 1-12-95 VG
        }
        else
            return (NULL);
    case FT_COL_SPECS: {
        EVO_Spec* spec = (EVO_Spec*)basesym;
        if (spec)
        {
            const Expr* cat_me = internal_fn->GetCatNumExpr(spec); // 3-17-94 VG
            if (cat_me)
                return (cat_me->DisplayCell((ev_ExprDisplayMode)expr_value)); // do the mulitsite thing 1-12-95 VG
        }
        return (NULL);
    }
    case FT_COL_FLOWNODE_NAME: // 1-13-95 VG
        return (internal_fn->GetDisplayName());
    case FT_COL_FLOWNODE_EXIT_EXPR: // 1-27-95 VG
    {
        sprintf(buffer, "%d", internal_fn->GetPortSelect(site_number));
        return (buffer);
    }
        // 145634 vsargsya 2013-06-04
    case FT_COL_ENABLE_ID: {
        if (!EVT_IS_TEST(getFlowNodeExecType(internal_fn)))
            return "";

        const Expr& expr = internal_fn->GetEnableExpr();
        return (expr.DisplayCell((ev_ExprDisplayMode)expr_value));
    }
    case FT_COL_SYNC_POINT:
        return internal_fn->IsSyncPoint() ? "true" : "false";
    case FT_COL_ALIGNMENT_POINT:
        return internal_fn->IsAlignmentAnchor() ? "true" : "false";
    case FT_COL_ENTRY_TYPE:
    default:
        return (NULL);
    }
    return (NULL);
}
