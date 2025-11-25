 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : hash_table.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 07/25/05 11:03:36
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.hash_table.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TWPDLDataLogPatternFail.cxx      ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  msh   1.0     04/21/05    First Release of PatternFail support ***/
/***                            requires hash table                  ***/
/***  dvo   1.1     07/27/05    Release to SCCS at TI                ***/
/***                                                                 ***/
/***********************************************************************/

////////////////////////////////////////////////////////////////////////////////
// Copyright (c) 2005 LTX Corp.
//
// hash_table.hxx
//
// Purpose:
// Hashing key/value pair storage/retrieval class for strings.
//
// History:
// 2005-05-02 Michael Holman LTX Corp.
//     - Original
////////////////////////////////////////////////////////////////////////////////

#include "zstr.hxx"
#include "debug_goodies.hxx"



////////////////////////////////////////////////////////////////////////////////
// Hash table element for string_hash_table class.
////////////////////////////////////////////////////////////////////////////////
class string_hash_elem
{
	public:
	zstr& key()  { return _key; }
	zstr& data() { return _data; }
	
	private:
	zstr 	_key;
	zstr 	_data;
};



////////////////////////////////////////////////////////////////////////////////
// string_hash_table class
//
// This class implements a simple hash table using the elf_hash function.
// Elements are added by using the enter function and supplying a string key and
// data. If the element already exists its data is overwritten with the new data.
// Otherwise an entry is created. The internal hash table is sized by the
// constructor and does not expand. The capacity function returns the maximum
// number of elements as set by the constructor. It is advisable to specify a
// capacity considerably larger than the maximum number of elements expected
// since hashing time will dramatically increase as the table size (number of
// elements added) approaches the capacity. This is due to the increasing rate
// of collisions as the table fills. Collisions occur are when the "bucket"
// (container location or, in fact, array index) produced by hashing a key and
// applying the capacity modulus is identical to the result produced by another
// key. When collisions occur the bucket index is advanced until an empty bucket
// is found. The same process is followed during subsequent searches for
// existing hash values except that the key is compared to the stored key in
// order to resolve collisions. If there are few open slots this lookup process
// will degenerate into a linear search. With a moderate number of open slots
// the performance will be much better than a linear search.
////////////////////////////////////////////////////////////////////////////////
class string_hash_table
{
	public:
	string_hash_table(size_t num_elems, ostream& strm);
	string_hash_table(size_t num_elems);
	~string_hash_table();

	// enter/update a key/value pair; true if successful
	bool 	enter(const char* key, const zstr& str, size_t n = zstr::npos);
	bool 	enter(const char* key, const char* str, size_t n = zstr::npos);
	// find existing entry; true if found
	bool 	find(const char* key)    { return _find(key, false); }
	// access data following a find; valid only after successful find or enter
	zstr& 			data()	         { return _data(); }
	// max number of entries
	unsigned long	capacity() const { return _capacity; }
	// actual number of entries
	unsigned long	size()     const { return _size; }
	// destroy all entries
	void			clear();
	// error handling
	bool			is_error() const { return _error; }
	void			clear_error()    { _error = false; }
	void			log_stream(ostream& strm) { _log_stream = &strm; } 	// set the error log stream; default is cerr
	ostream&		log_stream()     { return *_log_stream; }

	private:
	string_hash_table(const string_hash_table&) {} // copy constructor
	zstr& 		_data();	// return reference to data, or to dummy if invalid bucket
	// _find: Search for the key and create if not found and add argument is true.
	// Returns false if not found and add is false or if an error occurs.
	bool		_find(const char* key, bool add);
	void 		destroy();	// free the entire table
	ostream&	error();	// report an error
	bool 		is_used(unsigned long bucket) const;	// true if bucket is used
	void 		allocate(unsigned long num_elems);		// create a table of pointers

	size_t			_capacity;
	size_t			_size;
	string_hash_elem **hash_table;
	unsigned long 	current_bucket;
	zstr 			dummy;
	bool 			_error;
	ostream*		_log_stream;
};


inline string_hash_table::string_hash_table(size_t num_elems, ostream& strm)
{
	log_stream(strm),
	clear_error();
	allocate(num_elems);
	dummy = "???";
}

inline string_hash_table::string_hash_table(size_t num_elems)
{
	log_stream(cerr),
	clear_error();
	allocate(num_elems);
	dummy = "???";
}

inline string_hash_table::~string_hash_table()
{	destroy();
}

inline bool string_hash_table::enter(const char* key, const zstr& str, size_t n)
{
	return enter(key, str.c_str(), n);
}

inline void string_hash_table::clear()
{	destroy();
	clear_error();
	allocate(_capacity);
}

inline ostream& string_hash_table::error()
{
	_error = true;
	return log_stream() << "ERROR: string_hash_table: ";
}

inline bool string_hash_table::is_used(unsigned long bucket) const
{	return hash_table[bucket] != 0;
}


