#ifndef CG_COLOR_H__
#define CG_COLOR_H__

//
// hopefully get nanovg header here for struct NVGcolor
//
#ifdef __has_include
# if __has_include( "include.h")
#  include "include.h"
# endif
#endif

#include <mulle-c11/mulle-c11.h>  // if include not there
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>


#ifdef MULLE__COLOR_BUILD
# define MULLE__COLOR_EXTERN_GLOBAL    MULLE_C_GLOBAL
#else
# if defined( MULLE_THREAD_INCLUDE_DYNAMIC) || (defined( MULLE_INCLUDE_DYNAMIC) && ! defined( MULLE_THREAD_INCLUDE_STATIC))
#  define MULLE__COLOR_EXTERN_GLOBAL   MULLE_C_EXTERN_GLOBAL
# else
#  define MULLE__COLOR_EXTERN_GLOBAL   extern
# endif
#endif


#ifndef CG_COLOR_DEFINED
# ifndef NANOVG_H
//
// this **is** NVGcolor. MulleCG will use NVGcolor and typedef this as CGColor.
// So this will be transparent to the API user, who can then use
// CGColorMakeWithRGBA in drawing calls without casts
//
#  ifndef NO_WARN_CG_COLOR_DEFINED
#   warning "CGColor.h defines struct NVGcolor"
#  endif

// this has to be named exactly like NVGcolor, otherwise the ivar checker
// of the runtime will notice signature differences, if compiled with or
// without MulleCG ..
struct NVGcolor
{
   union
   {
      float   rgba[4];
      struct
      {
         float  r,g,b,a;
      };
   };
};
# endif

typedef struct NVGcolor   CGColor;
# define CG_COLOR_DEFINED
#endif


// TODO:
// One big question: Is CGColor RGBA or sRGBA ? We are reusing the color from
//                   nanovg. The conversion routines for HSV and HSL will
//                   implicitly assume something, but what ?
//                   "sRGB ist der aktuelle internationale Standard"
//                   OKLab assumes sRGBA
//
// https://bottosson.github.io/posts/colorwrong/
//

typedef void        *CGColorSpace;  // unsure yet, probably an enum later on


//
// the CGHexColor is uintptr_t sized for later use as NSUInteger
//
typedef uintptr_t   CGHexColor;

//
//// superflous make-pretend cast helper
//static inline CGHexColor   CGUnsignedIntegerAsHexColor( NSUInteger color)
//{
//   return( (CGHexColor) color);
//}
//
//// superflous make-pretend cast helper
//static inline NSUInteger   CGHexColorAsUnsignedInteger( CGHexColor color)
//{
//   return( (NSUInteger) color);
//}

//
// TODO: clarify that Make builds non-scalars, so this should be just
// CGHexColor() or ?
//
static inline CGHexColor   CGHexColorMake( float r, float g, float b, float a)
{
   assert( r >= 0.0 && r <= 1.0);
   assert( g >= 0.0 && g <= 1.0);
   assert( b >= 0.0 && b <= 1.0);
   assert( a >= 0.0 && a <= 1.0);

   return( ((uint32_t) (0xFF * r) << 24) |
           ((uint32_t) (0xFF * g) << 16) |
           ((uint32_t) (0xFF * b) << 8) |
           ((uint32_t) (0xFF * a)));
}


static inline CGHexColor   CGHexColorMakeWithRGBA( float r, float g, float b, float a)
{
   assert( r >= 0.0 && r <= 1.0);
   assert( g >= 0.0 && g <= 1.0);
   assert( b >= 0.0 && b <= 1.0);
   assert( a >= 0.0 && a <= 1.0);

   return( ((uint32_t) (0xFF * r) << 24) |
           ((uint32_t) (0xFF * g) << 16) |
           ((uint32_t) (0xFF * b) << 8) |
           ((uint32_t) (0xFF * a)));
}


static inline CGHexColor   CGHexColorMakeWithColor( CGColor color)
{
   return( CGHexColorMakeWithRGBA( color.r, color.g, color.b, color.a));
}


static inline CGHexColor   CGHexColorMakeWithRGBAComponents( float rgba[ 4])
{
   return( CGHexColorMakeWithRGBA( rgba[ 0], rgba[ 1], rgba[ 2], rgba[ 3]));
}


static inline CGColor   CGColorMake( float r, float g, float b, float a)
{
   assert( r >= 0.0 && r <= 1.0);
   assert( g >= 0.0 && g <= 1.0);
   assert( b >= 0.0 && b <= 1.0);
   assert( a >= 0.0 && a <= 1.0);

   return( (CGColor) { .r = r, .g = g, .b = b, .a = a });
}


static inline CGColor   CGColorMakeWithRGBA( float r, float g, float b, float a)
{
   assert( r >= 0.0 && r <= 1.0);
   assert( g >= 0.0 && g <= 1.0);
   assert( b >= 0.0 && b <= 1.0);
   assert( a >= 0.0 && a <= 1.0);

   return( (CGColor) { .r = r, .g = g, .b = b, .a = a });
}



static inline CGColor   CGColorMakeWithRGB( float r, float g, float b)
{
   assert( r >= 0.0 && r <= 1.0);
   assert( g >= 0.0 && g <= 1.0);
   assert( b >= 0.0 && b <= 1.0);

   return( (CGColor) { .r = r, .g = g, .b = b, .a = 1.0f });
}


static inline CGColor   CGColorMakeWithRGBAComponents( float rgba[ 4])
{
   assert( rgba[ 0] >= 0.0 && rgba[ 0] <= 1.0f);
   assert( rgba[ 1] >= 0.0 && rgba[ 1] <= 1.0f);
   assert( rgba[ 2] >= 0.0 && rgba[ 2] <= 1.0f);
   assert( rgba[ 3] >= 0.0 && rgba[ 3] <= 1.0f);

   return( (CGColor) { 
                       .r = rgba[ 0], 
                       .g = rgba[ 1], 
                       .b = rgba[ 2], 
                       .a = rgba[ 3] 
                     });   
}


static inline CGColor   CGColorMakeWithRGBComponents( float rgb[ 3])
{
   assert( rgb[ 0] >= 0.0 && rgb[ 0] <= 1.0f);
   assert( rgb[ 1] >= 0.0 && rgb[ 1] <= 1.0f);
   assert( rgb[ 2] >= 0.0 && rgb[ 2] <= 1.0f);

   return( (CGColor) { 
                       .r = rgb[ 0], 
                       .g = rgb[ 1], 
                       .b = rgb[ 2], 
                       .a = 1.0f 
                     });   
}


// NVGColor is a float[ 4] in reality
//// MEMO: called "With" because we are not creating an unsigndInteger
//static inline CGColor   CGColorMakeWithHexColor( NSUInteger color)
//{
// return nvgRGBA(
//    (color >> 24) & 0xff,
//    (color >> 16) & 0xff,
//    (color >> 8) & 0xff,
//    (color >> 0) & 0xff);
//}

static inline CGColor   CGColorMakeWithRGBABytes( unsigned char r,
                                                  unsigned char g,
                                                  unsigned char b,
                                                  unsigned char a)
{
   return( (CGColor) {
                       .r = (float) r / 255.0f,
                       .g = (float) g / 255.0f, 
                       .b = (float) b / 255.0f, 
                       .a = (float) a / 255.0f
                     });
}


