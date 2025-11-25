//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_BaseVariance.hxx
// Created: Apr 19, 1995
// Description:
//     The EVO_Variance is (logically, not actually) an abstract base class
//     which guarantees a certain interface to the Axis object. Essentially the
//     Axis is container for a bunch of variances.
//

#ifndef EVO_Variance_HXX
#define EVO_Variance_HXX

#include <BaseSharedObject.hxx>
#include <symtab.hxx>
#include <MasterCellList.hxx>
#include <EV_Buf.hxx>
#include <Pgid.hxx>

#include <array_typedefs.hxx>
class EVO_Axis;
class EVO_ParameterVariance; // forward declaration
class EVO_ExprVariance; // forward declaration
class EVO_SpecVariance; // forward declaration
class EVO_RelativeVariance; // forward declaration
class EVO_Parameter; // forward declaration

// This class essentially provides a virtual interface to the different variance
// actions (i.e. parameter and spec variance).
class EVO_Variance
: public BaseSharedObject
{
  public:
    enum VarianceType
    // This enumeration describes the type of the derived class. It's main
    // purpose is in supporting the virtual function interface (for more
    // information on this kludge, see
    // $ms/4gl/class/symtab/BaseSymbol_VptrKludge.c
    {
        PARAMETER,
        // Manipulates the value of one parameter object at a time.
        SPEC,
        // Manipulates the contents of an entire spec sheet as a percentage
        // between two endpoints.
        EXPRESSION,
        // This is the old behavior of the axis which still needs to be
        // supported. (HELP!!! Do we?)
        RELATIVE,
        ABSOLUTE
        // Are there others?
    };

    VarianceType GetType() const; // inlined below.
    const char* GetTypeStr() const; // inlined below.
    
    const char* GetFunction(ev_ExprDisplayMode) const;
    const char* GetFunction() const;
    // This is the only interface the tool has for displaying the values of
    // these variance expressions. All of these are inlined below.
    const ExprType& GetFunctionType() const;// inlined below

    void SavePinFilter();
    boolean RestorePinFilter();
  
    boolean SetPinFilter(const char* filter); // inlined below
    const char* GetPinFilter() const; // inlined below
    EVO_PinGroupExpr* GetPinFilterExpr(); // inlined below
    EV_Pgid GetPinFilterPgid() const; // inlined below
    boolean BuildFunction(const char* start_name,
                          const char* stop_name,
                          const char* inc_name,
                          const char* steps_name,
                          const char* function);

    // START VIRTUAL WRAPPERS: These are all inlined below
    void Destruct();
    // Destruct is a wrapper around the virtual destructor (below).

#if PHASE_EXEC_LIB
    boolean Setup();
    bool Setup(bool setupInternal);
    // Execute this before all execution happens. This gives the variance a
    // chance to anything special that it needs to to get ready.
    boolean Execute(int step_num);
    boolean Execute(Expr const & step_expr);
    // Set the value in this variance to the value at step number step_num of
    // 'of_steps' which is the number of steps in the axis object (this is used
    // to interpolate with the value of NumberOfSteps).
    boolean Cleanup();
    // clean up the variance object after execution is completely done.
    
    boolean  Reduce(EV_Mcl&);
    // Reduce the contents of the given MasterCellList to only those values that
    // are modified by this variance.
    void SaveState();
    // Allows the variance to save the previous state of all the things its
    // varying so that it can be restored later.
    void RestoreState();
    // Restore the objects that are varied to their original state.

    // D. Snitily - added these for LTXun05251 - should be used instead of
    // e.g. GetStartPtr()->GetValue() because not all variances have
    // start and stop pointers.
    double GetStartValue(int site = ev_AllSites);
    double GetStopValue(int site = ev_AllSites);
    const char *GetVarianceUnit();

#endif

    EVO_ParameterVariance* CastToParameterVariance();
    EVO_ExprVariance* CastToExprVariance();
    EVO_SpecVariance* CastToSpecVariance();
    EVO_RelativeVariance* CastToRelativeVariance();
    // The above three member functions are provided as a way to safely downcast
    // an EVO_Variance to one of those three. If you have a pointer to an
    // EVO_Variance, and you need one of the above, call the function, and if
    // you get back a non-null result, you have safely cast to that
    // type. Otherwise, you haven't. For a more complete discussion of safe
    // down-casting, information see "Effective C++" by Scott Meyers.

    const char* GetStart(ev_ExprDisplayMode=Expr::GetDisplayMode()) const;
    const char* GetStop(ev_ExprDisplayMode=Expr::GetDisplayMode()) const;
    const char* GetIncrement(ev_ExprDisplayMode=Expr::GetDisplayMode()) const;
    const char* GetStep(int which, ev_ExprDisplayMode=Expr::GetDisplayMode());
    const char* GetNumberOfSteps(ev_ExprDisplayMode=Expr::GetDisplayMode()) const;
    const Expr* GetStartExpr() const;
    const Expr* GetStopExpr() const;
    const Expr* GetIncrementExpr() const;
    const Expr* GetNumberOfStepsExpr() const;
    boolean ChangeStart(const char* start);
    boolean ChangeStop(const char* stop);
    boolean ChangeIncrement(const char* inc);

    boolean AddVariable(EVO_Parameter*, int = -1);
    boolean AddVariableNamed(const char*, int = -1);
    const char* GetVariableName(int = 0) const;
    const EVO_Parameter* GetVariable(int = 0) const;
    void DelVariable(int = 0);
    // New API for CharTool
    // Set will change a sendto, it will not insert
    bool SetVariableName(int index, const char * name);
    // Insert will insert a new sendto at the index, pushing other values down one
    bool InsertVariableName(int index, const char * name);

    
    int GetNumVariables() const;
    boolean IsExecutable() const { return Executable; }
    double GetValue(int site = ev_AllSites) const;
    
    const ExprType& GetVariantType() const;
    // returns the expr type that is being varied.
    
    static int GetRealSite(int site);
    void DebugDump(FILE*, int) const;
    // void Save(FILE*, int);
    // END VIRTUAL_WRAPPERS

    static EVO_Variance* NewVariance(VarianceType, const char* tag, BaseSymbol* parent, 
				     const ev_ShmDebugInfo &debugInfo);
    static EVO_Variance* NewVariance(const EVO_Variance* other, BaseSymbol* parent, 
				     const ev_ShmDebugInfo &debugInfo);

    EVO_Axis* GetParent() const; // inlined below

    static const SharedString* GetSharedString(const char*string);
    static const SharedString* StartName();
    static const SharedString* StopName();
    static const SharedString* IncrementName();
    static const SharedString* FunctionName();
    static const SharedString* PinFilterName();

    // Returns true if Executable
    bool JamStep(int step_num);
    bool JamStep(Expr const & step_num);
    // Returns Function
    double GetFunctionValue(int site = ev_AllSites) const;
    const Expr & GetFunctionExpr() const;
  protected:
    // The following constructors are protected because they should never be
    // called directly, but rather only from the derived classes.
    EVO_Variance(VarianceType, const char* tag, BaseSymbol* parent);
    EVO_Variance(const EVO_Variance&, BaseSymbol* parent);
    EVO_Variance(const EVO_Variance&, BaseSymbol* parent, const char *tag);

    boolean SetExecutable(boolean executable)
    {
        Executable = executable;
        return Executable;
    }


    void SetVptr() const;
    // sets the value of __vptr depending on the VarianceType. The
    // implementation of this call is in a separate file (VirtualAxis.cxx). Note
    // that this should *NEVER* be overloaded by the derived classes. All of the
    // virtual functions names will begin with v_. Note that these should never
    // be called directly, but rather throught the wrapper (above). Although
    // this is a const member function, it does modify some internal data
    // (i.e. the vtable pointer). But this does not affect the state of the
    // object, so it is considered const.

    // START VIRTUAL DECLARATIONS: Note that all of the virtual declarations
    // must be in the base class at all times (i.e., not ifdef'd out in
    // different PHASES) because the virtual table would be out of sync
    // otherwise.
    virtual boolean v_Setup();
    virtual bool    v_Setup(bool setupInternal);
    virtual boolean v_Execute(int step_num);
    virtual boolean v_Execute(Expr const & step_num);
    virtual boolean v_Cleanup();
    virtual boolean v_Reduce(EV_Mcl&);
    virtual void v_SaveState();
    virtual void v_RestoreState();
    virtual EVO_ParameterVariance* v_CastToParameterVariance();
    virtual EVO_ExprVariance* v_CastToExprVariance();
    virtual EVO_SpecVariance* v_CastToSpecVariance();
    virtual EVO_RelativeVariance* v_CastToRelativeVariance();
    virtual const ExprType& v_GetVariantType() const;

    virtual const char* v_GetStart(ev_ExprDisplayMode) const;
    virtual const char* v_GetStop(ev_ExprDisplayMode) const;
    virtual const char* v_GetIncrement(ev_ExprDisplayMode) const;
    virtual const char* v_GetStep(int which, ev_ExprDisplayMode);

    virtual const Expr* v_GetStartExpr() const;
    virtual const Expr* v_GetStopExpr() const;
    virtual const Expr* v_GetIncrementExpr() const;

    // D. Snitily, LTXun05251 - added these functions as a generalization for callers
    // that were doing some_axis.GetStartPtr()->GetValue(), e.g. the Expression Variance
    // does not have a Start expression when the user uses the Algorithm field.
    virtual double v_GetStartValue(int site);
    virtual double v_GetStopValue(int site);
    virtual const char *v_GetVarianceUnit();
  
    virtual boolean v_ChangeStart(const char* start);
    virtual boolean v_ChangeStop(const char* stop);
    virtual boolean v_ChangeIncrement(const char* inc);
    
    virtual boolean v_AddVariable(EVO_Parameter*, int = 0);
    virtual boolean v_AddVariableNamed(const char*, int = 0);
    virtual const char* v_GetVariableName(int = 0) const;
    virtual const EVO_Parameter* v_GetVariable(int = 0) const;
    virtual void v_DelVariable(int = 0);
    virtual int v_GetNumVariables() const;
    virtual double v_GetValue(int site) const;
    virtual bool v_SetVariableName(int index, const char * name);
    virtual bool v_InsertVariableName(int index, const char * name);
    
    virtual void v_DebugDump(FILE*, int) const;
    // END VIRTUAL DECLARATIONS

    boolean SetupPinFilter(EV_Mcl&) const;
    const SharedString* GetTag() const { return &Tag; }
    void Notify();
    // Notifies the tools looking at the parent axis that the axis has changed.
    
    virtual ~EVO_Variance();
    // The destructor is private because it needs to be virtual, and therefore
    // needs a wrapper so that the virtual table can be set up.

  private:
    BaseSymbolPtr Parent;
    // A pointer to the container of this variance object. Usually this will be
    // an Axis, but that is not required. This is used so that if this object is
    // deleted, the parent object can be notified and update properly.

    SharedString Tag;
    // This is the tag used to identify this Variance for the expression
    // processor. it will typically be supplied by the parent.

    VarianceType Type;
    // See comments for VarianceType_t above

    // The following expressions define the values of the variance. They are
    // here instead of in the derived classes because ALL variances need to
    // support at least these.
    // 1. In the ParameterVariance, these are the conditions for the given
    //    parameters.
    //
    // 2. In the SpecVariance, these will end up controlling the value of the
    //    Ratio expression.
    //
    // 3. These expressions' values are jammed during the setup of the
    //    variance. This is to ensure that their values remain constant during
    //    execution.
    // 
    // Note, however, that the usage of these is entirely dependent on the
    // implementation of v_Execute(int step_num, int of_steps) in the derived
    // class.  

    Expr Function;
    // The actual thing that drives the execution of the variance.

    EVO_PinGroupExpr PinFilter;
    // Used to limit the pins that are affected by the plot/search/margin.

    sm_chrptr SavedPinFilterExpr;
    // Added for LTXun06049:
    // If set, will be used to restore the pin filter after an Ev_exec hard reset.
    // Can also be saved and reset directly by the method programmers.

    //int padding_for_vtbl;
    // Added for LTXun06049:
    // This is here because the sm_chrptr added above is 12 bytes and without this
    // 4-byte integer the compiler pads in 4 bytes presumably for alignment reasons.
    // This padding is after the pointer to the virtual function table, which means
    // that our internal calculations for setting this pointer (see EVO_VarianceVptr.cxx)
    // will not be correct. 
    // Removed for LTXun15095
    // Removed the variable padding_for_vtbl as the new variable PinFilterCached
    // will solve the same purpose. Keeping both the variables causes our calculations
    // in SetVptr() make Virtual Table pointer to point to some invalid address.  
    boolean PinFilterCached;
    // TRUE when the SavedPinFilterExpr actually contains the
    // saved PinFilter information, otherwise FALSE.

    boolean Executable;
    // Has this variance been set up correctly?

    // END VIRTUAL DECLARATIONS
};

 

