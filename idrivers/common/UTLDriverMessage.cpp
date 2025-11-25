#include "dev/UTLDriverMessage.h"
#include "dev/UTLDriverManager.h"

void UTL_DRIVER_MESSAGE::Send()
{
    UTL_DRIVER_MANAGER::GetDriverManager()->BroadcastMessage(*this);
} 
