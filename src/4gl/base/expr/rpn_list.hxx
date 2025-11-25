#ifndef RPN_LIST_HXX
#define RPN_LIST_HXX

/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: rpn_list.h

	Created: Don Organ, May 30, 1989
        
        History:
        
        3/11/04   rrvt  Added assignment of input_offset to operator=

 ***************************************************************************/

#include "parse.tab.h"
#include <Mid.hxx>

// LTXun05633 - I moved the RPN_LIST_LENGTH definition to parse.cxx. This is the
// only place it is used. I wanted to derive it from MAX_NUMBER_OF_TOKENS and I
// didn't want to have to include expr_util in this file.

class RpnNode {		       /* This struct is what makes up each element of the RPN list
				          in the expression object. This should contain only the
				          minimum amount of information that is necessary for
				          runtime (because there are several of these structs for
				          each expression that is in shared memory. */
private:

    /* C++ doesn't allow unions to have members that have constructors! (Section 8.5.13 Unions, pg
       283 in Stroustrup). So we use ev_ShmAddr . */
    union {
	double value;		       /* Used only if the token is a constant. */
	struct {		       /* Used on if token is a function */
	    int func_index;	       /* this is the index into the function table. */
	    int parm_count;	       /* Number of parameters for this parameter. */
	} func;
	struct {		       /* Used on if token is a ENUM_CONST */
	    int index;                 /* This is the index into the enum table. */
	    int value;                 /* This is the enum value. */
	} enum_const;
	int pin_index;		       /* Used only if the token is a PIN_xxx. */
	int pat_label_index;	       /* Used only if the token is a PAT_LABEL_xxx. */
    } u;

    // This use to be the first member variable in this class. I moved it here when I
    // discovered that having it before the union, i.e. a double, was causing 8 bytes
    // of padding.... diana, 10/2002
    int token;			       /* I.e. PLUS, MINUS, CONST, VARIABLE, etc. */
    int input_offset;		   /* Offset of token in the input string (for errors) */

    // I need to use the ArrayId class for this so I will have to take it out of the union...
    ev_ArrayId array_index;	       /* Used if token is ARRAY_xxx. */

    /* The BaseSharedObjectPtr below can contain any of the following:
     *   ev_ShmAddr exprptr;   // ExprPtr - used only if token is a symbol. 
     *   ev_ShmAddr strptr;    // Fake sm_chrptr. Used only if the token is a string constant
     *   ev_ShmAddr arrayptr;  // shmptr - used only if token is an array
     *   ev_ShmAddr parameterptr; // shmptr - used only if token is a parameterptr
     *   ev_ShmAddr mid_ptr;  // Used for user functions - points to evm_MethodPtrRec 
     *   ev_ShmAddr shared_mem_ptr; // Fake shmptr for key:offset format - this always
     *     //  pointed to either a EVW_WFCompiler, a EVW_TimingData. or a EVO_Parameter
     * All of these were in the union - For any given rpn node, only one is used, so to
     *  save space, I will use one shmptr to represent them all
     */
    shmptr objectptr;
public:  
    // Added this so the ev_ArrayId constructor won't access shared memory
    RpnNode() : array_index(FALSE) {};

    RpnNode& operator=(const RpnNode &n)
       {
           token = n.token;
           input_offset = n.input_offset;
           u.value = n.u.value;
           array_index = n.array_index;
	   objectptr = n.objectptr;
           return *this;
       };

    // Accessors for all the types
    void SetInputOffset( int off ) { input_offset = off; }
    int GetInputOffset(void) const { return input_offset; }

    void SetTokenType( int ttype ) { token = ttype; }
    int GetTokenType() const { return token; }

    void SetTokenOffset( int toff ) { input_offset = toff; }
    int GetTokenOffset() const { return input_offset; }

    void SetValue( double val ) { u.value = val; }
    double GetValue(void) const { return u.value; }
    double* GetValueRef(void) const { return &((RpnNode*)this)->u.value; }

    void SetPgid( int pgid ) { u.pin_index = pgid; }
    int GetPgid(void) const { return u.pin_index; }

    void SetPlid( int plid ) { u.pat_label_index = plid; }
    int GetPlid(void) const { return u.pat_label_index; }

