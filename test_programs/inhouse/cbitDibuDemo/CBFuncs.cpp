#include <Unison.h>
#include <unistd.h>
#include <sys/time.h>

TMResultM SetupCBITs(const PinML Pins, const IntM Values, const FloatS Delay)
{
  CBIT.Set(Pins, Values);
  usleep((unsigned)(Delay * 1e6));

  BoolM1D statusgb = CBIT.GetBooleanStatus(Pins);
  BoolM1D statusrb;
  CBIT.ReadBooleanStatus(Pins, statusrb, statusgb);
  if (!(statusgb == statusrb))
    std::cout << "FAIL Get/ReadBooleanStatus : boolean  status get is "
              << statusgb << " vs. read is " << statusrb << std::endl;

  UnsignedM statusgi = CBIT.GetUnsignedStatus(Pins);
  UnsignedM statusri;
  CBIT.ReadUnsignedStatus(Pins, statusri, statusgi);
  if (!(statusgi == statusri))
    std::cout << "FAIL Get/ReadUnsignedStatus: unsigned status get is "
              << statusgi << " vs. read is " << statusri << std::endl;
  return TM_PASS;
}

TMResultM BackAndForth(const PinML Pins, const IntS Loops, const FloatS Delay)
{
  int npins = Pins.GetNumPins();

  for (int ii = 0; ii < Loops; ++ii) {
    int bit = 0;
    for (bit = 0; bit < npins; ++bit) {
      UnsignedM Val = 1 << bit;
      CBIT.Set(Pins, Val);
      usleep((unsigned)(Delay * 1e6));
    }
    for (bit = npins - 2; bit >= 0; --bit) {
      UnsignedM Val = 1 << bit;
      CBIT.Set(Pins, Val);
      usleep((unsigned)(Delay * 1e6));	
    }
  }
  return TM_PASS;
}
