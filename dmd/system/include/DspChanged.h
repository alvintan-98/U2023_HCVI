#ifndef	_DSPCHANGED_H_
#define	_DSPCHANGED_H_

#include <vector>

class DspChanged
{
  public:
    // The type of the change entities maintained by this class...
    typedef int ChangeFlag;

    // Enum defining the value of no change...
    enum Changed { changedNone = 0 };

    // The type of the list that maintains the change flags...
    typedef std::vector<ChangeFlag> ChangeFlagList;

    // Default constructor - constructs an instance with an empty list of
    // change flags...
    DspChanged();

    // Constructor that allows construction of an instance with exactly one
    // change flag in the initial list state...
    DspChanged(ChangeFlag flag);

    // Constructor that creates an instance with the change flag list
    // initialized to the list of change flags specified...
    DspChanged(ChangeFlagList flags);

    // Add a change flag to the list...
    bool addChangeFlag(ChangeFlag flag);

    // Add one or more change flags to the list...
    bool addChangeFlags(ChangeFlag flag,...);

    // Add a list of change flags to this instance's list...
    bool addChangeFlagList(ChangeFlagList flags);

    // Is a change flag in the list?
    bool isChangeFlag(ChangeFlag flag) const;
	
private:
    // Return back an iterator for the change flag that has been found in the
    // change flag list, otherwise an iterator that points one beyond the end
    // of the list if not found...
    ChangeFlagList::iterator isChangeFlagItr(ChangeFlag flag) const;

    // The accumulated list of change flags...
    mutable ChangeFlagList m_flags;
};

#endif // _DSPCHANGED_H_

