//
// Copyright (C) Trillium A Division of LTX 1995 ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_Parameter.hxx
// Created: Apr 12, 1995
// Description:
//     The EVO_Parameter object is basically a holder for an array of
//     expressions. The first few expressions in this array have special meaning
//     (see below for details), and the rest are defined by the user.
//
//     From the perspective of the GUI, this is a flat array of expressions with
//     start index of zero. Negative indexes are for internal use only.
//
//     
// Notes:
//     - The parameter object overloads the Lookup__vtl() function so that if an
//       expression is looking up an expression within the same spec context,
//       and has no other qualifiers (i.e. it is looking for the Selected value
//       of the parameter), then the address of the internal selected expression
//       (see the notes for ISELECTED below) will be returned. This will only
//       have an effect when a spec variance is going off. Since the internal
//       selected expression is not effected by the spec variance, this ensures
//       that the spec variance won't have a cumulative effect on the
//       parameters' values.
//
//     - The parameter functionality has changed slightly. In this
//       implementation, the values of expressions in subcategories don't change
//       when a category changes (i.e. they always reflect the value of the
//       parameter with respect to the category they are in). This has
//       ramifications to existing test programs that depended on the value of
//       subcategory expressions to change with category selection.

#ifndef EVO_PARAMETER_HXX
#define EVO_PARAMETER_HXX

#include <EVO_SpecCompat.hxx>
#include "ZipperTable.hxx"
#include <symtab.hxx>
#include <expr.hxx>

#include <array_typedefs.hxx>
class EVO_Spec; // forward declaration
class EVA_Spec; // used during ascii io. forward declaration.
class ObjectProcess;

