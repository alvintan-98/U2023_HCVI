#include "UipcComms.h"
#include "UipcBufferedSocket.h"
#include "UipcException.h"
#include "UipcPortsDir.h"
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <unordered_map>
#include <thread>
#include <sstream>
#ifdef __linux__
#include <netdb.h>
#endif

using namespace std;
using namespace LTXC::Uipc;

// Some precalculated CRC hashes.

const uint32_t crcIpAddr   = 0xb407fde9; // = crc("hostname")
const uint32_t crcPort     = 0x43915dcc; // = crc("port")
const uint32_t crcPid      = 0x5550c4ed; // = crc("pid")
const uint32_t crcClassId  = 0xb80f90ac; // = crc("classId")
const uint32_t crcObjectId = 0x99722ddf; // = crc("objectId")
const uint32_t crcWhat     = 0xbae63262; // = crc("what")


Comms::Comms()
{
}


Comms::Comms(const IpAddress& ipAddress)
    : sock(ipAddress)
{
    // Need to negotiate versions on the first connection.

    sendClientVersion();
}


Comms::Comms(RawSocket sock)
    : sock(sock)
{
}


Comms::~Comms()
{
}


bool Comms::isSockValid() const
{
    return sock.isValid();
}


void Comms::checkExceptions()
{
    // No mutex lock here because it is done by the caller.

    char id = readFieldId();

    // Did we receive an exception?

    if (id == 'n')
        return;
    else if (id != 'x')
        throw CommsException("socket communications error, exception info not returned");

    // Yes, so decode it.

    uint32_t type = readUint();

    readUint(); // Skip fields

    readUint(); // Skip member

    string what = readString();

    // And throw it.

    switch (type)
    {
    case crcCommsException:
        throw CommsException(what);

    case crcNotImplementedException:
        throw NotImplementedException(what);

    case crcRemoteException:
        throw RemoteException(what);
    }
}

void Comms::destroyObject(uint32_t objectId)
{
    writeFieldId('D');
    writeUint(objectId);
    writeEndOfData();

    checkExceptions();
    readEndOfData();
}


void Comms::writeMethodCall(uint32_t objectId, uint32_t methodSignatureCrc)
{
    writeFieldId('M');
    writeUint(objectId);
    writeUint(methodSignatureCrc);
}


void Comms::setBufferSize(int size)
{
    sock.setBufferSize(size);
}


void Comms::shutdown()
{
    sock.shutdown();
}


bool Comms::skipField()
{
    uint64_t length;

    // What type are we to skip?

    char id = readFieldId();

    // End of data?

    if (id == 'e')
        return false;

    // Skip each type of field.

    switch (id)
    {
    case '0':
        skipBytes(1);
        break;
    case '1':
        skipBytes(2);
        break;
    case '2':
        skipBytes(4);
        break;
    case '3':
        skipBytes(8);
        break;
    case '4':
        skipBytes(16);
        break;
    case '5':
        skipBytes(32);
        break;
    case '6':
        skipBytes(64);
        break;
    case '7':
        skipBytes(128);
        break;
    case '8':
        skipBytes(256);
        break;
    case 'a': // Array
        skipArray();
        break;
    case 'b': // Bool
        skipBytes(1);
        break;
    case 's': // Structure
    case 'o': // Object reference
        skipStructure();
        break;
    case 't': // String
        sock.read(&length, 8);
        skipBytes(length);
        break;
    default:
        throw CommsException("socket communications error, unknown field id");
    }

    return true;
}


void Comms::skipArray()
{
    // How many elements does the array have?

    uint64_t length = readUlong();

    // What type are we to skip?

    char id = readFieldId();

    // Note: Fixed sized elements have a single id followed by all
    // the elements. Variable sized elements have an id per element.

    switch (id)
    {
    case '0':
        skipBytes(length);
        break;
    case '1':
        skipBytes(length * 2);
        break;
    case '2':
        skipBytes(length * 4);
        break;
    case '3':
        skipBytes(length * 8);
        break;
    case '4':
        skipBytes(length * 16);
        break;
    case '5':
        skipBytes(length * 32);
        break;
    case '6':
        skipBytes(length * 64);
        break;
    case '7':
        skipBytes(length * 128);
        break;
    case '8':
        skipBytes(length * 256);
        break;
    case 'b':
        skipBytes(length + 7 / 8);
        break;
    case 'a': // Array
    case 'e': // Enum
    case 's': // Structure
    case 'o': // Object reference
    case 't': // String
        for (uint32_t i = 0; i != length; ++i)
            skipField();
        break;
    }
}


