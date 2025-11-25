////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
// #include "aio.tab.h"
// #include "aio_shmoo.hxx"
// #include "CodedString.hxx"

#include "UNO_Shmoo.h"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/Shmoo.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetShmoo function (which takes a Shmoo BaseSymbol object as input and
// outputs a ProgramData::Shmoo object) with the central dispatcher.
std::shared_ptr<ProgramData::Shmoo> GetShmoo(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerShmoo(EV_SHMOO, GetShmoo);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::Shmoo& programDataObject)
{
    if (object->GetType() != EV_SHMOO)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    if (object->IsLoaded())
        return;

    UNO_Shmoo* shmoo = static_cast<UNO_Shmoo*>(object);
    shmoo->SetLoaded();
    LoadBaseSymbol(programDataObject, shmoo);

    if (programDataObject.title)
        shmoo->SetTitle(programDataObject.title->c_str());

    // for now, testgroup mode can only be enabled from the Object Access
    // Put this back when we have a way to edit it from the tools
    // if (programDataObject.testGroupEnable)
    //     shmoo->SetTestGroupEnable(*programDataObject.testGroupEnable);
    if (programDataObject.byPin)
        shmoo->SetByPin(*programDataObject.byPin);

    // if (programDataObject.testGroup)
    // {
    //     BaseSymbol* sym = ObjectProcessor::GetReferencedObject(*programDataObject.testGroup);
    //     if (sym && (sym->GetType() == EV_TESTGROUP || sym->GetType() == EV_CTESTGROUP))
    //     {
    //         EVO_SharedFlowNode* testGrp = static_cast<EVO_SharedFlowNode*>(sym);
    //         if (programDataObject.block)
    //         {
    //             if (UNO_Shmoo::ValidBlockName(*testGrp, programDataObject.block->c_str()))
    //                 shmoo->SetTestGroup(testGrp, programDataObject.block->c_str());
    //         }
    //         else
    //             shmoo->SetTestGroup(testGrp);
    //     }
    // }

    if (programDataObject.algorithm)
        shmoo->SetAlgorithm(programDataObject.algorithm->c_str());

    if (programDataObject.formatter)
        shmoo->SetFormatter(programDataObject.formatter->c_str());

    for (auto& axis : programDataObject.axes)
    {
        if (!axis)
            continue;

        BaseSymbol* sym = ObjectProcessor::GetReferencedObject(*axis);
        if (sym && sym->GetType() == EV_AXIS)
            shmoo->SetAxis(shmoo->GetNumAxes(), static_cast<EVO_Axis*>(sym));
        else
            ObjectProcessorError("Undefined Axis %s in Shmoo %s", axis->name->c_str(), programDataObject.name->c_str());
    }
}

namespace {
    bool emptyStr(const char* str) { return (!str || !*str); }
}

std::shared_ptr<ProgramData::Shmoo> GetShmoo(const BaseSymbol* object)
{
    tr_check_shm_sem_c                  CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::Shmoo> rval = std::shared_ptr<ProgramData::Shmoo>(new ProgramData::Shmoo());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_SHMOO)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const UNO_Shmoo* shmoo = static_cast<const UNO_Shmoo*>(object);

    const char* title = shmoo->GetTitle();
    if (!emptyStr(title))
        rval->title = title;

    int numAxes = shmoo->GetNumAxes();
    for (int idx = 0; idx < numAxes; ++idx)
    {
        const EVO_Axis* axis = shmoo->GetAxis(idx);
        if (axis)
        {
            ProgramData::ObjectReference ref = GetReferenceToBaseSymbol(axis);
            rval->axes.emplace_back(static_cast<ProgramData::Axis_Reference*>(&ref));
        }
    }
    // for not, TestGroup mode can only be accessed by ObjectAccess
    // Put this back when we have a way to edit it from the tools
    rval->testGroupEnable = false;//shmoo->GetTestGroupEnable();
    rval->byPin           = shmoo->GetByPin();

    // std::string testGrp = shmoo->GetTestGroupName();
    // if (!testGrp.empty())
    //     rval->testGroup->name = testGrp;

    const char* algorithm = shmoo->GetAlgorithm();
    if (!emptyStr(algorithm))
        rval->algorithm = algorithm;

    const char* formatter = shmoo->GetFormatter();
    if (!emptyStr(formatter))
        rval->formatter = formatter;

    return rval;
}

