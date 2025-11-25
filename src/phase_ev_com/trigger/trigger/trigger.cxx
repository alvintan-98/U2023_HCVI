/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: trigger.cxx - Implementation of the trigger class.

	Created: Don Organ - April 4, 1990
                 Ivy Chow - Aug. 3, 1990

        History: 
                 I.C. Dec. 5, 1990 - Major change due to new Trigger Tool Design.
 ***************************************************************************/

#include "TestProg.hxx"


/****************************************************************************
			Class EV_TRIGGER_ACTION
 ***************************************************************************/

/*---------------------------------------------------------
	EV_TriggerAction::EV_TriggerAction()
  ---------------------------------------------------------*/
EV_TriggerAction::EV_TriggerAction (EV_TRIG_ACTION_TYPE new_action): BaseSharedObject()
{

    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter EV_TriggerAction::EV_TriggerAction(action=%d)",
	       new_action );
    TrigAction = new_action;
    TR_DEBUG0 (TRIGGER, BIT_0, 0, "End EV_TriggerAction::EV_TriggerAction()");
}

/*---------------------------------------------------------
	EV_TriggerAction::EV_TriggerAction()
  ---------------------------------------------------------*/
EV_TriggerAction::
EV_TriggerAction(const EV_TriggerAction &action) : 
	BaseSharedObject(), TrigAction(action.TrigAction)
{
}

/*---------------------------------------------------------------
         EV_TriggerAction::GetTrigAction()
  --------------------------------------------------------------*/
EV_TRIG_ACTION_TYPE
EV_TriggerAction::
GetTrigAction()
{
    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter EV_TriggerAction::GetTrigAction(),this=%08x",
               this);
    tr_assert(this != NULL);
    TR_DEBUG1 (TRIGGER, BIT_0, 0, "End EV_TriggerAction::GetTrigAction(),return %d",
               TrigAction);
    return TrigAction;
}

/*---------------------------------------------------------------
	EV_TriggerAction::~EV_TriggerAction()
  --------------------------------------------------------------*/
EV_TriggerAction::
~EV_TriggerAction()
{
    TR_DEBUG1(TRIGGER,BIT_11,0,"In ~EV_TriggerAction, action %d deleted\n",
           TrigAction);
}
            
/***************************************************************************
                        Class EV_TrigExprAction
 **************************************************************************/

/*--------------------------------------------------------------
         EV_TrigExprAction::EV_TrigExprAction()
  -------------------------------------------------------------*/
EV_TrigExprAction::EV_TrigExprAction(const ExprPtr &data) : EV_TriggerAction(EV_TRIG_EXEC_EXPRESSION)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter EV_TrigExprAction::constructor,this=%08x",
                this);
    tr_assert (this != NULL);
    TR_DEBUG1 (TRIGGER,BIT_1,0,"In EV_TrigExprAction::constructor,data.dref()=%08x",
                   data.dref());
    TrigExpr = data; 
    TR_DEBUG1 (TRIGGER,BIT_1,0,"TrigExpr.dref() =  %08x\n",TrigExpr.dref());
    TR_DEBUG0 (TRIGGER, BIT_0, 0, "End EV_TriExprAction::constructor");
}

/*--------------------------------------------------------------
         EV_TrigExprAction::EV_TrigExprAction(const EV_TrigExprAction &action, BaseSymbol *parent)
  -------------------------------------------------------------*/
EV_TrigExprAction::EV_TrigExprAction(const EV_TrigExprAction &action, BaseSymbol *parent) 
                  : EV_TriggerAction(action)
{
      TrigExpr = *new(BASE_SHARED_SHMINFO) Expr(*action.TrigExpr.dref(), parent);
}

/*-------------------------------------------------------------
         EV_TrigExprAction::GetExprAction()
  ------------------------------------------------------------*/
char *
EV_TrigExprAction::
GetExprString()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter EV_TrigExprString::GetExprAction,this=%08x",
                this);
    tr_assert (this != NULL);
    char *result = (char *)TrigExpr.dref()->GetString();
    TR_DEBUG1 (TRIGGER, BIT_0, 0, "End EV_TrigExprString::GetExprAction(),action = %s",result);
    return result;
}

