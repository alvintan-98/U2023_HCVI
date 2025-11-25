//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCPT_SeqBuf.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    CSCPT_SeqBuf class represents a buffer of sequencer instructions for one pattern.
//
//--------------------------------------------------------------

#include "CSCPT_SeqBuf.h"
#include "serialization.h"
using namespace std;
using namespace csc;

CSCPT_SeqBuf::CSCPT_SeqBuf()
{
    m_startAddr = 0; 
}
    
CSCPT_SeqBuf::~CSCPT_SeqBuf()
{
    clear();
}

void CSCPT_SeqBuf::clear()
{
    m_startAddr = 0;
    m_mapAddrToAPGLaunch.clear();
    m_mapRelocBlocks.clear();
}
   
    
void CSCPT_SeqBuf::print(ostream& stream)
{
    stream << "Buffer start address: " << m_startAddr << endl;
    for (map<VecMemAddr, string>::const_iterator iter = m_mapAddrToAPGLaunch.begin(); 
        iter != m_mapAddrToAPGLaunch.end(); ++iter)
    {
        stream << "APG launch '" << iter->second.c_str() << "' at address " << iter->first << endl;
    }
    for (map<UINT32, UINT32>::const_iterator iter = m_mapRelocBlocks.begin(); 
        iter != m_mapRelocBlocks.end(); ++iter)
    {
        stream << "Relocatable block start: " << iter->first << ", block size: " << iter->second << endl;
    }
}

void CSCPT_SeqBuf::clearVecInstr(vector<CSCPT_SeqBufInstruction*>& vecInstructions)
{
    for (vector<CSCPT_SeqBufInstruction*>::iterator iter = vecInstructions.begin(); 
        iter != vecInstructions.end(); ++iter)
    {
        delete (*iter);
    }
    vecInstructions.clear();
}

void CSCPT_SeqBuf::serialize(fbigstream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_startAddr);
        mapIO<VecMemAddr, string>::writeValueToValue(stream, m_mapAddrToAPGLaunch);
        mapIO<UINT32, UINT32>::writeValueToValue(stream, m_mapRelocBlocks);        
    }
    else
    {
        clear();
        readStream(stream, m_startAddr);
        mapIO<VecMemAddr, string>::readValueToValue(stream, m_mapAddrToAPGLaunch);
        mapIO<UINT32, UINT32>::readValueToValue(stream, m_mapRelocBlocks);        
    }
//cout << "serialize m_mapRelocBlocks.size() = " << m_mapRelocBlocks.size() << endl;
}

void CSCPT_SeqBuf::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "startAddr", m_startAddr);    
    mapXmlIO<VecMemAddr, string>::writeValueToValue(doc, parent, "addrToAPGLaunch", m_mapAddrToAPGLaunch);
    mapXmlIO<UINT32, UINT32>::writeValueToValue(doc, parent, "mapRelocBlocks", m_mapRelocBlocks);
//cout << "marshal m_mapRelocBlocks.size() = " << m_mapRelocBlocks.size() << endl;
}

void CSCPT_SeqBuf::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    XMLSerializer::getAttr(parent, "startAddr", m_startAddr);    
    mapXmlIO<VecMemAddr, string>::readValueToValue(parent, "addrToAPGLaunch", m_mapAddrToAPGLaunch);
    mapXmlIO<UINT32, UINT32>::readValueToValue(parent, "mapRelocBlocks", m_mapRelocBlocks);
//cout << "unmarshal m_mapRelocBlocks.size() = " << m_mapRelocBlocks.size() << endl;
}




