// The tree of parsed elements and the reader that makes it (src/io/xml_element_attributes.cpp, src/io/xml_reader.cpp).
//
// XmlNode is a node of a tree; its constructor, destructors and its two list functions (insert 0x0205cb78, remove
// 0x0205cb28) are another object's (0x0205cb28..). XmlElement (vtable 0x020de370) is such a node with a name and a
// list of name/value pairs; its vtable and destructors are the first user's copies (0x02058474's object).
// XmlReader (0x400 bytes, a buffer for names and values) reads text into a tree of XmlElement, with XmlCursor holding
// the place in the text.
#ifndef UNK_020DE370_H
#define UNK_020DE370_H

#include <nitro/types.h>
#include <string>
#include <vector>

#include "name_table.h"

// EVIDENCE: the tree node under XmlElement: readElement inserts each child element into its parent, PvsData::load
//   walks the children; only the XML code uses it. Was Unk_0205cc88.
struct XmlNode {
    XmlNode* firstChild;  // EVIDENCE: insertChild sets it for the first child; loops start at it. Was unk_04.
    XmlNode* next;        // EVIDENCE: the next sibling (insertChild links after another; loops step through it). Was unk_08.
    XmlNode* parent;      // EVIDENCE: insertChild sets it; the destructor takes the node out of it. Was unk_0C.
    XmlNode* lastChild;   // EVIDENCE: insertChild appends after it (no "after" given). Was unk_10.

    XmlNode();
    virtual ~XmlNode();
    BOOL removeChild(XmlNode* child);  // EVIDENCE: unlinks the child from firstChild/next, fixes lastChild, clears its next/parent. Was func_0205cb28.
    BOOL insertChild(XmlNode* child, XmlNode* after);  // EVIDENCE: takes the child out of its parent, links it after "after" (or last). Was func_0205cb78.
};

// EVIDENCE: an element's name="value" pair: readElement reads the name, '=', the quoted value (entities unescaped).
//   Was Unk_020de370_Attr.
struct XmlAttribute {
    NameId<XmlNames> name;  // Was unk_00.
    std::string value;      // Was unk_04.
};

// EVIDENCE: an element of the parsed text: its tag name ("pvs", "sets", "Set", "viewVolume", ..., or "__EmbeddedData"
//   for text) and its attributes; PvsData::load compares the names. Was Unk_020de370.
struct XmlElement : XmlNode {
    NameId<XmlNames> name;                 // EVIDENCE: the tag read after '<' (closing tag must match). Was unk_14.
    std::vector<XmlAttribute> attributes;  // EVIDENCE: the pairs read before '>' or "/>". Was unk_18.

    const char* getAttribute(const NameId<XmlNames>& key) const;  // EVIDENCE: the value of the pair named key, 0 if none (load asks "count", "name"). Was func_0205be40.
};

// EVIDENCE: the reader's place in the text: init(str, len) sets start/pos/end; its functions skip spaces (counting
//   '\n'), "<?...>", text, and read names and quoted values. Was Unk_0205c594.
struct XmlCursor {
    const char* start;  // Was unk_00.
    const char* pos;    // EVIDENCE: advanced by every read and skip. Was unk_04.
    const char* end;    // EVIDENCE: str + len; reads stop there. Was unk_08.
    s32 line;           // EVIDENCE: incremented for each '\n' skipped. Was unk_0C.

    // REVISIT: the end test and the skipping of spaces are inline functions only so that the compiler reads
    // pos and end again where the ROM does; skipSpaces (called once, from readElement) is the skipping
    // out of line, which the ROM has as a function of its own.
    bool notAtEnd() const { return pos < end; }
    void skipSpacesInline() {
        while (pos < end && *pos <= ' ') {
            if (*pos == '\n') {
                line++;
            }
            pos++;
        }
    }
    void init(const char* str, int len);  // Was func_0205c594.
    BOOL skipSpaces();                     // EVIDENCE: skips characters <= ' '. Was func_0205c564.
    void skipDeclaration();                // EVIDENCE: skips spaces, then a "<?" ... '>' declaration. Was func_0205c4f0.
    void skipText();                       // EVIDENCE: moves to the next '<' (the text of "__EmbeddedData"). Was func_0205c4c4.
    BOOL accept(const char* str);          // EVIDENCE: strnicmp at pos; on a match steps over it and the spaces after ("<", "=", "/", ">", "</"). Was func_0205c468.
    BOOL readName(char* out, int max);     // EVIDENCE: copies [A-Za-z_][A-Za-z0-9_]* (tag and attribute names). Was func_0205c3d4.
    BOOL readQuoted(char* out, int max);   // EVIDENCE: copies what is between '"' and '"' (attribute values). Was func_0205c348.
};

// EVIDENCE: reads XML text into a tree of XmlElement (tags, name="value" pairs, children up to "</name>", text as
//   "__EmbeddedData", &lt; &gt; &amp; &quot;); PvsData::load makes it (xmlReader) for each .pvs file. Was Unk_0205ca80.
struct XmlReader {
    char buffer[0x400];  // EVIDENCE: where readName/readQuoted put each name and value (max 0x3ff). Was unk_000.

    XmlReader();
    ~XmlReader();
    XmlElement* parse(const char* str, int len);  // EVIDENCE: a new root element read from the text (after "<?...>"), 0 on error. Was func_0205ca20.
    void unescape(char* str);                     // EVIDENCE: turns &lt; &gt; &amp; &quot; back into < > & " in place. Was func_0205c964.
    BOOL readElement(XmlCursor* cursor, XmlElement* element);  // EVIDENCE: one element: "<name", pairs, "/>" or '>' children "</name>". Was func_0205c5a4.
};

// the XmlReader PvsData::load makes for each .pvs file
extern "C" {
extern XmlReader* xmlReader;
}

#endif