/*-------------------------------------------------------------
         EV_TrigExprAction::GetExprValue()
  ------------------------------------------------------------*/
char *
EV_TrigExprAction::
GetExprValue()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter EV_TrigExprAction::GetExprValue(),this=%08x",
                this);
    tr_assert (this != NULL);
    char *result = (char *)(TrigExpr.dref()->GetValue(NATURAL_FORMAT));
    TR_DEBUG1 (TRIGGER, BIT_0, 0, "End EV_TrigExprAction::GetExprValue(),value=%s",result);
    return result;
}

/*-------------------------------------------------------------
         EV_TrigExprAction::ExecExpr()
  ------------------------------------------------------------*/
void 
EV_TrigExprAction::
ExecExpr()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter EV_TrigExprAction::ExecExpr(),this=%08x",
                this);
    tr_assert (this != NULL);
    TrigExpr.dref()->GetValue();
    TR_DEBUG0 (TRIGGER, BIT_0, 0, "End EV_TrigExprAction::ExecExpr()");
}

/*-------------------------------------------------------------
         EV_TrigExprAction::~EV_TrigExprAction()
  ------------------------------------------------------------*/
EV_TrigExprAction::~EV_TrigExprAction()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter EV_TrigExprActiond::destructor,this=%08x",
                this);
    tr_assert (this != NULL);
    TR_DEBUG0 (TRIGGER, BIT_0, 0, "End EV_TriExprAction::destructor");
}

/***************************************************************************
                        Class EV_TriggerBlock
 **************************************************************************/


/*-----------------------------------------------------------------
       EV_TriggerBlock::EV_TriggerBlock()  constructor
  ----------------------------------------------------------------*/
EV_TriggerBlock::
EV_TriggerBlock(BaseSymbol *ptr) : BaseSharedObject(), ActionList(BASE_SHARED_SHMINFO)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG0 (TRIGGER, BIT_0, 0, "Enter EV_TriggerBlock::EV_TriggerBlock()");
    usage = 0;
    parent = *ptr;
    Qualifier.SetBasePointer(*ptr);
    Qualifier.FixType(EXPR_BOOLEAN);
    Qualifier.Change("TRUE"); /* Set the initial value */
    TR_DEBUG0 (TRIGGER, BIT_0, 0, "End EV_TriggerBlock::EV_TriggerBlock()");
}

/*-----------------------------------------------------------------
       EV_TriggerBlock::EV_TriggerBlock()  constructor
  ----------------------------------------------------------------*/
EV_TriggerBlock::
EV_TriggerBlock(BaseSymbolPtr &ptr) : BaseSharedObject(), ActionList(BASE_SHARED_SHMINFO)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG0 (TRIGGER, BIT_0, 0, "Enter EV_TriggerBlock::EV_TriggerBlock()");
    usage = 0;
    parent = ptr;
    Qualifier.SetBasePointer(ptr);
    Qualifier.FixType(EXPR_BOOLEAN);
    Qualifier.Change("TRUE"); /* Set the initial value */
    TR_DEBUG0 (TRIGGER, BIT_0, 0, "End EV_TriggerBlock::EV_TriggerBlock()");
}

/*-----------------------------------------------------------------
       EV_TriggerBlock::EV_TriggerBlock()  constructor
  ----------------------------------------------------------------*/
EV_TriggerBlock::
EV_TriggerBlock(const EV_TriggerBlock &block, BaseSymbol *ptr)
  : BaseSharedObject(), usage(0), parent(*ptr), Qualifier(block.Qualifier,*ptr),
    ActionList(block.ActionList,ptr, BASE_SHARED_SHMINFO)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG0 (TRIGGER, BIT_0, 0, "Enter EV_TriggerBlock::EV_TriggerBlock()");
    TR_DEBUG0 (TRIGGER, BIT_0, 0, "End EV_TriggerBlock::EV_TriggerBlock()");
}

int EV_TriggerBlock::
GetMaxUsage()
{
    return usage;
}

void EV_TriggerBlock::
SetMaxUsage(int max_index)
{
    usage = max_index;
}

