#ifndef INCLUDE_INSTRUMENTWAVEFORMDEFS_H_HEADER_INCLUDED_BC7F8C7B
#define INCLUDE_INSTRUMENTWAVEFORMDEFS_H_HEADER_INCLUDED_BC7F8C7B

namespace InstrumentWaveformDefs
{

    // A type definition that establishes a standard type for instrument
    // waveform handles...
    //##ModelId=43801DC703AC
    typedef unsigned long long WaveformId;

    // A special waveform id value that represents an invalid waveform id...
    static const WaveformId InvalidWaveformId = static_cast<WaveformId>(~0);

} // namespace InstrumentWaveformDefs

#endif /* INCLUDE_INSTRUMENTWAVEFORMDEFS_H_HEADER_INCLUDED_BC7F8C7B */

