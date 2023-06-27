#ifndef cg_color_diff_h__
#define cg_color_diff_h__

// inherit includes from CGColor.h as they are a bit special
#include "CGColor.h"


// this must be exactly as large as CGColor, it's only here to provide
// a bit more readability, instead of storing diffs into fake CGColors
typedef struct CGColorDiff
{
   float    v[ 4];
} CGColorDiff;


#define CGColorDiffZero   ((CGColorDiff) { 0 })



union CGColorOrColorDiff
{
   CGColor       color;
   CGColorDiff   diff;
};

#define CGColorOrColorDiffZero    ((CGColorOrColorDiff) { 0 })



static inline CGColorDiff   CGColorDiffMake( float v0, float v1, float v2, float v3)
{
   MULLE_C_ASSERT( sizeof( CGColor) == sizeof( CGColorDiff));
   return( (CGColorDiff) { .v = { v0, v1, v2, v3 } });
}


static inline CGColorDiff   CGColorDiffMakeWithComponents( float value[ 4])
{
   return( (CGColorDiff) { .v = {
                                  value[ 0],
                                  value[ 1],
                                  value[ 2],
                                  value[ 3]
                                 }
                         });
}


static inline CGColorDiff   CGColorDiffAdd( CGColorDiff a, CGColorDiff b)
{
   return( (CGColorDiff) { .v = {
                                  a.v[ 0] + b.v[ 0],
                                  a.v[ 1] + b.v[ 1],
                                  a.v[ 2] + b.v[ 2],
                                  a.v[ 3] + b.v[ 3]
                                }
                         });
}


static inline CGColorDiff   CGColorDiffSubtract( CGColorDiff a, CGColorDiff b)
{
   return( (CGColorDiff) { .v = {
                                  a.v[ 0] - b.v[ 0],
                                  a.v[ 1] - b.v[ 1],
                                  a.v[ 2] - b.v[ 2],
                                  a.v[ 3] - b.v[ 3]
                                }
                         });
}


MULLE__COLOR_EXTERN_GLOBAL
CGColor   CGColorAddDiff( CGColor a, CGColorDiff b);


MULLE__COLOR_EXTERN_GLOBAL
CGColor   CGColorMakeWithInterpolatedHSBAComponents( float hsba_start[ 4], 
                                                     float hsba_end[ 4], 
                                                     double x);


static inline void
   CGHSBAComponentsPrepareForInterpolation( float start[ 4], float end[ 4])
{
   float    distance;

   // here we make a few changes: if the saturation of one color is basically
   // none we set its hue to the hue of the other (or a scale ?)
   // minimize hue distance
   // eliminate hue distance for desaturated colors (but by how much ?)
   if( CGAlphaIsTransparent( start[ 3]))
   {
      start[ 0] = end[ 0];
      start[ 1] = end[ 1];
      start[ 2] = end[ 2];
      return;
   }

   if( CGAlphaIsTransparent( end[ 3]))
   {
      end[ 0] = start[ 0];
      end[ 1] = start[ 1];
      end[ 2] = start[ 2];
      return;
   }

   if( CGSaturationIsDesaturated( start[ 1]))
   {
      start[ 0] = end[ 0];
      return;
   }

   if( CGSaturationIsDesaturated( end[ 1]))
   {
      end[ 0] = start[ 0];
      return;
   }

   // also since the hue can wrap around, we may use a higher or lower 
   // value to shorten the distance

   distance = start[ 0] - end[ 0];
   if( distance > 0.5)  // e.g. 0.8 -> 0.1 : change to -0.2 -> 0.1
   {
      start[ 0] = start[ 0] - 1.0;
      return;
   }

   if( distance < -0.5)  // e.g. 0.2 -> 0.9 : change to 1.2 -> 0.9
      start[ 0] += 1.0;
}


// sic! unused by CABasicAnimation+CGColor
MULLE__COLOR_EXTERN_GLOBAL
CGColor   CGColorInterpolate( CGColor start, CGColor end, double x);

MULLE__COLOR_EXTERN_GLOBAL
CGColorDiff   CGColorInterpolateAdditive( CGColor start, CGColor end, double x);

#endif
