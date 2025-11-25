//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: EV_BasePeriodSpec.cxx
// Created: Feb 21, 2006
// Description:
//    This internal spec object is used to facilitate the complexity that arose
//    around managing the BasePeriod in Concurrent Test objects (EVO_CTest).
//    There is only one of these EV_BasePeriodSpec objects and it is contained in the
//    TestProg. A new one is always created for each enVision session, i.e. this spec
//    object is never saved in the eva file.
//

#include <TestProg.hxx>

static const char *DEFAULT_CAT_NAME = "EV_BPS_DEFCAT";
static const int DEFAULT_CAT_INDEX = 0;

EV_BasePeriodSpec::EV_BasePeriodSpec() : specPtr(), maskPtr()
{
}

void EV_BasePeriodSpec::Initialize()
{
  // if we have a spec, then we are already initialized
  if (!specPtr.IsNull()) return;
  
  // make the spec
  EVO_Spec *spec = new(BASE_SHMINFO) EVO_Spec();
  specPtr = spec;

  // make the mask, set its default and add it to the spec
  EVO_Mask *mask = new(BASE_SHMINFO) EVO_Mask();
  maskPtr = mask;
  mask->SetDefaultMask(EVO_Parameter::TYPICAL, spec);
  spec->AddMask(mask);
  spec->SetActiveMask(mask);

  // create the default category, name it and make it the active one
  // note I have to name the categories in order to be able to do inheritance
  spec->InsertCategory(DEFAULT_CAT_INDEX);
  spec->RenameCategory(DEFAULT_CAT_INDEX, DEFAULT_CAT_NAME);
  spec->SetActiveCategory(DEFAULT_CAT_INDEX);
}


EV_BasePeriodSpec::~EV_BasePeriodSpec()
{
  maskPtr.dref()->Destruct();
  specPtr.dref()->Destruct();
}


EVO_Spec* EV_BasePeriodSpec::GetSpec()
{
  if (EV_CURTP == NULL) return NULL;
  
  EV_BasePeriodSpec &bpSpec = EV_CURTP->GetBasePeriodSpec();
  bpSpec.Initialize();
  
  return bpSpec.specPtr.dref();
}


int EV_BasePeriodSpec::AddParam(const char *paramName, const char *expr)
{
  EVO_Spec *spec = GetSpec();
  if (spec == NULL  ||  expr == NULL) return -1;
  
  int index = spec->NumberOfParameters();
  EVO_Parameter *param = spec->AllocParameterNamed(index, paramName, true);
  if (param == NULL)
    index = -1;
  else {
    int pIndex = EVO_Parameter::ParamIndex(EVO_Parameter::TYPICAL, DEFAULT_CAT_INDEX);
    param->ChangeExpr(pIndex, expr);
    
    // During program load, when an expression is evaluated, the parent (param) is NOT notified
    // of that change. So the param does not have a TYPE associated with it. In order to set
    // the TYPE of param, we call SetChange() with status ChangedExprEquation.
    if (param->GetParameterType().GetType() == EXPR_NONE) {
	param->SetChange(EVO_Status::ChangedExprEquation);
    }
  }

  return index;
}


void EV_BasePeriodSpec::RemoveParam(int paramIndex)
{
  EVO_Spec *spec = GetSpec();
  if (spec == NULL) return;

  // RemoveParam will Destruct the parameter which will result in the spec squeezing
  // its parameter array - I don't want it to do that because that will change the
  // parameter indices for all the params after this one - so after the remove do an
  // insert to give us a blank row where this param was
  spec->RemoveParameter(paramIndex);
  spec->InsertParameter(paramIndex);
}


static void MakeCCTestCategoryName(const char *cctestName, EV_String &name)
{
  name.copy(cctestName);
  name.concat("_CAT");
}


int EV_BasePeriodSpec::AddCCTestCat(const char *cctestName)
{
  EVO_Spec *spec = GetSpec();
  if (spec == NULL  ||  cctestName == NULL) return -1;

  EV_String newName;
  MakeCCTestCategoryName(cctestName, newName);

  // if overlay it could have the same name category
  int catIndex = spec->LookupCategory(newName);
  if (catIndex >= 0) // found
    return catIndex;

  // make the new category, name it and inherit it from the default
  // note I have to name the categories in order to be able to do inheritance
  catIndex = spec->NumberOfCategories();
  spec->InsertCategory(catIndex);
  spec->RenameCategory(catIndex, newName, true);  
  spec->InheritCategory(DEFAULT_CAT_NAME, newName);

  return catIndex;
}


void EV_BasePeriodSpec::SetCCBasePeriod(int paramIndex, int catIndex, 
                                        const char *expr)
{
  EVO_Spec *spec = GetSpec();
  if (spec == NULL  ||  expr == NULL) return;

  EVO_Parameter *param = spec->GetParameter(paramIndex);
  if (param != NULL)
    param->ChangeExpr(EVO_Parameter::ParamIndex(EVO_Parameter::TYPICAL, catIndex), expr);
}


void EV_BasePeriodSpec::ClearCCBasePeriod(int paramIndex, int catIndex)
{
  EVO_Spec *spec = GetSpec();
  if (spec == NULL) return;

  EVO_Parameter *param = spec->GetParameter(paramIndex);
  if (param != NULL)
    // this takes care of reinheriting from our DEFAULT_CAT_INDEX
    param->DeleteExpr(EVO_Parameter::ParamIndex(EVO_Parameter::TYPICAL, catIndex));
}

void EV_BasePeriodSpec::ClearCCBasePeriod(int catIndex)
{
  EVO_Spec *spec = GetSpec();
  if (spec == NULL) return;

  int numParams = spec->NumberOfParameters();
  for (int i = 0; i < numParams; i++)
    ClearCCBasePeriod(i, catIndex);
}


void EV_BasePeriodSpec::SelectCat(int catIndex)
{
  EVO_Spec *spec = GetSpec();
  if (spec == NULL) return;
  
  spec->SetActiveCategory(catIndex);
}

void EV_BasePeriodSpec::SelectDefaultCat()
{
  EVO_Spec *spec = GetSpec();
  if (spec == NULL) return;
  
  spec->SetActiveCategory(DEFAULT_CAT_INDEX);
}


int EV_BasePeriodSpec::GetDefaultCatIndex()
{
  return DEFAULT_CAT_INDEX;
}


void EV_BasePeriodSpec::ChangeCatName(int catIndex, const char *cctestName)
{
  EVO_Spec *spec = GetSpec();
  if (spec == NULL  ||  cctestName == NULL) return;

  EV_String newName;
  MakeCCTestCategoryName(cctestName, newName);  // this is a static func above

  // I am not passing in the anonymousOk flag because I am assuming that in this case
  // name changes are user name changes and therefore will never be anonymous names
  spec->RenameCategory(catIndex, newName);  
}


void EV_BasePeriodSpec::DebugDump(FILE *file, unsigned int indent)
{
  EVO_Spec *spec = GetSpec();
  if (spec == NULL) return;
  
  spec->DebugDump(file, indent, NULL);
}

  
