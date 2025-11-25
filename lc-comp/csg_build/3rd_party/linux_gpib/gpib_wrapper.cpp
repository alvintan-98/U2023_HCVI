#include <stdint.h>
#include "gpib_wrapper.h"
#include <dlfcn.h>
#include <libusb-1.0/libusb.h>
#include <dirent.h>
#include <string>
#include <memory>
#include <locale>
#include <fstream>
#include <sys/time.h>
#include <iostream>     // std::cout, std::ios

namespace {
    const char *NI_GPIB_LIB_DIR("/usr/local/natinst/ni4882/lib64/");
    const char *NI_GPIB_LIB_DIR_C76("/usr/lib/x86_64-linux-gnu/");
    const char *NI_GPIB_LIB_NAME("libni4882.so");
    const char *LINUX_GPIB_LIB("/usr/local/lib/libgpib.so"); // Don't try to open the specific lib version, there is always a sym link for xxx.so, this avoids it breaking when a new version is used.
    const int32_t NI_ADAPTER_VENDOR_ID(0x3923);
    const int32_t NI_USBGPIB_PROD_ID(0x7618);
    bool adapterPresent() {
        bool present(false);
	int usbStat;
	libusb_context *usbContext; // Use local context to avod issues with other code
        usbStat = libusb_init(&usbContext);
        if (usbStat != LIBUSB_SUCCESS) {
	    return false;
	}
	libusb_device **usbList;
	int numUsb = libusb_get_device_list(usbContext, &usbList);
	if (numUsb < LIBUSB_SUCCESS) {
	    return false;
	}
	for (int i(0);i < numUsb;i++) {
	    struct libusb_device_descriptor usbDesc;
	    usbStat = libusb_get_device_descriptor(usbList[i], &usbDesc);
	    if (usbStat < LIBUSB_SUCCESS) {
		std::cout << "libusb_get_device_descriptor failed, error code = " << libusb_error_name(usbStat) << std::endl;
		libusb_free_device_list(usbList, 1);
		return false;
	    }
	    if (usbDesc.idVendor == NI_ADAPTER_VENDOR_ID) {
		if (usbDesc.idProduct == NI_USBGPIB_PROD_ID) {
		    present = true;
		}
	    }
	}
        if (present) // adapter is there, look for library
            present = (access(LINUX_GPIB_LIB, F_OK) == 0);
	libusb_free_device_list(usbList, 1);
	libusb_exit(usbContext);
        return present;
    }

    std::string getNiPath() {
        static std::string path("");
        if (path.empty()) {
            std::string pathToFile(NI_GPIB_LIB_DIR);
            struct dirent *dirEntry;
            DIR *dp(opendir(pathToFile.c_str()));
            if (dp == NULL) {
                pathToFile = NI_GPIB_LIB_DIR_C76;
                dp = opendir(pathToFile.c_str());
            }
            if (dp == NULL) return "";

            while (path.empty() && (dirEntry = readdir(dp))) {
                const std::string file(dirEntry->d_name);
                if (file.find(NI_GPIB_LIB_NAME) != std::string::npos)
                    path = pathToFile + file;
            }
            closedir(dp);
        }
        return path;
    }

    bool cardPresent() {
        return !getNiPath().empty();
    }

    GPIB_LIBRARY_TYPE type(checkForGpibLibrary());
    GpibLoad &load(GpibLoad::getInstance(type));

    class timerTS {
    public:
        timerTS(bool debug, const char* header) : m_debug(debug)
                                                , m_header(header) {
            if (debug) gettimeofday(&m_starttv, NULL);
        }

        ~timerTS() {
            if (m_debug) {
                struct timeval endTime;
                gettimeofday(&endTime, NULL);

                if (m_starttv.tv_usec > endTime.tv_usec) {
                    endTime.tv_usec += 1000000;  // add 1,000,000 usec
                    endTime.tv_sec -= 1;  // subtract 1sec
                }
                std::string fileName("/tmp/");
                fileName += m_header;
                fileName += ".txt";
                std::fstream local_stream(fileName.c_str(), std::fstream::out | std::fstream::app);
                char buffer[1024];
                snprintf(buffer, 1024, "%ld.%06lds\n", (endTime.tv_sec - m_starttv.tv_sec)
                                                     , (endTime.tv_usec - m_starttv.tv_usec));
                local_stream<<buffer<<std::endl;
                local_stream.close();
            }
        }
    private:
        timerTS();

