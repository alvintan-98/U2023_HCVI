/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 * A simple Xml parser which runs over a given input stream.
 *  Provides a section registration mechanism to allow user data conversion.
 *  XmlTags are converted to 'NameToken' objects for case-sensitive parsing.
 *  Verifies sections balance, with error recovery.  
 *  Produces a errorList of the errors detected.
 *  When used without any registration simply provides xml sanity checking.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <vector>
#include <iostream>
#include "cosmlib/token/NameToken.h"
#include <map>
#include "cosmlib/thread_support/AtomicCounter.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"

namespace LTXC
{
	namespace Cosmos {

		class XmlParser {
		public:
			// Various helper objects for data handling.
			class FilePosition {
				friend std::ostream &operator<<(std::ostream&, const FilePosition&);
				unsigned int _lineNum;
				unsigned int _charPos;
			public:
				~FilePosition();
				FilePosition();
				FilePosition(const FilePosition&);
				FilePosition &operator=(const FilePosition&);
				unsigned int lineNum() const { return _lineNum; }
				unsigned int charPos() const { return _charPos; }

				bool eof() const;
				void inc(bool nline=false);
				void clear();
			};
			class CharBuffer {
				friend std::ostream &operator<<(std::ostream&, const CharBuffer&);
				union { // Sized to 16 bytes.
					struct {
						unsigned char _size; // == 0xff if _heap. ** aligns with _heap._hFlg;
						char _arr[15]; // Local buffer space to fill out 16 bytes.
					} _local;
					struct {  // Sized to support 64bit pointer.
						unsigned char  _hFlg; // == 0xff if heap, ** aligns with _local._size;
						unsigned char  _sFlg; // == 0xff if stuffed.
						unsigned short _used; // Used space in buf.
						unsigned int  _alloc; // Alloced size.
						char *_buf; // Buff pointer, always null terminated.
						char *x64;  // Reserved for x64 conversion.
					} _heap;
				} _data;
				bool isHeap() const;
			public:
				CharBuffer(size_t reserve = 0);
				~CharBuffer();
				void stuff(const CharBuffer&);
				void accum(char);
				void init();
				void trim(int);
				const char *c_str() const;
				bool        empty() const;
				unsigned int size() const;
				char operator[](int) const;
			    size_t find_first_of(char) const;
			private: // Disallow copies of any kind.
				CharBuffer(const CharBuffer&);
				CharBuffer &operator=(const CharBuffer&);
			};

			typedef enum { Unknown, Header, Tag, CData, Attrib, Comment } TagSectionType;
			class TagSection;
			typedef ManagedObjectVector<TagSection> TagList;
			class TagSection {
				friend std::ostream &operator<<(std::ostream&, const TagSection&);
				// TagSection is refCounted since it can be referenced by error list.
				AtomicCounter _refCount; 
			protected:
				virtual ~TagSection(); // Only deletable by baseclass destroy method.
				TagSection(); // Only createable by subclass objects

				virtual void tagPrint(std::ostream &out, bool openTag) const;
				virtual unsigned int printLen() const;

			public:
				void incRefCount() { _refCount.inc(); }
				void destroy()     { if (_refCount.dec()) delete this; }

				virtual const KeyNameToken &keyToken() const;
				virtual const std::string      &name() const;
				virtual const CharBuffer   &contents() const;
				virtual const FilePosition    &start() const;
				virtual const TagList       &tagList() const;
				virtual bool                 isEmpty() const;
				virtual bool                isAttrib() const;
				virtual bool              hasAttribs() const;
				virtual TagSectionType   sectionType() const { return Unknown; }
				virtual char            getQuoteChar() const { return 0; }
				virtual unsigned int  memSize() const = 0;
				virtual unsigned int numTags(unsigned int depth, unsigned int &tags, unsigned int &atts) const;

				// Returns number of matching tag/attributes(keys).
				//  doDeep = true,  in the tree from this point down.
				//  doDeep = false, in current section only.
				unsigned int count(const NameToken&, bool goDeep=false) const;
				// Returns matching tag/attribute [key][idx] within this section.
				TagSection   *find(const NameToken&, unsigned int idx=0) const;

