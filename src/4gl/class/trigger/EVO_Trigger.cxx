/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: EVO_Trigger.cxx

	Created: Ivy Chow    Dec. 6, 1990

	Purpose: This file defines a BaseSymbol object EVO_Trigger.  This class
                 serves as a container of user selected trigger rows.
                 A trigger row is organized as a BaseSharedObject
                 EV_TriggerRow, which is ono to one correspondence to the row
                 that the user creates on the Trigger Tool.

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>
           To turn on the TR_DEBUG, type 

                bits trigger 2 

           on the shell command line.

	History:
		<Short entry for each revision, initials, date and nature of change>

 ***************************************************************************/

#include "EVO_Trigger.hxx"

#define max(x,y)    (x > y) ? x : y

EV_TriggerRow::EV_TriggerRow(BaseSymbol *ptr) : BaseSharedObject()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG1(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::EV_TriggerRow(), this=%08x",this);
    trig_class_type = EV_TRIG_UNKNOWN_CLASS;
    item_index = 0;
    obj_position = 0;
    active_state = FALSE;
    index = TRIG_TOP_BOTTOM;
    parent = *ptr;
    first_after_col = FIRST_BEFORE_COL;
    before_block_ptr.SetNull(); 
    after_block_ptr.SetNull(); 
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow()");
}

EV_TriggerRow::
EV_TriggerRow(const EV_TriggerRow &row, BaseSymbol *ptr) :
	BaseSharedObject(),
	trig_class_type(row.trig_class_type), item_index(row.item_index),
	obj_position(row.obj_position), obj_name(row.obj_name, BASE_SHARED_SHMINFO),
	active_state(row.active_state), index(row.index), parent(*ptr),
	first_after_col(row.first_after_col), before_block_ptr(),
	after_block_ptr()
{
    obj_position = 0;
    EV_TriggerBlock *trigger_block_ptr = ((EV_TriggerRow&)row).before_block_ptr.dref();
    if (trigger_block_ptr)
	before_block_ptr = *new(BASE_SHARED_SHMINFO) EV_TriggerBlock(*trigger_block_ptr,ptr);
    trigger_block_ptr = ((EV_TriggerRow&)row).after_block_ptr.dref();
    if (trigger_block_ptr)
	after_block_ptr = *new(BASE_SHARED_SHMINFO) EV_TriggerBlock(*trigger_block_ptr,ptr);
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow()");
}

void EV_TriggerRow::SetClassType(EV_TRIG_CLASS_TY class_type) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG1(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::SetClassType(%d)",class_type);
    trig_class_type = class_type;
    TR_DEBUG0(TRIGGER, BIT_1,0,"End SetClassType()");
}

EV_TRIG_CLASS_TY EV_TriggerRow::GetClassType() 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG1(TRIGGER, BIT_1,0,"Enter and End GetClassType(),return %d",trig_class_type);
    return trig_class_type;
}

void EV_TriggerRow::SetItem(int item) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG2(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::SetItem(%d),this=%08x",item,this);
    item_index = item;
    parent.dref()->QueueEvent();
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::SetItem()");
}

int EV_TriggerRow::GetItem() 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG2(TRIGGER, BIT_1,0,
         "Enter and End EV_TriggerRow::GetItem(),return%d,this=%08x",item_index,this);
    return item_index;
}

void EV_TriggerRow::SetObjPosition(int pos)
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
  
    obj_position = pos;
}

void EV_TriggerRow::SetObjectName(const char *name)
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    if (!obj_name.IsNull())
       obj_name.free();
    obj_name.SetNull();
    if (name != NULL)
        obj_name.strcpy(name, BASE_SHARED_SHMINFO);
}

char *EV_TriggerRow::GetObjectName()
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    return (char *)obj_name;
}

void EV_TriggerRow::SetState(boolean trig_state) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG2(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::SetState(%d),this=%08x",trig_state,this);
    active_state = trig_state;
    parent.dref()->QueueEvent();
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::SetState()");
}

boolean EV_TriggerRow::GetState() 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG1(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::GetState(),this=%08x",this);
    TR_DEBUG1(TRIGGER, BIT_1,0,"End EV_TriggerRow::GetState(),return %d",active_state);
    return active_state;
}

void EV_TriggerRow::SetIndex(EV_TRIG_INDEX_TY where) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG2(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::SetIndex(%d),this=%08x",where,this);
    index = where;
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::SetIndex()");
}