class EVO_VarianceArray : public EVO_VarianceSimpleArray
{
  public:
      EVO_VarianceArray(const ev_ShmDebugInfo &debugInfo)
	 : EVO_VarianceSimpleArray(debugInfo)
      {}
    EVO_VarianceArray(const EVO_VarianceArray& other, BaseSymbol* parent, const ev_ShmDebugInfo &debugInfo);
};

//////////////////////////// INLINE DEFINITIONS //////////////////////////
inline EVO_Variance::VarianceType EVO_Variance::
GetType() const
{
    return Type;
}

inline const char* EVO_Variance::
GetTypeStr() const
{
    static char buf[16];
    buf[0] = '\0'; 
    switch(Type)
    {
      case PARAMETER:
        sprintf(buf, "Parameter");
        break;
      case SPEC:
        sprintf(buf, "Spec");
        break;
      case EXPRESSION:
        sprintf(buf, "Expression");
        break;
      case RELATIVE:
        sprintf(buf, "Relative");
        break;
      case ABSOLUTE:
        sprintf(buf, "Absolute");
        break;
      default:
        break;
    }
    return EV_Buffer::Submit(buf);
}

inline void EVO_Variance::
Destruct()
{
    SetVptr();
    delete ((EVO_Variance*)this);
}

inline boolean EVO_Variance::
SetPinFilter(const char* filter)
{
    return PinFilter.Change(filter);
}

