/* 
 * File:   VIS72_VI_ADMIN_WAVE.h
 * Author: salland
 *
 * Created on December 3, 2014, 2:23 PM
 */
#pragma once

#ifndef VIS72_VI_ADMIN_WAVE_H
#define	VIS72_VI_ADMIN_WAVE_H

#include "UTLDriver.h"

class VIS72_VI_ADMIN_WAVE {
public:
    VIS72_VI_ADMIN_WAVE();
    virtual ~VIS72_VI_ADMIN_WAVE();
    
    class wfmemManagement
    {
    public: 
        class wfMemBlock
        {
        public:
            unsigned int m_startAddr;
            unsigned int m_size;
            wfMemBlock*  m_next;
            wfMemBlock*  m_prev;
            std::string  m_wfName;
            
            wfMemBlock() {
                m_startAddr = 0;
                m_size = 0;
                m_next = NULL;
                m_prev = NULL;
                m_wfName = "";
            }
            
            wfMemBlock(wfMemBlock* next, wfMemBlock* prev, unsigned int size, std::string wfName) {
                m_next = next;
                m_prev = prev;
                m_startAddr = m_prev->m_startAddr + m_prev->m_size;
                m_size = size;
                next->m_prev = this;
                prev->m_next = this;
                m_wfName = wfName;
            }
            
            ~wfMemBlock() {
                if(m_prev != NULL)
                    delete m_prev;
            }
        };

        wfMemBlock* m_startBlock;
        wfMemBlock* m_endBlock;
   
        wfmemManagement(unsigned int size){
            m_startBlock = new wfMemBlock();
            m_endBlock = new wfMemBlock();
            m_startBlock->m_next = m_endBlock;
            m_endBlock->m_prev = m_startBlock;
            m_endBlock->m_startAddr = size;
        }
        
        ~wfmemManagement(){
            if(m_endBlock != NULL)
                delete m_endBlock; //start chain reaction
        }
        
        wfMemBlock* addBlock(wfMemBlock* base, unsigned int size, std::string wfName)
        {
            if((base->m_next->m_startAddr - (base->m_startAddr + base->m_size)) >= size)           //found some space
            {
                return new wfMemBlock(base->m_next, base, size, wfName);        //add a new block between this the next and this one
            }
            else
            {
                if(base->m_next->m_next == NULL)                                // we hit the wall (m_endBlock), no more space left
                    return NULL;
                else
                    return addBlock(base->m_next, size, wfName);                // I love recursion, some more space to check left
            }
        }
        
        wfMemBlock* addBlock(unsigned int size, std::string wfName)
        {
            return addBlock(m_startBlock, size, wfName);                    // add from the beginning
        }

        wfMemBlock* addBlock(unsigned int startAddr, unsigned int size, std::string wfName)
        {
            wfMemBlock* iter = m_startBlock;
            while(iter->m_next != NULL)                                         //continue untill m_endBlock is reached
            {
                if((iter->m_next->m_startAddr - iter->m_startAddr + iter->m_size - 1) > (startAddr + size))
                {
                    wfMemBlock* tmp = new wfMemBlock(iter->m_next, iter, size, wfName);
                    tmp->m_startAddr = startAddr;
                    return tmp;
                }
                iter = iter->m_next;
            }
            return NULL;
        }
        
        void removeBlock(wfMemBlock* remblk)
        {
            if(remblk == m_startBlock)      //fail safe
                return;
            if(remblk == m_endBlock)        //fail safe
                return;
            
            if(remblk->m_next != NULL && remblk->m_prev != NULL)
            {
                remblk->m_prev->m_next = remblk->m_next;
                remblk->m_next->m_prev = remblk->m_prev;
                remblk->m_next = NULL;
                remblk->m_prev = NULL;
            }
            if(remblk->m_prev != NULL)  // should never occur...
            {
                remblk->m_prev->m_next = NULL;
                remblk->m_prev = NULL;
            }
            if(remblk->m_next != NULL)  // should never occur...
            {
                remblk->m_next->m_prev = NULL;
                remblk->m_next = NULL;
            }
            delete remblk;
        }
        
        void removeBlock(std::string wfName)
        {
            wfMemBlock* iter = m_startBlock->m_next;                            //dont check the start block
            while(iter->m_next != NULL)                                         //continue untill m_endBlock is reached
            {
                if(iter->m_wfName == wfName)
                {
                    removeBlock(iter);
                    return;
                }
                iter = iter->m_next;
            }
        }
        
        void getLoadedBlocks(                                                   //dont clear the vectors!
                std::vector<std::string>& waveformNames, 
                std::vector<unsigned long>& addresses, 
                std::vector<unsigned long>& sizes)
        {
            wfMemBlock* iter = m_startBlock->m_next;
            while(iter->m_next != NULL)                                         //continue untill m_endBlock is reached
            {
                waveformNames.push_back(iter->m_wfName);
                addresses.push_back(iter->m_startAddr);
                sizes.push_back(iter->m_size);
                iter = iter->m_next;
            }
        }

        wfMemBlock* findBlock(std::string wfName)
        {
            wfMemBlock* iter = m_startBlock->m_next;                            //dont check the start block
            while(iter->m_next != NULL)                                         //continue untill m_endBlock is reached
            {
                if(iter->m_wfName == wfName)
                {
                    return iter;
                }
                iter = iter->m_next;
            }
            return NULL;
        }
    };

    struct CHANNEL_ADMIN_STRUCT
    {
        wfmemManagement*        m_WaveformMemManager;
    };
    
    wfmemManagement* GetWaveformMemManager(
        const utl_PinSRec&                          pin);
    void ClearWaveformTable();
    void RegisterWaveform(int instance, std::string waveformName);
    bool GetWaveformName(int instance, std::string& returnWaveformName);
    void RemoveWaveform(int instance, std::string waveformName);
    void RemoveWaveform(int instance);

private:
    // map<instance, waveform name>
    typedef std::map<int, std::string> ChannelToWaveformMap;
    ChannelToWaveformMap channelToWaveform;
    std::vector<CHANNEL_ADMIN_STRUCT> channelAdmin;
    LTXC::Cosmos::Mutex Mtx; 
};

#endif	/* VIS72_VI_ADMIN_WAVE_H */

