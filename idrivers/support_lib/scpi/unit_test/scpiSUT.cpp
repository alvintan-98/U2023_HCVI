#include "dev/UnisonErrors.h"
#include "unit_test_plus_plus/Test.h"
#include "unit_test_plus_plus/TestList.h"
#include "unit_test_plus_plus/TestSuite.h"
#include "unit_test_plus_plus/TestMacros.h"
#include "unit_test_plus_plus/CheckMacros.h"
#include "unit_test/UTL_UnitTestSutMacros.h"
#include "support_lib/scpi/std_socket.h"
#include "support_lib/scpi/ks_socket.h"
#include "cosmlib/exception/Exceptions.h"
#include <netinet/tcp.h>

#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <net/if.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <thread>
#include <iostream>
#include <vector>
#include <math.h>
#include <iomanip>

#include "cosmlib/thread_support/BasicThread.h"
#include "cosmlib/time/LoopTimer.h"

using namespace LTXC;
using namespace SCPI;
using namespace UTL;

namespace {

#define dout   if  ( 0 ) std::cout
#define derr   if  ( 1 ) std::cout<<__FILE__ << ":" << __LINE__ <<": "<< __FUNCTION__ << ": error: "
#define dinfo  if  ( 0 ) std::cout<<__FILE__ << ":" << __LINE__ <<": "<< __FUNCTION__ << ": info: "
#define dwarn  if  ( 0 ) std::cout<<__FILE__ << ":" << __LINE__ <<": "<< __FUNCTION__ << ": warning: "
#define dtrace if  ( 0 ) std::cout<<__FILE__ << ":" << __LINE__ <<": "<< __FUNCTION__ << ": warning: "<<std::endl

////////////////////////////////////////////////////////////////////////////////
// vector<double>
    bool checkClose(std::vector<double> expected, std::vector<double> actual, double tolerance = 0, int maxLines = 8) {
        int numFails = 0;
        uint32_t size = expected.size();

        for (int i = 0; i < size; i++) {
            double val = i < actual.size() ? actual[i] : NAN;
            double lo = expected[i] - fabs(tolerance);
            double hi = expected[i] + fabs(tolerance);

            //make sure we will not compare nan values
            if (((lo == lo) || (val == val)))
                if ((lo > val) or (val > hi))
                    numFails += 1;
        }

        ////////////////////////////////////////////////////////////////////////////
        if (1) {
            const char* passFail[] = { "*F*", " P " };

            printf("    %7s%14s%14s%10s%10s%5s\n", "offset", "actual", "expected", "+/-", "diff", "P/F");
            printf("    %7s%14s%14s%10s%10s%5s\n", "------", "------", "--------", "---", "----", "---");

            for (int i = 0; i < size; i++) {
                double val = i < actual.size() ? actual[i] : NAN;
                double lo = expected[i] - fabs(tolerance);
                double hi = expected[i] + fabs(tolerance);

                //make sure we will not compare nan values
                bool result = true;
                if (((lo == lo) || (val == val))) result = (lo <= val) && (val <= hi);
                if (maxLines) {
                    if (numFails) {
                        if (maxLines > 0 and !result) {
                            printf("    %7d%14.6g%14.6g%10.2e%10.2e%5s\n", i, val, expected[i], tolerance, expected[i] - val, passFail[result]);
                            maxLines -= 1;
                        }
                    }
                    else {
                        printf("    %7d%14.6g%14.6g%10.2e%10.2e%5s\n", i, val, expected[i], tolerance, expected[i] - val, passFail[result]);
                        maxLines -= 1;
                    }
                }
            }
            printf("    %7s", "...");
            printf("\n");
        }
        return !numFails;
    }