void Comms::skipStructure()
{
    // How many members does the structure have?
    uint32_t length = readUint();

    for (uint32_t i = 0; i != length; ++i)
    {
        skipField(); // The crc'ed member name.
        skipField(); // The member's value.
    }
}


//-----------------------------------------------------------------------------
//
// Reads and ignores the specified number of bytes from the socket.
//
//-----------------------------------------------------------------------------

void Comms::skipBytes(uint64_t length)
{
    const uint64_t Size = 1024;
    unsigned char  buffer[Size];

    // Read full buffers first.

    for (uint64_t i = 0; i != length / Size; ++i)
        sock.read(&buffer, Size);

    // Now read any remainder

    sock.read(&buffer, length % Size);
}


//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

int8_t Comms::peek()
{
    uint8_t val;

    sock.read(&val, 1);
    sock.pushback(val);

    return val;
}


bool Comms::readBool()
{
    bool val;
    checkFieldId('b');

    unsigned char byte;
    sock.read(&byte, 1);

    val = byte ? 1 : 0;
    return val;
}


int8_t Comms::readChar()
{
    int8_t val;
    checkFieldId('0');
    sock.read(&val, 1);
    return val;
}


uint8_t Comms::readByte()
{
    uint8_t val;
    checkFieldId('0');
    sock.read(&val, 1);
    return val;
}


// The length to read from the socket is hard-coded because this can never change (as long as we want backwards compatibility).

int16_t Comms::readShort()
{
    int16_t val;
    checkFieldId('1');
    sock.read(&val, 2);
    return val;
}


uint16_t Comms::readUshort()
{
    uint16_t val;
    checkFieldId('1');
    sock.read(&val, 2);
    return val;
}


int32_t Comms::readInt()
{
    int32_t val;
    checkFieldId('2');
    sock.read(&val, 4);
    return val;
}


uint32_t Comms::readUint()
{
    uint32_t val;
    checkFieldId('2');
    sock.read(&val, 4);
    return val;
}


int64_t Comms::readLong()
{
    int64_t val;
    checkFieldId('3');
    sock.read(&val, 8);
    return val;
}


uint64_t Comms::readUlong()
{
    uint64_t val;
    checkFieldId('3');
    sock.read(&val, 8);
    return val;
}


float Comms::readFloat()
{
    float val;
    checkFieldId('2');
    sock.read(&val, 4);
    return val;
}


double Comms::readDouble()
{
    double val;
    checkFieldId('3');
    sock.read(&val, 8);
    return val;
}


string Comms::readString()
{
    string str;
    checkFieldId('t');

    uint64_t length;
    sock.read(&length, 8);

#if (__SIZEOF_SIZE_T__ == 4)
    if (length > SIZE_MAX)
        throw CommsException("socket communications error, array size too big for a 32-bit system");
#endif

    str.resize((size_t)length, ' ');
    sock.read((void*)str.data(), (size_t)length); // Hack!!

    return str;
}


Object Comms::readObject()
{
    Object obj;
    obj.oref = make_shared<ObjectReference>();

    obj.oref->pid      = 0;
    obj.oref->objectId = 0;
    obj.oref->classId  = 0;

    checkFieldId('o');

    uint32_t length = readUint();

    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = readUint();

        switch (member)
        {
        case crcIpAddr:
            obj.oref->ipAddress.host = readString();
            break;
        case crcPort:
            obj.oref->ipAddress.port = readUshort();
            break;
        case crcPid:
            obj.oref->pid = readInt();
            break;
        case crcClassId:
            obj.oref->classId = readUint();
            break;
        case crcObjectId:
            obj.oref->objectId = readUint();
            break;
        default:
            skipField();
            break;
        }
    }
    return obj;
}


//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

vector<bool> Comms::readArrayOfBool()
{
    vector<bool> val;
    size_t       length = readArrayHeader('b');
    val.resize(length);

#ifdef __linux__
#ifdef __clang__
    auto  it   = val.begin();
    auto* bits = *reinterpret_cast<unsigned long**>(&it); // libc++ hack!
#else
    auto* bits = val.begin()._M_p; // Hack!
#endif
    sock.read(bits, (val.size() + 7) / 8);
#else
    // This is very inefficient, figure out a better way someday...

    for (size_t i = 0; i < length; i += 8)
    {
        unsigned char byte;
        sock.read(&byte, 1);

        for (size_t j = 0; (j < 8) && (i + j < length); ++j)
        {
            val[i + j] = (byte & (1 << j)) ? true : false;
        }
    }
#endif

    return val;
}


vector<int8_t> Comms::readArrayOfChar()
{
    vector<int8_t> val;
    size_t         length = readArrayHeader('0');
    val.resize(length);

    if (length > 0)
        sock.read(&val[0], length);

    return val;
}


