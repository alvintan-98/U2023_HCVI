//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: Axis.hxx
// Created: Apr 19, 1995
// Description:
//    Basically a holder for a list of EVO_Variances.
//
// Proposed Ascii IO:
//   Below is a proposed syntax for the the axis and its associated pieces.
//   
//    Axis <axis_name> {
//      Title = "<title>";
//      NumSteps = Expr;
//      ExprVariance {
//          Start = Expr;
//          Stop = Expr;
//          NumSteps = Expr;
//          PinFilter = Expr;
//          SendTo = n1, n2, n3, n4, n5;
//      }
//      ParameterVariance {
//          Start = Expr;
//          Stop = Expr;
//          NumSteps = Expr;
//          Parameter = p1, p2, p3, p4;
//          PinFilter = Expr;
//      }
//      SpecVariance {
//          NumSteps = Expr;
//          StartContext = context;
//          StopContext = context;
//          Reference = parameter;
//          RefStart = Expr;
//          RefStop = Expr;
//          PinFilter = Expr;
//      }
//      RelativeVariance {
//          Parameter = parameter;
//          Start = Expr;
//          Stop = Expr;
//          NumSteps = Expr;
//          Filter = f1, f, f3;
//          Direction = dir;
//          PinFilter = Expr;
//      }
//      AbsoluteVariance {
//      }
//    }
//    

#ifndef AXIS_HXX
#define AXIS_HXX

#define AXIS_TM_COMPAT 1
#define MAX_ALLOWED_STEPS 16000

#include <symtab.hxx>
#include <Lookup.hxx>
#include <PinGroupExpr.hxx>
#include <MasterCellList.hxx>
#include <EVO_Variance.hxx>

#include <array_typedefs.hxx>
#include <Multi_evS_search_errors.hxx>

enum evS_search_types
{
    EVS_USER_DEFINED,	// user defined search
    EVS_USE_PREVIOUS,	// keep previous method
    EVS_BINARY_SEARCH,	// standard binary search
    EVS_LINEAR_SEARCH,	// standard linear search
    EVS_BIN_LIN_SEARCH,	// standard binary-linear search
    EVS_LIN_LIN_SEARCH,	// two pass linear search
    EVS_LIN_PASS_TO_FAIL_SEARCH,
    EVS_LIN_FAIL_TO_PASS_SEARCH,
    EVS_BIN_SETUP_BY_MICROFLOW_SEARCH,
    EVS_LIN_SETUP_BY_MICROFLOW_SEARCH,
    EVS_BIN_TEST_BY_MICROFLOW_SEARCH,
    EVS_LIN_TEST_BY_MICROFLOW_SEARCH
};



enum evS_characterization_events
{
    EVS_CHAR_EXECUTION,			/* normal state during characterization */
    EVS_CHAR_START_EVENT,		/* start event called by Plot, Char, Margin */
    EVS_CHAR_SETUP_EVENT,		/* setup event called by each Axis as it gets readied */
    EVS_CHAR_RESTORE_EVENT,		/* parameter restore event called by each Axis at end */
    EVS_CHAR_END_EVENT,			/* end event called by Plot, Char, Margin */
    EVS_CHAR_NUM_EVENTS
};


