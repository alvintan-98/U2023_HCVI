/**
 * Spec.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/SpecInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Spec; }
class EVO_Spec;

namespace LTXC
{
    namespace ObjectAccess
    {
        class SpecServantImpl : virtual public LTXC::ObjectAccess::UipcSpecServant, virtual public ObjectServantImpl
        {
        public:
            SpecServantImpl(BaseSymbol* ptr);
            virtual ~SpecServantImpl() {}

            // Get
            virtual LTXC::ObjectAccess::AllSpecData GetData(GetDataContext const & context);
            virtual LTXC::ObjectAccess::SpecMasks GetMasksOfSpec();

            // Set
            void SetCell(int row, int col, const std::string& str);
            void SetActiveMask(const std::string& maskName);
            void SetMask(int row, int ui_col);
            void SetFixedMask(int row, int ui_col);
            void SetMaskForColumn(int ui_col);


            //void AddCategory(int catNum);
            void InsertCategory(int catNum);
            void DeleteCategory(int catNum);
            void RenameCategory(int catNum, const std::string& str);
			void SetActiveCategory(int catNum);
			void InheritFromCategory(const std::string& fromName, const std::string& toName);
			void UninheritFromCategory(const std::string& catInhParName, const std::string& catName);	

            EVO_Spec* GetSpec();
        };
    }
}
