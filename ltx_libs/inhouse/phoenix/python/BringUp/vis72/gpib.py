from ctypes import *

# EOS mode bits
BIN  = 1<<12
XEOS = 1<<11
REOS = 1<<10

# Timeout values
TNONE    =  0
T10us    =  1
T30us    =  2
T100us   =  3
T300us   =  4
T1ms     =  5
T3ms     =  6
T10ms    =  7
T30ms    =  8
T100ms   =  9
T300ms   = 10
T1s      = 11
T3s      = 12
T10s     = 13
T30s     = 14
T100s    = 15
T300s    = 16
T1000s   = 17

__GPIBLib = CDLL('libgpibapi.so')
__GPIB_UD = -1
__GPIB_READ_SIZE = 512
__GPIB_READ_DATA = (c_char * __GPIB_READ_SIZE)()

def open(boardID, pad, sad, tmo, eot, eos):
    global __GPIBLib
    global __GPIB_UD
    global __GPIB_READ_SIZE
    global __GPIB_READ_DATA

    if(-1 !=  __GPIB_UD):   # already opened this device
        return

    __GPIB_UD = __GPIBLib.ibdev(boardID,pad,sad,tmo,eot,eos)
    if(0 > __GPIB_UD):
        raise NameError("Failed to open GPIB device")

def read():
    read_string = ""
    if(0 > __GPIB_UD):
        raise NameError("GPIB device not opened")
    __GPIBLib.ibrd(__GPIB_UD, __GPIB_READ_DATA, __GPIB_READ_SIZE)
    for i in range(0, __GPIB_READ_SIZE):
        if('\r' == __GPIB_READ_DATA[i]) or ('\n' == __GPIB_READ_DATA[i]):
            break
        read_string += __GPIB_READ_DATA[i]
    return read_string


def write(str_command):
    if(0 > __GPIB_UD):
        raise NameError("GPIB device not opened")
    __GPIBLib.ibwrt(__GPIB_UD, str_command, len(str_command))

def query(str_command):
    write(str_command)
    return read()
