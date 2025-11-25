#pragma once
#include "Object.h"
#include "client_lib/LevelsInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Levels; }
class Levels;

namespace LTXC
{
    namespace ObjectAccess
    {
        class LevelsServantImpl : virtual public LTXC::ObjectAccess::UipcLevelsServant, virtual public ObjectServantImpl
        {
        public:
            LevelsServantImpl(BaseSymbol * ptr);
            virtual ~LevelsServantImpl() {}

            virtual LTXC::ObjectAccess::ObjectData Clone(std::string const &);

            virtual void SetComment(const std::string &Comment);

            // Get
            virtual LTXC::ObjectAccess::AllLevelsData GetData(GetDataContext const &);

            // Set
            void ChangeTitle(int column, const std::string &title);
            void ChangePinGroup(int column, const std::string &pinGroup);
            void SetCell(int column, int cell, const std::string &str);
            void InsertColumn(int column, LEVELS_COL_TYPE colType);
            void InsertColumnWithData(int column, LEVELS_COL_TYPE colType,
                                    const std::string &title, const std::vector<std::string> &strs);
            void DeleteColumn(int column, bool block);
            void PasteColumn(int column, const std::vector<std::string> &strs);
            void CleanColumn(int column);

            void Execute();
            void SetAlwaysExec(const std::string & alwaysExec);

            UTL::Levels & get();
            Levels * getLevels();
        };
    }
}
