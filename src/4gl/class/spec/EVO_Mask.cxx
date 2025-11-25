//
//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_Mask.cxx
// Created: Apr 17, 1995
// Description:
// History:
//    04-07-97  RST  Added AutoProfiler.
//

#include <TestProg.hxx>

#include <Profiler/Region_Timer.hxx>
#include <contextStack.hxx>

// DevelopmentTool (for SendChangedEvent)
#include "EventsAPI.h"
////////////////////////////////////////////////////////////////////////////
//
//        class EVO_ParameterMask
//
////////////////////////////////////////////////////////////////////////////

EVO_ParameterMask::
EVO_ParameterMask(BaseSymbol *parent, BaseSymbol* parameter)
   : BaseSharedObject(),
     Parent(*parent),
     ParameterPtr(*parameter),
     Mask(0)
{
   ParameterPtr->AddAncestor(parent);
}

EVO_ParameterMask::
EVO_ParameterMask(const EVO_ParameterMask& other, BaseSymbolPtr parent)
   : BaseSharedObject(),
     Parent((EVO_Mask*)parent.dref()),
     ParameterPtr(other.ParameterPtr),
     Mask(other.Mask)
{
   ParameterPtr->AddAncestor(parent.dref());
}

EVO_ParameterMask::
~EVO_ParameterMask()
{
   ParameterPtr->DelAncestor(Parent.dref());
   if (Mask == EVO_Parameter::MEASURED) {
     EVO_Parameter *param = GetParam();
     if (param != NULL) param->DecNumMasksWithMeas();
   }
}

void EVO_ParameterMask::
ChangeMask(int mask)
{
   EVO_Parameter *param = GetParam();
   if (param != NULL && Mask == EVO_Parameter::MEASURED)
      param->DecNumMasksWithMeas();
    
   Mask = mask;
   if (param != NULL && Mask == EVO_Parameter::MEASURED)
      param->IncNumMasksWithMeas();
}

void EVO_ParameterMask::
Execute()
{
/*
	6-28-04 Mark Deome. This entry swamps the other entries. This call is made too often
			    so I removed it. Please do not put it back in because it is making
			    it too difficult to see what is really going on.
	   Region_Timer rt( "EVO_ParameterMask::Execute", __FILE__, __LINE__, 0 );
*/
    EVO_Parameter *param = GetParam();
    if (param != NULL) param->SetMask(Mask);
}

EVO_Parameter *EVO_ParameterMask::
GetParam()
{
  EVO_Parameter *param = NULL;

  // if we are in the middle of an overlay or somehow the overlay did not complete
  // then this can be pointing to a EVO_NullSymbol -- so just make sure it is 
  // a parameter and if not return null
  BaseSymbol *baseSymbol = ParameterPtr.dref();
  if (baseSymbol != NULL  &&  baseSymbol->GetType() == EV_PARAM)
    param = (EVO_Parameter *)baseSymbol;
    
  return param;
}


EVO_NullSymbol* EVO_ParameterMask::GetNullSymbol()
{
  EVO_NullSymbol *nullSym = NULL;
  BaseSymbol *baseSymbol = ParameterPtr.dref();
  if (baseSymbol != NULL  &&  baseSymbol->GetType() == EV_NULL_SYMBOL)
    nullSym = (EVO_NullSymbol *)baseSymbol;

  return nullSym;
}


void EVO_ParameterMask::ReplaceParamWithNullSymbol(EVO_NullSymbol *nullSym)
{
  ParameterPtr = nullSym;
}


void EVO_ParameterMask::ReplaceNullSymbolWithParam(EVO_Parameter *param)
{
  ParameterPtr = param;
}



////////////////////////////////////////////////////////////////////////////
//
//        class EVO_SpecReference
//
////////////////////////////////////////////////////////////////////////////
EVO_SpecReference::EVO_SpecReference(EVO_Spec *s)
  : spec(), count(0), activeMaskOnly(FALSE)
{
  spec = s;
}

EVO_SpecReference::EVO_SpecReference(const EVO_SpecReference &specRef)
  : spec(specRef.spec), count(specRef.count), activeMaskOnly(specRef.activeMaskOnly)
{
}

EVO_Spec* EVO_SpecReference::GetSpec()
{
  return spec.dref(); 
}



////////////////////////////////////////////////////////////////////////////
//
//        class EVO_Mask
//
////////////////////////////////////////////////////////////////////////////