    ////////////////////////////////////////////////////////////////////////////////
    //
    class SockLoopBack : public Cosmos::BasicThread {
        int _clientSock;
        bool _endTest;
    public:
        SockLoopBack(int sock):
            BasicThread("SockLBack"), 
            _clientSock(sock), _endTest(false)
        {
            startup(); // Start the loopback thread immediately.
        }
        ~SockLoopBack() {
            triggerEnd();
            shutdown();
            close(_clientSock);
        }
        void triggerEnd() {
            _endTest = true;
        }
        void Exec() {
            fd_set rset;
            FD_ZERO(&rset);
            struct timeval ts;
            ts.tv_sec  = 0;
            enum { BuffSize = 4096 *4 };
            char buffer[BuffSize];
            while(!_endTest) {
                ts.tv_usec = 10000; // Check shutdown every 10ms.
                FD_SET(_clientSock, &rset);
                int res = select(_clientSock+1, &rset, NULL, NULL, &ts);
                if ((res < 0) && ((errno == EPIPE) || (errno == ECONNRESET)))
                    return; // Our socket is gone.
                if ((res < 0) && (errno != EINTR))
                    COSMOS_THROW(Cosmos::RuntimeError, 
                                 getName()+" select Err on socket:"+std::to_string(_clientSock), 
                                 strerror(errno));
                if (res <= 0)
                    continue;

                int numBytes(read(_clientSock, buffer, BuffSize));
                if ((numBytes < 0) && ((errno == EPIPE) || (errno == ECONNRESET)))
                    return; // Our socket is gone.
                if ((numBytes < 0) && (errno != EINTR))
                    COSMOS_THROW(Cosmos::RuntimeError, 
                                 getName()+" read Err on socket:"+std::to_string(_clientSock), 
                                 strerror(errno));
                    
                for(char *wPtr(buffer); numBytes > 0; ) {
                    int wrBytes(write(_clientSock, wPtr, numBytes));
                    if ((wrBytes < 0) && ((errno == EPIPE) || (errno == ECONNRESET)))
                        return; // Our socket is gone.
                    if ((wrBytes < 0) && (errno != EINTR))
                        COSMOS_THROW(Cosmos::RuntimeError, 
                                     getName()+" write Err on socket:"+std::to_string(_clientSock), 
                                     strerror(errno));
                    numBytes -= wrBytes;
                    wPtr     += wrBytes;
                }
            }
        }
    };

    class LoopBackServer : public Cosmos::BasicThread {
        std::string _host;
        int _port;
        int _listenSock;

        Cosmos::Mutex _mutex;
        bool _endTest;
        std::vector<SockLoopBack*> _lbList;

