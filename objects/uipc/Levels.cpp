#include <sstream>
#include <string>
#include "Levels.h"
#include "UTL_OA_Levels.h"
#include "Levels.hxx"
#include "symtab.hxx"
#include "EnumSupport.h"
#include "UTL_OA_Expression.h"
#include "UTL_OA_Parameter.h"
#include "symtab.hxx"
#include "EVO_ExprVariance.hxx"
#include "Events.h"
#include <GhostExec.hxx> // EV_Command(...)
#include <boost/bind.hpp>


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<LEVELS_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<LevelsServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<LEVELS_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) Levels(name.c_str());
        }

        LEVELS_COL_TYPE ConvertType(LevelsColumnType type)
        {
            switch (type)
            {
                case evDigitalType:
                    return DIGITAL_COLUMN;
                case evSeqPowerType:
                    return SEQ_POWER_COLUMN;
                case evDCTestType:
                    return DCTEST_COLUMN;
                case evDCRefType:
                    return VI_COLUMN;
                case evSerDesType:
                    return SERDES_COLUMN;
                case evCalibrationType:
                    return DIGITAL_CAL_COLUMN;

                default: break;
            }
            throw std::runtime_error("Unknown LevelsColumnType value");
        }

        LevelsColumnType ConvertType(LEVELS_COL_TYPE type)
        {
            switch (type)
            {
                case DIGITAL_COLUMN:
                    return evDigitalType;
                case SEQ_POWER_COLUMN:
                    return evSeqPowerType;
                case DCTEST_COLUMN:
                    return evDCTestType;
                case VI_COLUMN:
                    return evDCRefType;
                case SERDES_COLUMN:
                    return evSerDesType;
                case DIGITAL_CAL_COLUMN:
                    return evCalibrationType;

                default: break;
            }
            throw std::runtime_error("Unknown LEVELS_COL_TYPE value");
        }

        LevelsServantImpl::LevelsServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }

        ObjectData LevelsServantImpl::Clone(std::string const & name)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            if (!IsValidObjectName(name))
                throw std::runtime_error(std::string("Object with that name already exists: ") + name);
            
            Levels * ptr = getLevels();

            Levels * clone = new(BASE_SHMINFO) Levels(*ptr);
            clone->Rename(name.c_str());

            auto data = GetObjectData(*uipcGetServer(), clone);
            if (!data)
                throw std::runtime_error("Failed to clone object");
            return data->first;
        }

        void LevelsServantImpl::SetComment(const std::string &Comment)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto & obj = get();
            SetProcessTypeAsUI ui;
            //obj.SetComment(Comment.c_str());
        }

        AllLevelsData LevelsServantImpl::GetData(GetDataContext const & context)
        {
            AllLevelsData data = AllLevelsData();

            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * levels = getLevels();

            SetProcessTypeAsUI ui;

            int numColumns = levels->GetNumOfColumns();
            data.values.resize(numColumns);
            for (int colNum = 0; colNum < numColumns; ++colNum)
            {
                LevelsColumn *levelsCol = levels->GetColumn(colNum);
                if(!levelsCol)
                    throw std::runtime_error("Invalid LevelsColumn");

                LevelsColData &levelsColData = data.values[colNum];

                levelsColData.type = ConvertType(levelsCol->GetColumnType());
                levelsColData.title = levelsCol->GetTitle()?:"";
                levelsColData.pinGroup = levelsCol->GetPinGroupStr()?:"";

                int numItems = levelsCol->NumLabels();
                levelsColData.items.resize(numItems);
                for (int itemNum = 0; itemNum < numItems; ++itemNum)
                {
                    LevelsColItem &colItem = levelsColData.items[itemNum];
                    colItem.label = levelsCol->GetLabel(itemNum)?:"";

                    const Expr *cellExpr = levelsCol->GetCell(itemNum);
                    if (cellExpr)
                    {
                        // TBD
                        //Expr::SetDisplaySite(ConvertSite(displaySite));
                        //
                        colItem.value = GetExpressionValues(cellExpr, context);
                    }
                }
            }

            const Expr *alwaysExecExpr = levels->GetAlwaysExecExpr();
            data.alwaysExec = GetExpressionValues(alwaysExecExpr, context);

            data.Name = levels->GetName() ? : "";
            data.Comment = levels->GetComment() ? : "";
            // NOTE!! Transaction ID must be set last as Get methods aren't always const,
            // especially where Expressions are concerned.
            data.TransactionId = levels->GetTransactionId();

            return data;
        }

        void LevelsServantImpl::ChangeTitle(int column, const std::string &title)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * levels = getLevels();

            if(!levels->GetColumn(column))
                throw std::runtime_error("Invalid LevelsColumn");

            SetProcessTypeAsUI ui;
            if(!levels->ChangeColumn(column, title.c_str()))
                throw std::runtime_error("Column wth given name allready exist or an invalid name was given.");
        }

        void LevelsServantImpl::ChangePinGroup(int column, const std::string &pinGroup)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * levels = getLevels();

            if(!levels->GetColumn(column))
                throw std::runtime_error("Invalid LevelsColumn");

            SetProcessTypeAsUI ui;
            levels->ChangePinGroup(column, pinGroup.c_str());
        }

        void LevelsServantImpl::SetCell(int column, int cell, const std::string &str)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * levels = getLevels();

            if(!levels->GetColumn(column))
                throw std::runtime_error("Invalid LevelsColumn");

            SetProcessTypeAsUI ui;
            levels->SetCell(column, cell, str.c_str());
        }

        void LevelsServantImpl::InsertColumn(int column, LEVELS_COL_TYPE colType)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * levels = getLevels();

            SetProcessTypeAsUI ui;
            levels->InsertColumn(column, ConvertType(colType));
        }

        void LevelsServantImpl::DeleteColumn(int column, bool block)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * levels = getLevels();

            if(!levels->GetColumn(column))
                throw std::runtime_error("Invalid LevelsColumn");

            SetProcessTypeAsUI ui;
            if (block) // remove columns block (of the same type)
            {
                LevelsColumnType type = levels->GetColumnType(column);
                while(levels->DeleteColumn(column) && block && type == levels->GetColumnType(column));
            }
            else // remove only one column
            {
                levels->DeleteColumn(column);
            }
        }

        void LevelsServantImpl::PasteColumn(int column, const std::vector<std::string> &strs)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * levels = getLevels();

            if(!levels->GetColumn(column))
                throw std::runtime_error("Invalid LevelsColumn");

            // (-1) exclude pingroup
            if (levels->GetColumn(column)->NumLabels() != (strs.size() - 1))
                throw std::runtime_error("Not correct vector size for paste operation");

            SetProcessTypeAsUI ui;

            auto it = strs.begin();
            levels->ChangePinGroup(column, (*it).c_str()); ++it; // pingroup

            for(int cell = 0; it != strs.end(); ++it, ++cell)
                levels->SetCell(column, cell, (*it).c_str());
        }

        void LevelsServantImpl::CleanColumn(int column)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * levels = getLevels();

            if(!levels->GetColumn(column))
                throw std::runtime_error("Invalid LevelsColumn");

            SetProcessTypeAsUI ui;
            levels->ChangePinGroup(column, "");

            int size = levels->GetColumn(column)->NumLabels();
            for(int cell = 0; cell < size; ++cell)
                levels->SetCell(column, cell, "");
        }

        void LevelsServantImpl::Execute()
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            auto * levels = getLevels();
            SetProcessTypeAsUI ui;
            EV_Command (EXEC_OBJECT, *levels);
        }

        void LevelsServantImpl::SetAlwaysExec(const std::string & alwaysExec)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * levels = getLevels();

            SetProcessTypeAsUI ui;
            levels->SetAlwaysExec(alwaysExec.c_str());
        }

        void LevelsServantImpl::InsertColumnWithData(int column, LEVELS_COL_TYPE colType,
                                                  const std::string &title, const std::vector<std::string> &strs)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * levels = getLevels();

            SetProcessTypeAsUI ui;

            levels->InsertColumn(column, ConvertType(colType));

            auto it = strs.begin();
            levels->ChangePinGroup(column, (*it).c_str()); ++it; // pingroup

            for(int cell = 0; it != strs.end(); ++it, ++cell)
                levels->SetCell(column, cell, (*it).c_str());

            levels->ChangeColumn(column, title.c_str());
        }

        UTL::Levels & LevelsServantImpl::get()
        {
            return cast<UTL::Levels>();
        }

        Levels * LevelsServantImpl::getLevels()
        {
            Levels * levels = static_cast<Levels*>(getBaseSymbol());
            if (!levels)
                throw std::runtime_error("Invalid object");
            return levels;
        }
    }
}
