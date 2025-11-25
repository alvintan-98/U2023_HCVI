#ifndef	_DSPOBSERVABLE_H_
#define	_DSPOBSERVABLE_H_

#include <vector>

#include "string"
#include "iostream"
#include "DspObserver.h"

//
// This class implements a primitive facility for an observer to register for
// and receive notifications.
//

class DspObservable
{
public:
	

    // The notifyObservers interface, when called, will call the notification
    // entry points of all observers registered for notifications.
    void notifyObservers(DspChanged& changed);


private:
    // A type definition for a list of observers...
    typedef std::vector<DspObserver*> ObserverList;


    // The list of observers...
    mutable ObserverList m_observers;
};

#endif // _DSPOBSERVABLE_H_

