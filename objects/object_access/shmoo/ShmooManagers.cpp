////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <string.h>
#include "UTL_ShmooAlgorithm.h"
#include "UTL_ShmooFormatter.h"

template<class T>
struct ManagerData
{
    typedef std::vector<T*> DataArray;
    DataArray dataArray;

    static ManagerData & instance()
    {
        static ManagerData * _instance = NULL;
        return _instance ? *_instance : *(_instance = new ManagerData());
    }

    void add(T & value)
    {
        // If the name is not valid or empty, silently ignore it as per instruction from Todor
        const char *name = static_cast<const char *>(value.GetName());
        if (!name || !*name)
            return;

        // override if the name is already registered
        typename DataArray::iterator itr = dataArray.begin();
        for ( ; itr != dataArray.end(); ++itr) {
            if (*itr == &value) // ignore if already registered
                return;

            if (strcmp((*itr)->GetName(), name) == 0) { // found
                *itr = &value;
                return;
            }
        }

        // add if not found
        dataArray.push_back(&value);
    }

    void remove(T & value)
    {
        typename DataArray::iterator itr = dataArray.begin();
        for ( ; itr != dataArray.end(); ++itr) {
            if (*itr == &value) { // found
                dataArray.erase(itr);
                break;
            }
        }
    }

    T * find(std::string const & name) const
    {
        typename DataArray::const_iterator itr = dataArray.begin();
        for ( ; itr != dataArray.end(); ++itr) {
            if (std::string((*itr)->GetName()) == name) // found
                return *itr;
        }
        return 0;
    }
};

typedef ManagerData<UTL::ShmooAlgorithm> AlgorithmManager;
typedef ManagerData<UTL::ShmooFormatter> FormatterManager;
// Do allocation at load time of libobjects, before any threads, etc.
static AlgorithmManager & _adummy = AlgorithmManager::instance();
static FormatterManager & _fdummy = FormatterManager::instance();

/// Algorithms:

/// Obtain an algorithm by name:
UTL::ShmooAlgorithm* ShmooAlgorithmManager::GetAlgorithm (std::string const & name)
{
    return AlgorithmManager::instance().find(name);
}

/// Obtain all algorithms:
const std::vector<UTL::ShmooAlgorithm*>& ShmooAlgorithmManager::GetAlgorithms ()
{
    return AlgorithmManager::instance().dataArray;
}

void ShmooAlgorithmManager::AddAlgorithm (UTL::ShmooAlgorithm* algorithm)
{
    AlgorithmManager::instance().add(*algorithm);
}
void ShmooAlgorithmManager::RemoveAlgorithm (UTL::ShmooAlgorithm* algorithm)
{
    AlgorithmManager::instance().remove(*algorithm);
}

/// Formatters:

/// Obtain an algorithm by name:
UTL::ShmooFormatter* ShmooFormatterManager::GetFormatter (std::string const & name)
{
    return FormatterManager::instance().find(name);
}

/// Obtain all algorithms:
const std::vector<UTL::ShmooFormatter*>& ShmooFormatterManager::GetFormatters ()
{
    return FormatterManager::instance().dataArray;
}

void ShmooFormatterManager::AddFormatter (UTL::ShmooFormatter* formatter)
{
    FormatterManager::instance().add(*formatter);
}
void ShmooFormatterManager::RemoveFormatter (UTL::ShmooFormatter* formatter)
{
    FormatterManager::instance().remove(*formatter);
}