void EV_TriggerRow::IncMaxItems(int inc)
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    
    TR_DEBUG2(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::IncMaxItems(%d),this=%08x",
              inc,this);
    EV_TriggerBlock *before_ptr =NULL,*after_ptr = NULL;
    if (before_block_ptr.IsNull())  {
        before_ptr = new(BASE_SHARED_SHMINFO) EV_TriggerBlock(parent);
        before_block_ptr = *before_ptr;
    }
    else before_ptr = before_block_ptr.dref();
    if (after_block_ptr.IsNull())  {
        after_ptr = new(BASE_SHARED_SHMINFO) EV_TriggerBlock(parent);
        after_block_ptr = *after_ptr;
    } 
    else after_ptr = after_block_ptr.dref();
    before_ptr->IncrementMaxUsage(inc);
    after_ptr->IncrementMaxUsage(inc);
    parent.dref()->QueueEvent();
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::IncMaxItems()");
}

void EV_TriggerRow::SetTriggerBlock(EV_TRIG_TYPE trig_type, EV_TriggerBlockPtr block_ptr) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG1(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::SetTriggerBlock(),this=%08x",this);
    if (trig_type == EV_TRIG_BEFORE)
        before_block_ptr = block_ptr;
    else if (trig_type == EV_TRIG_AFTER)
        after_block_ptr = block_ptr;
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::SetTriggerBlock()");
}

EV_TriggerBlockPtr &EV_TriggerRow::GetTriggerBlock(EV_TRIG_TYPE trig_type) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG2(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::GetTriggerBlock(%d),this=%08x",
              trig_type,this);
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::GetTriggerBlock()");
    if (trig_type == EV_TRIG_BEFORE) return before_block_ptr;
    else if(trig_type == EV_TRIG_AFTER) return after_block_ptr;
    
    return before_block_ptr;      //Added for Insure++
}

void EV_TriggerRow::SetQualifierStr(const char *str)  // set both trigger blocks
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG2(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::SetQualifierStr(%s),this=%08x",
                str,this);
    EV_TriggerBlock *before_ptr= NULL, *after_ptr = NULL;

    if (before_block_ptr.IsNull())  {
        before_ptr = new(BASE_SHARED_SHMINFO) EV_TriggerBlock(parent);
        before_block_ptr = *before_ptr;
    }
    else before_ptr = before_block_ptr.dref();
    if (after_block_ptr.IsNull())  {
        after_ptr = new(BASE_SHARED_SHMINFO) EV_TriggerBlock(parent);
        after_block_ptr = *after_ptr;
    } 
    else after_ptr = after_block_ptr.dref();
    before_ptr->SetQualifier(str);
    after_ptr->SetQualifier(str);
    parent.dref()->QueueEvent();
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::SetQualifierStr()");
}

/*  position is the current column of the low right window to insert the action */
void EV_TriggerRow::InsertBeforeAction(EV_TRIG_ACTION_TYPE action_type,
                                int position, const ExprPtr &data) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    int size = 0;
    int ii = 0;
   
    TR_DEBUG3(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::InsertBeforeAction(action=%d,pos=%d),this=%08x",
              action_type,position,this);
    /* Check if the pointers are SHMNULL */

    tr_assert(position >= FIRST_BEFORE_COL);
    if ((action_type == EV_TRIG_EXEC_EXPRESSION) && (data.IsNull())) {
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::InsertBeforeAction(),expr with no datA");
        return;
    } 
    EV_TriggerBlock *trig_block_ptr= NULL;
    if (before_block_ptr.IsNull())  {
        trig_block_ptr = new(BASE_SHARED_SHMINFO) EV_TriggerBlock(parent);
        before_block_ptr = *trig_block_ptr;
    }
    else trig_block_ptr = before_block_ptr.dref();
    EV_TriggerActionList *action_list = trig_block_ptr->GetActionList();
    tr_assert (action_list != NULL);
    size = action_list->LargestDefined() + 1;
    ii = position - FIRST_BEFORE_COL;   // ii is the real index in the action_list
    if (ii < size)  // shift everyone from ii to next index. 
       for (int jj = size; jj > ii; jj--) (*action_list)[jj] = (*action_list)[jj-1]; 
    else ii = size;
    if (action_type == EV_TRIG_EXEC_EXPRESSION) { 
        EV_TrigExprAction *new_action = new(BASE_SHARED_SHMINFO) EV_TrigExprAction((ExprPtr)data);
        (*action_list)[ii] = *new_action;
    }
    else  {
        EV_TriggerAction *new_action = new(BASE_SHARED_SHMINFO) EV_TriggerAction(action_type);
        (*action_list)[ii] = *new_action; 
    }
    first_after_col++;  // after block's action list starts from next column.
    parent.dref()->QueueEvent();
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::InsertBeforeAction()");
}

