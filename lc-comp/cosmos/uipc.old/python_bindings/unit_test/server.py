import signal
signal.signal(signal.SIGINT, signal.SIG_DFL) # So we can Ctrl-C

import os
import sys
import subprocess

libDir = os.environ["CUSTOMER_DIR"] + "/lib64"
archName = os.environ["ARCH_NAME"]
sys.path.append(libDir)
sys.path.append(archName)

import uipc
import pyalltypes

ls = uipc.LocalServer()

class AllImpl(pyalltypes.Demo.AllServant):
    def echoBool(self, input):
        return input
    def echoBool(self, input):
        return input
    def echoChar(self, input):
        return input
    def echoByte(self, input):
        return input
    def echoShort(self, input):
        return input
    def echoInt(self, input):
        return input
    def echoLong(self, input):
        return input
    def echoFloat(self, input):
        return input
    def echoDouble(self, input):
        return input
    def echoString(self, input):
        return input
    def echoColor(self, input):
        return input
    def echoMap(self, input):
        return input
    def echoUshort(self, input):
        return input
    def echoUint(self, input):
        return input
    def echoUlong(self, input):
        return input
    def echoBoolArray(self, input):
        return input
    def echoCharArray(self, input):
        return input
    def echoByteArray(self, input):
        return input
    def echoShortArray(self, input):
        return input
    def echoIntArray(self, input):
        return input
    def echoLongArray(self, input):
        return input
    def echoFloatArray(self, input):
        return input
    def echoDoubleArray(self, input):
        return input
    def echoStringArray(self, input):
        return input
    def echoColorArray(self, input):
        return input
    def echoMapArray(self, input):
        return input
    def echoUshortArray(self, input):
        return input
    def echoUintArray(self, input):
        return input
    def echoUlongArray(self, input):
        return input
    def echoIntArrayArray(self, input):
        return input
    def echoColorArrayArray(self, input):
        return input
    def echoStructArray(self, input):
        return input
    def echoUnionArray(self, input):
        return input

class ServerImpl(pyalltypes.UnitTest.ServerServant):
    def shutdown(self):
        self.uipcGetServer().requestShutdown()


allServant = AllImpl()
serverServant = ServerImpl()

ls.serve(allServant, "top")
ls.serve(serverServant, "top")

ls.publishService("test")

subprocess.run([sys.executable, "client.py"])

ls.waitForShutdown()