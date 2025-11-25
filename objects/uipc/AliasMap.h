/**
 * AliasMap.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/AliasMapInterface.h"
#include "client_lib/Common.h"

class UNO_AliasMap;

namespace LTXC
{
    namespace ObjectAccess
    {
        class AliasMapServantImpl : virtual public LTXC::ObjectAccess::UipcAliasMapServant, virtual public ObjectServantImpl
        {
        public:
            AliasMapServantImpl(BaseSymbol * ptr);
            virtual ~AliasMapServantImpl() {}

            UNO_AliasMap * GetAliasMap();

            virtual ObjectData Clone(std::string const &);

            // Get API's
            virtual AllAliasMapData GetData(const GetDataContext &context);
            bool IsReadOnly();

            //Set API's
            virtual void SetNumData(int groupIndex, const std::string &numData);
            virtual void SetAlias(int groupIndex, int aliasIndex, const std::string &alias);
            virtual void SetSource(int groupIndex, int aliasIndex, const std::string &source);
            virtual void SetRefAlias(int groupIndex, int aliasIndex, const std::string &refAlias);
            virtual void SetDirection(int groupIndex, int aliasIndex, const std::string &direction);
            virtual void SetScan(int groupIndex, int aliasIndex, const std::string &scan);
            virtual void SetData(int groupIndex, int aliasIndex, int dataCol, const std::string &data);
            virtual void InsertGroup(int groupIndex);
            virtual void DeleteGroup(int groupIndex);
            virtual void InsertAlias(int groupIndex, int aliasIndex);
            virtual void DeleteAlias(int groupIndex, int aliasIndex);
        };
    }
}

