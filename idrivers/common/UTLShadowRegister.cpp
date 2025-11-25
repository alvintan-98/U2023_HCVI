/******************************************************************************
 * UTL_SHADOW_REGISTER is a class for shadowing the actual hardware registers.
 ******************************************************************************/

#include "UnisonDriver.h"
#include "UTLShadowRegister.h"

template <typename T>
UTL_SHADOW_REGISTER<T>::UTL_SHADOW_REGISTER(const int numReg) : 
    registers(new T[numReg]),      // create registers array
    dirtyFlags(new bool[numReg]),              // create dirtyFlags array
    numRegisters(numReg)
{
    Init(false); 
}

template <typename T>
UTL_SHADOW_REGISTER<T>::~UTL_SHADOW_REGISTER()
{
    // delete dynamic memory
    if(registers) {
        delete[] registers;
    }
    if(dirtyFlags) {
        delete[] dirtyFlags;
    }
}

// Init leaves all shadow register equal to 0
// and all dirty flags equal to false.
// By default "force" is true which writes the shadow registers to hardware.
template <typename T>
void UTL_SHADOW_REGISTER<T>::Init(const bool force) const
{
    clearRegisters();
    clearAllDirtyFlags();
    // since no registers are dirty, 
    // hardware will only be written if force is true
    UpdateHardware(force); // write to hardware
}

template <typename T>
void UTL_SHADOW_REGISTER<T>::SetRegister(const int regOffset, const T value) const
{
    if( !validateIndex(regOffset) ) {
        return;
    }
    
    // only write new value if it is different from existing value
    if( registers[regOffset] != value ) {
        registers[regOffset] = value;
        // mark this register as dirty so that it will be written to hardware on the next update
        setDirty(regOffset);
    }
}

template <typename T>
T UTL_SHADOW_REGISTER<T>::GetRegister(const int regOffset) const
{
    if( !validateIndex(regOffset) ) {
        return 0;
    }
    
    return registers[regOffset];
}

// If "force" is true then always write the shadow copies to hardware
// otherwise, only write the "dirty" shadow copies to hardware
// by default "force" is false so only "dirty" registers are updated
template <typename T>
void UTL_SHADOW_REGISTER<T>::UpdateHardware(const bool force) const
{
    for(int sw_reg_index = 0; sw_reg_index < numRegisters; sw_reg_index++) {
        if( force || isDirty(sw_reg_index) ) {
            T regValue = GetRegister(sw_reg_index);
            // Write shadow copy to hardware using overidden function provided by user
            // Note: The default HardwareWrite method does nothing
            HardwareWrite(sw_reg_index, regValue);
            // clear the dirty flag after writing hardware
            clearDirty(sw_reg_index);
        }
    }
}

template <typename T>
void UTL_SHADOW_REGISTER<T>::clearRegisters() const
{
    for(int sw_reg_index = 0; sw_reg_index < numRegisters; sw_reg_index++) {
        // don't use SetRegister because that will affect the dirty flags
        registers[sw_reg_index] = 0;
    }
}

template <typename T>
void UTL_SHADOW_REGISTER<T>::clearAllDirtyFlags() const
{
    for(int i = 0; i < numRegisters; i++) {
        dirtyFlags[i] = false;
    }
}

template <typename T>
void UTL_SHADOW_REGISTER<T>::setDirty(const int regOffset) const
{
    dirtyFlags[regOffset] = true;
}

template <typename T>
void UTL_SHADOW_REGISTER<T>::clearDirty(const int regOffset) const
{
    dirtyFlags[regOffset] = false;
}

template <typename T>
bool UTL_SHADOW_REGISTER<T>::isDirty(const int regOffset) const
{
    return dirtyFlags[regOffset];
}

// Validate the index parameter
// Note: only use this for "public" methods. "Private" methods do not require validation.
template <typename T>
bool UTL_SHADOW_REGISTER<T>::validateIndex(const int index) const
{
    if(index < 0 || index >= numRegisters) {
        // the index is out of bounds
        UTL_ErrorValueList values;
        values.push_back( UTL_ErrorValueInfo("Index", IntS(index) ));
        UTL_ReportError( UTL_ERR_PARAMETER_OUT_OF_RANGE,
                "Shadow Register index out of range",   // error string
                NO_SITES,                           // site variable - the site is irrelevant
                values,                             // value list
                __FILE__,                           // file name
                __LINE__);                          // line number
        return false;
    } else {
        return true;
    }
}

// Add other supported types here
template class UTL_SHADOW_REGISTER<unsigned char>;
template class UTL_SHADOW_REGISTER<unsigned int>;

