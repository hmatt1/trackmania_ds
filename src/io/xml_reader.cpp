// 0x0205c348..0x0205cb28 (.text), 0x020db3bc..0x020db3e4 (.rodata), 0x020de600..0x020de6b8 (.data), 0x020f572c (.bss,
// xmlReader): one translation unit, Thumb.
//
// XmlReader reads text into a tree of XmlElement (src/unk_020de370.h): parse makes the root and
// readElement reads one element (its name, its name="value" pairs, then its children up to the closing tag, or a
// text up to the next '<' as an element "__EmbeddedData"), with XmlCursor's functions reading names, quoted values
// and fixed strings and skipping spaces. unescape turns &lt; &gt; &amp; &quot; back into characters. The
// object's functions come in the reverse of their order here, then the copies of the pairs' vector code that
// 0x0205be40's object has not (append, construct_at_end).
// REVISIT: the object's start and end are read off the string pools (0x0205be40's pool ends where this one starts)
// and the calls: the tree's insert and remove (0x0205cb78, 0x0205cb28) are taken as the next object's, with the
// tree's constructor and destructors.
#include <nitro.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

#include "xml.h"

// MSL Extras (extras_string.h).
extern "C" int strnicmp(const char*, const char*, size_t);

// REVISIT: no auto-inlining in this file: the ROM calls every function of the object that its other functions use,
// even those with one caller (init, unescape, skipText), while the functions in the class body
// (and the library's) are inlined. The pragma stands for whatever the original had (a project setting for the
// file, or functions too big to inline).
#pragma auto_inline off

// The reader of the .pvs files, made for each file and deleted after it (src/unk_02058474.cpp).
// EVIDENCE: PvsData::load makes the XmlReader here, parses with it and deletes it. Was data_020f572c.
extern "C" {
XmlReader* xmlReader;
}

XmlReader::XmlReader() {}

XmlReader::~XmlReader() {}

XmlElement* XmlReader::parse(const char* str, int len) {
    XmlCursor cursor;
    cursor.init(str, len);
    XmlElement* root = new XmlElement;
    cursor.skipDeclaration();
    if (!readElement(&cursor, root)) {
        delete root;
        root = 0;
    }
    return root;
}

struct XmlEntity {
    const char* text;
    char character;
};

// REVISIT: the end test is an inline function only so that the loop reads the character again (the ROM does; with
// `*str != 0` in the loop the compiler keeps it in a register). The original may have had a helper or macro here.
// Was func_0205c964_a: the `*s != 0` end-test helper used by XmlReader::unescape's loop.
static inline bool unescape_a(const char* s) { return *s != 0; }

void XmlReader::unescape(char* str) {
    char* dst = str;
    while (unescape_a(str)) {
        if (*str == '&') {
            XmlEntity entities[] = {{"&lt;", '<'}, {"&gt;", '>'}, {"&amp;", '&'}, {"&quot;", '"'}, {0, 0}};
            int i;
            for (i = 0; entities[i].text != 0; i++) {
                if (strncmp(str, entities[i].text, strlen(entities[i].text)) == 0) {
                    *dst++ = entities[i].character;
                    str += strlen(entities[i].text);
                    break;
                }
            }
            if (entities[i].text == 0) {
                *dst++ = *str++;
            }
        } else {
            *dst++ = *str++;
        }
    }
    *dst = 0;
}

// Stand-in (nothing calls it; the link drops it) for the writer whose strings the object's pool has after the
// reader's (tab, ' %s="%s"', '/>' and '>' each with a newline; "<", "</" and ">" shared).
// REVISIT: stand-in. The original wrote the tree out (to a file or the debug output); its code is gone, only its
// strings are left. What it called is not known: printf here is a guess that only puts the strings in order.
// Was func_0205c348_standin: recursive XML-tree printer stand-in (XmlCursor::readQuoted's write side).
void readQuoted_standin(XmlElement* e, int depth) {
    int i;
    for (i = 0; i < depth; i++) {
        std::printf("\t");
    }
    std::printf("<");
    std::printf(e->name.c_str());
    for (u32 j = 0; j < e->attributes.size(); j++) {
        std::printf(" %s=\"%s\"", e->attributes[j].name.c_str(), e->attributes[j].value.c_str());
    }
    if (e->firstChild == 0) {
        std::printf("/>\n");
        return;
    }
    std::printf(">\n");
    for (XmlNode* firstChild = e->firstChild; firstChild != 0; firstChild = firstChild->next) {
        readQuoted_standin((XmlElement*)firstChild, depth + 1);
    }
    for (i = 0; i < depth; i++) {
        std::printf("\t");
    }
    std::printf("</");
    std::printf(e->name.c_str());
    std::printf(">\n");
}

