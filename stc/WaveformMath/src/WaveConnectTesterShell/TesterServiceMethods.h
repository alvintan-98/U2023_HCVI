//===============================================================================================================================
//	TesterServiceMethods.h
//
//	Function prototypes for the tester's Wave Connect service methods.
//===============================================================================================================================

#ifndef TESTERSERVICEMETHODS_H
#define TESTERSERVICEMETHODS_H

#include <stdlib.h>
#include <math.h>
#include "WaveConnectTester.h"

#ifdef __cplusplus
extern "C" {
#endif

#include <tekspd.h>
#include <dsp_elem.h>

//================================================================================================================================
//	Tester Connect methods
HRESULT openConnection(Co_OPEN_MSG* OpenMessage, int* status);
HRESULT closeConnection(int* status);
HRESULT lockTester(int* status);
HRESULT unlockTester(int* status);
HRESULT readWaveform(Co_READ_MSG* ReadMessage, Co_read_result* ReadResult, void** ppv);
HRESULT writeWaveform(Co_WRITE_MSG* WriteMessage, int* status);
HRESULT readResources(Co_READ_MSG* ReadMessage, Co_resource_result* ResourceResult);
HRESULT readChanges(Co_changes_result* ChangesResult);
HRESULT invokeScope(Co_int_res* IntResult);
HRESULT scopeDisplay(Co_scope_msg* ScopeMessage, Co_void_res* VoidResult);
HRESULT scopeRead(Co_scope_result* ScopeResult);
HRESULT getAddrRange(Co_addr_range_msg* AddressRangeMessage, Co_addr_res* AddressResult);
HRESULT getPinlist(Co_pinlist_msg* PinlistMessage, Co_pinlist_res* PinlistResult);
HRESULT clientConnected(Co_connected_msg* ConnectedMessage, Co_int_res* IntResult);

//================================================================================================================================
//	COM - to - DSP conversion methods
bool waveformToCOM( Co_WAVEFORM_MSG* waveform, WAVEFORM* wf );
bool waveformFromCOM( Co_WAVEFORM_MSG* waveform, WAVEFORM* wf );
bool markerToCOM( Co_MARKER_MSG* marker, mk_list* ml );
bool markerFromCOM( Co_MARKER_MSG* marker, mk_list* ml );

#ifdef __cplusplus
}
#endif

#endif //TESTERSERVICEMETHODS_H