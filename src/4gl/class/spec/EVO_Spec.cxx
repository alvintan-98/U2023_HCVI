//
//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_Spec.cxx
// Created: Apr 17, 1995
// Description:
//     Implementation of the EVO_Spec class.
// History:
//    04-07-97  RST  Added AutoProfiler.
//    11/14/02  JT   Delete the spec reference pointer in ActiveMask before
//                   deleting the Mask list -- LTXun23781
//

#include <TestProg.hxx>
#include <Profiler/Region_Timer.hxx>

#include <strBase.hxx>

// DevelopmentTool (for SendChangedEvent)
#include "EventsAPI.h"

inline
const SharedString *
EVO_Spec::GetSharedString(const char*string)
{
    	return EV_CURTP -> GetSharedStringTable ().Submit (EV_SPEC, string);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Temporary solution: Till will decide how to get events from BaseSymbol::Rename and BaseSymbol::PutComment functions.
//
boolean EVO_Spec::RenameParam(EVO_Parameter* specPar, const char* name)
{
    if(specPar->Rename(name))
    {
        IncrementTransactionId();
        LTXC::UBI::Events::SendChangedEvent(this);
        return TRUE;
    }

    return FALSE;
}

void EVO_Spec::SetParamComment(EVO_Parameter* specPar, const char* comment)
{
    specPar->PutComment(comment);
    IncrementTransactionId();
    LTXC::UBI::Events::SendChangedEvent(this);
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static struct
// This struct stores some information about internal expressions for the
// parameter. Information such as the Tag (for expr table lookups), Format (for
// internally generated expressions), etc. can be put in this table. Note that
// the order in the table is not important, since the lookup routines search the
// table and do not depend on the position inside it.
{
    EVO_Spec::SpecExpression SpecExprVal;
    // The enumeration value.
    
    const char* Tag;
    // The internal name of the expression as it is in the symbol table. Note
    // that most of these should be hidden from the consumer of the class.

    ExprFundementalType DefaultType;
    // Default exprtype for the expression. If DefaultType is other than
    // EXPR_NONE, then FixType the expression to DefaultType.

    ExprStatusType DefaultStatus;
    // Default expression status bits.

    double DefaultValue;
}
SpecExprTags[] =
{
    {
        EVO_Spec::MODE,
        "Mode",
        EXPR_INTEGER,
        ExprStatusType(SYSTEM_DEFINED_TYPE
                       | SYSTEM_DEFAULTED_VALUE),
        double(EVO_Spec::NORMAL)
    },
    {
        EVO_Spec::CATEGORY,
        "Category",
        EXPR_INTEGER,
        ExprStatusType(SYSTEM_DEFINED_TYPE
                       | SYSTEM_DEFAULTED_VALUE),
        0.0
    },
    {
        EVO_Spec::RATIO,
        "Ratio",
        EXPR_REAL,
        ExprStatusType(SYSTEM_DEFINED_TYPE
                       | SYSTEM_DEFAULTED_VALUE),
        1.0
    }
};

////////////////////////////////// EVO_SPECCATPTR //////////////////////////////
// This one operator for EVO_SpecCatPtr is here because it needs to
// know that EVO_SpecCat derives from BaseSharedObject in order to find the
// right shmptr::operator=. I can't put it in the header file because the
// EVO_SpecCatPtr definition is before EVO_SpecCat (because EVO_SpecCat
// uses the EVO_SpecCatPtr.
// 


///////////////////////////////////// EVO_SPECCAT //////////////////////////////

EVO_SpecCat::
EVO_SpecCat(int tag, int const number, EVO_Spec* const parent)
  : Parent(*parent),
    Name(),
    IName(),
    Number(*parent,&IName),
    InheritanceParent(),
    InheritedChildren(BASE_SHARED_SHMINFO),
    NumInheritedChildren(0)
{
    char buf[256];
    sprintf(buf, "_Cat_%d",tag);
    IName.SetString(buf, BASE_SHARED_SHMINFO);
    Number.FixType(EXPR_INTEGER);
    Number.Jam(number);
    Number.SetAlias(&Name);
    Number.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                        | SYSTEM_DEFAULTED_VALUE));

}

EVO_SpecCat::
EVO_SpecCat(int tag, const EVO_SpecCat& other, EVO_Spec* const parent)
  : Parent(*parent),
    Name(other.Name),
    IName(),
    Number(*parent,&IName),
    InheritanceParent(),      // Can't set up inheritance because spec might
    InheritedChildren(BASE_SHARED_SHMINFO),  // not have made corresponding cat yet - will
    NumInheritedChildren(0)   // have to let spec copy these
{
    char buf[256];
    sprintf(buf, "_Cat_%d",tag);
    IName.SetString(buf, BASE_SHARED_SHMINFO);
    Number.FixType(EXPR_INTEGER);
    Number.Jam(other.Number.GetIntValue());
    Number.SetAlias(&Name);
    Number.SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE
                                        | SYSTEM_DEFAULTED_VALUE));
}

EVO_SpecCat::
~EVO_SpecCat()
{
}

const SharedString& EVO_SpecCat::
GetName() const
{
    return Name;
}

const Expr& EVO_SpecCat::
GetNumber() const
{
    return Number;
}

EVO_Spec* EVO_SpecCat::
GetParent() const
{
    return Parent.dref();
}

void EVO_SpecCat::
SetName(const char* const name)
{
    Name.SetString(name, BASE_SHARED_SHMINFO);
}

void EVO_SpecCat::
SetNumber(int const number)
{
    Number.JamLazy(number);
}

const SharedString& EVO_SpecCat::
GetIName() const
{
    return IName;
}