class EVO_Axis
  : public BaseSymbol
{
  public:
    EVO_Axis(const char *name = NULL );
    EVO_Axis(const EVO_Axis &axis);
    ~EVO_Axis();

    boolean ChangeNumberOfSteps(const char* num);
    boolean ChangeNumberOfSteps(int num);
    boolean IsValidSteps() const; //return TRUE if steps <=MAX_ALLOWED
    
    // sets how man steps are to be manipulated on this axis.

    void SetTitle(const char *title);
    const char *GetTitle() const { return (char *)Title; }

    int GetNumberOfSteps() const;
    // returns the number of data points set on this axis.  Will return a
    // positive number if everything is correct, and a negative number
    // otherwise.
    const char* GetNumberOfSteps(ev_ExprDisplayMode mode) const
    {
	if (mode == ev_ShowExpr || (IsValidSteps() == TRUE))
	    return NumberOfSteps.DisplayCell(mode);
	else
	    return "1";
    }

    const Expr* GetNumberOfStepsExpr() const { return &NumberOfSteps; }
    
    const char* GetNumberOfStepsName() const { return NumberOfSteps.GetName(); }
    
    int GetNumVariances() const { return NumVariances;}

    EVO_Variance* GetVariance(int which) const;
    EVO_Variance* AllocVariance(EVO_Variance::VarianceType, int which = -1);
    // Allocate a new variance at position which. If which == -1, then search
    // for an empty slot.
    void DeleteVariance(int which);
    void InsertVariance(int which, EVO_Variance* = NULL);

    // LTXun20396 - Add expression that will be evaluated at the end of the
    // execution of each Axis step. Each execution context that executes the axis
    // will be responsible for evaluating this expression at the right point,
    // e.g. after the corresponding test is executed.
    boolean SetPostProcessExpr(const char *);
    const Expr* GetPostProcessExpr() const { return PostProcessExpr.dref(); }
    const char* GetPostProcessExpr(ev_ExprDisplayMode mode) const;
   
    // This is so the callers of EvaluatePostProcessExpr can do so conditionally
    // only when the expression is valid and hence avoid multiple error reporting
    // if the expr does not parse.
    boolean PostProcessExprIsValid() const { return PostProcessExprValid; }

    // This was also added for LTXun20396 - returns the current step being executed.
    int GetCurrentStep() const { return CurrentStep; }

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS)
    boolean Execute(int step, int which_function = -1);
    boolean Execute(Expr const & step, int which_function = -1);
    boolean Reduce(EV_Mcl &mcl);
    // calls Reduce for each Function
    void SaveState();
    bool RestoreState();
    // Restores all of the SendTo's in all of the AxisFunctions to their
    // original value
    void Setup(bool setupInternal = true);
    // make sure that each variance is properly set up for execution.
    void Cleanup();
    // make sure all the cleanup has happened for each variance.
    void EvaluatePostProcessExpr();
    // call Evaluate on the PostProcessExpr
 
    // The above will usually be called as follows:
    // 1. SaveState
    // 2. Setup
    // 3. Reduce
    // 4. Execute
    // 5. EvaluatePostProcessExpr
    // 6. Cleanup
    // 7. RestoreState

    // D. Snitily, LTXun05251 - added these functions as a generalization for callers
    // that were doing GetStartPtr()->GetValue() because e.g. the Expression Variance
    // does not have a Start expression when the user uses the Algorithm field.
    double GetStartValue(int which, int site = ev_AllSites);
    double GetStopValue(int which, int site = ev_AllSites);
    const char * GetVarianceUnit(int);

    // D. Snitily, LTXun20396 -- add this one so PostProcessExpr evaluation
    // has access to it.
    double GetValue(int which, int site = ev_AllSites);
  
#endif

    static const SharedString* GetSharedString(const char*string);

#if AXIS_TM_COMPAT
    // WRAPPERS
    // These member functions are supplied for compatibility with the old axis
    // implementation. This is mainly to support the use of the axis in
    // tm_globals.cxx (and therefore I've only done the wrappers for those
    // functions used there). They are all inlined below. 

    Expr* GetStartPtr(int);
    Expr* GetStopPtr(int);
    int GetNumSendTos(int) const;
    const char* GetSendTo(int,int) const;
    boolean ChangeFilter(int which, const char* filter);
    EV_Pgid GetFilterPgid (int which) const;
#endif

    void SaveFilter(int which);
    boolean RestoreFilter(int which);
    void ArtTest();

    void BuildTag(char *tag);

    bool HasSavedState() const { return HaveSavedState; }
  
  private:
    sm_chrptr Title;
    Expr NumberOfSteps;
    boolean ErrorShown;  
    int NumVariances;
    int NumVarianceAllocs;
    EVO_VarianceArray Variance;
    // This is the number of times that AllocVariance has been called on this
    // axis. It's used to format the tags for the variances.

    // LTXun20396 - Add expression that will be evaluated at the end of the
    // execution of each Axis step. Also added variable to track which step is 
    // being executed;
    ExprPtr PostProcessExpr;
    boolean PostProcessExprValid;  
    int CurrentStep;

    // This is set to true when SaveState is called and cleared in RestoreState.
    // It was added for SPR132703 so that RestoreState can avoid iterating its
    // variances if there is no state saved.
    bool HaveSavedState;

    EVO_Variance *GetVariancePtr(int which) const;
    virtual void DebugDump__vtl(FILE *file = stderr,
				unsigned int indent = 0,
				const char* selector = NULL) const;

    virtual void HardReset__vtl();
    // Added for LTXun06049 - restores the PinFilter expression in all the variances.

    virtual boolean ReadyToExecute__vtl() const;

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS)
    //To remove warning EVO_Axis::Execute hides the function BaseStatusObj::Execute().
    boolean Execute() { EV_ASSERT0(FALSE ,"Method not defined"); return FALSE ; }
#endif

    virtual void SetAncChange__vtl(BaseStatusObj* obj,
	  			   const EVO_Status& status,
				   EVO_StatusData* data);
    // Ancestor change actions.

};


#endif
