#ifndef cg_color_names_h__
#define cg_color_names_h__

#include "CGColor.h"


MULLE__COLOR_EXTERN_GLOBAL
CGColor   CGColorMakeWithUTF8String( char *s);

static inline CGColor   CGColorMakeWithRandomName( void)
{
   return( CGColorMakeWithHexColor( CGHexColorMakeWithRandomName()));
}


static inline CGColor   CGColorMakeWithNameAtIndex( unsigned int index)
{
   CGHexColor   hexColor;

   hexColor = CGHexColorMakeWithNameAtIndex( index);
   return( CGColorMakeWithHexColor( hexColor));
}


static inline char  *CGColorNameAtIndex( unsigned int index)
{
   return( CGHexColorNameAtIndex( index));
}


MULLE__COLOR_EXTERN_GLOBAL
char   *CGColorGetCommonName( CGColor color);


#endif