boolean EVO_SpecCat::InheritFrom(EVO_SpecCat *cat)
{
  // We don't allow circular inheritance - so first follow the inheritance
  // links back from cat and make sure that this one isn't there
  if (cat) {
    EVO_SpecCat *prevCat = cat;
    while (prevCat) {
      if (prevCat == this) {
	const char *fromName = cat->Name.GetString();
	const char *toName = Name.GetString();
	if (fromName  &&  toName) {
	  char *catNames = new char[strlen(fromName) + strlen(toName) + 5];
	  sprintf(catNames, "%s to %s", fromName, toName);
	  tr_error_handler(ERR_EVERROR, SPEC_SUPPORT, ERR_TR, "ERROR_3_STR", 0,
			   __FILE__, __LINE__, "Category inheritance from ",
			   catNames, "would create an illegal circular inheritance!");
	  delete[] catNames;
	}
	return FALSE;
      }
      prevCat = prevCat->InheritanceParent.dref();
    }
  }
  
  // If we were already inherited from something else - remove ourself
  // from its "to" list
  if (InheritanceParent.dref() != NULL) {
    int numCats = InheritanceParent->InheritedChildren.GetSize();
    for (int i = 0; i < numCats; i++)
      if (InheritanceParent->InheritedChildren[i].dref() == this) {
	InheritedChildren[i].SetNull(); 
	InheritanceParent->InheritedChildren.Compress();
	InheritanceParent->NumInheritedChildren--;
	break;
      }
  }
  
  InheritanceParent = cat;
  if (cat)
    cat->InheritedChildren[cat->NumInheritedChildren++] = this;
  
  return TRUE;
}

boolean EVO_SpecCat::UninheritFrom(EVO_SpecCat *cat)
{
  boolean status = FALSE;
  if (InheritanceParent.dref() == cat)
    status = InheritFrom(NULL);
  return status;
}

const EVO_SpecCat* EVO_SpecCat::GetInheritanceParent() const
{
  return InheritanceParent.dref();
}

int EVO_SpecCat::GetNumInheritedChildren() const
{
  return NumInheritedChildren;
}

const EVO_SpecCat* EVO_SpecCat::GetInheritedChild(int which) const
{
  const EVO_SpecCat* child = NULL;

  if (which >= 0 && which < NumInheritedChildren)
    child = InheritedChildren[which].dref();
  return child;
}

void EVO_SpecCat::
DebugDump(       FILE*        const file,
                 unsigned int const,
          const  char*        const) const
{
    fprintf(file, "Name = %s, Number = %s, InheritsFrom = %s, InheritsTo = %s",
            EV_NS(Name.GetString()), EV_NS(Number.Id()),
            InheritanceParent.dref() ? InheritanceParent->GetName().GetString() : "None",
    NumInheritedChildren == 0 ? "None" : "");
    for (int i = 0; i < NumInheritedChildren; i++)
        fprintf(file, "%s%s", i>0 ? ", " : "", (char*)(InheritedChildren[i]->Name));
}

///////////////////////////////////// EVO_SPEC //////////////////////////////

EVO_Spec::
EVO_Spec(const char* const name)
  : BaseSymbol(name, EV_SPEC),
    SyntaxVersion(2),
    Category(BASE_SYMBOL_SHMINFO),
    CategoryTag(0),
    NumCategories(0),
    Parameter(BASE_SYMBOL_SHMINFO),
    NumParameters(0),
    ActiveMask(),
    Mask(BASE_SYMBOL_SHMINFO),
    NumMasks(0),
    CachedCatExprStatus(JAMMED),
    SpecID (EV_CURTP -> AllocateSpecId (*this)),
    Expression(BASE_SYMBOL_SHMINFO)
{
    InitSpecExpressions();
    
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
}

EVO_Spec::
EVO_Spec()
  : BaseSymbol(EV_SPEC),
    SyntaxVersion(2),
    Category(BASE_SYMBOL_SHMINFO),
    CategoryTag(0),
    NumCategories(0),
    Parameter(BASE_SYMBOL_SHMINFO),
    NumParameters(0),
    ActiveMask(),
    Mask(BASE_SYMBOL_SHMINFO),
    NumMasks(0),
    CachedCatExprStatus(JAMMED),
    Expression(BASE_SYMBOL_SHMINFO)

{
    InitSpecExpressions();
}

EVO_Spec::
EVO_Spec(const EVO_Spec& )
  : BaseSymbol(EV_SPEC),
    SyntaxVersion(2),
    Category(BASE_SYMBOL_SHMINFO),
    CategoryTag(0),
    NumCategories(0),
    Parameter(BASE_SYMBOL_SHMINFO),
    NumParameters(0),
    ActiveMask(),
    Mask(BASE_SYMBOL_SHMINFO),
    NumMasks(0),
    CachedCatExprStatus(JAMMED),
    SpecID (EV_CURTP -> AllocateSpecId (*this)),
    Expression(BASE_SYMBOL_SHMINFO)
{
    InitSpecExpressions();
}

