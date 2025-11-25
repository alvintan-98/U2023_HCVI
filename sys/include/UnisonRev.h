#pragma once
#include <iostream>

namespace UTL {
    // ***************************************************************************** 
    // The UnisonRev class is used as a simple interchange between the Unison release
    // revision and the three integer components of the revision name. The Unison
    // release revisions are composed as:
    //  U<major number>.<minor number>.<bugfix number>
    //  U<year><month>.<bugfix>

    class UnisonRev {
        public:
            UnisonRev();
            UnisonRev(std::string const & str);     // revision string as input
            UnisonRev(const char *str);             // revision string as input
            ~UnisonRev();
    
            UnisonRev &operator = (const UnisonRev &);
            UnisonRev &operator = (std::string const &);
            UnisonRev &operator = (const char *);
    
            bool operator == (const UnisonRev &) const;
            bool operator != (const UnisonRev &) const;
            bool operator <  (const UnisonRev &) const;
            bool operator <= (const UnisonRev &) const;
            bool operator >  (const UnisonRev &) const;
            bool operator >= (const UnisonRev &) const;
    
            bool Valid() const;                 // returns true if a valid revision number is stored
            int GetMajorNumber() const;         // return the major number of -1 if not valid
            int GetMinorNumber() const;         // return the minor number of -1 if not valid
            int GetBugFixNumber() const;        // return the bugfix number of -1 if not valid
            char GetModifier() const;           // return ' ' for formal release, 'A' for Alpha, 'B' for Beta, etc.
            std::string GetRevision() const;    // compose release string based on value. Will be empty if not valid
        private:
            std::string RawVersion;
            int Major;
            int Minor;
            int BugFix;
            char Modifier;
            int ModifierWeight;
        public:
            friend std::ostream & operator<<(std::ostream &, UnisonRev const &);
    };

    // ***************************************************************************** 
    // GetRevisionValue translated a value like: Rev1.2.3 into a single number
    // that can then be compared using normal comparison operators.
    // It supports up to 8 separated values (Rev1.2.3 is 3 values, Rev1.2 is 2)
    // Returns NaN if not of the form RevX
    // It is not a strict check - it only verifies the string starts with Rev,
    // and has at least 4 characters.
    // The output form supports values less than 1000. For example:
    //      Rev123.456.789 turns into 123.456789
    //      Rev1.2.3 turns into 1.002.003
    double GetRevisionValue(const std::string &);
}