void EV_TriggerBlock::
IncrementMaxUsage(int increment)
{
    usage = usage + increment;
}

/*-----------------------------------------------------------------
       EV_TriggerBlock::GetQualifierValue 
  ----------------------------------------------------------------*/

boolean 
EV_TriggerBlock::
GetQualifierValue()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter EV_TriggerBlock::GetQualifierValue(),this=%08x",this);
    tr_assert (this != NULL);
    boolean b = (boolean)Qualifier.GetValue();
    TR_DEBUG1 (TRIGGER, BIT_0, 0, "End EV_TriggerBlock::GetQualifierValue(),value = %d",b);
    return b;
}

/*-----------------------------------------------------------------
       EV_TriggerBlock::SetQualifier(char *expression) 
  ----------------------------------------------------------------*/

boolean
EV_TriggerBlock::
SetQualifier(const char *expression)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
        boolean result;
    
    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter EV_TriggerBlock::SetQualifier(),this=%08x",this);
    tr_assert (this != NULL);

    if (expression == NULL)
        result = Qualifier.Change ("TRUE");
    else result = Qualifier.Change(expression);
    TR_DEBUG1 (TRIGGER, BIT_0, 0, "End EV_TriggerBlock::SetQualifier(),result=%d",result);
    return result;
}

/*-----------------------------------------------------------------
       EV_TriggerBlock::~EV_TriggerBlock()  destructor
  ----------------------------------------------------------------*/
EV_TriggerBlock::
~EV_TriggerBlock()  
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    

    TR_DEBUG1 (TRIGGER, BIT_11, 0, "Enter EV_TriggerBlock::~EV_TriggerBlock(),this=%08x",this);
    tr_assert(this != NULL);
    // delete ActionList
    int size = ActionList.GetSize();
    TR_DEBUG1 (TRIGGER, BIT_1, 0, "In EV_TriggerBlock::~EV_TriggerBlock() delete %d trigger actions",size);
    for (int i = 0; i < size; i++)  {
        EV_TriggerAction *action = ActionList[i].dref();
        if (action != NULL)  delete action;
    }
    TR_DEBUG0 (TRIGGER, BIT_11, 0, "End EV_TriggerBlock::~EV_TriggerBlock()");
}

/***************************************************************************
			Class EV_TRIGGER
 **************************************************************************/


/*-------------------------------------------
	ev_trigger:: constructor()
  -------------------------------------------*/
ev_trigger::
ev_trigger (EV_TRIG_TYPE trig_type)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG2 (TRIGGER, BIT_10, 0, "Enter ev_trigger::constructor(),this=%08x,trig_type= %d",this,trig_type);
    tr_assert (this != NULL);
    trigger_flag = FALSE;       // inactive
    trigger_type = trig_type;       // before or after trigger
    trigger_block_ptr.SetNull();    // not allocated  
    TR_DEBUG1 (TRIGGER, BIT_10, 0, "End  ev_trigger::ev_trigger(), this=%08x", this);

}				       /* ev_trigger constructor */
/*-------------------------------------------
	ev_trigger:: constructor()
  -------------------------------------------*/
ev_trigger::
ev_trigger ()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_10, 0, "Enter ev_trigger::constructor(),this=%08x",this);
    tr_assert (this != NULL);
    trigger_flag = FALSE;       // inactive
    trigger_type = EV_TRIG_BEFORE;           // before or after trigger
    trigger_block_ptr.SetNull();    // not allocated  
    TR_DEBUG1 (TRIGGER, BIT_10, 0, "End  ev_trigger::ev_trigger(), this=%08x", this);

}				       /* ev_trigger constructor */

/*-------------------------------------------
	ev_trigger:: SetType()
  -------------------------------------------*/
void
ev_trigger::
SetType (EV_TRIG_TYPE trig_type)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter ev_trigger::SetType,this=%08x",this);
    tr_assert(this != NULL);
    trigger_type = trig_type;       
    TR_DEBUG0 (TRIGGER, BIT_0, 0, "End  ev_trigger::SetType");

}

/*-------------------------------------------
	ev_trigger:: SetFlag()
  -------------------------------------------*/
