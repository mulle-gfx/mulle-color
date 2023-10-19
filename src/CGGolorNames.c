#define MULLE_CG_INCLUDE_BARE

#define _GNU_SOURCE

#include "CGColor.h"
#include "CGColorConstants.h"
#include "CGColorNames.h"

#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include <assert.h>


//
// don't extend this table with "alice blue" or "alice-blue"
// the search ignores spaces and hyphens
// don't put in non-standard names, like alizarin crimson, this should
// remain compatible with graphviz, html, css, etc
//
// all colors will have alpha set to 0xFF
// unknown is all zero
//
const struct CGHexColorNamePair
   _CGHexColorCommonNameTable[ CGHexColorCommonNameTableSize] =
{
   { "aliceblue",            CGHexColorAliceBlue },
   { "antiquewhite",         CGHexColorAntiqueWhite },
   { "aqua",                 CGHexColorAqua },
   { "aquamarine",           CGHexColorAquamarine },
   { "azure",                CGHexColorAzure },
   { "beige",                CGHexColorBeige },
   { "bisque",               CGHexColorBisque },
   { "black",                CGHexColorBlack },
   { "blanchedalmond",       CGHexColorBlanchedAlmond },
   { "blue",                 CGHexColorBlue },
   { "blueviolet",           CGHexColorBlueViolet },
   { "brown",                CGHexColorBrown },
   { "burlywood",            CGHexColorBurlyWood },
   { "cadetblue",            CGHexColorCadetBlue },
   { "chartreuse",           CGHexColorChartreuse },
   { "chocolate",            CGHexColorChocolate },
   { "coral",                CGHexColorCoral },
   { "cornflowerblue",       CGHexColorCornflowerBlue },
   { "cornsilk",             CGHexColorCornsilk },
   { "crimson",              CGHexColorCrimson },
   { "cyan",                 CGHexColorCyan },
   { "darkblue",             CGHexColorDarkBlue },
   { "darkcyan",             CGHexColorDarkCyan },
   { "darkgoldenrod",        CGHexColorDarkGoldenrod },
   { "darkgray",             CGHexColorDarkGray },
   { "darkgreen",            CGHexColorDarkGreen },
   { "darkkhaki",            CGHexColorDarkKhaki },
   { "darkmagenta",          CGHexColorDarkMagenta },
   { "darkolivegreen",       CGHexColorDarkOliveGreen },
   { "darkorange",           CGHexColorDarkOrange },
   { "darkorchid",           CGHexColorDarkOrchid },
   { "darkred",              CGHexColorDarkRed },
   { "darksalmon",           CGHexColorDarkSalmon },
   { "darkseagreen",         CGHexColorDarkSeaGreen },
   { "darkslateblue",        CGHexColorDarkSlateBlue },
   { "darkslategray",        CGHexColorDarkSlateGray },
   { "darkturquoise",        CGHexColorDarkTurquoise },
   { "darkviolet",           CGHexColorDarkViolet },
   { "deeppink",             CGHexColorDeepPink },
   { "deepskyblue",          CGHexColorDeepSkyBlue },
   { "dimgray",              CGHexColorDimGray },
   { "dodgerblue",           CGHexColorDodgerBlue },
   { "firebrick",            CGHexColorFirebrick },
   { "floralwhite",          CGHexColorFloralWhite },
   { "forestgreen",          CGHexColorForestGreen },
   { "fuchsia",              CGHexColorFuchsia },
   { "gainsboro",            CGHexColorGainsboro },
   { "ghostwhite",           CGHexColorGhostWhite },
   { "gold",                 CGHexColorGold },
   { "goldenrod",            CGHexColorGoldenrod },
   { "gray",                 CGHexColorGray },
   { "green",                CGHexColorGreen },
   { "greenyellow",          CGHexColorGreenYellow },
   { "honeydew",             CGHexColorHoneydew },
   { "hotpink",              CGHexColorHotPink },
   { "indianred",            CGHexColorIndianRed },
   { "indianyellow",         CGHexColorIndianYellow },
   { "indigo",               CGHexColorIndigo },
   { "ivory",                CGHexColorIvory },
   { "khaki",                CGHexColorKhaki },
   { "lavender",             CGHexColorLavender },
   { "lavenderblush",        CGHexColorLavenderBlush },
   { "lawngreen",            CGHexColorLawnGreen },
   { "lemonchiffon",         CGHexColorLemonChiffon },
   { "lightblue",            CGHexColorLightBlue },
   { "lightcoral",           CGHexColorLightCoral },
   { "lightcyan",            CGHexColorLightCyan },
   { "lightgoldenrodyellow", CGHexColorLightGoldenrodYellow },
   { "lightgreen",           CGHexColorLightGreen },
   { "lightgray",            CGHexColorLightGray },
   { "lightgrey",            CGHexColorLightGrey },
   { "lightpink",            CGHexColorLightPink },
   { "lightsalmon",          CGHexColorLightSalmon },
   { "lightseagreen",        CGHexColorLightSeaGreen },
   { "lightskyblue",         CGHexColorLightSkyBlue },
   { "lightslategray",       CGHexColorLightSlateGray },
   { "lightsteelblue",       CGHexColorLightSteelBlue },
   { "lightyellow",          CGHexColorLightYellow },
   { "lime",                 CGHexColorLime },
   { "limegreen",            CGHexColorLimeGreen },
   { "linen",                CGHexColorLinen },
   { "magenta",              CGHexColorMagenta },
   { "maroon",               CGHexColorMaroon },
   { "mediumaquamarine",     CGHexColorMediumAquamarine },
   { "mediumblue",           CGHexColorMediumBlue },
   { "mediumorchid",         CGHexColorMediumOrchid },
   { "mediumpurple",         CGHexColorMediumPurple },
   { "mediumseagreen",       CGHexColorMediumSeaGreen },
   { "mediumslateblue",      CGHexColorMediumSlateBlue },
   { "mediumspringgreen",    CGHexColorMediumSpringGreen },
   { "mediumturquoise",      CGHexColorMediumTurquoise },
   { "mediumvioletred",      CGHexColorMediumVioletRed },
   { "midnightblue",         CGHexColorMidnightBlue },
   { "midnightblack",        CGHexColorMidnightBlack },
   { "mintcream",            CGHexColorMintCream },
   { "mistyrose",            CGHexColorMistyRose },
   { "moccasin",             CGHexColorMoccasin },
   { "navajowhite",          CGHexColorNavajoWhite },
   { "navy",                 CGHexColorNavy },
   { "oldlace",              CGHexColorOldLace },
   { "olive",                CGHexColorOlive },
   { "olivedrab",            CGHexColorOliveDrab },
   { "orange",               CGHexColorOrange },
   { "orangered",            CGHexColorOrangeRed },
   { "orchid",               CGHexColorOrchid },
   { "palegoldenrod",        CGHexColorPaleGoldenrod },
   { "palegreen",            CGHexColorPaleGreen },
   { "paleturquoise",        CGHexColorPaleTurquoise },
   { "palevioletred",        CGHexColorPaleVioletRed },
   { "papaya",               CGHexColorPapaya },
   { "papayawhip",           CGHexColorPapayaWhip },
   { "peachpuff",            CGHexColorPeachPuff },
   { "peru",                 CGHexColorPeru },
   { "pink",                 CGHexColorPink },
   { "plum",                 CGHexColorPlum },
   { "powderblue",           CGHexColorPowderBlue },
   { "purple",               CGHexColorPurple },
   { "rebeccapurple",        CGHexColorRebeccaPurple },
   { "red",                  CGHexColorRed },
   { "rosybrown",            CGHexColorRosyBrown },
   { "royalblue",            CGHexColorRoyalBlue },
   { "saddlebrown",          CGHexColorSaddleBrown },
   { "salmon",               CGHexColorSalmon },
   { "sandybrown",           CGHexColorSandyBrown },
   { "seagreen",             CGHexColorSeaGreen },
   { "seashell",             CGHexColorSeashell },
   { "sienna",               CGHexColorSienna },
   { "silver",               CGHexColorSilver },
   { "skyblue",              CGHexColorSkyBlue },
   { "slateblue",            CGHexColorSlateBlue },
   { "slategray",            CGHexColorSlateGray },
   { "snow",                 CGHexColorSnow },
   { "springgreen",          CGHexColorSpringGreen },
   { "steelblue",            CGHexColorSteelBlue },
   { "tan",                  CGHexColorTan },
   { "teal",                 CGHexColorTeal },
   { "thistle",              CGHexColorThistle },
   { "tomato",               CGHexColorTomato },
   { "turquoise",            CGHexColorTurquoise },
   { "violet",               CGHexColorViolet },
   { "wheat",                CGHexColorWheat },
   { "white",                CGHexColorWhite },
   { "whitesmoke",           CGHexColorWhiteSmoke },
   { "yellow",               CGHexColorYellow },
   { "yellowgreen",          CGHexColorYellowGreen }
};



