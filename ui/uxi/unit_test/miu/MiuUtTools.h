#pragma once
#include <boost/test/unit_test.hpp>
#include "uipc/UipcException.h"
#include "idl/UxiDefs.h"
#include <iostream>
#include <vector>

using namespace std;


std::string EnumToString(LTXC::Uxi::DatalogFilter en)
{
    static vector<string> enStrVec{"On", "Off", "Fail", "Trigger", "FailFunWave", "FailFunPat", "Clear"};
    unsigned idx = unsigned(en);
    if (idx < enStrVec.size())
        return enStrVec[idx];
    return "Out of bounds";
}

namespace std
{
    std::ostream& operator<< (std::ostream& ostrm, const LTXC::Uxi::TimestampData ts)
    {
        ostrm << ts.seconds << "." << ts.nanoseconds;
        return ostrm;
    }
    
    ostream& operator<<(ostream& out, const LTXC::Uxi::SiteResult& data)
    {
        out << "Site:" << data.site;
        if (data.site != 0)
            out << " P/F:" << static_cast<int>(data.pass) << " H:" << data.hardBin << " S:" << data.softBin << " Ser:" << data.serial;
        return out;
    }
    bool operator==(const LTXC::Uxi::NamedString & lhs, const LTXC::Uxi::NamedString& rhs)
    {
        return lhs.name == rhs.name && lhs.value == rhs.value;
    }

    std::ostream& operator<< (std::ostream& ostrm, const LTXC::Uxi::DatalogFilter en)
    { 
        ostrm << EnumToString(en); 
        return ostrm; 
    }

    std::ostream& operator<< (std::ostream& ostrm, const LTXC::Uxi::NamedString ns)
    {
        ostrm << ns.name << ":" << ns.value;
        return ostrm;
    }
    template<typename T>
    std::ostream& operator<< (std::ostream& ostrm, const vector<T>& data)
    {
        bool first = true;
        ostrm << "[";
        for (auto &&dm : data)
        {
            if (first)
                first = false;
            else
                ostrm << ", ";
            ostrm << dm;
        }
        ostrm << "]";
        return ostrm;
    }
}

namespace LTXC { namespace Uxi {
    inline bool operator==(const TimestampData &lhs, const TimestampData &rhs)
    {
        return (lhs.seconds == rhs.seconds && lhs.nanoseconds == rhs.nanoseconds);
    }
    inline bool operator!=(const TimestampData &lhs, const TimestampData &rhs)
    {
        return !(lhs==rhs);
    }
}}

bool checkMismatch(const LTXC::Uipc::RemoteException& e)
{
    string msg(e.what());
    BOOST_CHECK(msg.find("Different results from different") != string::npos);
    return true;
}

map<int, shared_ptr<LTXC::Uxi::UxiManager>> instanceUxiManagers;

shared_ptr<LTXC::Uxi::UxiManager> getInstanceManager(LTXC::Uxi::UxiManager* overallManager, int i)
{
    if (instanceUxiManagers.find(i) == instanceUxiManagers.end())
    {
        string instanceName = overallManager->miu().getInstanceTesterName(i);
        instanceUxiManagers[i] = make_shared<LTXC::Uxi::UxiManager>(instanceName);
    }
    return instanceUxiManagers[i];
}

int countInstances(const std::string& mainString, const std::string& subString) {
    int count = 0;
    size_t pos = 0;

    while ((pos = mainString.find(subString, pos)) != std::string::npos) {
        count++;
        pos += subString.length();
    }

    return count;
}

template<typename M, typename T>
void ProgSessionLoop(M method, vector<T> instancesData)
{
    unsigned instanceCount = MiuUTSession::manager->miu().getInstanceCount();
    if (instanceCount != instancesData.size())
        throw runtime_error("Mismatch between instance count and instances data in ProgSessionLoop");

    for (unsigned i = 0; i < instanceCount; ++i)
    {
        auto progSession = getInstanceManager(MiuUTSession::manager, i)->programSession();
        (progSession.*method)(instancesData[i]);
    }
}
template<typename M>
void ProgSessionLoop(M method)
{
    for (int i = 0; i < MiuUTSession::manager->miu().getInstanceCount(); ++i)
    {
        auto progSession = getInstanceManager(MiuUTSession::manager, i)->programSession();
        (progSession.*method)();
    }
}