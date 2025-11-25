#ifndef TRIGGER_HXX
#define TRIGGER_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: trigger.hxx

	Created: Don Organ, April 16, 1990
                 Ivy Chow, Aug. 27, 1990

	Purpose: Enabling mechanism for run-time determine of breakpoint
		datalog and other conditions.

        History:
              I.C.   Dec. 5, 1990 - Major change due to new Trigger Tool design. 
 ***************************************************************************/

#include <stdio.h>

#include <shmem_struct.h>

#include <expr.hxx>
#include <BaseSharedObject.hxx>
#include <trigger.h>

#include <array_typedefs.hxx>
class EV_TriggerBlock;
class EV_TriggerAction;

    
/*---------------------------------------------------------------------------------
	class ev_trigger
   This class is the basic element in the Before_array and After_array. These two
   arrays reside in the TestProg object and are executed by tester driver routines and
   some other enVision internal routines to evaluate the qualifier expression, and
   execute trigger actions if the qualifier returns TRUE value.
  ---------------------------------------------------------------------------------*/
class ev_trigger {
    private:
	boolean             trigger_flag;      // TRUE - active trigger, 
                                               // FALSE - inactive trigger.
        EV_TRIG_TYPE        trigger_type;      // BEFORE or AFTER
        EV_TriggerBlockPtr  trigger_block_ptr; // trigger_block is a 4gl BaseSharedObject 
                                               // containing qualifier and action list 
	EV_TRIG_BIT_FIELD ProcessTrigger ();
        // log_id is passed by the caller so that the trigger action knows which routine
        // needs to do datalog, break or trace.
        // dfilter is the global datalog filter which is set by the user through the 
        // operator tool.
        // bfilter is the global break filter which is set by the user through the
        // operator tool.
        // ProcessTrigger is responsible to execute datalog,break,trace or expression

     public:
        ev_trigger();
        ev_trigger(EV_TRIG_TYPE trig_type);        // set Before or After

        void    SetType(EV_TRIG_TYPE trig_type);   // Before,After
        void    SetFlag(boolean trig_flag);        // TRUE - active trigger, 
                                                   // FALSE - inactive
        boolean GetFlag();
        void    AddLink(EV_TriggerBlock *trig_block_p);
        void    MergeLink(EV_TriggerBlock *block);
	void    reset_trigger ();
	EV_TRIG_BIT_FIELD CheckTrigger ()  {
             return (trigger_flag ? ProcessTrigger() : EV_DO_NOTHING);
        }
	int     AddAction (EV_TRIG_ACTION_TYPE action_type, const ExprPtr &data = ExprPtr::SHMNULL());
                     // Add an action to the action_list
	int     AddAction (char *expression); 
                                            //  Action is an expression 
	EV_TriggerActionPtr GetAction (int index); 
                     // Get an action from the action_list with the indexth element.
};				     //   Class ev_trigger 

    
/*---------------------------------------------
        class EV_TriggerAction
   Used in the class EV_TriggerBlock.
  --------------------------------------------*/
class EV_TriggerAction : public BaseSharedObject 
{
    private:
	EV_TRIG_ACTION_TYPE  TrigAction;
    public:
        EV_TriggerAction () {};
        EV_TriggerAction(EV_TRIG_ACTION_TYPE action_enum_type);
        EV_TriggerAction(const EV_TriggerAction &action);
        EV_TRIG_ACTION_TYPE GetTrigAction();
        void Save(FILE *f, int indent);
        ~EV_TriggerAction();
};
 
 
/*---------------------------------------------
        class EV_TrigDlogAction
   Variety of EV_TriggerAction.
  ---------------------------------------------*/
class EV_TrigDlogAction : public EV_TriggerAction
{
    public:

		EV_TrigDlogAction(const EV_TrigDlogAction &action) :
			EV_TriggerAction(action)
		{
		}
        EV_TrigDlogAction(){};
        ~EV_TrigDlogAction(){};
};

/*---------------------------------------------
        class EV_TrigExprAction
   Variety of EV_TriggerAction.
  ---------------------------------------------*/
class EV_TrigExprAction : public EV_TriggerAction
{
    private:
        ExprPtr TrigExpr;

    public:
        EV_TrigExprAction(const ExprPtr &data);
        EV_TrigExprAction(const EV_TrigExprAction &action, BaseSymbol *parent);
        char *GetExprString();
        char *GetExprValue();
        void ExecExpr();
        TransCounter64 GetTransactionCount()  {
             return TrigExpr.dref()->GetTransactionCount();
             }
        void Save(FILE *f,int indent);
        ~EV_TrigExprAction();
};


/*---------------------------------------------
        class EV_TriggerActionList
  --------------------------------------------*/
class EV_TriggerActionList : public EV_TriggerActionArray 
{
    public:
	EV_TriggerActionList(const ev_ShmDebugInfo &debugInfo,
			     int step_size = 1, int start_size = 0);
	 	EV_TriggerActionList(const EV_TriggerActionList &list, BaseSymbol *parent, 
			     const ev_ShmDebugInfo &debugInfo);
  
};

    

/*------------------------------------------------------------------------------
        class EV_TriggerBlock
   Each EV_TriggerBlock contains a qualifier and an array of trigger actions.
   The qualifier is a boolean expression to determine whether the trigger actions 
   should be executed.  TriggerBlock is created by its object container EVO_Triggers.
   EVO_Triggers is created by the user through the Trigger Tool. The trigger block
   is deleted by EVO_Triggers also.  Once the user creates a EVO_Triggers row,
   information will go to the Before_array and After_array in the TestProg object.
   These arrays then is utilized by the internal driver routines to call
   trigger actions.
  -----------------------------------------------------------------------------*/
class EV_TriggerBlock : public BaseSharedObject
/*
 *      This class contains qualifier and action list for the class ev_trigger.
 *      EV_TRIGGER is the 4gl ev_type.
 */
{
    private:
        int     usage;     // total number of pointers pointing to this block 
        BaseSymbolPtr parent;
        Expr    Qualifier;
        EV_TriggerActionList ActionList;
    public:
        EV_TriggerBlock(BaseSymbol *ptr);    // constructor
		EV_TriggerBlock(const EV_TriggerBlock &block, BaseSymbol *parent);
        EV_TriggerBlock(BaseSymbolPtr &parent);    // constructor

        int     GetMaxUsage();
        void    SetMaxUsage(int max);
        void    IncrementMaxUsage(int inc);
        TransCounter64 GetTransactionCount() {
                return Qualifier.GetTransactionCount();
                }
	boolean GetQualifierValue ();
	boolean SetQualifier (const char *expression);
	void    ResetQualifier ();
        EV_TriggerActionList *GetActionList() {return &ActionList; } 
        void Save(FILE *f, int indent);
        ~EV_TriggerBlock();             // destructor  

}; /* class trigger_block */

class EV_TriggerSet
  : public BaseSharedObject
{
  public:
    EV_TriggerSet(const char* name);

    ~EV_TriggerSet();
       
    ev_trigger& GetBefore() { return Before; }
    ev_trigger& GetAfter() { return After; }
    const char* GetName() const { return Name; }
  private:
    sm_chrptr Name;
    ev_trigger Before;
    ev_trigger After;

			// Not implemented
    EV_TriggerSet();
    EV_TriggerSet(const EV_TriggerSet&);
    const EV_TriggerSet& operator=(const EV_TriggerSet&);
};


#endif
