<!-- Keywords: create, convert, manipulate, interpolate, named colors -->

# Patterns

## RGBA creation — basic

Components are `float` in range `[0.0, 1.0]`.

```c
CGColor c = CGColorMake(1.0, 0.0, 0.0, 1.0);       // opaque red
CGColor c = CGColorMakeWithRGB(0.5, 0.5, 0.5);      // gray, alpha=1.0
CGColor c = CGColorMakeWithRGBAComponents(rgba);     // from float[4]
CGColor c = CGColorMakeWithGray(0.75);               // light gray
```

Byte-based (0–255) variants divide by 255.0 internally (`src/CGColor.h:155`):

```c
CGColor c = CGColorMakeWithRGBABytes(255, 128, 0, 255);  // orange
```

## HSL/HSV/HSB creation

All hue/saturation/value/lightness are `float` in `[0.0, 1.0]`. Non-inline functions live in `CGColor.c`.

```c
// HSL (src/CGColor.h:226)
CGColor c = CGColorMakeWithHSL(0.6, 0.8, 0.5);       // blue hue, sat 80%, light 50%

// HSV (src/CGColor.h:252)
CGColor c = CGColorMakeWithHSV(0.6, 0.8, 0.9);       // blue hue, sat 80%, value 90%

// HSB — clamps s/b, hue wraps via fmodf (src/CGColor.h:277)
CGColor c = CGColorMakeWithHSB(1.0, 1.0, 0.5);       // hue=1.0 == hue=0.0 (red)
```

Test pattern from `test/20-color/hsb.c:37-42`:

```c
for( h = 0; h <= 3; h++)
   for( s = 0; s <= 3; s++)
      for( b = 0; b <= 3; b++)
         print_color( CGColorMakeWithHSB( h / 3.0, s / 3.0, b / 3.0));
```

## Hex color conversion

`CGHexColor` packs RGBA as bytes (R << 24, G << 16, B << 8, A). Same size as `uintptr_t`.

```c
CGHexColor hex = CGColorGetHexColor(color);          // RGBA → packed hex
CGColor    c   = CGColorMakeWithHexColor(0xFF6347FF); // tomato
```

## Named colors

Constants and inline constructors for 147+ CSS/HTML colors (`src/CGColorConstants.h`):

```c
CGColor c = CGColorMakeGoldenrod();     // inline function
CGColor c = CGColorMakeWithUTF8String("goldenrod"); // runtime parse

// Static initializer macro
static CGColor c = CGColorDataCrimson;
```

RGB functional notation and hex strings are also parsed (`src/CGColorNames.h:11`):

```c
CGColor c = CGColorMakeWithUTF8String("#fff");       // white
CGColor c = CGColorMakeWithUTF8String("rgb(255,0,0)");
CGColor c = CGColorMakeWithUTF8String("hsl(120,50%,50%)");
```

`CGColorGetCommonName` returns the name string or `NULL` (`src/CGColorNames.h:34`).

## Color manipulation

All work in HSL/HSB internally — round-trips are lossy (`src/CGColor.h` comments).

```c
CGColor d = CGColorDim(base, 0.3);                  // darken via HSL
CGColor l = CGColorLighten(base, 0.2);              // lighten (CGColorDim with -value)
CGColor s = CGColorSaturate(base, 0.3);             // multiply sat by 1.3
CGColor m = CGColorDesaturate(base, 0.5);           // multiply sat by 0.5
CGColor i = CGColorInvertRGB(base);                 // invert RGB, keep alpha
CGColor a = CGColorMultiplyAlpha(base, 0.5);        // scale alpha

// Text contrast (src/CGColor.h:497)
CGColor text = CGColorSuggestTextColor(background); // black if gray≥0.5, else white
```

## Interpolation (animation)

Interpolate in HSBA space for smooth transitions (`test/20-color/interpolate.c`):

```c
// Convenience: CGColorInterpolate does full HSBA extraction + prep + interp
CGColor mid = CGColorInterpolate(start, end, 0.5);

// Manual for fine control (src/CGColor.h:423-431)
float start_hsba[4], end_hsba[4];
CGColorGetHSBAComponents(start, start_hsba);
CGColorGetHSBAComponents(end, end_hsba);
CGHSBAComponentsPrepareForInterpolation(start_hsba, end_hsba);
CGColor mid = CGColorMakeWithInterpolatedHSBAComponents(start_hsba, end_hsba, 0.5);
```

`CGColorInterpolate` clamps x to `[0.0, 1.0]`. For additive deltas use `CGColorInterpolateAdditive` (returns `CGColorDiff`).

## Sorting colors

`CGColorCompare` sorts visually via YUV space (`src/CGColor.h:616`):

```c
int cmp = CGColorCompare(color1, color2);  // luminance first, then U, then V
```