static inline CGColor   CGColorMakeWithRGBBytes( unsigned char r,
                                                 unsigned char g,
                                                 unsigned char b)
{
   return( (CGColor) {
                       .r = (float) r / 255.0f,
                       .g = (float) g / 255.0f, 
                       .b = (float) b / 255.0f, 
                       .a = 1.0f
                     });
}


static inline CGColor   CGColorMakeWithRGBByteComponents( unsigned char rgb[ 3])
{
   return( (CGColor) { 
                       .r = (float) rgb[ 0] / 255.0f, 
                       .g = (float) rgb[ 1] / 255.0f, 
                       .b = (float) rgb[ 2] / 255.0f, 
                       .a = 1.0f 
                     });
}


static inline CGColor   CGColorMakeWithRGBAByteComponents( unsigned char rgba[ 4])
{
   return( (CGColor) { 
                       .r = (float) rgba[ 0] / 255.0f, 
                       .g = (float) rgba[ 1] / 255.0f, 
                       .b = (float) rgba[ 2] / 255.0f, 
                       .a = (float) rgba[ 3] / 255.0f 
                     });
}


static inline CGColor   CGColorMakeWithHexColor( CGHexColor color)
{
   return CGColorMakeWithRGBABytes(
       (color >> 24) & 0xff,
       (color >> 16) & 0xff,
       (color >> 8) & 0xff,
       (color >> 0) & 0xff);
}


// here alpha is not like nvg 0-255 but 0-1
MULLE__COLOR_EXTERN_GLOBAL
CGColor  CGColorMakeWithHSLA(float h, float s, float l, float a);

static inline CGColor   CGColorMakeWithHSLAComponents( float hsla[ 4])
{
   return( CGColorMakeWithHSLA( hsla[ 0], hsla[ 1], hsla[ 2], hsla[ 3]));
}

// Returns color value specified by hue, saturation and lightness.
// HSL values are all in range [0..1], alpha will be set to 1.0.
// 1.0 and 0.0 are the same hue though !
static inline CGColor   CGColorMakeWithHSL( float h, float s, float l)
{
   return( CGColorMakeWithHSLA( h, s, l, 1.0));
}


static inline CGColor   CGColorMakeWithHSLComponents( float hsl[ 3])
{
   return( CGColorMakeWithHSL( hsl[ 0], hsl[ 1], hsl[ 2]));
}


// this is additonal code, not found in nanoVG
// hue is 0-1 (not 0-360)
// 1.0 and 0.0 are the same hue though !
MULLE__COLOR_EXTERN_GLOBAL
CGColor   CGColorMakeWithHSVA( float h, float s, float v, float a);

static inline CGColor   CGColorMakeWithHSVAComponents( float hsva[ 4])
{
   return( CGColorMakeWithHSVA( hsva[ 0], hsva[ 1], hsva[ 2], hsva[ 3]));
}


// HSL values are all in range [0..1], alpha will be set to 1.0.
// 1.0 and 0.0 are the same hue though !
static inline CGColor   CGColorMakeWithHSV( float h, float s, float v)
{
   return( CGColorMakeWithHSVA( h, s, v, 1.0));
}


static inline CGColor   CGColorMakeWithHSVComponents( float hsv[ 3])
{
   return( CGColorMakeWithHSV( hsv[ 0], hsv[ 1], hsv[ 2]));
}


// float values are clamped down in HSBA (!) (but not in HSVA)
// 1.0 and 0.0 are the same hue though !
MULLE__COLOR_EXTERN_GLOBAL
CGColor   CGColorMakeWithHSBA( float h, float s, float b, float a);


static inline CGColor   CGColorMakeWithHSBAComponents( float hsba[ 4])
{
   return( CGColorMakeWithHSBA( hsba[ 0], hsba[ 1], hsba[ 2], hsba[ 3]));
}


static inline CGColor   CGColorMakeWithHSB( float h, float s, float b)
{
   return( CGColorMakeWithHSBA( h, s, b, 1.0));
}

static inline CGColor   CGColorMakeWithHSBComponents( float hsb[ 3])
{
   return( CGColorMakeWithHSB( hsb[ 0], hsb[ 1], hsb[ 2]));
}


// TODO: this is experimental, not sure if 100% correct
MULLE__COLOR_EXTERN_GLOBAL
CGColor   CGColorMakeWithOKLabComponents( float oklab[ 4]);

static inline CGColor   CGColorMakeWithOKLab( float l, float m, float s, float a)
{
   return( CGColorMakeWithOKLabComponents( (float [ 4]) { l, m, s, a}));
}

MULLE__COLOR_EXTERN_GLOBAL
void  CGColorGetOKLabComponents( CGColor color, float lmsa[ 4]);


static inline CGColor   CGColorMakeRandom( CGHexColor color, CGHexColor mask)
{
   color &= ~mask;
   color |= ((CGHexColor) rand()) & mask;
   return( CGColorMakeWithHexColor( color));
}


static inline CGColor   CGColorMakeRandomOpaque( void)
{
   return( CGColorMakeRandom( 0xFF, 0xFFFFFF00));
}


static inline CGColor   CGColorMakeRandomHueOpaque( void)
{
   return( CGColorMakeWithHSV( rand() / (double) RAND_MAX, 1.0, 1.0));
}


static inline CGColor   CGColorMakeRandomHueOpaqueMinMax( float min, float max)
{
   return( CGColorMakeWithHSV( min + ((max - min) * (rand() / (double) RAND_MAX)), 
                               1.0, 
                               1.0));
}


static inline int    CGColorGetNumberOfComponents( CGColor color)
{
   return( 4);
}


static inline void   CGColorGetRGBAComponents( CGColor color, float rgba[ 4])
{
   rgba[ 0] = color.r;
   rgba[ 1] = color.g;
   rgba[ 2] = color.b;
   rgba[ 3] = color.a;
}


//static inline NSUInteger   CGColorGetUnsignedInteger( CGColor color)
//{
//   return( ((uint32_t) (color.r * 0xFF) << 24)
//         | ((uint32_t) (color.g * 0xFF) << 16)
//         | ((uint32_t) (color.b * 0xFF) << 8)
//         | ((uint32_t) (color.a * 0xFF)) );
//}
//

static inline CGHexColor   CGColorGetHexColor( CGColor color)
{
   return( ((CGHexColor) (color.r * 0xFF) << 24)
         | ((CGHexColor) (color.g * 0xFF) << 16)
         | ((CGHexColor) (color.b * 0xFF) << 8)
         | ((CGHexColor) (color.a * 0xFF))
         );
}


static inline CGColor   CGColorMakeWithGray( float gray)
{
   return( CGColorMakeWithRGBA( gray, gray, gray, 1.0));
}

static inline CGColor   CGColorMakeWithGrayByte( unsigned char gray)
{
   return( CGColorMakeWithRGBABytes( gray, gray, gray, 255));
}


static inline CGColor   CGColorMakeWithGrayAlpha( float gray, float alpha)
{
   return( CGColorMakeWithRGBA( gray, gray, gray, alpha));
}

static inline CGColor   CGColorMakeWithGrayAlphaBytes( unsigned char gray, unsigned char alpha)
{
   return( CGColorMakeWithRGBABytes( gray, gray, gray, alpha));
}



static inline float   CGColorGetGray( CGColor color)
{
   return( ( (0.2125f * color.r)
           + (0.7154f * color.g)
           + (0.0721f * color.b)
           ) * color.a);
}

