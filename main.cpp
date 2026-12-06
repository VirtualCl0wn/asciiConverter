#include <iostream>
#include <filesystem>

#include "createAscii/createAscii.h"
#include "fileDialog/fileDialog.h"

using namespace std;
using namespace Magick;

int main(int argc, char** argv) {
    // Must be called once before using any other Magick++ function
    Magick::InitializeMagick(*argv);

    wstring filePath = openFileDialog();
    if(filePath.empty()){
        cout << "No file selected" << endl;

        return 0;
    }

    wcout << filePath << endl;

    const int outputWidthChars = 100;

    vector<Image> frames;
    vector<Image> fullFrames;

    //Read file
    try{
        readImages(&frames, toUtf8(filePath));
        coalesceImages(&fullFrames, frames.begin(), frames.end());
    }
    catch(Error& readError){
        cout << "A Magick++ error occured: " << readError.what() << endl;
        return 1;
    }

    const string inputFormat = fullFrames[0].magick();

    filesystem::path inputPath(filePath);
    filesystem::path outputPath = inputPath.parent_path() / (inputPath.stem().wstring() + L"_ascii" + inputPath.extension().wstring());

    wstring savePath = saveFileDialog(outputPath.wstring());

    if(savePath.empty()){
        cout << "Save cancelled" << endl;

        return 0;
    }

    outputPath = savePath;
    
    vector<Image> asciiFrames;
    for(size_t index = 0; index < fullFrames.size(); index++){
        cout << "Frame " << index + 1 << " of " << fullFrames.size() << endl;

        Image scaled = scaleToGrid(fullFrames[index], outputWidthChars);

        Image renderedFrame = renderAscii(scaled);

        renderedFrame.animationDelay(fullFrames[index].animationDelay());

        renderedFrame.magick(inputFormat);
        renderedFrame.quality(95);

        asciiFrames.push_back(renderedFrame);

    }

    if(!asciiFrames.empty()){
        asciiFrames[0].animationIterations(fullFrames[0].animationIterations());
    }

    cout << "Writing to image" << endl;

    try{
        writeImages(asciiFrames.begin(), asciiFrames.end(), toUtf8(outputPath.wstring()), true);
    }
    catch(Error& writeError){
        cout << "A Magick++ error occured: " << writeError.what() << endl;
        return 1;
    }

    wcout << "Image created: " << outputPath.wstring() << endl;

    return 0;
}