//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_ParameterVariance.hxx
// Created: Apr 19, 1995
// Description:
//

#ifndef EVO_PARAMETERVARIANCE_HXX
#define EVO_PARAMETERVARIANCE_HXX

#include <EVO_Variance.hxx>
#include <EVO_Parameter.hxx>

class EVO_ParameterVariance
: public EVO_Variance
{
  public:
    enum PVarCalculated
    // enumerates which of the 3 fields is currently being calculated. It
    // defaults to START | STOP | INCREMENT. Each time one of them is defined,
    // it undoes its bit so that by the time 2 of the 3 is defined, the value is
    // equal to the third. Each of the change start, change stop and change
    // increment routines uses this to determine if an operation is legal.
    {
        START     = 0x1,
        STOP      = 0x2,
        INCREMENT = 0x4 
    };
    
    EVO_ParameterVariance(const char* tag, BaseSymbol* parent);
    EVO_ParameterVariance(const EVO_ParameterVariance&, BaseSymbol* parent, const char *tag);
    
    boolean AddParameter(EVO_Parameter* param);
    void DelParameter(EVO_Parameter* param);
    EVO_Parameter* GetParameter(int which) const;
    int NumParameters() const { return Param.LargestDefined() + 1; }
    unsigned int GetCalculated() const { return Calculated; }

    // change the parameter at the specified index to param. This is used by
    // Axis::SetAncChange method.
    void ChangeParameter(EVO_Parameter* param, int index);

  private:
    EVO_ParameterArray Param;
    // This is the list of parameters whose selected values get modified by this
    // variance. Note that the list is unordered.
    int NumParams;

    ExprType ParamType;
    
    Expr Start;
    Expr Stop;
    Expr Increment;

    unsigned int Calculated;
    
    ev_ExprSaveDataArray SaveData;
    // The value and state of the expression to restore after done with it

    int FindParameterIndex(EVO_Parameter* param) const;
    // return the index for param. If param is not currently in the Param list,
    // return -1.

    void BuildCalculated(unsigned int calc = 0, boolean build_function = TRUE);
    // Rebuild the calculated expression as if it was calc. If calc is zero,
    // rebuild the one defined by Calculated (see above).
    void SetupParamType(const ExprType&);

    
    friend class EVA_Variance;
    // EVA_Variance needs access during ascii io load.
    
    // VIRTUAL DECLARATIONS
#if PHASE_EXEC_LIB
    virtual boolean v_Setup();
    virtual boolean v_Execute(int step_num);
    virtual boolean v_Execute(Expr const & step_num);
    virtual boolean v_Reduce(EV_Mcl&);
    virtual void v_SaveState();
    virtual void v_RestoreState();
#endif
    virtual const ExprType& v_GetVariantType() const;
    virtual void v_DebugDump(FILE* file, int indent) const;
    virtual EVO_ParameterVariance* v_CastToParameterVariance();

    const char* v_GetStart(ev_ExprDisplayMode) const;
    const char* v_GetStop(ev_ExprDisplayMode) const;
    const char* v_GetIncrement(ev_ExprDisplayMode) const;

    const Expr* v_GetStartExpr() const;
    const Expr* v_GetStopExpr() const;
    const Expr* v_GetIncrementExpr() const;
    
    virtual boolean v_ChangeStart(const char* start);
    virtual boolean v_ChangeStop(const char* stop);
    virtual boolean v_ChangeIncrement(const char* stop);

    virtual boolean v_AddVariable(EVO_Parameter*, int = 0);
    virtual boolean v_AddVariableNamed(const char*, int = 0);
    virtual const char* v_GetVariableName(int = 0) const;
    virtual const EVO_Parameter* v_GetVariable(int = 0) const;
    virtual void v_DelVariable(int = 0);
    virtual int v_GetNumVariables() const;
    virtual bool v_SetVariableName(int index, const char * name);
    virtual bool v_InsertVariableName(int index, const char * name);
    
    virtual ~EVO_ParameterVariance();
};

#endif
