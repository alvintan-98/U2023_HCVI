#include <Unison.h>
#include <stdio.h>

void  dummy_test_func(const IntS &NumTests, const Bin &FailBin)
{
  int  num_tests = NumTests.Valid() ? NumTests.GetScalarValue() : 100;
  FloatM  meas_value;
  FloatM  lower_limit;
  FloatM  upper_limit;
  StringS  test_name;
  StringS  units("V");

  SiteIter  site_iter = ActiveSites.Begin();
  for (int i = 0; i < num_tests; ++i)
  {
    FloatM  meas_value = i;
    FloatM  lower_limit = meas_value - 0.5;
    FloatM  upper_limit = meas_value + 0.5;
    for (site_iter.Begin(); !site_iter.End(); ++site_iter)
    {
      meas_value[*site_iter] += (MATH.Rnd() - 0.5) * 0.1;
    }
    char text[1000];
    snprintf(text, sizeof(text),
	     "DummyTest__%d",
	     i);
    test_name = text;
    DLOG.Value(meas_value, lower_limit, upper_limit, units, test_name,
	       FailBin.GetName(), UTL_VOID, i);
  }
}
