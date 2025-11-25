/**
 * WavefornTable.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include "WaveformTable.h"
#include "UTL_OA_WaveformTable.h"
#include "UNO_WaveformTable.h"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<WAVEFORM_TABLE_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<WaveformTableServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<WAVEFORM_TABLE_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UNO_WaveformTable(name.c_str());
        }

        WaveformTableServantImpl::WaveformTableServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        
        UNO_WaveformTable * WaveformTableServantImpl::GetWaveformTable()
        {
            UNO_WaveformTable * wfTable = static_cast<UNO_WaveformTable*>(getBaseSymbol());
            if (!wfTable)
                throw std::runtime_error("Invalid object");
            return wfTable;
        }

        namespace
        {
            ListRow GetAliasMapListRow(UNO_WaveformTable *ptr,  GetDataContext const & context, int index)
            {
                ListRow data = ListRow();

                data.Name    = ptr->GetAliasMapName(index) ? : "";
                data.PinName = GetExpressionValues(ptr->GetAliasMapPins(index), context);

                return data;
            }

            ListRow GetFormatSetListRow(UNO_WaveformTable *ptr,  GetDataContext const & context, int index)
            {
                ListRow data = ListRow();

                data.Name    = ptr->GetFormatSetName(index) ? : "";
                data.PinName = GetExpressionValues(ptr->GetFormatSetPins(index), context);
                
                return data;
            }

            AllListData GetAliasMapListData( UNO_WaveformTable *ptr, GetDataContext const & context )
            {
                AllListData ret = AllListData();

                ret.DefaultName = ptr->GetDefaultAliasMapName() ? : "";
                
                auto RowCount = ptr->GetNumAliasMaps();
                ret.Rows.reserve(RowCount);

                for(decltype(RowCount) it = 0; it < RowCount; ++it)
                {
                    ret.Rows.push_back(GetAliasMapListRow(ptr, context, it));
                }

                return ret;
            }
            
            AllListData GetFormatSetListData(UNO_WaveformTable *ptr, GetDataContext const & context )
            {
                AllListData ret = AllListData();

                ret.DefaultName = ptr->GetDefaultFormatSetName() ? : "";
                
                auto numFS = ptr->GetNumFormatSets();
                ret.Rows.reserve(numFS);

                for (decltype(numFS) indexFS = 0; indexFS < numFS; indexFS++)
                {
                    ret.Rows.push_back(GetFormatSetListRow(ptr, context, indexFS));
                }

                return ret;
            }
        }

        AllWaveformTableData WaveformTableServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetWaveformTable();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            AllWaveformTableData ret = AllWaveformTableData();

            ret.Name = obj.GetName().operator const char *();

            ret.FormatSetList = GetFormatSetListData(ptr, context);
            ret.AliasMapList  = GetAliasMapListData(ptr, context);

            return ret;
        }
        
        void WaveformTableServantImpl::SetDefault( const std::string &value, WAVFORM_FSAM_TABS tab )
        {
            switch(tab)
            {
                case ALIAS_MAP:
                {
                    SetDefaultAliasMap(value.c_str());
                    break;
                }
                case FORMAT_SET:
                {
                    SetDefaultFormatSet(value.c_str());
                    break;
                }
                default:
                    throw std::runtime_error("Invalid tab");
            }
        }

        void WaveformTableServantImpl::InsertRow( int index , WAVFORM_FSAM_TABS tab )
        {
             switch(tab)
            {
                case ALIAS_MAP:
                {
                    InsertAliasMapRow(index);
                    break;
                }
                case FORMAT_SET:
                {
                    InsertFormatSetRow(index);
                    break;
                }
                default:
                    throw std::runtime_error("Invalid tab");
            }
        }

        bool WaveformTableServantImpl::DeleteRow( int index , WAVFORM_FSAM_TABS tab )
        {
             switch(tab)
            {
                case ALIAS_MAP:
                {
                    return DeleteAliasMapRow(index);
                }
                case FORMAT_SET:
                {
                    return DeleteFormatSetRow(index);
                }
                default:
                    throw std::runtime_error("Invalid tab");
            }
        }

        bool WaveformTableServantImpl::SetPins( int index ,const std::string &value, WAVFORM_FSAM_TABS tab )
        {
             switch(tab)
            {
                case ALIAS_MAP:
                {
                    return SetAliasMapPins(index, value);
                }
                case FORMAT_SET:
                {
                    return SetFormatSetPins(index, value);
                }
                default:
                    throw std::runtime_error("Invalid tab");
            }
        }

        void WaveformTableServantImpl::SetName( int rowindex ,const std::string &Name, WAVFORM_FSAM_TABS tab )
        {
             switch(tab)
            {
                case ALIAS_MAP:
                {
                    SetAliasMapName( rowindex, Name);
                    break;
                }
                case FORMAT_SET:
                {
                     SetFormatSetName( rowindex, Name);
                     break;
                }
                default:
                    throw std::runtime_error("Invalid tab");
            }
        }


        void WaveformTableServantImpl::SetRow( int rowindex ,const std::string &Name, const std::string &pinName, WAVFORM_FSAM_TABS tab )
        {
             switch(tab)
            {
                case ALIAS_MAP:
                {
                    SetAliasMapRow( rowindex, Name, pinName );
                    break;
                }
                case FORMAT_SET:
                {
                     SetFormatSetRow( rowindex, Name, pinName );
                     break;
                }
                default:
                    throw std::runtime_error("Invalid tab");
            }
        }

        void WaveformTableServantImpl::SetDefaultAliasMap( const std::string &value )
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetWaveformTable();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            
            if(!ptr->SetDefaultAliasMap(value.c_str()))
                throw std::runtime_error("Failed to set Default AliasMap");
       }

       void WaveformTableServantImpl::InsertAliasMapRow( int index )
       {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetWaveformTable();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            ptr->InsertAliasMap(index);
       }

        bool WaveformTableServantImpl::DeleteAliasMapRow( int index )
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetWaveformTable();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            
            if(!ptr->DeleteAliasMap(index))
                throw std::runtime_error("Failed to remove AliasMap");

            return true;
        }

        bool WaveformTableServantImpl::SetAliasMapPins( int index, const std::string &value )
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetWaveformTable();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            if(!ptr->SetAliasMapPins(index, value.c_str()))
                throw std::runtime_error("Failed to set AliasMap Pins");

            return true;
        }

        void WaveformTableServantImpl::SetAliasMapName( int rowindex, const std::string &aliasName)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto* ptr = GetWaveformTable();
            auto& obj = get();

            SetProcessTypeAsUI ui;
            bool isSuccess = false;

            if (!aliasName.empty())
            {
                if(TR_FindSymbol(aliasName.c_str(), EV_ALIAS_MAP) == NULL)
                {
                    throw std::runtime_error("The AliasMap object doesn't exist");
                }
                else
                {
                    bool isLastRow = (rowindex >= ptr->GetNumAliasMaps());
                    isSuccess = isLastRow ? (ptr->AddAliasMap(aliasName.c_str()) != -1):ptr->SetAliasMap(rowindex,aliasName.c_str());
             
                    if(!isSuccess)
                    {
                        if(isLastRow)
                            throw std::runtime_error("Failed to add AliasMap Name");
                        else
                            throw std::runtime_error("Failed to set AliasMap Name");
                    }
                }
           }
           else
           {
               ptr->DeleteAliasMap(rowindex);
           }
        }

        void WaveformTableServantImpl::SetAliasMapRow(int rowindex, const std::string &aliasName,const std::string &pinName)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto* ptr = GetWaveformTable();
            auto& obj = get();

            SetProcessTypeAsUI ui;

            if (aliasName.empty())
            {
                ptr->DeleteAliasMap(rowindex);
                return;
            }

            if(TR_FindSymbol(aliasName.c_str(), EV_ALIAS_MAP) == NULL)
                throw std::runtime_error("The AliasMap object doesn't exist");
 
            bool isNewRow  = (rowindex >= ptr->GetNumAliasMaps());
            bool isSuccess = isNewRow ? (ptr->AddAliasMap(aliasName.c_str()) != -1):ptr->SetAliasMap(rowindex,aliasName.c_str());
            
            if(!isSuccess)
            {
                if(isNewRow)
                    throw std::runtime_error("Failed to Add in AliasMap list");
                else
                    throw std::runtime_error("Failed to Set in AliasMap list");

            }
      
            if(!ptr->SetAliasMapPins(rowindex, pinName.c_str()))
                throw std::runtime_error("Failed to set AliasMapPins.");
        }

        //Format Set Func 
        void WaveformTableServantImpl::SetDefaultFormatSet( const std::string &value )
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetWaveformTable();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            
            if(!ptr->SetDefaultFormatSet(value.c_str()))
                throw std::runtime_error("Failed to set Default FormatSet");
       }

       void WaveformTableServantImpl::InsertFormatSetRow( int index )
       {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetWaveformTable();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            ptr->InsertFormatSet(index);
       }

        bool WaveformTableServantImpl::DeleteFormatSetRow( int index )
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetWaveformTable();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            
            if(!ptr->DeleteFormatSet(index))
                throw std::runtime_error("Failed to remove FormatSet");

            return true;
        }

        bool WaveformTableServantImpl::SetFormatSetPins( int index, const std::string &value )
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetWaveformTable();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            if(!ptr->SetFormatSetPins(index, value.c_str()))
                throw std::runtime_error("Failed to set FormatSet Pins");

            return true;

        }

        void WaveformTableServantImpl::SetFormatSetName( int rowindex, const std::string &formatName)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto* ptr = GetWaveformTable();
            auto& obj = get();

            SetProcessTypeAsUI ui;
            bool isSuccess = false;

            if (!formatName.empty())
            {
                if(TR_FindSymbol(formatName.c_str(), EV_FORMAT_SET) == NULL)
                {
                    throw std::runtime_error("The FormatSet object doesn't exist");
                }
                else
                {
                    bool isLastRow = (rowindex >= ptr->GetNumFormatSets());
                    isSuccess = isLastRow ? (ptr->AddFormatSet(formatName.c_str()) != -1):ptr->SetFormatSet(rowindex,formatName.c_str());
             
                    if(!isSuccess)
                    {
                        if(isLastRow)
                            throw std::runtime_error("Failed to add FormatSet Name");
                        else
                            throw std::runtime_error("Failed to set FormatSet Name");
                    }
                }
           }
           else
           {
               ptr->DeleteFormatSet(rowindex);
           }
        }

        void WaveformTableServantImpl::SetFormatSetRow(int rowindex, const std::string &formatName,const std::string &pinName)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto* ptr = GetWaveformTable();
            auto& obj = get();

            SetProcessTypeAsUI ui;

            if (formatName.empty())
            {
                ptr->DeleteFormatSet(rowindex);
                return;
            }

            if(TR_FindSymbol(formatName.c_str(), EV_FORMAT_SET) == NULL)
                throw std::runtime_error("The FormatSet object doesn't exist");

 
            bool isNewRow  = (rowindex >= ptr->GetNumFormatSets());
            bool isSuccess = isNewRow ? (ptr->AddFormatSet(formatName.c_str()) != -1):ptr->SetFormatSet(rowindex, formatName.c_str());
            
            if(!isSuccess)
            {
                if(isNewRow)
                    throw std::runtime_error("Failed to Add in FormatSet list");
                else
                    throw std::runtime_error("Failed to Set in FormatSet list");

            }
      
            if(!ptr->SetFormatSetPins(rowindex, pinName.c_str()))
                throw std::runtime_error("Failed to set FormatSetPins");
        }
    }
}
