/***************************************************************************

        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module: eval.cxx - evaluates previously parsed expressions.

        Created: Don Organ - May 22, 1989
        History:
          06-24-97  rst   Add Region Timer.

          3/10/04   rrvt  Added two global flags usable while an expression is being 
                          evaluated.  One flag is an abort flag that may be set from any 
                          subfunction of evaluate.  The other flag is a pointer to the 
                          current expression class being evaluated so that errors might 
                          deliver the name of the expression and the original string to the
                          user should an error occur.  The global flags are restored to the
                          state that they were before evaluate is called when evaluate 
                          returns (see class definition in expr.hxx for details).
                          
                          Errors are reported in a new way.
                          
 ***************************************************************************/

#include <stdio.h>
#include <math.h>
#include <rpn_list.hxx>
#include <func_table.hxx>
#include <TestProg.hxx>
#include <UFMid_internal.hxx>
#include <expr_util.hxx>
#include <alloca.h>
#include "expr_error.hxx"
#include <UTL_TMBaseExec.h>

#define EXPR_FAST_EVAL
// The speed improvement is only about 0%-30% per experiments on 4/21/90
// (DVO). Using the optimizer (-O option) yields marginally more improvemenmts. 

#ifdef PHASE_EXEC_LIB
#if defined(NEVER)
class ev_ExprUFWhereStack
  : public ev_BaseWhereStack
{
  public:
    ev_ExprUFWhereStack (evm_BaseUFMethod * ptr)
      : ev_BaseWhereStack (__FILE__, __LINE__),
        method_ptr (ptr)
    {
    };
    ~ev_ExprUFWhereStack ()
    {
    };
    const char *UserStackTraceback () const;
  private:
    const evm_BaseUFMethod * method_ptr;
};             /* class ev_ExprUFWhereStack */

const char* ev_ExprUFWhereStack::
UserStackTraceback() const
{
    char buffer[500];
    sprintf (buffer, "UserFunction %s", EV_NS(method_ptr ? method_ptr->GetName () : ""));
    return EV_Buffer::Submit (buffer);
};             /* UserStackTraceback () */

#endif
#endif

/*  void evFifoSync ();    DVO 8/23/93 - Needed below - but this probably
                           should not be called in Stage1 - I'm not sure how to
                           handle this for the Staged build. */

// Method of setting the evaluation to bail out/abort due to an error. 
#define BAIL_OUT() ExprStackFrame::AbortEval()

/////////////////////////////////////////////////
//      The expression_stack class
//
// This class is used implement the stack on which expressions are evaluated. It
// is a typical stack, consisting of floating point numbers and manipulated by
// push and pop operations.
//
class expression_stack
{
  private:

    enum
    {
      fixed_stack_size = ( 256 * sizeof(ExprValueType) / sizeof( double ) )
    };

    double d_values[fixed_stack_size];
    // The stack itself
  
    ExprValueType *values;
    // This is used as the stack. Ideally the stack should be ExprValueType
    // values[stack_size]; However, C++ insists on executing the ExprValueType
    // constructor on each element in the stack. This is unnecessary and takes a
    // while (about 2uS/element on Sun4/100 4/21/90). What I have here is
    // cheating. double d_values allocates the space for the stack (without
    // constructors), and doubles ensure correct alignment. The assumption is
    // that 2*sizeof(double) >= sizeof(ExprValueType) - this is tested in
    // eval.tcxx (could be a tr_assert() here - but am trying to save time).

    ExprValueType *top;
    ExprValueTypeFlags flags;
  
#ifndef EXPR_FAST_EVAL
    int stack_size;
    int stack_ptr;
    // Points to the top of the stack (empty stack = 0, full = stack_size) This
    // is only used to check for stack overflow.
#endif
    
  public:
    // All of the member functions are inlined below
    expression_stack (int);
    ~expression_stack();
    void push (const ExprValueType &f);
    void push_array (const ev_ArrayId &arr);
    void func_push (const ExprValueType &f);
    void array_func_push (const ExprValueType &f);
    ExprValueType& pop ();
    ExprValueType& final_pop ();

#ifndef EXPR_FAST_EVAL
    void overflow();
    void underflow();
    void final_pop_error();
#endif
};


#ifndef EXPR_FAST_EVAL
inline void expression_stack::
overflow ()
{
    tr_error_handler(FATAL,
                     EXPR,
                     TR,
                     "EXPR_EVAL_OVERFLOW",
                     0,
                     __FILE__,
                     __LINE__,
                     stack_ptr);
}

inline void expression_stack::
underflow ()
{
    tr_error_handler(FATAL,
                     EXPR,
                     TR,
                     "EXPR_EVAL_UNDERFLOW",
                     0,
                     __FILE__,
                     __LINE__,
                     stack_ptr);
}

inline void expression_stack::
final_pop_error ()
{
    tr_error_handler (FATAL,
                      EXPR,
                      TR,
                      "EXPR_EVAL_FINAL_POP",
                      0,
                      __FILE__,
                      __LINE__,
                      stack_ptr);
}
#endif

inline expression_stack::
expression_stack(int size) : top(NULL), flags(EVT_NoFlags)
{
  if (size <= fixed_stack_size)
    values = (ExprValueType*)d_values;
  else
    top = values = (ExprValueType*)malloc(size);

#ifndef EXPR_FAST_EVAL
  if (top == NULL)
    stack_size = fixed_stack_size;
  else
    stack_size = size;
  
  stack_ptr = 0;
#endif

  // 2004/08/13 - EvB - Clear the memory up to the specified size to prevent
  // problems in user functions with ExprValueType::operator=()
  memset( reinterpret_cast<void*>(values), 0, size );
}

inline expression_stack::
~expression_stack()
{
  if (top != NULL)
    free(top);
}

inline void expression_stack::
push (const ExprValueType &f)
{
#ifdef EXPR_FAST_EVAL
    //*(values++) = f;
    values->arrayId.idNumber = -1;
    values->flags = ExprValueTypeFlags( f.flags | flags );
    (values++)->f = f.f;

    flags = EVT_NoFlags;
#else
    if (stack_ptr >= stack_size)
        overflow ();
    values[stack_ptr].arrayId.idNumber = -1;
    values[stack_ptr].flags = ExprValueTypeFlags( f.flags | flags );
    values[stack_ptr++].f = f.f;

    flags = EVT_NoFlags;
#endif
};

inline void expression_stack::
push_array (const ev_ArrayId &arr)
{
#ifdef EXPR_FAST_EVAL
    //values->GetArrayId().idNumber = arr.idNumber;
    values->arrayId.idNumber = -1;
    values->arrayId = arr;
    
    // We do this here instead of ExprValueType to avoid the overhead
    // of it for everything in envision (we're not really changing the data,
    // only it's format, so ignore it's constedness)
    if( (flags & EVT_MultiSite) && !arr.MultiSiteEnabled() )
	((ev_ArrayId*) &arr)->SetMultiSiteFlag( TRUE );

    values->flags = ExprValueTypeFlags( ( arr.MultiSiteEnabled() ? EVT_MultiSite :
	EVT_NoFlags ) | flags );
    (values++)->f = 0.0;

    flags = EVT_NoFlags;
#else
    if (stack_ptr >= stack_size)
        overflow ();
    //values[stack_ptr].GetArrayId().idNumber = arr.idNumber;
    values[stack_ptr].arrayId.idNumber = -1;
    values[stack_ptr].arrayId = arr;
    values[stack_ptr].flags = ExprValueTypeFlags( ( arr.MultiSiteEnabled() ? EVT_MultiSite :
	EVT_NoFlags ) | flags );
    values[stack_ptr++].f = 0.0;

    flags = EVT_NoFlags;
#endif
};

inline void expression_stack::
func_push (const ExprValueType &f)
{
#ifdef EXPR_FAST_EVAL
    //*(values++) = f;
    values->arrayId.idNumber = -1;
    values->flags = ExprValueTypeFlags( f.flags | flags );
    (values++)->f = f.f;

    flags = EVT_NoFlags;
#else
    if (stack_ptr >= stack_size)
        overflow ();
    values->arrayId.idNumber = -1;
    values[stack_ptr].flags = ExprValueTypeFlags( f.flags | flags );
    values[stack_ptr++].f = f.f;

    flags = EVT_NoFlags;
#endif
    if (!ValidExprValue (f.GetValue()))
        BAIL_OUT();
};

void expression_stack::
array_func_push (const ExprValueType &f)
{
    push_array(f.GetArrayId());
    //if (!f.GetArrayId().IsValid())
    //  BAIL_OUT();
}

inline ExprValueType& expression_stack::
pop()
{
#ifdef EXPR_FAST_EVAL
    flags = ExprValueTypeFlags( flags | (--values)->flags );
    return *values;
#else
    if (stack_ptr <= 0)
        underflow ();
    flags = ExprValueTypeFlags( flags | values[--stack_ptr].flags );
    return values[stack_ptr];
#endif
};

inline ExprValueType& expression_stack::
final_pop ()
{
#ifdef EXPR_FAST_EVAL
    flags = ExprValueTypeFlags( flags | (--values)->flags );
    return *values;
#else
    if (stack_ptr != 1)
        final_pop_error();
    flags = ExprValueTypeFlags( flags | values[--stack_ptr].flags );
    return values[stack_ptr];
#endif
}



#ifdef EXPR_FAST_EVAL   /* Fast at the expense of stack frame checking */
#undef TR_DEBUG
#define TR_DEBUG(a,b,c)
#undef TR_DEBUG0
#define TR_DEBUG0(a,b,c,d)
#undef TR_DEBUG1
#define TR_DEBUG1(a,b,c,d,e)
#undef TR_DEBUG2
#define TR_DEBUG2(a,b,c,d,e,f)
#undef TR_DEBUG3
#define TR_DEBUG3(a,b,c,d,e,f,g)
#undef TR_DEBUG4
#define TR_DEBUG4(a,b,c,d,e,f,g,h)
#undef TR_DEBUG5
#define TR_DEBUG5(a,b,c,d,e,f,g,h,i)
#undef TR_DEBUG6
#define TR_DEBUG6(a,b,c,d,e,f,g,h,i,j)
#undef TR_DEBUG7
#define TR_DEBUG7(a,b,c,d,e,f,g,h,i,j,k)
#endif

#define BAIL_OUT_WITH_BAD_FLOAT stack.push(BAD_FLOAT_NUMBER);BAIL_OUT();break;
#define BAIL_OUT_WITH_BAD_ARRAY stack.push_array(ev_ArrayId(FALSE));BAIL_OUT();break;

// This file contains ugly macros used to try and help make the
// evaluation switch for the FUNCTION case a little more readable...