void EV_TriggerRow::InsertBeforeAction(const char *expr,int position) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG3(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::InsertBeforeAction(expr=%s,pos=%d),this=%08x",
             expr,position,this);
    if (expr == NULL) {
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::InsertBeforeAction(),no expr found");
         return;
    }
    Expr *ee = new(BASE_SHARED_SHMINFO) Expr(parent);
    if (ee->Change (expr))  {
       InsertBeforeAction(EV_TRIG_EXEC_EXPRESSION,position, ee->GetExprPtr());
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::InsertBeforeAction()");
       return;
    }
    else {
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::InsertBeforeAction(),ee->Change()failed");
       return;
    }

}

/*  position is the current col of the trigger matrix to insert the action */
void EV_TriggerRow::InsertAfterAction(EV_TRIG_ACTION_TYPE action_type,
                                int position, const ExprPtr &data) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    int size = 0;
    int ii = 0;
   
    TR_DEBUG3(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::InsertAfterAction(action=%d,pos=%d),this=%08x",
              action_type,position,this);
    /* Check if the pointers are SHMNULL */
    EV_TriggerBlock *trig_block_ptr= NULL;

    if (position < first_after_col) position = first_after_col;
    if ((action_type == EV_TRIG_EXEC_EXPRESSION) && (data.IsNull())) {
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::InsertAfterAction(),expr with no datA");
        return;
    } 
    if (after_block_ptr.IsNull())  {
        trig_block_ptr = new(BASE_SHARED_SHMINFO) EV_TriggerBlock(parent);
        after_block_ptr = *trig_block_ptr;
    }
    else trig_block_ptr = after_block_ptr.dref();
    EV_TriggerActionList *action_list = trig_block_ptr->GetActionList();
    tr_assert (action_list != NULL);
    size = action_list->LargestDefined() + 1;
    ii = position - first_after_col;   // ii is the real index in the action_list
    if (ii < size)  // shift everyone from ii to next index. 
       for (int jj = size; jj > ii; jj--) (*action_list)[jj] = (*action_list)[jj-1]; 
    else ii = size;
    if (action_type == EV_TRIG_EXEC_EXPRESSION) { 
        EV_TrigExprAction *new_action = new(BASE_SHARED_SHMINFO) EV_TrigExprAction((ExprPtr)data);
        (*action_list)[ii] = *new_action;
    }
    else  {
        EV_TriggerAction *new_action = new(BASE_SHARED_SHMINFO) EV_TriggerAction(action_type);
        (*action_list)[ii] = *new_action; 
    }
    parent.dref()->QueueEvent();
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::InsertAfterAction()");
}

void EV_TriggerRow::InsertAfterAction(const char *expr,int position) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG3(TRIGGER, BIT_1,0,"Enter EV_TriggerRow::InsertAfterAction(expr=%s,pos=%d),this=%08x",
             expr,position,this);
    if (expr == NULL) {
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::InsertAfterAction(),no expr found");
         return;
    }
    Expr *ee = new(BASE_SHARED_SHMINFO) Expr(parent);
    if (ee->Change (expr))  {
       InsertAfterAction(EV_TRIG_EXEC_EXPRESSION,position, ee->GetExprPtr());
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::InsertAfterAction()");
       return;
    }
    else {
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EV_TriggerRow::InsertAfterAction(),ee->Change()failed");
       return;
    }
}

EV_TriggerRow::~EV_TriggerRow()
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    int user1 = 0,user2 = 0; 

    TR_DEBUG0(TRIGGER, BIT_11,0,"Enter ~EV_TriggerRow()");
    if (!before_block_ptr.IsNull()) {
        user1 = before_block_ptr.dref()->GetMaxUsage() - 1;
        if (user1 > 0)
           before_block_ptr.dref()->SetMaxUsage(user1);
        else  
             delete before_block_ptr.dref();
    }
    if (!after_block_ptr.IsNull()) {
        user2 = after_block_ptr.dref()->GetMaxUsage() - 1;
        if (user2 > 0)
           after_block_ptr.dref()->SetMaxUsage(user2);
        else
             delete after_block_ptr.dref();  
    }
    TR_DEBUG2(TRIGGER, BIT_11,0,"End ~EV_TriggerRow(),before block usage=%d,after block usage = %d",user1,user2);
}