EVO_Mask::
EVO_Mask(const char *name)
   : BaseSymbol(name, EV_MASK),
     DefaultMask(EVO_Parameter::NO_PARAM_EXPR),
     ParameterMask(BASE_SYMBOL_SHMINFO,16,8),
     NumParamMasks(0),
     Spec(BASE_SYMBOL_SHMINFO),
     MaskID(EV_CURTP -> AllocateMaskId(*this)),
     NumSpecs(0)
{
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();
    EV_CURTP->UpdateDerivedPrivacy();
}

EVO_Mask::
EVO_Mask()
   : BaseSymbol(EV_MASK),
     DefaultMask(EVO_Parameter::NO_PARAM_EXPR),
     ParameterMask(BASE_SYMBOL_SHMINFO,16,8),
     NumParamMasks(0),
     Spec(BASE_SYMBOL_SHMINFO),
     MaskID(EV_CURTP -> AllocateMaskId(*this)),
     NumSpecs(0)
{
}

EVO_Mask::
EVO_Mask(const EVO_Mask& other)
   : BaseSymbol(other),
     DefaultMask(other.DefaultMask),
     ParameterMask(other.ParameterMask, this, BASE_SYMBOL_SHMINFO),
     NumParamMasks(other.NumParamMasks),
     Spec(BASE_SYMBOL_SHMINFO),
     MaskID(EV_CURTP -> AllocateMaskId(*this)),
     NumSpecs(0)
{
  for (int i = 0; i < other.NumSpecs; i++) {
    Spec[i] = new(BASE_SYMBOL_SHMINFO) EVO_SpecReference(*other.Spec[i].dref());
    NumSpecs = i + 1;
    if (Spec[i]->IsActiveMaskOnly())
      Spec[i]->GetSpec()->SetActiveMask(this);
    else
      Spec[i]->GetSpec()->AddMask(this);
  }
}

EVO_Mask::
~EVO_Mask()
{
   int ii = 0;
   for (ii = 0; ii < NumParamMasks; ii++)
   {
      delete ParameterMask[ii].dref();
      ParameterMask[ii].SetNull(); 
   }
   
   // disable updating privacy settings for RemoveMask
   // we don't want to keep calling EV_CURTP->UpdateDerivedPrivacy() that exists in RemoveMask
   EV_CURTP->DisableDerivedPrivacyUpdate();

   // clean up the spec list
   for (ii = 0; ii < NumSpecs; ii++) {
     Spec[ii]->GetSpec()->RemoveMask(this);
     delete Spec[ii].dref();
     Spec[ii].SetNull();
   }

   // re-enable privacy updating
   EV_CURTP->EnableDerivedPrivacyUpdate();
   NumSpecs = 0; // since specs are no longer referenced, set NumSpecs to 0

   EV_CURTP -> DeallocateMaskId(MaskID);
   EV_CURTP->UpdateDerivedPrivacy();
}

void EVO_Mask::SetDefaultMask(int def, EVO_Spec *spec)
{
    if (DefaultMask != def  &&
      EVO_Parameter::IsValidMask((EVO_Parameter::ParamExpression)def)) {
    DefaultMask = def;

    // Add the spec reference but don't increment the count
    if (spec) AddSpecReference(spec, FALSE);

    // Tell all the specs that use this mask that the default has been set
    for (int i = 0; i < NumSpecs; i++)
      if (!Spec[i]->IsActiveMaskOnly())
	Spec[i]->GetSpec()->AddDefaultMaskToParams(this);
  }
}

int EVO_Mask::GetMaskID() const
{
    return MaskID;
}

void EVO_Mask::ClearDefaultMask()
{
  DefaultMask = EVO_Parameter::NO_PARAM_EXPR;
  RemoveNonReferencedSpecs();
}

boolean EVO_Mask::HasDefaultMask() const
{
  return (DefaultMask != EVO_Parameter::NO_PARAM_EXPR);
}

void EVO_Mask::
ChangeMask(EVO_Parameter* const Parameter, int const mask, boolean execute)
{
   if (Parameter == NULL)
     return;
  
   EVO_ParameterMask* pmask = FindPMask(Parameter);
   if (pmask == NULL)
   {
     pmask = InsertPMask(Parameter);
     AddSpecReference(Parameter->GetParentSpec());
   }
   pmask->ChangeMask(mask);

   if (execute) {
     pmask->Execute();
     SetChange(EVO_Status(EVO_Status::ChangedExpr));
   }

   LTXC::UBI::Events::SendChangedEvent(Parameter->GetParentSpec());
}


