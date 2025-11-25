////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
// #include "CodedString.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/AliasMap.h"
#include "include/EVO_AliasMap.hxx"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetAliasMap function (which takes a UNO_AliasMap BaseSymbol object as input and
// outputs a ProgramData::AliasMap object) with the central dispatcher.
std::shared_ptr<ProgramData::AliasMap> GetAliasMap(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerAliasMap(EV_ALIAS_MAP, GetAliasMap);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::AliasMap& programDataAliasMap)
{
    if (object->GetType() != EV_ALIAS_MAP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    UNO_AliasMap* aliasmap = static_cast<UNO_AliasMap*>(object);

    if (aliasmap == nullptr || aliasmap->IsLoaded())
        return;

    aliasmap->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataAliasMap, aliasmap);

    int groupNum = 0;
    for (auto&& group : programDataAliasMap.groups)
    {
        aliasmap->AddGroup(groupNum);
        if (group->numData)
            aliasmap->SetGroupNumData(groupNum, group->numData.value());

        for (auto&& alias : group->aliases)
        {
            if (!alias)
                continue;

            bool good = false;
            if (alias->alias && alias->refAlias)
            {
                good = aliasmap->AddRefAliasData(groupNum, alias->alias.value(), alias->refAlias.value(), UNAM_SOURCE_UNDEF);
            }
            else if (alias->alias)
            {
                int   data    = 0;
                auto& dataArr = alias->data;
                if (!dataArr.empty() && dataArr.front() && dataArr.front().value() == ProgramData::AliasMap_AliasData::Mask)
                    data = -1;
                else
                {
                    for (size_t idx = 0; idx < dataArr.size(); ++idx)
                    {
                        if (!dataArr[idx])
                            continue;
                        switch (dataArr[idx].value())
                        {
                            case ProgramData::AliasMap_AliasData::Data1:
                                data |= (1 << idx);
                                break;
                            case ProgramData::AliasMap_AliasData::DriveOn:
                            case ProgramData::AliasMap_AliasData::MidBand:
                                data |= (256 << idx);
                                break;
                            case ProgramData::AliasMap_AliasData::Valid:
                                data |= (257 << idx);
                                break;
                            default:
                                break;
                        }
                    }
                }
                good = aliasmap->AddAlias(groupNum, alias->alias.value(), data);
                if (good && alias->direction)
                    aliasmap->SetAliasDirection(alias->alias.value(), to_string(alias->direction.value()).c_str());
            }

            if (good && alias->alias && alias->source)
                aliasmap->SetAliasSource(alias->alias.value(), to_string(alias->source.value()).c_str());
        }

        if (group->scanGroupInput)
            aliasmap->SetGroupScanGroup(groupNum, UNAM_SCAN_DIR_INPUT, group->scanGroupInput->c_str());
        if (group->scanGroupOutput)
            aliasmap->SetGroupScanGroup(groupNum, UNAM_SCAN_DIR_OUTPUT, group->scanGroupOutput->c_str());

        groupNum++;
    }

    // Call for some additional error handling
    aliasmap->Validate();
}

std::shared_ptr<ProgramData::AliasMap> GetAliasMap(const BaseSymbol* object)
{
    tr_check_shm_sem_c                     CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::AliasMap> rval = std::shared_ptr<ProgramData::AliasMap>(new ProgramData::AliasMap());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_ALIAS_MAP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    // Add custom code here

    const UNO_AliasMap* aliasmap  = static_cast<const UNO_AliasMap*>(object);
    int                 numGroups = const_cast<UNO_AliasMap*>(aliasmap)->GetNumberOfGroups();
    for (int groupNum = 0; groupNum < numGroups; ++groupNum)
    {
        ProgramData::AliasMap_Group group;
        group.numData = const_cast<UNO_AliasMap*>(aliasmap)->GetGroupNumData(groupNum);

        int numData    = group.numData.value_or(0);
        int numAliases = const_cast<UNO_AliasMap*>(aliasmap)->GetNumAliases(groupNum);
        for (int aliasNum = 0; aliasNum < numAliases; ++aliasNum)
        {
            ProgramData::AliasMap_Alias alias;
            UNAM_SOURCE                 src;
            UNAM_DIR                    dir;
            int                         data;
            char                        refAlias;

            char aliasName = const_cast<UNO_AliasMap*>(aliasmap)->GetAliasData(groupNum, aliasNum, src, dir, data, refAlias);

            if (aliasName == 0)
                continue;

            alias.alias = aliasName;

            if (refAlias == 0)
            {
                if (data < 0)
                    alias.data.push_back(ProgramData::AliasMap_AliasData::Mask);
                else
                {
                    for (int idx = 0; idx < numData; ++idx)
                    {
                        auto dval = ProgramData::AliasMap_AliasData::Data0;
                        switch ((data >> idx) & 0x0101) // mask 257
                        {
                            case 1:
                                dval = ProgramData::AliasMap_AliasData::Data1;
                                break;
                           case 256:
                                dval = (dir == UNAM_DIR_INPUT ? ProgramData::AliasMap_AliasData::DriveOn : ProgramData::AliasMap_AliasData::MidBand);
                                break;
                           case 257: 
                                dval = ProgramData::AliasMap_AliasData::Valid;
                                break;
                           default:
                                break;
                        }
                        alias.data.push_back(dval);
                    }
                }
                alias.direction = const_cast<UNO_AliasMap*>(aliasmap)->GetDirString(dir);
            }
            else
            {
                alias.refAlias = refAlias;
            }

            alias.source = const_cast<UNO_AliasMap*>(aliasmap)->GetSourceString(src);

            group.aliases.push_back(alias);
        }

        group.scanGroupInput  = const_cast<UNO_AliasMap*>(aliasmap)->GetGroupScanGroups(groupNum, UNAM_SCAN_DIR_INPUT);
        group.scanGroupOutput = const_cast<UNO_AliasMap*>(aliasmap)->GetGroupScanGroups(groupNum, UNAM_SCAN_DIR_OUTPUT);
        rval->groups.push_back(group);
    }

    return rval;
}