BOOL XmlReader::readElement(XmlCursor* cursor, XmlElement* element) {
    cursor->skipSpaces();
    if (!cursor->accept("<")) {
        element->name = NameId<XmlNames>("__EmbeddedData");
        element->attributes.push_back(XmlAttribute());
        XmlAttribute& attr = element->attributes.front();
        attr.name = NameId<XmlNames>("data");
        attr.value = "";
        cursor->skipText();
        return TRUE;
    }
    if (!cursor->readName(buffer, 0x3ff)) {
        return FALSE;
    }
    element->name = NameId<XmlNames>(buffer);
    while (cursor->readName(buffer, 0x3ff)) {
        element->attributes.push_back(XmlAttribute());
        XmlAttribute& attr = element->attributes.back();
        attr.name = NameId<XmlNames>(buffer);
        if (!cursor->accept("=")) {
            element->attributes.resize(element->attributes.size() - 1);
            return FALSE;
        }
        if (!cursor->readQuoted(buffer, 0x3ff)) {
            element->attributes.resize(element->attributes.size() - 1);
            return FALSE;
        }
        unescape(buffer);
        attr.value = buffer;
    }
    BOOL empty = cursor->accept("/");
    if (!cursor->accept(">")) {
        return FALSE;
    }
    if (empty) {
        return TRUE;
    }
    while (!cursor->accept("</")) {
        XmlElement* child = new XmlElement;
        cursor->skipDeclaration();
        if (!readElement(cursor, child)) {
            delete child;
            child = 0;
        }
        if (child == 0) {
            return FALSE;
        }
        element->insertChild(child, 0);
    }
    if (!cursor->readName(buffer, 0x3ff)) {
        return FALSE;
    }
    if (element->name != NameId<XmlNames>(buffer)) {
        return FALSE;
    }
    return cursor->accept(">");
}

void XmlCursor::init(const char* str, int len) {
    start = str;
    pos = str;
    end = str + len;
    line = 0;
}

BOOL XmlCursor::skipSpaces() {
    skipSpacesInline();
    return TRUE;
}

void XmlCursor::skipDeclaration() {
    skipSpacesInline();
    if (end - pos >= 2 && pos[0] == '<' && pos[1] == '?') {
        while (notAtEnd()) {
            pos++;
            if (*pos == '>') {
                pos++;
                return;
            }
        }
    }
}

void XmlCursor::skipText() {
    while (pos < end) {
        pos++;
        if (*pos == '<') {
            return;
        }
    }
}

BOOL XmlCursor::accept(const char* str) {
    int len = strlen(str);
    if (notAtEnd() && strnicmp(pos, str, len) == 0) {
        pos += len;
        skipSpacesInline();
        return TRUE;
    }
    return FALSE;
}

BOOL XmlCursor::readName(char* out, int max) {
    const char* pos_ = pos;
    if (pos_ >= end || !((*pos_ >= 'a' && *pos_ <= 'z') || (*pos_ >= 'A' && *pos_ <= 'Z') || *pos_ == '_')) {
        return FALSE;
    }
    do {
        if (--max == 0) {
            return FALSE;
        }
        *out++ = *pos_++;
    } while (pos_ < end && ((*pos_ >= 'a' && *pos_ <= 'z') || (*pos_ >= 'A' && *pos_ <= 'Z') || *pos_ == '_' ||
                            (*pos_ >= '0' && *pos_ <= '9')));
    *out = 0;
    pos = pos_;
    skipSpacesInline();
    return TRUE;
}

BOOL XmlCursor::readQuoted(char* out, int max) {
    if (!notAtEnd() || *pos != '"') {
        return FALSE;
    }
    pos++;
    while (*pos != '"') {
        if (pos >= end) {
            return FALSE;
        }
        if (max-- == 0) {
            return FALSE;
        }
        *out++ = *pos;
        pos++;
    }
    *out = 0;
    pos++;
    skipSpacesInline();
    return TRUE;
}