// this is 'Y' of YUV scaled to 0..1
// 
//static inline float   CGColorGetGray( CGColor color)
//{
//   float   y;
//
//   y   = (0.257f * color.r) + (0.504f * color.g) + (0.098f * color.b);
//   y  *= (1.0f / (0.257f + 0.504f + 0.098f)); // scale to 1.0
//   return( y * color.a);                           
//}


MULLE__COLOR_EXTERN_GLOBAL
void  CGColorGetHSLAComponents( CGColor color, float hsla[ 4]);

// this is the same as HSBA, third parameter is weird brightness :)
// Lossless back and forth conversion between RGBA and HSBA is not possible.
// Nanovg only works with RGBA. It's best to keep HSBA separate operate on
// it and then convert to RGBA for actual drawing.
//
MULLE__COLOR_EXTERN_GLOBAL
void  CGColorGetHSVAComponents( CGColor color, float hsva[ 4]);

// HSL values are all in range [0..1], alpha will be set to 1.0
static inline void
   CGColorGetHSBAComponents( CGColor color, float hsba[ 4])
{
   CGColorGetHSVAComponents( color, hsba);
}



static inline float   CGColorGetAlpha( CGColor color)
{
   return( color.a);
}

//
// uses HSBA to dim
//
CGColor   CGColorDim( CGColor color, float value);


static inline CGColor   CGColorLighten( CGColor color, float value)
{
   return( CGColorDim( color, -value));
}


static inline CGColor   CGColorInvertRGB( CGColor color)
{
   return( CGColorMakeWithRGBA( 1.0 - color.r, 
                                1.0 - color.g, 
                                1.0 - color.b, 
                                color.a));
}


static inline CGColor   CGColorInvertRGBA( CGColor color)
{
   return( CGColorMakeWithRGBA( 1.0 - color.r, 
                                1.0 - color.g, 
                                1.0 - color.b, 
                                1.0 - color.a));
}


//
// TODO: explain why this is / 65536 and not / 32676
//  I think I stole this code with / 32767, but it makes no sense to me now
//
static inline int   CGAlphaIsTransparentWithBitDepth( float a, unsigned int depth)
{
   return( a < 0.5 / (1LL << depth));  // (((1LL << depth) / 2) - 1));
}

static inline int   CGAlphaIsOpaqueWithBitDepth( float a, unsigned int depth)
{
   return( a >= 1.0 - 0.5 / (1LL << depth)); //  (((1LL << depth) / 2) - 1));
}


static inline int   CGAlphaIsTransparent( float a)
{
   return( CGAlphaIsTransparentWithBitDepth( a, 16));
}


static inline int   CGAlphaIsOpaque( float a)
{
   return( CGAlphaIsOpaqueWithBitDepth( a, 16));  // assume rounding up and 16 bit color depth
}


static inline int   CGColorIsTransparent( CGColor color)
{
   return( CGAlphaIsTransparent( color.a));
}


static inline int   CGColorIsOpaque( CGColor color)
{
   return( CGAlphaIsOpaque( color.a));
}


static inline CGColor   CGColorBySettingAlpha( CGColor color, float alpha)
{
   color.a = alpha;
   return( color);
}


static inline CGColor   CGColorAddAlpha( CGColor color, float alpha)
{
   color.a += alpha;
   return( color);
}


static inline CGColor   CGColorSubtractAlpha( CGColor color, float alpha)
{
   color.a -= alpha;
   return( color);
}


static inline CGColor   CGColorMultiplyAlpha( CGColor color, float alpha)
{
   color.a *= alpha;
   return( color);
}


// same logic as  CGAlphaIsTransparentWithBitDepth
static inline int   CGSaturationIsDesaturated( float a)
{
   return( CGAlphaIsTransparentWithBitDepth( a, 16));
}



static inline int   CGColorEqualToColor( CGColor color, CGColor other)
{
   // CGColor is not really a ref..
   return( ! memcmp( &color, &other, sizeof( CGColor)));
}


//
// Somewhat useful of sorting colors in a somewhat pleasing visual manner
// Don't expect much...
//
int   CGColorCompare( CGColor color, CGColor otherColor);

MULLE__COLOR_EXTERN_GLOBAL
CGColor   CGColorMakeWithUTF8String( char *s);

MULLE__COLOR_EXTERN_GLOBAL
unsigned int   CGColorGetCommonNames( unsigned int n, char **s);

MULLE__COLOR_EXTERN_GLOBAL
unsigned int   CGColorGetCommonColors( unsigned int n, CGColor *s);

// will likely return NULL, except if rgb of color matches exactly 
// a color of the list below
MULLE__COLOR_EXTERN_GLOBAL
char   *CGColorGetCommonName( CGColor color);