//------------------------------------------------------------------------------
#ifdef LEGACY_ASCII
boolean UNA_Shmoo::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (GetShmAddr())
        return TRUE; // Already loaded

    UNO_Shmoo* shmoo = 0;
    if (GetName())
    {
        UNO_Shmoo* obj = (UNO_Shmoo*)TR_FindSymbol(GetName(), GetObjType());
        if (!obj)
            return FALSE;

    boolean request = FALSE;
    boolean overlay = FALSE;
        InternalObjectValue* iov     = ObjectProcess::RequestOverlay(obj, request, overlay);

    // if requested and then confirmed by user to do overlay
        if (request && overlay)
        {
      obj->Destruct(TRUE);
            obj = new (BASE_SHMINFO) UNO_Shmoo(GetName());
            if (iov)
                iov->set_internal_value(obj);
        }

        if (iov)
            delete iov;
    obj->ResetOverlay();
        if (obj->IsLoaded())
            return TRUE;
    obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
    shmoo = obj;
  }
  else
        shmoo = new (BASE_SHMINFO) UNO_Shmoo();

  EV_ASSERT2(shmoo, "Unable to create %s, %s",
             EV_NS(ev_GetAsciiTypeStr(GetObjType())), EV_NS(GetName()));
  SetShmAddr(shmoo);

  CodedString buf;
  if (GetComment())
    shmoo->PutComment(buf.GetDecodeString(GetComment()));

  if (GetFlavorFilter())
    shmoo->PutFlavorFilter(GetFlavorFilter());

  shmoo -> SetUserPrivacy(GetPrivacy());
  // load Shmoo specific parameters

  if (_title)
    shmoo->SetTitle(buf.GetDecodeString(_title));

  shmoo->SetTestGroupEnable(_testGrpEnable);
  shmoo->SetByPin(_bypin);

    if (_testGrp.IsValid())
    {
    _testGrp.SetOperationFlag();
        BaseSymbol* sym = _testGrp.GetObjAndLoad();
        if (sym && (sym->GetType() == EV_TESTGROUP || sym->GetType() == EV_CTESTGROUP))
        {
            EVO_SharedFlowNode* testGrp = static_cast<EVO_SharedFlowNode*>(sym);
            if (_block)
            {
        if (UNO_Shmoo::ValidBlockName(*testGrp, _block))
          shmoo->SetTestGroup(testGrp, _block);
      }
      else
        shmoo->SetTestGroup(testGrp);
    }
  }

  if (_algorithm)
    shmoo->SetAlgorithm(_algorithm);

  if (_formatter)
    shmoo->SetFormatter(_formatter);

  int numAxes = _axes.get_last() + 1;
    for (int idx = 0; idx < numAxes; ++idx)
    {
        EVA_ObjectRef* objref = _axes[idx];
    objref->SetOperationFlag();
        BaseSymbol* sym = objref->GetObjAndLoad();
    if (sym && sym->GetType() == EV_AXIS)
            shmoo->SetAxis(shmoo->GetNumAxes(), (EVO_Axis*)sym);
    else
      EV_AIO_ERR_2("Undefined Axis %s in Shmoo %s", objref->GetObjName(), GetName());
  }


  return TRUE;
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNO_Shmoo
////////////////////////////////////////////////////////////////////////////////


//------------------------------------------------------------------------------
void UNO_Shmoo::Save__vtl(FILE* file, int indent)
{

  if (!file || Status_NeedSave() == FALSE)
    return;

    const char* indentStr = EV_NS(Indent(indent + 1));
  EVResource KeyWord(EV_KEYWORD);

  fprintf(file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS(GetName()));

  CodedString buf;
    const char* comment = BaseSymbol::GetComment();
  if (comment && comment[0])
    fprintf(file, "%s%s = \"%s\";\n", indentStr,
            EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));

  if (GetFlavorFilter())
    fprintf(file, "%s%s = \"%s\";\n", indentStr,
            EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));

  if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
    fprintf (file, "%s%s = %s;\n", indentStr, EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

  // Shmoo specifi parameters

    const char* title = GetTitle();
  if (!emptyStr(title))
    fprintf(file, "%s%s = \"%s\";\n", indentStr, EV_NS(MAKE_KEYWORD(EVA_TITLE)),
            EV_NS(buf.GetEncodeString(title)));

  int numAxes = GetNumAxes();
    for (int idx = 0; idx < numAxes; ++idx)
    {
        const EVO_Axis* axis = GetAxis(idx);
    if (axis)
      fprintf(file, "%s%s = %s;\n", indentStr,
              EV_NS(ev_GetAsciiTypeStr(EV_AXIS)), EV_NS(axis->GetName()));
  }

  // test space
  fprintf(file, "%s%s {\n", indentStr, EV_NS(MAKE_KEYWORD(EVA_TEST_SPACE)));

    const char* indentStr2 = EV_NS(Indent(indent + 2));
  int enable = (_testGrpEnable ? EVA_True : EVA_False);
  fprintf(file, "%s%s = %s;\n", indentStr2,
          EV_NS(MAKE_KEYWORD(UNA_TESTGROUP_ENABLE)), EV_NS(MAKE_KEYWORD(enable)));

  std::string testGrp = GetTestGroupName();
  if (!testGrp.empty())
    fprintf(file, "%s%s = %s;\n", indentStr2,
            EV_NS(ev_GetAsciiTypeStr(EV_TESTGROUP)), testGrp.c_str());

  int bypin = (_bypin ? EVA_True : EVA_False);
  fprintf(file, "%s%s = %s;\n", indentStr2,
          EV_NS(MAKE_KEYWORD(UNA_BYPIN)), EV_NS(MAKE_KEYWORD(bypin)));

    const char* algorithm = GetAlgorithm();
  if (!emptyStr(algorithm))
    fprintf(file, "%s%s = \"%s\";\n", indentStr2,
            EV_NS(MAKE_KEYWORD(EVA_ALGORITHM)), algorithm);

    const char* formatter = GetFormatter();
  if (!emptyStr(formatter))
    fprintf(file, "%s%s = \"%s\";\n", indentStr2,
            EV_NS(MAKE_KEYWORD(UNA_FORMATTER)), formatter);

  fprintf(file, "%s}\n}\n", indentStr);
}
#endif