inline const char* EVO_Variance::
GetPinFilter() const
{
    return PinFilter.DisplayCell();
}

inline EVO_PinGroupExpr* EVO_Variance::
GetPinFilterExpr()
{
    return &PinFilter;
}

inline EV_Pgid EVO_Variance::
GetPinFilterPgid() const
{
    return PinFilter.GetPgid();
}

#if PHASE_EXEC_LIB
inline boolean EVO_Variance::
Setup()
{
    SetVptr();
    return v_Setup();
}

inline bool EVO_Variance::
Setup(bool setupInternal)
{
    SetVptr();
    return v_Setup(setupInternal);
}

inline boolean EVO_Variance::
Cleanup()
{
    SetVptr();
    return v_Cleanup();
}

inline boolean EVO_Variance::
Reduce(EV_Mcl& rmcl)
{
    SetVptr();
    return v_Reduce(rmcl);
}

inline void EVO_Variance::
SaveState()
{
    SetVptr();
    v_SaveState();
}

inline void EVO_Variance::
RestoreState()
{
    SetVptr();
    v_RestoreState();
}

inline double EVO_Variance::
GetStartValue(int site)
{
    SetVptr();
    return v_GetStartValue(site);
}
  
inline double EVO_Variance::
GetStopValue(int site)
{
    SetVptr();
    return v_GetStopValue(site);
}
  