//
// fuchsia/magenta and aqua/cyan have the same values, there rest are 
// unique
//
static inline CGColor   CGColorMakeAliceBlue( void)            { return( CGColorMakeWithHexColor( 0xf0f8ffff)); }
static inline CGColor   CGColorMakeAntiqueWhite( void)         { return( CGColorMakeWithHexColor( 0xfaebd7ff)); }
static inline CGColor   CGColorMakeAqua( void)                 { return( CGColorMakeWithHexColor( 0x00ffffff)); }
static inline CGColor   CGColorMakeAquamarine( void)           { return( CGColorMakeWithHexColor( 0x7fffd4ff)); }
static inline CGColor   CGColorMakeAzure( void)                { return( CGColorMakeWithHexColor( 0xf0ffffff)); }
static inline CGColor   CGColorMakeBeige( void)                { return( CGColorMakeWithHexColor( 0xf5f5dcff)); }
static inline CGColor   CGColorMakeBisque( void)               { return( CGColorMakeWithHexColor( 0xffe4c4ff)); }
static inline CGColor   CGColorMakeBlack( void)                { return( CGColorMakeWithHexColor( 0x000000ff)); }
static inline CGColor   CGColorMakeBlanchedAlmond( void)       { return( CGColorMakeWithHexColor( 0xffebcdff)); }
static inline CGColor   CGColorMakeBlue( void)                 { return( CGColorMakeWithHexColor( 0x0000ffff)); }
static inline CGColor   CGColorMakeBlueViolet( void)           { return( CGColorMakeWithHexColor( 0x8a2be2ff)); }
static inline CGColor   CGColorMakeBrown( void)                { return( CGColorMakeWithHexColor( 0xa52a2aff)); }
static inline CGColor   CGColorMakeBurlyWood( void)            { return( CGColorMakeWithHexColor( 0xdeb887ff)); }
static inline CGColor   CGColorMakeCadetBlue( void)            { return( CGColorMakeWithHexColor( 0x5f9ea0ff)); }
static inline CGColor   CGColorMakeChartreuse( void)           { return( CGColorMakeWithHexColor( 0x7fff00ff)); }
static inline CGColor   CGColorMakeChocolate( void)            { return( CGColorMakeWithHexColor( 0xd2691eff)); }
static inline CGColor   CGColorMakeCoral( void)                { return( CGColorMakeWithHexColor( 0xff7f50ff)); }
static inline CGColor   CGColorMakeCornflowerBlue( void)       { return( CGColorMakeWithHexColor( 0x6495edff)); }
static inline CGColor   CGColorMakeCornsilk( void)             { return( CGColorMakeWithHexColor( 0xfff8dcff)); }
static inline CGColor   CGColorMakeCrimson( void)              { return( CGColorMakeWithHexColor( 0xdc143cff)); }
static inline CGColor   CGColorMakeCyan( void)                 { return( CGColorMakeWithHexColor( 0x00ffffff)); }
static inline CGColor   CGColorMakeDarkBlue( void)             { return( CGColorMakeWithHexColor( 0x00008bff)); }
static inline CGColor   CGColorMakeDarkCyan( void)             { return( CGColorMakeWithHexColor( 0x008b8bff)); }
static inline CGColor   CGColorMakeDarkGoldenrod( void)        { return( CGColorMakeWithHexColor( 0xb8860bff)); }
static inline CGColor   CGColorMakeDarkGray( void)             { return( CGColorMakeWithHexColor( 0xa9a9a9ff)); }
static inline CGColor   CGColorMakeDarkGreen( void)            { return( CGColorMakeWithHexColor( 0x006400ff)); }
static inline CGColor   CGColorMakeDarkKhaki( void)            { return( CGColorMakeWithHexColor( 0xbdb76bff)); }
static inline CGColor   CGColorMakeDarkMagenta( void)          { return( CGColorMakeWithHexColor( 0x8b008bff)); }
static inline CGColor   CGColorMakeDarkOliveGreen( void)       { return( CGColorMakeWithHexColor( 0x556b2fff)); }
static inline CGColor   CGColorMakeDarkOrange( void)           { return( CGColorMakeWithHexColor( 0xff8c00ff)); }
static inline CGColor   CGColorMakeDarkOrchid( void)           { return( CGColorMakeWithHexColor( 0x9932ccff)); }
static inline CGColor   CGColorMakeDarkRed( void)              { return( CGColorMakeWithHexColor( 0x8b0000ff)); }
static inline CGColor   CGColorMakeDarkSalmon( void)           { return( CGColorMakeWithHexColor( 0xe9967aff)); }
static inline CGColor   CGColorMakeDarkSeaGreen( void)         { return( CGColorMakeWithHexColor( 0x8fbc8fff)); }
static inline CGColor   CGColorMakeDarkSlateBlue( void)        { return( CGColorMakeWithHexColor( 0x483d8bff)); }
static inline CGColor   CGColorMakeDarkSlateGray( void)        { return( CGColorMakeWithHexColor( 0x2f4f4fff)); }
static inline CGColor   CGColorMakeDarkTurquoise( void)        { return( CGColorMakeWithHexColor( 0x00ced1ff)); }
static inline CGColor   CGColorMakeDarkViolet( void)           { return( CGColorMakeWithHexColor( 0x9400d3ff)); }
static inline CGColor   CGColorMakeDeepPink( void)             { return( CGColorMakeWithHexColor( 0xff1493ff)); }
static inline CGColor   CGColorMakeDeepSkyBlue( void)          { return( CGColorMakeWithHexColor( 0x00bfffff)); }
static inline CGColor   CGColorMakeDimGray( void)              { return( CGColorMakeWithHexColor( 0x696969ff)); }
static inline CGColor   CGColorMakeDodgerBlue( void)           { return( CGColorMakeWithHexColor( 0x1e90ffff)); }
static inline CGColor   CGColorMakeFirebrick( void)            { return( CGColorMakeWithHexColor( 0xb22222ff)); }
static inline CGColor   CGColorMakeFloralWhite( void)          { return( CGColorMakeWithHexColor( 0xfffaf0ff)); }
static inline CGColor   CGColorMakeForestGreen( void)          { return( CGColorMakeWithHexColor( 0x228b22ff)); }
static inline CGColor   CGColorMakeFuchsia( void)              { return( CGColorMakeWithHexColor( 0xff00ffff)); }
static inline CGColor   CGColorMakeGainsboro( void)            { return( CGColorMakeWithHexColor( 0xdcdcdcff)); }
static inline CGColor   CGColorMakeGhostWhite( void)           { return( CGColorMakeWithHexColor( 0xf8f8ffff)); }
static inline CGColor   CGColorMakeGold( void)                 { return( CGColorMakeWithHexColor( 0xffd700ff)); }
static inline CGColor   CGColorMakeGoldenrod( void)            { return( CGColorMakeWithHexColor( 0xdaa520ff)); }
static inline CGColor   CGColorMakeGray( void)                 { return( CGColorMakeWithHexColor( 0x808080ff)); }
static inline CGColor   CGColorMakeGreen( void)                { return( CGColorMakeWithHexColor( 0x008000ff)); }
static inline CGColor   CGColorMakeGreenYellow( void)          { return( CGColorMakeWithHexColor( 0xadff2fff)); }
static inline CGColor   CGColorMakeHoneydew( void)             { return( CGColorMakeWithHexColor( 0xf0fff0ff)); }
static inline CGColor   CGColorMakeHotPink( void)              { return( CGColorMakeWithHexColor( 0xff69b4ff)); }
static inline CGColor   CGColorMakeIndianRed( void)            { return( CGColorMakeWithHexColor( 0xcd5c5cff)); }
static inline CGColor   CGColorMakeIndigo( void)               { return( CGColorMakeWithHexColor( 0x4b0082ff)); }
static inline CGColor   CGColorMakeIvory( void)                { return( CGColorMakeWithHexColor( 0xfffff0ff)); }
static inline CGColor   CGColorMakeKhaki( void)                { return( CGColorMakeWithHexColor( 0xf0e68cff)); }
static inline CGColor   CGColorMakeLavender( void)             { return( CGColorMakeWithHexColor( 0xe6e6faff)); }
static inline CGColor   CGColorMakeLavenderBlush( void)        { return( CGColorMakeWithHexColor( 0xfff0f5ff)); }
static inline CGColor   CGColorMakeLawnGreen( void)            { return( CGColorMakeWithHexColor( 0x7cfc00ff)); }
static inline CGColor   CGColorMakeLemonChiffon( void)         { return( CGColorMakeWithHexColor( 0xfffacdff)); }
static inline CGColor   CGColorMakeLightBlue( void)            { return( CGColorMakeWithHexColor( 0xadd8e6ff)); }
static inline CGColor   CGColorMakeLightCoral( void)           { return( CGColorMakeWithHexColor( 0xf08080ff)); }
static inline CGColor   CGColorMakeLightCyan( void)            { return( CGColorMakeWithHexColor( 0xe0ffffff)); }
static inline CGColor   CGColorMakeLightGoldenrodYellow( void) { return( CGColorMakeWithHexColor( 0xfafad2ff)); }
static inline CGColor   CGColorMakeLightGray( void)            { return( CGColorMakeWithHexColor( 0xd3d3d3ff)); }
static inline CGColor   CGColorMakeLightGreen( void)           { return( CGColorMakeWithHexColor( 0x90ee90ff)); }
static inline CGColor   CGColorMakeLightPink( void)            { return( CGColorMakeWithHexColor( 0xffb6c1ff)); }
static inline CGColor   CGColorMakeLightSalmon( void)          { return( CGColorMakeWithHexColor( 0xffa07aff)); }
static inline CGColor   CGColorMakeLightSeaGreen( void)        { return( CGColorMakeWithHexColor( 0x20b2aaff)); }
static inline CGColor   CGColorMakeLightSkyBlue( void)         { return( CGColorMakeWithHexColor( 0x87cefaff)); }
static inline CGColor   CGColorMakeLightSlateGray( void)       { return( CGColorMakeWithHexColor( 0x778899ff)); }
static inline CGColor   CGColorMakeLightSteelBlue( void)       { return( CGColorMakeWithHexColor( 0xb0c4deff)); }
static inline CGColor   CGColorMakeLightYellow( void)          { return( CGColorMakeWithHexColor( 0xffffe0ff)); }
static inline CGColor   CGColorMakeLime( void)                 { return( CGColorMakeWithHexColor( 0x00ff00ff)); }
static inline CGColor   CGColorMakeLimeGreen( void)            { return( CGColorMakeWithHexColor( 0x32cd32ff)); }
static inline CGColor   CGColorMakeLinen( void)                { return( CGColorMakeWithHexColor( 0xfaf0e6ff)); }
static inline CGColor   CGColorMakeMagenta( void)              { return( CGColorMakeWithHexColor( 0xff00ffff)); }
static inline CGColor   CGColorMakeMaroon( void)               { return( CGColorMakeWithHexColor( 0x800000ff)); }
static inline CGColor   CGColorMakeMediumAquamarine( void)     { return( CGColorMakeWithHexColor( 0x66cdaaff)); }
static inline CGColor   CGColorMakeMediumBlue( void)           { return( CGColorMakeWithHexColor( 0x0000cdff)); }
static inline CGColor   CGColorMakeMediumOrchid( void)         { return( CGColorMakeWithHexColor( 0xba55d3ff)); }
static inline CGColor   CGColorMakeMediumPurple( void)         { return( CGColorMakeWithHexColor( 0x9370d8ff)); }
static inline CGColor   CGColorMakeMediumSeaGreen( void)       { return( CGColorMakeWithHexColor( 0x3cb371ff)); }
static inline CGColor   CGColorMakeMediumSlateBlue( void)      { return( CGColorMakeWithHexColor( 0x7b68eeff)); }
static inline CGColor   CGColorMakeMediumSpringGreen( void)    { return( CGColorMakeWithHexColor( 0x00fa9aff)); }
static inline CGColor   CGColorMakeMediumTurquoise( void)      { return( CGColorMakeWithHexColor( 0x48d1ccff)); }
static inline CGColor   CGColorMakeMediumVioletred( void)      { return( CGColorMakeWithHexColor( 0xc71585ff)); }
static inline CGColor   CGColorMakeMidnightBlue( void)         { return( CGColorMakeWithHexColor( 0x191970ff)); }
static inline CGColor   CGColorMakeMintCream( void)            { return( CGColorMakeWithHexColor( 0xf5fffaff)); }
static inline CGColor   CGColorMakeMistyRose( void)            { return( CGColorMakeWithHexColor( 0xffe4e1ff)); }
static inline CGColor   CGColorMakeMoccasin( void)             { return( CGColorMakeWithHexColor( 0xffe4b5ff)); }
static inline CGColor   CGColorMakeNavajoWhite( void)          { return( CGColorMakeWithHexColor( 0xffdeadff)); }
static inline CGColor   CGColorMakeNavy( void)                 { return( CGColorMakeWithHexColor( 0x000080ff)); }
static inline CGColor   CGColorMakeOldLace( void)              { return( CGColorMakeWithHexColor( 0xfdf5e6ff)); }
static inline CGColor   CGColorMakeOlive( void)                { return( CGColorMakeWithHexColor( 0x808000ff)); }
static inline CGColor   CGColorMakeOliveDrab( void)            { return( CGColorMakeWithHexColor( 0x6b8e23ff)); }
static inline CGColor   CGColorMakeOrange( void)               { return( CGColorMakeWithHexColor( 0xffa500ff)); }
static inline CGColor   CGColorMakeOrangeRed( void)            { return( CGColorMakeWithHexColor( 0xff4500ff)); }
static inline CGColor   CGColorMakeOrchid( void)               { return( CGColorMakeWithHexColor( 0xda70d6ff)); }
static inline CGColor   CGColorMakePaleGoldenrod( void)        { return( CGColorMakeWithHexColor( 0xeee8aaff)); }
static inline CGColor   CGColorMakePaleGreen( void)            { return( CGColorMakeWithHexColor( 0x98fb98ff)); }
static inline CGColor   CGColorMakePaleTurquoise( void)        { return( CGColorMakeWithHexColor( 0xafeeeeff)); }
static inline CGColor   CGColorMakePaleVioletRed( void)        { return( CGColorMakeWithHexColor( 0xd87093ff)); }
static inline CGColor   CGColorMakePapayaWhip( void)           { return( CGColorMakeWithHexColor( 0xffefd5ff)); }
static inline CGColor   CGColorMakePeachPuff( void)            { return( CGColorMakeWithHexColor( 0xffdab9ff)); }
static inline CGColor   CGColorMakePeru( void)                 { return( CGColorMakeWithHexColor( 0xcd853fff)); }
static inline CGColor   CGColorMakePink( void)                 { return( CGColorMakeWithHexColor( 0xffc0cbff)); }
static inline CGColor   CGColorMakePlum( void)                 { return( CGColorMakeWithHexColor( 0xdda0ddff)); }
static inline CGColor   CGColorMakePowderBlue( void)           { return( CGColorMakeWithHexColor( 0xb0e0e6ff)); }
static inline CGColor   CGColorMakePurple( void)               { return( CGColorMakeWithHexColor( 0x800080ff)); }
static inline CGColor   CGColorMakeRebeccaPurple( void)        { return( CGColorMakeWithHexColor( 0x663399ff)); }
static inline CGColor   CGColorMakeRed( void)                  { return( CGColorMakeWithHexColor( 0xff0000ff)); }
static inline CGColor   CGColorMakeRosyBrown( void)            { return( CGColorMakeWithHexColor( 0xbc8f8fff)); }
static inline CGColor   CGColorMakeRoyalBlue( void)            { return( CGColorMakeWithHexColor( 0x4169e1ff)); }
static inline CGColor   CGColorMakeSaddleBrown( void)          { return( CGColorMakeWithHexColor( 0x8b4513ff)); }
static inline CGColor   CGColorMakeSalmon( void)               { return( CGColorMakeWithHexColor( 0xfa8072ff)); }
static inline CGColor   CGColorMakeSandyBrown( void)           { return( CGColorMakeWithHexColor( 0xf4a460ff)); }
static inline CGColor   CGColorMakeSeaGreen( void)             { return( CGColorMakeWithHexColor( 0x2e8b57ff)); }
static inline CGColor   CGColorMakeSeashell( void)             { return( CGColorMakeWithHexColor( 0xfff5eeff)); }
static inline CGColor   CGColorMakeSienna( void)               { return( CGColorMakeWithHexColor( 0xa0522dff)); }
static inline CGColor   CGColorMakeSilver( void)               { return( CGColorMakeWithHexColor( 0xc0c0c0ff)); }
static inline CGColor   CGColorMakeSkyBlue( void)              { return( CGColorMakeWithHexColor( 0x87ceebff)); }
static inline CGColor   CGColorMakeSlateBlue( void)            { return( CGColorMakeWithHexColor( 0x6a5acdff)); }
static inline CGColor   CGColorMakeSlateGray( void)            { return( CGColorMakeWithHexColor( 0x708090ff)); }
static inline CGColor   CGColorMakeSnow( void)                 { return( CGColorMakeWithHexColor( 0xfffafaff)); }
static inline CGColor   CGColorMakeSpringGreen( void)          { return( CGColorMakeWithHexColor( 0x00ff7fff)); }
static inline CGColor   CGColorMakeSteelBlue( void)            { return( CGColorMakeWithHexColor( 0x4682b4ff)); }
static inline CGColor   CGColorMakeTan( void)                  { return( CGColorMakeWithHexColor( 0xd2b48cff)); }
static inline CGColor   CGColorMakeTeal( void)                 { return( CGColorMakeWithHexColor( 0x008080ff)); }
static inline CGColor   CGColorMakeThistle( void)              { return( CGColorMakeWithHexColor( 0xd8bfd8ff)); }
static inline CGColor   CGColorMakeTomato( void)               { return( CGColorMakeWithHexColor( 0xff6347ff)); }
static inline CGColor   CGColorMakeTurquoise( void)            { return( CGColorMakeWithHexColor( 0x40e0d0ff)); }
static inline CGColor   CGColorMakeViolet( void)               { return( CGColorMakeWithHexColor( 0xee82eeff)); }
static inline CGColor   CGColorMakeWheat( void)                { return( CGColorMakeWithHexColor( 0xf5deb3ff)); }
static inline CGColor   CGColorMakeWhite( void)                { return( CGColorMakeWithHexColor( 0xffffffff)); }
static inline CGColor   CGColorMakeWhiteSmoke( void)           { return( CGColorMakeWithHexColor( 0xf5f5f5ff)); }
static inline CGColor   CGColorMakeYellow( void)               { return( CGColorMakeWithHexColor( 0xffff00ff)); }
static inline CGColor   CGColorMakeYellowGreen( void)          { return( CGColorMakeWithHexColor( 0x9acd32ff)); }