        struct timeval m_starttv;
        bool m_debug;
        std::string m_header;
    };
    bool _debug(false);
}

volatile int ibsta = 0;
volatile int iberr = 0;
volatile int ibcnt = 0;
volatile long ibcntl = 0;

GpibLoad& GpibLoad::getInstance(const GPIB_LIBRARY_TYPE a_func_type)
{
    static std::unique_ptr<GpibLoad> self(new GpibLoad(a_func_type));
    return *self;
}

GpibLoad::GpibLoad(GPIB_LIBRARY_TYPE my_type) : _handle(NULL)
                                              , _valid(false) {
    std::string niPath;
    switch(my_type) {
    case LINUX_GPIB:
        _handle = dlopen(LINUX_GPIB_LIB, RTLD_NOW | RTLD_GLOBAL);
        niPath = LINUX_GPIB_LIB;
        break;
    case NATIONAL_INSTRUMENTS:
        _handle = dlopen(getNiPath().c_str(), RTLD_NOW | RTLD_GLOBAL);
        niPath = getNiPath();
        break;
    default:
        break;
    }
    if (_handle) {
        _valid = (dlsym(_handle, "ibclr") != NULL);
        if (!_valid)
            std::cout << "Could not open GPIB library " << niPath << ": " << dlerror() << std::endl;
    }
}

bool GpibLoad::isValid() { return _valid; }

GpibLoad::~GpibLoad() {};

void *GpibLoad::getHandle() { return _handle; }

GPIB_LIBRARY_TYPE checkForGpibLibrary() {
    GPIB_LIBRARY_TYPE type(INVALID);

    static bool isOpenSource(adapterPresent());
    if (isOpenSource)
        type = LINUX_GPIB;
    static bool isProprietary(cardPresent());
    if (!isOpenSource && isProprietary) type = NATIONAL_INSTRUMENTS;

    return type;
}


int ibfind(char *find) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    ibfind_func_type handle(NULL);
    int retval(-1);
    std::string name(find);
    if (valid) {
        if (my_type == NATIONAL_INSTRUMENTS)
            handle = (ibfind_func_type)(dlsym(lib_handle, "ibfindA"));
        else if (my_type == LINUX_GPIB) {
            handle = (ibfind_func_type)(dlsym(lib_handle, "ibfind"));
            std::locale loc;
            for (std::string::size_type pos(0); pos < name.length(); ++pos)
                name[pos] = std::toupper(name[pos], loc);
        }
    }
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(const_cast<char *>(name.c_str()));
    }
    return retval;
}

void AllSPoll(int board_desc, const Addr4882_t addressList[], short resultList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static AllSPoll_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (AllSPoll_func_type)(dlsym(lib_handle, "AllSPoll"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList, resultList);
    }
}

void AllSpoll(int board_desc, const Addr4882_t addressList[], short resultList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static AllSpoll_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (AllSpoll_func_type)(dlsym(lib_handle, "AllSpoll"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList, resultList);
    }
}

void DevClear(int board_desc, Addr4882_t address) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static DevClear_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (DevClear_func_type)(dlsym(lib_handle, "DevClear"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, address);
    }
}

void DevClearList(int board_desc, const Addr4882_t addressList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static DevClearList_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (DevClearList_func_type)(dlsym(lib_handle, "DevClearList"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList);
    }
}

void EnableLocal(int board_desc, const Addr4882_t addressList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static EnableLocal_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (EnableLocal_func_type)(dlsym(lib_handle, "EnableLocal"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList);
    }
}

void EnableRemote(int board_desc, const Addr4882_t addressList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static EnableRemote_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (EnableRemote_func_type)(dlsym(lib_handle, "EnableRemote"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList);
    }
}

void FindLstn(int board_desc, const Addr4882_t padList[],
                            Addr4882_t resultList[], int maxNumResults) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static FindLstn_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (FindLstn_func_type)(dlsym(lib_handle, "FindLstn"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, padList, resultList, maxNumResults);
    }
}

void FindRQS(int board_desc, const Addr4882_t addressList[], short *result) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static FindRQS_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (FindRQS_func_type)(dlsym(lib_handle, "FindRQS"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList, result);
    }
}

void PassControl(int board_desc, Addr4882_t address) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static PassControl_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (PassControl_func_type)(dlsym(lib_handle, "PassControl"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, address);
    }
}

