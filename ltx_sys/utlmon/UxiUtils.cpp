#include "UxiUtils.h"

using namespace std;
using namespace LTXC;

Uxi::TimestampData LTXC::Uxi::createTimestampData()
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return {ts.tv_sec, ts.tv_nsec};
}