void
ev_trigger::
SetFlag (boolean trig_flag)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter ev_trigger::SetFlag(),this=%08x",this);
    tr_assert(this != NULL);
    trigger_flag = trig_flag;       
    TR_DEBUG0 (TRIGGER, BIT_0, 0, "End  ev_trigger::SetFlag");

}

/*-----------------------------------------------
        ev_trigger::AddLink()
  ----------------------------------------------*/
void
ev_trigger::
AddLink(EV_TriggerBlock *trig_block_p)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter ev_trigger::AddLink(),this=%08x",this);
    tr_assert(this != NULL);
    if (trig_block_p == NULL) return;
    if (trigger_block_ptr.IsNull())
        trigger_block_ptr = *trig_block_p;
    else MergeLink(trig_block_p);
    TR_DEBUG0 (TRIGGER, BIT_0, 0, "End  ev_trigger::AddLink");
}
    
/*-------------------------------------------------
        ev_trigger::MergeLink()
  ------------------------------------------------*/
void
ev_trigger::
MergeLink(EV_TriggerBlock *block)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    tr_assert(this != NULL);
    if (block == NULL) return;
    if (trigger_block_ptr.IsNull()) {
       AddLink(block);
       return;
    }
    EV_TriggerActionList *list = trigger_block_ptr.dref()->GetActionList();
    EV_TriggerActionList *merge_list = block->GetActionList();
    int size = list->LargestDefined() + 1;
    int m_size = merge_list->LargestDefined() + 1;
    if (m_size <= 0) return;
    for (int i = 0; i < m_size; i++)  {
       if (!(*merge_list)[i].IsNull())  {
           EV_TriggerAction *m_action = (*merge_list)[i].dref();
           EV_TRIG_ACTION_TYPE add_action = m_action->GetTrigAction();
           // if add_action is not found in list, then add it to list
           int jj;
           char *add_expr = NULL;

           for ( jj = 0; jj < size; jj++)  {
               EV_TriggerAction *action = (*list)[jj].dref();
               EV_TRIG_ACTION_TYPE tt = action->GetTrigAction();
               if (add_action == tt)  {
                  if (add_action == EV_TRIG_EXEC_EXPRESSION) {
    EV_TrigExprAction *m_expr = (EV_TrigExprAction *)((*merge_list)[i].dref());
    EV_TrigExprAction *expr = (EV_TrigExprAction *)((*list)[jj].dref());
    add_expr = m_expr->GetExprString();
    char *str = expr->GetExprString();
    if ((add_expr != NULL) && (str != NULL) &&
       (strcmp(add_expr,str) == 0)) break;
              // found the match
                  }
                  else break;    // found the match   
               }
           }
           if (jj >= size)  {   // no match
               if (add_action != EV_TRIG_EXEC_EXPRESSION)
                  AddAction(add_action);
               else AddAction(add_expr);
           }
       }
    } 
} 
    
     
/*------------------------------------------------------------------------------
	ev_trigger::reset_trigger() : reset trigger flag, trigger_block_ptr.
  ------------------------------------------------------------------------------*/
void
ev_trigger::
reset_trigger ()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Enter ev_trigger::delete_trigger() this=%08x", this);
    tr_assert(this != NULL);
    trigger_flag = FALSE;
    trigger_block_ptr.SetNull(); 
    TR_DEBUG1 (TRIGGER, BIT_0, 0, "Exit  ev_trigger::delete_trigger() this=%08x", this);
}

/*---------------------------------------------------------------------------------
     CheckTrigger() : When trigger_flag is active or any global flag is on
     Return true when datalog is needed, else return false.
  --------------------------------------------------------------------------------*/
