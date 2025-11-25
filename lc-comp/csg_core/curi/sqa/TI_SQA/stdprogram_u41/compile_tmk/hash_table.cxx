 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : hash_table.cxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:36
        PREVIOUS DELTA  : 09/08/05 22:45:17
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.hash_table.cxx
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
/***  dvo   1.2     09/08/05    Add elf_hash code                    ***/
/***                                                                 ***/
/***********************************************************************/

////////////////////////////////////////////////////////////////////////////////
// Copyright (c) 2005 LTX Corp.
//
// hash_table.cxx
//
// Purpose:
// Hashing key/value pair storage/retrieval class for strings.
//
// History:
// 2005-05-02 Michael Holman LTX Corp.
//     - Original
////////////////////////////////////////////////////////////////////////////////

#include "hash_table.hxx"

/*-
 * Copyright (c) 1998 Doug Rabson
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * $FreeBSD: src/sys/kern/link_elf.c,v 1.24 1999/12/24 15:33:36 bde Exp $
 */


/*
 * Hash function for symbol table lookup.  Don't even think about changing
 * this.  It is specified by the System V ABI.
 */
static unsigned long
elf_hash(const char *name)
{
    const unsigned char *p = (const unsigned char *) name;
    unsigned long h = 0;
    unsigned long g;

    while (*p != '\0') {
             h = (h << 4) + *p++;
             if ((g = h & 0xf0000000) != 0)
                 h ^= g >> 24;
             h &= ~g;
    }
    return h;
}



////////////////////////////////////////////////////////////////////////////////
// string_hash_table functions
//
// This class implements a simple hash table using the elf_hash function.
// Elements are added by using the enter function and supplying a string key and
// string data. If the element already exists its data is overwritten with the
// new data; otherwise an entry is created. The internal hash table is sized by
// the constructor and does not expand. The capacity function returns the
// maximum number of elements as set by the constructor. It is advisable to
// specify a capacity considerably larger than the maximum number of elements
// expected since hashing time will dramatically increase as the table size
// (number of elements added) approaches the capacity. This is due to the
// increasing rate of collisions as the table fills. Collisions are are when the
// "bucket" (container location or in fact, array index) produced by hashing a
// key and applying the capacity modulus is identical to the result produced by
// another key. When collisions occur the bucket index is advanced until an empty
//  bucket is found. The same process is followed during subsequent searches for
// existing has values except that the key is compared to the stored key in order
// to resolve collisions. If there are few open slots this lookup process will
// degenerate into a linear search. With a moderate number of open slots the
// performance will be much better than a linear search.
////////////////////////////////////////////////////////////////////////////////

bool string_hash_table::enter(const char* key, const char* str, size_t n)
{
	if (_find(key, true))
	{	hash_table[current_bucket]->data().erase().append(str, n);
		return true;
	}
	return false;
}

zstr& string_hash_table::_data()
{
	if (is_used(current_bucket))
	{	return hash_table[current_bucket]->data();
	}
	error() << "Retrieving data - invalid bucket\n";
	return dummy;
}

// Search for the key and create if not found and add argument is true.
// Returns false if not found and add is false or if an error occurs.
bool string_hash_table::_find(const char* key, bool add)
{
	unsigned long hval = elf_hash(key);	
	unsigned long bucket = hval % capacity();
	int cycle = 0;
	// Note: efficiency will fall off dramatically as table approaches capacity
	while (is_used(bucket))
	{	if (hash_table[bucket]->key() == key)
		{	current_bucket = bucket;
			return true;
		}
		if (++bucket >= capacity())
		{	if (cycle++)
			{	// searched the whole table
				if (add)
				{	error() << "Adding key '" << key << "' - table full\n";
				}
				return false;
			}
			bucket = 0; // wrap-around at end of array
		}
	}
	// unused bucket
	if (add)
	{
		ASSERT(size() < capacity()); // sanity check (should be caught above)
		hash_table[bucket] = new string_hash_elem;
		if (!hash_table[bucket])
		{	error() << "Allocating element for key '" << key << "' - memory allocation failed\n";
			return false;
		}
		hash_table[bucket]->key() = key;
		++_size;
		current_bucket = bucket;
		return true;
	}
	return false;
}

void string_hash_table::destroy()
{
	for (unsigned long bucket = 0; bucket < capacity(); ++bucket)
	{	if (is_used(bucket)) { delete hash_table[bucket]; --_size; }
	}
	ASSERT(_size == 0);
}

void string_hash_table::allocate(unsigned long num_elems)
{
	_capacity = num_elems;
	_size = 0;
	current_bucket = 0;
	hash_table = new string_hash_elem*[_capacity];
	for (unsigned long bucket = 0; bucket < capacity(); ++bucket)
	{	hash_table[bucket] = 0;
	}
}
