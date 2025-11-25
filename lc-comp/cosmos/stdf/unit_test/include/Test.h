#pragma once
#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include "STDFv4Reader.h"

#include <boost/assign/list_of.hpp>
#include <boost/assign/std/vector.hpp>

#include <iostream>
#include <sstream>

using namespace LTXC::STDFv4;


typedef Reader::record_ptr_type record_ptr_type;
class WriterReader
{
public:
    WriterReader(std::string debugFile = "") : strm(), _w(strm),_r(),_debugFile(debugFile),_debug(!debugFile.empty())
    {
        FAR_struct far;
        _w.Write(far);
        if (_debug)
        {
            _wdebug.OpenStream(_debugFile);
            _wdebug.Write(far);
        }
        Flush();

        _r.OpenStream(strm);
    }

    void Write(const Record & rec)
    {
        _w.Write(rec);
        if (_debug)
            _wdebug.Write(rec);
    }

    void Flush()
    {
        _w.FlushStream();
        if (_debug)
            _wdebug.FlushStream();
    }

    bool eof() const
    {
        return _r.eof();
    }

    record_ptr_type NextRecord()
    {
        return _r.NextRecord();
    }

    Record::TYPES NextRecordDebug()
    {
        return _r.NextRecordDebug();
    }

    const std::stringstream & stream() const
    {
        return strm;
    }

private:
    std::stringstream strm;
    Writer _w, _wdebug;
    Reader _r;
    std::string _debugFile;
    bool _debug;
};

#ifdef DEBUG_FILE
const bool TEST_DEBUG_STDF = true;
#else
const bool TEST_DEBUG_STDF = false;
#endif