    public:
        LoopBackServer(const std::string &h, int p):
            BasicThread("ScpiSocLbServer"), 
            _host(h), _port(p),
            _listenSock(-1), _endTest(true)
        {
            struct hostent *hostentry = gethostbyname(_host.c_str());
            if (!hostentry) 
                COSMOS_THROW(Cosmos::RuntimeError, getName()+" Err on getHostByName: "+_host, hstrerror(h_errno));

            _listenSock = socket(AF_INET, SOCK_STREAM, 0);
            if (_listenSock == -1) 
                COSMOS_THROW(Cosmos::RuntimeError, getName()+" Err getting socket", strerror(errno));

            int yes = 1;
            if (setsockopt(_listenSock, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(int)) == -1)
                COSMOS_THROW(Cosmos::RuntimeError, getName()+" Err setting socket options", strerror(errno));

            struct sockaddr_in server_addr;
            server_addr.sin_family = AF_INET;
            server_addr.sin_port = htons(_port);
            server_addr.sin_addr = *((struct in_addr *) hostentry->h_addr);
            bzero(&(server_addr.sin_zero), 8);
            if (bind(_listenSock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) 
                COSMOS_THROW(Cosmos::RuntimeError, 
                             getName()+" Err binding address to socket: "+_host+":"+std::to_string(_port), 
                             strerror(errno));

            //Listen
            listen(_listenSock, 3);
            _endTest=false;
            startup(); // Start our thread we are ready to run.
        }
        ~LoopBackServer() {
            doShutdown();
            if (_listenSock >= 0) 
                close(_listenSock);
            while(!_lbList.empty()) {
                delete _lbList.back();
                _lbList.pop_back();
            }
        }
        const std::string &getHost() const { return _host; }
        const int          getPort() const { return _port; }

        void triggerEnd() {
            Cosmos::Mutex::Lock lock(_mutex);
            _endTest = true;
            for(int i(0); i<_lbList.size(); ++i)
                _lbList[i]->triggerEnd();
        }

        void doShutdown() {
            triggerEnd();
            Cosmos::Mutex::Lock lock(_mutex);
            shutdown();
            if (_listenSock >= 0) 
                close(_listenSock);
            for(int i(0); i<_lbList.size(); ++i)
                _lbList[i]->shutdown();
        }

        bool printExcInfo(std::ostream &ostr, Cosmos::BasicThread *t) 
        {
            if (!t->hasException()) return false;

            Cosmos::BaseException *bexc(t->getBaseException());
            if (bexc)
                ostr<<"BaseException detected in thread: "<<t->getName()<<'\n'<<bexc->what()<<std::endl;
            const std::string &sexc(t->getStdExceptionString());
            if (!sexc.empty())
                ostr<<"Std::Exception detected in thread: "<<t->getName()<<'\n'<<sexc<<std::endl;
            if (t->hasUnknownException())
                ostr<<"Unknown Exception detected in thread: "<<t->getName()<<std::endl;

            return true;
        }

        bool doShutdownAndCheckError() {
            doShutdown();
            Cosmos::Mutex::Lock lock(_mutex);
            bool hadExc(printExcInfo(std::cout, this));
            for(int i(0); i<_lbList.size(); ++i)
                hadExc |= printExcInfo(std::cout, _lbList[i]);

            return !hadExc;
        }

        void Exec() {
            fd_set rset;
            FD_ZERO(&rset);
            struct timeval ts;
            ts.tv_sec  = 0;
            while(!_endTest) {
                ts.tv_usec = 10000; // Check shutdown every 10ms.
                FD_SET(_listenSock, &rset);
                int res = select(_listenSock+1, &rset, NULL, NULL, &ts);
                if ((res < 0) && (errno != EINTR))
                    COSMOS_THROW(Cosmos::RuntimeError, getName()+" select Err on listen socket", strerror(errno));

                struct sockaddr_in client_addr;
                int sockaddr_in_size = sizeof(struct sockaddr_in);
                int lbSock = accept(_listenSock, (struct sockaddr *) &client_addr, (socklen_t*) &sockaddr_in_size);
                if (lbSock > 0) {
                    std::cout<<"  Starting new lbServer on socket: "<<lbSock<<std::endl;
                    Cosmos::Mutex::Lock lock(_mutex);
                    if (!_endTest)
                        _lbList.push_back(new SockLoopBack(lbSock));
                    else 
                        close(lbSock);
                }
                else if ((lbSock < 0) && (errno != EINTR)) 
                    COSMOS_THROW(Cosmos::RuntimeError, getName()+" accept Err on listen socket", strerror(errno));
            }
        }
    };

}  // namespace

#if 1
///////////////////////////////////////////////////////////////////////////////
//
class DERIVED_SOCKET: public SCPI_SOCKET
{
};

///////////////////////////////////////////////////////////////////////////////
//
TEST(Negative)
{
    std::cout << std::endl;
    std::cout << "==================================================================" << std::endl;
    std::cout << "TEST(Negative) begin ..." << std::endl;

    ///////////////////////////////////////////////////////////////////////////
    //
    {
        DERIVED_SOCKET socket;
        int length;
        try
        {
            socket.getCommandStream()<<"Testing"<<std::endl;
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            // Re throw cosmos exeption as UTL exeption
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, e.getErrorData().getDetail().c_str());
        }

        try
        {
            socket.WriteString("");
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            // Re throw cosmos exeption as UTL exeption
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, e.getErrorData().getDetail().c_str());
        }

