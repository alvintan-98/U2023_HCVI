#pragma once

#include "program_data/TestProgram.h"
#include "include/TestProg.hxx"
#include "evxa/EVX_Streams.hxx"

namespace stgcore { namespace ProgramData {
    inline EV_DIAG_PROG_MODE convert(ProgramData::TestProgram_DiagnosticMode input)
    {
        switch (input)
        {
        case ProgramData::TestProgram_DiagnosticMode::CheckerProgram: return EV_CHECKER_PROG; break;
        case ProgramData::TestProgram_DiagnosticMode::Verification: return EV_VER_PROG; break;
        case ProgramData::TestProgram_DiagnosticMode::SupportDiagnostic: return EV_SUPPORT_DIAG; break;
        case ProgramData::TestProgram_DiagnosticMode::Diagnostic: return EV_DIAG_PROG; break;
        case ProgramData::TestProgram_DiagnosticMode::UDSBoardUser: return UDSBoardUser; break;
        case ProgramData::TestProgram_DiagnosticMode::UDSEngDev: return UDSEngDev; break;
        }
        return EV_DEVICE_PROG;
    }

    inline ProgramData::TestProgram_DiagnosticMode convert(EV_DIAG_PROG_MODE input)
    {
        switch (input)
        {
        case EV_CHECKER_PROG: return ProgramData::TestProgram_DiagnosticMode::CheckerProgram; break;
        case EV_VER_PROG: return ProgramData::TestProgram_DiagnosticMode::Verification; break;
        case EV_SUPPORT_DIAG: return ProgramData::TestProgram_DiagnosticMode::SupportDiagnostic; break;
        case EV_DIAG_PROG: return ProgramData::TestProgram_DiagnosticMode::Diagnostic; break;
        case UDSBoardUser: return ProgramData::TestProgram_DiagnosticMode::UDSBoardUser; break;
        case UDSEngDev: return ProgramData::TestProgram_DiagnosticMode::UDSEngDev; break;
        }
        return ProgramData::TestProgram_DiagnosticMode::DeviceProgram;
    }

    inline EV_IO_TYPE convert(ProgramData::IOStreamType input)
    {
        switch (input)
        {
        case ProgramData::IOStreamType::XtermIO: return EV_IO_TYPE_XTERM; break;
        case ProgramData::IOStreamType::EmacsIO: return EV_IO_TYPE_EMACS; break;
        case ProgramData::IOStreamType::PrinterIO: return EV_IO_TYPE_PRINTER; break;
        case ProgramData::IOStreamType::FileIO: return EV_IO_TYPE_FILE; break;
        case ProgramData::IOStreamType::DataViewIO: return EV_IO_TYPE_DATAVIEWER; break;
        case ProgramData::IOStreamType::TliIO: return EV_IO_TYPE_TLI; break;
        case ProgramData::IOStreamType::UtliIO: return EV_IO_TYPE_UTLI; break;
        case ProgramData::IOStreamType::SocketIO: return EV_IO_TYPE_SOCKET; break;
        case ProgramData::IOStreamType::UsocketIO: return EV_IO_TYPE_USOCKET; break;
        case ProgramData::IOStreamType::StreamIO: return EV_IO_TYPE_STREAM; break;
        }
        return EV_IO_TYPE_END;
    }

    inline ProgramData::IOStreamType convert(EV_IO_TYPE input)
    {
        switch (input)
        {
        case EV_IO_TYPE_XTERM: return ProgramData::IOStreamType::XtermIO; break;
        case EV_IO_TYPE_EMACS: return ProgramData::IOStreamType::EmacsIO; break;
        case EV_IO_TYPE_PRINTER: return ProgramData::IOStreamType::PrinterIO; break;
        case EV_IO_TYPE_FILE: return ProgramData::IOStreamType::FileIO; break;
        case EV_IO_TYPE_DATAVIEWER: return ProgramData::IOStreamType::DataViewIO; break;
        case EV_IO_TYPE_TLI: return ProgramData::IOStreamType::TliIO; break;
        case EV_IO_TYPE_UTLI: return ProgramData::IOStreamType::UtliIO; break;
        case EV_IO_TYPE_SOCKET: return ProgramData::IOStreamType::SocketIO; break;
        case EV_IO_TYPE_USOCKET: return ProgramData::IOStreamType::UsocketIO; break;
        case EV_IO_TYPE_STREAM: return ProgramData::IOStreamType::StreamIO; break;
        }
        return ProgramData::IOStreamType::XtermIO;
    }
}}
