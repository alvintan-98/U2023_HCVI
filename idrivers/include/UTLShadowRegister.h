/******************************************************************************
 * UTL_SHADOW_REGISTER is a class for shadowing the actual hardware registers.
 *
 * The purpose is to enhance performance.
 * All reads are done from the shadow copies rather than the actual hardware.
 * The hardware writes are done after all the individual bits have been changed.
 * Dirty flags are used to determine when individual HW registers need updating.
 * These dirty flags are updated automatically whenever the shadow copy changes,
 * and cleared once the results have been written to hardware.
 *
 * Notes:
 * This is Abstract Base Class and therefore cannot be instantiated.
 * The user must override the HardwareWrite() virtual method.
 * This is a template class to allow for different size registers.
 * Use the typedefs provided for the supported types.
 * The supported types are also found in UTLShadowRegister.cpp.
******************************************************************************/

template <typename T>
class UTL_SHADOW_REGISTER {
private:
    const int numRegisters;
    T * const registers;
    bool * const dirtyFlags;
    void clearRegisters() const;
    void clearAllDirtyFlags() const;
    void setDirty(const int regOffset) const;
    void clearDirty(const int regOffset) const;
    bool isDirty(const int regOffset) const;
    bool validateIndex(const int index) const;
protected:
    // HardwareWrite() is a pure virtual method, making this an abstract class
    virtual void HardwareWrite(const int sw_reg_index, const T regValue) const = 0; 
public:
    UTL_SHADOW_REGISTER(const int numRegisters);
    virtual ~UTL_SHADOW_REGISTER();
    void Init(const bool force = true) const;
    void SetRegister(const int regOffset, const T value) const;
    T GetRegister(const int regOffset) const;
    void UpdateHardware(const bool force = false) const;
};

// typedefs for supported class types
typedef UTL_SHADOW_REGISTER<unsigned char> UTL_SHADOW_REGISTER_UCHAR;
typedef UTL_SHADOW_REGISTER<unsigned int> UTL_SHADOW_REGISTER_UINT;

// Note: 
// To add more types, add them to the typedefs above
// and to the list of supported types in UTLShadowRegister.cpp
