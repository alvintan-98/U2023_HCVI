#include <iostream>
#include <cmos_utils_mutex.h>

int main(int argc, char *argv[])
{
  cmos::utilities::mutexCtrl mCtrl;

  mCtrl.access();
  mCtrl.release();

  cmos::utilities::LockIt lock(mCtrl);

  return 0;
}
