#include "module.h"
#include "uipc/lib/UipcComms.h"

using namespace LTXC::Uipc;

template <>
void registerType<Comms>(py::module& m)
{
    py::class_<Comms, std::shared_ptr<Comms>> obj(m, "Comms");

    obj
        .def("getMutex", &Comms::getMutex, py::return_value_policy::reference_internal)
        /*.def("getIpAddr",       &Comms::getIpAddr)
        .def("getPort",         &Comms::getPort)*/
        ;

    obj
        .def("setBufferSize", &Comms::setBufferSize)
        .def("shutdown", &Comms::shutdown)
        .def("skipField", &Comms::skipField);

    obj
        .def("readBool", &Comms::readBool)
        .def("readChar", &Comms::readChar)
        .def("readByte", &Comms::readByte)
        .def("readShort", &Comms::readShort)
        .def("readUshort", &Comms::readUshort)
        .def("readInt", &Comms::readInt)
        .def("readUint", &Comms::readUint)
        .def("readLong", &Comms::readLong)
        .def("readUlong", &Comms::readUlong)
        .def("readFloat", &Comms::readFloat)
        .def("readDouble", &Comms::readDouble)
        .def("readString", &Comms::readString)
        .def("readObject", &Comms::readObject)
        .def("readArrayOfBool", &Comms::readArrayOfBool)
        .def("readArrayOfChar", &Comms::readArrayOfChar)
        .def("readArrayOfByte", &Comms::readArrayOfByte)
        .def("readArrayOfShort", &Comms::readArrayOfShort)
        .def("readArrayOfUshort", &Comms::readArrayOfUshort)
        .def("readArrayOfInt", &Comms::readArrayOfInt)
        .def("readArrayOfUint", &Comms::readArrayOfUint)
        .def("readArrayOfLong", &Comms::readArrayOfLong)
        .def("readArrayOfUlong", &Comms::readArrayOfUlong)
        .def("readArrayOfFloat", &Comms::readArrayOfFloat)
        .def("readArrayOfDouble", &Comms::readArrayOfDouble)
        .def("readArrayOfString", &Comms::readArrayOfString);

    obj
        .def("readArrayHeader", &Comms::readArrayHeader)
        .def("readEndOfData", &Comms::readEndOfData);

    obj
        .def("writeBool", &Comms::writeBool)
        .def("writeChar", &Comms::writeChar)
        .def("writeByte", &Comms::writeByte)
        .def("writeShort", &Comms::writeShort)
        .def("writeUshort", &Comms::writeUshort)
        .def("writeInt", &Comms::writeInt)
        .def("writeUint", &Comms::writeUint)
        .def("writeLong", &Comms::writeLong)
        .def("writeUlong", &Comms::writeUlong)
        .def("writeFloat", &Comms::writeFloat)
        .def("writeDouble", &Comms::writeDouble)
        .def("writeString", &Comms::writeString)
        .def("writeObject", &Comms::writeObject)
        .def("writeArrayOfBool", &Comms::writeArrayOfBool)
        .def("writeArrayOfChar", &Comms::writeArrayOfChar)
        .def("writeArrayOfByte", &Comms::writeArrayOfByte)
        .def("writeArrayOfShort", &Comms::writeArrayOfShort)
        .def("writeArrayOfUshort", &Comms::writeArrayOfUshort)
        .def("writeArrayOfInt", &Comms::writeArrayOfInt)
        .def("writeArrayOfUint", &Comms::writeArrayOfUint)
        .def("writeArrayOfLong", &Comms::writeArrayOfLong)
        .def("writeArrayOfUlong", &Comms::writeArrayOfUlong)
        .def("writeArrayOfFloat", &Comms::writeArrayOfFloat)
        .def("writeArrayOfDouble", &Comms::writeArrayOfDouble)
        .def("writeArrayOfString", &Comms::writeArrayOfString);

    obj
        .def("checkFieldId", &Comms::checkFieldId)
        .def("writeFieldId", &Comms::writeFieldId)
        .def("writeArrayHeader", &Comms::writeArrayHeader)
        .def("writeException", &Comms::writeException)
        .def("writeNoException", &Comms::writeNoException)
        .def("writeEndOfData", &Comms::writeEndOfData);
}