vector<uint8_t> Comms::readArrayOfByte()
{
    vector<uint8_t> val;
    size_t          length = readArrayHeader('0');
    val.resize(length);

    if (length > 0)
        sock.read(&val[0], length);

    return val;
}


vector<int16_t> Comms::readArrayOfShort()
{
    vector<int16_t> val;
    size_t          length = readArrayHeader('1');
    val.resize(length);

    if (length > 0)
        sock.read(&val[0], length * 2);

    return val;
}


vector<uint16_t> Comms::readArrayOfUshort()
{
    vector<uint16_t> val;
    size_t           length = readArrayHeader('1');
    val.resize(length);

    if (length > 0)
        sock.read(&val[0], length * 2);

    return val;
}


vector<int32_t> Comms::readArrayOfInt()
{
    vector<int32_t> val;
    size_t          length = readArrayHeader('2');
    val.resize(length);

    if (length > 0)
        sock.read(&val[0], length * 4);

    return val;
}


vector<uint32_t> Comms::readArrayOfUint()
{
    vector<uint32_t> val;
    size_t           length = readArrayHeader('2');
    val.resize(length);

    if (length > 0)
        sock.read(&val[0], length * 4);

    return val;
}


vector<int64_t> Comms::readArrayOfLong()
{
    vector<int64_t> val;
    size_t          length = readArrayHeader('3');
    val.resize(length);

    if (length > 0)
        sock.read(&val[0], length * 8);

    return val;
}


vector<uint64_t> Comms::readArrayOfUlong()
{
    vector<uint64_t> val;
    size_t           length = readArrayHeader('3');
    val.resize(length);

    if (length > 0)
        sock.read(&val[0], length * 8);

    return val;
}


vector<float> Comms::readArrayOfFloat()
{
    vector<float> val;
    size_t        length = readArrayHeader('2');
    val.resize(length);

    if (length > 0)
        sock.read(&val[0], length * 4);

    return val;
}


vector<double> Comms::readArrayOfDouble()
{
    vector<double> val;
    size_t         length = readArrayHeader('3');
    val.resize(length);

    if (length > 0)
        sock.read(&val[0], length * 8);

    return val;
}


vector<string> Comms::readArrayOfString()
{
    vector<string> val;
    size_t         length = readArrayHeader('t');
    val.resize(length);

    for (auto it = val.begin(); it != val.end(); ++it)
        *it = readString();

    return val;
}


//-----------------------------------------------------------------------------
//
// For compatibility between 64-bit and 32-bit clients and servers, we always
// transfer the array size as a 64-bit value even if we are on a 32-bit system.
//
//-----------------------------------------------------------------------------

size_t Comms::readArrayHeader(char expect)
{
    checkFieldId('a');

    // Handling the array length is a bit tricky on 32-bit systems.

    uint64_t length = readUlong();

#if (__SIZEOF_SIZE_T__ == 4)
    if (length > SIZE_MAX)
        throw CommsException("socket communications error, array size too big for a 32-bit system");
#endif

    // Array length is good

    checkFieldId(expect);

    return (size_t)length;
}


//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

void Comms::writeBool(bool val)
{
    writeFieldId('b');

    unsigned char byte = val ? 1 : 0;
    sock.write(&byte, 1);
}


void Comms::writeChar(int8_t val)
{
    writeFieldId('0');
    sock.write(&val, 1);
}


void Comms::writeByte(uint8_t val)
{
    writeFieldId('0');
    sock.write(&val, 1);
}


void Comms::writeShort(int16_t val)
{
    writeFieldId('1');
    sock.write(&val, 2);
}


void Comms::writeUshort(uint16_t val)
{
    writeFieldId('1');
    sock.write(&val, 2);
}


void Comms::writeInt(int32_t val)
{
    writeFieldId('2');
    sock.write(&val, 4);
}


void Comms::writeUint(uint32_t val)
{
    writeFieldId('2');
    sock.write(&val, 4);
}


void Comms::writeLong(int64_t val)
{
    writeFieldId('3');
    sock.write(&val, 8);
}


void Comms::writeUlong(uint64_t val)
{
    writeFieldId('3');
    sock.write(&val, 8);
}


void Comms::writeFloat(float val)
{
    writeFieldId('2');
    sock.write(&val, 4);
}


void Comms::writeDouble(double val)
{
    writeFieldId('3');
    sock.write(&val, 8);
}


