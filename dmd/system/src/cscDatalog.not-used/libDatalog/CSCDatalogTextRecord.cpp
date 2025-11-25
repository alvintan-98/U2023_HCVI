#include "CSCDatalogTextRecord.h"
#include "CSCDatalogXMLUtils.h"
#include <string>
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>

using namespace CSC::Datalog;

void *TextRecord::toXML(void *DOMdoc) const
{
	// Transform text records into XML comments.
	DOMDocument *doc = reinterpret_cast<DOMDocument*>(DOMdoc);
	std::string t(m_text);
	// Remove any trailing newline to make the comment look better.
	if (t.empty() == false && t[t.size() - 1] == '\n') {
		t.erase(t.size() - 1);
	}
	return doc->createComment(X(t));
}

void TextRecord::fromXML(void *rootNode)
{
	DOMNode *node = reinterpret_cast<DOMNode*>(rootNode);
	if (node->getNodeType() == DOMNode::COMMENT_NODE) {
		DOMComment *comment = dynamic_cast<DOMComment*>(node);
		std::string t(Str(comment->getData()));
		if (t[t.size() - 1] != '\n') {
			t += '\n';
		}
		m_text = t;
	}
}
