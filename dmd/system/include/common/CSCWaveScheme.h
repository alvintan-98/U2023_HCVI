#ifndef  _CSC_WAVE_SCHEME_H_

namespace csc {

enum keEvent {
	keEvent_ForceDown,
	keEvent_ForceUp,
	keEvent_ForceVTT,
	keEvent_ForceSV,
	keEvent_ForceOff,

	// compare
	keEvent_CompareLow,
	keEvent_CompareMidBand,
	keEvent_CompareValid,
	keEvent_CompareHigh,

	// compare window
	keEvent_CompareLowWindow,
	keEvent_CompareMidBandWindow,
	keEvent_CompareValidWindow,
	keEvent_CompareHighWindow,

	keEvent_CompareUnknown,
	keEvent_DC, // Hz and drive data previous
	/* working progress */
	keEvent_CompareOff,
	/* keEvent_CompareOffWindow,
	 */

	keEventTrans_L,
	keEventTrans_M,
	keEventTrans_H,
	keEventTrans_Unknown
};
 


} // namespace csc

#define	 _CSC_WAVE_SCHEME_H_
#endif //_CSC_WAVE_SCHEME_H_