void PPoll(int board_desc, short *result) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static PPoll_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (PPoll_func_type)(dlsym(lib_handle, "PPoll"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, result);
    }
}

void PPollConfig(int board_desc, Addr4882_t address, int dataLine, int lineSense) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static PPollConfig_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (PPollConfig_func_type)(dlsym(lib_handle, "PPollConfig"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, address, dataLine, lineSense);
    }
}

void PPollUnconfig(int board_desc, const Addr4882_t addressList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static PPollUnconfig_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (PPollUnconfig_func_type)(dlsym(lib_handle, "PPollUnconfig"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList);
    }
}

void RcvRespMsg(int board_desc, void *buffer, long count, int termination) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static RcvRespMsg_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (RcvRespMsg_func_type)(dlsym(lib_handle, "RcvRespMsg"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, buffer, count, termination);
    }
}

void ReadStatusByte(int board_desc, Addr4882_t address, short *result) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ReadStatusByte_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ReadStatusByte_func_type)(dlsym(lib_handle, "ReadStatusByte"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, address, result);
    }
}

void Receive(int board_desc, Addr4882_t address,
                           void *buffer, long count, int termination) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static Receive_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (Receive_func_type)(dlsym(lib_handle, "Receive"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, address, buffer, count, termination);
    }
}

void ReceiveSetup(int board_desc, Addr4882_t address) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ReceiveSetup_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ReceiveSetup_func_type)(dlsym(lib_handle, "ReceiveSetup"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, address);
    }
}

void ResetSys(int board_desc, const Addr4882_t addressList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ResetSys_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ResetSys_func_type)(dlsym(lib_handle, "ResetSys"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList);
    }
}

void Send(int board_desc, Addr4882_t address, const void *buffer,
                   long count, int eot_mode) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static Send_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (Send_func_type)(dlsym(lib_handle, "Send"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, address, buffer, count, eot_mode);
    }
}

void SendCmds(int board_desc, const void *cmds, long count) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static SendCmds_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (SendCmds_func_type)(dlsym(lib_handle, "SendCmds"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, cmds, count);
    }
}

void SendDataBytes(int board_desc, const void *buffer,
                                 long count, int eotmode) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static SendDataBytes_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (SendDataBytes_func_type)(dlsym(lib_handle, "SendDataBytes"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, buffer, count, eotmode);
    }
}

void SendIFC(int board_desc) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static SendIFC_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (SendIFC_func_type)(dlsym(lib_handle, "SendIFC"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc);
    }
}

void SendLLO(int board_desc) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static SendLLO_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (SendLLO_func_type)(dlsym(lib_handle, "SendLLO"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc);
    }
}

void SendList(int board_desc, const Addr4882_t addressList[], const void *buffer,
                       long count, int eotmode) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static SendList_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (SendList_func_type)(dlsym(lib_handle, "SendList"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList, buffer, count, eotmode);
    }
}

void SendSetup(int board_desc, const Addr4882_t addressList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static SendSetup_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (SendSetup_func_type)(dlsym(lib_handle, "SendSetup"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList);
    }
}

void SetRWLS(int board_desc, const Addr4882_t addressList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static SetRWLS_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (SetRWLS_func_type)(dlsym(lib_handle, "SetRWLS"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList);
    }
}

void TestSRQ(int board_desc, short *result) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static TestSRQ_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (TestSRQ_func_type)(dlsym(lib_handle, "TestSRQ"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, result);
    }
}

void TestSys(int board_desc, const Addr4882_t addressList[],
                           short resultList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static TestSys_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (TestSys_func_type)(dlsym(lib_handle, "TestSys"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList, resultList);
    }
}

int ThreadIbsta(void) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ThreadIbsta_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ThreadIbsta_func_type)(dlsym(lib_handle, "ThreadIbsta"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle();
    }
    return retval;
}

int ThreadIberr(void) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ThreadIberr_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ThreadIberr_func_type)(dlsym(lib_handle, "ThreadIberr"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle();
    }
    return retval;
}

int ThreadIbcnt(void) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ThreadIbcnt_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ThreadIbcnt_func_type)(dlsym(lib_handle, "ThreadIbcnt"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle();
    }
    return retval;
}

long ThreadIbcntl(void) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ThreadIbcntl_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ThreadIbcntl_func_type)(dlsym(lib_handle, "ThreadIbcntl"));
        done = true;
    }
    long retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle();
    }
    return retval;
}

