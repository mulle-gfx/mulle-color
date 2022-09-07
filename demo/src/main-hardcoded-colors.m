#define _GNU_SOURCE

#import "import-private.h"



struct mulle_cstringuint32pair
{
   uint32_t   value;
   char       *name;
};

//
// removed duplicates from this table and presorted by RGB
//
static struct mulle_cstringuint32pair   color_table[] =
{
   { 0x000000ff, "black"                 },
   { 0x000080ff, "navy"                  },
   { 0x00008bff, "darkblue"              },
   { 0x0000cdff, "mediumblue"            },
   { 0x0000ffff, "blue"                  },
   { 0x006400ff, "darkgreen"             },
   { 0x008000ff, "green"                 },
   { 0x008080ff, "teal"                  },
   { 0x008b8bff, "darkcyan"              },
   { 0x00bfffff, "deepskyblue"           },
   { 0x00ced1ff, "darkturquoise"         },
   { 0x00fa9aff, "mediumspringgreen"     },
   { 0x00ff00ff, "lime"                  },
   { 0x00ff7fff, "springgreen"           },
   { 0x00ffffff, "cyan"                  },
   { 0x191970ff, "midnightblue"          },
   { 0x1e90ffff, "dodgerblue"            },
   { 0x20b2aaff, "lightseagreen"         },
   { 0x228b22ff, "forestgreen"           },
   { 0x2e8b57ff, "seagreen"              },
   { 0x2f4f4fff, "darkslategray"         },
   { 0x32cd32ff, "limegreen"             },
   { 0x3cb371ff, "mediumseagreen"        },
   { 0x40e0d0ff, "turquoise"             },
   { 0x4169e1ff, "royalblue"             },
   { 0x4682b4ff, "steelblue"             },
   { 0x483d8bff, "darkslateblue"         },
   { 0x48d1ccff, "mediumturquoise"       },
   { 0x4b0082ff, "indigo"                },
   { 0x556b2fff, "darkolivegreen"        },
   { 0x5f9ea0ff, "cadetblue"             },
   { 0x6495edff, "cornflowerblue"        },
   { 0x663399ff, "rebeccapurple"         },
   { 0x66cdaaff, "mediumaquamarine"      },
   { 0x696969ff, "dimgray"               },
   { 0x6a5acdff, "slateblue"             },
   { 0x6b8e23ff, "olivedrab"             },
   { 0x708090ff, "slategray"             },
   { 0x778899ff, "lightslategray"        },
   { 0x7b68eeff, "mediumslateblue"       },
   { 0x7cfc00ff, "lawngreen"             },
   { 0x7fff00ff, "chartreuse"            },
   { 0x7fffd4ff, "aquamarine"            },
   { 0x800000ff, "maroon"                },
   { 0x800080ff, "purple"                },
   { 0x808000ff, "olive"                 },
   { 0x808080ff, "gray"                  },
   { 0x87ceebff, "skyblue"               },
   { 0x87cefaff, "lightskyblue"          },
   { 0x8a2be2ff, "blueviolet"            },
   { 0x8b0000ff, "darkred"               },
   { 0x8b008bff, "darkmagenta"           },
   { 0x8b4513ff, "saddlebrown"           },
   { 0x8fbc8fff, "darkseagreen"          },
   { 0x90ee90ff, "lightgreen"            },
   { 0x9370d8ff, "mediumpurple"          },
   { 0x9400d3ff, "darkviolet"            },
   { 0x98fb98ff, "palegreen"             },
   { 0x9932ccff, "darkorchid"            },
   { 0x9acd32FF, "yellowgreen"           },
   { 0xa0522dff, "sienna"                },
   { 0xa52a2aff, "brown"                 },
   { 0xa9a9a9ff, "darkgray"              },
   { 0xadd8e6ff, "lightblue"             },
   { 0xadff2fff, "greenyellow"           },
   { 0xafeeeeff, "paleturquoise"         },
   { 0xb0c4deff, "lightsteelblue"        },
   { 0xb0e0e6ff, "powderblue"            },
   { 0xb22222ff, "firebrick"             },
   { 0xb8860bff, "darkgoldenrod"         },
   { 0xba55d3ff, "mediumorchid"          },
   { 0xbc8f8fff, "rosybrown"             },
   { 0xbdb76bff, "darkkhaki"             },
   { 0xc0c0c0ff, "silver"                },
   { 0xc71585ff, "mediumvioletred"       },
   { 0xcd5c5cff, "indianred"             },
   { 0xcd853fff, "peru"                  },
   { 0xd2691eff, "chocolate"             },
   { 0xd2b48cff, "tan"                   },
   { 0xd3d3d3ff, "lightgrey"             },
   { 0xd87093ff, "palevioletred"         },
   { 0xd8bfd8ff, "thistle"               },
   { 0xda70d6ff, "orchid"                },
   { 0xdaa520ff, "goldenrod"             },
   { 0xdc143cff, "crimson"               },
   { 0xdcdcdcff, "gainsboro"             },
   { 0xdda0ddff, "plum"                  },
   { 0xdeb887ff, "burlywood"             },
   { 0xe0ffffff, "lightcyan"             },
   { 0xe6e6faff, "lavender"              },
   { 0xe9967aff, "darksalmon"            },
   { 0xee82eeff, "violet"                },
   { 0xeee8aaff, "palegoldenrod"         },
   { 0xf08080ff, "lightcoral"            },
   { 0xf0e68cff, "khaki"                 },
   { 0xf0f8ffff, "aliceblue"             },
   { 0xf0fff0ff, "honeydew"              },
   { 0xf0ffffff, "azure"                 },
   { 0xf4a460ff, "sandybrown"            },
   { 0xf5deb3ff, "wheat"                 },
   { 0xf5f5dcff, "beige"                 },
   { 0xf5f5f5ff, "whitesmoke"            },
   { 0xf5fffaff, "mintcream"             },
   { 0xf8f8ffff, "ghostwhite"            },
   { 0xfa8072ff, "salmon"                },
   { 0xfaebd7ff, "antiquewhite"          },
   { 0xfaf0e6ff, "linen"                 },
   { 0xfafad2ff, "lightgoldenrodyellow"  },
   { 0xfdf5e6ff, "oldlace"               },
   { 0xff0000ff, "red"                   },
   { 0xff00ffff, "magenta"               },
   { 0xff1493ff, "deeppink"              },
   { 0xff4500ff, "orangered"             },
   { 0xff6347ff, "tomato"                },
   { 0xff69b4ff, "hotpink"               },
   { 0xff7f50ff, "coral"                 },
   { 0xff8c00ff, "darkorange"            },
   { 0xffa07aff, "lightsalmon"           },
   { 0xffa500ff, "orange"                },
   { 0xffb6c1ff, "lightpink"             },
   { 0xffc0cbff, "pink"                  },
   { 0xffd700ff, "gold"                  },
   { 0xffdab9ff, "peachpuff"             },
   { 0xffdeadff, "navajowhite"           },
   { 0xffe4b5ff, "moccasin"              },
   { 0xffe4c4ff, "bisque"                },
   { 0xffe4e1ff, "mistyrose"             },
   { 0xffebcdff, "blanchedalmond"        },
   { 0xffefd5ff, "papayawhip"            },
   { 0xfff0f5ff, "lavenderblush"         },
   { 0xfff5eeff, "seashell"              },
   { 0xfff8dcff, "cornsilk"              },
   { 0xfffacdff, "lemonchiffon"          },
   { 0xfffaf0ff, "floralwhite"           },
   { 0xfffafaff, "snow"                  },
   { 0xffff00ff, "yellow"                },
   { 0xffffe0ff, "lightyellow"           },
   { 0xfffff0ff, "ivory"                 },
   { 0xffffffff, "white"                 }
};