CGHexColor  CGHexColorMakeWithCommonName( char *name)
{
   char   buf[ 32];
   char   *dst;
   char   *src;
   int    c;

   if( ! name)
      return( CGHexColorNotFound);

   if( strlen( name) >= sizeof( buf)) // strlen( "lightgoldenrodyellow") == 21
      return( CGHexColorNotFound);

   dst = buf;
   src = name;
   do
   {
      c = tolower( *src++);
      if( c == ' '  || c == '-')
         continue;
      *dst++ = c;
   }
   while( c);

   return( CGHexColorNamePairSearchHexColorForName( CGHexColorCommonNameTable,
                                                    CGHexColorCommonNameTableSize,
                                                    buf));
}


static inline   int  dehex( char c)
{
   if( c >= 'A' && c <= 'Z')
      return( c - 'A' + 10);
   if( c >= 'a' && c <= 'z')
      return( c - 'a' + 10);
   if( c >= '0' && c <= '9')
      return( c - '0');
   return( 0);
}



// This is from mulle-geometry, should be in mulle-math, but we don't have it yet
#ifndef CA_2xPI
#define CA_2xPI   ((float) (3.141592653589793238462643383279502884L * 2.0))
#endif


//
// https://developer.mozilla.org/en-US/docs/Web/CSS/color_value
//
// returns non-normalized floats
// rgb are 0-255, alpha is normalized 0-1 (NOT MY IDEA!!)
// in rgba pass the "max" values (i.e. 255,255,255,1 for RGBA
// and 360,100,100,1 for HSLA)
static inline int  decode_hsla_array( char *s, float hsla[ 4], unsigned int n)
{
   char     *end;
   float    max[ 4];
   int      i;
   int      c;

   assert( n >= 3 && n <= 4);
   i        = 0;

   max[ 0] = 360.0;
   max[ 1] = 100.0;
   max[ 2] = 100.0;
   max[ 3] = 1.0;

   hsla[ 0] = 0.0;
   hsla[ 1] = 0.0;
   hsla[ 2] = 0.0;
   hsla[ 3] = 1.0;

   assert( *s == '(' );
   while( (c = *++s))   // use even more (((((())))))!!!
   {
      if( (c >= '0' && c <= '9') || c == '.')
      {
         hsla[ i] = strtod( s, &end);
         switch( *end)
         {
         case '%' :
            hsla[ i] = hsla[ i] / 100.0 * max[ i];
            end      = end + 1;
            break;

         case 't' :
            if( i || strncmp( end, "turn", 4))
               return( -1);
            // only for h
            hsla[ i] = fmod( hsla[ i], 1) * max[ i];  // turn must be 0-1 for now
            end      = end + 4;
            break;

         case 'd' :
            if( i || strncmp( end, "deg", 3))  // default
               return( -1);
            // only for h
            end = end + 3;
            break;

         case 'g' :
            if( i || strncmp( end, "grad", 4))
               return( -1);
            // only for h
            hsla[ i]  = (hsla[ i] / 400.0) * max[ i];
            end       = end + 4;
            break;

         case 'r' :
            if( i || strncmp( end, "rad", 3))
               return( -1);
            // only for h
            hsla[ i] = (hsla[ i] / CA_2xPI) * max[ i];
            end      = end + 3;
            break;
         }

         if( i == 0)
         {
            hsla[ i] = fmod( hsla[ i], max[ i]);
            if( hsla[ i] < 0.0)
               hsla[ i] = max[ i] - hsla[ i];
         }
         else
         {
            if( hsla[ i] < 0.0)
               hsla[ i] = 0.0;
            if( hsla[ i] > max[ i])
               hsla[ i] = max[ i];
         }

         if( ++i == n)
            return( 0);

         s = end - 1;
         continue;
      }

      if( c == ' ')
         continue;
      if( c == ',')
         continue;
      if( c == ')')
         return( 0);
      if( c == '/')
         continue;
      return( -1);
   }
   return( -1);
}


