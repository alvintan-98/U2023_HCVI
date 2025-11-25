#include <Unison.h>

//#define TRACE_GDT_TEST

void GDT_TestFunction(const PinML& InputPins)
{
  VI.DefineSineWaveform("SineWaveform", InputPins, 2.7 V, 0.3 V, 1 kHz, 0.15, 16, VI_FORCE_V);
  VI.LoadWaveform("SineWaveform");

  VI.DefineRampWaveform ("RampWaveform", InputPins, 1 V, 2.6 V, 16);
  VI.SetWaveformRange("RampWaveform", 3.6);
  VI.LoadWaveform("RampWaveform");

  VI.DefineTriangleWaveform ("TriangleWaveform", InputPins, 0.2 V, 2.7 V, 16);
  VI.SetWaveformRange("TriangleWaveform", 3.6);
  VI.LoadWaveform("TriangleWaveform");

  VI.DefineWaveform ("ArbitraryWaveformVis", InputPins);
  VI.SetWaveformRange("ArbitraryWaveformVis", 3.6);
  unsigned int const samples(16);
  FloatS1D dataS1D(samples);
  RWFloatS1DIter dataS1DItr(dataS1D.Begin());
  for (unsigned int i = 0; i < samples; ++i, ++dataS1DItr) {
    if (i == 0)
      (*dataS1DItr) = -1.0;
    else if (i == 1)
      (*dataS1DItr) = 2.0;
    else if (i == 14)
      (*dataS1DItr) = 0.0;
    else if (i == 15)
      (*dataS1DItr) = -2.0;
    else
      (*dataS1DItr) = -3 + i * (3.0/samples);
  }
  VI.LoadWaveform("ArbitraryWaveformVis", dataS1D);
}
