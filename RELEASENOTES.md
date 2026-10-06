### 0.0.3

Various small improvements

### 0.0.2




* short hex forms (#rgb/#rgba) now expand each nibble to a full byte, so alpha "#f0" resolves to 0xff instead of 0xf0
* rgba() percentages are parsed correctly (unit offset no longer breaks subsequent values)
* negative hue values now wrap correctly instead of producing inverted values
