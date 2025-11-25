#pragma once

#include "UipcBufferedSocket.h"
#include "UipcObject.h"
#include <mutex>
#include <string>
#include <stdio.h>
#include <vector>

namespace LTXC { namespace Uipc {
    class Comms
    {
    public:
        Comms();
        Comms(const IpAddress& ipAddress);
        Comms(RawSocket sock);
        virtual ~Comms();

        bool isSockValid() const;

        void checkExceptions();
        void destroyObject(uint32_t objectId);
        void writeMethodCall(uint32_t objectId, uint32_t methodSignatureCrc);

        void setBufferSize(int size);
        void shutdown();
        bool skipField();
        void skipStructure();

        // Peeks a single character

        int8_t peek();

        // All types need to be known fixed sizes.

        bool                     readBool();
        int8_t                   readChar();
        uint8_t                  readByte();
        int16_t                  readShort();
        uint16_t                 readUshort();
        int32_t                  readInt();
        uint32_t                 readUint();
        int64_t                  readLong();
        uint64_t                 readUlong();
        float                    readFloat();
        double                   readDouble();
        std::string              readString();
        Object                   readObject();
        std::vector<bool>        readArrayOfBool();
        std::vector<int8_t>      readArrayOfChar();
        std::vector<uint8_t>     readArrayOfByte();
        std::vector<int16_t>     readArrayOfShort();
        std::vector<uint16_t>    readArrayOfUshort();
        std::vector<int32_t>     readArrayOfInt();
        std::vector<uint32_t>    readArrayOfUint();
        std::vector<int64_t>     readArrayOfLong();
        std::vector<uint64_t>    readArrayOfUlong();
        std::vector<float>       readArrayOfFloat();
        std::vector<double>      readArrayOfDouble();
        std::vector<std::string> readArrayOfString();

        size_t readArrayHeader(char expect);
        void   readEndOfData();

        void writeBool(bool val);
        void writeChar(int8_t val);
        void writeByte(uint8_t val);
        void writeShort(int16_t val);
        void writeUshort(uint16_t val);
        void writeInt(int32_t val);
        void writeUint(uint32_t val);
        void writeLong(int64_t val);
        void writeUlong(uint64_t val);
        void writeFloat(float val);
        void writeDouble(double val);
        void writeString(const std::string& val);
        void writeObject(const Object& val);
        void writeArrayOfBool(const std::vector<bool>& val);
        void writeArrayOfChar(const std::vector<int8_t>& val);
        void writeArrayOfByte(const std::vector<uint8_t>& val);
        void writeArrayOfShort(const std::vector<int16_t>& val);
        void writeArrayOfUshort(const std::vector<uint16_t>& val);
        void writeArrayOfInt(const std::vector<int32_t>& val);
        void writeArrayOfUint(const std::vector<uint32_t>& val);
        void writeArrayOfLong(const std::vector<int64_t>& val);
        void writeArrayOfUlong(const std::vector<uint64_t>& val);
        void writeArrayOfFloat(const std::vector<float>& val);
        void writeArrayOfDouble(const std::vector<double>& val);
        void writeArrayOfString(const std::vector<std::string>& val);

        void checkFieldId(char expect);
        void writeFieldId(char id);
        void writeArrayHeader(size_t size, char id);
        void writeException(uint32_t type, const std::exception& exp);
        void writeNoException();
        void writeEndOfData();

    protected:
        char readFieldId();

        static const uint32_t crcCommsException          = 1816014717U; // = crc("LTXC::Uipc::CommsException")
        static const uint32_t crcNotImplementedException = 2259773327U; // = crc("LTXC::Uipc::NotImplementedException")
        static const uint32_t crcRemoteException         = 1998736919U; // = crc("LTXC::Uipc::RemoteException")

        void receiveClientVersion();

    private:
        void sendClientVersion();

        void skipArray();
        void skipBytes(uint64_t length);

        BufferedSocket sock;
    };
}}