#ifdef LEGACY_ASCII
boolean EVA_AliasMap::
Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);
    if (GetShmAddr())
        return TRUE; // Already loaded

    UNO_AliasMap* aliasmap = 0;
    if (GetName())
    {
        UNO_AliasMap* obj = (UNO_AliasMap*)TR_FindSymbol(GetName(), GetObjType());
        if (!obj)
            return FALSE;

      boolean request = FALSE;
      boolean overlay = FALSE;
        InternalObjectValue* iov     = ObjectProcess::RequestOverlay(obj, request, overlay);

      // if requested and then confirmed by user to do overlay
        if (request && overlay)
        {
         obj->Destruct(TRUE);
            obj = new (BASE_SHMINFO) UNO_AliasMap(GetName());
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
      aliasmap = obj;
   }
   else
        aliasmap = new (BASE_SHMINFO) UNO_AliasMap();

   EV_ASSERT2(aliasmap, "Unable to create %s, %s",
              EV_NS(ev_GetAsciiTypeStr(GetObjType())), EV_NS(GetName()));
   SetShmAddr(aliasmap);

    if (GetComment())
    {
      CodedString buf;
      aliasmap->PutComment(buf.GetDecodeString(GetComment()));
   }

   if (GetFlavorFilter())
      aliasmap->PutFlavorFilter(GetFlavorFilter());

    for (int ii = 0; ii < _groups.size(); ii++)
    {
        if (_groups[ii] != NULL)
        {
            int group_num = _groups[ii]->_group_num;
            aliasmap->AddGroup(group_num);
            aliasmap->SetGroupNumData(group_num, _groups[ii]->_num_data);
            for (auto alias_it = _groups[ii]->_aliases.begin(); alias_it != _groups[ii]->_aliases.end(); ++alias_it)
            {
                auto data_it   = _groups[ii]->_alias_data.find(*alias_it);
                auto dir_it    = _groups[ii]->_alias_dir.find(*alias_it);
                auto source_it = _groups[ii]->_alias_source.find(*alias_it);
                auto ref_it    = _groups[ii]->_ref_alias.find(*alias_it);
                bool good      = false;
                if (ref_it != _groups[ii]->_ref_alias.end())
                    good = aliasmap->AddRefAliasData(group_num, *alias_it, ref_it->second, UNAM_SOURCE_UNDEF);
                else
                {
                    good = aliasmap->AddAlias(group_num, *alias_it, data_it != _groups[ii]->_alias_data.end() ? data_it->second : 0);
                    if (good && (dir_it != _groups[ii]->_alias_dir.end()))
                        aliasmap->SetAliasDirection(*alias_it, dir_it->second.c_str());
                }
                if (good && (source_it != _groups[ii]->_alias_source.end()))
                    aliasmap->SetAliasSource(*alias_it, source_it->second.c_str());
            }
            for (auto scan_it = _groups[ii]->_scan_groups.begin(); scan_it != _groups[ii]->_scan_groups.end(); ++scan_it)
                aliasmap->SetGroupScanGroup(group_num, scan_it->first.c_str(), scan_it->second.c_str());
        }
    }
    if (aliasmap->Validate())
        aliasmap->SetLoaded();
    return TRUE;
}