#define n_color_table   (sizeof( color_table) / sizeof( color_table[ 0]))

static void   color_table_print( FILE *fp)
{
   NSUInteger   i;

   for( i = 0; i < n_color_table; i++)
   {
      fprintf( fp, "0x%08x\n", color_table[ i].value);
   }
}


static void   color_table_parse( FILE *fp)
{
   NSUInteger     i;
   unsigned int   value;
   int            n;

   for( i = 0; i < n_color_table; i++)
   {
      n = fscanf( fp, "0x%x\n", &value);
      if( n != 1)
         abort();

      color_table[ i].name  = CGColorGetCommonName( CGColorMakeWithHexColor( value));
      color_table[ i].value = value;
   }
}




static void   color_table_validate( void)
{
   NSUInteger   i;

   for( i = 0; i < n_color_table - 1; i++)
      assert( color_table[ i].value != color_table[ i + 1].value);
}

static char   *color_table_get_name( NSUInteger i)
{
   if( i == NSNotFound)
      return( "none");
   if( i >= n_color_table)
      return( "last");
   return( color_table[ i].name);
}


static void   color_table_exchange( NSUInteger i, NSUInteger j)
{
   struct mulle_cstringuint32pair   tmp;

   if( i == NSNotFound || j == NSNotFound || i == j)
      return;


   assert( i < n_color_table);
   assert( j < n_color_table);

   fprintf( stderr, "%s <> %s\n", color_table[ i].name, color_table[ j].name);

   tmp             = color_table[ i];
   color_table[ i] = color_table[ j];
   color_table[ j] = tmp;
}


