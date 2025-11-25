#include <Unison.h>


IntS InitPowerPins(const PinML& pins)
{
  if (!SYS.DUTBoardPresent())
    std::cout << "Error: DUT board not detected. Power supplies will not turn on. On D10 loadboard, pin A8 must be grounded." << std::endl;
  SYS.EnableDUTPower (pins);  
	return 0;
}

IntS ClearPowerPins(const PinML& pins)
{
  SYS.DisableDUTPower (pins);  
	return 0;
}
