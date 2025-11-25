#include "DspChanged.h"
#include <algorithm>
#include <stdarg.h>

DspChanged::DspChanged()
{
}

DspChanged::DspChanged(ChangeFlag flag)
{
    // Add single flag to the change flag list...
    addChangeFlag(flag);
}

DspChanged::DspChanged(ChangeFlagList flags)
{
    // Add a list of flags to our instance list...
    addChangeFlagList(flags);
}

// Add a change flag to the list...
bool DspChanged::addChangeFlag(ChangeFlag flag)
{
    bool rc = true; // assume success

    // Is this flag already in the list?
    if (!isChangeFlag(flag)) { // no...

	// Can simply add to the end of the list...
	m_flags.push_back(flag);
    }

    return (rc);
}

bool DspChanged::addChangeFlags(ChangeFlag flag,...)
{
    bool rc = true; // assume success...

    va_list marker;
    va_start(marker,flag); // init varargs iterator

    do {
	addChangeFlag(flag);			// add current flag
	flag = va_arg(marker,ChangeFlag);	// get next flag to add
    } while (flag != changedNone);

    va_end(marker);

    return (rc);
}

bool DspChanged::addChangeFlagList(ChangeFlagList flags)
{
    bool rc = true; // assume success...

    // For each flag in the incoming list...
    ChangeFlagList::const_iterator ib,ie;
    for (ib = flags.begin(), ie = flags.end(); ib != ie; ++ib) {
	addChangeFlag(*ib);
    }

    return (rc);
}


// Is a change flag in the list?
bool DspChanged::isChangeFlag(ChangeFlag flag) const
{
    // Is it in the list?
    return (isChangeFlagItr(flag) != m_flags.end());
}

DspChanged::ChangeFlagList::iterator DspChanged::isChangeFlagItr(
    ChangeFlag flag
) const
{
    return (std::find(m_flags.begin(),m_flags.end(),flag));
}

