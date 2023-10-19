#ifndef cg_color_names_h__
#define cg_color_names_h__

#include "CGColor.h"

//
struct CGHexColorNamePair
{
   char         *name;
   CGHexColor   hexColor;
};


// hardcoded size makes some things easier,
#define CGHexColorCommonNameTableSize  145

// these are just HTML colors, no "extensions". Which is better for import
// and export,,,
MULLE__COLOR_EXTERN_GLOBAL
const struct CGHexColorNamePair   _CGHexColorCommonNameTable[ CGHexColorCommonNameTableSize];


#define CGHexColorNotFound  0x00000000

// get rid of const
#define CGHexColorCommonNameTable  \
   ((struct CGHexColorNamePair *)   _CGHexColorCommonNameTable)


static inline CGHexColor
  CGHexColorNamePairSearchHexColorForName( struct CGHexColorNamePair *buf,
                                           unsigned int n,
                                           char *search)
{
   int                         first;
   int                         diff;
   int                         last;
   int                         middle;
   struct CGHexColorNamePair   *p;

   assert( search);

   first  = 0;
   last   = n - 1;
   middle = (first + last) / 2;

   while( first <= last)
   {
      p    = &buf[ middle];
      diff = strcmp( p->name, search);
      if( diff <= 0)
      {
         if( ! diff)
            return( p->hexColor);

         first = middle + 1;
      }
      else
         last = middle - 1;

      middle = (first + last) / 2;
   }

   return( CGHexColorNotFound);
}


static inline char *
   CGHexColorNamePairSearchNameForHexColor( struct CGHexColorNamePair *buf,
                                            unsigned int n,
                                            CGHexColor search)
{
   int                         first;
   int64_t                     diff64;
   int64_t                     search64;
   int                         last;
   int                         middle;
   struct CGHexColorNamePair   *p;

   assert( buf != CGHexColorCommonNameTable || "copy table and sort by hexColor");

   first    = 0;
   last     = n - 1;
   middle   = (first + last) / 2;

   search64 = search;
   while( first <= last)
   {
      p      = &buf[ middle];
      diff64 = (int64_t) p->hexColor - search64;
      if( diff64 <= 0)
      {
         if( ! diff64)
            return( p->name);

         first = middle + 1;
      }
      else
         last = middle - 1;

      middle = (first + last) / 2;
   }

   return( NULL);
}


// will return 0x00000000 (not black 0x000000FF) for not found
MULLE__COLOR_EXTERN_GLOBAL
CGHexColor  CGHexColorMakeWithCommonName( char *name);

MULLE__COLOR_EXTERN_GLOBAL
CGColor   CGColorMakeWithUTF8String( char *s);

MULLE__COLOR_EXTERN_GLOBAL
char   *CGColorUTF8String( CGColor color);


#endif
