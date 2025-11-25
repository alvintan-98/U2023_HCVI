
#ifndef FX1_EVE_UTILITIES_HXX
#define FX1_EVE_UTILITIES_HXX
#include <evPin.hxx>

void ev_PmuPreConnect(evTestCh test_pin, ev_RTLS_on_off state, evTestCh viChan);
void ev_PmuPostConnect(evTestCh test_pin, ev_RTLS_on_off state, evTestCh viChan);
void ev_MakeChannelArrayUnique(evTestCh *chan_list, int &chan_num);
#endif