EVO_Trigger::EVO_Trigger(const char *name)
  : BaseSymbol(name,EV_TRIGGER),
    TriggerArray(BASE_SYMBOL_SHMINFO)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG1(TRIGGER, BIT_1,0,"Enter EVO_Trigger::EVO_Trigger(),this=%08x",this);
    MaxRows = 0;
    Comments.SetNull();
    
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();

    TR_DEBUG0(TRIGGER, BIT_1,0,"End EVO_Trigger::EVO_Trigger()");
}

EVO_Trigger::EVO_Trigger()
  : BaseSymbol(EV_TRIGGER),
    TriggerArray(BASE_SYMBOL_SHMINFO)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG1(TRIGGER, BIT_1,0,"Enter EVO_Trigger::EVO_Trigger(),this=%08x",this);
    MaxRows = 0;
    Comments.SetNull();
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EVO_Trigger::EVO_Trigger()");
}

EVO_Trigger::
EVO_Trigger(const EVO_Trigger &trigger) :
	BaseSymbol(trigger),
	MaxRows(trigger.MaxRows),
	Comments(trigger.Comments, BASE_SYMBOL_SHMINFO),
	TriggerArray(trigger.TriggerArray, this, BASE_SYMBOL_SHMINFO)
{
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EVO_Trigger::EVO_Trigger()");
}

int EVO_Trigger::GetMaxRows() 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG1(TRIGGER, BIT_1,0,"Enter EVO_Trigger::GetMaxRows(),this=%08x",this);
    TR_DEBUG1(TRIGGER, BIT_1,0,"End EVO_Trigger::GetMaxRows(),return max_row=%d",MaxRows);
    return MaxRows;
}

char *EVO_Trigger::GetComments()
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    return (char *)Comments;
}

void EVO_Trigger::SetComments(const char *comments)
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    Comments.strcpy(comments, BASE_SYMBOL_SHMINFO);
    QueueEvent();
}


    
// Create a new TriggerRow at row position
void EVO_Trigger::InsertTriggerRow(int row) 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG2(TRIGGER, BIT_1,0,"Enter EVO_Trigger::InsertTriggerRow(row=%d),this=%08x",
              row,this);
    EV_TriggerRow *new_row = new(BASE_SHARED_SHMINFO) EV_TriggerRow(this);
    if (row > MaxRows) row = MaxRows;
    if (row < MaxRows)
      if ( row != 0 )
	{
	  for (int ii = MaxRows; ii > row; ii--)
	    TriggerArray[ii] = TriggerArray[ii-1];
	}
      else //LTXtr12732 Trigger tool crashes when insert row from first row.
	{
	  TR_DEBUG2(TRIGGER, BIT_1,0,"Enter EVO_Trigger::InsertTriggerRow(row=%d),this=%08x  row 0 action",
		    row,this);
	  for (int ii = MaxRows; ii >= 1; ii--)
	    {
	      TriggerArray[ii] = TriggerArray[ii-1];
	    }
	}

    MaxRows++;
    TriggerArray[row] = *new_row;
    TR_DEBUG1(TRIGGER, BIT_1,0,"End EVO_Trigger::InsertTriggerRow(),create new row=%08x",
        new_row);
}

EV_TriggerRow *EVO_Trigger::GetTriggerRow(int row)     // To get the trigger data 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG2(TRIGGER, BIT_1,0,"Enter EVO_Trigger::GetTriggerRow(row=%d),this=%08x",
              row,this);
    TR_DEBUG1(TRIGGER, BIT_1,0,"End EVO_Trigger::GetTriggerRow(),return %08x",TriggerArray[row].dref());
    return TriggerArray[row].dref();
}

EVO_Trigger::~EVO_Trigger() 
{
    tr_assert (this != NULL);
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
   
    TR_DEBUG0(TRIGGER, BIT_1,0,"Enter EVO_Trigger::~EVO_Trigger()");
    if (!Comments.IsNull()) Comments.free();
    for (int ii = 0; ii < MaxRows; ii++)
        delete TriggerArray[ii].dref();
    Notify(EV_TRIGGER,1,-1,-1);   // 1 means this object is deleted
    TR_DEBUG0(TRIGGER, BIT_1,0,"End EVO_Trigger::~EVO_Trigger()");
}


void EVO_Trigger::DebugDump__vtl(FILE *file, unsigned int /*  indent  */, const char*)
const
{
	fprintf(file,"FILE:%s ID:%s\n", EV_NS("Uknown" ),EV_NS(Id()));
}



