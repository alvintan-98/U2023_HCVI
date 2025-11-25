//-----------------------------------------------------------------------------
/*
	(c) Copyright 2003 Credence Systems Corporation, Inc., unpublished work.
	This computer program includes Confidential, Proprietary Information
	and is a trade secret of Credence Systems Corporation. All use, disclosure, and/or
	reproduction is prohibited unless authorized in writing by an officer
	of Credence Systems Corporation. All Rights Reserved.
*/
//-----------------------------------------------------------------------------
#ifdef _WINDOWS
// Make sure we have the afx versions now.
#include "stdafx.h"
#endif


#include "ResultConsumerHelper.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif



static const char leftBracketChar('<');
static const char rightBracketChar('>');
static const char equalChar('=');
static const char slashChar('/');
static const char spaceChar(' ');
static const char quoteChar('"');
static const char stringIndicator('s');
static const char doubleIndicator('d');
static const char longIndicator('l');
static const char octetIndicator('\\');
static const char booleanIndicator('b');
static const char cdataIndicator('c');
static const std::string trueIndicator("True");
static const std::string falseIndicator("False");
static const CORBA::String_member initCorbaString;
static const CORBA::Any initCorbaAny;

//---------------------------------------------------
/**
 * Parse the compact data to obtain a string sequence
 *
 * @param
 *  - data     : a string data to be parsed
 *  - startPos : a start parsing position
 *  - seq      : a string sequence
 * @return none
 */
