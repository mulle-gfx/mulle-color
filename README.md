# mulle-color

#### 🌈 mulle-color converts between color models

This library defines a `struct CGColor` which is a RGBA representation of a
color with a `float` for red, green, blue, alpha each. The value range for each
color component is 0.0 to 1.0 (inclusive). The color model is **gamma-encoded
(non-linear) sRGB with straight alpha** — matching UIColor, nanovg, and CSS
hex notation.

You have to trust your optimizing compiler with this library. gcc or clang
should have no problems reducing many of the functions to close to nothing.


#### Color creation

| Name                          | Description
| ------------------------------|-------------------------
| CGColorMake                   | shortcut for CGColorMakeWithRGBA
| CGColorMakeWithRGB            | construct an opaque color from r, g, b (alpha 1.0)
| CGColorMakeWithRGBA           | the most basic color construction function
| CGColorMakeWithGray           | construct a gray scale color with alpha 1.0
| CGColorMakeWithGrayAlpha      | construct a gray scale color with explicit alpha
| CGColorMakeWithHSLA           | construct a color from hue, saturation, lightness and alpha
| CGColorMakeWithHSL            | [HSL and HSV](https://en.wikipedia.org/wiki/HSL_and_HSV)
| CGColorMakeWithHSVA           | the alpha level is also 0.0-1.0 (different in most other libraries)
| CGColorMakeWithHSV            | construct a color from hue, saturation and value
| CGColorMakeWithHSB            | similar to HSV, but the components are clamped to 0.0 to 1.0 with hue wrapping
| CGColorMakeWithHSBA           | [HSB color system](https://learnui.design/blog/the-hsb-color-system-practicioners-primer.html)
| CGColorMakeRandom             | Sometimes useful for debugging
| CGColorMakeRandomOpaque       |
| CGColorMakeWithUTF8String     | accepts hex color strings like '#fff' but also common color names like "goldenrod"
| CGColorMakeWithOKLab          | construct from perceptually uniform OKLab (L, a, b, alpha)

#### Hex color format

The `CGHexColor` type is a unsigned integer of at least 32bits. It
contains the color in R G B A bytes, where R is shifted by 24 and A not
shifted at all.

`CGHexColor` can be more convenient to use in coding and its smaller in
storage.

| Name                      | Description
|---------------------------|-------------------------
| CGHexColorMakeWithRGBA    | Create a `CGHexColor` from RGBA components
| CGColorGetHexColor        | Get a `CGHexColor` from the RGBA color.
| CGColorMakeWithHexColor   | Create a RGBA color from a `CGHexColor`

#### sRGB and Luminance functions

These functions convert between the gamma-encoded sRGB representation and
linear light. Use them for physically meaningful brightness calculations,
WCAG accessibility compliance, or OKLab interop.

| Name                                 | Description
|--------------------------------------|-------------------------
| CGColorComponentGetLinear            | sRGB EOTF: gamma-encoded → linear light
| CGColorComponentMakeWithLinear       | inverse EOTF: linear → gamma-encoded
| CGColorGetLinearRGBAComponents       | all four components (alpha stays linear)
| CGColorMakeWithLinearRGBAComponents  | create sRGB CGColor from linear components
| CGColorGetLuminance                  | relative luminance Y per WCAG 2.x (linearizes internally)
| CGColorGetContrastRatio              | WCAG 2.x contrast ratio between two colors (1.0–21.0)

#### Alpha information functions

| Name                         | Description
|------------------------------|-------------------------
| CGAlphaIsTransparent         | 1.0 if alpha rounds to fully transparent at 16 bit depth
| CGAlphaIsOpaque              | 1.0 if alpha rounds to fully opaque at 16 bit depth

#### Color information functions

| Name                         | Description
|------------------------------|-------------------------
| CGColorGetNumberOfComponents | always 4 (RGBA)
| CGColorGetRGBAComponents     | copy the red, green, blue, alpha values into an array
| CGColorGetGray               | fast display-referred luma (Rec. 709 on gamma values, scaled by alpha)
| CGColorGetLuminance          | proper relative luminance (linearizes, then Rec. 709)
| CGColorGetContrastRatio      | WCAG 2.x contrast ratio between two colors
| CGColorGetAlpha              | the alpha component
| CGColorGetHSLAComponents     |
| CGColorGetHSVAComponents     |
| CGColorGetHSBAComponents     |
| CGColorGetOKLabComponents    | perceptually uniform OKLab (linearizes internally)
| CGColorIsTransparent         | 1.0 if the alpha is effectively zero
| CGColorIsOpaque              | 1.0 if the alpha is effectively 1.0
| CGColorEqualToColor          | bitwise comparison of all four components

#### Color operations

| Name                         | Description
|------------------------------|-------------------------
| CGColorDim                   | Turn down the brightness by a specific value (via HSL)
| CGColorLighten               | Turn up the brightness by a specific value (via HSL)
| CGColorSuggestTextColor      | pick black or white text using WCAG luminance threshold




| Release Version                                       | Release Notes  | AI Documentation
|-------------------------------------------------------|----------------|---------------
| ![Mulle kybernetiK tag](https://img.shields.io/github/tag/mulle-gfx/mulle-color.svg) [![Build Status](https://github.com/mulle-gfx/mulle-color/workflows/CI/badge.svg)](//github.com/mulle-gfx/mulle-color/actions) | [RELEASENOTES](RELEASENOTES.md) | [DeepWiki for mulle-color](https://deepwiki.com/mulle-gfx/mulle-color)




## Documentation & Guides

* [API Summary](asset/dox/api/toc)
* [Coder Guide](asset/howto/coder/mulle-color)

## Usage

Pick a readable text color for an arbitrary background:

``` c
#include <mulle-color/mulle-color.h>

int  main( void)
{
   CGColor  bg = CGColorMakeWithGray( 0.9f);      /* light gray */
   CGColor  fg = CGColorSuggestTextColor( bg);    /* black or white? */

   printf( "background gray %.2f -> text %s\n",
           CGColorGetGray( bg),
           CGColorGetGray( fg) < 0.5 ? "black" : "white");
   return( 0);
}
```

`CGColorGetGray` is a fast display-referred luma using Rec. 709 coefficients
in gamma space, scaled by alpha. For physically correct brightness use
`CGColorGetLuminance`, which linearizes first.

Check WCAG contrast compliance:

``` c
#include <mulle-color/mulle-color.h>

int  main( void)
{
   CGColor  text = CGColorMakeWithUTF8String( "#333333");
   CGColor  bg   = CGColorMakeWithUTF8String( "#f0f0f0");
   float    cr   = CGColorGetContrastRatio( text, bg);

   printf( "contrast ratio: %.1f:1 (%s AA for normal text)\n",
           cr, cr >= 4.5f ? "passes" : "fails");
   return( 0);
}
```


### You are here

![Overview](overview.dot.svg)





## Add





### Add mulle-color as a cmake subproject

In your code include its header:

``` c
#include <mulle-color/mulle-color.h>
```

Add mulle-color and its dependencies to your `CMakeLists.txt` with
[FetchContent](https://cmake.org/cmake/help/latest/module/FetchContent.html):

``` cmake
include( FetchContent)

include_directories( SYSTEM "${CMAKE_BINARY_DIR}/include")

set( STDTHREADS_TAG "master" CACHE STRING "branch or tag to fetch stdthreads from")

FetchContent_Declare( STDTHREADS
   GIT_REPOSITORY 
   GIT_TAG        "${STDTHREADS_TAG}")
FetchContent_MakeAvailable( STDTHREADS)

set( PTHREAD_TAG "master" CACHE STRING "branch or tag to fetch pthread from")

FetchContent_Declare( PTHREAD
   GIT_REPOSITORY 
   GIT_TAG        "${PTHREAD_TAG}")
FetchContent_MakeAvailable( PTHREAD)

set( MULLE__CORE_TAG "master" CACHE STRING "branch or tag to fetch mulle-core from")

FetchContent_Declare( MULLE__CORE
   GIT_REPOSITORY https://github.com/mulle-core/mulle-core.git
   GIT_TAG        "${MULLE__CORE_TAG}")
FetchContent_MakeAvailable( MULLE__CORE)

set( MULLE__HEXCOLOR_TAG "master" CACHE STRING "branch or tag to fetch mulle-hexcolor from")

FetchContent_Declare( MULLE__HEXCOLOR
   GIT_REPOSITORY https://github.com/mulle-gfx/mulle-hexcolor.git
   GIT_TAG        "${MULLE__HEXCOLOR_TAG}")
FetchContent_MakeAvailable( MULLE__HEXCOLOR)

set( MULLE__COLOR_TAG "master" CACHE STRING "branch or tag to fetch mulle-color from")

FetchContent_Declare( MULLE__COLOR
   GIT_REPOSITORY https://github.com/mulle-gfx/mulle-color.git
   GIT_TAG        "${MULLE__COLOR_TAG}")
FetchContent_MakeAvailable( MULLE__COLOR)

target_link_libraries( ${PROJECT_NAME} PUBLIC mulle-color)
```

Or add to your mulle-sde project with:

``` sh
mulle-sde add github:mulle-gfx/mulle-color
```

## Install

Use [mulle-sde](https://mulle-sde.github.io/) to build and install mulle-color and all dependencies:

``` sh
mulle-sde install --prefix /usr/local \
   https://github.com/mulle-gfx/mulle-color/archive/latest.tar.gz
```

### Manual Installation

Install the requirements:

| Requirements                                 | Description
|----------------------------------------------|-----------------------
| [mulle-hexcolor](https://github.com/mulle-gfx/mulle-hexcolor)             | 🌈 mulle-hexcolor converts between color models

Download the latest [tar](https://github.com/mulle-gfx/mulle-color/archive/refs/tags/latest.tar.gz) or [zip](https://github.com/mulle-gfx/mulle-color/archive/refs/tags/latest.zip) archive and unpack it.

Install **mulle-color** into `/usr/local` with [cmake](https://cmake.org):

``` sh
PREFIX_DIR="/usr/local"
cmake -B build                               \
      -DMULLE_SDK_PATH="${PREFIX_DIR}"       \
      -DCMAKE_INSTALL_PREFIX="${PREFIX_DIR}" \
      -DCMAKE_PREFIX_PATH="${PREFIX_DIR}"    \
      -DCMAKE_BUILD_TYPE=Release &&
cmake --build build --config Release &&
cmake --install build --config Release
```


## Author

[Nat!](https://mulle-kybernetik.com/weblog) for Mulle kybernetiK  