EVO_Spec::
EVO_Spec(const EVO_Spec& other, const char *paramText, boolean suffix)
  : BaseSymbol(EV_SPEC),
    SyntaxVersion(2),
    Category(BASE_SYMBOL_SHMINFO),
    CategoryTag(0),
    NumCategories(0),
    Parameter(BASE_SYMBOL_SHMINFO),
    NumParameters(0),
    ActiveMask(),
    Mask(BASE_SYMBOL_SHMINFO),
    NumMasks(0),
    CachedCatExprStatus(JAMMED),
    SpecID (EV_CURTP -> AllocateSpecId (*this)),
    Expression(BASE_SYMBOL_SHMINFO)
{
  CopyPrivacyFields(&other);
  InitSpecExpressions();
  EV_CURTP->DisableDerivedPrivacyUpdate();

  // if there isn't a new param prefix/suffix don't do the rest
  if (paramText  &&  *paramText) {
    // Copy the categories, then copy the category inheritance.
    EVO_SpecCat *otherCat = NULL;
    int cat = 0;
    for (cat = 0; cat < other.NumCategories; cat++) {
      otherCat = other.Category[cat].dref();
      if (otherCat)
	Category[NumCategories++] = new(BASE_SYMBOL_SHMINFO) EVO_SpecCat(CategoryTag++, *otherCat, this);
    }
    for (cat = 0; cat < other.NumCategories; cat++) {
      otherCat = other.Category[cat].dref();
      if (otherCat) {
	const EVO_SpecCat* catParent = otherCat->GetInheritanceParent();
	if (catParent)
	  InheritCategory(catParent->GetName().GetString(),
			  otherCat->GetName().GetString());
      }
    }

    // now add all the parameters
    for (int param = 0; param < other.NumParameters; param++) {
      EVO_Parameter *otherParam = other.GetParameter(param);
      if (otherParam && otherParam->GetName()) {     // only do named params ?
	const char *oldName = otherParam->GetName();
	char *newName = new char[strlen(oldName) + strlen(paramText) + 1];
	if (suffix)
	  sprintf(newName, "%s%s", oldName, paramText);
	else
	  sprintf(newName, "%s%s", paramText, oldName);

	EVO_Parameter *newParam = new(BASE_SYMBOL_SHMINFO) EVO_Parameter(*otherParam, this);
	Parameter[NumParameters++] = newParam;
	newParam->Rename(newName);
        if( newName ) delete[] newName;
        newName = NULL;
      }
    }
  }
  EV_CURTP->EnableDerivedPrivacyUpdate();
  EV_CURTP->UpdateDerivedPrivacy();
}


EVO_Spec::
~EVO_Spec()
{
   int ii = 0;
   for (ii = NumParameters - 1;
        ii >= 0;
        ii--)
   {
      EVO_Parameter* pp = GetParameter(ii);
      if (pp != NULL) {
        // diana, 7/31/07. spr113977
        // first remove myself from parameter's ancestor list -- don't want this spec,
        // which is about to go away, to end up in the ancestor list of the
        // parameter's EVO_NullSymbol's replacement during overlay. The parameters
        // are within the spec which is being overlayed and will come back into the
        // spec as part of its load process. Only the Mask object needs to update
        // its entry for the parameter during overlay of the spec.
        pp->DelAncestor(this);
        
        pp->Destruct(IsToOverlay());
      }
   }
   for (int cat = 0; cat < NumCategories; cat++)
   {
      delete Category[cat].dref();
      Category[cat].SetNull();  
   }
   
   for (int ee = (int)START_SPEC_EXPRS;
        ee < (int)END_SPEC_EXPRS;
        ee++)
   {
      if (!Expression[ee].IsNull())
      {
         delete Expression[ee].dref();
         Expression[ee].SetNull(); 
      }
   }

   EVO_Mask* mm = (EVO_Mask*)ActiveMask.dref();
   if( mm )
   {
      mm->RemoveActiveSpec( this );
      ActiveMask.SetNull();
   }

   for (ii = 0; ii < NumMasks; ii++)
      Mask[ii]->RemoveSpec(this);
   EV_CURTP -> DeallocateSpecId (SpecID);
   SpecID = -1;
   EV_CURTP->UpdateDerivedPrivacy();

}

Expr* EVO_Spec::
GetExpr(EVO_Spec::SpecExpression which)
{
    return Expression[which].dref();
}

void EVO_Spec::
InsertCategory(int const cat_number)
{
    if (cat_number >= 0)
    {
        // first insert the new EVO_SpecCat object into the category array.
        Category.Skootch(cat_number);
        Category[cat_number] = *(new(BASE_SYMBOL_SHMINFO) EVO_SpecCat(CategoryTag++, cat_number, this));

        // Now walk through all the categories above this spot and increment
        // their category numbers.
        NumCategories = Category.LargestDefined() + 1;
        if ( GetActiveCategory() >= cat_number)  // Then change the active catagory number
           SetActiveCategory( GetActiveCategory() + 1, CachedCatExprStatus);
        for (int cat = cat_number+1; cat < NumCategories; cat++)
        {
            Category[cat]->SetNumber(cat);
        }

        // Now walk through all the parameters and tell them to insert
        // EVO_Parameter::NumSubcategories() expressions starting at
        // min_index.
        for (int param = 0; param < NumParameters; param++)
        {
            if (!Parameter[param].IsNull())
            {
                Parameter[param]->InsertCategory(cat_number);
            }
        }

        LTXC::UBI::Events::SendChangedEvent(this);
    }
}

