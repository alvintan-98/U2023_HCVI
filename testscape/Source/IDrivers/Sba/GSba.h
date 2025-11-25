// ========================================================================= 
// Class that holds the the DLL specific - globle OVI stuff.
// ========================================================================= 

// Date     Revision Label    Engineers Name    Description of Change
// ======   ================  =================  =====================================================================
// 092805   R14.0.0           McFarland          SPR #100684 - Added FX1 so SSBA checker can test 48 v supply.

#ifndef GSba_H
#define GSba_H

typedef enum _POWER_SUPPLY
    {	
    	POWER_SUPPLY_3P3V = 0,
    	POWER_SUPPLY_P5V,
    	POWER_SUPPLY_M5V,
    	POWER_SUPPLY_M20V,
    	POWER_SUPPLY_P20V,
    	POWER_SUPPLY_M15V,
    	POWER_SUPPLY_P15V,
    	POWER_SUPPLY_P12V,
    	POWER_SUPPLY_SV,
    	POWER_SUPPLY_ABI,
    	POWER_SUPPLY_P1V_PLX,
    	POWER_SUPPLY_1P1V,
    	POWER_SUPPLY_1P2V_PLX,
    	POWER_SUPPLY_1P5V,
    	POWER_SUPPLY_2P5V,
    	POWER_SUPPLY_P15V_RF,
    	POWER_SUPPLY_M15V_RF,
    	POWER_SUPPLY_P48V			// SPR #100684, was POWER_SUPPLY_SPARE
    }   POWER_SUPPLY;

#endif