void EVO_Mask::AddDefaultMask(EVO_Parameter* Parameter, boolean execute)
{
  if (Parameter  &&  HasDefaultMask()  &&  FindPMask(Parameter) == NULL)
    ChangeMask(Parameter, DefaultMask, execute);
}


void EVO_Mask::
DeleteMask(EVO_Parameter* const param)
{
   int which = FindPMaskIndex(param);
   if (which >= 0)
   {
     // The rule is that masks with defaults never have unmasked params
     // to achieve that the user must clear the default from the entire mask.
     // So if this mask has a default, then revert the param to the default.
     if (HasDefaultMask())
       ChangeMask(param, DefaultMask);
     else {
      DeletePMask(which);
      param->SetMask(EVO_Parameter::NO_PARAM_EXPR);
      SetChange(EVO_Status(EVO_Status::ChangedExpr));
     }
   }
}

void EVO_Mask::
Setup(EVO_Spec *currentSpec)
{
   // This is a runtime performance improvement done in SPR137672
   // If we are in utlrt and if this mask is already the active mask in all of its
   // specs, then there is no need to execute the EVO_ParameterMasks.
   // To reduce risk we only do this check in utlrt.
  extern int ev_i_am_utlrt;
   bool needsExec = false;
   if (!ev_i_am_utlrt)
     needsExec = true;

   // see if there is any spec for which this mask is not already the active one
   for (int i = 0; i < NumSpecs  &&  !needsExec; i++) {
      const EVO_Mask *mask = Spec[i]->GetSpec()->GetActiveMask();
      if (mask != this) {
        needsExec = true;
      }
   }
   
   if (needsExec) {
     for (int ii = 0; ii < NumParamMasks; ii++)
     {
       EVO_ParameterMask* pm = ParameterMask[ii].dref();
       if( pm != NULL ) pm -> Execute();
     }

     // The spec uses its active mask when it is adding the default mask for its params
     // to decide whether or not to execute that mask (we consider mask execution as
     // equivalent to activating it). So tell all of our specs that this is now their
     // active mask. 
     for (int i = 0; i < NumSpecs; i++)
       Spec[i]->GetSpec()->SetActiveMask(this);
   }

   // The currentSpec arg is passed when this function is called from
   // the tool. This is needed so that the case where this is a new empty mask with 
   // no default is handled properly -- in that case the spec displayed in the tool
   // won't know about this mask yet. If we didn't do this and the spec has other
   // masks that do have a default, then new params added would get displayed with
   // the most recent default.
   if (currentSpec) {
     currentSpec->SetActiveMask(this);
     AddSpecReference(currentSpec, FALSE, TRUE); // don't increment, is activeMaskOnly
     LTXC::UBI::Events::SendChangedEvent(currentSpec);
   }
}

int EVO_Mask::
FindPMaskIndex(const EVO_Parameter* const param)
{
   for (int ii = 0; ii < NumParamMasks; ii++)
   {
      EVO_ParameterMask* pmask = ParameterMask[ii].dref();
      if ((pmask != NULL) && (pmask->GetParam() == param))
         return ii;
   }
   return -1;
}

EVO_ParameterMask* EVO_Mask::
FindPMask(const EVO_Parameter* const param)
{
   for (int ii = 0; ii < NumParamMasks; ii++)
   {
      EVO_ParameterMask* pmask = ParameterMask[ii].dref();
      if ((pmask != NULL ) && (pmask->GetParam() == param))
         return pmask;
   }
   return NULL;
}

EVO_ParameterMask* EVO_Mask::
InsertPMask(EVO_Parameter* const param)
{
   //int mark_spot = NumParamMasks;
   EVO_ParameterMask* rval = NULL;
   for (int ii = 0; ii < NumParamMasks; ii++)
   {
      EVO_ParameterMask* pmask = ParameterMask[ii].dref();
      if (pmask != NULL ) 
      {
	      if(pmask->GetParam() == param) rval = pmask;
      }
      //else mark_spot = ii;
   }
   if (rval == NULL)
   {
      rval = new(BASE_SYMBOL_SHMINFO) EVO_ParameterMask(this, param); 
      ParameterMask[NumParamMasks] = *rval;
      NumParamMasks++; // = ParameterMask.LargestDefined() + 1; 
   }
   return rval;
}

