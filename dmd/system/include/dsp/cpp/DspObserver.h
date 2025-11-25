#ifndef	_DSPOBSERVER_H_
#define	_DSPOBSERVER_H_

#include "DspChanged.h"
class DspObservable;

//
// This class defines the interface that all class instances that desire to
// utilize the dsp observer/observable interface as observers must conform to.
//

class DspObserver
{
public:
    virtual ~DspObserver() {}

    // The observerNotify interface is called by the DspObservable
    // notifyObservers interface. The observer instance must implement this
    // interface.
    virtual void observerNotify(DspObservable& obs, DspChanged& changed) = 0;
};

#endif // _DSPOBSERVER_H_