int AsyncIbsta(void) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static AsyncIbsta_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (AsyncIbsta_func_type)(dlsym(lib_handle, "AsyncIbsta"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle();
    }
    return retval;
}

int AsyncIberr(void) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static AsyncIberr_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (AsyncIberr_func_type)(dlsym(lib_handle, "AsyncIberr"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle();
    }
    return retval;
}

int AsyncIbcnt(void) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static AsyncIbcnt_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (AsyncIbcnt_func_type)(dlsym(lib_handle, "AsyncIbcnt"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle();
    }
    return retval;
}

long AsyncIbcntl(void) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static AsyncIbcntl_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (AsyncIbcntl_func_type)(dlsym(lib_handle, "AsyncIbcntl"));
        done = true;
    }
    long retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle();
    }
    return retval;
}

void Trigger(int board_desc, Addr4882_t address) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static Trigger_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (Trigger_func_type)(dlsym(lib_handle, "Trigger"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, address);
    }
}

void TriggerList(int board_desc, const Addr4882_t addressList[]) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static TriggerList_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (TriggerList_func_type)(dlsym(lib_handle, "TriggerList"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, addressList);
    }
}

void WaitSRQ(int board_desc, short *result) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static WaitSRQ_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (WaitSRQ_func_type)(dlsym(lib_handle, "WaitSRQ"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(board_desc, result);
    }
}

int ibask(int ud, int option, int *value) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibask_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibask_func_type)(dlsym(lib_handle, "ibask"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, option, value);
    }
    return retval;
}

int ibbna(int ud, char *board_name) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibbna_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibbna_func_type)(dlsym(lib_handle, "ibbna"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, board_name);
    }
    return retval;
}

int ibcac(int ud, int synchronous) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibcac_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibcac_func_type)(dlsym(lib_handle, "ibcac"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, synchronous);
    }
    return retval;
}

int ibclr(int ud) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibclr_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibclr_func_type)(dlsym(lib_handle, "ibclr"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud);
    }
    return retval;
}

int ibcmd(int ud, const void *cmd, long cnt) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibcmd_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibcmd_func_type)(dlsym(lib_handle, "ibcmd"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, cmd, cnt);
    }
    return retval;
}

int ibcmda(int ud, const void *cmd, long cnt) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibcmda_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibcmda_func_type)(dlsym(lib_handle, "ibcmda"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, cmd, cnt);
    }
    return retval;
}

int ibconfig(int ud, int option, int value) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibconfig_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibconfig_func_type)(dlsym(lib_handle, "ibconfig"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, option, value);
    }
    return retval;
}

int ibdev(int board_index, int pad, int sad, int timo, int send_eoi, int eosmode) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibdev_func_type handle = NULL;
    static bool done(false);
    if (!done && valid) {
        handle = (ibdev_func_type)(dlsym(lib_handle, "ibdev"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(board_index, pad, sad, timo, send_eoi, eosmode);
    }
    return retval;
}

int ibdma(int ud, int v) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibdma_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibdma_func_type)(dlsym(lib_handle, "ibdma"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, v);
    }
    return retval;
}

int ibeot(int ud, int v) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibeot_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibeot_func_type)(dlsym(lib_handle, "ibeot"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, v);
    }
    return retval;
}

int ibeos(int ud, int v) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibeos_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibeos_func_type)(dlsym(lib_handle, "ibeos"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, v);
    }
    return retval;
}

int ibevent(int ud, short *event) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibevent_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibevent_func_type)(dlsym(lib_handle, "ibevent"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, event);
    }
    return retval;
}

int ibgts(int ud, int shadow_handshake) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibgts_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibgts_func_type)(dlsym(lib_handle, "ibgts"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, shadow_handshake);
    }
    return retval;
}

int ibist(int ud, int ist) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibist_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibist_func_type)(dlsym(lib_handle, "ibist"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, ist);
    }
    return retval;
}

int iblines(int ud, short *line_status) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static iblines_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (iblines_func_type)(dlsym(lib_handle, "iblines"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, line_status);
    }
    return retval;
}

int ibln(int ud, int pad, int sad, short *found_listener) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibln_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibln_func_type)(dlsym(lib_handle, "ibln"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, pad, sad, found_listener);
    }
    return retval;
}

int ibloc(int ud) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibloc_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibloc_func_type)(dlsym(lib_handle, "ibloc"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud);
    }
    return retval;
}

