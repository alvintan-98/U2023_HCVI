/////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Description:
//    This is the base class for a gdt instrument.
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/01/06       Initial implementation, val_PMOS_107227
//              09/27/06       val_PMOS_109143 self contained object (remove pointer_base)
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: 4gl/class/GDT/GDT_Instrument.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(GDT_INSTRUMENT_HXX)
#define GDT_INSTRUMENT_HXX

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <sys/time.h> 
#include <vector>
#include <set>
#include <string>

#include <dev/GDTInstrument.h>		// content moved to /vobs/source/include/dev as part of 3rd party interface

// class definitions
class XML_Node;
struct basicxmlnode;

#if defined(PHASE_EXEC_LIB) || defined(TCDRIVER_EXTM_FORCE_GDTMANAGER)
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
// The GDT manager owns and manages GDT instrument access / naming conventions.
//   Allows Envision fixed or Unison registered 
//     index methods to access GDT_Instruments
//   The manager only exists in the UTRL or EVRT process. 
class EVD_GdtManager {
protected:
	EVD_GdtManager();	   // Only createable by subClass implementor.
	virtual ~EVD_GdtManager();

public:
	static EVD_GdtManager &Reference(); // Return pointer to the singleton instance.

	// String conversion methods: index => name, name => index.
	virtual const std::string &getGdtName(int)  const =0;
	virtual int getGdtIndex(const std::string&) const =0;

	virtual std::vector<int> getGdtsFromResource(int absolute_resource) const =0;

	virtual std::string getSystemGdtNames() const =0;
	virtual bool isSystemGdt(int) const =0;

	virtual EVD_GDTInstrument *getGdt(int) const =0; // Returns NULL if no instrument exists for Index.
	virtual void stuffGdt(int, EVD_GDTInstrument*) =0; // For old style Envision type registration.
	// For Unison style registration.
	virtual int stuffGdt(const std::string &name, EVD_GDTInstrument *gdt, const std::set<int> &rsrcSet) =0;

	// In Envison, the id set is is the EVO_GDT_TYPE enum table of installed GDT's.
	//  In Unison, the id set is the set of registered GDT IDs.
	virtual std::vector<int> getGdtIds() const =0;
	virtual bool empty() const =0;

private: // Disallow copies of any kind.
	EVD_GdtManager(const EVD_GdtManager&);
	EVD_GdtManager &operator=(const EVD_GdtManager&);
};
//--End of GdtManager section-------------------------------------------------
//----------------------------------------------------------------------------
#endif // defined(PHASE_EXEC_LIB) || defined(TCDRIVER_EXTM_FORCE_GDTMANAGER)


// XML parser for Unison panel reading 126603

/*
Copyright (c) 2003 Daniel W. Howard

Permission is hereby granted, free of charge, to any
person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the
Software without restriction, including without
limitation the rights to use, copy, modify, merge,
publish, distribute, sublicense, and/or sell copies of the
Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice
shall be included in all copies or substantial portions of
the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS
OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR
OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE. IN
NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE
FOR ANY SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
DAMAGES, OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF
USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/


/* basicxmlnode: simple xml node memory representation */
struct basicxmlnode
{
  char *tag; /* always non-NULL */
  char *text; /* body + all whitespace, always non-NULL */
  char **attrs; /* array of strings, NULL marks end */
  char **values; /* array of strings, NULL marks end */
  struct basicxmlnode **children; /* similar */
  int *childreni; /* children positions in text */
};

void deletebasicxmlnode( struct basicxmlnode * node );
struct basicxmlnode * readbasicxmlnode( FILE * fpi );


/*
Copyright (c) 2009 Eddie Lee

Permission is hereby granted, free of charge, to any
person obtaining a copy of this software and associated
documentation files (the "Software"), to deal in the
Software without restriction, including without
limitation the rights to use, copy, modify, merge,
publish, distribute, sublicense, and/or sell copies of the
Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice
shall be included in all copies or substantial portions of
the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR
PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS
OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR
OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE. IN
NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE
FOR ANY SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
DAMAGES, OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF
USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/

#include <fstream>

/* Basically a wrapper around basicxmlnode (bxmlnode.h) */
class XML_Node
{
 private:
    std::string tag;
    std::string text;
    // attributes
    std::vector<std::string> attr;
    std::vector<std::string> vals;
    // vector of children..
    std::vector<XML_Node*> children;
    
    // initialize node given a bmxlnode (will also init children..)
    void initNode(basicxmlnode *bxmlnode);
    // check to see if the text is valid (not just blanks spaces)
    bool isValidText( const std::string &str ) const;

 public:
    XML_Node(); // blank node
    XML_Node( const std::string & file_name ); // create node from filename (root node)..
    XML_Node(basicxmlnode *bxmlnode); // create node from basicxmlnode struct..
    ~XML_Node(); // delete node and children..
    
    // tag
    std::string fetchTag() const { return this->tag; }

    // text
    bool hasText() const { return this->text.compare("") != 0; }
    std::string fetchText() const { return this->text; }
    
    // children
    int numChildren() const { return static_cast<int>(this->children.size()); }
    bool hasChildren() const { return !this->children.empty(); }

    XML_Node * fetchChild( const std::string & tag, int index = 0 );  // returns first instance.. (returns null if not found)
    std::vector<XML_Node*> fetchChildren( const std::string & tag ); // fetch children with tag name..

};






#endif
