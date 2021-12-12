#include "include.h"  // want NSUInteger

#include <math.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>


//
// this **is** NVGcolor. MulleCG will use NVGcolor and typedef this as CGColor.
// So this will be transparent to the API user, who can then use
// CGColorMakeRGBA in drawing calls without casts
//
#ifndef CG_COLOR_DEFINED
# define CG_COLOR_DEFINED
# ifndef NO_WARN_CG_COLOR_DEFINED
#  warning "CGColor.h defines CG_COLOR_DEFINED"
# endif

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

typedef struct NVGcolor   CGColor;

#endif


typedef void             *CGColorSpace;  // unsure yet, probably an enum later on


//
// the CGHexColor is uintptr_t sized for later use as NSUInteger
//
typedef uintptr_t        CGHexColor;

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


static inline CGHexColor   CGHexColorMakeRGBA( float r, float g, float b, float a)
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


static inline CGColor   CGColorMakeRGBA( float r, float g, float b, float a)
{
   assert( r >= 0.0 && r <= 1.0);
   assert( g >= 0.0 && g <= 1.0);
   assert( b >= 0.0 && b <= 1.0);
   assert( a >= 0.0 && a <= 1.0);

   return( (CGColor) { .r = r, .g = g, .b = b, .a = a });
}


static inline CGColor   CGColorMakeRGB( float r, float g, float b)
{
   assert( r >= 0.0 && r <= 1.0);
   assert( g >= 0.0 && g <= 1.0);
   assert( b >= 0.0 && b <= 1.0);

   return( (CGColor) { .r = r, .g = g, .b = b, .a = 1.0f });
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
   return( CGColorMakeRGBA( r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f));
}


static inline CGColor   CGColorMakeWithHexColor( CGHexColor color)
{
   return CGColorMakeWithRGBABytes(
       (color >> 24) & 0xff,
       (color >> 16) & 0xff,
       (color >> 8) & 0xff,
       (color >> 0) & 0xff);
}


CGColor   CGColorMakeGray( float gray, float alpha);


static inline CGColor   CGColorMakeGrayOpaque( float gray)
{
   assert( gray >= 0.0 && gray <= 1.0);

   return( CGColorMakeGray( gray, 1.0f));
}


// here alpha is not like nvg 0-255 but 0-1
CGColor  CGColorMakeHSLA(float h, float s, float l, float a);

// Returns color value specified by hue, saturation and lightness.
// HSL values are all in range [0..1], alpha will be set to 1.0.
static inline CGColor   CGColorMakeHSL( float h, float s, float l)
{
   assert( h >= 0.0 && h <= 1.0);
   assert( s >= 0.0 && s <= 1.0);
   assert( l >= 0.0 && l <= 1.0);

   return( CGColorMakeHSLA( h, s, l, 1.0));
}


// this is additonal code, not found in nanoVG
// hue is 0-1 (not 0-360)
CGColor   CGColorMakeHSVA( float h, float s, float v, float a);

// HSL values are all in range [0..1], alpha will be set to 1.0.
static inline CGColor
   CGColorMakeHSV( float h, float s, float l)
{
   return( CGColorMakeHSVA( h, s, l, 1.0));
}

// float values are clamped down
CGColor   CGColorMakeHSBA( float h, float s, float l, float a);


static inline CGColor   CGColorMakeHSB( float h, float s, float l)
{
   return( CGColorMakeHSBA( h, s, l, 1.0));
}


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


static inline int    CGColorGetNumberOfComponents( CGColor color)
{
   return( 4);
}


static inline void   CGColorGetComponents( CGColor color, float *components)
{
   components[ 0] = color.r;
   components[ 1] = color.g;
   components[ 2] = color.b;
   components[ 3] = color.a;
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

static inline float   CGColorGetGray( CGColor color)
{
   return( ( (0.2125f * color.r)
           + (0.7154f * color.g)
           + (0.0721f * color.b)
           ) * color.a);
}


void  CGColorGetHSLAComponents( CGColor color, float *components);

// this is the same as HSBA, third parameter is weird brightness :)
// Lossless back and forth conversion between RGBA and HSBA is not possible.
// Nanovg only works with RGBA. It's best to keep HSBA separate operate on
// it and then convert to RGBA for actual drawing.
//
void  CGColorGetHSVAComponents( CGColor color, float *components);

// HSL values are all in range [0..1], alpha will be set to 255.
static inline void
   CGColorGetHSBAComponents( CGColor color, float *components)
{
   CGColorGetHSVAComponents( color, components);
}


static inline float   CGColorGetAlpha( CGColor color)
{
   return( color.a);
}

//
// uses HSBA to dim
//
CGColor   CGColorMakeDimmedColor( CGColor color, float value);

static inline CGColor   CGColorMakeBrightenedColor( CGColor color, float value)
{
   return( CGColorMakeDimmedColor( color, -value));
}


static inline int   CGAlphaIsTransparent( float a)
{
   return( a < 0.5 / 32767.0);  // assume rounding up and 16 bit color depth
}


static inline int   CGAlphaIsOpaque( float a)
{
   return( a >= 1.0 - 0.5 / 32767.0);  // assume rounding up and 16 bit color depth
}


static inline int   CGColorIsTransparent( CGColor color)
{
   return( CGAlphaIsTransparent( color.a));  // assume rounding up and 16 bit color depth
}


static inline int   CGColorIsOpaque( CGColor color)
{
   return( CGAlphaIsOpaque( color.a));
}

static inline CGColor   CGColorByAddingAlpha( CGColor color, float alpha)
{
   color.a += alpha;
   return( color);
}

static inline CGColor   CGColorBySubtractingAlpha( CGColor color, float alpha)
{
   color.a -= alpha;
   return( color);
}


static inline CGColor   CGColorByMultiplyingAlpha( CGColor color, float alpha)
{
   color.a *= alpha;
   return( color);
}





static inline int   CGColorEqualToColor( CGColor color, CGColor other)
{
   // CGColor is not really a ref..
   return( ! memcmp( &color, &other, sizeof( CGColor)));
}


CGColor   CGColorMakeWithUTF8String( char *s);
