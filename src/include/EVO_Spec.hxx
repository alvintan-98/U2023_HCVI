//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_Spec.hxx
// Created: Apr 14, 1995
// Description:
//     Essentially the EVO_Spec represents a 2 dimensional array of
//     expressions. The X direction is Category/Subcategory, and the Y direction
//     is Parameter.
//

#ifndef EVO_SPEC_HXX
#define EVO_SPEC_HXX

#include <EVO_SpecCompat.hxx>
#include "ZipperTable.hxx"
#include <EVO_Parameter.hxx>

#include <array_typedefs.hxx>
class EVO_SpecCat;
// Forward declaration for the Ptr and Array classes below. The actual
// declaration of this class is in the cxx file. See EVO_Spec.cxx for a
// description of this class.

class EVO_Mask;

class EVO_Spec;
// forward declaration

 


class EVO_SpecCat
  : public BaseSharedObject
// The EVO_SpecCat basically represents a named category. The expression is
// referenced through the parent spec's name dot Name
// (i.e. "Spec.Category"). This is done to support the setting of categories in
// a test option (i.e., the flownode has expressions for the active category on
// each spec sheet. If one of these references a test option which references
// "Spec.Category" then the test option will set the category.
{
  public:
    EVO_SpecCat(int tag, int const number, EVO_Spec* const parent);
    EVO_SpecCat(int tag, const EVO_SpecCat& , EVO_Spec* const parent);
    ~EVO_SpecCat();
    
    const SharedString& GetName() const;
    const Expr& GetNumber() const;
    EVO_Spec* GetParent() const;

    void SetName(const char* name);
    void SetNumber(int const number);

    const SharedString& GetIName() const;

    boolean InheritFrom(EVO_SpecCat*);
    boolean UninheritFrom(EVO_SpecCat*);
    const EVO_SpecCat* GetInheritanceParent() const;
    int GetNumInheritedChildren() const;
    const EVO_SpecCat* GetInheritedChild(int) const;
    
    void DebugDump(       FILE*        const file     ,
                          unsigned int const indent   ,
                   const  char*        const selector ) const;
                   
    //Solve of hiding the base class method with the new compiler workshop 6
    void DebugDump (FILE *fp= stderr, int indent=0 ) const {
       DebugDump (fp, indent,NULL ); };

  
  private:
    EVO_SpecPtr Parent;
    // pointer to the spec sheet that contains this category
    SharedString IName;
    // This name is generated in the constructor, and never changes. It is the
    // main name of the Number expression and is used by parameters to reference
    // it. 
    SharedString Name;
    // The name of the category as seen by the user, also used to name the
    // expression below as an alias
    Expr Number;
    // This is a named expression, referenced by Spec.CatName (see above). The
    // value of the expression is the category index for this spec sheet

    EVO_SpecCatPtr InheritanceParent;
    EVO_SpecCatArray InheritedChildren;
    int NumInheritedChildren;
    // Categories this one inherits from/to.
    
    // The following are not implemented:
    EVO_SpecCat();
    EVO_SpecCat(const EVO_SpecCat&);
    const EVO_SpecCat& operator=(const EVO_SpecCat&);
};


