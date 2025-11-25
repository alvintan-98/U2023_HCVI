//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_SpecVariance.hxx
// Created: Apr 19, 1995
// Description:
//

#ifndef EVO_SPECVARIANCE_HXX
#define EVO_SPECVARIANCE_HXX

#include <EVO_Variance.hxx>
#include <EVO_ExprContext.hxx>

class EVO_SpecVariance
: public EVO_Variance
{
  public:
    EVO_SpecVariance(const char* tag, BaseSymbol* parent);
    EVO_SpecVariance(const EVO_SpecVariance& other, BaseSymbol* parent);

    void SetStartContext(EVO_ExprContext* context);
    void SetStopContext(EVO_ExprContext* context);
    EVO_ExprContext* GetStartContext();
    EVO_ExprContext* GetStopContext();

    void SetReferenceParameter(EVO_Parameter* param);
    void SetStart(const char* value) { (void)ChangeStart(value); }
    void SetStop(const char* value) { (void)ChangeStop(value); }

    void SetReferenceStart(const char* value)
    {
        SetStart(value);
    }
    void SetReferenceStop(const char* value)
    {
        SetStop(value);
    }
    
    const EVO_Parameter* GetReferenceParameter() const;

    const char* GetReferenceStart() const
    {
        return GetStart();
    }
    const char* GetReferenceStop() const
    {
        return GetStop();
    }

  protected:
    virtual ~EVO_SpecVariance();

  private:
    EVO_ExprContextPtr StartContext;
    EVO_ExprContextPtr StopContext;
    // if unsupplied, use the current context.
    // if start and stop are the same, give a warning but execute anyway.
    
    EVO_ParameterPtr ReferenceParameter;
    Expr Start;
    Expr Stop;
    Expr ReferenceStep;
    // Used to calculate what the reference parameter would be at each
    // step. Note that this is only valid if the variance setup for execution.
    
    Expr StartRatio;
    Expr StopRatio;
    ev_ExprSaveDataPtr RatioData;
    
#if PHASE_EXEC_LIB
    virtual boolean v_Setup();
    virtual boolean v_Execute(int step_num);
    virtual boolean v_Cleanup();
    
    virtual boolean v_Reduce(EV_Mcl&);
    virtual void v_SaveState();
    virtual void v_RestoreState();
#endif
    const char* v_GetStart(ev_ExprDisplayMode) const;
    const char* v_GetStop(ev_ExprDisplayMode) const;
    const char* v_GetStep(int, ev_ExprDisplayMode);
    
    const Expr* v_GetStartExpr() const;
    const Expr* v_GetStopExpr() const;

    virtual boolean v_ChangeStart(const char* start);
    virtual boolean v_ChangeStop(const char* stop);
    
    virtual boolean v_AddVariable(EVO_Parameter*, int = 0);
    virtual boolean v_AddVariableNamed(const char*, int = 0);
    virtual const char* v_GetVariableName(int = 0) const;
    virtual const EVO_Parameter* v_GetVariable(int = 0) const;
    virtual void v_DelVariable(int = 0);
    virtual int v_GetNumVariables() const;
    virtual double v_GetValue(int) const;
    virtual bool v_SetVariableName(int index, const char * name) { return false; }
    virtual bool v_InsertVariableName(int index, const char * name) { return false; }
    
    virtual void v_DebugDump(FILE*, int) const;
    virtual EVO_SpecVariance* v_CastToSpecVariance();
};

#endif
