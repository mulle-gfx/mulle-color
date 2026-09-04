<!-- Keywords: color, RGBA, HSL, HSV, HSB, hex, interpolation, named colors, color manipulation, OKLab -->

# mulle-color

**mulle-color** is a C library that defines `struct CGColor` (4 × `float` RGBA, 16 bytes, compatible with `struct NVGcolor` from nanovg) and provides creation, conversion, query, manipulation, and interpolation functions across RGB, HSL, HSV, HSB, hex, named colors, and experimental OKLab.

Use this bundle when you need to create, convert, or animate colors in a mulle-gfx project.

## Understand first

```bash
mulle-sde api apropos color
mulle-sde api apropos CGColor
mulle-sde api cat mulle-color
```

## Dominant API families

| Family | Entry points | Purpose |
|---|---|---|
| **RGBA creation** | `CGColorMake`, `CGColorMakeWithRGBA`, byte variants, gray variants | The primary color type — always RGBA storage |
| **HSL/HSV/HSB** | `CGColorMakeWithHSL[A]`, `CGColorMakeWithHSV[A]`, `CGColorMakeWithHSB[A]` | Model conversion for animation/theming |
| **Hex & named colors** | `CGColorMakeWithHexColor`, `CGColorMakeWithUTF8String`, `CGColorMakeRed()` etc. | Compact storage, user input parsing, constants |
| **sRGB & Luminance** | `CGColorComponentGetLinear`, `CGColorGetLuminance`, `CGColorGetContrastRatio`, `CGColorGetLinearRGBAComponents` | Linear-light operations, WCAG accessibility |
| **OKLab** | `CGColorGetOKLabComponents`, `CGColorMakeWithOKLab` | Perceptually uniform color space (linearizes internally) |
| **Color manipulation** | `CGColorDim`, `CGColorLighten`, `CGColorSaturate`, `CGColorDesaturate`, invert, alpha ops, `CGColorSuggestTextColor` | Adjust brightness, saturation, alpha |
| **Interpolation** | `CGColorInterpolate`, `CGHSBAComponentsPrepareForInterpolation`, `CGColorDiff` | Smooth animation between colors |

## Local references

| Path | Content |
|---|---|
| `src/CGColor.h` | Core type, all creation/query/manipulation inline functions |
| `src/CGColorConstants.h` | Named color macros and `CGColorMake<Name>()` functions |
| `src/CGColorNames.h` | UTF-8 string parsing, name lookup |
| `src/CGColorDiff.h` | Color difference and HSBA interpolation |
| `test/20-color/rgb.c` | Basic RGBA creation and round-trip test |
| `test/20-color/hsl.c` | HSL creation and round-trip test |
| `test/20-color/hsb.c` | HSB creation and round-trip test |
| `test/20-color/interpolate.c` | HSBA interpolation demo |
| `demo/src/main-brighten.m` | RGBA/HSL/HSB/HSV with animated value |
| `demo/src/main-colornames.m` | Named color swatches with gray-based contrast text |
| `demo/src/main-colornames-gray.m` | Gray-value-based named color display |
| `demo/src/main-colornames-sorted.m` | Sorted named color display |

## Workflow

Colors are value types — pass by value, no retain/release. Always stored as RGBA internally. Convert to other models only for manipulation, then convert back for rendering. Creation functions assert ranges `[0.0, 1.0]` in debug builds.