class EVO_Spec
  : public BaseSymbol
{
  public:
    enum SpecExpression
    {
        START_SPEC_EXPRS,
        MODE,
        // The spec sheet can be in one of 3 modes:
        // 1. Normal: The default behavior of the spec sheet. When a spec sheet
        //    is executed, it is in this mode.
        // 2. Variance: All the parameters in the spec sheet get their values from
        //    VOUT, which is being modified by the RATIO between the values in
        //    VCATEGORY_1, and VCATEGORY_2
        // 3. UI: (HELP, DON'T KNOW WHAT TO DO HERE) The categories reflect
        //    values that are consistent with themselves (i.e. each category
        //    acts, and is displayed as though, it is the active category).
        CATEGORY,
        // The active category for this spec sheet.
        RATIO,
        // The ratio for the parameter values. This defaults to 100%. 
        END_SPEC_EXPRS
    };

    enum SpecMode
    {
        NORMAL = 1,
        VARIANCE
    };
    
    EVO_Spec(const char* const);
    EVO_Spec();
    EVO_Spec(const EVO_Spec& );
    EVO_Spec(const EVO_Spec&, const char *paramText, boolean suffix);
    ~EVO_Spec();

    void InsertCategory(int const cat_index);
    // Walk down all the params and do
    //     InsertSlot(min_index, EVO_Parameter::NumSubcategories())
    // where min_index is the index of the smallest subcategory in that category
    // (i.e. the MIN subcategory).
    void DeleteCategory(int const cat_index);
    // Walk down all the params and do
    //     DeleteSlot(min_index, EVO_Parameter::NumSubcategories(), TRUE);
    // where min_index is the index of the smallest subcategory in that category
    // (i.e. the MIN subcategory).

    void SetActiveCategory(int const category_num, ExprStatusType CatExprStatus = JAMMED);
    // Set the value of the active category type to category of value_index. 
    int GetActiveCategory() const;
    void ResetActiveCategory();
    // Sets the value of the ActiveCategory expression to TR_NO_INT.
    void ResetAllParameterMasks();
    // Sets the value of the Mask expression in each parameter to TR_NO_INT.

    int NumberOfCategories() const;// inlined below
    
    static const char* GetSpecExprTag(SpecExpression const);
    // This can be used by the tool to provide labels to some of the above
    // expressions. 

    const SharedString& GetSharedCategoryName(int cat_number) const;
    const char* GetCategoryName(int cat_number) const;
    void RenameCategory(int cat_number, const char* name, bool anonynmousOk = true);
    int LookupCategory(const char* name) const;
    const SharedString& GetCategoryIName(int cat_number) const;
    void VerifyCategoryExists(int cat_number);
    static int GetCategoryNumber(int value_index);
    static int GetMinIndex(int const cat_number);
    // return the index for the MINIMUM subcategory for cat_number
  
    boolean InheritCategory(const char* fromName, const char* toName);
    boolean UninheritCategory(const char* fromName, const char* toName);
    // Add/remove the specified category inheritance. Inherit returns FALSE
    // if it would cause a loop and leaves category inheritance unchanged.
    //  Uninherit returns FALSE if the given inheritance did not exist.

    int GetCategoryInheritanceParent(int catNumber) const;
    int NumCategoryInhertedChildren(int catNumber) const;
    int GetCategoryInheritedChild(int catNumber, int childIndex) const;
    // Return the category number for the inherited parent/children of the
    // given category number.
  
    EVO_Parameter* GetParameter(int const which) const;
    // Call this to get the parameter at index 'which'. Note that this may
    // return NULL.
    EVO_Parameter* AllocParameter(int const which);
    // Allocate a parameter (if one does not exist) at position 'which'. This
    // will never return a NULL.
    void InsertParameter(int which);
    // makes a given parameter slot available
    void RemoveParameter(int which);
    int FindParameterIndex(const EVO_Parameter* parameter);
    int FindParameterIndex(const EVO_Parameter* parameter) const;
    int FindParameterIndex(const char* param_name) const;
    int NumberOfParameters() const; // inlined below

    Expr* GetExpr(SpecExpression); // inlined below

    boolean HasMask(const EVO_Mask*) const;
    // Returns true if the given mask is in this spec's mask list.
  
    int NumberOfMasks() const;     // inlined below
    const EVO_Mask* GetMask(int index) const;
    // Access to the entries in this spec's Mask list. These are all the Masks that
    // mask any of the parameters in this spec.
  
    void SetActiveMask(EVO_Mask*);
    // Set the active mask which is used to determine when to execute the default
    // mask the spec applies to its params.

    const EVO_Mask* GetActiveMask() const;
    // Returns the current active mask
  
    void AddDefaultMaskToParams(EVO_Mask*);
    // All of this spec's params that aren't already in the given mask are added to
    // it using the mask's default.
  
    void AddMask(EVO_Mask*);
    void RemoveMask(EVO_Mask*);
    // These are used by the EVO_Mask object to add or remove itself
    // from the spec's list of masks. I am intentionally not giving access
    // to the list of masks. At least for now, I don't want it to be used
    // by anyone except the spec.

    int GetSyntaxVersion() const;
    boolean SetSyntaxVersion(int);

    int GetSpecID () const;

    EVO_Parameter* AllocParameter(int const which, const char* the_name );

    // Alloc a named Parameter object using the same method use for allocation
    // of an unnamed parameter (this is used to make Evo_Parameter be able to call
    // CheckNullReplace so overlay will work correctly.
    EVO_Parameter* AllocParameterNamed(int const which, const char* the_name,
                                       bool anonymousOk = false);
  
    // LTXun21613 - add this service for Ev_exec to call at program load time.
    // This finds all the specs with only one mask and executes that mask.
    static void ExecuteUnambiguousMasks();
  
    boolean IsCachedCatExprStatusSet(ExprStatusType flag);

    // Temporary solution: Till will decide how to get events from BaseSymbol::Rename and BaseSymbol::PutComment functions.
    boolean RenameParam(EVO_Parameter* specPar, const char* name);
    void SetParamComment(EVO_Parameter* specPar, const char* comment);

    int SyntaxVersion;
    // Version number associated with spec syntax.
    // Version 1 is pre-June-99, Version 2 created June-99.
  
    EVO_SpecCatArray Category;
private:
    // List of categories for this spec sheet. Defines the "X" axis labels in
    // the spec tool.
    int CategoryTag;
public:
    // Used to uniquely identify categories for internal use.
    int NumCategories;
    // This is here as an optimization so that the number of categories is
    // quickly available.
    
    EVO_ParameterArray Parameter;
    // List of parameters for this spec sheet. Defines the "Y" axis labels in
    // the spec tool.
    int NumParameters;
private:
    // This is here as an optimization so that the number of parameters is
    // quickly available.

    EVO_MaskPtr ActiveMask;
    EVO_MaskArray Mask;
    int NumMasks;
    // List of all the masks that mask parameters in this spec. The mask
    // object is responsible for adding and removing itself from this list.
    // This list is used to mask new parameters with the mask default.
    // The ActiveMask is the last one that executed.
  
    ExprArray Expression;
    // One expression for each SpecExpression enumeration above.

    int SpecID;

    void InitSpecExpressions();
    // Walk through the array of spec expressions and set up their initial
    // values.
    
    static int GetExprTagId(SpecExpression const);
    static int GetExprTagId(const char* const);
    // use the above 2 functions to get an id that can be used to get more
    // information about one of the internal spec expressions (see the
    // SpecExpression enumeration above). 

    void DeleteParameterSlot(int which);
    virtual void SetAncChange__vtl(BaseStatusObj* child,
                             const EVO_Status&,
                                   EVO_StatusData* data);
    virtual void DebugDump__vtl(FILE *file = stderr,
                                unsigned int indent = 0,
                          const char* selector      = NULL) const;
    void SaveVersion1Syntax(FILE *file = stderr, int indent = 0);    
    void SaveVersion2Syntax(FILE *file = stderr, int indent = 0);    

    ExprStatusType CachedCatExprStatus;
    // used to cache the status of CategoryExpr that was set.

    	// defined this here from EVO_Spec.cxx for gcc port -Brune 4/2004
	const SharedString *
	GetSharedString(const char*string);
};

/////////////////////////////////// INLINE IMPLEMENTATIONS ///////////////////

inline int EVO_Spec::
GetMinIndex(int const cat_number)
{
    return EVO_Parameter::START_EXTERNAL_EXPRS
        + (cat_number * EVO_Parameter::NumSubcategories());
}

inline int EVO_Spec::
NumberOfCategories() const
{
    return NumCategories;
}

inline int EVO_Spec::
NumberOfParameters() const
{
    return NumParameters;
}

inline int EVO_Spec::
NumberOfMasks() const
{
  return NumMasks;
}


inline int EVO_Spec::
GetSpecID () const
{
    return SpecID;
}

// Local Variables:
// mode: c++
// End:
#endif
