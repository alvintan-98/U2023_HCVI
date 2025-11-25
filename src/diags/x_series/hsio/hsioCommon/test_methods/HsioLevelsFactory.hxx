//*****************************************************************************
//  Module : HsioLevelsFactory.hxx
//  Purpose: Source file for HsioLevelsFactory
//
// 20110709 armkhach Created
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#ifndef _HSIOLEVELSFACTORY_HXX_
#define _HSIOLEVELSFACTORY_HXX_

#include <string>
#include <map>
#include <stdexcept>
#include <boost/shared_ptr.hpp>

#include "HsioLevels.hxx"

namespace hsiolevels
{
    class HsioLevelsFactory
    {
    public:
        HsioLevelsFactory();
        
        typedef boost::shared_ptr<DcvTask> base_ptr;
        
        template <class derived>
            void reg(std::string const& name)
        {
            factories[name] = base_type_ptr(new derived_type<derived>);
        }
        
        base_ptr Create(const std::string & name, HsioLevelsBase::TaskSet& set)
        {
            factory_container::const_iterator it = factories.find(name);
            if (it == factories.end())
            {
                // can't find registered class
                throw std::invalid_argument(name + "  is not registered in factory.");
            }
            
            return (it->second)->Create(set);
        }
        
    private:
        
        class base_type
        {
        public:
            
            virtual ~base_type() {}
            
            virtual base_ptr Create(HsioLevelsBase::TaskSet& set) const = 0;
        };
        
        typedef boost::shared_ptr<base_type> base_type_ptr;
        
        template <class T>
            class derived_type : public base_type
        {
        public:
            
            virtual base_ptr Create(HsioLevelsBase::TaskSet& set) const
            {
                return base_ptr(new T(set));
            }
        };
        
        typedef std::map<std::string, base_type_ptr> factory_container;
        
        factory_container factories;
    };
} //end namespace hsiolevels
#endif
