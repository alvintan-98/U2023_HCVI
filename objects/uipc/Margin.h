#pragma once
#include "Object.h"
#include "client_lib/MarginInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Margin; }
class UNO_Margin;

namespace LTXC
{
    namespace ObjectAccess
    {
        class MarginServantImpl : virtual public LTXC::ObjectAccess::MarginServant, virtual public ObjectServantImpl
        {
        public:
            MarginServantImpl(BaseSymbol * ptr);
            virtual ~MarginServantImpl() {}
            virtual LTXC::ObjectAccess::ObjectData Clone(std::string const &);

            virtual AllMarginData GetData(GetDataContext const &);

            virtual void SetShmoo(int32_t Row, const LTXC::Uipc::Object &shmoo);
            virtual void SetShmoo(int32_t Row, const std::string &shmoo);
            virtual void DeleteShmoo(int32_t Row);
            virtual void InsertShmoo(int32_t Row, const LTXC::Uipc::Object &shmoo, IndexOption Option);
            virtual void InsertShmoo(int32_t Row, const std::string &shmoo, IndexOption Option);
            virtual void SwapShmoos(int32_t Row1, int32_t Row2);
            virtual void MoveShmoo(int32_t FromRow, int32_t ToRow, IndexOption Option);
            virtual void SetRowEnable(int32_t Row, bool Enable);
            virtual void SetRowEnableExpression(int32_t Row, const std::string &Expr);
            virtual void SetComment(const std::string &Comment);
            virtual void Execute(const LTXC::Uipc::Object &cb, uint32_t loops);
            
            UTL::Margin & get();

            UNO_Margin * getUNO_Margin();

            std::vector<LTXC::ObjectAccess::ObjectData> GetShmoos();
            void expandChildren(ObjectData &);
        };
    }
}
