#ifndef ARGLIST_H
#define ARGLIST_H

#include <iostream>
#include <list>
#include <vector>
#include <map>


class ArgHandle {
    private:
	size_t handle;
    public:
	ArgHandle() : handle(0) { }
	ArgHandle( const ArgHandle &other ) : handle(other.handle) { }

	bool IsNull() const { return handle == 0; }

	ArgHandle &operator =( const ArgHandle &other ) {
	    handle = other.handle; return *this;
	}

	bool operator ==( const ArgHandle &other ) const { return handle == other.handle; }
	bool operator !=( const ArgHandle &other ) const { return handle != other.handle; }
	bool operator <( const ArgHandle &other ) const { return handle < other.handle; }
	bool operator >( const ArgHandle &other ) const { return handle > other.handle; }
	bool operator <=( const ArgHandle &other ) const { return handle <= other.handle; }
	bool operator >=( const ArgHandle &other ) const { return handle >= other.handle; }

	ArgHandle &operator ++() { handle++; return *this; }

	operator bool() const { return !IsNull(); }
	operator size_t() const { return handle - 1; }
};

class ArgListOption {
    friend class ArgList;
    private:
	std::string               name;
	std::vector<std::string>       flag_list;
	std::vector<std::string>       arg_list;
	size_t               num_args;
	bool                 required:1;
	bool                 present:1;
    public:
	ArgListOption( const std::string &i_name, int i_num_args, bool i_required ) :
		name(i_name), num_args(i_num_args), required(i_required) {
	    // Nothing to do
	}


	const std::string &GetName() { return name; }

	size_t GetNumFlags() const { return flag_list.size(); }
	size_t GetNumArguments() const { return arg_list.size(); }


	bool IsRequired() const { return required; }
	size_t GetNumberOfAdditionalArgs() const { return num_args; }

	bool IsPresent() const { return present == true; }
};

class ArgList {
    private:
	std::list<std::string>                            args;
	std::vector<ArgListOption*>                  options;
	std::map<std::string,ArgHandle>                   opt_names;
	ArgListOption                          *plus_opts[256];
	ArgListOption                          *minus_opts[256]; 
	std::vector<std::string>                          unused_arg_list;
	ArgHandle                               current_handle;
	bool                                    has_updates:1;
	bool                                    req_args_present:1;
    private:
	ArgListOption *GetOptionByHandle( ArgHandle handle ) const;

	ArgList();

    public:

};

#endif /* ARGLIST_H */
