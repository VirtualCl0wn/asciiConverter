#pragma once
#include <Magick++.h>
#include <string>

char createASCII(const double &red, const double &green, const double &blue);

Magick::Image scaleToGrid(const Magick::Image& source, int targetWidth);

Magick::Image renderAscii(const Magick::Image& scaled);