        try
        {
            socket.ReadString();
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, e.getErrorData().getDetail().c_str());
        }

        try
        {
            enum { BuffLen = 1024 };
            char buff[BuffLen];
            int rlen(socket.ReadRawData(buff, BuffLen));
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, e.getErrorData().getDetail().c_str());
        }

        try
        {
            enum { BuffLen = 1024 };
            double dbuff[BuffLen];
            int rlen(socket.ReadDoubleData(dbuff, BuffLen));
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, e.getErrorData().getDetail().c_str());
        }

        /*try
        {
            socket.ReadFloat(length);
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, e.getErrorData().getDetail().c_str());
        }
        try
        {
            socket.WriteFloat(0, 0, NULL);
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, e.getErrorData().getDetail().c_str());
            }*/

        try
        {
            socket.WriteDouble(0, 0, NULL);
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, e.getErrorData().getDetail().c_str());
        }
        try
        {
            socket.WriteWFMData(NULL);
        }
        catch (const LTXC::Cosmos::BaseException& e)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, e.getErrorData().getDetail().c_str());
        }
    }
    std::cout << "TEST(Negative) end" << std::endl;
}
#endif

namespace {
    LoopBackServer *lbServer(0);
}

TEST(START_LBSERVER)
{
    int lbTestPort = 7123; // Special port# to trigger SCPI socket testMode, needed for KS dataconnection
    std::cout << std::endl;
    std::cout << "==================================================================" << std::endl;
    std::cout << "Starting Loopback test server, port:" << lbTestPort << std::endl;

    try
    {
        if (lbServer == 0)
            lbServer = new LoopBackServer("localhost", lbTestPort);
        sleep(1);
        CHECK(lbServer->isRunning());
        if (!lbServer->isRunning())
            return;
    }
    catch (const LTXC::Cosmos::BaseException& e)
    {
        std::cout << e.what() << std::endl;
        CHECK(false);
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(STD_SOCKET)
{
    std::cout << std::endl;
    std::cout << "==================================================================" << std::endl;
    std::cout << "TEST(STD_SOCKET) begin ..." << std::endl;
    
    if (!lbServer || !lbServer->isRunning()) {
        CHECK(false);
        std::cout<<" LoopBackServer not running. *****"<<std::endl;
            return;
    }

    ///////////////////////////////////////////////////////////////////////////
    //
    ///////////////////////////////////////////////////////////////////////////
    // The test
    try
    {
        STD_SOCKET socket(lbServer->getHost(), lbServer->getPort());

        Cosmos::LoopTimer ltim0("Ostream,ReadString    ");
        Cosmos::LoopTimer ltim1("Ostream,ReadString    ");
        Cosmos::LoopTimer ltim2("WriteString,ReadString");
        Cosmos::LoopTimer ltim3("Ostream,ScanString    ");
        Cosmos::LoopTimer ltim4("WriteFmt,ReadString   ");
        Cosmos::LoopTimer ltim5("strstream-W,ScanString");
        Cosmos::LoopTimer ltim6("SmallArrayWrite/Read  ");
        Cosmos::LoopTimer ltim7("LargeArrayWrite/Read  ");
        enum { numLoops=10 };

        ///////////////////////////////////////////////////////////////////////
        // strings
        {
            std::vector<std::string> expected = { "String1", "String2", "String3" };
            printf("  1a. StreamString/ReadString ...\n");
            for (auto it = expected.begin(); it != expected.end(); ++it) {
                socket.getCommandStream()<<*it<<std::endl;
                const std::string &resp(socket.ReadString());
                CHECK_EQUAL(*it, resp);
            }
            printf("  1b. WriteString/ReadString ...\n");

            for (auto it = expected.begin(); it != expected.end(); ++it) {
                socket.WriteString(*it);
                const std::string &resp(socket.ReadString());
                CHECK_EQUAL(*it, resp);
            }
            while (ltim0.loopTag(numLoops)) {
                socket.getCommandStream()<<expected[1]<<std::endl;
                const std::string &resp(socket.ReadString());
            }
            while (ltim1.loopTag(numLoops)) {
                socket.getCommandStream()<<expected[1]<<std::endl;
                const std::string &resp(socket.ReadString());
            }
            while (ltim2.loopTag(numLoops)) {
                socket.WriteString(expected[1]);
                const std::string &resp(socket.ReadString());
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // strings
        {
            printf("  2. WriteStringFmt/ScanStringFmt ...\n");
            char cParam;
            int iParam;
            double dParam1, dParam2;
            socket.WriteStringFmt("%c,%6d,%16.12lg", 'A', 999, (double) M_PI);
            socket.ScanStringFmt("%c,%d,%lg", &cParam, &iParam, &dParam1);

            CHECK_EQUAL('A', cParam);
            CHECK_EQUAL(999, iParam);
            CHECK_CLOSE(M_PI, dParam1, 1e-6);

            socket.getCommandStream()<<'A'<<","<<999<<","<<std::setprecision(12)<<(double) M_PI<<std::endl;
            socket.ScanStringFmt("%c,%d,%lg", &cParam, &iParam, &dParam2);
            CHECK_EQUAL('A', cParam);
            CHECK_EQUAL(999, iParam);
            CHECK_CLOSE(M_PI, dParam2, 1e-6);
            std::cout<<" DParam:"<<std::setprecision(9)<<(double) M_PI<<"  D1="<<dParam1<<"  D2="<<dParam2<<"  diff="<<dParam1-dParam2<<std::endl;

            while (ltim3.loopTag(numLoops)) {
                socket.getCommandStream()<<'A'<<","<<999<<","<<(double) M_PI<<std::endl;
                const std::string &resp(socket.ReadString());
                //socket.ScanStringFmt("%c,%d,%lg", &cParam, &iParam, &dParam1);
            }
            while (ltim4.loopTag(numLoops)) {
                socket.WriteStringFmt("%c,%6d,%16.12lg", 'A', 999, (double) M_PI);
                const std::string &resp(socket.ReadString());
                //socket.ScanStringFmt("%c,%d,%lg", &cParam, &iParam, &dParam2);
            }
            while (ltim5.loopTag(numLoops)) {
                std::stringstream sstm;
                sstm <<'A'<<","<<999<<","<<(double) M_PI;
                socket.WriteString(sstm.str());
                const std::string &resp(socket.ReadString());
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // small array
        {
            std::vector<double> expected = { 0.0, 1.0, -2.0, M_PI };
            printf("  3. WriteDouble/ReadDouble array of %ld elements ...\n", expected.size());
            socket.WriteDouble(0, expected.size(), expected.data());

            std::vector<double> actual(expected.size()*2);
            int numItems(socket.ReadDoubleData(actual.data(), actual.size()));
            CHECK_EQUAL(numItems, expected.size());
            CHECK_EQUAL(socket.ignoredDataBytes(), 0);
            CHECK(checkClose(expected, actual, 0));

            while (ltim6.loopTag(numLoops)) {
                socket.WriteDouble(0, expected.size(), expected.data());
                int numItems(socket.ReadDoubleData(actual.data(), actual.size()));
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // larger array. tcp server has its limitations ~ 1.8M.
        {
            std::vector<double> expected(10000, M_PI / 2);
            socket.WriteDouble(0, expected.size(), expected.data());
            printf("  4. WriteDouble/ReadDouble array of %ld elements ...\n", expected.size());
            std::vector<double> actual(expected.size()+200);
            int numItems(socket.ReadDoubleData(actual.data(), actual.size()));
            CHECK_EQUAL(numItems, expected.size());
            CHECK_EQUAL(socket.ignoredDataBytes(), 0);
            CHECK(checkClose(expected, actual, 0));

            while (ltim7.loopTag(numLoops)) {
                socket.WriteDouble(0, expected.size(), expected.data());
                int numItems(socket.ReadDoubleData(actual.data(), actual.size()));
            }
        }
        std::cout<<"STD_SOCKET- SpeedNumbers:"<<std::endl;
        std::cout<<ltim0<<std::endl;
        std::cout<<ltim1<<std::endl;
        std::cout<<ltim2<<std::endl;
        std::cout<<ltim3<<std::endl;
        std::cout<<ltim4<<std::endl;
        std::cout<<ltim5<<std::endl;
        std::cout<<ltim6<<std::endl;
        std::cout<<ltim7<<std::endl;
    }
    catch (const LTXC::Cosmos::BaseException& e)
    {
        std::cout << e.what() << std::endl;
        CHECK(false);
    }

    std::cout << "TEST(STD_SOCKET) end" << std::endl << std::endl;
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(KS_SOCKET)
{
    std::cout << std::endl;
    std::cout << "==================================================================" << std::endl;
    std::cout << "TEST(KS_SOCKET) begin ..." << std::endl;
    
    if (!lbServer || !lbServer->isRunning()) {
        CHECK(false);
        std::cout<<" LoopBackServer not running. *****"<<std::endl;
            return;
    }

    ///////////////////////////////////////////////////////////////////////////
    //
    ///////////////////////////////////////////////////////////////////////////
    // The test
    try
    {
        KS_SOCKET socket(lbServer->getHost(), lbServer->getPort());

        Cosmos::LoopTimer ltim0("Ostream,ReadString    ");
        Cosmos::LoopTimer ltim1("Ostream,ReadString    ");
        Cosmos::LoopTimer ltim2("WriteString,ReadString");
        Cosmos::LoopTimer ltim3("Ostream,ScanString    ");
        Cosmos::LoopTimer ltim4("WriteFmt,ReadString   ");
        Cosmos::LoopTimer ltim5("strstream-W,ScanString");
        Cosmos::LoopTimer ltim6("SmallArrayWrite/Read  ");
        Cosmos::LoopTimer ltim7("LargeArrayWrite/Read  ");
        enum { numLoops=10 };

        ///////////////////////////////////////////////////////////////////////
        // strings
        {
            std::vector<std::string> expected = { "String1", "String2", "String3" };
            printf("  1a. StreamString/ReadString ...\n");
            for (auto it = expected.begin(); it != expected.end(); ++it) {
                socket.getCommandStream()<<*it<<std::endl;
                const std::string &resp(socket.ReadString());
                CHECK_EQUAL(*it, resp);
            }
            printf("  1b. WriteString/ReadString ...\n");

            for (auto it = expected.begin(); it != expected.end(); ++it) {
                socket.WriteString(*it);
                const std::string &resp(socket.ReadString());
                CHECK_EQUAL(*it, resp);
            }
            while (ltim0.loopTag(numLoops)) {
                socket.getCommandStream()<<expected[1]<<std::endl;
                const std::string &resp(socket.ReadString());
            }
            while (ltim1.loopTag(numLoops)) {
                socket.getCommandStream()<<expected[1]<<std::endl;
                const std::string &resp(socket.ReadString());
            }
            while (ltim2.loopTag(numLoops)) {
                socket.WriteString(expected[1]);
                const std::string &resp(socket.ReadString());
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // strings
        {
            printf("  2. WriteStringFmt/ScanStringFmt ...\n");
            char cParam;
            int iParam;
            double dParam1, dParam2;
            socket.WriteStringFmt("%c,%6d,%16.12lg", 'A', 999, (double) M_PI);
            socket.ScanStringFmt("%c,%d,%lg", &cParam, &iParam, &dParam1);

            CHECK_EQUAL('A', cParam);
            CHECK_EQUAL(999, iParam);
            CHECK_CLOSE(M_PI, dParam1, 1e-6);

            socket.getCommandStream()<<'A'<<","<<999<<","<<std::setprecision(12)<<(double) M_PI<<std::endl;
            socket.ScanStringFmt("%c,%d,%lg", &cParam, &iParam, &dParam2);
            CHECK_EQUAL('A', cParam);
            CHECK_EQUAL(999, iParam);
            CHECK_CLOSE(M_PI, dParam2, 1e-6);
            std::cout<<" DParam:"<<std::setprecision(9)<<(double) M_PI<<"  D1="<<dParam1<<"  D2="<<dParam2<<"  diff="<<dParam1-dParam2<<std::endl;

            while (ltim3.loopTag(numLoops)) {
                socket.getCommandStream()<<'A'<<","<<999<<","<<(double) M_PI<<std::endl;
                const std::string &resp(socket.ReadString());
                //socket.ScanStringFmt("%c,%d,%lg", &cParam, &iParam, &dParam1);
            }
            while (ltim4.loopTag(numLoops)) {
                socket.WriteStringFmt("%c,%6d,%16.12lg", 'A', 999, (double) M_PI);
                const std::string &resp(socket.ReadString());
                //socket.ScanStringFmt("%c,%d,%lg", &cParam, &iParam, &dParam2);
            }
            while (ltim5.loopTag(numLoops)) {
                std::stringstream sstm;
                sstm <<'A'<<","<<999<<","<<(double) M_PI;
                socket.WriteString(sstm.str());
                const std::string &resp(socket.ReadString());
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // small array
        {
            std::vector<double> expected = { 0.0, 1.0, -2.0, M_PI };
            printf("  3. WriteDouble/ReadDouble array of %ld elements ...\n", expected.size());
            socket.WriteDouble(SCPI::TRANSFER_TYPE_IQ_READ, expected.size(), expected.data());
            
            std::vector<double> actual(expected.size()*2);
            int numItems(socket.ReadDoubleData(actual.data(), actual.size()));
            CHECK_EQUAL(numItems, expected.size());
            CHECK_EQUAL(socket.ignoredDataBytes(), 0);
            CHECK(checkClose(expected, actual, 1e-7));
            
            while (ltim6.loopTag(numLoops)) {
                socket.WriteDouble(SCPI::TRANSFER_TYPE_IQ_READ, expected.size(), expected.data());
                int numItems(socket.ReadDoubleData(actual.data(), actual.size()));
            }
        }
        
        ///////////////////////////////////////////////////////////////////////
        // larger array. tcp server has its limitations ~ 1.8M.
        {
            std::vector<double> expected(10000, M_PI / 2);
            socket.WriteDouble(SCPI::TRANSFER_TYPE_IQ_READ, expected.size(), expected.data());
            printf("  4. WriteDouble/ReadDouble array of %ld elements ...\n", expected.size());
            std::vector<double> actual(expected.size()+200);
            int numItems(socket.ReadDoubleData(actual.data(), actual.size()));
            CHECK_EQUAL(numItems, expected.size());
            CHECK_EQUAL(socket.ignoredDataBytes(), 0);
            CHECK(checkClose(expected, actual, 1e-7));
            
            while (ltim7.loopTag(numLoops)) {
                socket.WriteDouble(SCPI::TRANSFER_TYPE_IQ_READ, expected.size(), expected.data());
                int numItems(socket.ReadDoubleData(actual.data(), actual.size()));
            }
        }
    
        std::cout<<"KS_SOCKET- SpeedNumbers:"<<std::endl;
        std::cout<<ltim0<<std::endl;
        std::cout<<ltim1<<std::endl;
        std::cout<<ltim2<<std::endl;
        std::cout<<ltim3<<std::endl;
        std::cout<<ltim4<<std::endl;
        std::cout<<ltim5<<std::endl;
        std::cout<<ltim6<<std::endl;
        std::cout<<ltim7<<std::endl;

    }
    catch (const LTXC::Cosmos::BaseException& e)
    {
        std::cout << e.what() << std::endl;
        CHECK(false);
    }

    std::cout << "TEST(KS_SOCKET) end" << std::endl << std::endl;
}

TEST(STOP_LBSERVER)
{
    if (!lbServer)
        return; 

    std::cout << std::endl;
    std::cout << "==================================================================" << std::endl;
    std::cout << "Shutting down Loopback test server" << std::endl;

    try
    {
        CHECK(lbServer->doShutdownAndCheckError());
        delete lbServer;
    }
    catch (const LTXC::Cosmos::BaseException& e)
    {
        std::cout << e.what() << std::endl;
        CHECK(false);
    }
}

///////////////////////////////////////////////////////////////////////////////
// main
int main(int argc, char **argv)
{
    int result;
    char *port = getenv("SCPI_PORT_KEYSIGHT_TCP");
    setenv("SCPI_PORT_KEYSIGHT_TCP", "7123", true);
    char *nullFile = NULL;
    result = UTSoftwareMainBody(argc, argv, nullFile);
    if (port)
        setenv("SCPI_PORT_KEYSIGHT_TCP", port, true);
    else
        unsetenv("SCPI_PORT_KEYSIGHT_TCP");
    return result;
}

