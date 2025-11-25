#ifndef	_DSPOBSERVABLEMACROS_H_
#define	_DSPOBSERVABLEMACROS_H_

// These headers defines things used in the macros. We'll include them here
// so the user of the macros doesn't have to remember to include them.

// A helper macro for doing observer notifications using the instance 
// the macro is invoked from...
#define	DSP_NOTIFY_FLAG(flag) \
    { \
	++m_changeCount; \
	DspChanged changed(flag); \
	notifyObservers(changed); \
    }

// A helper macro for doing observer notifications - like the one above
// except this one only does the notification if the condition passed in is
// true...
#define	DSP_NOTIFY_FLAG_COND(cond,flag) \
    if (DSP_SUCCESS(cond)) { \
	++m_changeCount; \
	DspChanged changed(flag); \
	notifyObservers(changed); \
    }

// A helper macro for doing observer notifications using the instance 
// specified by the second argument...
#define	DSP_NOTIFY_FLAG_OBJ(obj,flag) \
    { \
	++((obj)->m_changeCount); \
	DspChanged changed(flag); \
	(obj)->notifyObservers(changed); \
    }

// A helper macro for doing observer notifications - like the one above
// except this one only does the notification if the condition passed in is
// true...
#define	DSP_NOTIFY_FLAG_OBJ_COND(cond,obj,flag) \
    if (DSP_SUCCESS(cond)) { \
	++((obj)->m_changeCount); \
	DspChanged changed(flag); \
	(obj)->notifyObservers(changed); \
    }

// A helper macro for doing observer notifications using the instance 
// the macro is invoked from and allowing multiple flags...
#define	DSP_NOTIFY_FLAGS(flag,...) \
    { \
	++m_changeCount; \
	DspChanged changed; \
	changed.addChangeFlags(flag,__VA_ARGS__); \
	notifyObservers(changed); \
    }

// A helper macro for doing observer notifications - like the one above
// except this one only does the notification if the condition passed in is
// true...
#define	DSP_NOTIFY_FLAGS_COND(cond,flag,...) \
    if (DSP_SUCCESS(cond)) { \
	++m_changeCount; \
	DspChanged changed; \
	changed.addChangeFlags(flag,__VA_ARGS__); \
	notifyObservers(changed); \
    }

// A helper macro for doing observer notifications using the instance 
// specified by the second argument...
#define	DSP_NOTIFY_FLAGS_OBJ(obj,flag,...) \
    { \
	++((obj)->m_changeCount); \
	DspChanged changed; \
	changed.addChangeFlags(flag,__VA_ARGS__); \
	(obj)->notifyObservers(changed); \
    }

// A helper macro for doing observer notifications - like the one above
// except this one only does the notification if the condition passed in is
// true...
#define	DSP_NOTIFY_FLAGS_OBJ_COND(cond,obj,flag,...) \
    if (DSP_SUCCESS(cond)) { \
	++((obj)->m_changeCount); \
	DspChanged changed; \
	changed.addChangeFlags(flag,__VA_ARGS__); \
	(obj)->notifyObservers(changed); \
    }

#endif // _DSPOBSERVABLEMACROS_H_

