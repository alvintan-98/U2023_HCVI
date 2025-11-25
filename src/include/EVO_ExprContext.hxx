//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_ExprContext.hxx
// Created: Sep 11, 1995
// Description:
//     An ExprContext describes a setup for all the expressions in
//     envision. This is bassically a category setting for each spec sheet, and
//     a set of masks.
//
// Proposed Ascii io syntax:
//    EVO_ExprContext <name> {
//        <spec_name> = <category_name>;
//        <spec_name> = <category_name>;
//        <spec_name> = <category_name>;
//        <mask_name>;
//        <mask_name>;
//        <mask_name>;
//    }
//    

#ifndef EVO_EXPRCONTEXT_HXX
#define EVO_EXPRCONTEXT_HXX

#include <symtab.hxx>

class IPC_MSG;
class EVO_ExprContext; // forward reference

 

class EVO_SpecPair
  : public BaseSharedObject
{
  public:
    EVO_SpecPair(EVO_ExprContext* parent,
                 EVO_Spec* spec,
                 const char* Category = NULL);
    EVO_SpecPair(const EVO_SpecPair& other, EVO_ExprContext* parent);
    ~EVO_SpecPair();

    EVO_Spec* GetSpec() { return SpecSheet.dref(); }
    boolean SetCategory(const char* category) { return Category.Change(category); }
    int GetCategory() { return Category.GetIntValue(); }
    boolean Execute();
    void Save(FILE*, int);
  private:
    EVO_ExprContextPtr Parent;
    EVO_SpecPtr SpecSheet;
    Expr Category;
};



class EVO_ExprContext
  : public BaseSymbol
{
  public:
    EVO_ExprContext(const char* name = NULL);
    EVO_ExprContext(const EVO_ExprContext&);
    ~EVO_ExprContext();

    void SetCategory(EVO_Spec* spec, const char* category);
    int GetCategoryIndex(EVO_Spec* spec);
    // Return the index of the spec pair for this spec.
    void DelCategory(int which);
    int GetNumCategories() const;
    EVO_Spec* GetSpec(int which);
    int GetCategory(int which);
    
    void AddMask(EVO_Mask* mask);
    void DelMask(int which);
    int GetNumMasks() const;
    
  private:
    EVO_SpecPairArray Category;
    EVO_MaskArray Mask;

    virtual void DebugDump__vtl(FILE *file = stderr,
				unsigned int indent = 0,
				const char* selector = NULL) const;
    
      virtual void    SetAncChange__vtl( BaseStatusObj*    the_obj,
                                         const EVO_Status& the_status,
                                         EVO_StatusData*   the_data );
    
    virtual boolean Execute__vtl();
};


inline EVO_Spec* EVO_ExprContext::
GetSpec(int which)
{
    EVO_Spec* rval = NULL; 
    if ((which >= 0)  && (which <= Category.LargestDefined()))
    {
        rval = Category[which]->GetSpec(); 
    }
    return rval;
}

inline int EVO_ExprContext::
GetCategory(int which)
{
    int rval = -1; 
    if ((which >= 0)  && (which <= Category.LargestDefined()))
    {
        rval = Category[which]->GetCategory();
    }
    return rval;
}

#endif
