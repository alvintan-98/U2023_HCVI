#include "Margin.h"
#include "Shmoo.h"
#include "ObjectManager.h"

#include "UTL_OA_Margin.h"
#include "UTL_OA_Shmoo.h"
#include "UTL_OA_Expression.h"

#include "UNO_Margin.h"

#include "EnumSupport.h"

#include <boost/bind.hpp>

namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<MARGIN_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<MarginServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<MARGIN_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) UNO_Margin(name.c_str());
        }

        UTL::Margin & MarginServantImpl::get()
        {
            return cast<UTL::Margin>();
        }

        UNO_Margin * MarginServantImpl::getUNO_Margin()
        {
            UNO_Margin * margin = static_cast<UNO_Margin*>(getBaseSymbol());
            if (!margin)
                throw std::runtime_error("Invalid object");
            return margin;
        }

        MarginServantImpl::MarginServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }
        ObjectData MarginServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);

            auto * ptr = getUNO_Margin();

            auto * clone = new(BASE_SHMINFO) UNO_Margin(*ptr);
            clone->Rename(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");
            return data->first;
        }
        namespace
        {           
            std::vector<MarginRow> GetShmooVector(UNO_Margin const * ptr, UTL::Margin const & obj, GetDataContext const & context)
            {
                std::vector<MarginRow> ret;

                auto count = obj.GetNumberOfRows();
                ret.reserve(count);

                for(decltype(count) it = 0; it < count; ++it)
                {
                    UTL::Shmoo shmoo = obj.GetShmoo(it);

                    if (!shmoo.Valid())
                        throw std::runtime_error("Margin has invalid Shmoo");

                    if (!shmoo.GetName().Length())
                        throw std::runtime_error("Margin has anonymous Shmoo");

                    auto shmooData = ObjectManagerServantImpl::instance()->serve(shmoo);

                    bool enabled = obj.GetRowEnable(it);

                    Expr * enableExpr = ptr->GetEnable(it);

                    ret.push_back(MarginRow{
                        shmooData,
                        ptr->GetRowId(it),
                        enabled,
                        GetExpressionValues(enableExpr,context)
                    });

                }

                return ret;
            }
        }

        AllMarginData MarginServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = getUNO_Margin();
            auto & obj = get();

            AllMarginData ret = AllMarginData();

            ret.Name = obj.GetName().operator const char *();
            
            ret.Comment = obj.GetComment().operator const char *();

            ret.Rows = GetShmooVector(ptr, obj, context);
            
            ret.TransactionId = ptr->GetTransactionId();

            return ret;
        }

        void MarginServantImpl::SetShmoo(int32_t Row, const LTXC::Uipc::Object &Shmoo)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(Shmoo.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid Shmoo");

            auto shmoo = dynamic_cast<ShmooServantImpl*>(servant.get());
            if (!shmoo)
                throw std::runtime_error("Invalid Shmoo");

            SetProcessTypeAsUI ui;
            obj.SetShmoo(Row, shmoo->get());
        }
        void MarginServantImpl::SetShmoo(int32_t Row, const std::string &Shmoo)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();

            UTL::Shmoo shmoo(UTL::Shmoo::Find(Shmoo.c_str()));
            if (!shmoo.Valid())
                throw std::runtime_error("Invalid Shmoo");
            
            SetProcessTypeAsUI ui;
            obj.SetShmoo(Row, shmoo);
        }
        void MarginServantImpl::DeleteShmoo(int32_t Row)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            auto * margin = getUNO_Margin();

            SetProcessTypeAsUI ui;
            margin->DeleteRow(Row);
        }

        void MarginServantImpl::InsertShmoo(int32_t Row, const LTXC::Uipc::Object &Shmoo, IndexOption Option)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            auto * margin = getUNO_Margin();

            std::shared_ptr<LTXC::Uipc::Servant> servant = uipcGetServer()->getServant(Shmoo.uipcGetObjectId());
            if (!servant)
                throw std::runtime_error("Invalid Shmoo");

            auto shmoo = dynamic_cast<ShmooServantImpl*>(servant.get());
            if (!shmoo)
                throw std::runtime_error("Invalid Shmoo");
            
            auto shmooPtr = shmoo->getUNO_Shmoo();
            if (!shmooPtr)
                throw std::runtime_error("Invalid Shmoo");

            SetProcessTypeAsUI ui;
            margin->InsertShmoo(Row, shmooPtr, Option == BEFORE);
        }
        void MarginServantImpl::InsertShmoo(int32_t Row, const std::string &Shmoo, IndexOption Option)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            auto * margin = getUNO_Margin();

            UTL::Shmoo shmoo(UTL::Shmoo::Find(Shmoo.c_str()));
            if (!shmoo.Valid())
                throw std::runtime_error("Invalid Shmoo");

            UNO_Shmoo * shmooPtr = static_cast<UNO_Shmoo*>(GetBaseSymbolFromObject(shmoo));
            if (!shmooPtr)
                throw std::runtime_error("Invalid Shmoo");

            SetProcessTypeAsUI ui;
            margin->InsertShmoo(Row, shmooPtr, Option == BEFORE);
        }
        void MarginServantImpl::SwapShmoos(int32_t Row1, int32_t Row2)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            if (Row1 == Row2)
                return;

            auto * margin = getUNO_Margin();

            SetProcessTypeAsUI ui;
            margin->SwapShmoos(Row1,Row2);
        }
        void MarginServantImpl::MoveShmoo(int32_t FromRow, int32_t ToRow, IndexOption Option)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * margin = getUNO_Margin();

            SetProcessTypeAsUI ui;
            margin->MoveShmoo(FromRow, ToRow, Option == BEFORE);
        }

        void MarginServantImpl::SetRowEnable(int32_t Row, bool Enable)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetRowEnable(Row,Enable);
        }
        void MarginServantImpl::SetRowEnableExpression(int32_t Row, const std::string &Expr)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * margin = getUNO_Margin();
            
            int numRows = margin->GetNumRows();
            if (Row < 0 || Row >= numRows)
                throw std::runtime_error("Invalid row");

            SetProcessTypeAsUI ui;
            margin->SetEnable(Row, Expr.c_str());
        }
        void MarginServantImpl::SetComment(const std::string &Comment)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            obj.SetComment(Comment.c_str());
        }
        std::vector<ObjectData> MarginServantImpl::GetShmoos()
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto const & obj = get();

            std::vector<ObjectData> ret;
            auto count = obj.GetNumberOfRows();
            ret.reserve(count);
            for(decltype(count) it = 0; it < count; ++it)
            {
                UTL::Shmoo shmoo = obj.GetShmoo(it);
                if (shmoo.Valid() && shmoo.GetName().Length())
                    ret.push_back(ObjectManagerServantImpl::instance()->serve(shmoo));
            }

            return ret;
        }
        void MarginServantImpl::expandChildren(ObjectData & data)
        {
            data.children = std::move(GetShmoos());
        }
    }
}