class EVO_Parameter
: public BaseSymbol
{
  public:
    enum ParamExpression
    // Each of the enumeration values below represent an expression that will be
    // in every parameter. Expressions represented by values less than zero are
    // internal to the parameter object and are not editable by the user.
    {
        START_EXTERNAL_EXPRS = 0,
        // Values >= this represent expressions whose value is maintained by the
        // user. Note that all the values below are less than this. They are
        // relative to each other so that minimal changes in the enumeration are
        // needed to add new elements.
        MEASURED        = START_EXTERNAL_EXPRS - 1,
        // Holds a value set up by the user via output expressions from tests
        // (usually). It is runtime variant. Note that the value of this enum is
        // also used by the mask.
        SELECTED        = MEASURED - 1,
        // One of either ISELECTED or VOUT depending on the MODE expression in
        // the Spec Sheet: "if (Spec.Mode, Parameter.ISelected, Parameter.Vout)"

        // The following three represent the allowable subcategories. Note that
        // they are internal expressions because they also represent the
        // internal subcategory.
        //
        // NOTE1: Order between the following three is important. MAX must have
        //        the MAX value (i.e., the least negative value), and MIN must
        //        have the MIN value (i.e. the most negative) of the three.
        //
        // NOTE2: MAX, TYP, and MIN must occupy consecutive values. This is
        //        because their values are used in calculations (see
        //        GetSubcategory() for an example).
        MAXIMUM         = SELECTED - 1,
        // Similar to SELECTED, but MASK is fixed at MAX. Note that the value of
        // this enum is also used by the mask to identify the subcategory.
        TYPICAL         = MAXIMUM - 1,
        // Similar to SELECTED, but MASK is fixed at TYP. Note that the value of
        // this enum is also used by the mask to identify the subcategory
        MINIMUM         = TYPICAL - 1,
        // similar to SELECTED, but MASK is fixed at MIN. Note th at the value
        // of this enum is also used by the mask to identify the subcategory
        MAX_CONSTRAINT  = MINIMUM - 1,
        // constraint on the maximum value of this parameter
        MIN_CONSTRAINT  = MAX_CONSTRAINT - 1,
        // constraint on the minimum value of this parameter.
        MASK            = MIN_CONSTRAINT - 1,
        // Holds the current mask value:
        // 1. one of either MIN, TYP, or MAX below
        // 2. direct index into the array (i.e. the value is >= 0),
        // 3. MEASURED (see below).
        ISELECTED       = MASK - 1,
        // Representsn the currently selected expression (via a Mask/Category
        // selection pair). It is formatted internally as follows
        // (functionally): GetMaskedVal(ParamIndex(MASK, CATEGORY), Parameter_ptr);
        // CATEGORY is an expression in the parent spec of this parameter.  The
        // values are either internal parameter expressions (see below), or user
        // expressions (as seen on the spec tool).
        VOUT            = ISELECTED - 1,
        // The current variance value. This has the same form as the ISELECTED,
        // but has a factor of Spec.Ratio thrown in.
        NO_PARAM_EXPR   = VOUT - 1
        // Represents an illegal expression on the parameter. Also used as the
        // starting point for the Value array (see below)l
    };

    EVO_Parameter(const char*     const name,
                  const EVO_Spec* const parent,
                  bool anonymousOk = false);
    EVO_Parameter(const EVO_Spec* const parent);
    EVO_Parameter(const EVO_Parameter&,
                  const EVO_Spec* const parent);
    ~EVO_Parameter();

    static const char* GetParamExprTag(ParamExpression const);
    static ParamExpression GetParamExprTagValue(const char* const fixed_expr_tag);
    // Convert values in the ParamExpression enum above to and from strings

    EVO_Spec* GetParentSpec() const;
    // Return a pointer to the spec sheet that this parameter lives in. inlined
    // below 
    
    Expr* GetExpr(int const value_index) const;
    // Return the expr represented by the value_index. Note that will not create
    // a new epxression. Call AllocExpr to do that.
    Expr* GetMaskedExpr() const;
    // Used by the ParameterVariance. this will return a pointer to the
    // currently masked expression. If there's not a currently active mask, it
    // will return NULL.
    Expr* AllocExpr(int const value_index);
    // Allocate a new expression at value_index, if there isn't one already
    // there, and return the expression at value_index.
    //
    // Note: AllocExpr also needs to deal with updating the Category expressions
    //       (see below).

    boolean CheckForMeasure (const Expr *ee = NULL) const;
    // This routine will check through the parameter to find if it is dependent upon
    // a measure column expression somewhere.
    
    void DeleteExpr(int const value_index);
    // Delete the expression at value_index. If this is the last user expression
    // in the parameter then set the type of the parameter back to EXPR_NONE.

    boolean ChangeExpr(int value_index, const char *expr_str);
    // Changes the expression at value_index using the provided string. If there
    // is not an expression at value_index it will be allocated. If there is an 
    // expression at value_index and if the string is null, empty or all white space, 
    // then the expression will be deleted.

    void InsertSlot(int const how_many, int const at);
    // Insert 'how_many' positions in the Value array at 'at'. This will
    // typically be used when categories are inserted into the spec sheet.

    void DeleteSlot(int     const how_many,
                    int     const at,
                    boolean const delete_exprs = TRUE);
    // compress the Value array by 'how_many' at position 'at'. This will
    // usually be used when deleting a category from the parent spec. Note that
    // if delete_exprs is TRUE, we delete the exprs from memory when their slots
    // are deleted. if delete_exprs is FALSE, then if all the slots aren't
    // empty, it is a FATAL error (i.e. we assert).

      
    void SetMask(int const mask_val);
    // Jam the value of mask_val into Value[which_mask], where which_mask must
    // be one of MASK, VMASK_1, or VMASK_2. Mask_Val must be:
    // 1. Between MIN, and MASK, inclusive
    // 2. MEASURED
    // 3. >= 0.
    int GetMask() const;
    // Return the current value of the mask for this parameter.
    int GetMaskIndex() const;
    // Return the absolute mask index into the Value array below (based on the
    // active category and mask)
    void IncNumMasksWithMeas();
    void DecNumMasksWithMeas();
    
    double GetValue(int const value_index) const;
    // Return the value of the expression at value_index. This is used by the
    // expression function GetParamValue.

    int GetPriority() const;
    // Returns the index of this parameter in the spec sheet. This is here for
    // backward compatibility.
    
    // These functions are here because they are used by the Parameter object
    // only. Be careful because they are referenced in the expression table.
    static int ParamIndex(int const mask, int const cat);

    static int GetCategory(int const value_index);
    // Given an index into the Value array >= START_EXTERNAL_EXPRS, return
    // the category it is referring to. INLINED below
    const SharedString& GetCategoryName(int const category_num) const;
    const SharedString& GetCategoryIName(int const category_num) const;
    void AllocCategoryExpression(int cat_number);
    void InsertCategory(int cat_number);
    void DeleteCategory(int cat_number);
    
    static int NumSubcategories();
    // Return the number of subcategories supported. This is a fixed
    // number. Implemented as an inline below.
    static boolean IsSubcategory(ParamExpression const value);
    // Returns whether or not value represents a a subcategory (i.e is between
    // MIN and MAX, inclusively
    
    static boolean IsValidMask(ParamExpression const value);
    // Returns whether or not value represents a subcategory (i.e is between
    // MIN and MAX, or value is Measured

    static int GetSubcategoryNumber(ParamExpression value);
    // returns 0,1, or 2 for MINIMUM, TYPICAL, and MAXIMUM. inlined below

    static ParamExpression GetSubcategory(int const value_index);
    // Given an index into the Value array, return the subcategory.
    // INLINED below
    
    
    const ExprType& GetParameterType() const; // inlined below

    void UserExprEvaluated(const Expr*);
    // mark the internally generated expressions that call EVP_GetParamValue as
    // NeedsEval.
    void UserExprParsed(const Expr*);
    // mark the internally generated expressions that call EVP_GetParamValue as
    // NeedsParse.
    void ConvertToMultivalued(const Expr*);
    // Indicates that one of the expressions in this parameter became
    // multivalued. This forces the entire parameter to be multi valued. There's
    // only 3 ways that this can happen:
    // 1. The measured expression is set. This can happen at run time, and there
    //    will be a performance hit the first time that happens
    // 2. The user types in an expression that references an expression that is
    //    multivalued.
    // 3. The user types in an expression that is explicitly multivalued:
    //        Site(1V, 10V, 15V)
    //    sets different values for sites 1, 2 and 3.
    //
    // In that case, Expr::ConvertToMultiValue will get called, which will call
    // this, which will walk the internal expressions that reference the user
    // expressions and convert each of them to multi valued. Note that once this
    // is done, it is done (i.e. there's no going back :-).

    void SetupVOut(int start_mask, int stop_mask);

    void AddCategoryInheritance(int fromCatNum, int toCatNum);
    // Adds inheritance expressions for the undefined cells in the to-category
    // which reference the corresponding cells in the from-category

    void DeleteCategoryInheritance(int toCatNum);
    // Deletes the inherited expressions in the given category. Note that the given
    // category numbers correspond to the inherited-to category. It is not necessary
    // to specify the from category since a category can only inherit from 1 category
    // at a time.

    boolean IsInheritedExpr(int exprIndex) const;

    void SaveVersion2Syntax(int cat_number, FILE *file = stderr, int indent = 0);
  

      // LTXun08465 -- Make a friend to class ObjectProcess because it needs to
      // be able to create the Parameter Object with just a name
      friend class ObjectProcess;
      friend class EVO_Spec;
   protected:
      EVO_Parameter( const char* the_name );
      void SetParentSpec( const EVO_Spec* the_parent );

        // defined this here from EVO_Parameter.cxx for the gcc port (Brune 4/2004)
	const SharedString *
	GetSharedString(const char*string);



  private:
    BaseSymbolPtr Parent;
    // The parent spec sheet. Note that each parameter can only exist in one
    // spec sheet.
    ev_ArrayOfExpr Value;
    // Value's indexing should start at START_EXTERNAL_EXPRS.
    // From NO_PARAM_EXPR to START_EXTERNAL_EXPRS are internal only (many of
    // these will be empty in the case where this Parameter is being used as a test
    // option). From there on, the expressions are use expression defined on the
    // spec sheet.
    //
    // Note: This is an ev_ArrayOfExpr instead of the simpler ExprArray because
    //       the ev_ArrayOfExpr deals with negative indexes

    int NumAllocedExprs;
    // the number of expressions allocated by the user in this object.
    
    ev_ArrayOfExpr Category;
    // Each of the expressions here represent internal value of the active value
    // of a category. This is used to support the UI view of the SpecSheet in
    // which all of the categories have consistent values for themselves. In
    // order to facilitate that requirement, when a lookup happens for a
    // parameter in the same context, a pointer to this expression is
    // returned (for the proper cateogory). This expression is formatted as
    // follows:
    //    "if (spec.Mode = 2,
    //         GetMaskedVal(ParamIndex(MASK, <this_category>), this_ptr),
    //         .ISelected)"
    //
    // Category is an entirely internal concept used only to facilitate the UI
    // requirements.
    //
    // HELP: Do we want to make these expressions available to the users via a
    //       name like "parameter.category", which would track the value of the given
    //       subcategory mask, but always on this category? DVO and I tried to
    //       figure out a way to do this years ago, and this seems like a good
    //       solution.
    //
    // HELP: Should this be an ExprArray instead of ev_ArrayOfExpr. I chose
    //       ev_ArrayOfExpr for consistency with 'Value' (above).

    int NumMasksWithMeas;
    // This is used to determine if the selected expressions should be dependent
    // on the meas column which is runtime variant. If this count is greater
    // than zero then the routine UserExprParsed will add dependents to the
    // measured. Otherwise it wont. Not that whenever this count changes from
    // zero to one (or vice versa) the user spec expressions need to be marked
    // needs parse.

public:
    TransCounter64 TransactionCount;
private:
    // Indicates the 'time' of the last change to any of this parameter's
    // expressions. When our SetChange gets called we use this to compare
    // against each expression's transaction count so we can figure out
    // which one changed.

    void InternalDeleteExpr(int);
    // Internal version of DeleteExpr which can used to delete any expr, even the
    // ones created by inheritance.
  
    void InitInternalExpressions();
    // Initialize the expressions that are for internal use only (i.e. the
    // Selected, ISelected, Mask, etc.).

    int LargestValueIndex() const;
    // Return the largest valid index into Value. Inlined below
    
    static int GetParamExprId(ParamExpression const);
    static int GetParamExprId(const char* const);
    // Given either a tag, or a ParamExpression, return an id that can be used
    // to get various pieces of information about the expression. See
    // EVO_Parameter.cxx for more details.

public:
    void FixupExprTypes(const ExprType& new_type);
private:

    friend class EVA_Spec;
    // EVA_Spec needs to call this at ascii io load time.
    
    virtual void ChangeExprLookupName__vtl(const Expr*  const context,
                                           const char* const& subcat,
                                           const char* const& cat,
                                           const char* const&,
                                           const char* const&,
                                           const char* const&) const;
    // This is called during BaseSymbol::ExprLookup(), but before the expression
    // table is actually queried. It give the parameter a chance to change the
    // name of the expression being looked up.
    // 
    // given 'context', which is the expression doing the lookup, change the
    // field names of its lookup based on this object. This is used. The format
    // of a lookup in a parameter is 'param.subcat.cat' This will perform the
    // following modifications if 'context' is an expression in the same spec
    // sheet (i.e. its parent object is a parameter whose parent spec is the
    // same as this paramter's parent spec):
    // 1. if (('subcat' == NULL) && ('cat' == NULL)):
    //    then change subcat to be the category of 'context' if there is one
    // 2. else if ('cat' == NULL)
    //    then change 'cat' to be the category of 'context' if there is one
    //
    // NOTE: 'context' will have a category unless it is an internal
    //       expression. in this case, don't make any change

    int FindSingleUserExprIndex() const;
    // If there is only one user expression defined, then return its index.
    // If there are none defined or more than one is defined, then return -1.
  
    int FindExprIndex(const Expr* const) const;
    // Given an expression, find the index number of the expression
    // This is a support routine for ChangeExprLookupName__vtl() (see above). 

    void MarkInternalNeedsParse();
    // Walk the internal generated expressions needs parse. This is usually
    // called when the state of the masks in this expreesion changes with
    // respect to the measured column (which indicates whether or not the
    // parameter is runtime variant).

    void PropagateCellInheritance(int fromIndex, int toIndex);
    // Generates a single inheritance expression

    void PropagateCategoryInheritance(int changedExprIndex);
    // Called when the expression with the given index has changed -- does any 
    // needed updates based on the category inheritance.

    virtual void DebugDump__vtl(         FILE* file     = stderr,
				unsigned int   indent   = 0,
				const    char* selector = NULL) const;
    // Dump the object to FILE for debug purposes. The following selectors are
    // processed:
    // 1. "all" or nil means dump the whole object
    // 2. "<category>" means just dump that category
    // 3. "internal" means dump only the internal parameter expressions
    
    virtual void SetChange__vtl(const EVO_Status&);
    // Use this to update the type of the expression (EVO_Status::ChangedExpr);
    // which indicates an expression that reparsed in this parameter object. If
    // the number of user expressions is equal to 1 then change the parameter
    // type to match it. otherwise, don't do anything.

    stgcore::Privacy GetDerivedPrivacy__vtl() const;
};


