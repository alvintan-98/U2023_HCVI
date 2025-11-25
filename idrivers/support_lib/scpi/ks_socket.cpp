/*************************************************************************\
* (c) Copyright 2018-2018, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
////////////////////////////////////////////////////////////////////////////////////////////////
// KS_SOCKET
////////////////////////////////////////////////////////////////////////////////////////////////
#include "ks_socket.h" // First include to assure compiles standalone

#include "cosmlib/exception/Exceptions.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "testerbus/manager/TesterBusIf.h"

#include <sys/sendfile.h>
#include <sys/stat.h>

using namespace LTXC;
using SCPI::KS_SOCKET;
using namespace std;

#define REPORT_ERROR(s) COSMOS_THROW(Cosmos::RuntimeError, std::string(s) + ".", "" )

///////////////////////////////////////////////////
/// Connects to the specified server and port.
KS_SOCKET::KS_SOCKET(const std::string &host, int port) :
        BufferPtr(NULL), BufferSize(0), _unprocessedDataBytes(0), _readTranType(-1)
{
    m_trace = getenv("UNISON_KEYSIGHT_DEBUG") != NULL;

    m_tcpPort = SCPI_PORT_KEYSIGHT_TCP;
    static char *env = getenv("SCPI_PORT_KEYSIGHT_TCP");

    if (env)
        m_tcpPort = (int32_t) strtol(env, 0, 10);

    if (m_trace)
        printf("KS_SOCKET::KS_SOCKET, hostname = %s, scpi port = %d, data port = %d\n", host.c_str(), port, m_tcpPort);

    scpi_socket.open(host, port);

    ///////////////////////////////////////////////////////////////////////////
    // Kludge for now to indicate scpiSUT test harness. In sim mode get a copy
    // of the scpiPort.
    if (port == 7123)  {
        m_tcpPort = port;
        data_socket.open(host, m_tcpPort);
        return;
    }

    scpi_socket << "SERVer:STARt " << m_tcpPort << std::endl; // Send start command.

    Cosmos::MicroSecDelay timeout(10.0 * 1e6);
    while (!timeout.isDone())
    {
        try
        {
            data_socket.open(host, m_tcpPort);
            break;
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            Cosmos::MicroSecDelay::wait(0.5 * 1e6);
        }
    }

    scpi_socket << "SERVer:STATus?" << std::endl;  // Query status and report result
    string status =  scpi_socket.gets();
    if (timeout.isDone())
    {
        REPORT_ERROR(string("KS_SOCKET: Connection to data port failed: reply on 'SERVer:STATus?' is '") + status + "'");
    }
}

/// Disconnects from the server and frees the input buffer
KS_SOCKET::~KS_SOCKET()
{
    // close tcp connection
    scpi_socket<<"SERVER:STOP"<<std::endl;
    FreeMemory();
}


unsigned char KS_SOCKET::GenerateEncryptionKey (unsigned numBytes, unsigned short tcpPort)
{
    unsigned char *l = (unsigned char*) &numBytes;
    unsigned char *p = (unsigned char*) &m_tcpPort;
    unsigned char key = l[0] + l[1] + l[2] + l[3] + p[0] + p[1];

    if (m_trace)
        printf("Encryption: size = %x, port = %x, key = %x\n",
               numBytes, m_tcpPort, key);

    return key;
}

std::ostream &KS_SOCKET::getCommandStream()
{
    return scpi_socket;
}

const std::string &KS_SOCKET::ReadString()
{
    const std::string &ret(scpi_socket.gets());
    if (m_trace)
        std::cout << "KS_SOCKET::ReadString " << ret << std::endl;
    return ret;
}

int KS_SOCKET::ReadRawData(void *bufPtr, int bufSize)
{
    char transferType;
    unsigned byteCount;
    bool encrypt(true);

    // Get prefix character
    data_socket.read(&transferType, 1, 10);
    _readTranType = transferType;

    // DIG capture data is not encrypted
    if ((transferType == TRANSFER_TYPE_CAPTURE_READ) ||
        (transferType == TRANSFER_TYPE_DDC_READ)) encrypt = false;

    // Get byte count
    data_socket.read(&byteCount, sizeof(byteCount), 10);
    
    int rdSize(byteCount); // byteCount needed for encryption
    if (rdSize >= bufSize) {
        _unprocessedDataBytes = byteCount - bufSize;
        rdSize = bufSize; // Cannot over run user buffer.
    }
    else _unprocessedDataBytes = 0;
    // Read the data directly into the user buffer.
    data_socket.read(bufPtr, rdSize, 30);
    if (_unprocessedDataBytes != 0)
        data_socket.ignore(_unprocessedDataBytes, 30.0);

#ifdef DEBUG_SCPI
    printf("KS_SOCKET::ReadBinary, byteCount = %s\n", byteCount);
#endif

    if (encrypt) {

        unsigned char key = GenerateEncryptionKey(byteCount, m_tcpPort);

        char *bufptr = (char*) bufPtr;
        for (int i = 0; i < rdSize; i++) {
            *bufptr = *bufptr ^ key;
            bufptr++;
        }
    }
    return rdSize;
}

// Read double array directly into user dataspace.
int KS_SOCKET::ReadDoubleData(double *dtbl, int tblSize)
{
    // Rem: KeySight uses Floats for transfer, so we read floats into the lower half of the dTbl.
    float *ftbl((float*)dtbl);
    int rdSize(ReadRawData(ftbl, (sizeof(float) * tblSize)));
    int numFloats(rdSize / sizeof(float));
    if (numFloats > tblSize) 
        numFloats = tblSize; // Cannot overrun table size.

    for(int i(numFloats); --i >= 0; )
        dtbl[i] = ftbl[i]; // **** Must work from hi to lo index so we expand into the unread space.

    return numFloats;
}

void KS_SOCKET::LoadMarkers(const unsigned int *markers, unsigned int numMarkers)
{
    unsigned int numBytes = numMarkers * sizeof(int);
    char* dst = (char*) malloc(numBytes + 5);
    char* pDst = dst;
    char* pSrc = (char*) markers;

    *pDst++ = (char) TRANSFER_TYPE_WFM_MARKSET_LOAD;
    *pDst++ = (char) (numBytes >> 0);
    *pDst++ = (char) (numBytes >> 8);
    *pDst++ = (char) (numBytes >> 16);
    *pDst++ = (char) (numBytes >> 24);

    unsigned char key = GenerateEncryptionKey(numBytes, m_tcpPort);

    for (unsigned int i = 0; i < numBytes; i++)
    {
        *pDst++ = *pSrc++ ^ key;
    }

    data_socket.write(dst, numBytes + 5);
    data_socket.flush();
    free(dst);
}

vector<unsigned int> KS_SOCKET::ReadMarkers()
{
    uint8_t transferType;
    uint32_t numBytes;

    data_socket.read(&transferType, sizeof(transferType), 30.0);
    data_socket.read(&numBytes, sizeof(numBytes), 30.0);

    vector<unsigned int> markers(numBytes / sizeof(int));
    data_socket.read(markers.data(), numBytes, 30.0);

    unsigned char key = GenerateEncryptionKey(numBytes, m_tcpPort);

    char* pDst = (char*) markers.data();
    for (unsigned int i = 0; i < numBytes; i++)
    {
        *pDst++ ^= key;
    }

    return markers;
}

void KS_SOCKET::WriteDouble(int transferType, unsigned numPoints, const double *data)
{
    if(m_trace)
        printf("KS_SOCKET::WriteDouble, ID = %d, numPoints = %u\n", transferType, numPoints);

    // Always encrypt
    bool encrypt = true;

    unsigned dataSize = numPoints*sizeof(float);
    data_socket.put((char) transferType);
    data_socket.write((char*)&dataSize, sizeof(dataSize));

    if (encrypt) {

        unsigned char key = GenerateEncryptionKey(dataSize, m_tcpPort);

        for (unsigned i(0); i < numPoints; i++) {
            float point = (float)data[i];
            unsigned char *dptr((unsigned char*)&point);
            for (int j(sizeof(float)); j > 0; --j)
                data_socket.put(*dptr++ ^ key);
        }
    }
    else
        for (unsigned i(0); i < numPoints; ++i) {
            float point((float)data[i]); // Convert double to float.
            data_socket.write((char*)&point, sizeof(float));
        }

    data_socket.flush(); // Send full buffer contents.
}

void KS_SOCKET::WriteWFMData(FILE *f)
{
    if(m_trace)
        printf("KS_SOCKET::WriteWFMData\n");

    int fd = fileno(f);

    // Get its size
    struct stat st;
    fstat(fd, &st);
    int dataSize(st.st_size);

    // Send the header
    data_socket.put(TRANSFER_TYPE_WFM_LOAD);
    data_socket.write((char*)&dataSize, sizeof(dataSize));
    data_socket.flush(); // Assure iostreamBuffer is flushed (with header information) before we issue sendfile with the raw socket fd.
    int dataTransferred(0); // Now send the file data directly using the socket and file fd's.
    while (dataTransferred < dataSize) {
        int ret(sendfile(data_socket, fd, NULL, dataSize));  // for sendifle consider (iy may be faster) employing TCP_CORK mode on data.fd instead of TCP_NODELAY, then restore it TCP_NODELAY;
        if ((ret < 0) || ((ret == 0) && (dataTransferred < dataSize))) {
            REPORT_ERROR("SCPI: Error sending WFM file");
            break;
        }
        else
            dataTransferred += ret;
    }
}

//---------------------------------------------------------------------------------------
// Depreciated: These have internal buffer usage.
const void* KS_SOCKET::ReadBinary(int& length)
{
    char transferType;
    unsigned byteCount;
    bool encrypt = 1;

    // Get prefix character
    data_socket.read(&transferType, 1, 10.0);
    if      (transferType == TRANSFER_TYPE_IQ_READ)      encrypt = true;
    else if (transferType == TRANSFER_TYPE_CAPTURE_READ) encrypt = false;
    else {
        //FIXME
        //        REPORT_ERROR("SCPI: Invalid binary data");
        //return NULL;
    }
    // Get byte count
    data_socket.read(&byteCount, sizeof(byteCount), 10.0);
    std::cout<<" KS-SCPI:ReadBinary type: "<<transferType
             <<" numBytes "<<byteCount
             <<std::endl;

    // Resize the buffer if necessary
    unsigned needSize(byteCount*2); // 2x for float to double expansion
    if (BufferSize < needSize) {
        if (BufferPtr) free(BufferPtr);
        BufferPtr  = malloc(needSize);
        if (!BufferPtr) {
            BufferSize = 0;
            REPORT_ERROR("SCPI: Insufficient memory");
            return NULL;
        }
        BufferSize = needSize;
     }
    // Read the data
    int numBytes = data_socket.read(BufferPtr, byteCount, 30.0); //default timeout is 1.0 second

#ifdef DEBUG_SCPI
    printf("KS_SOCKET::ReadBinary, byteCount = %s\n", byteCount);
#endif

    if (encrypt) {

        unsigned char key = GenerateEncryptionKey(byteCount, m_tcpPort);

        char *bufptr = (char*) BufferPtr;
        for (unsigned i = 0; i < byteCount; i++) {
            *bufptr = *bufptr ^ key;
            bufptr++;
        }
    }
    length = byteCount;
    return BufferPtr;
}

/// Reads a double array and returns the length as well.
const double* KS_SOCKET::ReadDouble(int& length)
{
    int byteLen;
    const void *btbl(ReadBinary(byteLen));

    int numVals = byteLen    / sizeof(float);
    int maxVals = BufferSize / sizeof(double);
    if (numVals > maxVals) { // Should not happen but check just incase.
        if (btbl == BufferPtr) numVals = maxVals;
        else { // Separate buffers due to subclassing.
            int needSize(numVals * sizeof(double));
            if (BufferPtr) free(BufferPtr);
            BufferPtr = malloc(needSize);
            if (!BufferPtr) {
                BufferSize = 0;
                REPORT_ERROR("SCPI: Insufficient memory");
                return NULL;
            }
            BufferSize = needSize;
        }
    }
    const float *ftbl(static_cast<const float*> (btbl));
    double *dtbl(static_cast<double*>(BufferPtr));
    for(int i(numVals); --i >= 0; )
        dtbl[i] = ftbl[i]; // **** Must work from hi to lo index so we expand into the unread space.

    length = numVals;
    return dtbl;
}

#ifdef skipit
//---------------------------------------------------------------------------------------
// Depreciated: Unison does not use floats. 

/// Reads a float array and returns the length as well.
float* KS_SOCKET::ReadFloat(int& length)
{
    void* ptr = ReadBinary(length);

    // Fix the enddiannes - comment out, should be ok if sending little endian
    // length /= sizeof(double);
    // int64_t* start_ptr = (int64_t*)ptr;
    // int64_t* stop_ptr = start_ptr + length;
    // while (start_ptr < stop_ptr)
    //     {
    //         *start_ptr = __builtin_bswap64(*start_ptr);
    //         ++start_ptr;
    //     }

#ifdef DEBUG_SCPI
    printf("KS_SOCKET::ReadFloat, length = %s\n", length);
#endif

    length /= sizeof(float);
    return (float*)ptr;
}

void KS_SOCKET::WriteFloat(int transferType, unsigned numPoints, const float *data)
{
    if(m_trace)
        printf("KS_SOCKET::WriteFloat, ID = %d, numPoints = %u\n", transferType, numPoints);

    // Always encrypt
    bool encrypt = true;

    unsigned dataSize = numPoints*sizeof(float);
    data_socket.put((char) transferType);
    data_socket.write((char*)&dataSize, sizeof(dataSize));
    if (!encrypt) data_socket.write((char*)data, dataSize);
    else {

        unsigned char key = GenerateEncryptionKey(dataSize, m_tcpPort);

        unsigned char *dptr((unsigned char*)data);
        for (int i(0); i < dataSize; ++i) 
            data_socket.put(*dptr++ ^ key);
    }
    data_socket.flush(); // Send full buffer contents.
}
#endif

//---------------------------------------------------------------------------------------
// Depreciated: User owns buffers.
/// Frees the internal buffer from the last read to reduce the memory usage.
/** The buffer will be reused otherwise. */
void KS_SOCKET::FreeMemory()
{
    if (BufferPtr) {
        free(BufferPtr);
        BufferSize = 0;
        BufferPtr = 0;
    }
}

