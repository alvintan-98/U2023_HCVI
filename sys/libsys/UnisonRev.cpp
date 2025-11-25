#include "UnisonRev.h"
#include <cstring>
#include <cstdlib>
#include <sstream>
#include <boost/tokenizer.hpp>
#include <limits>
#include <array>
#include <boost/xpressive/xpressive.hpp>
#include <boost/utility/string_view.hpp>
#include <boost/lexical_cast.hpp>
#include <tuple>

namespace
{
    namespace xs = boost::xpressive;
    // We're using cregex/cmatch/etc (which are const char * based)
    // instead of smatch/etc to avoid allocations.
    xs::cregex CreateRevRegex()
    {
        xs::mark_tag unisonRevTag(1), majorRevTag(2), minorRevTag(3), bugfixModifierTag(4), bugfixTag(5);

        xs::cregex numberNotStartingWith0 = xs::range('1','9') >> *xs::_d;
        xs::cregex minorRev = '0' | numberNotStartingWith0;

        // No need for bos/eos if regex_match is used (instead of regex_search)
        xs::cregex revRegex = (unisonRevTag=('U' >>
                (
                    // Old revision syntax: U5.1.2, U5.1.A1, etc
                    ((majorRevTag=xs::range('1','9')) >> '.' >>
                                 (minorRevTag=minorRev) >> '.' >>
                                 ((bugfixTag='0') | !(bugfixModifierTag=(xs::set='B','A','P','D')) >> (bugfixTag=numberNotStartingWith0)))
                |
                    // New syntax: U1709, U1709.A1, U1709.1, etc
                    ((majorRevTag=(xs::range('1','9') >> xs::_d)) >>
                                 (minorRevTag=(xs::_d >> xs::_d)) >>
                                 !('.' >> !(bugfixModifierTag=(xs::set='P','B','A')) >> (bugfixTag=numberNotStartingWith0)))
                )
            )) >> !(~xs::_d >> *xs::print);
        return revRegex;
    }
    xs::cregex const & UnisonRevRegex()
    {
        static xs::cregex * instance = new xs::cregex(CreateRevRegex());
        return *instance;
    }
    int genOldModifierWeight(char modifier)
    {
        switch(modifier)
        {
            case ' ': return 5;
            case 'B': return 4;
            case 'A': return 3;
            case 'P': return 2;
            case 'D': return 1;
        }
        return 0;
    }
    int genNewModifierWeight(char modifier)
    {
        switch(modifier)
        {
            case 'P': return 4;
            case ' ': return 3;
            case 'B': return 2;
            case 'A': return 1;
        }
        return 0;
    }
}

namespace UTL
{

    UnisonRev::UnisonRev() : Major(-1), Minor(-1), BugFix(-1), Modifier(' '), ModifierWeight(-1)
    {
    }


    UnisonRev::UnisonRev(const char *str) : Major(-1), Minor(-1), BugFix(-1), Modifier(' '), ModifierWeight(-1)
    {
        *this = std::string(str);
    }

    UnisonRev::UnisonRev(std::string const & str) : Major(-1), Minor(-1), BugFix(-1), Modifier(' '), ModifierWeight(-1)
    {
        *this = str;
    }

    UnisonRev::~UnisonRev()
    {
    }

    UnisonRev &UnisonRev::operator = (const UnisonRev &ot)
    {
        Major = ot.Major;
        Minor = ot.Minor;
        BugFix = ot.BugFix;
        Modifier = ot.Modifier;
        RawVersion = ot.RawVersion;
        ModifierWeight = ot.ModifierWeight;
        return *this;
    }


    UnisonRev &UnisonRev::operator = (const char *cstr)
    {
        *this = std::string(cstr);
        return *this;
    }

    UnisonRev &UnisonRev::operator = (std::string const & str)
    {
        namespace xs = boost::xpressive;
        xs::mark_tag unisonRevTag(1), majorRevTag(2), minorRevTag(3), bugfixModifierTag(4), bugfixTag(5);

        xs::cmatch results;

        if(!regex_match(str.c_str(), str.c_str() + str.size(), results, UnisonRevRegex()))
        {
            Major = Minor = BugFix = ModifierWeight = -1;
            Modifier = ' ';
            RawVersion = "";
            return *this;
        }

        boost::string_view unisonRevStr ( results[unisonRevTag].first, results[unisonRevTag].length() );
        boost::string_view majorRevStr  ( results[majorRevTag].first, results[majorRevTag].length() );
        boost::string_view minorRevStr  ( results[minorRevTag].first, results[minorRevTag].length() );
        boost::string_view modifierStr  ( results[bugfixModifierTag].first, results[bugfixModifierTag].length() );
        boost::string_view bugfixRevStr ( results[bugfixTag].first, results[bugfixTag].length() );

        RawVersion = unisonRevStr.to_string();
        Major = boost::lexical_cast<int>(majorRevStr);
        Minor = boost::lexical_cast<int>(minorRevStr);
        // BugFix for a new rev will either have a value or be -1
        // For the old syntax rev, we'll always have a value, thus no need to check the rev type here:
        BugFix = bugfixRevStr.empty() ? -1 : boost::lexical_cast<int>(bugfixRevStr);

        Modifier = modifierStr.empty() ? ' ' : modifierStr[0];

        ModifierWeight = Major >= 10 ? genNewModifierWeight(Modifier) : genOldModifierWeight(Modifier);

        return *this;
    }

    bool UnisonRev::operator == (const UnisonRev &ot) const
    {
        return std::tie(Major,       Minor,    ModifierWeight,    BugFix) ==
               std::tie(ot.Major, ot.Minor, ot.ModifierWeight, ot.BugFix);
    }

    bool UnisonRev::operator != (const UnisonRev &ot) const
    {
        return std::tie(Major,       Minor,    ModifierWeight,    BugFix) !=
               std::tie(ot.Major, ot.Minor, ot.ModifierWeight, ot.BugFix);
    }

    bool UnisonRev::operator <  (const UnisonRev &ot) const
    {
        return std::tie(Major,       Minor,    ModifierWeight,    BugFix) <
               std::tie(ot.Major, ot.Minor, ot.ModifierWeight, ot.BugFix);
    }

    bool UnisonRev::operator <= (const UnisonRev &ot) const
    {
        return std::tie(Major,       Minor,    ModifierWeight,    BugFix) <=
               std::tie(ot.Major, ot.Minor, ot.ModifierWeight, ot.BugFix);
    }

    bool UnisonRev::operator >  (const UnisonRev &ot) const
    {
        return std::tie(Major,       Minor,    ModifierWeight,    BugFix) >
               std::tie(ot.Major, ot.Minor, ot.ModifierWeight, ot.BugFix);
    }

    bool UnisonRev::operator >= (const UnisonRev &ot) const
    {
        return std::tie(Major,       Minor,    ModifierWeight,    BugFix) >=
               std::tie(ot.Major, ot.Minor, ot.ModifierWeight, ot.BugFix);
    }

    bool UnisonRev::Valid() const
    {
        return (Major > 0) ? true : false;
    }

    int UnisonRev::GetMajorNumber() const
    {
        return Major;
    }

    int UnisonRev::GetMinorNumber() const
    {
        return Minor;
    }

    int UnisonRev::GetBugFixNumber() const
    {
        return BugFix;
    }

    char UnisonRev::GetModifier() const
    {
        return Modifier;
    }

    std::string UnisonRev::GetRevision() const
    {
        return RawVersion;
    }

    std::ostream & operator<<(std::ostream & strm, UnisonRev const & rev)
    {
        strm << rev.RawVersion;
        return strm;
    }



}
