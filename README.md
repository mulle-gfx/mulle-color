# 🌈 mulle-color

#### 🌈 mulle-color converts between color models

This library defines a `struct CGColor` which is a RGBA representation of a
color with a `float` for red, green, blue, alpha each. The value range for each
color component is 0.0 to 1.0 (inclusive).

You have to trust your optimizing compiler with this library. gcc or clang
should have no problems reducing many of the functions to close to nothing.


#### Color creation

| Name                          | Description
|-------------------------------|-------------------------
| CGColorMake                   | shortcut for CGColorMakeWithRGBA
| CGColorMakeWithRGB            | calls CGColorMakeRGBA which alpha 1.0
| CGColorMakeWithRGBA           | the most basic color construction function
| CGColorMakeWithGray           | construct a gray scale color
| CGColorMakeWithGrayOpaque     | specify a gray level, with alpha implicitly 1.0
| CGColorMakeWithHSLA           |
| CGColorMakeWithHSL            | [https://en.wikipedia.org/wiki/HSL_and_HSV]()
| CGColorMakeWithHSVA           | the alpha level is also 0.0-1.0 (different in most other | libraries)
| CGColorMakeWithHSV            |
| CGColorMakeWithHSB            | This is similiar to HSV, but the color components can | "overshoot" the 0.0 to 1.0 range, which can be useful for animation
| CGColorMakeWithHSBA           | [https://learnui.design/blog/| the-hsb-color-system-practicioners-primer.html]()
| CGColorMakeRandom             | Sometimes useful for debugging
| CGColorMakeRandomOpaque       |
| CGColorMakeWithUTF8String     | accepts hex color strings like '#fff' but also common color names like "goldenrod"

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

#### Alpha information functions
Name                         | Description
-----------------------------|-------------------------
CGAlphaIsTransparent         |
CGAlphaIsOpaque              |

#### Color information functions

| Name                         | Description
|------------------------------|-------------------------
| CGColorGetNumberOfComponents |
| CGColorGetComponents         |
| CGColorGetGray               | the gray level is actually not just (r+g+b) / 3, but rather
| CGColorGetAlpha              |
| CGColorGetHSLAComponents     |
| CGColorGetHSVAComponents     |
| CGColorGetHSBAComponents     |
| CGColorIsTransparent         |
| CGColorIsOpaque              |
| CGColorEqualToColor          |

#### Color operations

Name                         | Description
-----------------------------|-------------------------
CGColorMakeDimmedColor       | Turn down the brightness by a specific value
CGColorMakeBrightenedColor   | Turn up the brigness by a specific value

## mulle-sde

This is a [mulle-sde](//github.com/mulle-sde) project. mulle-sde combines
recursive package management with cross-platform builds via **cmake**:

Action  | Command                               | Description
--------|---------------------------------------|---------------
Build   | `mulle-sde craft [--release|--debug]` | Builds into local `kitchen` folder
Add     | `mulle-sde dependency add --c --github <|GITHUB_USER|> mulle_color` | Add mulle_color to another mulle-sde project as a dependency
Install | `mulle-sde install --prefix /usr/local https://github.com/<|GITHUB_USER|>/mulle_color.git` | Like `make install`


### Manual Installation


Install the requirements:

Requirements                                      | Description
--------------------------------------------------|-----------------------
[some-requirement](//github.com/some/requirement) | Some requirement

Install into `/usr/local`:

``` sh
cmake -B build \
      -DCMAKE_INSTALL_PREFIX=/usr/local \
      -DCMAKE_PREFIX_PATH=/usr/local \
      -DCMAKE_BUILD_TYPE=Release &&
cmake --build build --config Release &&
cmake --install build --config Release
```


<!--
extension : mulle-sde/sde
directory : demo/library
template  : .../README.md
Suppress this comment with `export MULLE_SDE_GENERATE_FILE_COMMENTS=NO`
-->