void EVO_Mask::
DeletePMask(int const which)
{
   if (which >= 0)
   {
      EVO_Parameter *param = ParameterMask[which]->GetParam();
      if (param) 
	DecrementSpecReference(param->GetParentSpec());
      delete ParameterMask[which].dref();
      ParameterMask[which].SetNull(); 

      ParameterMask.Squeeze(which);  // FIX #2 val_SUSTAINING_79030 
      NumParamMasks--;
   }
}

void EVO_Mask::AddSpecReference(EVO_Spec *spec, boolean incrementReference,
				boolean activeMaskOnly)
{
  //
  // We could be adding a spec reference for one of several cases:
  // 1. We are adding a new param whose parent is the given spec - in that case
  //    we should also be told to increment the ref count
  // 2. The given spec was passed in the call to SetMaskDefault - in that case
  //    we should not be told to increment the ref count
  // 3. The given spec was passed in the call to Setup - in that case the 
  //    active MaskOnly flag will be set and the incrementReference flag will not.
  //    Note also that if we find the spec in the list, and the activeMaskOnly
  //    flag is not set, then we clear that flag in the spec ref we found. We only
  //    want the specRef's flag set if it's spec is only in the list because this
  //    mask was it's active mask. Once the default mask is set or a param from the
  //    spec is masked, then that flag should be cleared.
  // 
  EVO_SpecReference *specRef = NULL;
  for (int i = 0; i < NumSpecs  &&  specRef == NULL; i++)
    if (Spec[i]->GetSpec() == spec)
      specRef = Spec[i].dref();

  if (specRef == NULL) {
    specRef = new(BASE_SYMBOL_SHMINFO) EVO_SpecReference(spec);
    Spec[NumSpecs++] = specRef;
    if (activeMaskOnly)
      specRef->SetActiveMaskOnly();
    else
      spec->AddMask(this);
  }
  else if (specRef->IsActiveMaskOnly() && !activeMaskOnly) {
    specRef->ClearActiveMaskOnly();
    spec->AddMask(this);
  }
  
  if (specRef && incrementReference)
    specRef->increment();
}

void EVO_Mask::DecrementSpecReference(EVO_Spec *spec)
{
  for (int i = 0; i < NumSpecs; i++)
    if (Spec[i]->GetSpec() == spec) {
      if (Spec[i]->decrement() <= 0  &&  !HasDefaultMask())
	RemoveNonReferencedSpecs();
      break;
    }
}

boolean EVO_Mask::MasksParamsInSpec(const EVO_Spec *spec) const
{
  for (int i = 0; i < NumSpecs; i++)
    if (Spec[i]->GetSpec() == spec)
      return TRUE;
  return FALSE;
}

int EVO_Mask::NumberOfSpecs() const
{
  return NumSpecs;
}

const EVO_Spec* EVO_Mask::GetSpec(int index) const
{
  const EVO_Spec *spec = NULL;

  if (index < NumSpecs)
    spec = Spec[index]->GetSpec();
  
  return spec;
}

void EVO_Mask::RemoveSpec(EVO_Spec *spec, boolean activeOnly)
{
  int found = 0;
  for (int i = 0; i < NumSpecs  && !found; i++)
    if (Spec[i]->GetSpec() == spec) {
      if (!activeOnly || Spec[i]->IsActiveMaskOnly()) {
	RemoveSpecReference(i);
	found = 1;
      }
    }
  if (found) {
    Spec.Compress();
    NumSpecs--;
  }
}

void EVO_Mask::RemoveActiveSpec(EVO_Spec *spec)
{
  RemoveSpec(spec, TRUE);
}

void EVO_Mask::RemoveNonReferencedSpecs()
{
  int numRemoved = 0;
  for (int i = 0; i < NumSpecs; i++)
    if (Spec[i]->GetCount() <= 0  &&  !Spec[i]->IsActiveMaskOnly()) {
      Spec[i]->GetSpec()->RemoveMask(this);
      RemoveSpecReference(i);
      numRemoved++;
    }
  NumSpecs -= numRemoved;
  Spec.Compress();
}

// This is a helper function for RemoveSpec and RemoveNonReferencedSpecs
void EVO_Mask::RemoveSpecReference(int index)
{
  EVO_SpecReference *specRef = Spec[index].dref();
  Spec[index].SetNull();
  delete specRef;
}