static inline CGColor   CGColorMakeTransparent( void)          { return( CGColorMakeWithHexColor( 0x00000000)); }
static inline CGColor   CGColorMakeClear( void)                { return( CGColorMakeWithHexColor( 0x00000000)); }

static inline CGColor   CGColorMakePersianBlue( void)          { return( CGColorMakeWithHexColor( 0x005ca9ff)); }

static inline CGColor   CGColorMakeAlizarinCrimson( void)      { return( CGColorMakeWithHexColor( 0x4e1500ff)); }
static inline CGColor   CGColorMakeBrightRed( void)            { return( CGColorMakeWithHexColor( 0xdb0000ff)); }
static inline CGColor   CGColorMakeCadmiumYellow( void)        { return( CGColorMakeWithHexColor( 0xffec00ff)); }
static inline CGColor   CGColorMakeDarkSienna( void)           { return( CGColorMakeWithHexColor( 0x5f2e1fff)); }
static inline CGColor   CGColorMakeIndianYellow( void)         { return( CGColorMakeWithHexColor( 0xffb800ff)); }
static inline CGColor   CGColorMakeMidnightBlack( void)        { return( CGColorMakeWithHexColor( 0x000000ff)); }
static inline CGColor   CGColorMakePhthaloBlue( void)          { return( CGColorMakeWithHexColor( 0x0c0040ff)); }
static inline CGColor   CGColorMakePhthaloGreen( void)         { return( CGColorMakeWithHexColor( 0x102e3cff)); }
static inline CGColor   CGColorMakePrussianBlue( void)         { return( CGColorMakeWithHexColor( 0x021e44ff)); }
static inline CGColor   CGColorMakeSapGreen( void)             { return( CGColorMakeWithHexColor( 0x0a3410ff)); }
static inline CGColor   CGColorMakeTitaniumWhite( void)        { return( CGColorMakeWithHexColor( 0xffffffff)); }
static inline CGColor   CGColorMakeVanDykeBrown( void)         { return( CGColorMakeWithHexColor( 0x221b15ff)); }
static inline CGColor   CGColorMakeYellowOchre( void)          { return( CGColorMakeWithHexColor( 0xc79b00ff)); }