inline const char *EVO_Variance::
GetVarianceUnit()
{
    SetVptr();
    return v_GetVarianceUnit();
}
#endif

inline EVO_ParameterVariance* EVO_Variance::
CastToParameterVariance()
{
    SetVptr();
    return v_CastToParameterVariance();
}

inline EVO_ExprVariance* EVO_Variance::
CastToExprVariance()
{
    SetVptr();
    return v_CastToExprVariance();
}

inline EVO_SpecVariance* EVO_Variance::
CastToSpecVariance()
{
    SetVptr();
    return v_CastToSpecVariance();
}
inline EVO_RelativeVariance* EVO_Variance::
CastToRelativeVariance()
{
    SetVptr();
    return v_CastToRelativeVariance();
}

inline const char* EVO_Variance::
GetStart(ev_ExprDisplayMode mode) const
{
    SetVptr();
    return v_GetStart(mode);
}

inline const char* EVO_Variance::
GetStop(ev_ExprDisplayMode mode) const
{
    SetVptr();
    return v_GetStop(mode);
}

inline const char* EVO_Variance::
GetIncrement(ev_ExprDisplayMode mode) const
{
    SetVptr();
    return v_GetIncrement(mode);
}

inline const char* EVO_Variance::
GetStep(int which, ev_ExprDisplayMode mode)
{
    const char* rval = NULL;
    if (Executable)
    {
        SetVptr();
        rval = v_GetStep(which, mode);
    }
    return rval;
}