//----------------------------------------------------
void getStringSeq(
	std::string const & data, 
	std::string::size_type currPos, 
	Sapphire::lib::util::StringSeq & seq,
	std::string::size_type size
)
{
	// a string sequence where data: s"---""---"
	std::string::size_type lastPos(currPos);
	std::string::size_type pos = data.find(quoteChar, lastPos);
	if (pos == std::string::npos && lastPos <= size) {
		pos = size;
	}
	int idx(0);
	while (std::string::npos != pos && pos <= size)
	{
		// get value for each sequence element
		std::string value = data.substr(lastPos, pos - lastPos);
		seq.length(idx + 1);
		seq[idx++] = CORBA::string_dup(value.c_str());
		lastPos = pos + 2; // for begin of the actual string (excluding the begin quote)
		pos = data.find(quoteChar, lastPos);
		if (pos == std::string::npos && lastPos <= size) {
			pos = size;
		}
	}
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain a double sequence
 *
 * @param
 *  - data     : a string data to be parsed
 *  - startPos : a start parsing position
 *  - seq      : a double sequence
 * @return none
 */
//----------------------------------------------------
void getDoubleSeq(
	std::string const & data, 
	std::string::size_type startPos, 
	Sapphire::lib::util::DoubleSeq & seq
)
{
	const std::string::size_type size(data.size());
	std::string::size_type lastPos(startPos);
	std::string::size_type pos = data.find(doubleIndicator, lastPos);
	if (pos == std::string::npos && lastPos <= size) {
		pos = size;
	}
	int idx(0);
	while (std::string::npos != pos && pos <= size)
	{
		// get value
		std::string value = data.substr(lastPos, pos - lastPos);
		seq.length(idx + 1);
		seq[idx++] = CORBA::Double(strtod(value.c_str(), NULL));
		lastPos = pos + 1; // one indicator in front of value
		pos = data.find(doubleIndicator, lastPos);
		if (pos == std::string::npos && lastPos <= size) {
			pos = size;
		}
	}
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain a long sequence
 *
 * @param
 *  - data     : a string data to be parsed
 *  - startPos : a start parsing position
 *  - seq      : a long sequence
 * @return none
 */
//----------------------------------------------------
void getLongSeq(
	std::string const & data, 
	std::string::size_type startPos, 
	Sapphire::lib::util::LongSeq & seq
)
{
	const std::string::size_type size(data.size());
	std::string::size_type lastPos(startPos);
	std::string::size_type pos = data.find(longIndicator, lastPos);
	if (pos == std::string::npos && lastPos <= size) {
		pos = size;
	}
	int idx(0);
	while (std::string::npos != pos && pos <= size)
	{
		// get value
		std::string value = data.substr(lastPos, pos - lastPos);
		seq.length(idx + 1);
		seq[idx++] = CORBA::Long(strtol(value.c_str(), NULL, 10));
		lastPos = pos + 1; // one indicator in front of value
		pos = data.find(longIndicator, lastPos);
		if (pos == std::string::npos && lastPos <= size) {
			pos = size;
		}
	}
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain a boolean sequence
 *
 * @param
 *  - data     : a string data to be parsed
 *  - startPos : a start parsing position
 *  - seq      : a boolean sequence
 * @return none
 */
//----------------------------------------------------
void getBooleanSeq(
	std::string const & data, 
	std::string::size_type startPos, 
	Sapphire::lib::util::BooleanSeq & seq
)
{
	const std::string::size_type size(data.size());
	std::string::size_type lastPos(startPos);
	std::string::size_type pos = data.find(booleanIndicator, lastPos);
	if (pos == std::string::npos && lastPos <= size) {
		pos = size;
	}
	int idx(0);
	while (std::string::npos != pos && pos <= size)
	{
		// get value
		std::string value = data.substr(lastPos, pos - lastPos);
		seq.length(idx + 1);
		if (value == trueIndicator) {
			// true value
			seq[idx++] = CORBA::Boolean(true);
		} else if (value == falseIndicator) {
			// false value
			seq[idx++] = CORBA::Boolean(false);
		}
		lastPos = pos + 1; // one indicator in front of value
		pos = data.find(booleanIndicator, lastPos);
		if (pos == std::string::npos && lastPos <= size) {
			pos = size;
		}
	}
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain an octet sequence
 *
 * @param
 *  - data     : a string data to be parsed
 *  - startPos : a start parsing position
 *  - seq      : an octet sequence
 * @return none
 */
//----------------------------------------------------
void getOctetSeq(
	std::string const & data, 
	std::string::size_type startPos, 
	Sapphire::lib::util::OctetSeq & seq
)
{
	const std::string::size_type size(data.size());
	std::string::size_type lastPos(startPos);
	std::string::size_type pos = data.find(octetIndicator, lastPos);
	if (pos == std::string::npos && lastPos <= size) {
		pos = size;
	}
	int idx(0);
	while (std::string::npos != pos && pos <= size)
	{
		// get value
		std::string value = data.substr(lastPos, pos - lastPos);
		unsigned char val = (unsigned char) strtol(value.c_str(), NULL, 10);
		seq.length(idx + 1);
		seq[idx++] = CORBA::Octet(val);
		lastPos = pos + 1; // one indicator in front of value
		pos = data.find(octetIndicator, lastPos);
		if (pos == std::string::npos && lastPos <= size) {
			pos = size;
		}
	}
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain a string attribute value
 *
 * @param
 *  - data      : a string data to be parsed
 *  - attribute : a result attribute to be obtained
 *  - pos       : a current parsing position
 *  - dataSize  : a size of the data buffer
 *  - indicator : a char indicator
 * @return
 *  a boolean to indicate if a sub-element is obtained
 */
//----------------------------------------------------
bool getStringAttrValue(
	std::string const & data,
	Sapphire::CAP::ResultAttribute & attribute,
	std::string::size_type & pos,
	std::string::size_type dataSize,
	char indicator
)
{
	std::string::size_type lastPos = pos;
	const char seqIndicator(data[pos+1]);
	std::string value;
	if (seqIndicator != stringIndicator) {
		// a single string attribute
		// check for the begin quote: s"---"
		++pos;
		if (data[pos] != quoteChar) {
			throw Sapphire::lib::error::Basic(
				"a string attribute value should start with a quote",
				"getStringAttrValue",
				"RuntimeError");
		}
		// look for the end quote: s"---"
		lastPos = pos + 1;
		pos = data.find(quoteChar, lastPos);
		if (pos == std::string::npos) {
			throw Sapphire::lib::error::Basic(
				"a string attribute value should end with a quote",
				"getStringAttrValue",
				"RuntimeError");
		}
		value = data.substr(lastPos, pos - lastPos);
		++pos;
		attribute.value <<= value.c_str();
	} else {
		// a sequence of string values
		// look for the begin quote: ss"---""---"
		pos += 2;
		if (data[pos] != quoteChar) {
			throw Sapphire::lib::error::Basic(
				"a string attribute value should start with a quote",
				"getStringAttrValue",
				"RuntimeError");
		}
		Sapphire::lib::util::StringSeq seq;
		char ch = quoteChar;
		int idx = 0;
		while (pos < dataSize && ch != spaceChar) {
			lastPos = pos + 1;
			// look for the end quote: ss"---""---"
			pos = data.find(quoteChar, lastPos);
			if (pos == std::string::npos) {
				throw Sapphire::lib::error::Basic(
					"a string attribute value should end with a quote",
					"getStringAttrValue",
					"RuntimeError");
			}
			// this is a string attribute value and put it in a sequence
			value = data.substr(lastPos, pos - lastPos);
			seq.length(idx + 1);
			seq[idx++] = CORBA::string_dup(value.c_str());
			// look for the next begin quote if any
			if (++pos < dataSize)
				ch = data[pos];
		}
		attribute.value <<= seq;
	}
	return true;
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain a non-string attribute value
 *
 * @param
 *  - data      : a string data to be parsed
 *  - attribute : a result attribute to be obtained
 *  - pos       : a current parsing position
 *  - dataSize  : a size of the data buffer
 *  - indicator : a char indicator
 * @return
 *  a boolean to indicate if a sub-element is obtained
 */
//----------------------------------------------------
bool getNonStringAttrValue(
	std::string const & data,
	Sapphire::CAP::ResultAttribute & attribute,
	std::string::size_type & pos,
	std::string::size_type dataSize,
	char indicator
)
{
	std::string::size_type lastPos = pos + 1;
	const char seqIndicator(data[lastPos]);

	pos = data.find(spaceChar, lastPos);
	if (lastPos <= dataSize && pos == std::string::npos) {
		// in case we reach the end attribute value without a space, 
		// set pos to size
		pos = dataSize;
	}
	// get a value
	std::string const value(data.substr(lastPos, pos - lastPos));

	if (indicator == doubleIndicator) {
		if (seqIndicator != doubleIndicator) {
			// a double value
			attribute.value <<= strtod(value.c_str(), NULL);
		} else {
			// a sequence of double values
			Sapphire::lib::util::DoubleSeq seq;
			getDoubleSeq(value, 1, seq); // 1 means starting from the second d
			attribute.value <<= seq;
		}
	} else if (indicator == longIndicator) {
		if (seqIndicator != longIndicator) {
			// a long value
			attribute.value <<= strtol(value.c_str(), NULL, 10);
		} else {
			// a sequence of long values
			Sapphire::lib::util::LongSeq seq;
			getLongSeq(value, 1, seq); // 1 means starting from the second l
			attribute.value <<= seq;
		}
	} else if (indicator == octetIndicator) {
		if (seqIndicator != octetIndicator) {
			// an octet value
			unsigned char val = (unsigned char) strtol(value.c_str(), NULL, 10);
			attribute.value <<= CORBA::Any::from_octet((CORBA::Octet)val);
		} else {
			// a sequence of octet values
			Sapphire::lib::util::OctetSeq seq;
			getOctetSeq(value, 1, seq); // 1 means starting from the second \ 
			attribute.value <<= seq;
		}
	} else if (indicator == booleanIndicator) {
		if (seqIndicator != booleanIndicator) {
			// a boolean value
			if (value == trueIndicator) {
				// true value
				attribute.value <<= CORBA::Any::from_boolean(true);
			} else if (value == falseIndicator) {
				// false value
				attribute.value <<= CORBA::Any::from_boolean(false);
			} 
		} else {
			// a sequence of boolean values
			Sapphire::lib::util::BooleanSeq seq;
			getBooleanSeq(value, 1, seq); // 1 means starting from the second b
			attribute.value <<= seq;
		}
	} else {
		throw Sapphire::lib::error::Basic(
			"incorrect attribute value type",
			"getNonStringAttrValue",
			"RuntimeError");
	}
	return true;
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain an attribute
 *
 * @param
 *  - data      : a string data to be parsed
 *  - attribute : a result attribute
 *  - pos       : a start parsing position
 *  - dataSize  : a size of the data
 * @return
 *  a boolean to indicate if a attribute list is obtained
 */
//----------------------------------------------------
bool expandAttribute(
	std::string const & data,
	Sapphire::CAP::ResultAttribute & attribute,
	std::string::size_type & pos,
	std::string::size_type dataSize
)
{
	std::string::size_type lastPos = pos + 1;
	pos = data.find(equalChar, lastPos);

	if (pos == std::string::npos) {
		return false;
	}

	// get a token
	std::string const token(data.substr(lastPos, pos - lastPos));
	attribute.name = CORBA::string_dup(token.c_str());
	++pos; // increment pass the equal (=) character
	const char indicator(data[pos]); // look for an indicator
	if (indicator == stringIndicator) {
		getStringAttrValue(data, attribute, pos, dataSize, indicator);
	} else if (indicator != spaceChar) {
		getNonStringAttrValue(data, attribute, pos, dataSize, indicator);
	}
	return true;
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain an attribute list
 *
 * @param
 *  - data     : a string data to be parsed
 *  - element  : a result element to be inserted with attribute list
 *  - startPos : a start parsing position
 * @return
 *  a boolean to indicate if a attribute list is obtained
 */
//----------------------------------------------------
bool expandAttributeList(
	std::string const & data, 
	Sapphire::CAP::ResultElement & element,
	std::string::size_type startPos
)
{
	unsigned int attrIdx(0);
	element.attributes.length(0);
	bool hasAttribute(false);

	const std::string::size_type dataSize(data.size());
	std::string::size_type pos(startPos);
	while (std::string::npos != pos && pos < dataSize)
	{
		element.attributes.length(attrIdx + 1);
		if (expandAttribute(data, element.attributes[attrIdx++], pos, dataSize)) {
			hasAttribute = true;
		} else {
			element.attributes.length(attrIdx - 1);
		}
	}
	return hasAttribute;
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain an element list
 *
 * @param
 *  - data    : a string data to be parsed
 *  - element : a result element to be inserted with sub-element list
 *  - pos     : a current parsing position
 * @return
 *  a boolean to indicate if a sub-element list is obtained
 */
//----------------------------------------------------
bool expandElementList(
	std::string const & data, 
	Sapphire::CAP::ResultElement & element,
	std::string::size_type & pos
)
{
	bool hasElement(false);
	int elemIdx(0);
	while (pos != std::string::npos && data[pos+1] != slashChar) {
		element.elements.length(elemIdx+1);
		if (expandElement(data, element.elements[elemIdx++], pos)) {
			hasElement = true;
		} else {
			element.elements.length(elemIdx-1);
		}
	}
	return hasElement;
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain an element value
 *
 * @param
 *  - data : a string data to be parsed; its size is bigger than 0
 *  - element : a result element to be inserted with sub-element
 *  - pos     : a current parsing position
 *  - endPos  : an end position of this element value buffer
 * @return
 *  a boolean to indicate if a sub-element is obtained
 */
//----------------------------------------------------
bool getElemValue(
	std::string const & data,
	Sapphire::CAP::ResultElement & element,
	std::string::size_type pos,
	std::string::size_type endPos
)
{
	const char indicator(data[pos++]);
	const char seqIndicator(data[pos]);
	std::string elemVal = data.substr(pos, endPos - pos);

	if (indicator == stringIndicator) {
		if (seqIndicator != stringIndicator) {
			// this is a single string element
			// check for the begin quote: s"---"; elemVal: "---"
			if (elemVal[0] != quoteChar) {
				throw Sapphire::lib::error::Basic(
					"a string element value should start with a quote",
					"getElemValue",
					"RuntimeError");
			}
			// find the end quote: s"---"; elemVal: "---"
			std::string::size_type lastPos = 1;
			pos = elemVal.find(quoteChar, lastPos);
			if (pos == std::string::npos) {
				throw Sapphire::lib::error::Basic(
					"a string element value should end with a quote",
					"getElemValue",
					"RuntimeError");
			}
			std::string value(elemVal.substr(lastPos, pos - lastPos));
			element.value <<= value.c_str();
		} else {
			// a sequence of string values
			// check for the begin quote: ss"---""---"; elemVal: s"---""---"
			if (elemVal[1] != quoteChar) {
				throw Sapphire::lib::error::Basic(
					"a string element value should start with a quote",
					"getElemValue",
					"RuntimeError");
			}
			Sapphire::lib::util::StringSeq seq;
			getStringSeq(elemVal, 2, seq, elemVal.size()); // 2 means start looking from the begin quote: ss"---"
			element.value <<= seq;
		}
	} else if (indicator == doubleIndicator) {
		if (seqIndicator != doubleIndicator) {
			// a double value: d2.3; elemVal: 2.3
			element.value <<= strtod(elemVal.c_str(), NULL);
		} else {
			// a sequence of double values: dd2.3; elemVal: d2.3
			Sapphire::lib::util::DoubleSeq seq;
			getDoubleSeq(elemVal, 1, seq); // 1 means starting after the second d
			element.value <<= seq;
		}
	} else if (indicator == longIndicator) {
		if (seqIndicator != longIndicator) {
			// a long value: l234; elemVal: 234
			element.value <<= strtol(elemVal.c_str(), NULL, 10);
		} else {
			// a sequence of long values: ll234l567; elemVal: l234l567
			Sapphire::lib::util::LongSeq seq;
			getLongSeq(elemVal, 1, seq); // 1 means starting after the second l
			element.value <<= seq;
		}
	} else if (indicator == octetIndicator) {
		if (seqIndicator != octetIndicator) {
			// an octet value: \5; elemVal: 5
			unsigned char value = (unsigned char) strtol(elemVal.c_str(), NULL, 10);
			element.value <<= CORBA::Any::from_octet((CORBA::Octet)value);
		} else {
			// a sequence of octet values: \\5\7; elemVal: \5\7
			Sapphire::lib::util::OctetSeq seq;
			getOctetSeq(elemVal, 1, seq); // 1 means starting after the second \ 
			element.value <<= seq;
		}
	} else if (indicator == booleanIndicator) {
		if (seqIndicator != booleanIndicator) {
			// a boolean value: bTrue; elemVal: True
			if (elemVal == trueIndicator) {
				// true value
				element.value <<= CORBA::Any::from_boolean(true);
			} else if (elemVal == falseIndicator) {
				// false value
				element.value <<= CORBA::Any::from_boolean(false);
			}
		} else {
			// a sequence of boolean values: bbTruebFalse; elemVal: bTruebFalse
			Sapphire::lib::util::BooleanSeq seq;
			getBooleanSeq(elemVal, 1, seq); // 1 means starting after the second b
			element.value <<= seq;
		}
	} else if (indicator == cdataIndicator) {
		// looking for the begin quote: c"---"; elemVal: "---"
		std::string::size_type cdataLeftPos = elemVal.find(quoteChar, 0);
		if (cdataLeftPos == std::string::npos) {
			throw Sapphire::lib::error::Basic(
				"a cdata value should start with a quote",
				"getElemValue",
				"RuntimeError");
		}
		cdataLeftPos++;
		// looking for the end quote: c"---"; elemVal: "---"
		std::string::size_type cdataRightPos = elemVal.find(quoteChar, cdataLeftPos);
		if (cdataRightPos == std::string::npos) {
			throw Sapphire::lib::error::Basic(
				"a cdata value should end with a quote",
				"getElemValue",
				"RuntimeError");
		}
		std::string::size_type size(elemVal.size());
		// a string value for cdata
		std::string value(elemVal.substr(cdataLeftPos, cdataRightPos-cdataLeftPos));
		element.cdata = CORBA::string_dup(value.c_str());
		if ((cdataRightPos + 1) < size) {
			// an element value or seq after cdata
			pos += (cdataRightPos + 1);
			getElemValue(data, element, pos, endPos);
		}
	} else {
		throw Sapphire::lib::error::Basic(
			"incorrect element value type",
			"getElemValue",
			"RuntimeError");
	}
	return true;
}

//---------------------------------------------------
/**
 * Parse the compact data to obtain an element
 *
 * @param
 *  - data    : a string data to be parsed
 *  - element : a result element to be inserted with sub-element
 *  - pos     : a current parsing position
 * @return
 *  a boolean to indicate if a sub-element is obtained
 */
//----------------------------------------------------
bool expandElement(
	std::string const & data, 
	Sapphire::CAP::ResultElement & element,
	std::string::size_type & pos
)
{
	// initialize this element
//#ifdef 0
	element.name = initCorbaString;
	element.value = initCorbaAny;
	element.cdata = initCorbaString;
//#endif
	element.attributes.length(0);
	element.elements.length(0);

	std::string::size_type leftPos = data.find(leftBracketChar, pos);
	std::string::size_type rightPos = data.find(rightBracketChar, leftPos);
	if (std::string::npos == leftPos || std::string::npos == rightPos)  {
		pos = std::string::npos;
		return false;
	}
	if (data[leftPos + 1] == slashChar) {
		throw Sapphire::lib::error::Basic(
			"incorrect element syntax",
			"expandElement",
			"RuntimeError");
	}
	// get element tag and attribute
	pos = leftPos + 1;
	std::string openTag = data.substr(pos, rightPos - pos);
	std::string::size_type equalPos = openTag.find(equalChar, 0);
	if (equalPos != std::string::npos) {
		// we have attribute
		std::string::size_type attrPos = openTag.find(spaceChar, 0);
		if (attrPos == std::string::npos) {
			throw Sapphire::lib::error::Basic( 
				"incorrect attribute syntax",
				"expandElement",
				"RuntimeError");
		}
		// get open tag name
		std::string elemTag = openTag.substr(0, attrPos);
		element.name = CORBA::string_dup(elemTag.c_str());
		// get attribute list
		expandAttributeList(openTag, element, attrPos);
	} else {
		// just open tag without attribute
		element.name = CORBA::string_dup(openTag.c_str());
	}
	leftPos = data.find(leftBracketChar, rightPos);
	if (leftPos == std::string::npos) {
		throw Sapphire::lib::error::Basic( 
			"incorrect element syntax",
			"expandElement",
			"RuntimeError");
	}
	pos = rightPos + 1;
	if (leftPos > pos) {
		// we have an element value
		getElemValue(data, element, pos, leftPos);
		pos = leftPos;
	}
	if (data[leftPos + 1] == slashChar) {
		// we have no nested sub-element and this the end of this element
		rightPos = data.find(rightBracketChar, leftPos);
		pos = rightPos;
	} else {
		// we have nested sub-element
		expandElementList(data, element, pos);
		if (pos != std::string::npos) {
			leftPos = data.find(leftBracketChar, pos);
			pos = leftPos + 1;
			if (leftPos == std::string::npos || data[pos] != slashChar) {
				throw Sapphire::lib::error::Basic( 
					"incorrect element syntax",
					"expandElement",
					"RuntimeError");
			}
			rightPos = data.find(rightBracketChar, pos);
			if (rightPos == std::string::npos) {
				throw Sapphire::lib::error::Basic( 
					"incorrect element syntax",
					"expandElement",
					"RuntimeError");
			}
			pos = rightPos;
		}
	}
	if (std::string::npos != pos) {
		++pos;
	}
	return true;
}
