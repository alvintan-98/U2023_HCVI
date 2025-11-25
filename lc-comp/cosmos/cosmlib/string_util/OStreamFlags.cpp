/*************************************************************************\
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "OStreamFlags.h"

using LTXC::Cosmos::OStreamFlags;

namespace {
	enum {
		ModeFlagBits = 0x000003, 
		TextMode     = 0x000000, // Default is 0.
		XmlMode      = 0x000001,
		HtmlMode     = 0x000002
	};

	// Ask the iostream library for our own word to store our own flags.
	const int ioWordIdx = std::ostream::xalloc();

	unsigned int getFlags(std::ostream &os, unsigned int mask)
	{
		return (os.iword(ioWordIdx) & mask);
	}

	void setFlags(std::ostream &os, unsigned int mask, unsigned int val)
	{
		signed int cval = os.iword(ioWordIdx);

		cval &= ~mask;
		val  &=  mask;
		cval |= val;

		os.iword(ioWordIdx) = cval;
	}
}


std::ostream &OStreamFlags::html(std::ostream &os)
{
	setFlags(os, ModeFlagBits, HtmlMode);
	return os;
}


std::ostream &OStreamFlags::xml(std::ostream &os)
{
	setFlags(os, ModeFlagBits, XmlMode);
	return os;
}


std::ostream &OStreamFlags::text(std::ostream &os)
{
	setFlags(os, ModeFlagBits, TextMode);
	return os;
}


bool OStreamFlags::isHtml(std::ostream &os)
{
	return (getFlags(os, ModeFlagBits) == HtmlMode);
}


bool OStreamFlags::isXml(std::ostream &os)
{
	return (getFlags(os, ModeFlagBits) == XmlMode);
}
