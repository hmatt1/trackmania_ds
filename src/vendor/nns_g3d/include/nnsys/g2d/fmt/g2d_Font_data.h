/*---------------------------------------------------------------------------*
  Project:  NITRO-System - Graphics 2D
  File:     g2d_Font_data.h

  Copyright 2005-2007 Nintendo.  All rights reserved.

  These coded instructions, statements, and computer programs contain
  proprietary information of Nintendo of America Inc. and/or Nintendo
  Company Ltd., and are protected by Federal copyright law.  They may
  not be disclosed to third parties or copied or duplicated in any form,
  in whole or in part, without the prior written consent of Nintendo.

  $Log: g2d_Font_data.h,v $
  Revision 1.9  2007/03/13 07:29:25  hatamoto_minoru
  Updated copyright year.

  Revision 1.8  2007/02/16 06:12:51  hatamoto_minoru
  Support for Ver. 0.1 resources has been discontinued.
  Added support for vertical writing/vertical display.

  Revision 1.7  2005/06/09 08:36:19  hatamoto_minoru
  Revised the structure definition for the old version.

  Revision 1.6  2005/05/30 10:14:19  hatamoto_minoru
  Added support for older versions.

  Revision 1.5  2005/05/26 01:59:14  hatamoto_minoru
  Changed the version number to 1.0.

  Revision 1.4  2005/05/25 08:10:00  hatamoto_minoru
  Changed the formatting of the fonts. Added 1 element to the character width information.

  Revision 1.3  2005/05/24 00:07:10  hatamoto_minoru
  Made changes so that the warning pragma works only on vcc.

  Revision 1.2  2005/05/23 06:14:49  hatamoto_minoru
  Added ISO-8859-1 to the encodings.

  Revision 1.1  2005/05/20 04:34:35  hatamoto_minoru
  Registered in NitroSystem.

  Revision 1.6  2005/03/18 09:22:50  hatamoto_minoru
  Added encoding information to FontInformation.

  Revision 1.5  2005/03/14 23:54:35  hatamoto_minoru
  tab -> sp

  Revision 1.4  2005/02/16 04:16:23  hatamoto_minoru
  Deleted the old MAPMETHOD and its related functions.

  Revision 1.3  2005/02/08 04:06:59  hatamoto_minoru
  Revised file headers.

  Revision 1.2  2005/01/31 00:29:39  hatamoto_minoru
  Changed the linefeed from u8 to s8.

  Revision 1.1  2005/01/21 01:03:09  hatamoto_minoru
  Registered to TextDraw.

  Revision 1.2  2004/12/10 10:15:02  hatamoto_minoru
  Added comments and ASSERT.

  Revision 1.1  2004/11/30 09:17:04  hatamoto_minoru
  Initial registration.

  $NoKeywords: $
 *---------------------------------------------------------------------------*/
#ifndef NNS_G2D_FONT_DATA_H_
#define NNS_G2D_FONT_DATA_H_

//#include <nitro/types.h>
#include <nnsys/g2d/fmt/g2d_Common_data.h>

#ifdef _MSC_VER // for VC
    #pragma warning( disable: 4200 )
	#pragma warning( disable: 4201 )
#endif  //_MSC_VER

#ifndef SDK_ARM9
    #include <nitro_win32.h>
#endif //!SDK_ARM9

