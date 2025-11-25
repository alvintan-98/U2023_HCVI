/**
 * AliasMap.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "AliasMap.h"
#include "EVO_AliasMap.hxx"

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<ALIAS_MAP_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<AliasMapServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<ALIAS_MAP_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UNO_AliasMap(name.c_str());
        }

        AliasMapServantImpl::AliasMapServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {
            setBaseSymbolOnly();
        }

        UNO_AliasMap * AliasMapServantImpl::GetAliasMap()
        {
            UNO_AliasMap * aliasMap = static_cast<UNO_AliasMap*>(getBaseSymbol());
            if (!aliasMap)
                throw std::runtime_error("Invalid object");
            return aliasMap;
        }

        namespace
        {
            void GetSourceChoice(std::vector<std::string> &choice)
            {
                // remove UNAM_SOURCE_UNDEF from list (-1)
                int size = UNAM_SOURCE_LAST - 1; // total num of source options, including options not valid for GUI
                for(int index = 0; index < size; ++index)
                {
                    const char *token = UNO_AliasMap::GetSourceString(UNAM_SOURCE(index + 1), true);
                    if (token && *token != '\0') // if valid for GUI
                    {
                        choice.push_back(token);
                    }
                }
            }

            void GetDirectionChoice(std::vector<std::string> &choice)
            {
                // remove UNAM_DIR_UNDEF from list (-1)
                int size = UNAM_DIR_LAST - 1;
                for(int index = 0; index < size; ++index)
                {
                    const char *token = UNO_AliasMap::GetDirString(UNAM_DIR(index + 1));
                    if (token && *token != '\0') // if valid for GUI
                    {
                        choice.push_back(token);
                    }
                }
            }

            void GetScanChoice(std::vector<std::string> &choice)
            {
                // remove UNAM_SCAN_DIR_UNDEF from list (-1)
                int size = UNAM_SCAN_DIR_LAST - 1;
                for(int index = 0; index < size; ++index)
                {
                    const char *token = UNO_AliasMap::GetScanDirString(UNAM_SCAN_DIR(index + 1));
                    if (token && *token != '\0') // if valid for GUI
                    {
                        choice.push_back(token);
                    }
                }
            }

            void GetRefAliasChoice(const char *groupAliases, char curAlias, std::string &choice)
            {
                // temporary solution (remove UNAM_EMPTY_ALIAS chars)
                if (groupAliases)
                {
                    choice = groupAliases;
                    choice.erase(std::remove(choice.begin(), choice.end(), UNAM_EMPTY_ALIAS), choice.end());
                }

                // remove current alias from group
                if(choice.size() > 0 && curAlias)
                {
                    choice.erase(std::remove(choice.begin(), choice.end(), curAlias), choice.end());
                }
            }
        }

        AllAliasMapData AliasMapServantImpl::GetData(const GetDataContext &context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();

            AllAliasMapData ret = AllAliasMapData();

            GetSourceChoice(ret.SourceChoice);
            GetDirectionChoice(ret.DirectionChoice);
            GetScanChoice(ret.ScanChoice);
            ret.DataChoice = UNO_AliasMap::GetAliasMapNames();// Data0, Data1, MidBand, Valid

            ret.MaxNumData = 0;
            ret.IsReadOnly = aliasMap->IsReadOnly();

            int numGroups = aliasMap->GetNumberOfGroups();
            if (numGroups > 0)
            {
                ret.Groups.reserve(numGroups);
                for (int groupIndex = 0; groupIndex < numGroups; ++groupIndex)
                {
                    AliasMapGroup group = AliasMapGroup();

                    group.NumData = aliasMap->GetGroupNumData(groupIndex);
                    ret.MaxNumData = ret.MaxNumData < group.NumData ? group.NumData : ret.MaxNumData;
                    group.Available = aliasMap->GetGroupAvailability(groupIndex) ? : "";

                    int numAliases = aliasMap->GetNumAliases(groupIndex);
                    if (numAliases > 0)
                    {
                        const char *groupAliases = aliasMap->GetGroupAliases(groupIndex);

                        group.Rows.reserve(numAliases);
                        for (int rowIndex = 0; rowIndex < numAliases; ++rowIndex)
                        {
                            AliasMapGroupRow row = AliasMapGroupRow();

                            char alias = aliasMap->GetAlias(groupIndex, rowIndex);
                            if (alias != UNAM_EMPTY_ALIAS)
                            {
                                row.Alias = alias;
                            }

                            row.Source = UNO_AliasMap::GetSourceString(aliasMap->GetAliasSource(groupIndex, rowIndex), true) ? : "";

                            char refAlias = aliasMap->GetReferenceAlias(groupIndex, rowIndex);
                            if (refAlias)
                            {
                                row.RefAlias = refAlias;
                            }

                            GetRefAliasChoice(groupAliases, alias, row.RefAliasChoice);

                            UNAM_DIR direction = aliasMap->GetAliasDirection(groupIndex, rowIndex);
                            row.Direction = UNO_AliasMap::GetDirString(direction) ? : "";

                            row.Scan = UNO_AliasMap::GetScanDirString(aliasMap->GetAliasScanDirection(groupIndex, rowIndex)) ? : "";

                            if (group.NumData > 0)
                            {
                                row.Data.reserve(group.NumData);

                                int data = aliasMap->GetAliasData(groupIndex, rowIndex);
                                for (int dataIndex = 0; dataIndex < group.NumData; ++dataIndex)
                                {
                                    row.Data.push_back(aliasMap->UnpackData(data, dataIndex + 1, direction) ? : "");
                                }
                            }

                            group.Rows.push_back(row);
                        }
                    }

                    ret.Groups.push_back(group);
                }
            }

            //get tooltips info
            for (int index = UNAM_PARAM_TYPE_UNDEF + 1; index < UNAM_PARAM_TYPE_LAST; ++index)
            {
                ret.ColTooltips.push_back(UNO_AliasMap::GetParameterHelpInfo(UNAM_PARAM_TYPE(index)) ? : "");
            }

            ret.Name = aliasMap->GetName() ? : "";

            return ret;
        }

        bool AliasMapServantImpl::IsReadOnly()
        {
            ShmSemaphore sem(true);
            return GetAliasMap()->IsReadOnly();
        }

        void AliasMapServantImpl::SetNumData(int groupIndex, const std::string &numData)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");
            int numGroups = aliasMap->GetNumberOfGroups();
            if(numGroups == groupIndex)
            {
                aliasMap->AddGroup(groupIndex);
            }
            if(!aliasMap->SetGroupNumData(groupIndex, numData.c_str()))
                throw std::runtime_error(std::string("Failed to Set Num Data: ") + numData);
        }

        void AliasMapServantImpl::SetAlias(int groupIndex, int aliasIndex, const std::string &alias)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();

            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");
            int numGroups = aliasMap->GetNumberOfGroups();

            if(alias.size() > 1)
                throw std::runtime_error("Alias can accept only one character.");

            if(numGroups == groupIndex)
            {
                aliasMap->AddGroup(groupIndex);
            }

            int numAliases = aliasMap->GetNumAliases(groupIndex);
            if(alias.size()) {
                if(aliasIndex == numAliases)
                {
                    if(!aliasMap->AddAlias(groupIndex, UNAM_EMPTY_ALIAS, -1, UNAM_DIR_UNDEF, UNAM_SOURCE_PAT))
                        throw std::runtime_error(std::string("Failed to Add Alias: ") + alias);

                }
                if(!aliasMap->SetAlias(groupIndex, aliasIndex , alias.at(0))) {
                    if(aliasIndex == numAliases)
                        DeleteAlias(groupIndex, aliasIndex);
                    throw std::runtime_error(std::string("Failed to Set Alias: ") + alias);
                }
            } else {
                if(!aliasMap->RemoveAliasRow(groupIndex, aliasIndex))
                    throw std::runtime_error(std::string("Failed to Remove Alias."));
            }

        }

        void AliasMapServantImpl::SetSource(int groupIndex, int aliasIndex, const std::string &source)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");

            char alias = aliasMap->GetAlias(groupIndex, aliasIndex);
            if(alias != 0)
            {

                if(!aliasMap->SetAliasSource(alias, source.c_str(), true))
                    throw std::runtime_error(std::string("Failed to Set Source: ") + source);
            }
        }

        void AliasMapServantImpl::SetRefAlias(int groupIndex, int aliasIndex, const std::string &refAlias)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");
            if(refAlias.size() > 1)
                throw std::runtime_error("Ref Alias can accept only one character.");

            if(!aliasMap->SetReferenceAlias(groupIndex, aliasIndex, refAlias.size() ? refAlias.at(0): 0))
                throw std::runtime_error(std::string("Failed to Set Ref Alias: ") + refAlias);
        }

        void AliasMapServantImpl::SetDirection(int groupIndex, int aliasIndex, const std::string &direction)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");

            char alias = aliasMap->GetAlias(groupIndex, aliasIndex);
            if(alias != 0)
            {
                if(!aliasMap->SetAliasDirection(alias, direction.c_str()))
                    throw std::runtime_error(std::string("Failed to Set Direction: ") + direction);
            }
        }

        void AliasMapServantImpl::SetScan(int groupIndex, int aliasIndex, const std::string &scan)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");

            char alias = aliasMap->GetAlias(groupIndex, aliasIndex);
            if(alias != 0)
            {
                if(!aliasMap->SetAliasScanDirection(alias, scan.c_str()))
                    throw std::runtime_error(std::string("Failed to Set Scan: ") + scan);
            }

        }

        void AliasMapServantImpl::InsertGroup(int groupIndex)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");

            aliasMap->AddGroup(groupIndex);
        }

        void AliasMapServantImpl::DeleteGroup(int groupIndex)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");

            if(!aliasMap->RemoveGroup(groupIndex))
                throw std::runtime_error(std::string("Failed to Remove Group."));

        }

        void AliasMapServantImpl::InsertAlias(int groupIndex, int aliasIndex)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");

            if(!aliasMap->AddAlias(groupIndex, UNAM_EMPTY_ALIAS, -1, UNAM_DIR_UNDEF, UNAM_SOURCE_PAT, aliasIndex))
                throw std::runtime_error(std::string("Failed to Insert Alias."));

        }

        void AliasMapServantImpl::DeleteAlias(int groupIndex, int aliasIndex)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");

            if(!aliasMap->RemoveAliasRow(groupIndex, aliasIndex))
                throw std::runtime_error(std::string("Failed to Remove Alias."));
        }

        void AliasMapServantImpl::SetData(int groupIndex, int aliasIndex, int dataCol, const std::string &data)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");

            int aliasData = aliasMap->GetAliasData(groupIndex, aliasIndex);
            if(!aliasMap->PackData(aliasData, dataCol + 1, data.c_str(), groupIndex, aliasIndex) || !aliasMap->SetAliasData(groupIndex, aliasIndex, aliasData))
                throw std::runtime_error(std::string("Failed to Set Data: ") + data);
        }

        ObjectData AliasMapServantImpl::Clone(std::string const &name)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);

            UNO_AliasMap *aliasMap = GetAliasMap();
            if(aliasMap == NULL)
                throw std::runtime_error("Invalid object");


            UNO_AliasMap *clone = new(BASE_SHMINFO) UNO_AliasMap(*aliasMap);
            clone->Rename(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");
            return data->first;
        }
    }
}