				virtual void setStorage(const CharBuffer&);
				virtual void addTag(TagSection*);

				virtual void displayInfo(std::ostream &ostr, bool goDeep, 
										 const std::string &offs="") const;

				virtual void printTree(std::ostream&, int maxLength=0, bool addCR=false,
									   const std::string &offs="") const;

			private: // Disallow copies of any kind.
				TagSection(const TagSection&);
				TagSection &operator=(const TagSection&);
			};
			typedef ManagedObjectPointer<TagSection> TagSectionPtr;
			
			class ParseErr {
				friend std::ostream &operator<<(std::ostream&, const ParseErr&);
			public:
				// Orderer in severity level, higher values are more severe.
				typedef enum { Unknown, 
							   Recursion, NoHeader, EmbedHead, RandomData,
							   MultiContent, BadComment, BadString, BadAttrib, 
							   MultiRoot, BadTag, NoClose, NoOpen } ErrType;
			private:
				~ParseErr();	// Only deletable by destroy method.
				// ParseErr is refCounted since it is returned to the caller.
				AtomicCounter _refCount; 

				const ErrType      _errType;
				const FilePosition _errStart;
				const FilePosition _recovered;
				const std::string  _errText;
				ManagedObjectPointer<TagSection> _section;

			public:
				void incRefCount() { _refCount.inc(); }
				void destroy()     { if (_refCount.dec()) delete this; }

				ParseErr(ErrType, const FilePosition&, const FilePosition&, TagSection*, const CharBuffer&);

				const std::string &errTypeName() const;
				ErrType                errType() const { return _errType; }
				const std::string     &errText() const { return _errText; }
				const FilePosition   &errStart() const { return _errStart; }
				const FilePosition  &recovered() const { return _recovered; }
				const TagSection   *tagSection() const { return _section; }

			private: // Disallow copies of any kind.
				ParseErr(const ParseErr&);
				ParseErr &operator=(const ParseErr&);
			};
			typedef ManagedObjectVector<ParseErr> ParseErrList;

			// Section handler is called when a section is closed 
			//  in the linear top-down parsing of the file.
			class SectionHandler {
				AtomicCounter _refCount; 
				const KeyNameToken &_key;
			protected:
				virtual ~SectionHandler() {}; // Only deletable by baseclass destroy method.
			public:
				void incRefCount() { _refCount.inc(); }
				void destroy()     { if (_refCount.dec()) delete this; }

				SectionHandler(const KeyNameToken &k): _key(k) {};

				const KeyNameToken &getKey() const { return _key; }

				// Context Data passed through the parsing process to the Section handlers.
				class ContextData { 
				public:
					ContextData() {};
					virtual ~ContextData() {};
				private: // Disallow copies of any kind.
					ContextData(const ContextData&);
					ContextData &operator=(const ContextData&);
				};
				virtual void processTree(const TagSectionPtr&, ContextData*,
										 const XmlParser*) =0; // Subclass implementation.

			private: // Disallow copies of any kind.
				SectionHandler(const SectionHandler&);
				SectionHandler &operator=(const SectionHandler&);
			};
			typedef ManagedObjectPointer<SectionHandler> SectionHandlerPtr;

			//---------------------------------------------------------
			//---------------------------------------------------------
			// Input File wrapper.
			class InFile {
				const std::string _fname;
			public:
				InFile(const std::string &n): _fname(n) {}
				virtual ~InFile() {}
				const std::string &fileName() const { return _fname; }
				virtual char    get() =0;
				virtual void  clear() =0;
				virtual int rdstate() =0;
				virtual void putback(char) =0;
			private:
				InFile(const InFile&);
				InFile &operator=(const InFile&);
			};
			//--------------------------------------------------------
			// Handler to read file in one shot to a temporary buffer.
			//  Around 25% faster than the istream wrapper version.
			class FullFileBuffer : public InFile {
				std::string _errString;
				char *_buf;
				unsigned int _idx;
				unsigned int _size;
			public:
				FullFileBuffer(const std::string &filename);
				~FullFileBuffer();
				operator bool() const; // Return true if file is ready to use after open.
				const std::string &errString() const { return _errString; } // Error reason without filename.
				int      size() const { return _size; }
				char    get();
				void  clear();
				int rdstate();
				void putback(char c);
			private:
				FullFileBuffer(const FullFileBuffer&);
				FullFileBuffer &operator=(const FullFileBuffer&);
			};
			//--------------------------------------------------------
			// Simple istream wrapper to allow it's usage.
			class IstreamWrapper : public InFile {
				std::istream &_ifile;
			public:
				IstreamWrapper(std::istream &inf, std::string &name): InFile(name), _ifile(inf) {}
				~IstreamWrapper() {}
				operator std::istream&() { return _ifile; }
				char    get() { return _ifile.get(); }
				void  clear() { _ifile.clear(); }
				int rdstate() { return _ifile.rdstate(); }
				void putback(char c) { _ifile.putback(c); }
			private:
				IstreamWrapper(const IstreamWrapper&);
				IstreamWrapper &operator=(const IstreamWrapper&);
			};