#ifdef __cplusplus
extern "C" {
#endif



//------------------------------------------------------------------------------
// Signature definition
//------------------------------------------------------------------------------

// Binary file signature
#define NNS_G2D_BINFILE_SIG_FONTDATA          (u32)'NFTR'

// Binary block signature
#define NNS_G2D_BINBLK_SIG_FINFDATA           (u32)'FINF'
#define NNS_G2D_BINBLK_SIG_CGLPDATA           (u32)'CGLP'
#define NNS_G2D_BINBLK_SIG_TGLPDATA           (u32)'TGLP'
#define NNS_G2D_BINBLK_SIG_TCLPDATA           (u32)'TCLP'
#define NNS_G2D_BINBLK_SIG_CWDHDATA           (u32)'CWDH'
#define NNS_G2D_BINBLK_SIG_CMAPDATA           (u32)'CMAP'


#define NNS_G2D_BINFILE_EXT_FONTDATA          "NFTR"





//------------------------------------------------------------------------------
// Resource version definitions
//------------------------------------------------------------------------------

//
// Version information
// Ver         Changed
// -------------------------------------
// 1.0         Initial
// 1.1         Added rotation, vertical writing display
//
#define NNS_G2D_NFTR_MAJOR_VER              (u8)1
#define NNS_G2D_NFTR_MINOR_VER              (u8)1

#define NNS_G2D_NFTR_VER        (u16)((NNS_G2D_NFTR_MAJOR_VER << 8) | NNS_G2D_NFTR_MINOR_VER)




//------------------------------------------------------------------------------
// enum definitions
//------------------------------------------------------------------------------

// font type
typedef enum NNSG2dFontType
{
    NNS_G2D_FONTTYPE_GLYPH,     // BMP
    NNS_G2D_NUM_OF_FONTTYPE
}
NNSG2dFontType;

// character string encoding type
typedef enum NNSG2dFontEncoding
{
    NNS_G2D_FONT_ENCODING_UTF8,			// UTF-8
    NNS_G2D_FONT_ENCODING_UTF16,		// UTF-16
    NNS_G2D_FONT_ENCODING_SJIS,			// ShiftJIS
	NNS_G2D_FONT_ENCODING_CP1252,	    // CP1252
    NNS_G2D_NUM_OF_ENCODING
}
NNSG2dFontEncoding;

// character code map type
typedef enum NNSG2dFontMappingMethod
{
    NNS_G2D_MAPMETHOD_DIRECT,       // index  = character code - offset
    NNS_G2D_MAPMETHOD_TABLE,        // index  = mapInfo[character code - offset ]
    NNS_G2D_MAPMETHOD_SCAN,         // index  = search(mapInfo, character code)
    NNS_G2D_NUM_OF_MAPMETHOD
}
NNSG2dFontMappingMethod;

// The flag information related to vertical writing and rotation.
typedef enum NNSG2dFontGlyphFlag
{
    NNS_G2D_FONT_FLAG_TBRL      = (1 << 0),     // fonts for vertical writing
    NNS_G2D_FONT_FLAG_ROT_0     = (0 << 1),     // 0 degrees clockwise rotation font
    NNS_G2D_FONT_FLAG_ROT_90    = (1 << 1),     // 90 degrees clockwise rotation font
    NNS_G2D_FONT_FLAG_ROT_180   = (2 << 1),     // 180 degrees clockwise rotation font
    NNS_G2D_FONT_FLAG_ROT_270   = (3 << 1),     // 270 degrees clockwise rotation font
    NNS_G2D_FONT_FLAG_ROT_MASK  = (3 << 1)      // rotation mask
}
NNSG2dFontGlyphFlag;


//------------------------------------------------------------------------------
// structure definitions
//------------------------------------------------------------------------------
// character width information
typedef struct NNSG2dCharWidths
{
    s8 left;                            // left space width of character
    u8 glyphWidth;                      // glyph width of character
    s8 charWidth;                       // character width  = left space width  + glyph width  + right space width
}
NNSG2dCharWidths;

// character code and glyph index pair
typedef struct NNSG2dCMapScanEntry
{
    u16 ccode;                          // character code
    u16 index;                          // glyph index
}
NNSG2dCMapScanEntry;

// NNSG2dFontCodeMap.mapInfo for NNS_G2D_MAPMETHOD_SCAN
typedef struct NNSG2dCMapInfoScan
{
    u16 num;                            // number of entries elements
    NNSG2dCMapScanEntry entries[];      // mapping list to the glyph index from the character code
}
NNSG2dCMapInfoScan;





//------------------------------------------------------------------------------
// font resource
//------------------------------------------------------------------------------

/*---------------------------------------------------------------------------*
  Name:         NNSG2dFontGlyph

  Description:  Stores the glyph BMP of the font.
                All glyph BMPs have the same width, height, and data size, so they can be accessed in an array.
                
 *---------------------------------------------------------------------------*/
typedef struct NNSG2dFontGlyph
{
    u8  cellWidth;          // number of pixels in 1 glyph image line
    u8  cellHeight;         // number of glyph image lines
    u16 cellSize;           // glyph image data size per 1 glyph
    s8  baselinePos;        // (*) distance from the top edge of the glyph image to the baseline
    u8  maxCharWidth;       // (*) maximum character width
    u8  bpp;                // number of bits per 1 glyph image pixel
    u8  flags;              // NNSG2dFontGlyphFlag

    u8  glyphTable[];       // glyph image array
}
NNSG2dFontGlyph;



/*---------------------------------------------------------------------------*
  Name:         NNSG2dFontWidth

  Description:  Stores the character width information for each character.
 *---------------------------------------------------------------------------*/
typedef struct NNSG2dFontWidth
{
    u16                     indexBegin;     // glyph index corresponding to the first entry in widthTable
    u16                     indexEnd;       // glyph index corresponding to the last entry in widthTable
    struct NNSG2dFontWidth* pNext;          // Pointer to the next NNSG2dFontWidth
    NNSG2dCharWidths        widthTable[];   // width information array
}
NNSG2dFontWidth;



/*---------------------------------------------------------------------------*
  Name:         NNSG2dFontCodeMap

  Description:  Specifies the mapping to the index within the glyph image array for the corresponding glyph from the character code.
                
 *---------------------------------------------------------------------------*/
typedef struct NNSG2dFontCodeMap
{
    u16                         ccodeBegin;     // first character code in the character code boundary that manages this block
    u16                         ccodeEnd;       // last character code in the character code boundary that manages this block
    u16                         mappingMethod;  // mapping method (NNSG2dFontMappingMethod type)
    u16                         reserved;       // Reserved
    struct NNSG2dFontCodeMap*   pNext;          // pointer to the next NNSG2dFontCodeMap
    u16                         mapInfo[];      // the specific details of the character code mapping information depend on mappingMethod
}
NNSG2dFontCodeMap;



/*---------------------------------------------------------------------------*
  Name:         NNSG2dFontInformation

  Description:  Stores the information related to the overall font.
 *---------------------------------------------------------------------------*/
typedef struct NNSG2dFontInformation
{
    u8                  fontType;       // glyph data type  (NNSG2dFontType type)
    s8                  linefeed;       // (*)== leading
    u16                 alterCharIndex; // (*) glyph index of the glyph for characters not contained in the font
    NNSG2dCharWidths    defaultWidth;   // (*) character width information for glyphs that have no character width information
    u8                  encoding;       // corresponding character string encoding  (NNSG2dFontEncoding type)
    NNSG2dFontGlyph*    pGlyph;         // Pointer to a unique NNSG2dFontGlyph
    NNSG2dFontWidth*    pWidth;         // Pointer to the first NNSG2dFontWidth
    NNSG2dFontCodeMap*  pMap;           // Pointer to the first NNSG2dFontCodeMap
}
NNSG2dFontInformation;




//------------------------------------------------------------------------------
// NITRO-System binary file block
//------------------------------------------------------------------------------

typedef struct NNSG2dFontInformationBlock
{
    NNSG2dBinaryBlockHeader     blockHeader;
    NNSG2dFontInformation       blockBody;
}
NNSG2dFontInformationBlock;

typedef struct NNSG2dFontGlyphBlock
{
    NNSG2dBinaryBlockHeader     blockHeader;
    NNSG2dFontGlyph             blockBody;
}
NNSG2dFontGlyphBlock;

typedef struct NNSG2dFontWidthBlock
{
    NNSG2dBinaryBlockHeader     blockHeader;
    NNSG2dFontWidth             blockBody;
}
NNSG2dFontWidthBlock;

typedef struct NNSG2dFontCodeMapBlock
{
    NNSG2dBinaryBlockHeader     blockHeader;
    NNSG2dFontCodeMap           blockBody;
}
NNSG2dFontCodeMapBlock;

//------------------------------------------------------------------------------


#ifdef NNS_G2D_FONT_USE_OLD_RESOURCE

#define NNS_G2D_NFTR_PREV_MAJOR_VER         (u8)1
#define NNS_G2D_NFTR_PREV_MINOR_VER         (u8)0

#define NNS_G2D_NFTR_PREV_VER   (u16)((NNS_G2D_NFTR_PREV_MAJOR_VER << 8) | NNS_G2D_NFTR_PREV_MINOR_VER)

#endif  // NNS_G2D_FONT_USE_OLD_RESOURCE




#ifdef __cplusplus
} /* extern "C" */
#endif

#ifdef _MSC_VER
    #pragma warning( default: 4200 )
    #pragma warning( default: 4201 )
#endif  //_MSC_VER

#endif // NNS_G2D_FONT_DATA_H_