void EVO_Spec::
DeleteCategory(int const cat_number)
{
    if ((cat_number >= 0)
     && (cat_number < NumCategories))
    {
	// If this category is inherited by others, ask the user if they
	// really want to delete it
	const char* catName = Category[cat_number]->GetName().GetString();
	int numChildren = NumCategoryInhertedChildren(cat_number);
	if (numChildren > 0) {
	  char **childNames = new char *[numChildren];
	  
	  // Sorry -- this silly strBase class only has a prepend... it has
	  // an operator+, but that prepends too - ugh! So I have to build 
	  // the message backwards. Note that it's operator= is broken too
	  // if you assign it to itself.
	  strBase msg("?");
	  msg.prepend(catName);
	  msg.prepend("\nDeleting it will first uninherit each of these." 
		      "\nDo you still want to delete category ");
	  for (int i = 0; i < numChildren; i++) {
	    int childCategory = GetCategoryInheritedChild(cat_number, i);
	    msg.prepend("  ");
	    childNames[i] = (char*)(Category[childCategory]->GetName().GetString());
	    msg.prepend(childNames[i]);
	  }
	  msg.prepend("     ");
	  msg.prepend(" is being inherited by the following categories:\n     ");
	  msg.prepend(catName);
	  msg.prepend("Category ");
	  int answer =
	    tr_error_handler(ERR_YES_NO, SPEC_SUPPORT, ERR_TR, "ERROR_1_STR",
			     0, __FILE__, __LINE__, msg.value());
	  if (answer == 0) {
	    // user said no
	    delete []childNames;
	    return;
	  }
	  
	  for (int ii = 0; ii < numChildren; ii++)
	    UninheritCategory(catName, childNames[ii]);

	  // I don't want to delete the names, just the array storage.
	  delete []childNames;
	}

	// If this category was inherited from another, first uninherit it
	// If we don't do this, then when the parameter starts deleting cells,
	// it will attempt to reinherit...
	int parentCat = GetCategoryInheritanceParent(cat_number);
	if (parentCat != -1)
	  UninheritCategory(Category[parentCat]->GetName().GetString(),
			    catName);
	
        // Delete this category from each parameter
        for (int param = 0; param < NumParameters; param++)
        {
            if (!Parameter[param].IsNull())
                Parameter[param]->DeleteCategory(cat_number);
        }

        // Now remove the EVO_SpecCat from the Category array
	// LTXun15037 - need to do this after the category is deleted
	// from the parameter because that process uses more general
	// parameter cell delete methods that need to use the category
        delete Category[cat_number].dref();
        Category[cat_number].SetNull(); 
        Category.Squeeze(cat_number);

        int active_cat = GetActiveCategory();
        if (active_cat > cat_number)
            SetActiveCategory(active_cat - 1, CachedCatExprStatus);

        // Now walk through the EVO_SpecCats from cat_number up and reset their
        // category numbers
        NumCategories = Category.LargestDefined() + 1;
        for (int cat = cat_number; cat < NumCategories; cat++)
        {
	    if (!Category[cat].IsNull())
	        Category[cat]->SetNumber(cat);
        }

        LTXC::UBI::Events::SendChangedEvent(this);
    }
}

void EVO_Spec::
VerifyCategoryExists(int cat_number)
{
    if (Category[cat_number].IsNull())
    {
        Category[cat_number] = *(new(BASE_SYMBOL_SHMINFO) EVO_SpecCat(CategoryTag++, cat_number, this));
        NumCategories        = Category.LargestDefined() + 1; 
    }
}

void EVO_Spec::
SetActiveCategory(int const cat_number, ExprStatusType CatExprStatus)
{
   Region_Timer rt( "EVO_Spec::SetActiveCategory", __FILE__, __LINE__, this );
    if ((cat_number >= 0)
     && (cat_number < NumCategories))
    {
        Expression[CATEGORY]->JamLazy(cat_number);

	// Cache the CatExprStatus
	CachedCatExprStatus = CatExprStatus;

    LTXC::UBI::Events::SendChangedEvent(this);
    }
}

void EVO_Spec::
ResetActiveCategory()
{
    Expression[CATEGORY]->Jam(TR_NO_INT);
    CachedCatExprStatus = JAMMED;
}

void EVO_Spec::
ResetAllParameterMasks()
{
    for (int ii = 0; ii < NumParameters; ii++)
    {
        EVO_Parameter* param = GetParameter(ii);
        if (param != NULL)
        {
            param->SetMask(EVO_Parameter::NO_PARAM_EXPR);
        }
    }
}

int EVO_Spec::
GetActiveCategory() const
{
    return Expression[CATEGORY]->GetIntValue();
}

const char* EVO_Spec::
GetSpecExprTag(EVO_Spec::SpecExpression const spec_expr)
{
    for (int ii = 0; ii < EV_DIM(SpecExprTags); ii++)
    {
        if (SpecExprTags[ii].SpecExprVal == spec_expr)
            return SpecExprTags[ii].Tag;
    }
    return NULL;
}

const char* EVO_Spec::
GetCategoryName(int cat_num) const
{
    const char* rval = NULL;
    if ((cat_num >= 0)
     && (cat_num <= NumCategories))
    {
        if (!Category[cat_num].IsNull())
            rval = GetSharedCategoryName(cat_num).GetString(); 
    }
    return rval;
}

