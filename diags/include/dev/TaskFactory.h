#pragma once

/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include <string>
#include <map>

// A TaskFactory class for 3rd party DCV tasks
// The ideas of this factory was taken from http://insidecpp.ru/patterns/factory and 
// http://www.flipcode.com/archives/Template_Based_Object_Factory.shtml

// Template based factory that allows the creation of objects from different object hierarchies.
// It is based on the Prototype Factory design pattern.
template <typename base>
class TaskFactory
{
public:

	typedef base* base_ptr;

	// Register of class derived with the parameter 'name'.
	template <typename derived>
	void Register(const std::string& name)
	{
		typename factory_container::iterator it  = factories.find(name);
		if (it == factories.end())
		{
			// Creates a creator<derived> class object and store in the map with the key 'name'.
			// For example if we call factory_obj.Register<CTask>("Task") this will
			// create creator<CTask> class object and store in the map with a key 'Task'
			factories.insert(it, std::make_pair(name,  creator_base_ptr(new creator<derived>)));
		}
		
	}

	// Return 0 if task is not found, otherwise return pointer to task class object 
	// that is registered with 'name'. Please see comment of CreateObject method.
	base_ptr GetTask(const std::string& name)
	{
		//first look into already created classes object map (cache map)
		typename already_created_container::iterator it  = cache_created_classes.find(name);
		if (it != cache_created_classes.end())
			return it->second;

		// Create a new class object if it is not found in the cache map.
		base_ptr new_created = CreateObject(name);
		// We store new created class object in the cache map for optimization.
		// If GetTask will be called few times with the same argument then the new object will not be created,
		// instead it will be taken from the cache map.
		cache_created_classes.insert(it, std::make_pair(name, new_created));
		return new_created;
	}

	void Clear()
	{
		for (typename already_created_container::iterator it = cache_created_classes.begin(); it != cache_created_classes.end(); ++it)
			delete it->second;
		cache_created_classes.clear();

		for (typename factory_container::iterator it = factories.begin(); it != factories.end(); ++it)
			delete it->second;
		factories.clear();
	}

	TaskFactory()
	{
		Clear();
	}

private:

	// Create the class object that is registered with 'name'.
	// For example if CTask class is registerd with 'Task' string (factory_obj.Register<CTask>("Task">)
	// then CreateObject("Task") will create CTask class object and return pointer to it.
	base_ptr CreateObject(const std::string& name)
	{
		typename factory_container::iterator it  = factories.find(name);
		if (it != factories.end())
			return it->second->Create();
		return base_ptr(0);
	}

	// creator_base and creator classes are designed using 
	// Prototype pattern ideas
	class creator_base
	{
	public:

		virtual ~creator_base() {}

		// Assume we have class CTask :public CTaskBase {..}
		//
		// creator_base * cr_b = new creator<CTask>();
		// cr_b->Create() function will call creator<CTask>::Create() ,
		// that is will create CTask class object and return pointer CTaskBase to it.
		virtual base_ptr Create() const = 0;
	};

	typedef creator_base* creator_base_ptr;

	template <typename T>
	class creator : public creator_base
	{
	public:

		// creator<CTask>::Create() method will create CTask class object 
		// and return pointer to it.
		virtual base_ptr Create() const
		{
			return base_ptr(new T);
		}
	};

	// The key of this map is class registered name , the value is creator_base*
	typedef std::map<std::string, creator_base_ptr> factory_container;

	factory_container factories;

	// The key of this map is class registered name , the value is pointer to already created class object.
	typedef std::map<std::string, base_ptr> already_created_container;

	already_created_container cache_created_classes;
};
