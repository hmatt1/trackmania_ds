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
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

#include "unk_020de370.h"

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
    XmlCursor p;
    p.init(str, len);
    XmlElement* e = new XmlElement;
    p.skipDeclaration();
    if (!readElement(&p, e)) {
        delete e;
        e = 0;
    }
    return e;
}

struct XmlEntity {
    const char* text;
    char character;
};

// REVISIT: the end test is an inline function only so that the loop reads the character again (the ROM does; with
// `*str != 0` in the loop the compiler keeps it in a register). The original may have had a helper or macro here.
static inline bool func_0205c964_a(const char* s) { return *s != 0; }

void XmlReader::unescape(char* str) {
    char* d = str;
    while (func_0205c964_a(str)) {
        if (*str == '&') {
            XmlEntity t[] = {{"&lt;", '<'}, {"&gt;", '>'}, {"&amp;", '&'}, {"&quot;", '"'}, {0, 0}};
            int i;
            for (i = 0; t[i].text != 0; i++) {
                if (strncmp(str, t[i].text, strlen(t[i].text)) == 0) {
                    *d++ = t[i].character;
                    str += strlen(t[i].text);
                    break;
                }
            }
            if (t[i].text == 0) {
                *d++ = *str++;
            }
        } else {
            *d++ = *str++;
        }
    }
    *d = 0;
}

// Stand-in (nothing calls it; the link drops it) for the writer whose strings the object's pool has after the
// reader's (tab, ' %s="%s"', '/>' and '>' each with a newline; "<", "</" and ">" shared).
// REVISIT: stand-in. The original wrote the tree out (to a file or the debug output); its code is gone, only its
// strings are left. What it called is not known: printf here is a guess that only puts the strings in order.
void func_0205c348_standin(XmlElement* e, int depth) {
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
    for (XmlNode* c = e->firstChild; c != 0; c = c->next) {
        func_0205c348_standin((XmlElement*)c, depth + 1);
    }
    for (i = 0; i < depth; i++) {
        std::printf("\t");
    }
    std::printf("</");
    std::printf(e->name.c_str());
    std::printf(">\n");
}

BOOL XmlReader::readElement(XmlCursor* p, XmlElement* e) {
    p->skipSpaces();
    if (!p->accept("<")) {
        e->name = NameId<XmlNames>("__EmbeddedData");
        e->attributes.push_back(XmlAttribute());
        XmlAttribute& a = e->attributes.front();
        a.name = NameId<XmlNames>("data");
        a.value = "";
        p->skipText();
        return TRUE;
    }
    if (!p->readName(buffer, 0x3ff)) {
        return FALSE;
    }
    e->name = NameId<XmlNames>(buffer);
    while (p->readName(buffer, 0x3ff)) {
        e->attributes.push_back(XmlAttribute());
        XmlAttribute& a = e->attributes.back();
        a.name = NameId<XmlNames>(buffer);
        if (!p->accept("=")) {
            e->attributes.resize(e->attributes.size() - 1);
            return FALSE;
        }
        if (!p->readQuoted(buffer, 0x3ff)) {
            e->attributes.resize(e->attributes.size() - 1);
            return FALSE;
        }
        unescape(buffer);
        a.value = buffer;
    }
    BOOL empty = p->accept("/");
    if (!p->accept(">")) {
        return FALSE;
    }
    if (empty) {
        return TRUE;
    }
    while (!p->accept("</")) {
        XmlElement* c = new XmlElement;
        p->skipDeclaration();
        if (!readElement(p, c)) {
            delete c;
            c = 0;
        }
        if (c == 0) {
            return FALSE;
        }
        e->insertChild(c, 0);
    }
    if (!p->readName(buffer, 0x3ff)) {
        return FALSE;
    }
    if (e->name != NameId<XmlNames>(buffer)) {
        return FALSE;
    }
    return p->accept(">");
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
    const char* q = pos;
    if (q >= end || !((*q >= 'a' && *q <= 'z') || (*q >= 'A' && *q <= 'Z') || *q == '_')) {
        return FALSE;
    }
    do {
        if (--max == 0) {
            return FALSE;
        }
        *out++ = *q++;
    } while (q < end && ((*q >= 'a' && *q <= 'z') || (*q >= 'A' && *q <= 'Z') || *q == '_' ||
                            (*q >= '0' && *q <= '9')));
    *out = 0;
    pos = q;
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