// TODO: Crayon ColorNamesm?
// 
// Carnation Pink 	#FFAACC 
// Cerulean 	      #1DACD6 
// Dandelion 	      #FED85D
// Scarlet        	#FC2847 
// YellowOrange 	   #FFAE42 
// Sizzling Red 	Red Salsa 	Tart Orange 	Orange Soda
// #FF3855 	#FD3A4A 	#FB4D46 	#FA5B3D
// Bright Yellow 	Yellow Sunshine 	Slimy Green 	Green Lizard
// #FFAA1D 	#FFF700 	#299617 	#A7F432
// Denim Blue 	Blue Jeans 	Plump Purple 	Purple Plum
// #2243B6 	#5DADEC 	#5946B2 	#9C51B6
// Sweet Brown 	Brown Sugar 	Eerie Black 	Black Shadows
// #A83731 	#AF6E4D 	#1B1B1B 	#BFAFB2 
// Mango Tango 	#E77200 
// Robin's Egg Blue 	#00CCCC 
// Violet Red 	#F7468A
// Tickle Me Pink 	#FC80A5  
// Red Orange 	#FF681F 
// Chestnut 	#B94E48 
// Tan 	#D99A6C 
// Antique Gray 	#9F9F9F
// Apple Orchard 	#BF3F3F
// Berry Parfait 	#A43482
// Black Pearl 	#3A3A3A
// Bubble Gum 	#DF9ACA
// Butternut Squash 	#E74F00
// Caribbean Sea 	#67CD95
// Cloudy Sky 	#548CD0
// Hot Cocoa 	#8F482F
// Iridescent Indigo 	#3C32CD
// Lavender Silk 	#6B4D82
// Leafy Canopy 	#94DDCB
// Liquid Gold 	#FFD966
// Mango Purée 	#FF6137
// Moonlit Pond 	#4F2CD0
// Ocean Foam 	#62C9D3
// Orange Peel 	#FF8021
// Pesto 	#5F7B4A
// Pink Luster 	#FFB2E7
// Red Satin 	#9F3434
// Sea Glass 	#C4EA7F
// Shooting Star 	#FFFF65
// Snow Drift 	#F3F3F3
// Sunset Shimmer 	#F79015 

// static initializers can't deal with inline calls yet (need constexpr) for that
// so define some helpfule macros
#define CGColorDataWithHexColor( hex)          \
{                                              \
   (((uint32_t) (hex) >> 24) & 0xFF) / 255.0f, \
   (((uint32_t) (hex) >> 16) & 0xFF) / 255.0f, \
   (((uint32_t) (hex) >> 8)  & 0xFF) / 255.0f, \
   (((uint32_t) (hex) >> 0)  & 0xFF) / 255.0f  \
}

#define CGColorDataWithRGBA( red, green, blue, alpha)       \
   (CGColor) { .r = red, .g = green, .b = blue, .a = alpha }

#define CGColorDataWithRGBAComponents( rgba)   \
   (CGColor) { .r = (rgba)[ 0],                \
               .g = (rgba)[ 1],                \
               .b = (rgba)[ 2],                \
               .a = (rgba)[ 3]                 \
             }


