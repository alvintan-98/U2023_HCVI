#include "UTL_OA_Shmoo.h"
#include "UNO_Shmoo.h"
namespace UTL
{
    SetupContext::SetupContext() : changed(UNO_Shmoo::SetupByPinContext())
    {
    }
    SetupContext::~SetupContext()
    {
        if (changed) UNO_Shmoo::RestoreByPinContext();
    }
}