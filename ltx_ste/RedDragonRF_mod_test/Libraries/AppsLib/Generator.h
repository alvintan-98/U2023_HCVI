#include <Unison.h>
#include "GpibIDriver.h"
#include "IDriver.h"

void Generator_Reset (IntS GpibAddr);
void Generator_Set_RF_State(IntS GpibAddr, BoolS RFState);
void Generator_Set_Ref(IntS GpibAddr, BoolS Ref_10MHz);	 	// True = Internal
															// False = External
void Generator_Set_Freq(IntS GpibAddr, FloatS Freq);
void Generator_Set_Level(IntS GpibAddr, FloatS Level);

