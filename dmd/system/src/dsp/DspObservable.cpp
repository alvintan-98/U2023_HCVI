#include "DspObservable.h"
#include <algorithm>


void DspObservable::notifyObservers(DspChanged& changed)
{
    // For each observer call the observer's notification interface...
    ObserverList::iterator ib,ie;
    for (
	ib = m_observers.begin(), ie = m_observers.end();
	ib != ie;
	++ib
    ) {
	// Ping the observer - what they do in response to the notification is
	// completely up to them...
	(*ib)->observerNotify(*this,changed);
    }
}

