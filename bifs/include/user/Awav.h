#pragma once

#include "wav.h"

namespace UTL
{
	class UTL_AWAV
	{
                /** @defgroup AWAV Analog Waveform
                @{
                @ingroup BIFS
                */
	public:
		UTL_AWAV();
		~UTL_AWAV();

		bool ReadWaveform (const StringS& file);
		bool WriteWaveform (const StringS& file);
                /** @} */

	private:
		void unsetData();
		void setData(waveform* wf, mk_list* markers);
		void reportDspError(const char* msg, const StringS& sfile);

		waveform* m_waveform;
		mk_list* m_markers;
	};
	extern UTL_AWAV AWAV;
}		

