#include <Unison.h>

void TestText(const StringS Txt)
{
    DLOG.Text(Txt);
}

void DebugText(const StringS Txt)
{
    DLOG.DebugText(Txt);
}

TMResultM TestValueSF(const PinML &Pins, const FloatM &Val, const FloatM &Low, const FloatM &High, const StringS &Units, const StringS &DLComment, const StringS &FailBin, const IntS &MinorId, const BoolS &Ena)
{
    ExpectedResultS ex(((Ena != UTL_VOID) && (Ena == false)) ? ER_FAIL : ER_PASS);
    return DLOG.Value(Pins, Val, Low, High, Units, DLComment, FailBin, UTL_VOID, MinorId, ex);
}

TMResultM TestValueSI(const PinML Pins, const IntM Val, const IntM Low, const IntM High, const StringS Units, const StringS DLComment, const StringS FailBin, const IntS MinorId, const BoolS Ena)
{
    ExpectedResultS ex(((Ena != UTL_VOID) && (Ena == false)) ? ER_FAIL : ER_PASS);
    return DLOG.Value(Pins, Val, Low, High, Units, DLComment, FailBin, UTL_VOID, MinorId, ex);
}

TMResultM TestValueSU(const PinML Pins, const UnsignedM Val, const UnsignedM Low, const UnsignedM High, const StringS Units, const StringS DLComment, const StringS FailBin, const IntS MinorId, const BoolS Ena)
{
    ExpectedResultS ex(((Ena != UTL_VOID) && (Ena == false)) ? ER_FAIL : ER_PASS);
    return DLOG.Value(Pins, Val, Low, High, Units, DLComment, FailBin, UTL_VOID, MinorId, ex);
}

TMResultM TestValueMF(const PinML Pins, const FloatM1D Val, const FloatM1D Low, const FloatM1D High, const StringS Units, const StringS DLComment, const StringS FailBin, const IntS MinorId, const BoolS Ena)
{
    ExpectedResultS ex(((Ena != UTL_VOID) && (Ena == false)) ? ER_FAIL : ER_PASS);
    return DLOG.Value(Pins, Val, Low, High, Units, DLComment, FailBin, UTL_VOID, MinorId, ex);
}

TMResultM TestValueMI(const PinML Pins, const IntM1D Val, const IntM1D Low, const IntM1D High, const StringS Units, const StringS DLComment, StringS FailBin, const IntS MinorId, const BoolS Ena)
{
    ExpectedResultS ex(((Ena != UTL_VOID) && (Ena == false)) ? ER_FAIL : ER_PASS);
    return DLOG.Value(Pins, Val, Low, High, Units, DLComment, FailBin, UTL_VOID, MinorId, ex);
}

TMResultM TestValueMU(const PinML Pins, const UnsignedM1D Val, const UnsignedM1D Low, const UnsignedM1D High, const StringS Units, const StringS DLComment, StringS FailBin, const IntS MinorId, const BoolS Ena)
{
    ExpectedResultS ex(((Ena != UTL_VOID) && (Ena == false)) ? ER_FAIL : ER_PASS);
    return DLOG.Value(Pins, Val, Low, High, Units, DLComment, FailBin, UTL_VOID, MinorId, ex);
}

void FGeneric(const FloatS SV, const FloatM MV, const FloatS1D S1DV, const FloatM1D M1DV, const PinML Pins)
{
    ArrayOfBasicVar Arr(5);
    Arr[0] = SV;
    Arr[1] = MV;
    Arr[2] = S1DV;
    Arr[3] = M1DV;
    Arr[4] = Pins;
    DLOG.Generic(Arr);
}
 
void IGeneric(const IntS SV, const IntM MV, const IntS1D S1DV, const IntM1D M1DV, const PinML Pins)
{
    ArrayOfBasicVar Arr(5);
    Arr[0] = SV;
    Arr[1] = MV;
    Arr[2] = S1DV;
    Arr[3] = M1DV;
    Arr[4] = Pins;
    DLOG.Generic(Arr);
}
 
void UGeneric(const UnsignedS SV, const UnsignedM MV, const UnsignedS1D S1DV, const UnsignedM1D M1DV, const PinML Pins)
{
    ArrayOfBasicVar Arr(5);
    Arr[0] = SV;
    Arr[1] = MV;
    Arr[2] = S1DV;
    Arr[3] = M1DV;
    Arr[4] = Pins;
    DLOG.Generic(Arr);
}
 
