#pragma once

/*************************************************************************\
* Copyright (c) 2006 Noel Llopis and Charles Nicholson                    *
*                                                                         *
* Permission is hereby granted, free of charge, to any person obtaining   *
* a copy of this software and associated documentation files (the         *
* "Software"), to deal in the Software without restriction, including     *
* without limitation the rights to use, copy, modify, merge, publish,     *
* distribute, sublicense, and/or sell copies of the Software, and to      *
* permit persons to whom the Software is furnished to do so, subject to   *
* the following conditions:                                               *
*                                                                         *
* The above copyright notice and this permission notice shall be included *
* in all copies or substantial portions of the Software.                  *
*                                                                         *
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,         *
* EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF      *
* MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  *
* IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY    *
* CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,    *
* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE       *
* SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.                  *
\*************************************************************************/




#ifndef UNITTEST_USE_CUSTOM_STREAMS

#include <ios>
#include <string>
#include <sstream>

namespace UnitTest
{
/*
ostringstream requires more initialization that isn't done when inheriting
This was causing a segfault in the code commented out below

From http://gcc.gnu.org/ml/libstdc++/1999-q3/msg00141.html

> I'm having a problem using the ostringstream class.  When I use it
> directly everything works
> out ok, but if I inherit it into another class, I get a segmentation
> fault:

I'm willing to discuss this, but it is my contention that this is not a bug.

I'm curious why you are deriving from ostringstream. The dtor is not 
virtual, and the base class to ostream, basic_ios, must be constructed in 
a way such that basic_ios:init() is called, or else the stream is 
uninitialzed and in an unspecified state--this is what is happening to 
you, and is explicitly endorsed by the standard. See my comments below.

I suggest encapsulating ostringstream, if possible. Or, deriving in a way 
that allows you to specify a basic_ios ctor that is initialized. 

-Benjamin



*/

/*class MemoryOutStream : public std::ostringstream
{
public:
    MemoryOutStream() {}
    char const* GetText() const;

private:
    MemoryOutStream(MemoryOutStream const&);
    void operator =(MemoryOutStream const&);

    mutable std::string m_text;
};*/

class MemoryOutStream : public std::ostream
{
public:
    MemoryOutStream() : std::ostream(m_strm.rdbuf()) { /* Ensure buffer is empty */ m_strm.str(""); }

    char const* GetText() const
    {
        tmpstr = m_strm.str();
        return tmpstr.c_str();
    }

private:
    MemoryOutStream(MemoryOutStream const&);
    void operator =(MemoryOutStream const&);

    mutable std::ostringstream m_strm;
    mutable std::string tmpstr;
};

}

#else

#include <cstddef>

namespace UnitTest
{

class MemoryOutStream
{
public:
    explicit MemoryOutStream(int const size = 256);
    ~MemoryOutStream();

    char const* GetText() const;

    MemoryOutStream& operator << (char const* txt);
    MemoryOutStream& operator << (int n);
    MemoryOutStream& operator << (long n);
    MemoryOutStream& operator << (unsigned long n);
    MemoryOutStream& operator << (float f);
    MemoryOutStream& operator << (double d);
    MemoryOutStream& operator << (void const* p);
    MemoryOutStream& operator << (unsigned int s);

    enum { GROW_CHUNK_SIZE = 32 };
    int GetCapacity() const;

private:
    void operator= (MemoryOutStream const&);
    void GrowBuffer(int capacity);

    int m_capacity;
    char* m_buffer;
};

}

#endif