//
// returns non-normalized floats
// rgb are 0-255, alpha is normalized 0-1 (NOT MY IDEA!!)
// https://developer.mozilla.org/en-US/docs/Web/CSS/color_value
// in hsla pass the "max" values (i.e. 255,255,255,1 for RGBA
// and 360,100,100,1 for HSLA)
static inline int  decode_rgba_array( char *s, float rgba[ 4], unsigned int n)
{
   char     *end;
   float    max[ 4];
   int      i;
   int      c;

   assert( n >= 3 && n <= 4);
   i        = 0;

   max[ 0] = 255.0;
   max[ 1] = 255.0;
   max[ 2] = 255.0;
   max[ 3] = 1.0;

   rgba[ 0] = 0.0;
   rgba[ 1] = 0.0;
   rgba[ 2] = 0.0;
   rgba[ 3] = 1.0;

   assert( *s == '(' );
   while( (c = *++s))
   {
      if( (c >= '0' && c <= '9') || c == '.')
      {
         rgba[ i] = strtod( s, &end);
         switch( *end)
         {
         case '%' :
            rgba[ i] = rgba[ i] / 100.0 * max[ i];
            break;
         }

         if( rgba[ i] < 0.0)
            rgba[ i] = 0.0;
         if( rgba[ i] > max[ i])
            rgba[ i] = max[ i];

         if( ++i == n)
            return( 0);

         s = end - 1;
         continue;
      }

      if( c == ' ')
         continue;
      if( c == ',')
         continue;
      if( c == ')')
         return( 0);
      if( c == '/')
         continue;
      return( -1);
   }
   return( -1);
}