static void   color_table_move( NSUInteger to, NSUInteger from)
{
   struct mulle_cstringuint32pair   tmp;

   if( to == NSNotFound || from == NSNotFound || to == from)
      return;

   assert( from < n_color_table);

   tmp = color_table[ from];

   // color moved to end of table,
   if( to >= n_color_table)
   {
      to = n_color_table - 1;

      fprintf( stderr, "last: from: %s to: %s (%tu)\n",
                        color_table_get_name( from),
                        color_table_get_name( to),
                        (NSUInteger) n_color_table);
      memmove( &color_table[ from],
               &color_table[ from + 1],
               (to - from) * sizeof( color_table[ 0]));
      color_table[ to] = tmp;
      return;
   }

   fprintf( stderr, "middle: from: %s (%tu) to: %s (%tu) (%tu)\n",
               color_table_get_name( from), from,
               color_table_get_name( to), to,
               (NSUInteger) n_color_table);

   // our case
   // 0 1 2 3
   // f   t    n=4

   // remove from color:
   // 0 1 2 3
   //   f   t
   // 0 1 2
   //       t
   if( from > to)
   {
      if( to == from - 1)
         color_table[ from] = color_table[ to];
      else
      {
         memmove( &color_table[ from],
                  &color_table[ from + 1],
                  (n_color_table - from - 1) * sizeof( color_table[ 0]));

         memmove( &color_table[ to + 1],
                  &color_table[ to],
                  (n_color_table - to - 1) * sizeof( color_table[ 0]));
      }
      color_table[ to] = tmp;
   }
   else
   {
      if( to == from + 1)
      {
         color_table[ from] = color_table[ to];
         color_table[ to]   = tmp;
      }
      else
      {
         memmove( &color_table[ from],
                  &color_table[ from + 1],
                  (n_color_table - from - 1) * sizeof( color_table[ 0]));

         memmove( &color_table[ to],
                  &color_table[ to - 1],
                  (n_color_table - to) * sizeof( color_table[ 0]));
         color_table[ to - 1] = tmp;
      }
   }
}


static uint32_t               draggedColor = 0;
static struct MulleIntegerPoint   currentRowColumn;
static struct MulleIntegerPoint   draggedRowColumn;
static struct CGPoint         mouseLocation;


static NSUInteger   index_in_color_table( uint32_t color)
{
   NSUInteger   i;

   for( i = 0; i < n_color_table; i++)
      if( color_table[ i].value == color)
         return( i);
   return( NSNotFound);
}


static void   drawColorRect( struct NVGcontext *vg, CGRect rect, NSUInteger i)
{
   CGColor   color;

   color  = CGColorMakeWithHexColor( color_table[ i].value);

   nvgBeginPath( vg);
   nvgRect( vg, rect.origin.x, rect.origin.y, rect.size.width, rect.size.height);
   nvgFillColor( vg, color);
   nvgFill( vg);
}


static void   drawColorText( struct NVGcontext *vg, CGRect rect, NSUInteger i)
{
   CGColor   color;
   float     luminance;

   color  = CGColorMakeWithHexColor( color_table[ i].value);

   luminance = CGColorGetGray( color);

   if( luminance > 0.33)
      nvgTextColor( vg, [UIColor blackColor], color);
   else
      nvgTextColor( vg, [UIColor whiteColor], color);

   nvgText( vg, CGRectGetMidX( rect), CGRectGetMaxY( rect) -2, color_table[ i].name, NULL);
}


#define COLUMNS   8
#define ROWS      ((n_color_table + (COLUMNS - 1)) / COLUMNS)


