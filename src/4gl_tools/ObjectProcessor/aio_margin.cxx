////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
// #include "aio.tab.h"
// #include "aio_margin.hxx"
// #include "CodedString.hxx"

#include "UNO_Margin.h"
#include "EVO_ExternalRef.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/Margin.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetMargin function (which takes a Margin BaseSymbol object as input and
// outputs a ProgramData::Margin object) with the central dispatcher.
std::shared_ptr<ProgramData::Margin> GetMargin(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerMargin(EV_MARGIN, GetMargin);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::Margin& programDataMargin)
{
    if (object->GetType() != EV_MARGIN)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    UNO_Margin* margin = static_cast<UNO_Margin*>(object);

    if (margin == nullptr || margin->IsLoaded())
        return;

    margin->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataMargin, margin);

    int index = 0;
    for (auto&& row : programDataMargin.rows)
    {
        if (row->shmoo)
        {
            UNO_Shmoo* shmoo = static_cast<UNO_Shmoo*>(GetReferencedObject(*row->shmoo));
            margin->SetShmoo(index, shmoo);
        }
        if (row->enable && row->enable->inputString)
            margin->SetEnable(index, row->enable->inputString->c_str());

        index++;
    }
}

std::shared_ptr<ProgramData::Margin> GetMargin(const BaseSymbol* object)
{
    tr_check_shm_sem_c                   CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::Margin> rval = std::shared_ptr<ProgramData::Margin>(new ProgramData::Margin());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_MARGIN)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const UNO_Margin* margin = static_cast<const UNO_Margin*>(object);

    int numRows = const_cast<UNO_Margin*>(margin)->GetNumRows();
    for (int ii = 0; ii < numRows; ++ii)
    {
        ProgramData::Margin_Row mRow;
        UNO_Shmoo*              shmoo = const_cast<UNO_Margin*>(margin)->GetShmoo(ii);
        if (shmoo && shmoo->GetType() == EV_SHMOO)
        {
            ProgramData::ObjectReference reference = GetReferenceToBaseSymbol(shmoo);
            mRow.shmoo                             = static_cast<ProgramData::Shmoo_Reference*>(&reference);
        }

        const Expr* expr = const_cast<UNO_Margin*>(margin)->GetEnable(ii);
        if (expr)
            mRow.enable = GetExpression(expr);

        rval->rows.push_back(mRow);
    }

    return rval;
}