inline const Expr* EVO_Variance::
GetStartExpr() const
{
    SetVptr();
    return v_GetStartExpr();
}

inline const Expr* EVO_Variance::
GetStopExpr() const
{
    SetVptr();
    return v_GetStopExpr();
}

inline const Expr* EVO_Variance::
GetIncrementExpr() const
{
    SetVptr();
    return v_GetIncrementExpr();
}

inline boolean EVO_Variance::
ChangeStart(const char* start)
{
    SetVptr();
    boolean rval = v_ChangeStart(start);
    Notify();
    return rval;
}

inline boolean EVO_Variance::
ChangeStop(const char* stop)
{
    SetVptr();
    boolean rval = v_ChangeStop(stop);
    Notify();
    return rval;
}

inline boolean EVO_Variance::
ChangeIncrement(const char* inc)
{
    SetVptr();
    boolean rval = v_ChangeIncrement(inc);
    Notify();
    return rval;
}

inline boolean EVO_Variance::
AddVariable(EVO_Parameter* param, int which)
{
    SetVptr();
    boolean rval = v_AddVariable(param, which);
    Notify();
    return rval;
}

inline boolean EVO_Variance::
AddVariableNamed(const char* name, int which)
{
    SetVptr();
    boolean rval = v_AddVariableNamed(name, which);
    Notify();
    return rval;
}

inline const char* EVO_Variance::
GetVariableName(int which) const
{
    SetVptr();
    return v_GetVariableName(which);
}

inline const EVO_Parameter* EVO_Variance::
GetVariable(int which) const
{
    SetVptr();
    return v_GetVariable(which);
}

inline bool EVO_Variance::
SetVariableName(int index, const char* name)
{
    SetVptr();
    bool rval = v_SetVariableName(index, name);
    Notify();
    return rval;
}

inline bool EVO_Variance::
InsertVariableName(int index, const char* name)
{
    SetVptr();
    bool rval = v_InsertVariableName(index, name);
    Notify();
    return rval;
}

inline void EVO_Variance::
DelVariable(int which)
{
    SetVptr();
    v_DelVariable(which);
    Notify();
}

inline int EVO_Variance::
GetNumVariables() const
{
    SetVptr();
    return v_GetNumVariables();
}

inline const ExprType& EVO_Variance::
GetVariantType() const
{
    SetVptr();
    return v_GetVariantType();
}

inline void EVO_Variance::
DebugDump(FILE* file, int indent) const
{
    SetVptr();
    v_DebugDump(file, indent);
}

// inline void EVO_Variance::
// Save(FILE* file, int indent)
// {
//     SetVptr();
//     v_Save(file, indent);
// }

inline double EVO_Variance::
GetValue(int site) const
{
    SetVptr();
    return v_GetValue(site);
}

inline const ExprType& EVO_Variance::
GetFunctionType() const
{
    return Function.GetExprType();
}

inline EVO_Axis* EVO_Variance::
GetParent() const
{
    return (EVO_Axis*)Parent.dref();
}

// Local Variables:
// mode: c++
// End:
#endif