static void   getGrid( CGRect canvas, CGRect grid[ COLUMNS][ ROWS])
{
   NSUInteger   x;
   CGRect       columns[ COLUMNS];

   canvas = MulleEdgeInsetsInsetRect( MulleEdgeInsetsMake( 14, 14, 14, 14), canvas);

   CGRectPartitionHorizontally( canvas, 2.0, COLUMNS, columns);
   for( x = 0; x < COLUMNS; x++)
      CGRectPartitionVertically( columns[ x], 2.0, ROWS, grid[ x]);
}


static struct MulleIntegerPoint   getRowColumn( CGRect canvas, CGPoint location)
{
   NSUInteger   x, y;
   CGRect       grid[ COLUMNS][ ROWS]; // sic!

   getGrid( canvas, grid);

   for( y = 0; y < ROWS; y++)
      for( x = 0; x < COLUMNS; x++)
      {
         if( CGRectContainsPoint( grid[ x][ y], location))
            return( MulleIntegerPointMake( x, y));
      }

   return( MulleIntegerPointMake( -1, -1));
}


static void   drawGrid( struct NVGcontext *vg,
                        CGRect grid[ COLUMNS][ ROWS],
                        void (*f)( struct NVGcontext *, CGRect, NSUInteger))
{
   NSUInteger   i;
   NSUInteger   x, y;
   CGRect       rect;
   NSUInteger   draggedColorIndex;

   draggedColorIndex = index_in_color_table( draggedColor);

   i  = 0;
   for( y = 0; y < ROWS; y++)
      for( x = 0; x < COLUMNS; x++)
      {
         rect = grid[ x][ y];
         if( draggedColorIndex != NSNotFound)
         {
            if( x == draggedRowColumn.x && y == draggedRowColumn.y)
            {
//              if( i >= draggedColorIndex)
//                 ++i;
//              if( i == draggedColorIndex)
//                 break;
               ++i;
               continue;
            }

//            if( x == currentRowColumn.x && y == currentRowColumn.y)
//            {
//               ++i;
//               continue;
//            }
//               if( draggedColorIndex == i - 1)
//               {
//                  rect = grid[ x == 0 ? COLUMNS - 1 : x - 1][ x == 0 ? y - 1 : y];
//                  drawColorRect( vg, rect, i);
//                  ++i;
//               }
//               continue;
//
//              drawColorRect( vg, grid[ x][ y], draggedColorIndex);
//               if( draggedColorIndex == currentRowColumn.x + currentRowColumn.y * COLUMNS)
//                  ++i;
//            }
//
            if( x >= currentRowColumn.x && y == currentRowColumn.y)
               rect.origin.x += rect.size.width / 2.0;
         }

         if( i < n_color_table)
         {
            (*f)( vg, rect, i);
         }
         ++i;
      }
}


static void   drawStuff( CALayer *layer, CGContext *context)
{
   struct NVGcontext   *vg;
   CGRect              canvas;
   CGRect              square;
   CGRect              columns[ COLUMNS];
   CGRect              grid[ COLUMNS][ ROWS];
   NSUInteger          i;
   NSUInteger          x, y;
   CGRect              rect;
   CGColor             color;
   NSUInteger          n;
   NSUInteger          draggedColorIndex;

   MulleUICLog( "#%@", layer);

   canvas = [layer canvas];
   [context useFontWithNameUTF8String:"sans"];

   getGrid( canvas, grid);

   vg = CGContextGetNVGContext( context);
   nvgFontSize( vg, 11);
   nvgTextAlign( vg, NVG_ALIGN_CENTER | NVG_ALIGN_BOTTOM);

   draggedColorIndex = index_in_color_table( draggedColor);
   fprintf( stderr, "draggedColorIndex: %tu (%tu/%tu)\n",
                        draggedColorIndex,
                        draggedRowColumn.x,
                        draggedRowColumn.y);

   // draw color rects
   drawGrid( vg, grid, drawColorRect);

   // draw text if enough space
   if( grid[ 0][ 0].size.height >= 11.0 && grid[ 0][ 0].size.width >= 48.0)
      drawGrid( vg, grid, drawColorText);

   if( draggedColorIndex != NSNotFound)
   {
      rect.size   = grid[ draggedRowColumn.x][ draggedRowColumn.y].size;
      rect.origin = CGPointOffset( mouseLocation, - rect.size.width / 3.0, -rect.size.height / 3.0);

      drawColorRect( vg, rect, draggedColorIndex);
      drawColorText( vg, rect, draggedColorIndex);
   }
}