void EVO_Spec::
RenameCategory(int cat_number, const char* name, bool anonynmousOk)
{
  // first check other category names...
  for ( int ncat = 0; ncat < NumCategories; ncat++ )
    { // dont allow 2 categories with the same name.
      if (  strcmp ( EV_NS(name), EV_NS(GetCategoryName(ncat) ) ) == 0 )
	{
	  tr_error_handler (CONTINUE, SYMBOL_TABLE, TR, "OBJEXIST", 0,
			    __FILE__, __LINE__, EV_NS(name), EV_NS(ev_GetTypeStr ( GetType())),
			    EV_NS(name), EV_NS(ev_GetTypeStr( GetType())));
	  return; // and bail
	}
    }
  
  //LTXun03317 SpectTool permits Category name Normal 
  BaseSymbol *bb = TR_FindSymbol ( name, EV_NOTHING ); 
  if (bb) // check to see if the name exists in the symbol table...   bad news,
    { // we found something, spread the joy around, but do nothing. 4-15-99 VG
      if ( bb-> GetType() == EV_RESERVED_WORD )
	{
	  // look thru "reserved" keywords, not the reserved words, LTXun03317 phase II, 6-2-99 VG
	  EVResource evr (EV_KEYWORD);
	  int nkey = evr.GetNumOfResources();
	  for ( int nn = 0; nn<nkey; nn++ ) //look for matching name
	    {   // if found, then reject rename operation
	      if ( strcmp ( EV_NS(bb->GetName()), EV_NS(evr.GetResourceLabel(nn)) ) == 0 )
		{
		  tr_error_handler (CONTINUE, SYMBOL_TABLE, TR, "OBJEXIST", 0,
				    __FILE__, __LINE__, EV_NS(name), EV_NS(ev_GetTypeStr ( GetType())),
				    EV_NS(name), EV_NS(ev_GetTypeStr(bb->GetType())));
		  return; // and bail
		}
	    }
	}
//       else // fail on name match with all other ev_types
// 	{
// 	  tr_error_handler (CONTINUE, SYMBOL_TABLE, TR, "OBJEXIST", 0,
// 			    __FILE__, __LINE__, name, ev_GetTypeStr ( GetType()),
// 			    name, ev_GetTypeStr (bb->GetType()));
// 	  return; // and bail
// 	}
    }
  
  if ((cat_number >= 0)
      && (cat_number < NumCategories))
    {
      if (Category[cat_number].IsNull())
	{
	  Category[cat_number] = *(new(BASE_SYMBOL_SHMINFO) EVO_SpecCat(CategoryTag++, cat_number, this));
	  // Now walk through all the categories above this spot and increment
	  // their category numbers.
	  NumCategories = Category.LargestDefined() + 1;
	  for (int cat = cat_number+1; cat < NumCategories; cat++)
	    {
	      Category[cat]->SetNumber(cat);
	    }
	}
      if (EV_CheckNameSyntax(name, NULL, CONTINUE, anonynmousOk)) // LTXtr05305 7/14/96, TY
	Category[cat_number]->SetName(name);

      LTXC::UBI::Events::SendChangedEvent(this);
    } 
}

int EVO_Spec::
LookupCategory(const char* name) const
{
    int rval = -1; 
    if (name != NULL)
    {
        for (int ii = 0; ii < NumCategories; ii++)
        {
            if (!Category[ii].IsNull())
            {
                const char* cat_name = Category[ii]->GetName().GetString(); 
                if ((cat_name != NULL)
                 && (strcmp(cat_name, name) == 0))
                {
                    rval = ii;
                    break;
                }
            }
        }
    }
    return rval;
}



const SharedString& EVO_Spec::
GetSharedCategoryName(int cat_num) const
{
    EV_ASSERT1(cat_num >= 0,
               "cat_num %d illegal must be >= 0",
               cat_num);
    if (Category[cat_num].IsNull())
    {
        EVO_Spec* This = (EVO_Spec*)this; 
        This->InsertCategory(cat_num);
    }
    return Category[cat_num]->GetName();
}

const SharedString& EVO_Spec::
GetCategoryIName(int cat_num) const
{
    EV_ASSERT1(cat_num >= 0,
               "cat_num %d illegal must be >= 0",
               cat_num);
    if (Category[cat_num].IsNull())
    {
        EVO_Spec* This = (EVO_Spec*)this; 
        This->InsertCategory(cat_num);
    }
    return Category[cat_num]->GetIName();
}

int EVO_Spec::
GetCategoryNumber(int value_index)
{
    int rval = -1; 
    if (value_index >= 0)
    {
       rval = value_index / EVO_Parameter::NumSubcategories();
    }
    return rval;
}


boolean EVO_Spec::InheritCategory(const char* fromName, const char* toName)
{
  boolean status = FALSE;

  if (fromName == NULL)
    tr_error_handler(ERR_EVERROR, SPEC_SUPPORT, ERR_TR, "ERROR_1_STR", 0,
		     __FILE__, __LINE__,
		     "Category inheritance from an unnamed category is not permitted.");

  if (toName == NULL)
    tr_error_handler(ERR_EVERROR, SPEC_SUPPORT, ERR_TR, "ERROR_1_STR", 0,
		     __FILE__, __LINE__,
		     "Category inheritance to an unnamed category is not permitted.");
  if (fromName == NULL  || toName == NULL)
    return status;


  // Add the inheritance to the categories - this handles the circularity check
  // and stops categories involved in inheritance from later being unnamed.
  int fromCatNum = LookupCategory(fromName);
  if (fromCatNum < 0)
    tr_error_handler(ERR_EVERROR, SPEC_SUPPORT, ERR_TR, "ERROR_3_STR", 0,
		     __FILE__, __LINE__,
		     "There is no category named ", fromName, " in this spec sheet.");
  int toCatNum = LookupCategory(toName);
  if (toCatNum < 0)
    tr_error_handler(ERR_EVERROR, SPEC_SUPPORT, ERR_TR, "ERROR_3_STR", 0,
		     __FILE__, __LINE__,
		     "There is no category named ", toName, " in this spec sheet.");
  
  if (fromCatNum >= 0  &&  toCatNum >= 0) {
    // Is the "to" category already inherited from something else?
    const EVO_SpecCat* toParent = Category[toCatNum]->GetInheritanceParent();
    if (toParent != NULL) {
      if (toParent == Category[fromCatNum].dref())
	// This inheritance is already in place - nothing to do
	return TRUE;
      else
	// Uninherit the existing inheritance first so that the parameters
	// will clean out the old expressions.
	UninheritCategory(toParent->GetName().GetString(), toName);
    }
    
    status = Category[toCatNum]->InheritFrom(Category[fromCatNum].dref());
  }

  // Tell the parameters to add the inheritance.
  if (status)
    for (int ii = 0; ii < NumParameters; ii++)
      if (Parameter[ii].dref())
	Parameter[ii]->AddCategoryInheritance(fromCatNum, toCatNum);
  
      LTXC::UBI::Events::SendChangedEvent(this);

  return status;
}