//------------------------------------------------------------------------------
#ifdef LEGACY_ASCII
boolean UNA_Margin::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);


  if (GetShmAddr())
    return TRUE;

    UNO_Margin* margin = 0;
  EVResource evr(EV_MARGIN);

    if (GetName())
    {
        UNO_Margin* obj = (UNO_Margin*)TR_FindSymbol(GetName(), GetObjType());
        if (!obj)
            return FALSE;

    boolean request = FALSE;
    boolean overlay = FALSE;
        InternalObjectValue* iov     = ObjectProcess::RequestOverlay(obj, request, overlay);

    // if requested and then confirmed by user to do overlay
        if (request && overlay)
        {
      obj->Destruct(TRUE);
            obj = new (BASE_SHMINFO) UNO_Margin(GetName());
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
    margin = obj;
  }
  else
        margin = new (BASE_SHMINFO) UNO_Margin();

  EV_ASSERT2(margin, "Unable to create %s, %s",
             EV_NS(ev_GetAsciiTypeStr(GetObjType())), EV_NS(GetName()));
  SetShmAddr(margin);

  if (GetAioPath())
    margin->PutAioPathName(GetAioPath());
  if (GetAioFile())
    margin->PutAioFileName(GetAioFile());	

  CodedString buf;
  if (GetComment())
    margin->PutComment(buf.GetDecodeString(GetComment()));

  if (GetFlavorFilter())
    margin->PutFlavorFilter(GetFlavorFilter());

  margin->SetUserPrivacy(GetPrivacy());
    
  // load Margin specific paramters

    EVO_SharedFlowNode* testGrp = 0;
    if (_test.IsValid())
    {
    _test.SetOperationFlag();
        BaseSymbol* symb = _test.GetObjAndLoad();
    if (symb && symb->GetType() == EV_TESTGROUP)
            testGrp = static_cast<EVO_SharedFlowNode*>(symb);
  }

    BaseSymbol* extref = margin->GetExternalRef();

  int numRows = _rows.get_last() + 1;
    for (int idx = 0; idx < numRows; ++idx)
    {
        UNA_MarginRow* row = _rows[idx];
        if (!row || !row->object.IsValid())
            continue;

        EVA_ObjectRef& objref = row->object;
    objref.SetOperationFlag();
        BaseSymbol* sym = objref.GetObjAndLoad();
        if (row->shmooRow)
        {
            if (!sym || sym->GetType() != EV_SHMOO)
            {
        EV_AIO_ERR_2("Undefined Shmoo %s in Margin %s", objref.GetObjName(), GetName());
        continue;
      }
    }
        else if (!sym->GetName())
        { // make a global axis if local
      // name the axis
      char buf[1024];
            for (int aidx = idx + 1; 1; ++aidx)
            {
                snprintf(buf, 1024, "%s_Axis%d", GetName(), aidx);
                if (!TR_FindSymbol(buf))
                {
          sym->Rename(buf);
          break;
        }
      }

      // add to the eva list
      EVO_ExternalRef::adding_object(sym, extref);
    }

    // add a row
        MarginRow* marginRow = margin->AddRow(sym);
    if (!marginRow)
      continue;

    // load row enable expr
    if (row->enable)
      row->enable->Load(marginRow->GetEnable());

    if (row->shmooRow)
      continue;

    // update shmoo if legacy axis row
        UNO_Shmoo* shmoo = marginRow->GetShmoo();
        if (shmoo)
        {
      EVO_ExternalRef::adding_object(shmoo, extref); // add to the eva list

      shmoo->SetByPin(_bypin);
      shmoo->SetTestGroupEnable(_testgroup);

      if (testGrp)
        shmoo->SetTestGroup(testGrp);

      if (_search) // default search is binary
        shmoo->SetAlgorithm(_algorithm ? _algorithm : ShmooAlgorithmName::SerialBinary);
    }
  }


  return TRUE;
}


//------------------------------------------------------------------------------
void UNO_Margin::Save__vtl(FILE* file, int indent)
{

  if (!file || Status_NeedSave() == FALSE)
    return;

    const char* indentStr = EV_NS(Indent(indent + 1));
  EVResource KeyWord(EV_KEYWORD);

  fprintf(file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS(GetName()));

  CodedString buf;
    const char* comment = BaseSymbol::GetComment();
  if (comment && *comment)
    fprintf(file, "%s%s = \"%s\";\n", indentStr,
            EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));

  if (GetFlavorFilter())
    fprintf(file, "%s%s = \"%s\";\n", indentStr,
            EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));
    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (file, "%s%s = %s;\n", indentStr, EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());


  int numRows = GetNumRows();
    for (int idx = 0; idx < numRows; ++idx)
    {
        BaseSymbol* row = GetRow(idx);
    if (!row)
      continue;

    fprintf(file, "%s%s {\n", indentStr, EV_NS(MAKE_KEYWORD(EVA_ROW)));

        const UNO_Shmoo* shmoo = GetShmoo(idx);
    if (shmoo)
      fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 2)),
              EV_NS(ev_GetAsciiTypeStr(EV_SHMOO)), EV_NS(shmoo->GetName()));

        const Expr* expr = GetEnable(idx);
        if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        {
      fprintf(file, "%s%s = ", EV_NS(Indent(indent + 2)),
              EV_NS(MAKE_KEYWORD(UNA_SHMOO_ENABLE)));
      expr->Save(file);
    }

    fprintf(file, "%s}\n", indentStr);
  }

  fprintf(file, "}\n");
}
#endif