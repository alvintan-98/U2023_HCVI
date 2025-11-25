#pragma once
#include "evxa/EVX_Streams.hxx"
#include "program_data/TestProgram.h"

namespace stgcore { namespace ProgramData {
    inline EV_IO_TYPE convertToEVIOType(ProgramData::IOStreamType iostreamType)
    {
        switch (iostreamType)
        {
        case ProgramData::IOStreamType::XtermIO: return EV_IO_TYPE_XTERM;
        case ProgramData::IOStreamType::EmacsIO: return EV_IO_TYPE_EMACS;
        case ProgramData::IOStreamType::PrinterIO: return EV_IO_TYPE_PRINTER;
        case ProgramData::IOStreamType::FileIO: return EV_IO_TYPE_FILE;
        case ProgramData::IOStreamType::DataViewIO: return EV_IO_TYPE_DATAVIEWER;
        case ProgramData::IOStreamType::TliIO: return EV_IO_TYPE_TLI;
        case ProgramData::IOStreamType::UtliIO: return EV_IO_TYPE_UTLI;
        case ProgramData::IOStreamType::SocketIO: return EV_IO_TYPE_SOCKET;
        case ProgramData::IOStreamType::UsocketIO: return EV_IO_TYPE_USOCKET;
        case ProgramData::IOStreamType::StreamIO: return EV_IO_TYPE_STREAM;
        }
        return EV_IO_TYPE_FILE;
    }
}}
