#------------------------------------------------------------------------------
#
# Common paths for 3rd-party stuff etc.
#
#------------------------------------------------------------------------------

ifndef LLVM_VERSION
	LLVM_VERSION := v12.0.1
endif

ifeq "$(OS_NAME)" "CentOS_7.9.2009"
# for building uxi2evxa on CentOS
export BOOST_VERSION    := 1.81.0
else
export BOOST_VERSION    := 1.83.0
endif
export BOOST_DIR        := /vobs/release
export CURLPP_DIR       := /user/tools/linux/Development/curlpp/v0.8.1/$(KERNEL_RELEASE)/gcc-$(GCC_VERSION)
export DOXYGEN_DIR      := /et/sw/opensource/doxygen/1.8.4
export EXPAT_DIR        := /vobs/vendor/expat/i686_446
export FLEX_DIR         := /vobs/stage0/flexlm/v10.8.0.1/
export FMT_DIR          := /user/tools/linux/Development/fmt/v9.0.0/$(KERNEL_RELEASE)/gcc-$(GCC_VERSION)
export EXPECTED_DIR     := /user/tools/LINUX/Development/expected-lite/0.5.0
export GDB_DIR          := /user/tools/linux/Development/gdb/v7.8.0/$(KERNEL_RELEASE).$(ARCH_TYPE)
export GNUPLOT_DIR      := /vobs/vendor/gnuplot/gnuplot-4.4.0/i686_gcc446
export LIBCPUID_DIR     := /user/tools/LINUX/Development/libcpuid/v0.1.0/$(KERNEL_RELEASE)/gcc-$(GCC_VERSION)
export LIBTIDY_DIR      := /user/tools/LINUX/Development/libtidy/2014.07.21/$(KERNEL_RELEASE)/gcc-$(GCC_VERSION)
export MESA_DIR         := /user/tools/LINUX/Development/mesa/11.0.5/$(OS_NAME)
export PAHO_C_DIR       := /user/tools/LINUX/Development/paho/paho.mqtt.c/svn_2018.09.10/$(ARCH_NAME)
export PAHO_CPP_DIR     := /user/tools/LINUX/Development/paho/paho.mqtt.cpp/svn_2018.09.10/$(ARCH_NAME)
export PLPLOT_DIR       := /vobs/vendor/plplot/plplot5.9.8/i686_446
export QWT_DIR          := /user/tools/LINUX/Development/Qwt/qwt-6.1.0
export RAPIDJSON_DIR    := /user/tools/linux/Development/rapidjson/v1.1.0/$(KERNEL_RELEASE)/gcc-$(GCC_VERSION)
export RSSGS_DIR        := /vobs/vendor/rohde-schwarz/SGS
export TAOCPP_DIR       := /user/tools/LINUX/Development/taocpp-json/2018-06-06
export TINYCBOR_DIR     := /user/tools/LINUX/Development/tinycbor/0.5.2/$(ARCH_NAME)
export LLVM_DIR         := /user/tools/linux/Development/clang/$(LLVM_VERSION)/$(KERNEL_RELEASE)
export GPIB_DIR         := /vobs/lc-comp/csg_build/3rd_party/linux_gpib
export PYTHON3_DIR      := /opt/ltx/python/3.11
export SQUISH_DIR       := /user/tools/LINUX/Development/squish/squish-6.3.1-qt59x-linux64
export LIBARCHIVE_DIR   := /user/tools/LINUX/Development/libarchive/3.4.3/$(KERNEL_RELEASE)
export OPENSSL_DIR		:= /user/tools/linux/Development/openssl/3.1.0b1/$(KERNEL_RELEASE)
export EIGEN_DIR		:= /user/tools/LINUX/Development/eigen/3.4.0

# For 64 bit support several libs are altered or added
# Likewise for QT
ifeq "$(BUILD_BITS)" "64"
export WX_DIR           := /user/tools/LINUX/Development/wx/wxGTK-2.8.9/$(KERNEL_RELEASE)
export BOOST_LIB_DIR    := $(BOOST_DIR)/lib64/vendor
export GNUPLOT_DIR      := /vobs/vendor/gnuplot/gnuplot-4.4.0/x86_64_gcc446
export PLPLOT_DIR       := /vobs/vendor/plplot/plplot5.9.8/x86_64_446
export XERCES_DIR       := /user/tools/LINUX/Development/xerces-c/2.7.0/cnt6/gcc446/x86_64
export EXPAT_DIR        := /vobs/vendor/expat/x86_64
export LIBCPUID_DIR     := /user/tools/LINUX/Development/libcpuid/v0.1.0/$(KERNEL_RELEASE)/x86_64/gcc-$(GCC_VERSION)
export ANTLR_DIR        := /user/tools/LINUX/Development/antlr-2.7.6/x86_64
export FFTW_DIR         := /user/tools/linux/Development/fftw/v2.1.5/$(KERNEL_RELEASE)/gcc$(GCC_VERSION)/x86_64
export GSL_DIR          := /user/tools/linux/Development/gsl/v1.9/$(KERNEL_RELEASE)/x86_64
else
export WX_DIR           := /vobs/vendor/wx/wxGTK/i686_446
export BOOST_LIB_DIR    := $(BOOST_DIR)/lib64/vendor
export GNUPLOT_DIR      := /vobs/vendor/gnuplot/gnuplot-4.4.0/i686_gcc446
export PLPLOT_DIR       := /vobs/vendor/plplot/plplot5.9.8/i686_446
export XERCES_DIR       := /user/tools/LINUX/Development/xerces-c/2.7.0/cnt6/gcc446/i686
export EXPAT_DIR        := /vobs/vendor/expat/i686_446
export LIBCPUID_DIR     := /user/tools/LINUX/Development/libcpuid/v0.1.0/$(KERNEL_RELEASE)/i686/gcc-$(GCC_VERSION)
export ANTLR_DIR        := /user/tools/LINUX/Development/antlr-2.7.6/i686
export FFTW_DIR         := /user/tools/linux/Development/fftw/v2.1.5/$(KERNEL_RELEASE)/gcc$(GCC_VERSION)/i686
export GSL_DIR          := /user/tools/linux/Development/gsl/v1.9/$(KERNEL_RELEASE)/i686
endif

export TBB_DIR          := /user/tools/linux/Development/intel/oneapi/2021.2/tbb/2021.9.0
export TBB_INCLUDE      := $(TBB_DIR)/include
export TBB_LIB32        := $(TBB_DIR)/lib/ia32/gcc4.8
export TBB_LIB64        := $(TBB_DIR)/lib/intel64/gcc4.8

export JEMALLOC_DIR 	:= /user/tools/linux/Development/jemalloc/5.3.0-110-g8ff7e7d6c33fd18a9f8c9f086e027dd0edfc27f0/$(KERNEL_RELEASE)

export VALGRIND_DIR     := /user/tools/LINUX/Development/valgrind/v3.20.0/$(KERNEL_RELEASE)
export WX_LIBS_DIR      := $(WX_DIR)/lib

export FLEXNET_MAJOR_VERSION := 2022.02
export FLEXNET_VERSION = $(FLEXNET_MAJOR_VERSION).0
export FLEXNET_CXT_DIR := /user/tools/linux/Development/FlexNetEmbedded/$(FLEXNET_VERSION)
