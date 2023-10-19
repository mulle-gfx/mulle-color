#ifndef cg_color_h__
#define cg_color_h__

#include <stdint.h>

//
// hopefully get nanovg header here for struct NVGcolor from MulleCG
//
#ifdef __has_include
# if __has_include( "include.h")
#  include "include.h"
# endif
#endif

#include <mulle-c11/mulle-c11.h>  // if include not there
#include <math.h>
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

//
// the CGHexColor is uintptr_t sized for later use as NSUInteger
//
typedef uintptr_t   CGHexColor;


typedef void        *CGColorSpace;  // unsure yet, probably an enum later on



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


// HSV values are all in range [0..1], alpha will be set to 1.0.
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
//         | ((uint32_t) (color.a * 0xFF)));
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
// uses HSLA to dim. So you can achieve black and white, but its gonna
// be lossy.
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


/*
   There is no specific standard value at which white on gray looks
   more legible than black on gray.
*/

static inline CGColor   CGColorSuggestTextColor( CGColor color)
{
   return( CGColorGetGray( color) >= 0.5
           ? CGColorMake( 0.0f, 0.0f, 0.0f, 1.0f)
           : CGColorMake( 1.0f, 1.0f, 1.0f, 1.0f));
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


#endif