    void IncrementArrayCount() { array_index.IncrementUsageCount(); };
    void SetArrayId( ev_ArrayId &id ) { array_index = id; }
    ev_ArrayId& GetArrayId() const { return ((RpnNode*)this)->array_index; }

    void SetFunction( int index, int param_count ) { u.func.func_index = index; u.func.parm_count = param_count; }
    int GetFunctionIndex(void) const { return u.func.func_index; }
    int GetFunctionParamCount(void) const { return u.func.parm_count; }

    void SetEnum(int index, int value) { u.enum_const.index = index; u.enum_const.value = value; }
    int GetEnumIndex() const { return u.enum_const.index; }
    int GetEnumValue() const { return u.enum_const.value; }

    void SetExprPtr( Expr *ptr ) { objectptr = ExprPtr( ptr ); }
    void SetExprPtr( Expr &ptr ) { objectptr = ExprPtr( ptr ); }
    void SetExprPtr( ExprPtr &ptr ) { objectptr = ptr; }
    Expr* GetExprPtr(void) const { return ( (ExprPtr*) &objectptr )->dref(); }
    const char* ExprPtrToCommandLine(void) const { return ( (ExprPtr*) &objectptr )->to_cmd_line(); }

    void SetStrPtr( sm_chrptr *ptr ) { objectptr = *ptr; }
    void SetStrPtr( sm_chrptr &ptr ) { objectptr = ptr; }
    sm_chrptr& GetStrPtr(void) const { return *( (sm_chrptr*) &objectptr ); }
    const char* StrPtrToCommandLine(void) const { return ( (sm_chrptr*) &objectptr )->to_cmd_line(); }

    void SetArrayPtr( ev_ArrayOfExpr *ptr ) { objectptr = ev_ArrayOfExprPtr( ptr ); }
    void SetArrayPtr( ev_ArrayOfExpr &ptr ) { objectptr = ev_ArrayOfExprPtr( ptr ); }
    void SetArrayPtr( ev_ArrayOfExprPtr &ptr ) { objectptr = ptr; }
    ev_ArrayOfExpr* GetArrayPtr(void) const { return ( (ev_ArrayOfExprPtr*) &objectptr )->dref(); }

    void SetParameterPtr( EVO_Parameter *ptr ) { objectptr = EVO_ParameterPtr( ptr ); }
    void SetParameterPtr( EVO_Parameter &ptr ) { objectptr = EVO_ParameterPtr( ptr ); }
    void SetParameterPtr( EVO_ParameterPtr &ptr ) { objectptr = ptr; }
    EVO_Parameter* GetParameterPtr(void) const { return ( (EVO_ParameterPtr*) &objectptr )->dref(); }

    void SetMidPtr( evm_MethodPtrRec *ptr ) { objectptr = evm_MethodPtrRecPtr( ptr ); }
    void SetMidPtr( evm_MethodPtrRec &ptr ) { objectptr = evm_MethodPtrRecPtr( ptr ); }
    void SetMidPtr( evm_MethodPtrRecPtr &ptr ) { objectptr = ptr; }
    evm_MethodPtrRec* GetMidPtr(void) const { return ( (evm_MethodPtrRecPtr*) &objectptr )->dref(); }

    void SetUtlMidPtr( UTL_FuncCallExec *ptr ) { objectptr = shmptr(ptr); }
    UTL_FuncCallExec* GetUtlMidPtr() const { return (UTL_FuncCallExec*)(objectptr.dref()); }

    // These are used as part of the hidden value object reference
    // RpnNodes holding EXPR_OBJECT_REFs use ExprPtr to hold an Expr 
    // obtained from the BaseSymbol
    void SetBaseSymbolPtr(BaseSymbolPtr &ptr) { objectptr = ptr; }
    BaseSymbolPtr& GetBaseSymbolPtr() { return *((BaseSymbolPtr*)&objectptr); }

    // EvB - YUCK!, we really need to find a way that we can do this with
    //       type information.
    void SetShmptr( shmptr &ptr ) { objectptr = ptr; }
    shmptr& GetShmptr(void) const { return ((RpnNode*)this)->objectptr; }

  bool IsExprRef() const
  { return (token == NAME  ||  token == NAME_NO_DOT  ||  token == EXPR_PTR); }
};

#endif