/*
 EV_TRIG_BIT_FIELD
ev_trigger::
CheckTrigger () 
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    EV_FILTER_TYPE dfilter,bfilter,tfilter;
    EV_TRIG_BIT_FIELD trig_bits;

    TR_DEBUG1(TRIGGER, BIT_0,0,"Enter CheckTrigger():trigger_flag=%d",
                               trigger_flag);
    tr_assert(this != NULL);
    trig_bits = 0;
    bfilter = EV_CURTP->GetBreakFilter();
    tfilter = EV_CURTP->GetTraceFilter();
    // Handle break global flags
    if ((bfilter == EV_FILTER_ON) || (bfilter == EV_FILTER_FAIL_ONLY)) 
        trig_bits |= (EV_DO_BREAKPOINT | EV_DO_BREAKPOINT_DURING);
    if (bfilter == EV_FILTER_FAIL_ONLY)
        trig_bits |= EV_BREAK_FAIL_ONLY;
 
    if (tfilter == EV_FILTER_ON)
        trig_bits |= EV_DO_TRACE;

    if (trigger_type == EV_TRIG_BEFORE)  {
        dfilter = EV_CURTP->GetDlogFilter();
        TR_DEBUG4(TRIGGER, BIT_0,0,"In CheckTrigger():trigger_type=%d,dfilter=%d,bfilter=%d,tfilter=%d",
                   trigger_type,dfilter,bfilter,tfilter);
        if ((dfilter == EV_FILTER_ON) || (dfilter == EV_FILTER_FAIL_ONLY))  
            trig_bits |= EV_DO_DLOG;
        if (dfilter == EV_FILTER_FAIL_ONLY)
            trig_bits |= EV_DLOG_FAIL_ONLY;

        if (trigger_flag == TRUE)
            ProcessTrigger(&trig_bits,dfilter,bfilter);
    }
    else if (trigger_type == EV_TRIG_AFTER)  {
        dfilter = EV_FILTER_OFF;
        if (trigger_flag == TRUE)
            ProcessTrigger(&trig_bits,dfilter,bfilter);
    }
    TR_DEBUG1(TRIGGER, BIT_0,0,"End CheckTrigger(),return %d",trig_bits);
    return(trig_bits);
}
*/

/*-------------------------------------------
	ev_trigger::ProcessTrigger()
   Returns trigger bits.
  -------------------------------------------*/
