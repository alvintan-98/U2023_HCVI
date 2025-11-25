#ifndef EVO_TRIGGER_HXX
#define EVO_TRIGGER_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: EVO_Trigger.hxx

	Created: Ivy Chow    Dec. 6, 1990

	Purpose: This file defines a BaseSymbol object EVO_Trigger.  This class
                 serves as a container of a user defined trigger definitions.
                 A trigger definition is organized as a BaseSharedObject
                 EV_TriggerRow, which is ono to one correspondence to the row
                 that the user creates on the Trigger Tool.

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
		<Short entry for each revision, initials, date and nature of change>

 ***************************************************************************/

#include <trigger.hxx>
#include <symtab.hxx>

#include <array_typedefs.hxx>
/* This class definition is used by the class EV_TriggerRow; it is selected by the user
   at the first column on the Trigger Tool.
*/
#define FIRST_BEFORE_COL 1      // This number is related to Trigger Tool design,
                                // currently, the first action column is 1

enum EV_TRIG_CLASS_TY {
    EV_TRIG_UNKNOWN_CLASS,
    EV_TRIG_OBJECT_CLASS,        // flow,device,test objects
    EV_TRIG_RTLS_CLASS,          // rtls library routines
    EV_TRIG_EVENT_CLASS,         // datalog events
    EV_TRIG_TESTN_CLASS,         // test numbers
    EV_TRIG_TESTMETHOD_CLASS,    // test methods
    EV_TRIG_ETIC_CLASS           // etics 1-13-95 VG
};  //  NOTE !!!! when adding/deleting items also change EVTrigClass[] in aio_trigger.cxx

enum EV_TRIG_INDEX_TY {
    TRIG_UNDECIDE,
    TRIG_TOP,
    TRIG_TOP_BOTTOM,
    TRIG_BETWEEN,
    TRIG_BOTTOM
};

class EV_TriggerRow : public BaseSharedObject
{
    private:

    EV_TRIG_CLASS_TY      trig_class_type;       // object,rtls,events,or test #
    int                   item_index;            // statement_id or some other indexes
    int                   obj_position;          // index in object's ev_trigger array
    sm_chrptr             obj_name;              // named object to have trigger
    boolean               active_state;          // TRUE - active, FALSE - inactive
    int                   index;                 // where I am in the block of items shared
    BaseSymbolPtr               parent;                // parent pointer for expr actions
    int                   first_after_col;       // first col for "after" actions.
    EV_TriggerBlockPtr    before_block_ptr;      // trigger block for "before" events.
    EV_TriggerBlockPtr    after_block_ptr;       // trigger block for "after" events.

    public:
                     EV_TriggerRow(BaseSymbol *ptr);  // ptr is the parent(i.e. EVO_Trigger) pointer
                     EV_TriggerRow(const EV_TriggerRow &row, BaseSymbol *parent);
    void             SetClassType(EV_TRIG_CLASS_TY class_type);
    EV_TRIG_CLASS_TY GetClassType();
    void             SetItem(int item);
    int              GetItem();
    void             SetObjPosition(int pos);
    void             SetObjectName(const char *name);
    char            *GetObjectName();
    void             SetState(boolean trig_state);
    boolean          GetState();
    void             SetIndex(EV_TRIG_INDEX_TY where);
    int              GetMaxItems();
    void             IncMaxItems(int inc);
    int              GetFirstAfterCol() { return first_after_col; }
    void             SetTriggerBlock(EV_TRIG_TYPE trig_type, 
                                     EV_TriggerBlockPtr block_ptr);
    EV_TriggerBlockPtr& GetTriggerBlock(EV_TRIG_TYPE trig_type);  // trig_type tells before
                                                                 // or after
    void             SetQualifierStr(const char *str); // used in both trigger blocks
    TransCounter64   GetTransactionCount() {
                     if (!before_block_ptr.IsNull())
                        return before_block_ptr.dref()->GetTransactionCount();
                     else return 0;
                     }
    void             InsertBeforeAction(EV_TRIG_ACTION_TYPE action_type,
                                  int position, const ExprPtr &data = ExprPtr::SHMNULL());
    void             InsertBeforeAction(const char *expr,int position);
    void             InsertAfterAction(EV_TRIG_ACTION_TYPE action_type,
                                 int position, const ExprPtr &data = ExprPtr::SHMNULL());
    void             InsertAfterAction(const char *expr,int position);
          // Action can be expr or base type
          // Caller needs to get the action record, check the type,then get the data
    void             Save(FILE *f, int indent);
                    ~EV_TriggerRow();
};


class EVO_Trigger : public BaseSymbol
{
    private:
        int                MaxRows;                    // Maximum index of the array
        sm_chrptr          Comments;
        EV_TriggerRowArray TriggerArray;

	virtual void DebugDump__vtl(FILE *file = stderr, unsigned int indent = 0, const char* selector = NULL) const;

    public :   
                           EVO_Trigger(const char *name);
                           EVO_Trigger();
                           EVO_Trigger(const EVO_Trigger &);
        int                GetMaxRows();
        char               *GetComments();
        void               SetComments(const char *comments);
        void               InsertTriggerRow(int row);  // Create a new TriggerRow 
                                                       // at row position
        EV_TriggerRow      *GetTriggerRow(int row);    // To get the trigger data
                           ~EVO_Trigger();
};

#endif
