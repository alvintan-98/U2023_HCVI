//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_ExprVariance.hxx
// Created: Apr 19, 1995
// Description:
//

#ifndef EVO_EXPRVARIANCE_HXX
#define EVO_EXPRVARIANCE_HXX

#include <EVO_Variance.hxx>

class EVO_SendTo; // forward declaration


class EVO_ExprVariance
: public EVO_Variance
{
  public:
    enum EVarCalculated
    // enumerates which of the 3 fields is currently being calculated. It
    // defaults to START | STOP | INCREMENT. Each time one of them is defined,
    // it undoes its bit so that by the time 2 of the 3 is defined, the value is
    // equal to the third. Each of the change start, change stop and change
    // increment routines uses this to determine if an operation is legal.
    {
        START     = 0x1,
        STOP      = 0x2,
        INCREMENT = 0x4,
        FUNCTION  = 0x8 
    };
    EVO_ExprVariance(const char* tag, BaseSymbol *parent);
    EVO_ExprVariance(const EVO_ExprVariance& other, BaseSymbol *parent, const char *tag);

    boolean ChangeSendTo(int which, const char *where);
    // sets the location of where to send the value obtained from evaluting
    // 'Function'
    const char *GetSendTo(int which) const;
    // gets the path the expr where the data is to be sent 
    int GetNumSendTos()	const;
    void DeleteSendTo(int which);
    boolean InsertSendTo(int location, const char *where);

    boolean ChangeAlgorithm(const char* funct);
    const char* GetAlgorithm(ev_ExprDisplayMode = Expr::GetDisplayMode()) const;
    const Expr* GetAlgorithmExpr() const;

    unsigned int GetCalculated() const { return Calculated; }

  private:
    Expr Start;
    Expr Stop;
    Expr Increment;
    Expr Function;

    Expr StartInternal;
    Expr StopInternal;
    
    EVO_SendToArray SendTo;
    int NumSendTos;
    // Array of places to send the value of 'Function' each time Execute() is
    // called

    unsigned int Calculated;

    void BuildCalculated(unsigned int);

#if PHASE_EXEC_LIB
    virtual boolean v_Setup();
    virtual bool    v_Setup(bool setupInternal);
    virtual boolean v_Execute(int step);
    virtual boolean v_Execute(Expr const & step);
    virtual boolean v_Reduce(EV_Mcl &mcl);
    virtual void v_SaveState();
    virtual void v_RestoreState();
    virtual double v_GetStartValue(int);
    virtual double v_GetStopValue(int);
    virtual const char *v_GetVarianceUnit();
#endif
    const char* v_GetStart(ev_ExprDisplayMode) const;
    const char* v_GetStop(ev_ExprDisplayMode) const;
    const char* v_GetIncrement(ev_ExprDisplayMode) const;

    const Expr* v_GetStartExpr() const;
    const Expr* v_GetStopExpr() const;
    const Expr* v_GetIncrementExpr() const;

    virtual boolean v_ChangeStart(const char* start);
    virtual boolean v_ChangeStop(const char* stop);
    virtual boolean v_ChangeIncrement(const char* inc);

    virtual boolean v_AddVariableNamed(const char*, int = 0);
    virtual const char* v_GetVariableName(int = 0) const;
    virtual void v_DelVariable(int = 0);
    virtual int v_GetNumVariables() const;
    virtual bool v_SetVariableName(int index, const char * name);
    virtual bool v_InsertVariableName(int index, const char * name);
    
    virtual void v_DebugDump(FILE* file, int indent) const;
    
    virtual EVO_ExprVariance* v_CastToExprVariance();
    virtual const ExprType& v_GetVariantType() const;

    bool setup(bool setupInternal = true);
  protected:
    virtual ~EVO_ExprVariance();
};

#endif
