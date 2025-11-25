#include <fstream>
#include <Unison.h>


IntS onstart()
{
    std::ofstream file("output.txt", std::ofstream::app);
    file << "onstart" << std::endl;

    PinM DP("DP");
    FloatM v(0V);

    DIGITAL.Connect         (DP,DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState   (DP,DIGITAL_DRV_STATE_HIGH);

    std::cout << "Vih : " << DIGITAL.GetVih(DP) << std::endl;
    file << "Vih : " << DIGITAL.GetVih(DP) << std::endl;

    VI.Force                (DP,VI_FORCE_I,0nA,1uA,3V,3V,-0.5V,UTL_VOID);
    VI.Connect              (DP,VI_TO_DUT,VI_MODE_LOCAL);
    VI.MeasureVAverage      (DP,v,v);

    VI.Disconnect           (DP);
    DIGITAL.Disconnect      (DP,DIGITAL_DCL_TO_DUT);

    std::cout << "Vih : " << DIGITAL.GetVih(DP) << std::endl;
    std::cout << "VM  : " << v << std::endl;

    file << "Vih : " << DIGITAL.GetVih(DP) << std::endl;
    file << "VM  : " << v << std::endl;

    return 0;
}