// This routine evaluates the Reverse Polish Notation expression that resides as
// a list in the rpn member. This rpn list is created by the Expr::Parse()
// method. The evaluation is performed in typical RPN manner. As the list is
// read, values (which may originate from constants or variables) are pushed
// onto a stack. If the element in the list is an operation (such as
// multiplication), the operation takes place on the top 2 elements of the
// stack, and the result is pushed onto the stack (thus the stack depth
// decreases by 1; 2 values are popped but only 1 is pushed). This continues
// until the end of the RPN list, when there should be exactly 1 value on the
// stack, and that value is the result. 
void Expr::
Evaluate (ev_SiteNumber site_number, boolean just_jammed) const
{
    RpnNode*      rpn_ptr = 0;
    ev_SiteNumber sn      = 0;
    ExprStackFrame stack_frame( this, &rpn_ptr, sn );
    Expr *non_const_this = (Expr *) this;
    boolean value_has_changed = FALSE;
    
    TR_DEBUG6 (EXPR, BIT_23, 0, "Enter Expr::Evaluate(site=%d,just_jammed=%s) status=%04x, string=%s, rpn=%s, %s",
               site_number, BooleanName (just_jammed), status, GetString (), GetRpn (), Id ());

    // PAR - This Region_Timer call shows up excessively in the profiler data, plus storing the this pointer is dangerous.
    // The expression could potentially be deleted before the profiler generates its report. Enable it if you need to
    // profile this function, but please don't leave it in.
//    Region_Timer rt( "Expr::Evaluate", __FILE__, __LINE__, this );
    
    non_const_this -> GetChangedValueTransactionCount = EV_CURTP -> GetGlobalChangedValueTransactionCount ();
    
    auto process_type = GetProcessType();

    if (IsStatusFlagSet (EVAL_CYCLE_MARK) &&
        ((process_type != EXPR_PROC_EXEC) ||
         ((ghost_pid_index == shmem_struct::get_Lghost_pid_index()) && (process_type == EXPR_PROC_EXEC))))
        // Look for circular dependency during evaluation. This flag is set
        // following this if statement, and reset for all exits from this
        // routine. Therefore if it is already set here, then it must be due to
        // a circular recursion. Give an error message and bail out. 
    {
        tr_cycle_error(__FILE__, __LINE__, ERR_EVERROR);
        ExprFundementalType ftype = GetFundementalType();
        if ((ftype == EXPR_STRING) || (ftype == EXPR_ANY_OUTPUT_REF) || (ftype == EXPR_OUTPUT_REF))
        {
           if(( value.GetString() == NULL ) ||
              ( strcmp( EV_NS( value.GetString() ), "" )))
           {
              sm_chrptr a_tmp( "", BASE_SHARED_SHMINFO );
              SetInternalValue( a_tmp, site_number, FALSE );
              a_tmp.free();
           }
        }
        else
            SetInternalValue (BAD_FLOAT_NUMBER, site_number, FALSE);
	//  non_const_this->ResetStatusFlag (EVAL_CYCLE_MARK);
        return;
    }
    if (process_type == EXPR_PROC_EXEC) {
        // Along with EVAL_CYCLE_MARK, also set the ghost_pid_index with that of
        // current process's Lghost_pid_index. So in case process (Ev_exec) goes
        // away during evaluate; next time evaluate under new Ev_exec doesn't flag
        // the Cyclic error message.
        non_const_this->ghost_pid_index = shmem_struct::get_Lghost_pid_index();
    }
    SetStatusFlag (EVAL_CYCLE_MARK);

    if (!(IsStatusFlagSet (JAMMED)) || (IsStatusFlagSet (OUTPUT_EXPR)))
    {
        if (IsOutputExpr())
        {
            if (!just_jammed)
                // Only evaluate OUTPUT_EXPRs when they have been jammed. 
            { 
                non_const_this->ResetNeedsEvalFlag ();
		non_const_this->UpdateGeneration();
		non_const_this->UpdateUserUnitCount();
                ResetStatusFlag (EVAL_CYCLE_MARK);

                TR_DEBUG5 (EXPR, BIT_23, 0,
                           "Exit Expr::Evaluate(site=%d,%s)=%g "
                           "(An OUTPUT_EXPR that wasn't jammed) %s",
                           site_number, BooleanName (just_jammed),
                           GetInternalValue (site_number).GetValue(),
                           GetString (), Id ());
                return;
            }
        }

        if (NeedsParse ())
        {
            int parse_result = 0;
            const char *str_ptr = GetString ();
            if (((str_ptr == NULL)
                 || (str_ptr[0] == '\0'))
                && (!IsStatusFlagSet (OUTPUT_EXPR)))
            {
                ResetStatusFlag (BAD_STRING);
                parse_result = FALSE;
            }
            else
            {
                parse_result = Reparse ((process_type == EXPR_PROC_EXEC)
                                        ? PARSE_RUN
                                        : PARSE_UI);
            }

            if (parse_result == FALSE)
            {
                ResetStatusFlag (EVAL_CYCLE_MARK);
                SetInternalValue ((IsStatusFlagSet (BAD_STRING)
                                   || IsStatusFlagSet (UNRESOLVED))
                                  ? BAD_FLOAT_NUMBER : TR_NO_FLOAT,
                                  site_number,
                                  FALSE);
                TR_DEBUG5 (EXPR, BIT_23, 0, "Exit Expr::Evaluate(site=%d,%s)=%g (Can't parse %s) %s",
                           site_number, BooleanName (just_jammed), GetInternalValue (site_number).GetValue(), GetString (), Id ());
                return;
            }
        }


        ev_SiteNumber site_buffer[2];
        const ev_SiteNumber* site_list = GetSiteList(site_number,site_buffer);
        if (*site_list == ev_NoSite)
            // SPR146491, this was not getting cleared when there are no sites
            ResetStatusFlag (EVAL_CYCLE_MARK);  

        for (const ev_SiteNumber* site_list = GetSiteList(site_number,site_buffer);
             *site_list != ev_NoSite;
             site_list++)
        {
            sn = *site_list;

            rpn_ptr = rpnList.GetListPtr();

            if (rpn_ptr)
            {
                ExprStackFrame::ResetEvalStatus();

                // Allocate the expression stack
                expression_stack stack(eval_stack_size);
                
                // Walk through the rpn list. Each element may be either a value
                // (which will be pushed onto the stack) or an operation (which
                // will operate on the top elements of the stack). 
                for (; rpn_ptr->GetTokenType() != END_OF_RPN; rpn_ptr++)
                {
                    // May need to do the pop()s in separate statements to
                    // ensure their order. Use these temporary variables, can
                    // not do the popping in func () because the order in which
                    // the pops happen is not defined by C++ (i.e. does the 1st
                    // pop correspond to the 1st parameter or to the 2nd
                    // parameter ?). See Stroustrup Reference Manual section 7.1
                    // (page 256 last sentence 3rd complete paragraph : "The
                    // order of evaluation of arguments is undefined by the
                    // language; take note that compilers differ "). 
                    switch( rpn_ptr->GetTokenType() )
                    {

                      case F_CONST:     /* Push the literal constant value onto
                                           the stack */
                      case B_CONST:
                        {
                        stack.push( rpn_ptr->GetValue() );
                        break;
                        }
                      case ENUM_CONST:
                        {
                        stack.push( rpn_ptr->GetEnumValue() );
                        break;
                        }
                      case FLOAT_REFERENCE:
                        {
                        stack.push( rpn_ptr->GetValueRef() );
                        break;
                        }
                      case STRING_REFERENCE:
                        {
                        stack.push( &rpn_ptr->GetStrPtr() );
                        break;
                        }
                      case ARRAY_REFERENCE:
                        {
                        stack.push( &rpn_ptr->GetArrayId() );
                        break;
                        }
                      case OBJECT_REFERENCE:
                        {
                          stack.push( &rpn_ptr->GetBaseSymbolPtr() );
                          break;
                        }
                      case STR_CONST:
                        {
                        stack.push( (char *) rpn_ptr->GetStrPtr().dref() );
                        break;
                        }
                      case PLUS:
                        {
                        ExprValueType &f1 = stack.pop();
                        ExprValueType &f2 = stack.pop();
                        stack.push (f1.GetValue() + f2.GetValue());
                        break;
                        }
                      case MINUS:       /* Need to do the pop()s in separate
                                           statements to ensure their order. */
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (f2.GetValue() - f1.GetValue());
                        break;
                        }
                      case UNARY_MINUS:
                        {
                        stack.push (stack.pop ().GetValue() * -1.0);
                        break;
                        }
                      case MULT:
                        {
                        ExprValueType &f1 = stack.pop();
                        ExprValueType &f2 = stack.pop();
                        stack.push (f1.GetValue() * f2.GetValue());
                        break;
                        }
                      case DIV:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        if (f1.GetValue() == 0.0)
                        {
			    if( (Expr::GetProcessType () != EXPR_PROC_LOADER) )
				EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_DIVIDE_0");
                            TR_DEBUG1 (EXPR, BIT_23, 0, "    Expr::Evaluate() Divide by 0 %s", Id ());
                            BAIL_OUT_WITH_BAD_FLOAT;
                        }
                        else
                            stack.push (f2.GetValue() / f1.GetValue());
                        break;
                        }
                      case RATIO_PLUS:  /* i.e. 5V + 10% do a 5V *
                                                   (1+0.1) */
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (RatioPlus(f2.GetValue(), f1.GetValue()));
                        break;
                        }
                      case RATIO_MINUS:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (RatioMinus(f2.GetValue(), f1.GetValue()));
                        break;
                        }
                      case OCTAVE_PLUS: // e.g. 3KHz + 4octave = 3 * (2**4) 
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (OctavePlus(f2.GetValue(), f1.GetValue()));
                        break;
                        }
                      case OCTAVE_MINUS:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (OctaveMinus(f2.GetValue(), f1.GetValue()));
                        break;
                        }
                      case DECADE_PLUS: // e.g. 3KHz + 2decade = 3 * (10**2) 
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (DecadePlus(f2.GetValue(), f1.GetValue()));
                        break;
                        }
                      case DECADE_MINUS:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (DecadeMinus(f2.GetValue(), f1.GetValue()));
                        break;
                        }
                      case DB_PLUS:
                        {
                        ExprValueType &f1 = stack.pop();
                        ExprValueType &f2 = stack.pop();
                        stack.push(DbPlus(f2.GetValue(), f1.GetValue()));
                        break;
                        }
                      case DB_MINUS:
                        {
                        ExprValueType &f1 = stack.pop();
                        ExprValueType &f2 = stack.pop();
                        stack.push(DbMinus(f2.GetValue(), f1.GetValue()));
                        break;
                        }
                      case DB_POWER_PLUS:
                        {
                        ExprValueType &f1 = stack.pop();
                        ExprValueType &f2 = stack.pop();
                        stack.push(DbPowerPlus(f2.GetValue(), f1.GetValue()));
                        break;
                        }
                      case DB_POWER_MINUS:
                        {
                        ExprValueType &f1 = stack.pop();
                        ExprValueType &f2 = stack.pop();
                        stack.push(DbPowerMinus(f2.GetValue(), f1.GetValue()));
                        break;
                        }
                      case EQUAL:
                        {
                        ExprValueType &f1 = stack.pop();
                        ExprValueType &f2 = stack.pop();
                        stack.push (double(f1.GetValue() == f2.GetValue()));
                        break;
                        }
                      case GTR_EQUAL:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (double (f2.GetValue() >= f1.GetValue()));
                        break;
                        }
                      case LSS_EQUAL:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (double (f2.GetValue() <= f1.GetValue()));
                        break;
                        }
                      case GTR_THEN:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (double (f2.GetValue() > f1.GetValue()));
                        break;
                        }
                      case LSS_THEN:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (double (f2.GetValue() < f1.GetValue()));
                        break;
                        }
                      case NOT_EQUAL:
                        {
                        ExprValueType &f1 = stack.pop();
                        ExprValueType &f2 = stack.pop();
                        stack.push (double(f1.GetValue() != f2.GetValue()));
                        break;
                        }
                      case AND:
                        /* Must use the variables to ensure 2 pops occur! See
                           K&R 2nd ed. pg 207: section A7.14 Logical AND
                           Operator: "the first operand is evaluated, ... if it
                           is 0 the value of the expression is 0 [and
                           evaluation stops]. Otherwise, the right operand is
                           evaluated ... " */
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (double (f1.GetValue() && f2.GetValue()));
                        break;
                        }
                      case OR:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        stack.push (double (f1.GetValue() || f2.GetValue()));
                        break;
                        }
                      case XOR:
                        {
                        ExprValueType &f1 = stack.pop();
                        ExprValueType &f2 = stack.pop();
                        stack.push (f1.GetValue() == f2.GetValue() ?  0.0 : 1.0);
                        break;
                        }
                      case NOT:
                        {
                        stack.push (double (!stack.pop ().GetValue()));
                        break;
                        }
                      case OBJECT_REF:
                      case TEST_NUMBER_REF:
                        {
                            Expr *expr_ptr = rpn_ptr->GetExprPtr();
                            const ExprValueType &val = expr_ptr->GetValueFast (sn);

                            ExprValueType temp;
                            temp.SetTempBaseSymbol(val.GetBaseSymbolPtr().dref());
                              
                            // this is done below -- check with eric on this
                            if (expr_ptr->IsStatusFlagSet(MULTI_VALUED))
                              temp.SetMultiSiteFlag( TRUE );
                            
                            stack.push(temp);
                            break;
                        }
                      case OUTPUT_REF:
                        {
                            if (GetJamType ().GetType () == EXPR_STRING)
                            {
                                const char *value_string = GetInternalValue(sn).GetString();
                                stack.push (value_string);
                            }
                            break;
                        }
                      case NAME_NO_DOT:
                      case NAME:
                        {
                            Expr *expr_ptr = rpn_ptr->GetExprPtr();
                            const ExprValueType &val = expr_ptr->GetValueFast (sn);
                            ExprValueType temp;
                            /* GetValueFast() may recursively re-evaluate other
                               expressions before returning. */

                            ExprFundementalType ftype = expr_ptr->GetFundementalType();
                            if ((ftype == EXPR_STRING) || (ftype == EXPR_ANY_OUTPUT_REF) || (ftype == EXPR_OUTPUT_REF))
                            {   /* GetValueFast() will return strings as a
                                   sm_chrptr. We need to convert it to a char*
                                   (which is how strings are represented in
                                   this routine for processing). */

                                temp.SetCharPtr( val.GetString() );
                                /* if this is a string, then get the pointer to
                                it. */
                            }
			    else if (expr_ptr->GetExprType().IsObjectRef())
			    {
                              // for Object Refs we store the object's pointer
                              // temporarily in the void* in the union so that
                              // pushing and passing around the ExprValueType doesn't
                              // require special cases for it everywhere
                              temp.SetTempBaseSymbol(val.GetBaseSymbolPtr().dref());
                            }
			    else
			    {
			      // for strings, we only want the vptr set above and we
			      // want to avoid copying the shared memory string
			      // for everything else use operator= to copy the value
			      temp = val;
			    }
                            
                            if (expr_ptr->GetFundementalType() == EXPR_ARRAY)
                              // just let this do the error check for us
                              stack.array_func_push(temp);
                            else {
			      // If we got a multivalued value, set the status
			      if( expr_ptr->IsStatusFlagSet(MULTI_VALUED) )
				  temp.SetMultiSiteFlag( TRUE );

                              stack.push (temp);
                              if (!ValidExprValue (temp.GetValue()))
                                {
                                  TR_DEBUG3 (EXPR, BIT_23, 0, "    Expr::Evaluate() NAME=??: Got an illegal value (site=%d,%g) %s",
                                             sn, temp.GetValue(), Id ());
                                  BAIL_OUT();
                                }
                            }
                        }
                        break;
                      case EXPR_PTR:
                        {
                          Expr *expr_ptr = rpn_ptr->GetExprPtr();
                          ExprValueType temp((void*)expr_ptr);
                          stack.push (temp);
                        }
                        break;
                      case JAMMED_VALUE:
                        {
                        if (GetJamType ().GetType () == EXPR_STRING)
                        {
                            const char *value_string = GetInternalValue(sn).GetString();
                            stack.push (value_string);
                        }
                        else if (GetJamType().GetType() == EXPR_ARRAY)
                        {
                            // just let this do the error check for us
                            stack.array_func_push(GetInternalValue(sn));
			}
                        else if (GetJamType().IsObjectRef())
                        {
                            ExprValueType temp;
                            BaseSymbol *baseSym =
                              GetInternalValue(sn).GetBaseSymbolPtr().dref();
                            temp.SetTempBaseSymbol(baseSym);
                            stack.push(temp);
                        }
			else
			{
			    stack.push (GetInternalValue (sn).GetValue());
			    if (!ValidExprValue (GetInternalValue (sn).GetValue()))
			    {
				TR_DEBUG2 (EXPR, BIT_23, 0, "    Expr::Evaluate() Jammed value (#): Got an illegal value (%g) %s",
					   GetInternalValue (sn).GetValue(), Id ());
				BAIL_OUT();
			    }
			}
			break;
                        }
		      case ARRAY_OF_EXPR:
			{
			    ExprValueType &f1 = stack.pop ();
			    if (!IsInteger (f1.GetValue()))
			    {
			        EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_ILLEGAL_ARRAY_INDEX", f1.GetValue());
				BAIL_OUT_WITH_BAD_FLOAT;
			    }
			    int index = int (f1.GetValue());
			    if (index < 0)
			    {
			        EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_NEGATIVE_ARRAY_INDEX", f1.GetValue());
				BAIL_OUT_WITH_BAD_FLOAT
			    }

			    ev_ArrayOfExpr *array_ptr = rpn_ptr->GetArrayPtr();
			    Expr *ep = array_ptr->GetElement (index);

			    ExprValueType temp(BAD_FLOAT_NUMBER);
			    if (ep == NULL) {
                              EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_NO_ARRAY_ELEMENT", f1.GetValue());
			    }
			    else
			      temp = ep->GetValueFast (sn);

			    stack.push (temp);
			    if (!ValidExprValue (temp.GetValue()))
			    {
			      TR_DEBUG3 (EXPR, BIT_23, 0, "    Expr::Evaluate() Array[%d]: Got an illegal value (%g) %s",
					 (int) f1.GetValue(), temp.GetValue(), Id ());
			      BAIL_OUT();
			    }
			    break;
			}
		      case ARRAY_AT_INDEX:
		      case ARRAY_SUBARRAY:
			{
			    // Get the array off the stack
			    ExprValueType &f1 = stack.pop();

			    // Get number of indices off stack, then pop off each
			    // of those indices and collect them into a coordinate.
			    ev_ArrayCoordinate coord;
			    int dim = (int)(stack.pop().GetValue());
			    coord.SetNumDimensions(dim);
			    for (int i = dim - 1; i >= 0; i--) {
			      ExprValueType &f2 = stack.pop ();
			      if (!IsInteger (f2.GetValue())) {
				EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_INDEX", f2.GetValue());
				BAIL_OUT_WITH_BAD_FLOAT;
			      }
			      int index = int(f2.GetValue());
			      if (index < 0) {
                                EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_NEGATIVE_ARRAY_INDEX", f2.GetValue());
				BAIL_OUT_WITH_BAD_FLOAT;
			      }
			      coord.SetCoord(i, index);
			    }
			    
			    // just let the func_push do the error checking for us
			    if( rpn_ptr->GetTokenType() == ARRAY_AT_INDEX ) {
                              // note that we must call GetIntValue for integer arrays
                              // to avoid loss of precision for large integer values
                              // because GetFloatValue returns a float not a double
                              bool badVal = false;
                              switch (f1.GetArrayId().GetPrimitiveDataType()) {
                                case ev_ArrayId::INT_DATA:
                                  stack.func_push(f1.GetArrayId().GetIntValue(coord, sn));
                                  break;
                                case ev_ArrayId::UNSIGNED_DATA:
                                {
                                  ev_ArrayUnsigned uval;
                                  bool gotUVal =
                                    f1.GetArrayId().GetUnsignedValue(uval, coord,
                                                                     sn);
                                  if (gotUVal)
                                    stack.func_push(uval);
                                  else
                                    badVal = true;
                                  break;
                                }
                                case ev_ArrayId::FLOAT_DATA:
                                  stack.func_push(f1.GetArrayId().GetFloatValue(coord, sn));
                                  break;
                                default:
                                  badVal = true;
                                  break;
                              }
                              if (badVal) {
                                BAIL_OUT_WITH_BAD_FLOAT;
                              }
                            }
                            else
			      stack.push_array(rpn_ptr->GetArrayId().subarray(f1.GetArrayId(),
                                                                              coord, sn));

			    // Free the array ID   
			    if( f1.GetArrayId().IsValid() )
				f1.GetArrayId().Deallocate();

			    break;
			}
		      case ARRAY_INDEX_VALUE:
			{
			    ExprValueType temp = rpn_ptr->GetExprPtr()->GetValueFast(sn);

			    // pop dimension and index off stack
			    int dim = (int)(stack.pop().GetValue());
			    ExprValueType &f1 = stack.pop ();
			    if (!IsInteger (f1.GetValue())) {
                              EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_INDEX", f1.GetValue());
			      BAIL_OUT_WITH_BAD_FLOAT;
			    }
			    int index = int(f1.GetValue());
			    if (index < 0) {
                              EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_NEGATIVE_ARRAY_INDEX", f1.GetValue());
			      BAIL_OUT_WITH_BAD_FLOAT;
			    }
			      
			    stack.func_push(temp.GetArrayId().GetIndexValue(index, dim));

			    break;
			}
		      case ARRAY_INDEX_BY_VALUE:
                        {
			  // Get the value we're indexing by
			  ExprValueType &index_value = stack.pop();

			  // Get the array it's coming from
			  ExprValueType &index_arr = stack.pop();

			  // Get the array dimension we're operating on
			  ExprValueType &index_dim = stack.pop();

			  // Find out what the real index that closest matches this value
			  int real_index = index_arr.GetArrayId().GetIndex(index_value.GetValue(), (int)index_dim.GetValue());

			  // Push the index that corresponds to this index value
			  stack.push(real_index);

			  // Free the array ID   
			  if( index_arr.GetArrayId().IsValid() )
			      index_arr.GetArrayId().Deallocate();

			  break;
                        }
		      case ARRAY_INDEX_VALUES:
		        {
			  const ExprValueType &temp = rpn_ptr->GetExprPtr()->GetValueFast(sn);
			  
			  int dim = (int)(stack.pop().GetValue());
			  stack.push_array(rpn_ptr->GetArrayId().indexValues(temp.GetArrayId(),
									    dim));
			  break;
		        }
		      case ARRAY_SIZE:
                        {
			  // Get the array id
			  const ExprValueType &arrayVal = rpn_ptr->GetExprPtr()->GetValueFast(sn);
			  
			  // get the array size
			  int size = arrayVal.GetArrayId().GetNumPoints();
			  stack.push(size);
			  break;
                        }
		      case ARRAY_PLUS:
                      case ARRAY_RATIO_PLUS:           
                      case ARRAY_OCTAVE_PLUS:           
                      case ARRAY_DECADE_PLUS:           
                      case ARRAY_DB_PLUS:           
                      case ARRAY_DB_POWER_PLUS:           
                      case ARRAY_MINUS:
                      case ARRAY_RATIO_MINUS:           
                      case ARRAY_OCTAVE_MINUS:           
                      case ARRAY_DECADE_MINUS:           
                      case ARRAY_DB_MINUS:           
                      case ARRAY_DB_POWER_MINUS:           
                      case ARRAY_MULT:
                      case ARRAY_DIV:
                        {
                          ExprValueType &f1 = stack.pop();
                          ExprValueType &f2 = stack.pop();

                          EvArrayIdOperationType op;
                          switch( rpn_ptr->GetTokenType() ) {
                            case ARRAY_PLUS:
                              op = EV_ARRAY_PLUS; break;
                            case ARRAY_RATIO_PLUS:
                              op = EV_ARRAY_RATIO_PLUS; break;
                            case ARRAY_OCTAVE_PLUS:           
                              op = EV_ARRAY_OCTAVE_PLUS; break;
                            case ARRAY_DECADE_PLUS:           
                              op = EV_ARRAY_DECADE_PLUS; break;
                            case ARRAY_DB_PLUS:           
                              op = EV_ARRAY_DB_PLUS; break;
                            case ARRAY_DB_POWER_PLUS:
                              op =  EV_ARRAY_DB_POWER_PLUS; break;
                            case ARRAY_MINUS:
                              op = EV_ARRAY_MINUS; break;
                            case ARRAY_RATIO_MINUS:           
                              op = EV_ARRAY_RATIO_MINUS; break;
                            case ARRAY_OCTAVE_MINUS:           
                              op = EV_ARRAY_OCTAVE_MINUS; break;
                            case ARRAY_DECADE_MINUS:           
                              op = EV_ARRAY_DECADE_MINUS; break;
                            case ARRAY_DB_MINUS:           
                              op = EV_ARRAY_DB_MINUS; break;
                            case ARRAY_DB_POWER_MINUS:
                              op =  EV_ARRAY_DB_POWER_MINUS; break;         
                            case ARRAY_MULT:
                              op = EV_ARRAY_MULT; break;
                            case ARRAY_DIV:
                              op = EV_ARRAY_DIV; break;
                          }

                          ev_ArrayId result(FALSE); // FALSE - don't other to allocate it
                          if (!f1.GetArrayId().IsValid()) {
                            result = rpn_ptr->GetArrayId().operate(f2.GetArrayId(),f1.GetValue(),op,sn);
                            f2.GetArrayId().Deallocate();
                          }
                          else if (!f2.GetArrayId().IsValid()) {
                            result = rpn_ptr->GetArrayId().operate(f2.GetValue(),f1.GetArrayId(),op,sn);
                            f1.GetArrayId().Deallocate();
                          }
                          else {
                            result = rpn_ptr->GetArrayId().operate(f2.GetArrayId(), f1.GetArrayId(),
                                                                  op, sn);
                            f1.GetArrayId().Deallocate();
                            f2.GetArrayId().Deallocate();
                          }
                          // Had to make temporary to store result so it can be
                          // pushed after the arg arrays are deallocated - otherwise
                          // the push overwrites one of the args.
                          stack.push_array(result);
                          break;
                        }
                      case ARRAY_AND:
                      case ARRAY_OR:
                      case ARRAY_XOR:
                        {
                          ExprValueType &f1 = stack.pop();
                          ExprValueType &f2 = stack.pop();

                          EvArrayIdOperationType op;
                          switch( rpn_ptr->GetTokenType() ) {
                            case ARRAY_AND:    op = EV_ARRAY_AND; break;
                            case ARRAY_OR:     op = EV_ARRAY_OR; break;   
                            case ARRAY_XOR:    op = EV_ARRAY_XOR; break;
                          }
                          
                          ev_ArrayId result(FALSE); // FALSE - don't other to allocate it
                          if (!f1.GetArrayId().IsValid()) {
                            if (!IsUnsigned(f1.GetValue())  ||  !f2.GetArrayId().HasAnyIntegerData())
                            {
                              EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_LOGICAL_ARRAY_OP");
                              f2.GetArrayId().Deallocate();
                              BAIL_OUT_WITH_BAD_ARRAY;
                            }
                            // Calling ExprValueType::GetIntValue so it does the
                            // right stuff if we have an int or an unsigned. It
                            // requires an ExprFundementalType which just needs to
                            // not be EXPR_PIN.
                            result = rpn_ptr->GetArrayId().logical_operate(f2.GetArrayId(),
                                                                           f1.GetIntValue(EXPR_NONE),op,sn);
                            f2.GetArrayId().Deallocate();
                          }
                          else if (!f2.GetArrayId().IsValid()) {
                            if (!f1.GetArrayId().HasAnyIntegerData() ||  !IsUnsigned(f2.GetValue()))
                            {
                              EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_LOGICAL_ARRAY_OP");
                              f1.GetArrayId().Deallocate();
                              BAIL_OUT_WITH_BAD_ARRAY;
                            }
                            result = rpn_ptr->GetArrayId().logical_operate(f1.GetArrayId(),
                                                                           f2.GetIntValue(EXPR_NONE),op,sn);
                            f1.GetArrayId().Deallocate();
                          }
                          else {
                            // make sure the arrays are Integer.
                            if (!f1.GetArrayId().HasAnyIntegerData() ||
                                !f2.GetArrayId().HasAnyIntegerData()) {
                              EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_LOGICAL_ARRAY_OP");
                              f1.GetArrayId().Deallocate();
                              f2.GetArrayId().Deallocate();
                              BAIL_OUT_WITH_BAD_ARRAY;
                            }
                            result = rpn_ptr->GetArrayId().logical_operate(f1.GetArrayId(),
                                                                          f2.GetArrayId(),
                                                                          op, sn);
                            f1.GetArrayId().Deallocate();
                            f2.GetArrayId().Deallocate();
                          }
                          // Had to make temporary to store result so it can be
                          // pushed after the arg arrays are deallocated - otherwise
                          // the push overwrites one of the args.
                          stack.push_array(result);
                          break;
                        }
                      case ARRAY_NOT:
                        {
                          // This cannot be a reference because I need to
                          // deallocate it after the push, but after the push
                          // it will refer to what was pushed.
                          ExprValueType &f1 = stack.pop();
                          if (!f1.GetArrayId().HasAnyIntegerData()) {
                            EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_LOGICAL_ARRAY_OP");
                            f1.GetArrayId().Deallocate();
                            BAIL_OUT_WITH_BAD_ARRAY;
                          }
                          ev_ArrayId result(FALSE); // FALSE - don't other to allocate it
                          result = rpn_ptr->GetArrayId().logical_operate(f1.GetArrayId(), 0,
                                                                        EV_ARRAY_NOT,sn);
                          f1.GetArrayId().Deallocate();
                          // Had to make temporary to store result so it can be
                          // pushed after the arg array is deallocated - otherwise
                          // the push overwrites it.
                          stack.push_array(result);
                          break;
                        }
		      case ARRAY_SUBRANGE:
		      case ARRAY_INDEX_SUBRANGE:
                        {
			  ExprValueType& arg1 = stack.pop();

			  int numDimensions = 1;  // default for index subrange
			  if( rpn_ptr->GetTokenType() == ARRAY_SUBRANGE ) {
			    ExprValueType& arg2 = stack.pop();
			    numDimensions = (int)(arg2.GetValue());
			  }
			  
                          // set up the array coordinates
                          ev_ArrayCoordinate minCoord, maxCoord;
                          minCoord.SetNumDimensions(numDimensions);
                          maxCoord.SetNumDimensions(numDimensions);

                          for (int i = numDimensions - 1; i >= 0; i--) {
                            ExprValueType &f1 = stack.pop();
                            ExprValueType &f2 = stack.pop();
			    if (!IsInteger(f1.GetValue())  ||  !IsInteger(f2.GetValue()))
                            {
                              EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_RANGE_INDEX", 
					     f2.GetValue(), f1.GetValue());
                              // the array id was on the stack, need to deallocate it
                              arg1.GetArrayId().Deallocate();

                              BAIL_OUT_WITH_BAD_ARRAY;
                            }
                            int maxIndex = (int)f1.GetValue();
                            int minIndex = (int)f2.GetValue();
                            if (minIndex < 0  ||  maxIndex < 0)
                            {
                              EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_NEGATIVE_ARRAY_RANGE_INDEX", 
					     f2.GetValue(), f1.GetValue());
                              // the array id was on the stack, need to deallocate it
                              arg1.GetArrayId().Deallocate();

                              BAIL_OUT_WITH_BAD_ARRAY;
                            }
                            if (minIndex > maxIndex)
                            {
                              EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_RANGE", 
					     minIndex, maxIndex);
                              // the array id was on the stack, need to deallocate it
                              arg1.GetArrayId().Deallocate();

                              BAIL_OUT_WITH_BAD_ARRAY;
                            }
                            minCoord.SetCoord(i, minIndex);
                            maxCoord.SetCoord(i, maxIndex);
                            
                          }
			  // make temporary for result so we can push it after
			  // the deallocation of the stack arg
                          ev_ArrayId result(FALSE); // FALSE - don't other to allocate it
			  if (numDimensions == arg1.GetArrayId().GetNumDimensions())
			    result = rpn_ptr->GetArrayId().subrange(arg1.GetArrayId(),
								   minCoord, maxCoord,
								   sn);
			  else
			    result = rpn_ptr->GetArrayId().subarray(arg1.GetArrayId(),
								   minCoord, maxCoord,
								   sn);
			  
			  // the array id was on the stack, need to deallocate it
                          arg1.GetArrayId().Deallocate();
			  
			  stack.push_array(result);
			  break;
                        }
		      case ARRAY_CONST:
		      case ARRAY_MULTI_CONST:
                        {
			stack.push_array( rpn_ptr->GetArrayId() );
			break;
                        }
		      case PIN_UNION:
                        {
			ExprValueType &f1 = stack.pop ();
			ExprValueType &f2 = stack.pop ();
			stack.push ((double) ev_PG_Union( rpn_ptr->GetPgid(), int (f2.GetValue()), int (f1.GetValue())) );
			break;
                        }
		      case PIN_UNION_EQUALS:
                        {
			ExprValueType &f1 = stack.pop ();
			ExprValueType &f2 = stack.pop ();
			stack.push ((double)ev_PG_Union_Equals(int(f2.GetValue()), int(f1.GetValue())));
			break;
                        }
		      case PIN_DIFFERENCE:
                        {
			ExprValueType &f1 = stack.pop ();
			ExprValueType &f2 = stack.pop ();
			stack.push ((double) ev_PG_Difference( rpn_ptr->GetPgid(), int (f2.GetValue()), int (f1.GetValue())) );
			break;
                        }
		      case PIN_DIFFERENCE_EQUALS:
                        {
			ExprValueType &f1 = stack.pop ();
			ExprValueType &f2 = stack.pop ();
			stack.push ((double)ev_PG_Difference_Equals(int(f2.GetValue()), int(f1.GetValue())));
			break;
                        }
		      case PIN_INTERSECTION:
                        {
			ExprValueType &f1 = stack.pop ();
			ExprValueType &f2 = stack.pop ();
			stack.push ((double) ev_PG_Intersection( rpn_ptr->GetPgid(), int (f2.GetValue()), int (f1.GetValue())) );
			break;
                        }
		      case PIN_INTERSECTION_EQUALS:
                        {
			ExprValueType &f1 = stack.pop ();
			ExprValueType &f2 = stack.pop ();
			stack.push ((double)ev_PG_Intersect_Equals(int(f2.GetValue()), int(f1.GetValue())));
			break;
                        }
		      case PIN_EQUAL:
                        {
			ExprValueType &f1 = stack.pop ();
			ExprValueType &f2 = stack.pop ();
			stack.push ((double) ev_PG_Equality (int (f2.GetValue()), int (f1.GetValue())));
			break;
                        }
		      case PIN_NOT_EQUAL:
                        {
			ExprValueType &f1 = stack.pop ();
			ExprValueType &f2 = stack.pop ();
			stack.push ((double) ev_PG_Equality (int (f2.GetValue()), int (f1.GetValue())) == 0.0);
			break;
                        }
		      case PIN_SUB_SET:
                        {
			ExprValueType &f1 = stack.pop ();
			ExprValueType &f2 = stack.pop ();
			// LTXun00788 - the ev_PG_Subset_Proper args were backwards
                        // ev_PG_Subset_Proper(p1,p2) is true if p2 is a proper
                        // subset of p1, and this expr is "f2 < f1"
                        stack.push ((double) ev_PG_Subset_Proper (int (f1.GetValue()), int (f2.GetValue())));
                        break;
                        }
                      case PIN_SUPER_SET:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        // LTXun00788 - see note in PIN_SUB_SET
                        // note also that a superset is a subset with the args reversed
                        stack.push ((double) ev_PG_Subset_Proper (int (f2.GetValue()), int (f1.GetValue())));
                        break;
                        }
                      case PIN_SUB_SET_EQUAL:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        // LTXun00788 - see note in PIN_SUB_SET
                        stack.push ((double) ev_PG_Subset_Improper (int (f1.GetValue()), int (f2.GetValue())));
                        break;
                        }
                      case PIN_SUPER_SET_EQUAL:
                        {
                        ExprValueType &f1 = stack.pop ();
                        ExprValueType &f2 = stack.pop ();
                        // LTXun00788 - see note in PIN_SUB_SET
                        // note also that a superset is a subset with the args reversed
                        stack.push ((double) ev_PG_Subset_Improper (int (f2.GetValue()), int (f1.GetValue())));
                        break;
                        }
                      case PIN_CONST:
                        {
                        stack.push ( double( rpn_ptr->GetPgid() ) );
                        /* HELP !!!! this cast should not be necessary! I think
                        pin_index should be defined as type double instead of
                        type int. Therefore, the only casting would be necessary
                        would be the final GetValue() (from double to an int
                        PGID). I don't understand how it works now for pins. */
			break;
                        }
		      case PL_EQUAL:
			{
			    EV_Plid l1 (int (stack.pop ().GetValue()));
			    EV_Plid l2 (int (stack.pop ().GetValue()));

			    stack.push (double (l1 == l2));
			}
			break;
		      case PL_GTR_EQUAL:
			{
			    EV_Plid l1 (int (stack.pop ().GetValue()));
			    EV_Plid l2 (int (stack.pop ().GetValue()));

			    stack.push (double (l1 >= l2));
			}
			break;
		      case PL_LSS_EQUAL:
			{
			    EV_Plid l1 (int (stack.pop ().GetValue()));
			    EV_Plid l2 (int (stack.pop ().GetValue()));

			    stack.push (double (l1 <= l2));
			}
			break;
		      case PL_GTR_THEN:
			{
			    EV_Plid l1 (int (stack.pop ().GetValue()));
			    EV_Plid l2 (int (stack.pop ().GetValue()));

			    stack.push (double (l1 > l2));
			}
			break;
		      case PL_LSS_THEN:
			{
			    EV_Plid l1 (int (stack.pop ().GetValue()));
			    EV_Plid l2 (int (stack.pop ().GetValue()));

			    stack.push (double (l1 < l2));
			}
			break;
		      case PL_NOT_EQUAL:
			{
			    EV_Plid l1 (int (stack.pop ().GetValue()));
			    EV_Plid l2 (int (stack.pop ().GetValue()));

			    stack.push (double (l1 != l2));
			}
			break;
		      case PL_CONST:
                        {
			stack.push( rpn_ptr->GetPlid() );
			break;
                        }
		      case PL_PLUS_SCALAR:
			{
			    int scalar = int (stack.pop ().GetValue());
			    EV_Plid l1( int( stack.pop ().GetValue() ) );
			    EV_Plid l2( int( rpn_ptr->GetPlid() ) );

			    l2.AddScalar (l1, scalar);
			    stack.push (double (l2));
			}
			break;
		      case PL_MINUS_SCALAR:
			{
			    int scalar = int (stack.pop ().GetValue());
			    EV_Plid l1( int( stack.pop ().GetValue() ) );
			    EV_Plid l2( int( rpn_ptr->GetPlid() ) );

			    l2.SubtractScalar (l1, scalar);

			    stack.push (double (l2));
			}
			break;
		      case PL_MINUS_LABEL:
			{
			    EV_Plid l1 (int (stack.pop ().GetValue()));
			    EV_Plid l2 (int (stack.pop ().GetValue()));

			    stack.push (double (l1.SubtractLabel (l2)));
			}
			break;
		      case SHARED_MEM_PTR:
		      case EDGE_TIMING_PTR:
                        {
			stack.push( rpn_ptr->GetShmptr().dref() );
			break;
                        }
		      case ASSIGN_TO:
			{
			    ExprValueType &numindexes = stack.pop ();
			    ev_ArrayCoordinate coord;
			    int dim = (int)(numindexes.GetValue());

			    if( dim != 0 ) {
				// Get number of indices off stack, then pop off each
				// of those indices and collect them into a coordinate.
				coord.SetNumDimensions(dim);
				for (int i = dim - 1; i >= 0; i--) {
				  ExprValueType &f2 = stack.pop ();
				  if (!IsInteger (f2.GetValue())) {
                                    EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ILLEGAL_ARRAY_INDEX", f2.GetValue());
				    BAIL_OUT_WITH_BAD_FLOAT;
				  }
				  int index = int(f2.GetValue());
				  if (index < 0) {
                                    EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_NEGATIVE_ARRAY_INDEX", f2.GetValue());
				    BAIL_OUT_WITH_BAD_FLOAT;
				  }
				  coord.SetCoord(i, index);
				}
			    }

			    ExprValueType &f1 = stack.pop ();

			    if ((sn == ev_AllSites)
                                || (EV_CURTP -> GetActiveSites ().IsSiteSet(sn))
                                || (IsStatusFlagSet(MULTI_VALUED) == FALSE))
                            {
			    	EVO_Parameter *param_ptr = rpn_ptr->GetParameterPtr();
			    	if (param_ptr != NULL)
			    	{
				    Expr *cell = param_ptr->GetExpr (EVO_Parameter::MEASURED);
				    EV_ASSERT1 (cell != NULL, "Cell pointer is NULL! (%s)", GetString ());

				    // LTXun05826 - update code so it works for
				    // arrays. Added this "no value" check and used
				    // it to replace the tr_no_float check that was
				    // originally in next if. This should probably include
				    // the proper check for strings as well but it
				    // wasn't being done before and in this spr I just
				    // want to fix array assignment.
				    boolean cell_has_no_value = FALSE;
				    if (cell->GetFundementalType() == EXPR_ARRAY) {
				      if (!cell->GetArrayId(sn).IsValid())
					cell_has_no_value = TRUE;
				    }
				    else if (cell->GetValue (sn) == TR_NO_FLOAT)
				      cell_has_no_value = TRUE;
				    
				    if (process_type == EXPR_PROC_EXEC || cell_has_no_value)
                                    {
                                       // if this expression is multivalued then
                                       // we are looping through the sites to
                                       // jam anyway (see the site loop near the
                                       // beginning of this function). If not,
                                       // then we need to send the value to the
                                       // cell for all active sites.
                                       if (IsStatusFlagSet(MULTI_VALUED))
                                       {
                                           if ((cell->GetFundementalType() == EXPR_STRING) && !f1.IsCharPtrNull ())
					       cell->JamString (f1.GetCharPtr(), sn);
					   else if (cell->GetFundementalType() == EXPR_ARRAY) {
					       if( dim == 0 ) {
						   // This MUST remain this way because the array ID may
						   // change if the array changes its multisitedness.
						   // If we don't use this method, that new ID will never
						   // make it back into the original expression.

        					   ev_ArrayId arr_id = cell->GetArrayId(sn);
        					   arr_id.DeepCopy( f1.GetArrayId() );
						   cell->Jam( arr_id, sn );
					       } else {
						   // since the MULTI_VALUED flag is set, upgrade the destination expression
                                                   // Jam will do this for the other cases (9/2010, SPR126431)
						   cell->ConvertToMultivalued ();

                                                   // (11/2010, SPR132438) tell the array it is mutli-valued directly
                                                   // I can't update ConvertToMultivalued to do that because it needs 
                                                   // to be able to get its expression's ArrayId in order to do it there 
                                                   // and there is path into it via evaluate->reparse->ConvertToMulitvalued
                                                   // that will cause a circular re-entry into evaluate
                                                   cell->GetArrayId(sn).SetMultiSiteFlag(true);
						   cell->GetArrayId(sn).SetFloatValue( f1.GetValue(), coord, sn );
					       }
					   } else
					       cell->Jam (f1.GetValue(), sn);
                                       }
                                       else
                                       {
                                          ev_SiteIterator Iter(EV_CURTP->GetEnabledSites());
                                          for (ev_SiteNumber site = Iter.Start();
                                               Iter.Done() == FALSE;
                                               site = Iter.Next())
                                          {
                                              if ((cell->GetFundementalType() == EXPR_STRING) && !f1.IsCharPtrNull())
                                                  cell->JamString (f1.GetCharPtr(), site);
					      else if (cell->GetFundementalType() == EXPR_ARRAY) {
						  if( dim == 0 ) {
						      // This MUST remain this way because the array ID may
						      // change if the array changes its multisitedness.
						      // If we don't use this method, that new ID will never
						      // make it back into the original expression.

						      ev_ArrayId arr_id = cell->GetArrayId(site);
						      arr_id.DeepCopy( f1.GetArrayId() );
						      cell->Jam( arr_id, site );
						  } else {
                                                      // (9/2010, SPR126431)
                                                      // upgrade expression to multisite if we are assigning to
                                                      // an output expression. Jam already does this for the other cases
                                                      if (cell->IsStatusFlagSet(OUTPUT_EXPR)) {
                                                          cell->ConvertToMultivalued ();

                                                          // (11/2010, SPR132438) see comment above for same spr
                                                          cell->GetArrayId(sn).SetMultiSiteFlag(true);
                                                      }
						      cell->GetArrayId(site).SetFloatValue( f1.GetValue(), coord, site );
						  }
                                             } else
                                                  cell->Jam(f1.GetValue(), site);
                                          }
                                       }
                                    }
			    	}
			    	else
			    	{
				    EvalError(__FILE__, __LINE__, ERR_EVERROR,"EXPR_ASSIGN_TO_NO_PARM", GetName());
				    ResetStatusFlag (EVAL_CYCLE_MARK);
				    SetInternalValue (BAD_FLOAT_NUMBER, sn);
				    return;
			    	}
			    }

			    // If the array id is valid then assume this is an array
			    if( f1.GetArrayId().IsValid() ) {
				// have to make this copy because I am pushing what was
				// just popped - i.e pushing same location stack
				// will use for result of push -- but for arrays
				// we invalidate the location we are pushing onto hence
				// we will overwrite the arrayId before we can copy it
				ev_ArrayId tempId( f1.GetArrayId() );
				f1.GetArrayId().Deallocate();
				stack.push_array(tempId);
			    } else {
				stack.push( f1 );
			    }
			}
			break;
		      case ASSIGN_TO_EXPR:
		      case ASSIGN_TO_HIDDEN:
		      // NOTE: ASSIGN_TO_HIDDEN can be tested via Expression Varriance SendTo in some cases.
			{
                            ExprValueType &flags = stack.pop ();
			    ExprValueType &f1 = stack.pop ();

			    Expr *expr = rpn_ptr->GetExprPtr();
			    EV_ASSERT1( expr != NULL, "Expression pointer is NULL! (%s)", GetString () );
			    if ((sn == ev_AllSites)
                                || (EV_CURTP -> GetActiveSites ().IsSiteSet(sn))
                                || (IsStatusFlagSet(MULTI_VALUED) == FALSE))
			    {
				if ((process_type == EXPR_PROC_EXEC) ||
				    expr->GetValue (sn) == TR_NO_FLOAT)
				{
				    if (IsStatusFlagSet(MULTI_VALUED))
				    {
					if (expr->GetFundementalType() == EXPR_STRING)
					  {
					    expr->JamString (f1.GetCharPtr(), sn);
					  }
					else
					  {
					    expr->Jam (f1.GetValue(), sn);
					  }
				    }
				    else
				    {
					if (expr->GetFundementalType() == EXPR_STRING)
					{
					    expr->JamString (f1.GetCharPtr(), ev_AllSites);
					}
					else
					{
					    expr->Jam (f1.GetValue(), ev_AllSites);
					}
				    }
				}
			    }
			    stack.push (f1);
			}
		        break;
                      case SKIP_FALSE:
                        {
                            ExprValueType &f1 = stack.pop ();
                            boolean do_skip = FALSE;
                            if ((int)f1.GetValue() == 0)
                                do_skip = TRUE;
                            int group_id = (int)rpn_ptr->GetValue();
                            
                            while (rpn_ptr->GetTokenType() != END_OF_RPN  && do_skip) {
                                rpn_ptr++;
                                if ((rpn_ptr->GetTokenType() == SKIP_POINT  ||
                                     rpn_ptr->GetTokenType() == SKIP_OTHER)
                                    && rpn_ptr->GetValue() == group_id)
                                    do_skip = FALSE;
                            }
                            
                            // hmmm... didn't find matching skip_point
                            EV_ASSERT1(rpn_ptr->GetTokenType() != END_OF_RPN,
                                       "Evaluate couldn't find SKIP_POINT for id %d",
                                       group_id);
                        }
                        break;
                      case SKIP_INDEX:
                        {
                            ExprValueType &f1 = stack.pop ();
                            int skpnt_wanted = (int)f1.GetValue();
                            int group_id = (int)rpn_ptr->GetValue();
                            if (skpnt_wanted != 1) {
                                int skpnt_cnt = 1;   // stuff after SKIP corresponds to 1
                                                     // first SKIP_POINT is 2
                                do {
                                    rpn_ptr++;
                                    if (rpn_ptr->GetTokenType() == SKIP_POINT  &&
                                        rpn_ptr->GetValue() == group_id)
                                        skpnt_cnt++;
                                    else if (rpn_ptr->GetTokenType() == SKIP_OTHER  &&
                                             rpn_ptr->GetValue() == group_id)
                                        // this is the default - use it
                                        skpnt_cnt = skpnt_wanted;

                                } while (rpn_ptr->GetTokenType() != END_OF_RPN  &&
                                         skpnt_cnt != skpnt_wanted);

                                        
                                // hmmm... didn't find matching skip_point
                                EV_ASSERT2(rpn_ptr->GetTokenType() != END_OF_RPN,
                                           "Evaluate couldn't find SKIP_POINT %d for id %d",
                                           skpnt_wanted, group_id);

                            }
                        }
                        break;
                      case SKIP_POINT:
                      case SKIP_OTHER:
                        {
                            int group_id = (int)rpn_ptr->GetValue();

                            // if we are here then we must have been processing
                            // a conditional clause and should skip to the matching end
                            for (rpn_ptr++; rpn_ptr->GetTokenType() != END_OF_RPN; rpn_ptr++)
                                if (rpn_ptr->GetTokenType() == SKIP_END  &&
                                    rpn_ptr->GetValue() == group_id)
                                    break;

                            // hmmm... didn't find matching skip_end
                            EV_ASSERT1(rpn_ptr->GetTokenType() == SKIP_END,
                                       "Evaluate couldn't find SKIP_END for id %d",
                                       group_id);
                        }
                        break;
                      case SKIP_END:
                        // Nothing to do...
                        // FYI - The group id is here - but we don't need it.
                        //int group_id = rpn_ptr->GetValue();
                        break;
                      case FUNCTION:        /* Function call */
                      case ARRAY_FUNCTION:  /* Function that returns an EXPR_ARRAY*/
                        {
                            extern ev_SiteNumber ev_ExprSite;
                            ev_ExprSite = sn;

                            // I need to call a different version of push if the
                            // function returns an array id.
                            void (expression_stack::*stack_func)(const ExprValueType &f)
                                = &expression_stack::func_push;
                            if (rpn_ptr->GetTokenType() == ARRAY_FUNCTION)
                                stack_func = &expression_stack::array_func_push;

			    // Get the parameter count
			    int num_params = rpn_ptr->GetFunctionParamCount();

			    // Make sure the number of parameters is within reason
			    if( num_params > ParseParameterStack::MaxSize ) {
				EvalError(__FILE__, __LINE__, ERR_EVERROR, "EXPR_EVAL_FUNC_PARMS",
				    rpn_ptr->GetFunctionParamCount(), 
				    tr_func_table[rpn_ptr->GetFunctionIndex()].name,
				    ParseParameterStack::MaxSize );
				BAIL_OUT_WITH_BAD_FLOAT;
			    }

			    // Make an array of arguments (this is done on the stack and
			    // should go away as we leave the scope of this case
			    ExprValueType **params = (ExprValueType **) alloca(
				sizeof(ExprValueType*) * num_params );
			    int param_num;

			    // Pop the args into the array in reverse order as it is a stack (this
			    // wouldn't allow for ref counting if we ever make that change.)
			    for( param_num = num_params-1; param_num >= 0; param_num-- ) {
				params[param_num] = &stack.pop();
			    }

			    // Call the function with two args, param count, and array of params
			    ExprValueType result = tr_func_table[rpn_ptr->GetFunctionIndex()].func(
				num_params, params );

			    // Deallocate the array IDs if need be
			    for( param_num = 0; param_num < num_params; param_num++ ) {
				if( params[param_num]->GetArrayId().IsValid() )
				     params[param_num]->GetArrayId().Deallocate();
			    }

			    // Set the multisite flag accordingly if the function is forced
			    // multivalue
			    if( tr_func_table[rpn_ptr->GetFunctionIndex()].Multivalued ) {
				result.SetMultiSiteFlag( TRUE );
			    }

			    // Push the result on the stack
			    (stack.*stack_func)(result);
			    break;
                        }
                      case USER_FUNCTION:
                        {
                            extern ev_SiteNumber ev_ExprSite;
                            ev_ExprSite = sn;
                            evm_MethodPtrRec *ptr = (evm_MethodPtrRec *) rpn_ptr->GetMidPtr();
                            EVO_UFMid *mid_ptr = (EVO_UFMid *) ptr->GetMidPtr ().dref ();

                            ExprValueType& hidden_value = stack.pop ();

                            if (process_type == EXPR_PROC_EXEC)
                            {
#if PHASE_EXEC_LIB
                                //
                                // D. Snitily 4/98 - I remove the code that was here
                                // for the "multi-site user function kludge". This
                                // code consisted of the following logic:
                                //      if (first_site == TRUE  ||  ...)
                                //        do the code I kept/modified for arrays and
                                //        store result in an array of user fn results
                                //      else
                                //        get the result stored in array of results
                                // But first_site was always TRUE.
                                // According to Mike C., this was part of an attempt
                                // to stop multiple executions of user functions such
                                // as prompt which *should not* be executed for each
                                // site. But the code here was not the solution, was
                                // not completed, but was never removed.
                                //

                                
                                evm_BaseUFMethod *base_uf_method_ptr = (evm_BaseUFMethod *) ptr->GetMethodPtr ();
                                // Doing a down-cast! - we "know" that the
                                // only type of evm_BaseMethod that can be
                                // used here is the UFMethod. 
                                
                                if(( base_uf_method_ptr == 0 ) ||       // no evm_method
                                   ( mid_ptr == 0 ) ||                  // no evo_mid
                                   (( mid_ptr->GetMidPtr() == 0 )
                                    ))
                                {
                                    char err_buf[ 2048 ];
                                    sprintf( err_buf, "\nEvaluating User "
                                             "Function:\n\n  User Function "
                                             "has been UNLINKED, the "
                                             "evaluation is not performed.  "
                                             "Please either take out that "
                                             "user function or, in case of "
                                             "a dynamic-linked user function"
                                             " relink that user function." );

                                    EvalError(__FILE__, __LINE__, ERR_EVERROR,"ERROR_1_STR", err_buf);
                                    break;
                                }
                                base_uf_method_ptr->LoadFields (&stack);
                                evm_ReturnValue rv = base_uf_method_ptr->ExecuteWrapper ();
                                // evFifoSync ();

                                // LTXun19382, diana: Add code to handle multi-site return values
                                boolean returnTypeIsGood = TRUE;
                                switch (mid_ptr->GetResultType ())
                                {
                                  case EXPR_REAL:
                                  case EXPR_ANY_REAL:
                                  case EXPR_RATIO:
                                  case EXPR_EXP_RATIO:
                                  case EXPR_FS_RATIO:
                                  case EXPR_DB:
                                  case EXPR_DB_UNKNOWN_REFERENCE:
                                  {
                                    if (rv.IsMultiValued())
                                      returnTypeIsGood =
                                        (rv.GetType () == evm_ReturnValue::IsMultiFloat
                                         || rv.GetType () == evm_ReturnValue::IsAnyMultiFloat);
                                    else
                                      returnTypeIsGood = (rv.GetType () == evm_ReturnValue::IsDouble
                                                  || rv.GetType () == evm_ReturnValue::IsAnyFloat);

    				    if( !returnTypeIsGood ) {
					EvalError(__FILE__, __LINE__, ERR_EVERROR,
                                          "EXPR_USER_FUNC_BAD_RETURN",
                                          EV_NS(mid_ptr->GetName()), 
                                          EV_NS(FundementalTypeName(mid_ptr->GetResultType())) 
                                          );

					BAIL_OUT_WITH_BAD_FLOAT;
				    }
                                    
				    if (rv.IsMultiValued())
                                      *hidden_value.GetFloatPtr() = rv.GetDouble (sn);
                                    else
                                      *hidden_value.GetFloatPtr() = rv.GetDouble ();
                                    break;
                                  }
                                  case EXPR_INTEGER:
                                  case EXPR_BOOLEAN:
                                    //case EXPR_PIN: // LTXtr07102 - Its defined as a separate enum value.
                                  case EXPR_ENUM:
                                  case EXPR_PAT_LABEL:
                                  {
                                    // I'm fudging a little here for the multi-site check
                                    // Multi-site EXPR_INTEGER, EXPR_ENUM, and EXPR_PAT_LABEL have 
                                    // EXPR_PAT_LABEL have ev_multi-int32 return types, and 
                                    // EXPR_BOOLEAN has ev_multi_boolean. So the way this is written 
                                    // I'm allowing some crossover, but it wouldn't cause a problem 
                                    // even if that happened so I'm not going to worry about it
                                    //   -- diana.
                                    switch (rv.GetType ()) {
                                      case evm_ReturnValue::IsInt:
                                        if (rv.IsMultiValued())
                                          returnTypeIsGood = FALSE;
                                        else
                                          *hidden_value.GetFloatPtr() = double (rv.GetInt ());
                                        break;
                                      case evm_ReturnValue::IsMultiInt:
                                        if (rv.IsMultiValued())
                                          *hidden_value.GetFloatPtr() = double (rv.GetInt (sn));
                                        else
                                          returnTypeIsGood = FALSE;
                                        break;
                                      case evm_ReturnValue::IsMultiInt32:
                                        if (rv.IsMultiValued())
                                          *hidden_value.GetFloatPtr() = double (rv.GetInt32 (sn));
                                        else
                                          returnTypeIsGood = FALSE;
                                        break;
                                      case evm_ReturnValue::IsMultiBoolean:
                                        if (rv.IsMultiValued())
                                          *hidden_value.GetFloatPtr() = double (rv.GetBoolean (sn));
                                        else
                                          returnTypeIsGood = FALSE;
                                        break;
                                      default:
                                        returnTypeIsGood = FALSE;
                                    }

    				    if( !returnTypeIsGood ) {
					EvalError(__FILE__, __LINE__, ERR_EVERROR,
                                          "EXPR_USER_FUNC_BAD_RETURN",
                                          EV_NS(mid_ptr->GetName()), 
                                          EV_NS(FundementalTypeName(mid_ptr->GetResultType()))
                                          );

					BAIL_OUT_WITH_BAD_FLOAT;
				    }

                                    break;
                                  }
                                  case EXPR_PIN: 
                                  {
                                    // LTXtr07102 - Its evc_Pgid, and not Int. So moved out of the upper
                                    // swtich case. It used to assert because it was not type IsInt.
                                    // Refer /vobs/src/include/Mid.hxx for enum definition.

    				    if( rv.GetType () != evm_ReturnValue::IsPgid ) {
                                      EvalError(__FILE__, __LINE__, ERR_EVERROR,
                                        "EXPR_USER_FUNC_BAD_RETURN",
                                        EV_NS(mid_ptr->GetName()), 
                                        EV_NS(FundementalTypeName(mid_ptr->GetResultType())) 
                                        );

					BAIL_OUT_WITH_BAD_FLOAT;
				    }

                                    *hidden_value.GetFloatPtr() = double (rv.GetPgid ());
                                    break;
                                  }
                                      
                                  case EXPR_STRING:
                                  {
                                    if( rv.IsMultiValued () )
                                        returnTypeIsGood = ( rv.GetType() ==
                                                             evm_ReturnValue::IsMultiString );
                                    else
                                        returnTypeIsGood = ( rv.GetType() ==
                                                             evm_ReturnValue::IsString );

    				    if( !returnTypeIsGood ) {
					EvalError(__FILE__, __LINE__, ERR_EVERROR,
                                          "EXPR_USER_FUNC_BAD_RETURN",
                                          EV_NS(mid_ptr->GetName()), 
                                          EV_NS(FundementalTypeName(mid_ptr->GetResultType())) 
                                          );

					BAIL_OUT_WITH_BAD_FLOAT;
				    }

                                    if( rv.IsMultiValued () )
                                        hidden_value.GetSmChrPtr()->strcpy (rv.GetString(sn), BASE_SHARED_SHMINFO);
                                    else
                                        hidden_value.GetSmChrPtr()->strcpy (rv.GetString(), BASE_SHARED_SHMINFO);

                                    break;
                                  }
                                  case EXPR_ARRAY:
                                    {
                                        if (rv.IsMultiValued())
                                          returnTypeIsGood =
                                            rv.GetType () == evm_ReturnValue::IsMultiArrayId;
                                        else
                                          returnTypeIsGood =
                                            rv.GetType () == evm_ReturnValue::IsArrayId;

					if( !returnTypeIsGood ) {
					    EvalError(__FILE__, __LINE__, ERR_EVERROR,
                                              "EXPR_USER_FUNC_BAD_RETURN",
                                              EV_NS(mid_ptr->GetName()), 
                                              EV_NS(FundementalTypeName(mid_ptr->GetResultType())) 
                                              );

					    BAIL_OUT_WITH_BAD_ARRAY;
					}

                                        evc_ArrayId evc_aid;
                                        if (rv.IsMultiValued())
                                          evc_aid = rv.GetArrayId(sn);
                                        else
                                          evc_aid = rv.GetArrayId();
                                        
                                        // Translate the evc_ArrayId to an ev_ArrayId.
                                        ev_ArrayId *aid = ev_ArrayId::Translate(evc_aid);

                                        // If it is null, then just leave the
                                        // hidden_value.GetArrayId() in its invalid state.
                                        if (aid)
                                            hidden_value.GetArrayId() = *aid;
                                    }
                                    break;
                                  case EXPR_NONE:
                                  {
                                      // If the user function actually executed,
                                      // we know that EXPR_NONE is allowed for
                                      // the expression.  So, don't produce an
                                      // error simply because it's EXPR_NONE,
                                      // otherwise you can't execute Cadence
                                      // procedures.  2003-10-09 jhj
				      BAIL_OUT_WITH_BAD_FLOAT;
                                  }
                                  case EXPR_SHMPTR:
                                  case EXPR_ANY:
                                  case EXPR_ILLEGAL_TYPE:
                                  default:
                                  {
				      EvalError(__FILE__, __LINE__, ERR_EVERROR,
                                        "EXPR_USER_FUNC_BAD_RETURN",
                                        EV_NS(mid_ptr->GetName()), 
                                        EV_NS(FundementalTypeName(mid_ptr->GetResultType())) 
                                        );

				      BAIL_OUT_WITH_BAD_FLOAT;
                                  }
	                        }

				// Pass the bailout back up a level if we have one
				if ( ExprStackFrame::StatusAbortEval() ) break;
#endif
                            }   /* if process_type */
                            else
                            {
                                int num_args = mid_ptr->GetNumOfArgs ();
                                for (int index = 0; index < num_args; index++)
                                {
                                    ExprValueType &arg = stack.pop();

                                    // if it's an array, do the deallocation
                                    if (arg.GetArrayId().IsValid())
                                        arg.GetArrayId().Deallocate(); 
                                }
                            }
                            if (mid_ptr->GetResultType () == EXPR_STRING)
                                stack.push (hidden_value.GetSmChrPtr()->dref ());
                            else if (mid_ptr->GetResultType () == EXPR_ARRAY)
                                stack.push_array(hidden_value.GetArrayId());
                            else
                                // D. Snitily, 9/98 - change this to func_push so
                                // that TR_NO_FLOAT triggers a bail_out.
                                stack.func_push (*hidden_value.GetFloatPtr());
                        }       /* case USER_FUNCTION */
                        break;
                      case UTL_USER_FUNCTION:
                        {
                            extern ev_SiteNumber ev_ExprSite;
                            ev_ExprSite = sn;
                            ExprValueType& hidden_value = stack.pop ();
                            UTL_FuncCallExec *funcExec = rpn_ptr->GetUtlMidPtr();
                            const ExprType &retType = funcExec->GetReturnType();

                            if (process_type == EXPR_PROC_EXEC)
                            {
#if PHASE_EXEC_LIB
                              ExprValueType ufRet = 
                                funcExec->ExecuteUserFunction(&stack, *this);
                              switch (retType.GetType()) {
                                case EXPR_REAL:
                                case EXPR_ANY_REAL:
                                case EXPR_BOOLEAN:
                                case EXPR_ENUM:
                                case EXPR_INTEGER:
                                case EXPR_UNSIGNED:
                                case EXPR_PIN:
                                  *hidden_value.GetFloatPtr() = ufRet.GetValue();
                                  break;
                                case EXPR_STRING:
                                  hidden_value.GetSmChrPtr()->strcpy(ufRet.GetString(), BASE_SHARED_SHMINFO);
                                  break;
                                case EXPR_ARRAY:
                                {
                                  ev_ArrayId *aidPtr = (ev_ArrayId*)hidden_value.GetTempPtr();
                                  *aidPtr = ufRet.GetArrayId();
                                  break;
                                }
                                case EXPR_OBJECT_REF:
                                case EXPR_ANY_OBJECT_REF:
                                  *hidden_value.GetTempBaseSymbolPtr() = ufRet.GetTempBaseSymbol();
                                  break;
                                  
                                case EXPR_PAT_LABEL:
                                  // I don't have a solution for this one
                                case EXPR_RATIO:
                                case EXPR_EXP_RATIO:
                                case EXPR_FS_RATIO:
                                case EXPR_DB:
                                case EXPR_DB_UNKNOWN_REFERENCE:
                                  // the rest of these I am not sure how they can
                                  // ever be the return type...
                                default:
                                  break;
                              }
#endif
                            }
                            else
                            {
                                int num_args = funcExec->GetNumParams();
                                for (int index = 0; index < num_args; index++)
                                {
                                    ExprValueType &arg = stack.pop();

                                    // if it's an array, do the deallocation
                                    if (arg.GetArrayId().IsValid())
                                        arg.GetArrayId().Deallocate(); 
                                }
                            }
                            ExprFundementalType retFundType = retType.GetType();
                            if (retFundType == EXPR_STRING)
                                stack.push (hidden_value.GetSmChrPtr()->dref ());
                            else if (retFundType == EXPR_ARRAY) {
                                ev_ArrayId *aidPtr = (ev_ArrayId*)hidden_value.GetTempPtr();
                                stack.push_array(*aidPtr);
                            }
                            else if (retType.IsObjectRef()) {
                                BaseSymbol *baseSymbolPtr = 
                                  hidden_value.GetTempBaseSymbolPtr()->dref();
                                ExprValueType tempBaseSymbol;
                                tempBaseSymbol.SetTempBaseSymbol(baseSymbolPtr);
                                stack.push(tempBaseSymbol);
                            }
                            else
                                // using func_push so TR_NO_FLOAT triggers a bail_out.
                                stack.func_push (*hidden_value.GetFloatPtr()); 
                        }
                        break;
                      case L_PAREN:
                      case R_PAREN:
                      case END_OF_RPN:
                      {
                        tr_error_handler (FATAL, EXPR, TR, "EXPR_UNKNOWN_TOKEN", 0, __FILE__, __LINE__, rpn_ptr->GetTokenType());
                        break;
                      }
                      default:
                      {
                        tr_error_handler (FATAL, EXPR, TR, "EXPR_UNKNOWN_TOKEN", 0, __FILE__, __LINE__, rpn_ptr->GetTokenType());
                        break;
                      }
                    }   /* switch token */

                    if (ExprStackFrame::StatusAbortEval()) {

			// Get the next RPN node
			RpnNode *next_rpn_ptr = rpn_ptr+1;

			// If our next node is a function call to valid() then allow execution
			// to continue.
			if( ( next_rpn_ptr->GetTokenType() == FUNCTION ||
			    next_rpn_ptr->GetTokenType() == ARRAY_FUNCTION ) &&
			    next_rpn_ptr->GetFunctionIndex() == tr_func_table_valid_id ) {

			    ExprStackFrame::UnAbortEval();
			} else {

			    // Really bail out otherwise
			    break;
			}
		    }

                }       /* for rpn_index */

                ExprValueType& temp_value = ExprStackFrame::StatusAbortEval() ? stack.pop () : stack.final_pop ();       /* The final result of
                                                                                                   the RPN expression */

                // SPR140236 - I made some changes to my display-if logic in this SPR.
                // display-if reacts to SetExprChange when status is ChangedExprValue
                // It retrieves the value, which will still think it NeedsEval if the 
                // value is bad and that gives me a circular dependency. I decided
                // that the EVAL_CYCLE_MARK should be reset before SetInternalValue
                // is called.  That seems reasonable to me since this is intended to
                // catch circularities during evaluation and we are done with the
                // eval loop. The flag was already being reset before SetInternalValue
                // is called in one place above, and I changed one other place to be
                // consistent as well.
                ResetStatusFlag (EVAL_CYCLE_MARK);    
            
                ExprFundementalType ftype = result_type.GetType();
                if ((ftype == EXPR_STRING) || (ftype == EXPR_ANY_OUTPUT_REF) || (ftype == EXPR_OUTPUT_REF))
                {
                    if (ExprStackFrame::StatusAbortEval() ||
			temp_value.GetValue() == TR_NO_FLOAT || temp_value.GetValue() == BAD_FLOAT_NUMBER)
                        temp_value.SetCharPtr( "" );
		    else {
			// NOTE: This always needs to be done BEFORE SetInternalValue
			// or sites may be evaluated unnecessarily
                        non_const_this->ResetNeedsEvalFlag ();
		    }
                        
                    if (temp_value.IsCharPtrNull())
                        temp_value.SetCharPtr( "" );

                     if(( value.GetString() == NULL ) ||
                        ( strcmp( EV_NS( value.GetString() ), temp_value.GetCharPtr() )))
                     {
                        sm_chrptr a_tmp( temp_value.GetCharPtr(), BASE_SHARED_SHMINFO );
                        SetInternalValue( a_tmp, sn, FALSE );/* Save the new string */
                        a_tmp.free();
                     }
                }       /* if Type == STRING */
                else if (result_type.IsObjectRef())
                {
                    if (ExprStackFrame::StatusAbortEval() ||
			temp_value.GetValue() == TR_NO_FLOAT ||
                        temp_value.GetValue() == BAD_FLOAT_NUMBER) {
                      temp_value.SetBaseSymbolPtr(NULL);
                    }
                    else {
                      temp_value.SetBaseSymbolPtr(temp_value.GetTempBaseSymbol());
                    }
                    
                    temp_value.SetTempBaseSymbol(NULL); // null out the temp void*

                    // NOTE: This always needs to be done BEFORE SetInternalValue
                    // or sites may be evaluated unnecessarily
                    non_const_this->ResetNeedsEvalFlag ();
                    
                    SetInternalValue(temp_value, sn, FALSE);
                } 
                else
                {
                        // This type of string is never used by evaluate, so make sure it's
                        // clear in the result, this keeps us from constantly making sure
                        // it's clear during evaluation.
                        temp_value.SetStringNull();

                        // diana, 8/2005, spr 99362
                        // if this is an array, then make sure the floating point
                        // field in the ExprValueType is set to 0 -- if a TR_NO_FLOAT
                        // got put in there, then that will make ValueFormat return
                        // "??" instead of the correct display for arrays
                        if (result_type.GetType () == EXPR_ARRAY)
                        {
                          temp_value.SetValue(0.0);
                          
                          // If our type is fixed, and the array data type is float, 
                          // int or unsigned, then we will need to make a copy and
                          // translate the data if the type in the new result does
                          // not match our result_type.
                          ev_ArrayId resultId = temp_value.GetArrayId();
                          if (resultId.IsValid()  &&  IsStatusFlagSet(FIXED_TYPE)) {
                            const ExprType *myArrayType = result_type.GetIndirectType();
                            if (myArrayType) {
                              ExprFundementalType myType = myArrayType->GetType();
                              ExprFundementalType newType = 
                                resultId.GetDataType().GetType();

                              // I think it is sufficient to look at my fundemental type,
                              // because if it is one of these, and the other array
                              // was accepted, then it has to be one of these too.
                              bool needCopy = false;
                              if (myType != newType && 
                                  (myType == EXPR_REAL || myType == EXPR_ANY_REAL ||
                                   myType == EXPR_INTEGER || myType == EXPR_UNSIGNED))
                              {
                                needCopy = true;

                                // it's ok if my type is EXPR_ANY_REAL and the new type
                                // is EXPR_REAL or ANY_REAL, not ok for any other combo..
                                // note that it might be ok for me to be REAL and the 
                                // new one to be ANY_REAL if the units match, but I
                                // don't think that case can happen in the context I
                                // am coding this for, which is putting arrays into
                                // expressions that are method/function parameters in 
                                // user's unison source code
                                if (myType == EXPR_ANY_REAL && 
                                    (newType == EXPR_ANY_REAL || newType == EXPR_REAL))
                                  needCopy = false;
                              }

                              if (needCopy) {
                                ev_ArrayId newId(TRUE);
                              
                                ExprType myArrayType(result_type);
                                const ExprType *dataType = myArrayType.GetIndirectType();
                                const ExprType *indexType = myArrayType.GetArrayIndexType();

                                // Check these to be safe but this should never
                                // happen -- if it does just don't do the copy and if 
                                // I ever get an SPR then I will have a use case for
                                // how it can happen.
                                if (dataType != NULL  &&  indexType != NULL) {
                                  newId.SetDataType(*dataType);
                                  newId.SetIndexType(*indexType);

                                  // CopyData will make all the correct conversions
                                  // between float, int and unsigned data
                                  newId.CopyData(resultId);
                                  ev_ArrayId &tempId = temp_value.GetArrayId();
                                  tempId = newId;
                                }
                              }
                            }
                          }
                        }

                        
			/* Everything besides strings are actually numbers */
			/* HELP should generate an error message if bailed on
			   BAD_FLOAT_VALUE */
			if (ExprStackFrame::StatusAbortEval())
			{
			    /* HELP - what (if anything) should be done here. Get
			       here when the expression evaluates to either
			       BAD_FLOAT_NUMBER or TR_NO_FLOAT. Presumably, the
			       BAD_FLOAT_NUMBERs will already have generated an
			       error message, and TR_NO_FLOATs can be silent. */
			}
			else
			{
			    // NOTE: This always needs to be done BEFORE SetInternalValue
			    // or sites may be evaluated unnecessarily
			    non_const_this->ResetNeedsEvalFlag ();
			}

			SetInternalValue (temp_value, sn, FALSE);

		    // Have to deallocate popped arrays after we are done with them...
		    if (temp_value.GetArrayId().IsValid()) {

			// If we're an array mark the bits informing us the TPA is out of sync
			if (!ExprStackFrame::StatusAbortEval() && result_type.GetType () == EXPR_ARRAY )
			{
			    // NOTE: Use the temp_value to get around doing a GetValueFast(),
			    // if SetInternalValue() ever makes its own ID this won't work.
			    // This is also why we don't do it in the else condition of the
			    // bailout, as the temp_value has been nuked by then.
			    temp_value.GetArrayId().ResetLoaded();
			}

			temp_value.GetArrayId().Deallocate();
		    }
                }       /* if STRING else */
            }  /* rpn_ptr != NULL */
            else
            {  /* rpn_ptr == NULL */
                ResetStatusFlag (EVAL_CYCLE_MARK);  // see note above about SPR140236
                SetInternalValue (TR_NO_FLOAT, sn, FALSE);
                TR_DEBUG2 (EXPR, BIT_23, 0, "    Expr::Evaluate()=%g NULL RPN! %s", GetInternalValue (sn).GetValue(), Id ());
            }  /* rpn_ptr == NULL */
        }      /* while site_list != ev_NoSite */
    }          /* if ! JAMMED */
    else
    {          /* if JAMMED */
	non_const_this->UpdateGeneration();
	non_const_this->UpdateUserUnitCount();

        ResetStatusFlag (EVAL_CYCLE_MARK);       // see note above about SPR140236
        if (IsStatusFlagSet (LIMITED_PERSISTANCE))
        {
            /* The value is valid only if it is newer than the
               Transaction/Persistance value in the TestProgram object.
               Otherwise, set it to TR_NO_FLOAT. */
            if (EV_CURTP->GetPersistance (persistance_index) > GetTransactionCount ())
                SetInternalValue (TR_NO_FLOAT, site_number, FALSE);
        }      /* if LIMITED_PERSISTANCE */
        else
            non_const_this->ResetNeedsEvalFlag ();
    }          /* if ! JAMMED else */
 
    TR_DEBUG5 (EXPR, BIT_23, 0, "Exit Expr::Evaluate(site=%d,%s)=%g, status=%04x %s",
               site_number, BooleanName (just_jammed), GetInternalValue (site_number).GetValue(), status, Id ());
    return;
}              /* Expr::Evaluate() */

