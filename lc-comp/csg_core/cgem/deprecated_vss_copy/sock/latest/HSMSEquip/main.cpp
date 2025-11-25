#include <iostream>
#include <sstream>
#include <cassert>
#include "HSMSEquip.h"
#include "amcl_threads.h"
#include "amcl_logger.h"
#include "amcl_strutil.h"
#include "MsgSECS2Def.h"

using namespace amcl::util;
using namespace amcl::mt;
using namespace amcl::sock;
using namespace amcl::sock::hsms;
using namespace amcl::str::util;

namespace
{
    const int MAX_MSG_SIZE    = 32;
    const int MAX_MSG_COUNT   = 10;
    const int MULTI_SEND_COUNT= INT_MAX / 2;

    char* g_pBufSend = NULL;
}

void outputBufAsHex(const char* pBuf, size_t nLen, Logger* pLog)
{
    std::string sMsg;
    formatBufAsHex(pBuf, nLen, MAX_BYTES_PER_STRING, sMsg);
    sMsg.insert(0, "\n");
    pLog->out(Logger::INFO, "[main]", sMsg.c_str());
}

void* sendMsg(void* pvParam, int iCount, Logger* pLog)
{
    assert(pvParam != NULL);

    HSMSEquip& equip = *(HSMSEquip*)pvParam;
   
    pLog->out(Logger::INFO, "[main]", "Begin");
    
    for(int i = 0; i < iCount; ++i)
    {
        ticket tk = WRONG_TICKET;

        //get the buffer
        char* pBufSend = equip.allocBufSend(MAX_MSG_SIZE, tk);

        //compose the content of message
        memset(pBufSend, i, MAX_MSG_SIZE);
        
        //compose the header of message
        HSMSMsgHelper::composeDataMsgReq(equip.getDeviceID(), 1, 1, 
            true, pBufSend, MAX_MSG_SIZE, tk);
               
        //send the message
        eSendStatus sendStat =  equip.sendDataMsg(pBufSend, MAX_MSG_SIZE);
        if(sendStat != SEND_OK)
        {
            equip.freeBufSend(tk);

            pLog->out(Logger::ERRR, "[main]", getSendStatus(sendStat));
            break;
        }

        //wait for reply 
        const char* pBufReply = NULL;
        int iBufReplyLen = -1;
        ePollStatus pollStat = equip.pollReplyMsg(tk, pBufReply, iBufReplyLen);
        if(pollStat != POLL_OK)
        {
            equip.freeBufSend(tk);

            pLog->out(Logger::ERRR, "[main]", getPollStatus(pollStat));
            break;
        }

        //compare msg
        if(memcmp(pBufSend + MSG_HSIZE, pBufReply + MSG_HSIZE, 
            MAX_MSG_SIZE - MSG_HSIZE) != 0)
        {
            equip.freeBufSend(tk);

            pLog->out(Logger::ERRR, "[main]", 
                "Comparison of sent/recv messages failed");
            break;
        }
        
        equip.freeBufSend(tk);

        if ((i % 100000) == 0)
        {
            std::ostringstream ss;
            ss << "Iteration [" << i << "]";
            pLog->out(Logger::INFO, "[main]", ss.str().c_str());
        }
    }
    pLog->out(Logger::INFO, "[main]", "End");
    return NULL;
}   

void* fnProcessPrimary(void* pvParam)
{
    Logger* pLog = Logger::getInst();
    HSMSEquip& equip = *(HSMSEquip*)pvParam;

    pLog->out(Logger::INFO, "[main]", 
        "Wait for primary messages thread started");

    while(true)
    {
        const char* pBuf = NULL;
        int iBufLen = -1;
        ticket tk = equip.waitDataMsg(pBuf, iBufLen);
        if(tk == WRONG_TICKET)
        {
            pLog->out(Logger::INFO, "[main]", 
                "Wait for primary messages thread stopped");
            break;
        }
        //process message

        //send reply
        if(HSMSMsgHelper::getMsgWBit(pBuf))
        {
            memcpy(g_pBufSend, pBuf, iBufLen);
            HSMSMsgHelper::composeDataMsgRsp(pBuf, g_pBufSend, iBufLen);  

            if(equip.sendDataMsg(g_pBufSend, iBufLen) != SEND_OK)
            {
                pLog->out(Logger::ERRR, "[main]", 
                    "Error while sending reply message");
            }
        }
        
        /*
        if(equip.sendErrorMsg(S9_UNRECOGNIZED_STREAM, pBuf) != SEND_OK)
        {
            pLog->out(Logger::ERRR, "[main]", 
                "Error while sending reply message");
        }
        */

        equip.freeBufRecv(tk);
    }

    return NULL;
}

int main(int argc, char* argv[])
{
    Logger* pLog = Logger::getInst();
    Logger::setLogFileName("HSMSEquip.log");

    try
    {
        g_pBufSend = new char[MAX_MSG_SIZE];

        HSMSEntityPrm prm = { 
                                "",             /* remote IP    */
                                5300,           /* Port number  */   
                                1,              /* Device ID    */
                                30,             /* T3 timeout   */
                                5,              /* T5 timeout   */
                                10,             /* T6 timeout   */
                                10,             /* T7 timeout   */
                                10,             /* T8 timeout   */
                                30,             /* CA timeout   */
                                MAX_MSG_SIZE,   /* Max msg size */
                                MAX_MSG_COUNT   /* Max msg count*/
                            };

        HSMSEquip equip;
        
        Thread* pThProcess = new Thread(fnProcessPrimary, &equip);
        equip.init(prm);

        do 
        {
            int ch = getchar();

            if(ch == 'q' || ch == 'Q')
            {
                break;
            }
            else if(ch == 'i' || ch == 'I')
            {
                pThProcess = new Thread(fnProcessPrimary, &equip);
                equip.init(prm);
            }
            else if(ch == 'd' || ch == 'D')
            {
                equip.done();

                delete pThProcess;
                pThProcess = NULL;
            }
            else if(ch == 'n' || ch == 'N')
            {
                sendMsg(&equip, MULTI_SEND_COUNT, pLog);
            }
            else if(ch == 'm' || ch == 'M')
            {
                sendMsg(&equip, 1, pLog);
            }
        }while(true);

        equip.done();
        
        delete pThProcess;
        pThProcess = NULL;

        delete[] g_pBufSend;
        g_pBufSend = NULL;

    }
    catch(std::exception& e)
    {
        pLog->out(Logger::ERRR, "[main]", e.what());
        return 1;
    }

    pLog->freeInst();

    return 0;
}