CGColor   CGColorMakeWithUTF8String( char *string)
{
   size_t          len;
   unsigned int    rgba[ 4];
   float           rgbaf[ 4];
   float           hslaf[ 4];
   unsigned char   *s;
   uint32_t        color;
   int             i;

   if( ! string)
      return( CGColorMakeWithHexColor( CGHexColorNotFound));

   len = strlen( string);

   if( *string == '#')
   {
      rgba[ 3] = 255;

      s = (unsigned char *) &string[ 1];
      --len;

      switch( len)
      {
      case 4:
         rgba[ 3] = dehex( s[ 3]) << 4;
         // fallthru
      case 3:
         rgba[ 0] = dehex( s[ 0]) << 4;
         rgba[ 1] = dehex( s[ 1]) << 4;
         rgba[ 2] = dehex( s[ 2]) << 4;
         break;

      case 8  :
         rgba[ 3] = (dehex( s[ 6]) << 4) + dehex( s[ 7]);
         // fallthru
      case 6  :
         rgba[ 0] = (dehex( s[ 0]) << 4) + dehex( s[ 0]);
         rgba[ 1] = (dehex( s[ 2]) << 4) + dehex( s[ 2]);
         rgba[ 2] = (dehex( s[ 4]) << 4) + dehex( s[ 4]);
         break;

      default :
         return( CGColorMakeWithHexColor( 0));
      }
      return( CGColorMakeWithRGBA( rgba[ 0], rgba[ 1], rgba[ 2], rgba[ 3]));
   }

   // look for rgb/rgba
   if( *string == 'r')
   {
      if( ! strncmp( string, "rgb", 3))
      {
         i = 3;
         if( string[ i] == 'a')
            ++i;
         if( string[ i] == '(')
         {
            if( decode_rgba_array( &string[ i], rgbaf, i))
               return( CGColorMakeWithHexColor( 0));

            return( CGColorMakeWithRGBA( rgbaf[ 0] / 255.0,
                                         rgbaf[ 1] / 255.0,
                                         rgbaf[ 2] / 255.0,
                                         rgbaf[ 3]));
         }
      }
   }

   if( *string == 'h')
   {
      if( ! strncmp( string, "hsl", 3))
      {
         i = 3;
         if( string[ i] == 'a')
            ++i;
         if( string[ i] == '(')
         {
            if( decode_hsla_array( &string[ i], hslaf, i))
               return( CGColorMakeWithHexColor( 0));

            hslaf[ 0] /= 360.0;
            hslaf[ 1] /= 100.0;
            hslaf[ 2] /= 100.0;
            return( CGColorMakeWithHSLAComponents( hslaf));
         }
      }
   }

   color = CGHexColorMakeWithCommonName( string);
   return( CGColorMakeWithHexColor( color));
}