			//--------------------------------------------------------------------
			XmlParser();
			~XmlParser();

			void addSectionHandler(const SectionHandlerPtr&);

			TagSectionPtr parseFile(InFile&,
									bool checkHeader=true, 
									bool allowRecursion=false, 
									bool captureComments=false, 
									SectionHandler::ContextData *cData=0);
			const TagList &getHeaders() const;
			unsigned int getCDataCount() const;
			unsigned int getCommentCount() const;
			unsigned int getRecursionCount() const;
			const ParseErrList &getErrors() const;

			// TestCase helper output methods.
			void displayWithLineNums(std::ostream &out, std::istream &xml, unsigned int startLineNum=1) const;
			bool displayErrInfo(std::ostream &out, const std::string &name, std::istream &xml) const;
			void displayStreamInfo(std::ostream &out, const std::string &name, std::istream &xml) const;

			//--------------------------------------------------------------------
			//--------------------------------------------------------------------
			// Generic helper routines for usage by generators taking dynamic user data for Xml generation.
			static bool isValidTagName   (const char *name); // Includes xml name check.
			static bool isValidAttribName(const char *name);
			static bool isValidContent   (const char *content); // Checks for '<' in content data.
			static bool isValidCData     (const char *cdata);   // Checks for "]]>" in CData data.
			static bool isValidMultiTagComment(const char *comment);  // Checks for "-->" in Comment data.
			static bool isValidSingleTagComment(const char *comment); // Checks for '>' in Comment data.
			// Returns 0 if not a usable attribute value, otherwise quote character to enclose quote with.
			static char getAttribQuoteChar(const char *attribValue);

			//--------------------------------------------------------------------
		private:
			InFile     *_inFile;
			FilePosition _filePos;
			unsigned int _recursionCount;
			unsigned int _commentCount;
			unsigned int _cdataCount;
			bool _captureComments;
			bool _allowRecursion;
			bool _eof;
			bool _err;

			typedef std::vector<unsigned int> IndexList;
			typedef std::map<NameToken::KeyType, IndexList> TagMap;
			TagMap        _tagMap;
			TagList       _tagStack;
			TagList       _headerTags;
			TagSectionPtr _treeRoot;
			ParseErrList  _errList;

			ManagedObjectMap<NameToken::KeyType, SectionHandler> _handlers;
			SectionHandler::ContextData *_cxtData;

			typedef enum { StartState=0, CommentDetect=1, StringDetect=2 } ParseStates;
			int _parseState;
			FilePosition _tagStart;
			FilePosition _contentStart;
			CharBuffer   _tagName;
			CharBuffer   _bldBuff;
			CharBuffer   _badContent;
			CharBuffer   _badChars;
			TagList      _attribList;

			unsigned int _getC(bool skipws);
			unsigned int _closeAttrib();
			void _closeComment();
			void _nextTag();
			typedef enum { NoTag, OpenTag, CloseTag, EmptyTag, HeaderTag } TagType;
			bool _malformedTag(unsigned int c, TagType ttype);
			TagType _findTag();

			//--------------------------------------------------------------------
		private: // Disallow construction of any type.
			XmlParser(const XmlParser&);
			XmlParser &operator=(const XmlParser&);
		};
	}
}

