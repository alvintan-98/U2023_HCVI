//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_RelativeVariance.hxx
// Created: Sep 11, 1995
// Description:
//     1. Based on the current expression setup and given a parameter and its
//        start and stop values, determine the range of percent to vary the
//        active spec sheets (which can be found from the flownode and test
//        objects that are active at the given time).
//

#ifndef EVO_RELATIVEVARIANCE_HXX
#define EVO_RELATIVEVARIANCE_HXX

#include <EVO_Variance.hxx>
#include "PatSetup.hxx"

class EVO_RelativeVariance
  : public EVO_Variance
{
  public:
    EVO_RelativeVariance(const char* tag, BaseSymbol* parent);
    EVO_RelativeVariance(const EVO_RelativeVariance&, BaseSymbol* parent);
    
    void SetParameter(EVO_Parameter* parameter);
    EVO_Parameter* GetParameter();

    void InsertFilter(int which, EV_WFTNameId filter);
    const EV_WFTNameId& GetFilter(int which) const;
    void DeleteFilter(int which);

    void SetDirection(EVO_PatSetup::PinDirection);
    EVO_PatSetup::PinDirection GetDirection() const;
  private:
    EVO_ParameterPtr Parameter;
    Expr Start;
    Expr Stop;
    Expr ParameterStep;
    // Used to calculate what the reference parameter would be at each
    // step. Note that this is only valid if the variance setup for execution.

    Expr NumSteps;
    Expr StartRatio;
    Expr StopRatio;
    EV_WFTNameIdArray Filter;
    EVO_PatSetup::PinDirection Direction;

    ev_ExprSaveDataPtr RatioData;

#if PHASE_EXEC_LIB
    virtual boolean v_Setup();
    virtual boolean v_Execute(int step_num);
    virtual boolean v_Reduce(EV_Mcl&);
    virtual void v_SaveState();
    virtual void v_RestoreState();
#endif
    virtual void v_DebugDump(FILE* file, int indent) const;
    virtual EVO_RelativeVariance* v_CastToRelativeVariance();

    const char* v_GetStart(ev_ExprDisplayMode) const;
    const char* v_GetStop(ev_ExprDisplayMode) const;
    const char* v_GetStep(int, ev_ExprDisplayMode);
    
    virtual boolean v_ChangeStart(const char* start);
    virtual boolean v_ChangeStop(const char* stop);

    const Expr* v_GetStartExpr() const;
    const Expr* v_GetStopExpr() const;
    
    virtual boolean v_AddVariable(EVO_Parameter*, int = 0);
    virtual boolean v_AddVariableNamed(const char*, int = 0);
    virtual const char* v_GetVariableName(int = 0) const;
    virtual const EVO_Parameter* v_GetVariable(int = 0) const;
    virtual void v_DelVariable(int = 0);
    virtual int v_GetNumVariables() const;
    virtual bool v_SetVariableName(int index, const char * name) { return false; }
    virtual bool v_InsertVariableName(int index, const char * name) { return false; }
    virtual double v_GetValue(int) const;
    
  protected:
    virtual ~EVO_RelativeVariance();

};

#endif
