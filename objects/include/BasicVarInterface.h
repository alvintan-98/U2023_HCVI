////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Juliekara Techasaratoole (jtechasa)
// Module:      BasicVarInterface.h
// Created:     Apr 06, 2009
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2009/04/06       Initial implementation by jtechasa
//______________________________________________________________________________
//
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/objects/expr/BasicVarInterface.cpp
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(BASICVARINTERFACE_H)
#define BASICVARINTERFACE_H

#include "include/user/BasicVars.h"
#include <expr.hxx>
#include <UnisonGlobals.h>
#include <unordered_map>

namespace UTL{
class Object;
}

// BIG NOTE for the following 4 API:
// The value of the intoObject parameter determines how an expression that is an 
// EXPR_OBJECT_REF is to be translated. When false (meaning not into an Object), it is
// translated into a BasicVar, i.e. an ObjectS or ObjectM -- this is the default.
// If true, then it is converted into an Object, and stuffed into the BasicVar space
// using the backdoor. This is needed for the class that executes the user's source
// code because it needs to store the arguments in an array of BasicVar. We can
// get away with this because BasicVar and Object are the same size -- they are in
// fact guaranteed to be the same size because they consist only of a header and
// their headers are contained in a common union.
bool ExprToBasicVar(const Expr &expr, UTL::BasicVar &var, const std::type_info* = NULL,
                    bool intoObject = false, bool isPlainBasicVar = false, bool forceM = false);
bool ExprToBasicVar(const Expr &expr, UTL::BasicVar &var, const ev_SiteInfo&,
                    const std::type_info*, bool intoObject = false,
                    bool isPlainBasicVar = false, bool forceM = false);
bool ArrayOfExprToBasicVar(const ev_ArrayOfExpr &exprArray, UTL::BasicVar &var, 
                           const ev_SiteInfo&, const std::type_info*,
                           bool intoObject = false);
// Returns true if this is a reference type expression, either an output ref expression
// or an expression which references an output ref expression
bool IsExprReferenceType(const Expr &expr);

// Translation from a BasicVar to an Expr requires that the Expr be an output
// expression with is pound sign intact -- if the Expr passed in does not meet these
// requirements, then no translation will be done.
bool BasicVarToOutputExpr(const UTL::BasicVar &var, Expr &expr, bool isPlainBasicVar = false);
bool BasicVarToOutputExpr(const UTL::BasicVar &var, Expr &expr, const ev_SiteInfo&,
                          bool isPlainBasicVar = false);
bool BasicVarToArrayOfOutputExpr(const UTL::BasicVar &var, ev_ArrayOfExpr &exprArray,
                                 const ev_SiteInfo&);

bool AidToBasicVarArray(ev_ArrayId &, UTL::BasicVar &, const ev_SiteInfo &, const Expr&,
                        const std::type_info *, ExprValueConversionFn, bool);
bool BasicVarArrayToAid(const UTL::BasicVar &, ev_ArrayId &, const ev_SiteInfo &,
                        ExprValueConversionFn);


bool CreateVMObject(const char *name, UTL::OBJECT_TYPE type, UTL::Object &obj);
bool IsObjectAccessInitDone();
// Go through the OutputRefCache and update the value of each expression to a string
// representing the current contents. This will allow the values to display in the tools.
// The time to do this could be significant so it should only be done in places where 
// performance is not a concern, e.g. when entering EV_BreakPoint or at end of test.
void JamDisplayStringsToOutputRefs();

class utl_ExprOutputRefCache {
public:
    utl_ExprOutputRefCache();
    ~utl_ExprOutputRefCache();

    void SetValue(const std::string &, const UTL::BasicVar &);
    bool GetValue(const std::string &, UTL::BasicVar &) const;
    const char* GetName(const Expr* expr);
    void AddName(Expr* expr, std::string const& name);
    void ResetCache();
    void ClearCache();
    int GetCacheSize() const;
    std::unordered_map<std::string, UTL::BasicVar> const& GetCacheData() const;
    uint64_t GetTransactionCounter() const;
private:
    std::unordered_map<std::string, UTL::BasicVar> values;
    std::unordered_map<Expr*, std::string> nameCache; // cache of expression names because GetName is slow
    uint64_t transactionCounter;

    utl_ExprOutputRefCache(const utl_ExprOutputRefCache &);		// disable
    utl_ExprOutputRefCache &operator=(const utl_ExprOutputRefCache &);	// disable
};
extern utl_ExprOutputRefCache utl_OutputRefCache;

#endif // BASICVARINTERFACE_H