void Comms::writeString(const string& str)
{
    writeFieldId('t');

    uint64_t size = str.length();
    sock.write(&size, 8);
    sock.write(str.c_str(), (size_t)size);
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void Comms::writeObject(const Object& obj)
{
    writeFieldId('o');
    writeUint(5);

    // If, for example, an object was passed to us from another server, then
    // the IP address in the object reference will already be filled in.
    // However, if we are serving the object ourself, then the IP address is
    // blank. That is because at the time of construction of the object we did
    // not know what IP address to use. The server may be running on a system
    // with multiple interfaces and hence multiple IP addresses. However, when
    // a client connects to our server it connects to one particular IP
    // address. So from the clients point of view, that IP address is the
    // server's IP address. We can find that resolved IP address just by asking
    // the socket for it's own IP address.

    writeUint(crcIpAddr);
    if (obj.oref->ipAddress.host.empty())
        writeString(sock.getHostName());
    else
        writeString(obj.oref->ipAddress.host);

    writeUint(crcPort);
    writeUshort(obj.oref->ipAddress.port);

    writeUint(crcPid);
    writeInt(obj.oref->pid);

    writeUint(crcClassId);
    writeUint(obj.oref->classId);

    writeUint(crcObjectId);
    writeUint(obj.oref->objectId);
}


//-----------------------------------------------------------------------------
//
//
//
//-----------------------------------------------------------------------------

void Comms::writeArrayOfBool(const vector<bool>& val)
{
    size_t size = val.size();
    writeArrayHeader(size, 'b');

#ifdef __linux__
    // Write all the bytes except the last one if it is incomplete.

#ifdef __clang__
    auto  it   = val.begin();
    auto* bits = *reinterpret_cast<unsigned long**>(&it); // libc++ hack!
#else
    auto* bits = val.begin()._M_p; // Hack!
#endif

    sock.write(bits, size / 8);

    // Do the last byte separately because it has trailing uninitialized bits.
    // Strictly speaking we don't have to do this because we could just
    // transfer the uninitialized bits, but valgrind will complain when we
    // access them.

    size_t remainder = size % 8;
    if (remainder != 0)
    {
        uint8_t byte = ((uint8_t*)bits)[size / 8];
        uint8_t mask = uint8_t(0xFF >> (8 - remainder));

        byte &= mask;
        sock.write(&byte, 1);
    }
#else
    // This is very inefficient, figure out a better way someday...

    for (size_t i = 0; i < size; i += 8)
    {
        unsigned char byte = 0;
        for (size_t j = 0; (j < 8) && (i + j < size); ++j)
        {
            byte |= val[i + j] << j;
        }

        sock.write(&byte, 1);
    }
#endif
}


void Comms::writeArrayOfChar(const vector<int8_t>& val)
{
    writeArrayHeader(val.size(), '0');

    if (!val.empty())
        sock.write(&val[0], val.size());
}


void Comms::writeArrayOfByte(const vector<uint8_t>& val)
{
    writeArrayHeader(val.size(), '0');

    if (!val.empty())
        sock.write(&val[0], val.size());
}


void Comms::writeArrayOfShort(const vector<int16_t>& val)
{
    writeArrayHeader(val.size(), '1');

    if (!val.empty())
        sock.write(&val[0], val.size() * 2);
}


void Comms::writeArrayOfUshort(const vector<uint16_t>& val)
{
    writeArrayHeader(val.size(), '1');

    if (!val.empty())
        sock.write(&val[0], val.size() * 2);
}


void Comms::writeArrayOfInt(const vector<int32_t>& val)
{
    writeArrayHeader(val.size(), '2');

    if (!val.empty())
        sock.write(&val[0], val.size() * 4);
}


void Comms::writeArrayOfUint(const vector<uint32_t>& val)
{
    writeArrayHeader(val.size(), '2');

    if (!val.empty())
        sock.write(&val[0], val.size() * 4);
}


void Comms::writeArrayOfLong(const vector<int64_t>& val)
{
    writeArrayHeader(val.size(), '3');

    if (!val.empty())
        sock.write(&val[0], val.size() * 8);
}


void Comms::writeArrayOfUlong(const vector<uint64_t>& val)
{
    writeArrayHeader(val.size(), '3');

    if (!val.empty())
        sock.write(&val[0], val.size() * 8);
}


void Comms::writeArrayOfFloat(const vector<float>& val)
{
    writeArrayHeader(val.size(), '2');

    if (!val.empty())
        sock.write(&val[0], val.size() * 4);
}


void Comms::writeArrayOfDouble(const vector<double>& val)
{
    writeArrayHeader(val.size(), '3');

    if (!val.empty())
        sock.write(&val[0], val.size() * 8);
}


void Comms::writeArrayOfString(const vector<string>& val)
{
    writeArrayHeader(val.size(), 't');

    for (auto it = val.begin(); it != val.end(); ++it)
        writeString(*it);
}


//-----------------------------------------------------------------------------
//
// For compatibility between 64-bit and 32-bit clients and servers, we always
// transfer the array size as a 64-bit value even if we are on a 32-bit system.
//
//-----------------------------------------------------------------------------

void Comms::writeArrayHeader(size_t size, char id)
{
    writeFieldId('a');
    writeUlong(size);
    writeFieldId(id);
}


void Comms::writeException(uint32_t type, const std::exception& exp)
{
    writeFieldId('x');
    writeUint(type);
    writeUint(1); // It contains 1 field.
    writeUint(crcWhat);
    writeString(exp.what());

    sock.flush();
}


void Comms::writeNoException()
{
    writeFieldId('n');
}


//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

void Comms::writeEndOfData()
{
    writeFieldId('e');
    sock.flush();
}


void Comms::readEndOfData()
{
    checkFieldId('e');
}


//-----------------------------------------------------------------------------
//
// Field ids for specific types:
//
// b - boolean
// t - string (aka text)
// s - structure
// u - union
// a - array
// o - object reference
// x - exception
// n - no exception
// e - end of data
//
// Numeric field ids specify the size of the data, 2**N:
//
// 0 -> 1 byte (e.g: char or byte)
// 1 -> 2 bytes (e.g: short or unsigned short)
// 2 -> 4 bytes (e.g: int, unsigned int or float)
// 3 -> 8 bytes (e.g: long, unsigned long or double)
// 4 -> 16 bytes (e.g: long double)
//
// Field ids for commands:
//
// C - writeCreateObject
// D - writeDestroyObject
// M - writeMethodCall
// I - writeConnectionInfo
// N - getNamedObject
//
//-----------------------------------------------------------------------------

void Comms::writeFieldId(char id)
{
    sock.write(&id, 1);
}


//-----------------------------------------------------------------------------
//
// The field id is a single byte which describes the type of the following
// field. It is a character for complex types, e.g: 'a' for array and 's' for
// structure, or a size for simple types. E.g: '0' = 2^0 = 1 byte, '1' = 2^1
// = 2 bytes, etc.
//
//-----------------------------------------------------------------------------

char Comms::readFieldId()
{
    char ch;

    sock.read(&ch, 1);

    return ch;
}


void Comms::checkFieldId(char expect)
{
    char id = readFieldId();

    if (id != expect)
    {
        stringstream error;
        error << "socket communications error, unexpected field id, ";
        error << "expected " << expect << " received " << id;
        throw CommsException(error.str());
    }
}


//-----------------------------------------------------------------------------
//
// The Uipc protocol version numbers are transmitted as plain ascii text
// rather than being encoded. This is so that they are easier to check
// even for non-uipc clients/servers.
//
//-----------------------------------------------------------------------------

void Comms::receiveClientVersion()
{
    // Read and ignore the client's version info. We ignore it for
    // now because we don't support mixing old and new versions yet.
    // We read one character at a time until we get the trailing \0
    // because we don't know how long the version string will be.

    char ch;

    do
    {
        sock.read(&ch, 1);
    } while (ch != '\0');

    // Tell the client the protocol version we support. If there is mismatch
    // between the versions, then the client will take care of it.

    const char* serverVersion = "UIPC/2.0";

    sock.write(serverVersion, strlen(serverVersion) + 1); // +1 to include trailing '\0'
    sock.flush();
}

//-----------------------------------------------------------------------------
//
// The Uipc content identifier and version numbers are transmitted as plain
// ascii rather than being encoded. This is so that they are easier to check
// even for non-uipc clients/servers.
//
//-----------------------------------------------------------------------------

void Comms::sendClientVersion()
{
    // Tell the server what version we are.

    const char* clientVersion = "UIPC/2.0"; // Similar to an HTTP header

    sock.write(clientVersion, strlen(clientVersion) + 1); // +1 to include trailing '\0'
    sock.flush();

    // Read the server's version one character at a time until we get the
    // trailing \0 because we don't know now long the string will be.

    string serverVersion;
    char   ch;

    do
    {
        sock.read(&ch, 1);

        if (ch)
            serverVersion += ch;
    } while (ch != '\0');

    // Make sure we match. We don't cope with mismatched
    // protocol versions at the moment.

    if (clientVersion != serverVersion)
    {
        string error = "Cannot communicate with the server, protocol version mismatch: client version ";
        error += clientVersion;
        error += ", server version " + serverVersion;

        throw CommsException(error);
    }
}