int ibonl( int ud, int onl ) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibonl_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibonl_func_type)(dlsym(lib_handle, "ibonl"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, onl);
    }
    return retval;
}

int ibpad(int ud, int v) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibpad_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibpad_func_type)(dlsym(lib_handle, "ibpad"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, v);
    }
    return retval;
}

int ibpct(int ud) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibpct_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibpct_func_type)(dlsym(lib_handle, "ibpct"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud);
    }
    return retval;
}

int ibppc(int ud, int v) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibppc_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibppc_func_type)(dlsym(lib_handle, "ibppc"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, v);
    }
    return retval;
}

int ibrd(int ud, void *buf, long count) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibrd_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibrd_func_type)(dlsym(lib_handle, "ibrd"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, buf, count);
    }
    return retval;
}

int ibrda(int ud, void *buf, long count) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibrda_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibrda_func_type)(dlsym(lib_handle, "ibrda"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, buf, count);
    }
    return retval;
}

int ibrdf(int ud, const char *file_path) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibrdf_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibrdf_func_type)(dlsym(lib_handle, "ibrdf"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, file_path);
    }
    return retval;
}

int ibrpp(int ud, char *ppr) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibrpp_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibrpp_func_type)(dlsym(lib_handle, "ibrpp"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, ppr);
    }
    return retval;
}

int ibrsc(int ud, int v) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibrsc_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibrsc_func_type)(dlsym(lib_handle, "ibrsc"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, v);
    }
    return retval;
}

int ibrsp(int ud, char *spr) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibrsp_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibrsp_func_type)(dlsym(lib_handle, "ibrsp"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, spr);
    }
    return retval;
}

int ibrsv(int ud, int v) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibrsv_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibrsv_func_type)(dlsym(lib_handle, "ibrsv"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, v);
    }
    return retval;
}

int ibsad(int ud, int v) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibsad_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibsad_func_type)(dlsym(lib_handle, "ibsad"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, v);
    }
    return retval;
}

int ibsic(int ud) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibsic_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibsic_func_type)(dlsym(lib_handle, "ibsic"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud);
    }
    return retval;
}

int ibspb(int ud, short *sp_bytes) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibspb_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibspb_func_type)(dlsym(lib_handle, "ibspb"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, sp_bytes);
    }
    return retval;
}

int ibsre(int ud, int v) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibsre_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibsre_func_type)(dlsym(lib_handle, "ibsre"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, v);
    }
    return retval;
}

int ibstop(int ud) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibstop_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibstop_func_type)(dlsym(lib_handle, "ibstop"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud);
    }
    return retval;
}

int ibtmo(int ud, int v) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibtmo_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibtmo_func_type)(dlsym(lib_handle, "ibtmo"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, v);
    }
    return retval;
}

int ibtrg(int ud) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibtrg_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibtrg_func_type)(dlsym(lib_handle, "ibtrg"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud);
    }
    return retval;
}

void ibvers(char **version) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibvers_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibvers_func_type)(dlsym(lib_handle, "ibvers"));
        done = true;
    }
    {timerTS timer(_debug, __func__);
    if (handle) handle(version);
    }
}

int ibwait(int ud, int mask) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibwait_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibwait_func_type)(dlsym(lib_handle, "ibwait"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, mask);
    }
    return retval;
}

int ibwrt(int ud, const void *buf, long count) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibwrt_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibwrt_func_type)(dlsym(lib_handle, "ibwrt"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, buf, count);
    }
    return retval;
}

int ibwrta(int ud, const void *buf, long count) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibwrta_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibwrta_func_type)(dlsym(lib_handle, "ibwrta"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, buf, count);
    }
    return retval;
}

int ibwrtf(int ud, const char *file_path) {
    static GPIB_LIBRARY_TYPE my_type(checkForGpibLibrary());
    static GpibLoad &load(GpibLoad::getInstance(my_type));
    static void * lib_handle = load.getHandle();
    static bool valid(load.isValid());
    static ibwrtf_func_type handle(NULL);
    static bool done(false);
    if (!done && valid) {
        handle = (ibwrtf_func_type)(dlsym(lib_handle, "ibwrtf"));
        done = true;
    }
    int retval(-1);
    {timerTS timer(_debug, __func__);
    if (handle) retval = handle(ud, file_path);
    }
    return retval;
}