#define CGColorDataAliceBlue            CGColorDataWithHexColor( 0xf0f8ffff)
#define CGColorDataAntiqueWhite         CGColorDataWithHexColor( 0xfaebd7ff)
#define CGColorDataAqua                 CGColorDataWithHexColor( 0x00ffffff)
#define CGColorDataAquamarine           CGColorDataWithHexColor( 0x7fffd4ff)
#define CGColorDataAzure                CGColorDataWithHexColor( 0xf0ffffff)
#define CGColorDataBeige                CGColorDataWithHexColor( 0xf5f5dcff)
#define CGColorDataBisque               CGColorDataWithHexColor( 0xffe4c4ff)
#define CGColorDataBlack                CGColorDataWithHexColor( 0x000000ff)
#define CGColorDataBlanchedAlmond       CGColorDataWithHexColor( 0xffebcdff)
#define CGColorDataBlue                 CGColorDataWithHexColor( 0x0000ffff)
#define CGColorDataBlueViolet           CGColorDataWithHexColor( 0x8a2be2ff)
#define CGColorDataBrown                CGColorDataWithHexColor( 0xa52a2aff)
#define CGColorDataBurlyWood            CGColorDataWithHexColor( 0xdeb887ff)
#define CGColorDataCadetBlue            CGColorDataWithHexColor( 0x5f9ea0ff)
#define CGColorDataChartreuse           CGColorDataWithHexColor( 0x7fff00ff)
#define CGColorDataChocolate            CGColorDataWithHexColor( 0xd2691eff)
#define CGColorDataCoral                CGColorDataWithHexColor( 0xff7f50ff)
#define CGColorDataCornflowerBlue       CGColorDataWithHexColor( 0x6495edff)
#define CGColorDataCornsilk             CGColorDataWithHexColor( 0xfff8dcff)
#define CGColorDataCrimson              CGColorDataWithHexColor( 0xdc143cff)
#define CGColorDataCyan                 CGColorDataWithHexColor( 0x00ffffff)
#define CGColorDataDarkBlue             CGColorDataWithHexColor( 0x00008bff)
#define CGColorDataDarkCyan             CGColorDataWithHexColor( 0x008b8bff)
#define CGColorDataDarkGoldenrod        CGColorDataWithHexColor( 0xb8860bff)
#define CGColorDataDarkGray             CGColorDataWithHexColor( 0xa9a9a9ff)
#define CGColorDataDarkGreen            CGColorDataWithHexColor( 0x006400ff)
#define CGColorDataDarkKhaki            CGColorDataWithHexColor( 0xbdb76bff)
#define CGColorDataDarkMagenta          CGColorDataWithHexColor( 0x8b008bff)
#define CGColorDataDarkOliveGreen       CGColorDataWithHexColor( 0x556b2fff)
#define CGColorDataDarkOrange           CGColorDataWithHexColor( 0xff8c00ff)
#define CGColorDataDarkOrchid           CGColorDataWithHexColor( 0x9932ccff)
#define CGColorDataDarkRed              CGColorDataWithHexColor( 0x8b0000ff)
#define CGColorDataDarkSalmon           CGColorDataWithHexColor( 0xe9967aff)
#define CGColorDataDarkSeaGreen         CGColorDataWithHexColor( 0x8fbc8fff)
#define CGColorDataDarkSlateBlue        CGColorDataWithHexColor( 0x483d8bff)
#define CGColorDataDarkSlateGray        CGColorDataWithHexColor( 0x2f4f4fff)
#define CGColorDataDarkTurquoise        CGColorDataWithHexColor( 0x00ced1ff)
#define CGColorDataDarkViolet           CGColorDataWithHexColor( 0x9400d3ff)
#define CGColorDataDeepPink             CGColorDataWithHexColor( 0xff1493ff)
#define CGColorDataDeepSkyBlue          CGColorDataWithHexColor( 0x00bfffff)
#define CGColorDataDimGray              CGColorDataWithHexColor( 0x696969ff)
#define CGColorDataDodgerBlue           CGColorDataWithHexColor( 0x1e90ffff)
#define CGColorDataFirebrick            CGColorDataWithHexColor( 0xb22222ff)
#define CGColorDataFloralWhite          CGColorDataWithHexColor( 0xfffaf0ff)
#define CGColorDataForestGreen          CGColorDataWithHexColor( 0x228b22ff)
#define CGColorDataFuchsia              CGColorDataWithHexColor( 0xff00ffff)
#define CGColorDataGainsboro            CGColorDataWithHexColor( 0xdcdcdcff)
#define CGColorDataGhostWhite           CGColorDataWithHexColor( 0xf8f8ffff)
#define CGColorDataGold                 CGColorDataWithHexColor( 0xffd700ff)
#define CGColorDataGoldenrod            CGColorDataWithHexColor( 0xdaa520ff)
#define CGColorDataGray                 CGColorDataWithHexColor( 0x808080ff)
#define CGColorDataGreen                CGColorDataWithHexColor( 0x008000ff)
#define CGColorDataGreenYellow          CGColorDataWithHexColor( 0xadff2fff)
#define CGColorDataHoneydew             CGColorDataWithHexColor( 0xf0fff0ff)
#define CGColorDataHotPink              CGColorDataWithHexColor( 0xff69b4ff)
#define CGColorDataIndianRed            CGColorDataWithHexColor( 0xcd5c5cff)
#define CGColorDataIndigo               CGColorDataWithHexColor( 0x4b0082ff)
#define CGColorDataIvory                CGColorDataWithHexColor( 0xfffff0ff)
#define CGColorDataKhaki                CGColorDataWithHexColor( 0xf0e68cff)
#define CGColorDataLavender             CGColorDataWithHexColor( 0xe6e6faff)
#define CGColorDataLavenderBlush        CGColorDataWithHexColor( 0xfff0f5ff)
#define CGColorDataLawnGreen            CGColorDataWithHexColor( 0x7cfc00ff)
#define CGColorDataLemonChiffon         CGColorDataWithHexColor( 0xfffacdff)
#define CGColorDataLightBlue            CGColorDataWithHexColor( 0xadd8e6ff)
#define CGColorDataLightCoral           CGColorDataWithHexColor( 0xf08080ff)
#define CGColorDataLightCyan            CGColorDataWithHexColor( 0xe0ffffff)
#define CGColorDataLightGoldenrodYellow CGColorDataWithHexColor( 0xfafad2ff)
#define CGColorDataLightGray            CGColorDataWithHexColor( 0xd3d3d3ff)
#define CGColorDataLightGreen           CGColorDataWithHexColor( 0x90ee90ff)
#define CGColorDataLightPink            CGColorDataWithHexColor( 0xffb6c1ff)
#define CGColorDataLightSalmon          CGColorDataWithHexColor( 0xffa07aff)
#define CGColorDataLightSeaGreen        CGColorDataWithHexColor( 0x20b2aaff)
#define CGColorDataLightSkyBlue         CGColorDataWithHexColor( 0x87cefaff)
#define CGColorDataLightSlateGray       CGColorDataWithHexColor( 0x778899ff)
#define CGColorDataLightSteelBlue       CGColorDataWithHexColor( 0xb0c4deff)
#define CGColorDataLightYellow          CGColorDataWithHexColor( 0xffffe0ff)
#define CGColorDataLime                 CGColorDataWithHexColor( 0x00ff00ff)
#define CGColorDataLimeGreen            CGColorDataWithHexColor( 0x32cd32ff)
#define CGColorDataLinen                CGColorDataWithHexColor( 0xfaf0e6ff)
#define CGColorDataMagenta              CGColorDataWithHexColor( 0xff00ffff)
#define CGColorDataMaroon               CGColorDataWithHexColor( 0x800000ff)
#define CGColorDataMediumAquamarine     CGColorDataWithHexColor( 0x66cdaaff)
#define CGColorDataMediumBlue           CGColorDataWithHexColor( 0x0000cdff)
#define CGColorDataMediumOrchid         CGColorDataWithHexColor( 0xba55d3ff)
#define CGColorDataMediumPurple         CGColorDataWithHexColor( 0x9370d8ff)
#define CGColorDataMediumSeaGreen       CGColorDataWithHexColor( 0x3cb371ff)
#define CGColorDataMediumSlateBlue      CGColorDataWithHexColor( 0x7b68eeff)
#define CGColorDataMediumSpringGreen    CGColorDataWithHexColor( 0x00fa9aff)
#define CGColorDataMediumTurquoise      CGColorDataWithHexColor( 0x48d1ccff)
#define CGColorDataMediumVioletred      CGColorDataWithHexColor( 0xc71585ff)
#define CGColorDataMidnightBlue         CGColorDataWithHexColor( 0x191970ff)
#define CGColorDataMintCream            CGColorDataWithHexColor( 0xf5fffaff)
#define CGColorDataMistyRose            CGColorDataWithHexColor( 0xffe4e1ff)
#define CGColorDataMoccasin             CGColorDataWithHexColor( 0xffe4b5ff)
#define CGColorDataNavajoWhite          CGColorDataWithHexColor( 0xffdeadff)
#define CGColorDataNavy                 CGColorDataWithHexColor( 0x000080ff)
#define CGColorDataOldLace              CGColorDataWithHexColor( 0xfdf5e6ff)
#define CGColorDataOlive                CGColorDataWithHexColor( 0x808000ff)
#define CGColorDataOliveDrab            CGColorDataWithHexColor( 0x6b8e23ff)
#define CGColorDataOrange               CGColorDataWithHexColor( 0xffa500ff)
#define CGColorDataOrangeRed            CGColorDataWithHexColor( 0xff4500ff)
#define CGColorDataOrchid               CGColorDataWithHexColor( 0xda70d6ff)
#define CGColorDataPaleGoldenrod        CGColorDataWithHexColor( 0xeee8aaff)
#define CGColorDataPaleGreen            CGColorDataWithHexColor( 0x98fb98ff)
#define CGColorDataPaleTurquoise        CGColorDataWithHexColor( 0xafeeeeff)
#define CGColorDataPaleVioletRed        CGColorDataWithHexColor( 0xd87093ff)
#define CGColorDataPapayaWhip           CGColorDataWithHexColor( 0xffefd5ff)
#define CGColorDataPeachPuff            CGColorDataWithHexColor( 0xffdab9ff)
#define CGColorDataPeru                 CGColorDataWithHexColor( 0xcd853fff)
#define CGColorDataPink                 CGColorDataWithHexColor( 0xffc0cbff)
#define CGColorDataPlum                 CGColorDataWithHexColor( 0xdda0ddff)
#define CGColorDataPowderBlue           CGColorDataWithHexColor( 0xb0e0e6ff)
#define CGColorDataPurple               CGColorDataWithHexColor( 0x800080ff)
#define CGColorDataRebeccaPurple        CGColorDataWithHexColor( 0x663399ff)
#define CGColorDataRed                  CGColorDataWithHexColor( 0xff0000ff)
#define CGColorDataRosyBrown            CGColorDataWithHexColor( 0xbc8f8fff)
#define CGColorDataRoyalBlue            CGColorDataWithHexColor( 0x4169e1ff)
#define CGColorDataSaddleBrown          CGColorDataWithHexColor( 0x8b4513ff)
#define CGColorDataSalmon               CGColorDataWithHexColor( 0xfa8072ff)
#define CGColorDataSandyBrown           CGColorDataWithHexColor( 0xf4a460ff)
#define CGColorDataSeaGreen             CGColorDataWithHexColor( 0x2e8b57ff)
#define CGColorDataSeashell             CGColorDataWithHexColor( 0xfff5eeff)
#define CGColorDataSienna               CGColorDataWithHexColor( 0xa0522dff)
#define CGColorDataSilver               CGColorDataWithHexColor( 0xc0c0c0ff)
#define CGColorDataSkyBlue              CGColorDataWithHexColor( 0x87ceebff)
#define CGColorDataSlateBlue            CGColorDataWithHexColor( 0x6a5acdff)
#define CGColorDataSlateGray            CGColorDataWithHexColor( 0x708090ff)
#define CGColorDataSnow                 CGColorDataWithHexColor( 0xfffafaff)
#define CGColorDataSpringGreen          CGColorDataWithHexColor( 0x00ff7fff)
#define CGColorDataSteelBlue            CGColorDataWithHexColor( 0x4682b4ff)
#define CGColorDataTan                  CGColorDataWithHexColor( 0xd2b48cff)
#define CGColorDataTeal                 CGColorDataWithHexColor( 0x008080ff)
#define CGColorDataThistle              CGColorDataWithHexColor( 0xd8bfd8ff)
#define CGColorDataTomato               CGColorDataWithHexColor( 0xff6347ff)
#define CGColorDataTurquoise            CGColorDataWithHexColor( 0x40e0d0ff)
#define CGColorDataViolet               CGColorDataWithHexColor( 0xee82eeff)
#define CGColorDataWheat                CGColorDataWithHexColor( 0xf5deb3ff)
#define CGColorDataWhite                CGColorDataWithHexColor( 0xffffffff)
#define CGColorDataWhiteSmoke           CGColorDataWithHexColor( 0xf5f5f5ff)
#define CGColorDataYellow               CGColorDataWithHexColor( 0xffff00ff)
#define CGColorDataYellowGreen          CGColorDataWithHexColor( 0x9acd32ff)

