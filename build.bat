@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /EHsc /std:c++17 /MD /Zi ^
  /I "C:\Program Files\ImageMagick-7.1.2-Q16-HDRI\include" ^
  main.cpp createAScii/createAscii.cpp fileDialog/fileDialog.cpp /Feascii.exe ^
  /link "/LIBPATH:C:\Program Files\ImageMagick-7.1.2-Q16-HDRI\lib" ^
  CORE_RL_Magick++_.lib CORE_RL_MagickCore_.lib CORE_RL_MagickWand_.lib ole32.lib uuid.lib shell32.lib