boolean EVO_Mask::
Execute__vtl(void)
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

   Region_Timer rt( "EVO_Mask::Execute__vtl", __FILE__, __LINE__, this );
   Setup();
   return TRUE;
}
void EVO_Mask::
DebugDump__vtl(FILE* file,
               unsigned int indent,
               const char*) const
{
   fprintf(file, "%sMask Default = %d\n", EV_NS(Indent(indent)), DefaultMask);
  
   int ii = 0;
   EVO_ParameterMask *pmsk = NULL;
   for (ii = 0; ii < NumParamMasks; ii++)
   {
      pmsk = GetParameterMask(ii);
      EVO_Parameter *param = pmsk->GetParam();
      fprintf(file, "%sMask[%d] = %s, %d\n",
              EV_NS(Indent(indent)),
              ii,
              (param ? param->GetFullName() : "No Param"),
              pmsk ? pmsk->GetMask() : -1 );
   }
   for (ii = 0; ii < NumSpecs; ii++)
     fprintf(file, "%sSpecReference[%d] = %s, %d params masked%s\n",
	     EV_NS(Indent(indent)), ii,
	     EV_NS(Spec[ii]->GetSpec()->GetFullName()),
	     Spec[ii]->GetCount(),
	     Spec[ii]->IsActiveMaskOnly() ? ", active mask only" : "");
}


static bool IsaParameter(const BaseStatusObj *obj)
{
  ev_type objtype = ( obj ? obj->GetType() : EV_NOTHING );
  if (objtype == EV_PARAM)
    return true;

  return false;
}

static bool IsaNullSymbol(const BaseStatusObj *obj)
{
  ev_type objtype = ( obj ? obj->GetType() : EV_NOTHING );
  if (objtype == EV_NULL_SYMBOL)
    return true;

  return false;
}

void EVO_Mask::
SetAncChange__vtl(BaseStatusObj* child,
                  const EVO_Status&    status_flags,
                  EVO_StatusData *statData)
{
  
  if ((status_flags.IsChangeBitSet(EVO_Status::DeletedSubObj) ||
       status_flags.IsChangeBitSet(EVO_Status::ChangedSubObj))  &&
      statData  &&  statData->GetType() == EVO_StatusData::SubObjChange) {
    // This is the overlay case
    EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )statData;
    const BaseSymbol* oldobj = data->GetOldSymbol();
    const BaseSymbol* newobj = data->GetNewSymbol();
    if (IsaParameter(oldobj)  &&  IsaNullSymbol(newobj)) {
      // First we get called to replace the parameter being overlayed with its
      // EVO_NullSymbol placeholder
      EVO_Parameter *param = (EVO_Parameter*)oldobj;
      EVO_ParameterMask *paramMask =  FindPMask(param);
      if (paramMask != NULL) {
        paramMask->ReplaceParamWithNullSymbol((EVO_NullSymbol *)newobj);
        DecrementSpecReference(param->GetParentSpec());
      }
    }
    else if (IsaNullSymbol(oldobj)  &&  IsaParameter(newobj)) {
      // Then we get called to replace the EVO_NullSymbol with the new parameter
      EVO_Parameter *param = (EVO_Parameter*)newobj;
      EVO_ParameterMask *paramMask =  NULL;
      for (int ii = 0; ii < NumParamMasks  &&  paramMask == NULL; ii++) {
        EVO_ParameterMask* pmask = ParameterMask[ii].dref();
        if (pmask != NULL  && pmask->GetNullSymbol() == oldobj)
          paramMask = pmask;
      }
      if (paramMask) {
        paramMask->ReplaceNullSymbolWithParam(param);
        AddSpecReference(param->GetParentSpec());
      }
    }
  }
  else if (status_flags.IsChangeBitSet (EVO_Status::DeletedSubObj)  &&
           IsaParameter(child)) {
    // this is the simple delete case called from the BaseSymbol::Destruct function
    DeletePMask(FindPMaskIndex((EVO_Parameter*)child));
  }
}

EVO_ParameterMask *EVO_Mask::
GetParameterMask(int which)
{
    if (which < NumParamMasks)
	return ParameterMask[which].dref();
    else
	return NULL;
}

EVO_ParameterMask *EVO_Mask::
GetParameterMask(int which) const
{
    if (which < NumParamMasks)
	return ParameterMask[which].dref();
    else
	return NULL;
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
