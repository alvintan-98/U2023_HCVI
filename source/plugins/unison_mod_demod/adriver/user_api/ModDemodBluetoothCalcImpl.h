#pragma once
#include <Unison.h>
#include "UTL_ModDemodBaseCalc.h"
#include "UTL_ModDemodSpectrumCalc.h"
#include "ModDemodBaseCalcImpl.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/exception/Exceptions.h"
#include "CalcManager.h"
#include "BufferedData.h"

#include "BluetoothExec.h"
#include "ModDemodBluetoothData.h"

namespace UTL { 
    namespace APPS { 
    
 
class BluetoothCalc::BluetoothCalcImpl : public BaseCalc::Impl
{
    public:
        BluetoothCalcImpl(const StringS &SetupName, const PinM &MeasurePin):
            BaseCalc::Impl(CalcManager::GetCalc<BluetoothExec>(SetupName, MeasurePin, ExecType::Bluetooth))
        {};

        virtual ~BluetoothCalcImpl(){};

        auto setup() -> BluetoothExec*
        {  return static_cast<BluetoothExec*>(BaseCalc::Impl::setup()); }
        

        auto setup() const -> BluetoothExec const*
        {  return static_cast<BluetoothExec const*>(BaseCalc::Impl::setup()); }


        void Prepare() override 
        {
            //Validate configuration
            if(setup()->IsCalcEnabled())
            {
            setup()->Prepare();
            }

        };//Prepare()


    
        virtual StringS1D GetCalcNames() override
        {
            StringS1D BluetoothNames(1);
            BluetoothNames[0]  = setup()->CalcName().c_str();
            
            
            return BluetoothNames;
        }

       
}; //BluetoothCalc

    } //APPS
} //UTL