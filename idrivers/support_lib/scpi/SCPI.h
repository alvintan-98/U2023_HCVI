#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include <string>
#include <map>

namespace SCPI
{
    // this is called Message Identifier in the proposal but it's really the transfer type
    enum TRANSFER_TYPE {
        TRANSFER_TYPE_WFM_LOAD         = 0x0000, // load waveform file, encrypted
        TRANSFER_TYPE_IQ_READ          = 0x0001, // read back IQ Interleaved data, encrypted
        TRANSFER_TYPE_CAPTURE_READ     = 0x0002, // read back capture data, unencrypted
        TRANSFER_TYPE_IQ_LOAD          = 0x0003, // load IQ Interleaved data, encrypted
        TRANSFER_TYPE_IORQ_LOAD        = 0x0004, // load single waveform, encrypted
        TRANSFER_TYPE_WFM_MARKSET_LOAD = 0x0005, // load AWG Waveform marker set, encrypted
        TRANSFER_TYPE_WFM_MARKSET_READ = 0x0006, // read back AWG Waveform marker set, encrypted
        TRANSFER_TYPE_IQ_CORR_LOAD     = 0x0007, // load IQ Interleaved correction data, encrypted
        TRANSFER_TYPE_RESULT_SCALAR    = 0x0008, // read scalar result, encrypted
        TRANSFER_TYPE_RESULT_ARRAY     = 0x0009, // read array result, encrypted 
        TRANSFER_TYPE_DDC_READ         = 0x0009, // read array result, encrypted 
        TRANSFER_TYPE_MAX  // for error checking
    };

    ///////////////////////////////////////////////////////////////////////////////
    // This class declares SCPI interface and implements it in simulation mode
    class SCPI_SOCKET {
    protected: // SCPI_SOCKETS are only creatable by management interface.
        SCPI_SOCKET();
    public:
        virtual ~SCPI_SOCKET();

        /// IOStream intended for all command sending.
        virtual std::ostream &getCommandStream();

        /// Reads ASCII response upto \n with a 10sec timeout.
        virtual const std::string &ReadString();

        /// Read data array of a given size directly into user buffer with 1sec timeout
        //   Returns the actual length read into supplied buffers.
        virtual int ReadRawData   (void*,   int bufByteLen);
        virtual int ReadDoubleData(double*, int bufDblLen);
        virtual int ignoredDataBytes() const; // returns amount data ignored in ReadXData calls.
        virtual int lastTransferType() const; // returns transfer type of last ReadXData call, -1 if not valid

        /// Write double array
        virtual void WriteDouble(int transferType, unsigned numPoints, const double *data);
        /// Write a Signal Studio WFM file
        virtual void WriteWFMData(FILE *fd);

        /// Write to getCommandStream() directly. Write string implies user is creating string storage manually.
        virtual void WriteString(const std::string &command, bool newline = true);
        virtual void WriteStringFmt(const std::string& format, ...);
        virtual void WriteFmt(const std::string& format, ...);
        /// Internally utilizes ReadString.
        void ScanStringFmt(const std::string& format, ...);

        //*********************************************************
        // Depreciated interfaces. ********************************
        //  Unison does not use floats. 
        //virtual void WriteFloat(int transferType, unsigned numPoints, const float *data);
        //virtual float* ReadFloat(int& length);

        /// Depreciated:  Utilize internal buffer copy.
        virtual const void*   ReadBinary(int& length);
        virtual const double* ReadDouble(int& length);
        virtual void FreeMemory(); 

        SCPI_SOCKET(const SCPI_SOCKET&) = delete; // SCPI sockets cannot be copied/assigned.
        SCPI_SOCKET &operator=(const SCPI_SOCKET&) = delete;
    };

///////////////////////////////////////////////////////////////////////////////
// Returns pointer to SCPI socket associated with instrument,
// NULL if instrument is not installed or not valid.
// For all Keysight instruments  ("PXI_M9300A", "PXI_M9336A","PXI_M9203A", and "PXI_M9300A")
// installed in the same PXI box   will return the same socket.
//
//    List of supported instruments:
//         "PXI_M9037A"
//         "PXI_M9336A"
//         "PXI_M9203A"
//         "PXI_M9300A"
//         "PXI_X280407"

SCPI_SOCKET *GetSocket(const std::string & instrument, int instance = 0);
SCPI_SOCKET* GetSocket(int slot);

///////////////////////////////////////////////////////////////////////////////
int GetSysSlot(const std::string & instrument, int instance = 0);
int GetPxiSlot(int sysSlot);

///////////////////////////////////////////////////////////////////////////////
// Function for debugging purpose.
// Displays information associated with instruments installed in PXI box in the following form:
//
//   Instrument   Slot Host                             Port
//   ------------ ---- -------------------------------- ----
//   PXI_M9300A      5 10.10.10.1                       5025
//   PXI_X40872      8 K-M9037A-40828.ltx-credence.com  5026
//   .....
//
void  DisplayPxiInfo();

} // namespace
