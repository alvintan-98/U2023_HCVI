//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_ExprContext.cxx
// Created: Sep 14, 1995
// Description:
// History:
//    04-07-97  RST  Added AutoProfiler.
//

#include <EVO_ExprContext.hxx>
#include <Profiler/Region_Timer.hxx>

#include <TestProg.hxx>
#include <contextStack.hxx>


EVO_SpecPair::
EVO_SpecPair(EVO_ExprContext* parent, EVO_Spec* spec, const char* category)
  : BaseSharedObject(),
    Parent(*parent),
    SpecSheet(*spec),
    Category()
{
    spec->AddAncestor(parent);
    Category.FixType(EXPR_INTEGER);
    Category.Change(category);
}

EVO_SpecPair::
EVO_SpecPair(const EVO_SpecPair& other, EVO_ExprContext* parent)
  : BaseSharedObject(),
    Parent(*parent),
    SpecSheet(other.SpecSheet),
    Category(other.Category)
{
    if (!SpecSheet.IsNull())
        SpecSheet->AddAncestor(parent);
}

EVO_SpecPair::
~EVO_SpecPair()
{
    SpecSheet->DelAncestor(Parent.dref());
}

boolean EVO_SpecPair::
Execute()
{
   Region_Timer rt( "EVO_SpecPair::Execute", __FILE__, __LINE__, 0 );
    SpecSheet->SetActiveCategory(Category.GetIntValue(), Category.GetStatusFlag());
    return TRUE;
}


EVO_ExprContext::
EVO_ExprContext(const char* name)
  : BaseSymbol(EV_EXPR_CONTEXT, name),
    Category(BASE_SYMBOL_SHMINFO),
    Mask(BASE_SYMBOL_SHMINFO)
{
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
}

EVO_ExprContext::
EVO_ExprContext(const EVO_ExprContext& other)
  : BaseSymbol(other),
    Category(other.Category, this, BASE_SYMBOL_SHMINFO),
    Mask(other.Mask, BASE_SYMBOL_SHMINFO)
{
    int num = Mask.LargestDefined() + 1; 
    for (int ii = 0; ii < num; ii++)
    {
        Mask[ii]->AddAncestor(this);
    }
}

EVO_ExprContext::
~EVO_ExprContext()
{
    int numCats = GetNumCategories();
    for (int idx = 0; idx < numCats; ++idx)
        delete Category[idx].dref();

    int numMasks = GetNumMasks();
    for (int idx = 0; idx < numMasks; ++idx)
        Mask[idx]->DelAncestor(this);
}

void EVO_ExprContext::
SetCategory(EVO_Spec* spec, const char* category)
{
    int num = GetNumCategories();
    int ii = 0;
    for (ii = 0; ii < num; ii++)
    {
        if (Category[ii]->GetSpec() == spec)
        {
            if (category != NULL)
                Category[ii]->SetCategory(category);
            else
            {
                delete Category[ii].dref();
                Category[ii].SetNull(); 
                Category.Compress();
            }
            break;
        }
    }
    if (ii == num)
    {
        EVO_SpecPair* pair = new(BASE_SYMBOL_SHMINFO) EVO_SpecPair(this, spec,category);
        Category[num]      = *pair; 
    }
}

int EVO_ExprContext::
GetNumCategories() const
{
    return Category.LargestDefined() + 1;
}

void EVO_ExprContext::
AddMask(EVO_Mask* mask)
{
    if (mask != NULL)
    {
        int num = GetNumMasks();
        for (int ii = 0; ii < num; ii++)
        {
            if (Mask[ii].dref() == mask)
                return;
        }
        Mask[num] = *mask;
        mask->AddAncestor(this);
    }
}

void EVO_ExprContext::
DelMask(int which)
{
    if (which < GetNumMasks())
    {
        Mask[which]->DelAncestor(this);
        Mask[which].SetNull(); 
        Mask.Compress();
    }
}

int EVO_ExprContext::
GetNumMasks() const
{
    return Mask.LargestDefined() + 1;
}

void EVO_ExprContext::
DebugDump__vtl(FILE* file,
               unsigned int indent,
               const char*) const
{
    int num_cats = GetNumCategories();
    indent++;
    for (int cat = 0; cat < num_cats; cat++)
    {
        EVO_SpecPair* sc = Category[cat].dref();
        fprintf(file, "%s%s, %d\n",
                EV_NS(Indent(indent)),
                EV_NS(sc->GetSpec()->GetFullName()),
                sc->GetCategory());
    }
    
    int num_masks = GetNumMasks();
    for (int mask = 0; mask < num_masks; mask++)
    {
        fprintf(file, 
                "%sMask %s\n",
                EV_NS(Indent(indent)),
                EV_NS(Mask[mask]->GetFullName()));
    }
}

boolean EVO_ExprContext::
Execute__vtl()
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

   Region_Timer rt( "EVO_ExprContext::Execute__vtl", __FILE__, __LINE__, this );
    int num = GetNumCategories(); 
    int ii = 0;
    for (ii = 0; ii < num; ii++)
        Category[ii]->Execute();
    num = GetNumMasks();
    for (ii = 0; ii < num; ii++)
        Mask[ii]->Execute();
    return TRUE;
}

//------------------------------------------------------------------------------
// PURPOSE: If the_obj is being removed/overlay, need to modifythe member data
void EVO_ExprContext::SetAncChange__vtl( BaseStatusObj*    the_obj,
                                         const EVO_Status& the_status,
                                         EVO_StatusData*   the_data  )
{
   if(( the_status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
      ( the_status.IsChangeBitSet( EVO_Status::ChangedSubObj )))
   {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = ( const BaseSymbol* )the_obj;
      const BaseSymbol* newobj = NULL;
      if( the_data && ( the_data->GetType() == EVO_StatusData::SubObjChange ))
      {
         EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )the_data;
         oldobj = data->GetOldSymbol();
         newobj = data->GetNewSymbol();
      }

      boolean found = FALSE;
      ev_type atype = ( oldobj ? oldobj->GetType() : EV_NOTHING );
      if( atype == EV_NULL_SYMBOL )
         atype = (( EVO_NullSymbol* )oldobj )->GetOldType();

      if (!newobj) { // deleted
         int numCats = GetNumCategories();
         for (int idx = 0; idx < numCats; ++idx) {
            EVO_SpecPair *pair = Category[idx].dref();
            if (pair && pair->GetSpec() == oldobj) {
               delete Category[idx].dref();
               Category[idx].SetNull(); 
               Category.Compress();
               found = true;
            }
         }
      }

      if( !found && ( atype == EV_MASK ))
      {
         int num = GetNumMasks();
         for( int ii = 0; !found && ( ii < num ); ii++ )
            if( Mask[ii].dref() == oldobj )
            {
               DelMask( ii );
               if( newobj ) AddMask(( EVO_Mask* )newobj );
               found = TRUE;
            }
      }
   } // if overlay or remove
} // EVO_ExprContext::SetAncChange__vtl */

