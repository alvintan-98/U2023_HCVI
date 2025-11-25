#ifndef PINTYPECONST_HXX
#define PINTYPECONST_HXX
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: EVO_PTConstraint.hxx

    Created:  Mark Deome,  Date 9/14/90

    Purpose: Define pin_type class and array needed to support constraint checking.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    
    - LTXtr08323 Pin group try_pins causes the Ev_exec to be killed,
        changed SCRATCH_BUF_LEN to 8192 from 512 4-18-97 VG
    
   ***************************************************************************** */

#include <vector>
#include <string>

#include "dev/VirtArray.h"

#ifndef BSO_HXX
#include "BaseSharedObject.hxx"
#endif

#include <expr.hxx>


#include <array_typedefs.hxx>
class BaseSymbol;

#define EVc_ANC_WORD	32 /* size of word */
#define EVc_ANC_DEPTH 	(EV_MAX_POSSIBLE_PINS / EVc_ANC_WORD)
#define EVc_ANC_SHIFT 	5 /* 2 power of the word bit size (2 to the 5th = 32 bits) */
#define EVc_ANC_MASK 	(EVc_ANC_WORD - 1) /* mask of bits below word bit size */

class EVO_PTConstraint
  : public BaseSharedObject
{
  public:
    enum PrivateConstants
    {
        SCRATCH_BUF_LEN = 8192 
    };
  public:
    EVO_PTConstraint(BaseSymbolPtr pt);
    EVO_PTConstraint(int32 pg_num, int32 *ancestors, int32 *cells, int32 size);
    EVO_PTConstraint(const EVO_PTConstraint &ptc, BaseSymbolPtr pt);
    ~EVO_PTConstraint();
    void UpdateType();	/* register type changes to constraints */
    void AddConstraint(int index, boolean MinConstraint);
    void DelConstraint(int index, boolean MinConstraint);
    const char *GetName();

    BaseSymbol *GetPinType() { return (BaseSymbol *)PType.dref(); }
    int GetElementNum() const { return (int)ElementNum; }
    int32 GetTypeFlag() const { return (int32)TypeFlag; }
    int32 *GetAncestors() { return	Ancestors; }
    boolean HasChanged() { return (boolean)( (Changed == TRUE) ? Changed = (boolean)FALSE, TRUE : FALSE); }
    Expr *GetMinConstraint(int index) ;
    Expr *GetMaxConstraint(int index) ;
    double GetMinValue(int index) ;
    double GetMaxValue(int index) ;
    boolean GenerateConstraintExpr(char* expr_buf, int factor, int row, int column, boolean add_user_constraint = FALSE);
    void InitializeConstraints();
    static void ResetCachedInstrumentMap();
  private:
    BaseSymbolPtr PType;
    int ElementNum;
    int MaxParams;
    boolean Changed;
    int32 TypeFlag;
    int32 Ancestors[EVc_ANC_DEPTH];
    ExprArray MinConstraint;
    ExprArray MaxConstraint;
    static int CachedPgid;
    static VByteArray CachedInstrumentMap;

    enum parent_method {
        PinGroupConstructorMethod,
        AddConstraintMethod,
	AddHwConstraintMethod
    };
    void UseHWConstraints(boolean lDelConstraint = FALSE, int index = -1, boolean min_constraint = FALSE);
    boolean UserConstraintExists(int row, int column);
    void CreateExprStr(char buf[SCRATCH_BUF_LEN],
                       const char *min_max, const char *row, const char *column,
                       const std::vector<std::string>names, int size, int factor, parent_method method,
                       boolean lExtraConstraint = FALSE, const char *pin_type_name = NULL, const char *extra_constraint_row = NULL);
    boolean NeedExtraConstraint(int index, int &extra_constrain_index);
    static int GetNumInstruments();
    std::string GetInstrumentName(int inst_type);
    std::string GetInstrumentAltName(int inst_type);
    int GetInstrumentType(int chan);
    int GetPinInstrumentList(std::vector<std::string>& instrument_list, int constraint = -1, boolean use_alt = FALSE);
    char* GetHwConstraintExprName (char* constraint_name, const char *intrument_name, int row, int column);
};

#endif				/* ifndef PINTYPECONST_HXX */