EV_TRIG_BIT_FIELD  ev_trigger::
ProcessTrigger () 
{
   // tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    boolean qualifier;
    EV_FILTER_TYPE bfilter, tfilter, ofilter;
    EV_TRIG_BIT_FIELD trig_bits;

    TR_DEBUG0 (TRIGGER, BIT_0, 0, "Enter ev_trigger::ProcessTrigger()");
    tr_assert(this != NULL);
    qualifier = FALSE;
    bfilter = EV_CURTP->GetBreakFilter();
    tfilter = EV_CURTP->GetTraceFilter();
    ofilter = EV_CURTP->GetFailOverRideFilter();
    EV_TRIG_BIT_FIELD global_bits = EV_CURTP -> GetGlobalBits ();
    trig_bits = EV_TRIG_BIT_FIELD(0);
    // Process trigger_block information
    if (!trigger_block_ptr.IsNull()) {
       EV_TriggerBlock *p = trigger_block_ptr.dref();
       qualifier = p -> GetQualifierValue ();
       /* start to walk through the action list */
       if (qualifier == TRUE)  {
       EV_TriggerActionList *action_list = p->GetActionList();
       int size = action_list->LargestDefined() + 1;
       for (int i = 0; i < size; i++)  {
          if (!(*action_list)[i].IsNull())  {
              EV_TriggerAction *action = (*action_list)[i].dref();
              switch(action->GetTrigAction())  {
              case EV_TRIG_DATALOG:
                   if (global_bits & EV_DLOG_DO_TRIG)
			trig_bits = EV_TRIG_BIT_FIELD(trig_bits | EV_DO_DLOG | EV_DLOG_ON_ALL);
                   break;
              case EV_TRIG_BREAKPOINT:
                   if (bfilter == EV_FILTER_AS_TRIG)
						trig_bits = EV_TRIG_BIT_FIELD(trig_bits | EV_DO_BREAKPOINT);
                   break;
              case EV_TRIG_BREAKDURING:
                   if (bfilter == EV_FILTER_AS_TRIG)
						trig_bits = EV_TRIG_BIT_FIELD(trig_bits | EV_DO_BREAKPOINT_DURING);
                   break;
              case EV_TRIG_TRACE_ON:
                   if (tfilter == EV_FILTER_AS_TRIG) {
                      EV_CURTP->SetGlobalBits(EV_TRIG_BIT_FIELD(EV_CURTP->GetGlobalBits() | EV_DO_TRACE));
						trig_bits = EV_TRIG_BIT_FIELD(trig_bits | EV_DO_TRACE);
                   }
                   break;
              case EV_TRIG_TRACE_OFF:
                   if (tfilter == EV_FILTER_AS_TRIG) {
                      EV_CURTP->SetGlobalBits(EV_TRIG_BIT_FIELD(EV_CURTP->GetGlobalBits() & (~EV_DO_TRACE)));
						trig_bits = EV_TRIG_BIT_FIELD(trig_bits & ~EV_DO_TRACE);
                   }
                   break;
              case EV_TRIG_TRACE_LOCAL:
                   if (tfilter == EV_FILTER_AS_TRIG)
						trig_bits = EV_TRIG_BIT_FIELD(trig_bits | EV_DO_TRACE);
                   break;
              case EV_TRIG_EXEC_EXPRESSION:
                   {
                   EV_TrigExprAction *expr_action = (EV_TrigExprAction *)((*action_list)[i].dref());
                   TR_DEBUG1(TRIGGER,BIT_1,0,"expr_action type is %d",expr_action->GetTrigAction());
                   expr_action->ExecExpr();
                   TR_DEBUG1(TRIGGER,BIT_1,0,"Expr return %s\n",expr_action->GetExprValue());
                   }
                   break;
              case EV_TRIG_EXEC_OBJECT:
                   break;
              case EV_TRIG_OVERRIDE_FAIL:
                   if (ofilter == EV_FILTER_AS_TRIG)
                      trig_bits = EV_TRIG_BIT_FIELD(trig_bits | EV_OVERRIDE_FAIL);
                   break;
              default:

                   TR_DEBUG2(TRIGGER,BIT_1,0,"Trigger: unknown %dth action type %d",i,
                                  action->GetTrigAction());
                   break;
              }  //end of switch 
           }  // end of if
       }   // end of for loop 
       }  // end of if qualifier is true
    }  // end of if trigger block is present 

    TR_DEBUG1(TRIGGER, BIT_0, 0 ,"End of ev_trigger::ProcessTrigger() ret %x)",
              trig_bits);
    return trig_bits;
}



/*-------------------------------------------
	ev_trigger::AddAction()
  -------------------------------------------*/
int ev_trigger::
AddAction (EV_TRIG_ACTION_TYPE action_type, const ExprPtr &data)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    int size;

    TR_DEBUG2 (TRIGGER, BIT_8, 0, "Enter ev_trigger::AddAction(action_type=%d) this=%08x",
	  action_type,this);
    tr_assert(this != NULL);
    tr_assert(!trigger_block_ptr.IsNull());
    EV_TriggerActionList *p = trigger_block_ptr.dref()->GetActionList();
    if (p == NULL)  {
        TR_DEBUG0 (TRIGGER, BIT_0,0,"End ev_trigger::AddAction(),no action list,return -1");
        return(-1);
    }
    /* GetSize() only return the maximum size allocated, I need to find out 
       the maximum index which is not SHMNULL.  */
    int dd = p->GetSize();
    if (dd > 0)  {
        for (size = dd-1; (*p)[size].IsNull(); size--);
        size++;  /* next one is empty, ready to be used */
    }
    else size = 0;
    TR_DEBUG1 (TRIGGER, BIT_8, 0, "ev_trigger::AddAction() new size is %d",size);
    if (action_type == EV_TRIG_EXEC_EXPRESSION)  {
        if (data.IsNull())  {
            TR_DEBUG0 (TRIGGER, BIT_0,0,"End ev_trigger::AddAction(),no data,return -1");
            return (-1);
        }
        //fprintf(stderr,"********((ExprPtr)data).dref()->GetValue()=%g\n",
        //             ((Expr*)data.dref())->GetValue());
        //fprintf(stderr,"%s %d:data %s, %08x\n",__FILE__, __LINE__, 
        //             data.to_cmd_line(), data.dref() );
        EV_TrigExprAction *action = new(BASE_SHMINFO) EV_TrigExprAction((ExprPtr)data);
        (*p)[size] = *action;
    }
    else {
        //EV_TriggerAction *action1 = new EV_TriggerAction(action_type,sizeof(EV_TriggerAction));
        EV_TriggerAction *action1 = new(BASE_SHMINFO) EV_TriggerAction(action_type);
        (*p)[size] = *action1;
    }
    TR_DEBUG0 (TRIGGER, BIT_8,0,"End ev_trigger::AddAction(),return 0");
    return (0);
}				       /* AddAction */