boolean EVO_Spec::UninheritCategory(const char* fromName, const char* toName)
{
  boolean status = FALSE;
  if (fromName == NULL)
    tr_error_handler(ERR_EVERROR, SPEC_SUPPORT, ERR_TR, "ERROR_1_STR", 0,
		     __FILE__, __LINE__,
		     "No from category name provided to UninheritCategory.");
  if (toName == NULL)
    tr_error_handler(ERR_EVERROR, SPEC_SUPPORT, ERR_TR, "ERROR_1_STR", 0,
		     __FILE__, __LINE__,
		     "No to category name provided to UninheritCategory.");
  if (fromName == NULL || toName == NULL)
    return status;
  
  int from = LookupCategory(fromName);
  if (from < 0)
    tr_error_handler(ERR_EVERROR, SPEC_SUPPORT, ERR_TR, "ERROR_3_STR", 0,
		     __FILE__, __LINE__,
		     "There is no category named ", fromName, " in this spec sheet.");
  int to = LookupCategory(toName);
  if (to < 0)
    tr_error_handler(ERR_EVERROR, SPEC_SUPPORT, ERR_TR, "ERROR_3_STR", 0,
		     __FILE__, __LINE__,
		     "There is no category named ", toName, " in this spec sheet.");

  if (from >= 0  &&  to >= 0) {

    // Tell the category to uninherit
    status = Category[to]->UninheritFrom(Category[from].dref());

    // Tell the parameters to uninherit
    if (status)
      for (int ii = 0; ii < NumParameters; ii++)
	if (Parameter[ii].dref())
	  Parameter[ii]->DeleteCategoryInheritance(to);

    LTXC::UBI::Events::SendChangedEvent(this);
  }
  
  return status;
}

int EVO_Spec::GetCategoryInheritanceParent(int catNumber) const
{
  int parentNumber = -1;
  EVO_SpecCat *cat = Category[catNumber].dref();
  if (cat) {
    const EVO_SpecCat *catParent = cat->GetInheritanceParent();
    if (catParent)
      parentNumber = (int)catParent->GetNumber().GetValue();
  }
  
  return parentNumber;
}

int EVO_Spec::NumCategoryInhertedChildren(int catNumber) const
{
  int numChildren = 0;
  EVO_SpecCat *cat = Category[catNumber].dref();
  if (cat)
    numChildren = cat->GetNumInheritedChildren();
  return numChildren;
}

int EVO_Spec::GetCategoryInheritedChild(int catNumber, int childIndex) const
{
  int childNumber = -1;
  EVO_SpecCat *cat = Category[catNumber].dref();
  if (cat) {
    const EVO_SpecCat *catChild = cat->GetInheritedChild(childIndex);
    if (catChild)
      childNumber = (int) catChild->GetNumber().GetValue();
  }
  return childNumber;
}

EVO_Parameter* EVO_Spec::
GetParameter(int const which) const
{
    if ((which >= 0)
     && (which < NumParameters))
    {
        return Parameter[which].dref();
    }
    else
        return NULL;
}

EVO_Parameter* EVO_Spec::
AllocParameter(int const which)
{
    EVO_Parameter* rval = NULL; 
    if (which >= 0)
    {
        rval = Parameter[which].dref();
        if (rval == NULL)
        {
            rval             = new(BASE_SYMBOL_SHMINFO) EVO_Parameter(this);
            Parameter[which] = *rval;
	    for (int i = 0; i < NumMasks; i++)
	      Mask[i]->AddDefaultMask(rval,
				      (boolean)(Mask[i].dref() == ActiveMask.dref()));
        }
        NumParameters = Parameter.LargestDefined() + 1; 
    }
    return rval;
}


EVO_Parameter* EVO_Spec::
AllocParameterNamed(int const which, const char* the_name, bool anonymousOk)
{
    EVO_Parameter* rval = NULL; 
    if (which >= 0)
    {
        rval = Parameter[which].dref();
        if (rval == NULL)
        {
            rval = new(BASE_SYMBOL_SHMINFO) EVO_Parameter(the_name, this, anonymousOk);
            Parameter[which] = *rval;
	    for (int i = 0; i < NumMasks; i++)
	      Mask[i]->AddDefaultMask(rval,
				      (boolean)(Mask[i].dref() == ActiveMask.dref()));
        }
        NumParameters = Parameter.LargestDefined() + 1; 
    }
    return rval;
}


EVO_Parameter* EVO_Spec::
AllocParameter(int const which, const char* the_name )
{
   if( which < 0 ) return NULL;
   EVO_Parameter* rval = Parameter[which].dref();
   if( rval == NULL ) rval = ( EVO_Parameter* )TR_FindSymbol( the_name, EV_PARAM );
   if( rval == NULL ) rval = new(BASE_SYMBOL_SHMINFO)EVO_Parameter( the_name );
   if( rval == NULL ) return NULL;
   
   // Parent is not already set
   if( rval->GetParentSpec() == NULL ) rval->SetParentSpec( this );
   Parameter[which] = *rval;
   for (int i = 0; i < NumMasks; i++)
      Mask[i]->AddDefaultMask(rval,
                              (boolean)(Mask[i].dref() == ActiveMask.dref()));
   NumParameters = Parameter.LargestDefined() + 1; 
   return rval;
}

void EVO_Spec::
InsertParameter(int which)
{
    if (which >= 0)
    {
        Parameter.Skootch(which);
        NumParameters = Parameter.LargestDefined() + 1;

        LTXC::UBI::Events::SendChangedEvent(this);
    }
}

