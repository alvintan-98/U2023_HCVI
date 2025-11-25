#!/vobs/source/third_party/python/venv/bin/python

import alltypes

class MyAll(alltypes.AllServant):
    def __init__(self):
        super(MyAll, self).__init__()

    @alltypes.override
    def echoBool(self, input):
        return input

    @alltypes.override
    def echoChar(self, input):
        return input

    @alltypes.override
    def echoByte(self, input):
        return input

    @alltypes.override
    def echoShort(self, input):
        return input

    @alltypes.override
    def echoInt(self, input):
        return input

    @alltypes.override
    def echoLong(self, input):
        return input

    @alltypes.override
    def echoFloat(self, input):
        return input

    @alltypes.override
    def echoDouble(self, input):
        return input

    @alltypes.override
    def echoString(self, input):
        return input

    @alltypes.override
    def echoColor(self, input):
        return input

    @alltypes.override
    def echoMap(self, input):
        return input

    @alltypes.override
    def echoUshort(self, input):
        return input

    @alltypes.override
    def echoUint(self, input):
        return input

    @alltypes.override
    def echoUlong(self, input):
        return input

    @alltypes.override
    def echoBoolArray(self, input):
        return input

    @alltypes.override
    def echoCharArray(self, input):
        return input

    @alltypes.override
    def echoByteArray(self, input):
        return input

    @alltypes.override
    def echoShortArray(self, input):
        return input

    @alltypes.override
    def echoIntArray(self, input):
        return input

    @alltypes.override
    def echoLongArray(self, input):
        return input

    @alltypes.override
    def echoFloatArray(self, input):
        return input

    @alltypes.override
    def echoDoubleArray(self, input):
        return input

    @alltypes.override
    def echoStringArray(self, input):
        return input

    @alltypes.override
    def echoColorArray(self, input):
        return input

    @alltypes.override
    def echoMapArray(self, input):
        return input

    @alltypes.override
    def echoUshortArray(self, input):
        return input

    @alltypes.override
    def echoUintArray(self, input):
        return input

    @alltypes.override
    def echoUlongArray(self, input):
        return input

    @alltypes.override
    def echoIntArrayArray(self, input):
        return input

    @alltypes.override
    def echoColorArrayArray(self, input):
        return input

    @alltypes.override
    def echoStructArray(self, input):
        return input

    @alltypes.override
    def echoUnionArray(self, input):
        return input