//////////////////////////////// INLINE IMPLEMENTATIONS //////////////////////

inline EVO_Spec* EVO_Parameter::
GetParentSpec() const
{
    return (EVO_Spec*)Parent.dref();
}

inline int EVO_Parameter::
NumSubcategories()
{
    return ((MAXIMUM - MINIMUM) + 1);
}

inline int EVO_Parameter::
GetCategory(int const value_index)
{
    int rval = -1;
    if (value_index >= START_EXTERNAL_EXPRS)
    {
        rval = int((value_index - START_EXTERNAL_EXPRS)
                   / NumSubcategories());
    }
    return rval;
}

inline EVO_Parameter::ParamExpression EVO_Parameter::
GetSubcategory(int const value_index)
{
    ParamExpression rval = NO_PARAM_EXPR;
    if (value_index >= START_EXTERNAL_EXPRS) 
    {
        rval = ParamExpression(EVO_Parameter::MINIMUM
                             + (value_index - ((GetCategory(value_index)
                                              * NumSubcategories())
                                             + START_EXTERNAL_EXPRS)));
    }
    return rval;
}

inline boolean EVO_Parameter::
IsSubcategory(EVO_Parameter::ParamExpression const value)
// To be a valid subcategory, the value must be between MIN and MAX,
// inclusively.
{
    return boolean((value == MINIMUM)
                || (value == TYPICAL)
                || (value == MAXIMUM));
}

inline boolean EVO_Parameter::
IsValidMask(EVO_Parameter::ParamExpression const value)
// To be a valid Mask, the value must be a subcategory (between MIN & MAX) 
// or Measured value
{
    return ((EVO_Parameter::IsSubcategory(value)) || (boolean(value == MEASURED)));
}

inline int EVO_Parameter::
GetSubcategoryNumber(EVO_Parameter::ParamExpression value)
{
    int rval = NO_PARAM_EXPR;
    if (IsSubcategory(value))
    {
        rval = value - MINIMUM; 
    }
    return rval;
}

inline const ExprType& EVO_Parameter::
GetParameterType() const
{
    return Value.GetType();
}

inline int EVO_Parameter::
LargestValueIndex() const
// Return the index of the largest valid slot in the Value array.
{
    return (Value.GetMin() + Value.GetLen()) - 1;
}

// Local Variables:
// mode: c++
// End:
#endif
