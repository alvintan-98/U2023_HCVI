#include "rf_lb_thor.h"
#include "support_lib/rf/rfAutoCal_Info.h"

using namespace RFS;

LB_THOR::LB_THOR() :
    _dio(), _factors(NULL), _info(NULL), _switches(NULL)
{
    // intentionally left blank
}

void LB_THOR::Connect()
{
    if(_info)
    {
        _info->Close();
        delete _info;
        _info = NULL;
    }
    _info = new AutoCal_Info;
        
    if(_switches)
    {
        _switches->StoreContactCounts();
        delete _switches;
        _switches = NULL;
    }
    _switches = new LB_THOR_SWITCHES;

    _info->Open("/media/RFHPAUTOLB/");
    _switches->Init(_dio, *_info);
    _switches->LoadContactCounts();
    
    if(_factors) {
        delete _factors;
        _factors = NULL;
    }
    _factors = new THOR_FACTORS;
    _factors->Init("/media/RFHPAUTOLB/");
}

bool LB_THOR::Close()
{
    if((!_switches) && (!_info) && (!_factors)) {
        return true;
    }

    _dio.Close();

    
    if(_switches)
    {
        _switches->StoreContactCounts();
        delete _switches;
        _switches = NULL;
    }
    if(_info)
    {
        _info->Close();
        delete _info;
        _info = NULL;
    }
    if(_factors)
    {
        delete _factors;
        _factors = NULL;
    }
    std::cout << "Thor Adapter Loadboard Closed" << std::endl;
    
    return true;
}

LB_THOR::~LB_THOR()
{
    Close(); // Make sure switches are updated and INFO is closed (in case of DCV abort)

    if(_switches)
    {
        delete _switches;
        _switches = NULL;
    }

    if(_info) {
        delete _info;
        _info = NULL;
    }
        
    if(_factors) {
        delete _factors;
        _factors = NULL;
    }
}