#define CGColorDataTransparent          CGColorDataWithHexColor( 0x00000000)
#define CGColorDataClear                CGColorDataWithHexColor( 0x00000000)

#define CGColorDataPersianBlue          CGColorDataWithHexColor( 0x005ca9ff)

#define CGColorDataAlizarinCrimson      CGColorDataWithHexColor( 0x4e1500ff)
#define CGColorDataBrightRed            CGColorDataWithHexColor( 0xdb0000ff)
#define CGColorDataCadmiumYellow        CGColorDataWithHexColor( 0xffec00ff)
#define CGColorDataDarkSienna           CGColorDataWithHexColor( 0x5f2e1fff)
#define CGColorDataIndianYellow         CGColorDataWithHexColor( 0xffb800ff)
#define CGColorDataMidnightBlack        CGColorDataWithHexColor( 0x000000ff)
#define CGColorDataPhthaloBlue          CGColorDataWithHexColor( 0x0c0040ff)
#define CGColorDataPhthaloGreen         CGColorDataWithHexColor( 0x102e3cff)
#define CGColorDataPrussianBlue         CGColorDataWithHexColor( 0x021e44ff)
#define CGColorDataSapGreen             CGColorDataWithHexColor( 0x0a3410ff)
#define CGColorDataTitaniumWhite        CGColorDataWithHexColor( 0xffffffff)
#define CGColorDataVanDykeBrown         CGColorDataWithHexColor( 0x221b15ff)
#define CGColorDataYellowOchre          CGColorDataWithHexColor( 0xc79b00ff)

#endif
