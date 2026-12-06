# Image to ASCII Art

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![ImageMagick](https://img.shields.io/badge/ImageMagick-7.1.2-0F6FAF?style=for-the-badge)
![Win32](https://img.shields.io/badge/Win32-COM-0078D6?style=for-the-badge)
![MSVC](https://img.shields.io/badge/MSVC-Build%20Tools-5C2D91?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge)

Converts an image into ASCII art and saves it back out as an image in the same file type. Pick a file in the Windows file explorer, pick where to save it, and it draws every pixel as a character on a black canvas.

| Input | Output |
|:---:|:---:|
| ![input](docs/test.jpg) | ![output](docs/test_ascii.jpg) |

---

## Features

- Opens images through the Windows file explorer
- Saves in the same file type as the input
- Choose where the output is saved and what it is called
- Brightness uses Luminosity to account for human perception
- Animated GIFs and multi-page TIFFs are converted frame by frame, keeping the timing
- Transparent images are flattened onto black so see-through areas come out blank
- Works with file paths that have non-English characters

## Supported formats

| Format | Extensions |
|---|---|
| JPEG | `.jpg` `.jpeg` |
| PNG | `.png` |
| BMP | `.bmp` |
| GIF | `.gif` (including animated) |
| TIFF | `.tif` `.tiff` (including multi-page) |
| WebP | `.webp` |

> Formats depend on your ImageMagick install. Run `magick -list format` and check the format shows `rw` (read and write).

---

## How to use

1. Run `build\ascii.exe`
2. Pick an image in the file explorer
3. Pick where to save it, the default is next to the original as `name_ascii.ext`
4. Wait for it to draw, it prints which frame it is on
5. Open the output

Cancelling either window closes the program without creating anything.

---

## Building

### Requirements

- Windows 10 or 11
- [Visual Studio Build Tools](https://visualstudio.microsoft.com/downloads/) with the **Desktop development with C++** workload
- [ImageMagick 7](https://imagemagick.org/script/download.php#windows) (Q16-HDRI, 64-bit)
  - Tick **Install development headers and libraries for C and C++** in the installer

### Steps

1. Clone the repo
   ```
   git clone https://github.com/VirtualCl0wn/asciiConverter.git
   cd asciiConverter
   ```
2. Check the paths in `build.bat` match your installs
   - Visual Studio: the `vcvars64.bat` path
   - ImageMagick: the `include` and `lib` folders
3. Run
   ```
   build.bat
   ```
4. Make sure the ImageMagick install folder is on your `PATH`, or copy its DLLs next to `build\ascii.exe`

### build.bat

```bat
@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist build mkdir build
cl /nologo /EHsc /std:c++17 /MD /Zi /utf-8 ^
  /I "C:\Program Files\ImageMagick-7.1.2-Q16-HDRI\include" ^
  /I src /I src\createAscii /I src\fileDialog ^
  src\main.cpp src\createAscii\createAscii.cpp src\fileDialog\fileDialog.cpp ^
  /Fobuild\ /Fdbuild\ /Febuild\ascii.exe ^
  /link "/LIBPATH:C:\Program Files\ImageMagick-7.1.2-Q16-HDRI\lib" ^
  CORE_RL_Magick++_.lib CORE_RL_MagickCore_.lib CORE_RL_MagickWand_.lib ^
  ole32.lib uuid.lib shell32.lib
```

---

## How it works

1. **Read** - every frame of the image is read in, animations are rebuilt into full frames
2. **Scale** - the image is shrunk to 100 characters wide, and stretched 2x wide so the characters don't look squashed
3. **Map** - each pixel's brightness is worked out and matched to a character, from least filled to most filled:
   ```
    `^",:;Il!i~+_-?][}{1)(|\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$
   ```
4. **Draw** - each row of characters is drawn in white Consolas onto a black canvas
5. **Write** - the frames are saved in the same format as the input

---

## Settings

These are constants in the code, change them and rebuild.

| Setting | File | Default | What it does |
|---|---|---|---|
| `outputWidthChars` | `main.cpp` | `100` | How many characters wide the art is |
| `zoom` | `createAscii.cpp` | `2` | Horizontal stretch to keep the shape right |
| `charWidth` / `charHeight` | `createAscii.cpp` | `5` / `11` | Pixel space each character takes |
| `font` | `createAscii.cpp` | `consola.ttf` | Font used to draw (must be monospaced) |
| `fontSize` | `createAscii.cpp` | `9` | Font point size |