void UNO_AliasMap::Save__vtl(FILE* the_file, int the_indent)
{
    if ((the_file == NULL) && (Status_NeedSave() == FALSE))
      return;

  // prevent saving the AliasMap if not required. This flag is set
  // for the Default AliasMap object.
    if (Is_Reserved())
        return;

    EVResource KeyWord(EV_KEYWORD);

    fprintf(the_file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())),
            EV_NS(GetName()));

   const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
   {
      CodedString buf;
        fprintf(the_file, "%s%s = \"%s\";\n",
                EV_NS(Indent(the_indent)),
                EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                EV_NS(buf.GetEncodeString(comment)));
   }
   if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
     fprintf (the_file, "%s%s = %s;\n", Indent( the_indent + 1 ), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());


   int numGroups = GetNumberOfGroups();
    for (int grp = 0; grp < numGroups; ++grp)
    {
      fprintf(the_file, "%s%s {\n", EV_NS(Indent(the_indent + 1)),
              EV_NS(MAKE_KEYWORD(EVA_GROUP)));
      int numData = GetGroupNumData(grp);
      fprintf(the_file, "%s%s = %d;\n", EV_NS(Indent(the_indent + 2)), 
              EV_NS(MAKE_KEYWORD(UNA_NUM_DATA)), numData);

      int numAliases = GetNumAliases(grp);
        for (int idx = 0; idx < numAliases; ++idx)
        {
         UNAM_SOURCE src;
         UNAM_DIR    dir;
         int         data;
         char        refAlias;
         char alias = GetAliasData(grp, idx, src, dir, data, refAlias);
         if (alias == 0)
            continue;

         fprintf(the_file, "%s%s %c { ", EV_NS(Indent(the_indent + 2)),
                 EV_NS(MAKE_KEYWORD(EVA_PM_DEFAULT_ALIAS)), alias);
            if (refAlias == 0)
            {
            fprintf(the_file, "%s = ", EV_NS(MAKE_KEYWORD(EVA_DATA)));
            if (data < 0)
               fprintf(the_file, "%s", ev_GetAsciiTypeStr(EV_MASK));
                else
                {
                    for (int bit = 0; bit < numData; ++bit)
                    {
                  int key = UNA_DATA0;
                        switch ((data >> bit) & 0x0101)
                        { // mask 257
                     case 1:   key = UNA_DATA1; break;
                     case 256: key = (dir == UNAM_DIR_INPUT ? EVA_DriveOn : UNA_MIDBAND); break;
                     case 257: key = UNA_VALID; break;
                     default: break;
                  }
                  fprintf(the_file, "%s%s", (bit > 0 ? ", " : ""), EV_NS(MAKE_KEYWORD(key)));
               }
            }
            fprintf(the_file, "; ");

            if (dir > UNAM_DIR_UNDEF && dir < UNAM_DIR_LAST)
               fprintf(the_file, "%s = %s; ",
                       EV_NS(MAKE_KEYWORD(EVA_DIRECTION)), GetDirString(dir));
         }
         else
            fprintf(the_file, "%s = %c; ",
                    EV_NS(MAKE_KEYWORD(UNA_REF_ALIAS)), refAlias);

         if (src > UNAM_SOURCE_UNDEF && src < UNAM_SOURCE_LAST)
            fprintf(the_file, "%s = %s; ",
                    EV_NS(MAKE_KEYWORD(EVA_SOURCE)), GetSourceString(src));

         fprintf(the_file, "}\n");
      }

        const char* scanGrp = GetGroupScanGroups(grp, UNAM_SCAN_DIR_INPUT);
      int         num     = scanGrp ? strlen(scanGrp) : 0;
        if (num > 0)
        {
         fprintf(the_file, "%s%s %s = ", EV_NS(Indent(the_indent + 2)),
                 EV_NS(MAKE_KEYWORD(UNA_SCAN_GROUP)),
                 GetScanDirString(UNAM_SCAN_DIR_INPUT));
            for (int idx = 0; idx < num; ++idx)
            {
                if (idx > 0)
                    fprintf(the_file, ", ");
            fprintf(the_file, "%c", scanGrp[idx]);
         }
         fprintf(the_file, ";\n");
      }

      scanGrp = GetGroupScanGroups(grp, UNAM_SCAN_DIR_OUTPUT);
      num     = scanGrp ? strlen(scanGrp) : 0;
        if (num > 0)
        {
         fprintf(the_file, "%s%s %s = ", EV_NS(Indent(the_indent + 2)),
                 EV_NS(MAKE_KEYWORD(UNA_SCAN_GROUP)),
                 GetScanDirString(UNAM_SCAN_DIR_OUTPUT));
            for (int idx = 0; idx < num; ++idx)
            {
                if (idx > 0)
                    fprintf(the_file, ", ");
            fprintf(the_file, "%c", scanGrp[idx]);
         }
         fprintf(the_file, ";\n");
      }

      fprintf(the_file, "%s}\n", EV_NS(Indent(the_indent + 1)));
   }

    fprintf(the_file, "}\n");
}
#endif