@interface ColorView : UIView
@end


@implementation ColorView

- (instancetype) initWithLayer:(CALayer *) layer
                         frame:(CGRect) frame
{
   [layer setDrawCallback:drawStuff];
   return( [super initWithLayer:layer
                          frame:frame]);
}


- (UIInputEvent *) mouseDown:(UIMouseButtonEvent *) event
{
   NSUInteger   i;

   draggedColor     = 0;
   mouseLocation    = [event locationInView:self];
   currentRowColumn = getRowColumn( [self contentRect], mouseLocation);
   if( currentRowColumn.x >= 0)
   {
      i = currentRowColumn.x + currentRowColumn.y * COLUMNS;
      if( i < n_color_table)
      {
         draggedColor     = color_table[ i].value;
         draggedRowColumn = currentRowColumn;
         [self setNeedsDisplay];
         [[self window] setDefaultCursor:[UIApp cursorWithStandardShape:UICursorDrag]];
         fprintf( stderr, "index: %tu drag: %td/%td\n", i, draggedRowColumn.x, draggedRowColumn.y);
      }
   }

   return( nil);
}


- (UIInputEvent *) mouseDragged:(UIMouseButtonEvent *) event
{
   if( draggedColor)
   {
      mouseLocation    = [event locationInView:self];
      currentRowColumn = getRowColumn( [self contentRect], mouseLocation);
      fprintf( stderr, "curr: %td/%td\n", currentRowColumn.x, currentRowColumn.y);

      [self setNeedsDisplay];
   }
   return( nil);
}


- (UIInputEvent *) mouseUp:(UIMouseButtonEvent *) event
{
   NSUInteger   i;
   NSUInteger   j;
   FILE         *fp;

   MulleUILog( "#%@", event);

   if( draggedColor)
   {
      if( currentRowColumn.x >= 0)
      {
         i = currentRowColumn.x + currentRowColumn.y * COLUMNS;
         j = index_in_color_table( draggedColor);
         color_table_move( i, j);
      }

      [[self window] setDefaultCursor:NULL];
   }
   // redraw on error also
   // reset irregardless
   draggedColor = 0;
   [self setNeedsDisplay];

   fp = fopen( "colors.dat", "w");
   if( fp)
   {
      color_table_print( fp);
      fclose( fp);
   }

   return( nil);
}

@end


int   main( int argc, char *argv[])
{
   UIApplication   *app;
   UIWindow        *window;
   UIWindowPlane   *contentPlane;
   ColorView       *colorView;
   FILE            *fp;

   fp = fopen( "colors.dat", "r");
   if( fp)
   {
      color_table_parse( fp);
      fclose( fp);
   }
   color_table_validate();

   app = [UIApplication sharedInstance];
   @autoreleasepool
   {
      window       = [UIWindow windowWithFrame:CGRectMake( 0, 0, 800, 600)
                               titleUTF8String:"Demo"
                                     styleMask:UIWindowStyleMaskDefault & ~UIWindowStyleRetained];
      contentPlane = [window contentPlane];
      colorView    = [ColorView viewWithFrame:CGRectInset( [contentPlane contentRect], 10, 10)];
      [colorView setMargins:MulleEdgeInsetsMake( 10, 10, 10, 10)];
      [colorView setAutoresizingMask:UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight];
      [contentPlane addSubview:colorView];
      [app addWindow:window];
   }
   return( [app run]);
}




