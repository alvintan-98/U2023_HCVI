/**
 * WaferDescriptorImpl.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "ubi/WaferDescriptorInterface.h"
#include "BaseSymbolImpl.h"

class EVO_WaferDescriptor;

namespace LTXC
{
    namespace UBI
    {
        class UBIWaferDescriptorImpl : virtual public UBIWaferDescriptorServant, virtual public UBIBaseSymbolImpl
        {
        public:
            UBIWaferDescriptorImpl(BaseSymbol *symbol);
            virtual ~UBIWaferDescriptorImpl();

            virtual AllWaferDescriptorData GetData(GetDataContext &&context) override;
            virtual void SetPoint(int32_t swBin, bool isPass, int32_t hwBin, uint32_t serialNum, int32_t siteNum, std::string &&binName);
            //virtual void SetDiameter(const std::string &diameter);
            //virtual void SetDieXLength(const std::string &length);
            //virtual void SetDieYLength(const std::string &length);
            //virtual void SetOrientation(LTXC::UBI::WaferDirection dir);
            //virtual void SetIndicator(LTXC::UBI::WaferIndicator indicator);
            //virtual void SetNumberOfDie(uint32_t numberOfDie);
            //virtual void SetXCoord1stDie(int32_t xCoord);
            //virtual void SetYCoord1stDie(int32_t yCoord);
            //virtual void SetXPos1stDie(int32_t xPos);
            //virtual void SetYPos1stDie(int32_t yPos);
            //virtual void SetIncXDir(LTXC::UBI::WaferDirection dir);
            //virtual void SetIncYDir(LTXC::UBI::WaferDirection dir);
            //virtual void SetWaferDisplayMode(LTXC::UBI::WaferDisplayMode mode);
            //virtual void SetSiteSensitive(bool isSiteSensitive);
            //virtual void SetIsWafer(bool isWafer);
            //virtual void SetSaveDestination(const std::string &destination);
            //virtual void SetAutosaveEnable(const std::string &autoSaveEnable);

            static Uipc::Servant* CreateWaferDescriptorImpl(BaseSymbol *symbol);
            static Uipc::Servant* CreateWaferDescriptor(const std::string& objectName, const std::string& existingName);

        private:
            EVO_WaferDescriptor* GetWaferDescriptor();
        };
        
    }

}
