#include "ExtMicroCodeBlock.h"

#include <assert.h>

// create;
ExtMicroCodeBlock::ExtMicroCodeBlock()
{
    Init();
}

// copy;
ExtMicroCodeBlock::ExtMicroCodeBlock(const ExtMicroCodeBlock &xmcb)
{
    Init();

    *this = xmcb;
}

// load from binary file;
ExtMicroCodeBlock::ExtMicroCodeBlock(istream *in,
				     MsgList *ml)
{
    Init();

    assert(in);
    assert(ml);

    try
    {
	uint32_t n;
	if (!BinaryFile::Read32BitLong(in, &n))
	{
	    NewErrorMsg(msg, "Extended MicroCode Block - ");
	    AddMsgType(msg);
	    
	    msg += "unable to read number of extended microcode lists "
		"- aborting";
	    ml->AddMsg(msg);
	    return;
	}

	while(n)
	{
	    ExtMicroCodeList xmcl(in, ml);
	    if (ml->AddedMsgs())
	    {
    		ExtMicroCodeList *xmcl_1 = m_fxmcl;
    		while(xmcl_1)
    		{
    		    ExtMicroCodeList *nn = (ExtMicroCodeList *)xmcl_1->Next();
    		    delete xmcl_1;
    		    xmcl_1 = nn;
    		}
    		m_fxmcl = (ExtMicroCodeList *)0;
    		m_lxmcl = (ExtMicroCodeList *)0;
    		m_num   = 0;
    		return;
	    }
	    AddExtMicroCodeList(xmcl);
	    n--;
	}
    }
    catch(...)
    {
    	ExtMicroCodeList *xmcl = m_fxmcl;
    	while(xmcl)
    	{
    	    ExtMicroCodeList *n = (ExtMicroCodeList *)xmcl->Next();
    	    delete xmcl;
    	    xmcl = n;
    	}
    	m_fxmcl = (ExtMicroCodeList *)0;
    	m_lxmcl = (ExtMicroCodeList *)0;
    	m_num   = 0;
    
    	throw;
    }
}

ExtMicroCodeBlock::~ExtMicroCodeBlock()
{
    ExtMicroCodeList *xmcl = m_fxmcl;
    while(xmcl)
    {
	ExtMicroCodeList *n = (ExtMicroCodeList *)xmcl->Next();
	delete xmcl;
	xmcl = n;
    }
    m_fxmcl = (ExtMicroCodeList *)0;
    m_lxmcl = (ExtMicroCodeList *)0;
    m_num   = 0;
}


unsigned int 
ExtMicroCodeBlock::NumExtMicroCodeLists(void) const
{
    return m_num;
}


const ExtMicroCodeList *
ExtMicroCodeBlock::FindExtMicroCodeList (unsigned int offset) const
{
    const ExtMicroCodeList *xmcl = (m_lastFound && m_lastFoundOffset <= offset) ? m_lastFound : m_fxmcl;
    while(xmcl)
    {
	if (xmcl->Offset() == offset)
	{
	    // to get around const for compiler -ed	    // to get around const for compiler -ed
	    *((ExtMicroCodeList **)&m_lastFound) = (ExtMicroCodeList *)xmcl;
	    *((unsigned int *)&m_lastFoundOffset)    = offset;
	    return xmcl;
	}
	xmcl = (const ExtMicroCodeList *)xmcl->Next();
    }
    return (const ExtMicroCodeList *)0;
}

const ExtMicroCodeList *
ExtMicroCodeBlock::AddExtMicroCodeList(const ExtMicroCodeList &xml)
{
    ExtMicroCodeList *xmcl = new ExtMicroCodeList(xml);
    return AddExtMicroCodeList(xmcl);
}

const ExtMicroCodeList *
ExtMicroCodeBlock::AddExtMicroCodeList(ExtMicroCodeList *xml)
{
    assert(xml);

    if (m_lxmcl)
    {
	m_lxmcl->Add((Dlink *)xml, DLINK_ADD_AFTER_THIS);
	m_lxmcl = xml;
	m_num++;
    }
    else
    {
	m_lxmcl = m_fxmcl = xml;
	m_num = 1;
    }
    return xml;
}

const ExtMicroCodeBlock &
ExtMicroCodeBlock::operator=(const ExtMicroCodeBlock &xmcb)
{
    ExtMicroCodeList *xmcl = m_fxmcl;
    while(xmcl)
    {
	ExtMicroCodeList *n = (ExtMicroCodeList *)xmcl->Next();
	delete xmcl;
	xmcl = n;
    }
    m_fxmcl = (ExtMicroCodeList *)0;
    m_lxmcl = (ExtMicroCodeList *)0;
    m_num   = 0;

    const ExtMicroCodeList *xmcl2 = xmcb.m_fxmcl;
    while(xmcl2)
    {
	AddExtMicroCodeList(*xmcl2);
	xmcl2 = (const ExtMicroCodeList *)xmcl2->Next();
    }

    return *this;
}

#ifdef TEST_ExtMicroCodeBlock

int
main(int argc, char **argv)
{
    ExtMicroCodeBlock xmcb;

    ExtMicroCodeList xml;
    ExtMicroCode     xm(2, DAC_SHIFT);

    xml.AddExtMicroCode(xm);

    if (xmcb.NumExtMicroCodeLists() != 0) return 1;
    xmcb.AddExtMicroCodeList(xml);
    if (xmcb.NumExtMicroCodeLists() != 1) return 1;

    char *fileName  = "ExtMicroCodeBlock.dat";
    char *asciiFile = "ExtMicroCodeBlock.txt";

    ofstream bout(fileName, ios::out | ios::binary);
    if (!bout)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    xmcb.WriteBinary(&bout);
    bout.close();

    ifstream bin(fileName, ios::in | ios::binary);
    if (!bin)
    {
	cout << "File '" << fileName << "' could not be opened\n";
	return 1;
    }

    MsgList ml;

    ExtMicroCodeBlock *xmcb2 = new ExtMicroCodeBlock(&bin, &ml);

    if (ml.NumMsgs() != 0) return 1;
    if (xmcb2->NumExtMicroCodeLists() != 1) return 1;

    const ExtMicroCodeList *xmcl = xmcb.FirstExtMicroCodeList();
    if (!xmcl) return 1;

    if (*xmcl != xml) return 1;

    ofstream aout(asciiFile, ios::out | ios::binary);
    if (!aout)
    {
	cout << "File '" << asciiFile << "' could not be opened\n";
	return 1;
    }

    xmcb.WriteASCII(&aout);
    xmcb2->WriteASCII(&aout);

    aout.close();

    delete xmcb2;

    return 0;
}

#endif

/** EMACS **
 * Local variables:
 * mode: c++
 * c-basic-offset: 4
 * End:
 */
