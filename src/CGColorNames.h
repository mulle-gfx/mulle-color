#ifndef cg_color_names_h__
#define cg_color_names_h__

#include "CGColor.h"


MULLE__COLOR_EXTERN_GLOBAL
CGColor   CGColorMakeWithUTF8String( char *s);

static inline CGColor   CGColorMakeWithRandomName( void)
{
   return( CGColorMakeWithHexColor( CGHexColorMakeWithRandomName()));
}


static inline CGColor   CGColorMakeWithNameIndex( unsigned int index)
{
   CGHexColor   hexColor;

   hexColor = CGHexColorMakeWithNameIndex( index);
   return( CGColorMakeWithHexColor( hexColor));
}


MULLE__COLOR_EXTERN_GLOBAL
char   *CGColorUTF8String( CGColor color);


#endif