/*-------------------------------------------
	ev_trigger::AddAction()
  -------------------------------------------*/
int ev_trigger::
AddAction (char *expression)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    int result;

    TR_DEBUG2(TRIGGER, BIT_0,0,"Enter ev_trigger::AddAction(%s),this=%08x",expression,this);
    Expr *ee = new(BASE_SHMINFO) Expr();
    if (ee->Change (expression)) {

      //fprintf(stderr,"ee->to_cmd_line()= %s\n",ee->to_cmd_line());
      //fprintf(stderr,"ee->GetShmAddr().to_cmd_line()=%s\n",ee->GetShmAddr().to_cmd_line());
      //fprintf(stderr,"ee->GetShmAddr().dref()->GetValue()=%g\n",
      //           ((Expr*)ee->GetShmAddr().dref())->GetValue());

	result = AddAction (EV_TRIG_EXEC_EXPRESSION, ee->GetExprPtr());
    }
    else {
		delete ee;
                result = -1;
    }
    TR_DEBUG1(TRIGGER, BIT_0,0,"End AddAction(),return %d",result);
    return (result);

}				       /* Add Action */

/*-------------------------------------------
	EV_TriggerActionList::EV_TriggerActionList()
  -------------------------------------------*/
EV_TriggerActionList::
EV_TriggerActionList(const ev_ShmDebugInfo &debugInfo,
			     int step_size , int start_size )
	  : EV_TriggerActionArray(debugInfo, step_size,start_size)
{
}

EV_TriggerActionList::
EV_TriggerActionList(const EV_TriggerActionList &list, BaseSymbol *parent,
		     const ev_ShmDebugInfo &debugInfo)
  : EV_TriggerActionArray(debugInfo, list.GetStepSize(), list.GetSize())
{
	int size = list.GetSize();
	for (int ii = 0; ii < size; ii++) {
		if (!list[ii].IsNull()) {
			//EV_TriggerAction *action = ((EV_TriggerActionList&)list[ii]).dref();  /* list had to be cast for C++3.0 compatability  Neela */
			EV_TriggerAction *action = list[ii].dref();
			if (action) {
				switch(action->GetTrigAction()) {
					case EV_TRIG_DATALOG:
						(*this)[ii] = *new(BASE_SHARED_SHMINFO) EV_TrigDlogAction(*(EV_TrigDlogAction *)action);
						break;
					case EV_TRIG_EXEC_EXPRESSION:
						(*this)[ii] = *new(BASE_SHARED_SHMINFO) EV_TrigExprAction(*(EV_TrigExprAction *)action,parent);
						break;
					case EV_TRIG_EXEC_OBJECT:
					case EV_TRIG_BREAKPOINT:
					case EV_TRIG_BREAKDURING:
					case EV_TRIG_TRACE_ON:
					case EV_TRIG_TRACE_OFF:
					case EV_TRIG_TRACE_LOCAL:
                    case EV_TRIG_OVERRIDE_FAIL:
						(*this)[ii] = *new(BASE_SHARED_SHMINFO) EV_TriggerAction(*action);
						break;
					default:
						tr_assert(0);
				}
			}
		}
	}
}
 
EV_TriggerSet::EV_TriggerSet(const char* name)
		: BaseSharedObject(),
		Name(name, BASE_SHARED_SHMINFO),
		Before(EV_TRIG_BEFORE),
		After(EV_TRIG_AFTER)
{
	Before.reset_trigger();
	After.reset_trigger();
}

EV_TriggerSet::~EV_TriggerSet()
{
	Name.free();
}