void EVO_Spec::
RemoveParameter(int which)
{
    if (which >= 0)
    {
        if (!Parameter[which].IsNull())
        {
            Parameter[which]->Destruct();
        }
        else
        {
            Parameter.Squeeze(which);
            NumParameters = Parameter.LargestDefined() + 1;
        }

        LTXC::UBI::Events::SendChangedEvent(this);
    }
}

int EVO_Spec::
FindParameterIndex(const EVO_Parameter* parameter) const
{
    for (int ii = 0; ii < NumParameters; ii++)
    {
        if (Parameter[ii].dref() == parameter)
            return ii;
    }
    return -1;
}

int EVO_Spec::
FindParameterIndex(const EVO_Parameter* parameter)
{
    for (int ii = 0; ii < NumParameters; ii++)
    {
        if (Parameter[ii].dref() == parameter)
            return ii;
    }
    return -1;
}

int EVO_Spec::
FindParameterIndex(const char* param_name) const
{
    int rval = -1; 
    if (param_name != NULL)
    {
        EVO_Parameter* param = (EVO_Parameter*)TR_FindSymbol(param_name,EV_PARAM);
        if (param != NULL)
            rval = FindParameterIndex(param); 
    }
    return rval;
}

void EVO_Spec::
DeleteParameterSlot(int which)
{
    if (which >= 0)
    {
        EVO_Parameter* param = Parameter[which].dref();
        if (param != NULL)
            param->DelAncestor(this);
        Parameter[which].SetNull(); 
        Parameter.Squeeze(which);
        NumParameters = Parameter.LargestDefined() + 1; 
    }
}

void EVO_Spec::
InitSpecExpressions()
{
    for (int id = 0; id < EV_DIM(SpecExprTags); id++)
    {
        SpecExpression spec_expr = SpecExprTags[id].SpecExprVal; 
        const char* tag          = SpecExprTags[id].Tag;
        Expr* i_expr             = new(BASE_SYMBOL_SHMINFO) Expr(*this,
								 GetSharedString(tag));
        
        i_expr->FixType(SpecExprTags[id].DefaultType);
        Expression[spec_expr] = *i_expr;
        i_expr->Jam(SpecExprTags[id].DefaultValue);
        i_expr->SetStatusFlag(SpecExprTags[id].DefaultStatus);
    }
}

int EVO_Spec::
GetExprTagId(EVO_Spec::SpecExpression const which_expr)
{
    for (int ii = 0; ii < EV_DIM(SpecExprTags); ii++)
    {
        if (SpecExprTags[ii].SpecExprVal == which_expr)
            return ii;
    }
    return -1;
}

int EVO_Spec::
GetExprTagId(const char* const tag)
{
    if (tag == NULL)
        return -1;

    for (int ii = 0; ii < EV_DIM(SpecExprTags); ii++)
    {
        if (strcmp(SpecExprTags[ii].Tag, tag) == 0)
            return ii;
    }
    return -1;
}

void EVO_Spec::
DebugDump__vtl(FILE *file,
               unsigned int indent,
         const char* selector) const
{
    BaseSymbol::DebugDump__vtl(file,indent,selector);
    if ((selector == NULL)
     || (strcmp(selector, "internals") == 0))
    {
        const char *globalVersionFlag = NULL;
	if (EV_CURTP) {
	  if (EV_CURTP->GetSpecSyntaxMode() ==
	      EV_TestProg::ALWAYS_USE_LATEST_SPEC_SYNTAX)
	    globalVersionFlag = "Latest Version";
	  else if (EV_CURTP->GetSpecSyntaxMode() ==
		   EV_TestProg::USE_SPEC_SYNTAX_LOADED_WITH)
	    globalVersionFlag = "Loaded Version";
	}
	fprintf(file, "%sSyntaxVersion = %d, Global Syntax Flag = %s\n",
		EV_NS(Indent(indent+1)), SyntaxVersion, EV_NS(globalVersionFlag));
        int num = Expression.LargestDefined() + 1;
        for (int ii = (int)START_SPEC_EXPRS;
             ii < (int)END_SPEC_EXPRS;
             ii++)
        {
            fprintf(file, "%s%s = %s\n",
                    EV_NS(Indent(indent+1)),
                    EV_NS(GetSpecExprTag((EVO_Spec::SpecExpression)ii)),
                    Expression[ii].IsNull() ? "[Expr = NULL]" : Expression[ii]->Id());
                        
        }
    }
        
    if ((selector == NULL)
     || (strcmp(selector, "categories") == 0))
    {
        for (int ii = 0; ii < NumCategories; ii++)
        {
            fprintf(file, "%sCategory[%d] = ",
                    EV_NS(Indent(indent + 1)),
                    ii);
            Category[ii]->DebugDump(file);
            fprintf(file, "\n");
        }
    }
        
    if ((selector == NULL)
     || (strcmp(selector, "parameters") == 0))
    {
        int num = Parameter.LargestDefined() + 1; 
        for (int ii = 0; ii < num; ii++)
        {
            fprintf(file, "%sParameter[%d]: %s\n",
                    EV_NS(Indent(indent+1)),
                    ii,
                    EV_NS(Parameter[ii]->GetFullName()));
            //Parameter[ii]->DebugDump(file, indent+2);
        }
    }

    if (selector == NULL || strcmp(selector, "masks") == 0)
      for (int ii = 0; ii < NumMasks; ii++)
	fprintf(file, "%sMask[%d]: %s\n", EV_NS(Indent(indent+1)),
		ii, EV_NS(Mask[ii]->GetFullName()));
    
    if (selector == NULL || strcmp(selector, "activemask") == 0)
      fprintf(file, "%sActiveMask: %s\n", EV_NS(Indent(indent+1)),
	      ActiveMask.dref() ? EV_NS(ActiveMask->GetFullName()) : "Not Set");
}