#ifdef PHASE_EXEC_LIB
double Expr::
RpnGetDouble (expression_stack * stack)
{
    return stack->pop ().GetValue();
};

int Expr::
RpnGetInt (expression_stack * stack)
{
    return int (stack->pop ().GetValue());
};
      
unsigned32 Expr::RpnGetUnsigned (expression_stack *stack)
{
  return stack->pop().GetUnsignedValue();
}

evc_Pgid Expr::
RpnGetPin (expression_stack * stack)
{
    return evc_Pgid (int (stack->pop ().GetValue()));
};

evc_ArrayId Expr::
RpnGetArrayId (expression_stack * stack)
{
    // Whenever we are done with a popped array id it needs to be deallocated
    // The other "RpnGet" functions assume that the array ids are invalid
    // (don't want to add the overhead of checking to be sure).
    ExprValueType &top = stack->pop();
    evc_ArrayId rtnVal(top.GetArrayId());
    top.GetArrayId().Deallocate();
    return rtnVal;
};

int32 Expr::
RpnGetPatternLabel (expression_stack * stack)
{
    return int (stack->pop ().GetValue());
};

const char* Expr::
RpnGetString (expression_stack * stack)
{
    return stack->pop ().GetCharPtr();
};
      
BaseSymbol* Expr::RpnGetObject (expression_stack *stack)
{
  return stack->pop().GetTempBaseSymbol();
}

ExprValueType Expr::
RpnGet(expression_stack* stack)
{
    ExprValueType &top = stack->pop();
    ExprValueType rtnVal(top);

    // If this is an array id, then we need to deallocate the stack entry that we
    // just popped...
    if (top.GetArrayId().IsValid())
        top.GetArrayId().Deallocate();
    
    return rtnVal;
}

#endif

//
// Local Variables:
// c-file-style: "envision"
// End:
//
