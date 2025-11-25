#include <Unison.h>
extern BoolS CadLib_GetExpr(StringS MyExpr, BasicVar& MyVar,UnsignedS& status);

// generic cadence functions not coded yet:
extern UnsignedSL CadLib_InventoryAllChans (StringS instrument);
extern UnsignedSL CadLib_List (UnsignedSL mylist);
extern UnsignedSL CadLib_CpsPtc (PinML my_pins);
extern UnsignedSL CadLib_HcoviPtc (PinML my_pins);
extern BoolS CadLib_GetTestPins (TMResultM rtnrslt, PinML my_pins);