void EVO_Spec::
SetAncChange__vtl(BaseStatusObj* child,
            const EVO_Status&    status_flags,
                  EVO_StatusData*)
{
    if (status_flags.IsChangeBitSet (EVO_Status::DeletedSubObj) ==  TRUE)
    {
        if (child->GetType() == EV_PARAM)
        {
            const EVO_Parameter* parameter = (const EVO_Parameter*)child;
            DeleteParameterSlot(FindParameterIndex(parameter));
        }
    }

    if (status_flags.IsChangeBitSet(EVO_Status::RenameSubObj))
    {
        WN.Notify(EVO_SpecPtr(this), EV_RENAME);
    }
}

boolean EVO_Spec::HasMask(const EVO_Mask *mask) const
{
  for (int i = 0; i < NumMasks; i++)
    if (Mask[i].dref() == mask)
      return TRUE;
  return FALSE;
}

const EVO_Mask* EVO_Spec::GetMask(int index) const
{
  const EVO_Mask *mask = NULL;
  if (index < NumMasks)
    mask = Mask[index].dref();
  
  return mask;
}

void EVO_Spec::SetActiveMask(EVO_Mask *mask)
{
  EVO_Mask *curActMask = ActiveMask.dref();
  if (curActMask != mask) {
    if (curActMask)
      ActiveMask->RemoveActiveSpec(this);
    ActiveMask = *mask;
  }
}

const EVO_Mask *EVO_Spec::
GetActiveMask() const
{
  return ActiveMask.dref();
}

void EVO_Spec::AddDefaultMaskToParams(EVO_Mask *mask)
{
  // If the mask has a default, then use it to mask all the params
  // that aren't already masked.
  if (mask->HasDefaultMask())
    for (int ii = 0; ii < NumParameters; ii++) {
      EVO_Parameter* param = GetParameter(ii);
      if (param != NULL) {
	mask->AddDefaultMask(param, (boolean)(mask == ActiveMask.dref()));

	// Evaluate the params selected expr so the tool will update
	param->GetExpr(EVO_Parameter::SELECTED)->GetValue();
      }
    }
}

void EVO_Spec::AddMask(EVO_Mask *mask)
{
  if (mask == NULL)
    return;
  
  for (int i = 0; i < NumMasks; i++)
    if (Mask[i].dref() == mask)
      return;
  Mask[NumMasks++] = *mask;

  AddDefaultMaskToParams(mask);
  EV_CURTP->UpdateDerivedPrivacy();
}

void EVO_Spec::RemoveMask(EVO_Mask *mask)
{
  if (mask == NULL)
    return;
  
  int found = 0;
  int i = 0;
  for (i = 0; i < NumMasks  && !found; i++)
    if (Mask[i].dref() == mask) {
      found = 1;
      Mask[i].SetNull();
    }
  if (found) {
    Mask.Compress();
    NumMasks--;
  }

  // It could have just been the active mask or it could have been both
  if (mask == ActiveMask.dref())
    ActiveMask.SetNull();
  EV_CURTP->UpdateDerivedPrivacy();
}

int EVO_Spec::GetSyntaxVersion() const
{
  if (EV_CURTP  &&
      EV_CURTP->GetSpecSyntaxMode() == EV_TestProg::ALWAYS_USE_LATEST_SPEC_SYNTAX)
    return 2;
  else
    return SyntaxVersion;
}

boolean EVO_Spec::SetSyntaxVersion(int version)
{
  int status = FALSE;
  if (version == 1  ||  version == 2) {
    SyntaxVersion = version;
    status = TRUE;
  }
  return status;
}

// LTXun21613 - add this service for Ev_exec to call at program load time.
// This finds all the specs with only one mask and executes that mask.
void EVO_Spec::ExecuteUnambiguousMasks()
{
  // This is a little messy, but 99.9% of the time will save us from traversing
  // the symbol table twice, once to get num specs and once to fill the array.
  // Note that the cost is that in the .1% of the cases (hopefully not even that much)
  // when there are more specs that our fixed size array, we will iterate the symbol
  // table 3 times. Also, note that EV_GetObjectPtrList qsorts the list before
  // returning it (it is really meant for GUI land). This is an overhead we don't
  // need in this context. If this is a problem we will have to create a new API in
  // the SymbolTable to do something more efficient for us.
  const int expectedMaxSpecs = 4096;
  BaseSymbol *specs[expectedMaxSpecs];
  BaseSymbol **specArray = specs;
  int numSpecs = EV_GetObjectPtrList(specArray, expectedMaxSpecs, EV_SPEC);

  // If we maxed out our array then gonna have to do it the expensive way.
  BaseSymbol **allocatedSpecArray = NULL;
  if (numSpecs >= expectedMaxSpecs) {
    numSpecs = TR_GetNumOfNames(EV_SPEC);
    allocatedSpecArray = new BaseSymbol*[numSpecs];
    specArray = allocatedSpecArray;
    EV_GetObjectPtrList(allocatedSpecArray, numSpecs, EV_SPEC);
  }

  // If there is only 1 mask on the spec, then we will consider it unambiguous as to
  // the users intended values for the parameters and mask this for him at load time.
  for (int i = 0; i < numSpecs; i++) {
    EVO_Spec *spec = (EVO_Spec*)(specArray[i]);
    if (spec->NumberOfMasks() == 1)
      spec->Mask[0]->Execute();
  }

  if (allocatedSpecArray)
    delete [] allocatedSpecArray;
}

boolean EVO_Spec::IsCachedCatExprStatusSet(ExprStatusType flag)
{
    return boolean ((CachedCatExprStatus & flag) == flag);
}