//
//                           ,╓≤æKª╨╙╙▓█D"╙╙╙*╨¥W▄╓,
//                      ╓▄ª╙└╧▓        █           ⁿ▓▓ª╦w
//                  ╓#╜^*█⌐   `╕       █           ╓▌    `╙%w
//               ╓ΦΓ      █    ╙⌐     ,█,,,Φ      ╓▌         ╙¥▄
//            ,▄▀ █▄       █µ,╓╝,╓≤╗≡≡ª╨╨╨¥≡∞╗w╓,ª█,  ,       ]▄▀V,
//          ,Φ└   ║"▀▄     ,▄▀╨"                 "╙¥▓▓       ▄▀  º▄¥,
//        ,#▌Φ▓▄╓  Φ `█Q▄M╙                           ╙¥▄ ,▄▀ ╙▄⌐`  `Φ
//       ▄▀   `V,"▀▀¼╓╩└                                 ╙¥▓╗ ,       ╙▄
//      Φ       `¥═▄▀                            ╒          ▀▄          ▓
//    .▓         ╓▓]V▄H       ▓                 ,Å            ▀,         ▀
//    █      ,-ª▓╛  `██▀½      "▄  ,╓╓╓╓;╓▄▄▄▄╗▄█,             ╙▄         ▀
//   █  `██▄   ▓. - Φ█═.~     ,≤█▄▀-      `   █└"▀▀▀▀▄╓╓╓╓       ▌    ██▄, █
//  ║⌐  " ▀   ▓╨⌐   }▀`      ,█  `           █      .█▀▄▄███▄     ▌  ` ▀    ▌
//  ▌        ▐M A   '┴      ▌                ▀        ╙█▌████▌    ╙▄        ║⌐
// ║⌐        █⌐'║▄ Γr2«    ║▀                 ▄▄▄      ╙▌▄███      █         ▌
// █]     ,▄▐H  ██████═ª  ╓` ▄█▀▀▀▀█▄        ████     ╓███` `╙╙║█  ▐H        █
// █ "% ,▄▀ ║░╠K█═╣███^   ╛╓█▀      ▐█         ,╓╓═ª╙└   █      ╙█▄▐▌▓######▌╫
// █║▄▄▄█▄▄▄║H:  "╙▀███▄╓▄,█▌╓▄,,▄∩  ██p$ΦΦ▀▀▀▀▀ΦΦΦR≡≥▄╓ ║▄       ╙j▌` ▄▀╙╗ `╫
// █"      ╙▐H-═M ▄███████¥█H "^╙    '█, ,«^``     `     ║▌        ▐M▄▀    "Φ█
// ║        !█▄▄████≤═^`╓█ █▌╓▀╦▄▀█   ╙█⌐               ╓█▌        ▓ `       █
//  ▌      ,▄██╫██ ▄█═╜" █▌▐█╣Hj⌐ █    █▌╙¥w,           ██▄       ╓▌        ▐M
//  ╢"▄▄#▀▀╙╟█Ü███▀`▀█  ║██J█▄▌jH █    ██    ╙▀W▄;    ,██  `╙w,   █▄     ,╓ █
//   █╙     ▐███▌▀█w ▀█ ╠██████j▌║█▌   ▀██▄       `╙▓██▀w,     ╙╗█'`"▀█▀╙"`║`
//   ╙▌     Φ████████▄██ ███████████    ═██▀W▄,   ╓█▀└         ╓▀ "    ╙▄ ╓▀
//    ╙▄     ╙▀███╙█▄▐██▄,╙▀█████▄▀▄▀▄   ,█M╗ ▀▄██▀╙""*ⁿ═─≈-,,▄▌,        ▄▀
//     `▌╙µ,▄Φ▀x███▄██████████▀V███▀╙└ ,▄#▌████▀`"*«,      .█▀▄▀▄,      ▄╛
//       ▀Ö█  ;▓████████▄▄█▀▄╙W "V▄██▀▀│▄███▀└ ▀╦     "*═╥▄▀ ║,  ║▀▄  ,▓
//        ╙W▀ '█████╨▀▀█████████   "▀▀████└      ╙▄   ,▄▀'   `▀▀╣H ▐▀▄▀
//          ╙▄  ▀▀Γ╓▌  ▄▀ⁿ`╙▀███      ██▌         ╓█R▀▄A█        ▀▀▄▀
//            ╙W,Φ╙  ║█        ▄╙╙ª%≡╦██≤≤╗╗≡≡╜▀▀   ╣▌   █╕     ,▄▀
//              `▀▄M█┘        ║▀▌   ╫"    *Φ▄  █       Φ` ▀▌, ▄M╙
//                 "▀╦,       M ╙▌  ▀       `█W▐▌       wæQ▄▀╙
//                     ╙▀W╥,╓╣   ╙█║        ╫M  █    ,╓▄╝╙`
//                          ╙╙▀%▄▄▄▌,≤▄_▄≡,▐▓▓▄▄#ª▀"`
