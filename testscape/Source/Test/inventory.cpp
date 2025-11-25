#include "../Core/SolarisPort/TestExec.h"
#include "dir.h"
main ()
{
  EnvisionSetCalibrationDir(STI_CAL_DIR);
  EnvisionSetPatternDir(STI_PATTERN_DIR);
  SystemStartup();
//  Sba::SetTIP (TRUE);
//  Sba::SetTIP (FALSE);
  
 // SbiClose ();
  SystemShutdown();
  return 0;
}
