#pragma once 

#include "UTL_ModDemodBluetoothResults.h"
#include "ModDemodBaseResultsImpl.h"
#include "BluetoothExec.h"
#include "CalcManager.h"
#include "BufferedData.h"

namespace UTL {
    namespace APPS {

class BluetoothResults::BluetoothResultsImpl : public BaseResults::ResultsImpl
{
    public:
    BluetoothResultsImpl(const StringS &SetupName, const PinM &MeasurePin)
           : BaseResults::ResultsImpl(CalcManager::GetExistingCalc<BluetoothExec>(SetupName, MeasurePin, ExecType::Bluetooth))
        //    , m_specResults(SetupName+BLUETOOTH_SPEC_TAG, MeasurePin)
           {};
           
    auto setup() -> BluetoothExec*
    {  return static_cast<BluetoothExec*>(BaseResults::ResultsImpl::setup()); }
    
    auto setup() const -> BluetoothExec const*
    {  return static_cast<BluetoothExec const*>(BaseResults::ResultsImpl::setup()); }
    
    // SpectrumResults m_specResults;

    void checkCalcSync();


    // //Set
    void setdFxMaxValuesTemp(FloatM2D input){m_dFxMaxValuesTemp = input;};
    void setdFxMaxValuesTempBool(BoolS input){m_dFxMaxValuesTempBool = input;};
    
    void setdFxMaxNumValuesPerBurstTemp(UnsignedM1D input){m_dFxMaxNumValuesPerBurstTemp = input;};
    void setdFxMaxNumValuesPerBurstTempBool(BoolS input){m_dFxMaxNumValuesPerBurstTempBool = input;};
    
    void setPacketTypeTemp(UnsignedM1D input){m_PacketTypeTemp = input;};
    void setPacketTypeTempBool(BoolS input){m_PacketTypeTempBool = input;};
    
    void setcalcIsDoneTemp(BoolM input){m_calcIsDoneTemp = input;};
    void setcalcIsDoneTempBool(BoolS input){m_calcIsDoneTempBool = input;};
    
    void setFnTemp(FloatM2D input){m_FnTemp = input;};
    void setFnTempBool(BoolS input){m_FnTempBool = input;};

    void setNumBurstsAnalyzedTemp(UnsignedM input){m_numBurstsAnalyzedTemp = input;};
    void setNumBurstsAnalyzedTempBool(BoolS input){m_numBurstsAnalyzedTempBool = input;};
    

    // //Get
    FloatM2D getdFxMaxValuesTemp() const {return m_dFxMaxValuesTemp;};
    BoolS getdFxMaxValuesTempBool() const {return m_dFxMaxValuesTempBool;};
    
    UnsignedM1D getdFxMaxNumValuesPerBurstTemp() const {return m_dFxMaxNumValuesPerBurstTemp;};
    BoolS getdFxMaxNumValuesPerBurstTempBool() const {return m_dFxMaxNumValuesPerBurstTempBool;};
    
    UnsignedM1D getPacketTypeTemp() const {return m_PacketTypeTemp;};
    BoolS getPacketTypeTempBool() const {return m_PacketTypeTempBool;};
    
    BoolM getcalcIsDoneTemp() const {return m_calcIsDoneTemp;};
    BoolS getcalcIsDoneTempBool() const {return m_calcIsDoneTempBool;};
    
    FloatM2D getFnTemp() const {return m_FnTemp;};
    BoolS getFnTempBool() const {return m_FnTempBool;};

    UnsignedM getNumBurstsAnalyzedTemp() const {return m_numBurstsAnalyzedTemp;};
    BoolS getNumBurstsAnalyzedTempBool() const {return m_numBurstsAnalyzedTempBool;};
    

    FloatM DemodGetMaxdFx(int pduType, const BluetoothResults& bluetoothResult) ;
    FloatM DemodGetMindFx(int pduType, const BluetoothResults& bluetoothResult) ;

    FloatM1D DemodGetDemodSignalImpl(const BluetoothResults& bluetoothResult) ;
    FloatM1D DemodGetDemodSignalDataStruc(const BluetoothResults& bluetoothResult) ;

    FloatM1D DemodGetFxCcfDataStruc(const BluetoothResults& bluetoothResult);
    
    FloatM1D DemodGetdFxMaxValuesImpl(const BluetoothResults& bluetoothResult) const;
    FloatM1D DemodGetdFxMaxValuesDataStruc(const BluetoothResults& bluetoothResult) const;

    FloatM1D DemodGetFnImpl(const BluetoothResults& bluetoothResult) ;
    FloatM1D DemodGetFnDataStruc(const BluetoothResults& bluetoothResult) ;

    FloatM1D DemodGetDriftPer50usImpl(const BluetoothResults& bluetoothResult) ;
    FloatM1D DemodGetDriftPer50usDataStruc(const BluetoothResults& bluetoothResult) ;

    FloatM1D DemodGetFxCcfImpl(const BluetoothResults& bluetoothResult);

    private:
        BoolM m_calcIsDoneTemp;
        BoolS m_calcIsDoneTempBool = false;

        UnsignedM1D m_PacketTypeTemp;
        BoolS m_PacketTypeTempBool = false;

        FloatM2D m_FnTemp;
        BoolS m_FnTempBool = false;

        FloatM2D m_dFxMaxValuesTemp;
        BoolS m_dFxMaxValuesTempBool = false;
        
        UnsignedM1D m_dFxMaxNumValuesPerBurstTemp;
        BoolS m_dFxMaxNumValuesPerBurstTempBool = false;
        
        UnsignedM m_numBurstsAnalyzedTemp;
        BoolS m_numBurstsAnalyzedTempBool = false;

        int m_resultsCalcSerialNumber = 0;

    };// BluetoothResults::BluetoothResultsImpl
      

    } // APPS
}// UTL