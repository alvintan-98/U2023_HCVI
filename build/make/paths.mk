ifeq "$(OSTYPE)" "linux"
	include /vobs/lc-comp/cosmos/environment/make/paths.mk
else

QT_DIR := \\et\sw\opensource\qt\5.9.3\5.9.3\msvc2015_64

LIBSSH2 := \\et\sw\opensource\packages\rmt_libssh2_wincng.1.8.0.0\build\native
LIBZLIB := \\et\sw\opensource\packages\rmt_zlib.1.2.8.7\build\native
PAHO_C_DIR   := \\et\sw\opensource\paho\paho.mqtt.c\1.2.0
PAHO_CPP_DIR := \\et\sw\opensource\paho\paho.mqtt.cpp\1.0.0
TINYCBOR_DIR := \\et\sw\opensource\tinycbor\0.5.2
UCRTLIB := C:\"Program Files (x86)"\"Windows Kits"\10
WIX_DIR := \\et\sw\opensource\wix\3.11.1
QWT_DIR := $(QT_DIR)\qwt-6.1.3

ifeq "$(BUILD_TYPE)" "opt"
LIBSSH2_INC := $(LIBSSH2)\include\v140\x64\Release\dynamic
LIBSSH2_LIB := $(LIBSSH2)\lib\v140\x64\Release\dynamic\libssh2.lib
LIBSSH2_DLL := $(LIBSSH2)\bin\v140\x64\Release\dynamic\libssh2.dll
LIBZLIB_INC := $(LIBZLIB)\include
LIBZLIB_DLL := $(LIBZLIB)\bin\v140\x64\Release\dynamic\zlib1.dll
LIBZLIB_LIB := $(LIBZLIB)\lib\v140\x64\Release\dynamic\zlib1.lib
UCRTLIB_DLL := $(UCRTLIB)\Redist\ucrt\DLLs\x64\ucrtbase.dll
QWT_LIB := $(QWT_DIR)\lib\qwt.lib
else
LIBSSH2_INC := $(LIBSSH2)\include\v140\x64\Debug\dynamic
LIBSSH2_LIB := $(LIBSSH2)\lib\v140\x64\Debug\dynamic\libssh2.lib
LIBSSH2_DLL := $(LIBSSH2)\bin\v140\x64\Debug\dynamic\libssh2.dll
LIBZLIB_INC := $(LIBZLIB)\include
LIBZLIB_DLL := $(LIBZLIB)\bin\v140\x64\Debug\dynamic\zlib1.dll
LIBZLIB_LIB := $(LIBZLIB)\lib\v140\x64\Debug\dynamic\zlib1.lib
UCRTLIB_DLL := $(UCRTLIB)\bin\x64\ucrt\ucrtbased.dll
QWT_LIB := $(QWT_DIR)\lib\qwtd.lib
endif

endif