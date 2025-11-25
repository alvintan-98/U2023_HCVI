#pragma once
#include <map>
#include <array>
#include "support_lib/gx_digital/waveform_compile/GX_WFCompiler.h"

namespace LTXC {
    class GXModesCacheContainer
    {
    private:
      std::array<GX::GX_PowerModes, PHX_GX1::MAX_CHANNELS_PER_SECTION> _data;
      int _offset;
      bool doBoundsChk;

    public:
      GXModesCacheContainer(int offset);
      GXModesCacheContainer() : _data{{GX::HighSpeed}}, _offset(0), doBoundsChk(false) {};
      GX::GX_PowerModes get(int rsrcNum) const;
      GX::GX_PowerModes getWithoutOffset (int rawIdx) const;
      void set(int rsrcNum, const GX::GX_PowerModes& val);
      int getOffset() const { return _offset; }
      void setOffset(int newOffset) { _offset = newOffset; }
      bool inThisSegment(int chanNum) { return (chanNum - _offset >= 0) && (chanNum - _offset < PHX_GX1::MAX_CHANNELS_PER_SECTION); }
    };
}
