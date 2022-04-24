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


CGColor   CGColorMakeMonochrome( float gray, float alpha);


static inline CGColor   CGColorMakeMonochromeOpaque( float gray)
{
   assert( gray >= 0.0 && gray <= 1.0);

   return( CGColorMakeMonochrome( gray, 1.0f));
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


static inline CGColor   CGColorByInvertingRGB( CGColor color)
{
   return( CGColorMakeRGBA( 1.0 - color.r, 1.0 - color.g, 1.0 - color.b, color.a));
}


static inline CGColor   CGColorByInvertingRGBA( CGColor color)
{
   return( CGColorMakeRGBA( 1.0 - color.r, 1.0 - color.g, 1.0 - color.b, 1.0 - color.a));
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
static inline CGColor   CGColorMakeLightGrey( void)            { return( CGColorMakeWithHexColor( 0xd3d3d3ff)); }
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
static inline CGColor   CGColorMakeYellowGreen( void)          { return( CGColorMakeWithHexColor( 0x9acd32FF)); }

