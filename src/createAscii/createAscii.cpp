#include "createAscii.h"
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;
using namespace Magick;

const int charWidth = 5;
const int charHeight = 11;
const double zoom = 2;
const string font = "C:/Windows/Fonts/consola.ttf";
const int fontSize = 9;

char createASCII(const double &red, const double &green, const double &blue){

    //Map of characters from least filled to most filled
    const string asciiMap= " `^\",:;Il!i~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";

    //Create brightness from avg using Luminosity to account for human perception
    double brightness = (0.21 * red + 0.72 * green + 0.07 * blue ) * 100;

    //Convert from 0-100 range to 0- num of char in asciiMap
    double oldRange = (100-0);
    double newRange = (asciiMap.length() - 1);
    double newValue = (((brightness - 0) * newRange) / oldRange) + 0;
    newValue = clamp<double>(newValue, 0, newRange);

    //Round to nearest integral value
    brightness = static_cast<size_t>(round((newValue)));

    //Assign char by brightness
    char asciiChar = asciiMap[brightness];

    return asciiChar;
}

Magick::Image scaleToGrid(const Magick::Image& source, int targetWidth) {
    Image scaled = source;

    if(scaled.alpha()){
        scaled.backgroundColor(Color("black"));
        scaled.alphaChannel(Magick::RemoveAlphaChannel);
    }

    double col = scaled.columns();
    double rows = scaled.rows();
    
    const auto tHeight = targetWidth*(rows / col);

    Geometry newArea(targetWidth*zoom, tHeight);

    newArea.aspect(true);

    scaled.zoom(newArea);

    return scaled;
}

Magick::Image renderAscii(const Magick::Image& scaled) {
    Image asciiCanvas(Geometry((scaled.columns() * charWidth), scaled.rows() * charHeight), Color("black"));

    vector<Drawable> text_draw_vector;

    //Set font
    text_draw_vector.push_back(
        DrawableFont(font));

    text_draw_vector.push_back(
        DrawablePointSize(fontSize));

    //Set font and background colour
    text_draw_vector.push_back( DrawableFillColor(Color("white")));

    //Loop through every pixel
    for (size_t pixelY = 0; pixelY < scaled.rows(); pixelY++ )
    {
        string tempString;
    
        for (size_t pixelX = 0; pixelX < scaled.columns() ; pixelX++)
        {
            ColorRGB colorHolder(scaled.pixelColor(pixelX, pixelY));
            char pixelChar = createASCII(colorHolder.red(), colorHolder.green(), colorHolder.blue());
                       
            tempString.push_back(pixelChar);
        }
         text_draw_vector.push_back( DrawableText(charWidth, (pixelY + 1) * charHeight, tempString)); 
    }

    asciiCanvas.draw(text_draw_vector);

    return asciiCanvas;
}