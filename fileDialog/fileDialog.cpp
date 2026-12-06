#define NOMINMAX

#include <windows.h>
#include <shobjidl.h>
#include <filesystem>

#include "fileDialog.h"

using namespace std;

wstring openFileDialog(){

    wstring result;

    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    
    if(SUCCEEDED(hr)){

        IFileOpenDialog* dialog = nullptr;

        hr = CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog));

        if(SUCCEEDED(hr)){
            dialog->SetTitle(L"Select an image");

            const COMDLG_FILTERSPEC fileFilter[] = {
                {L"All supported images",	L"*.jpg;*.jpeg;*.png;*.bmp;*.gif;*.tif;*.tiff;*.webp"},
                {L"JPEG",	L"*.jpg;*.jpeg"},
                {L"PNG",	L"*.png"},
                {L"BMP",	L"*.bmp"},
                {L"GIF",	L"*.gif"},
                {L"TIFF",	L"*.tif;*.tiff"},
                {L"WebP",	L"*.webp" }
            };

            dialog->SetFileTypes(ARRAYSIZE(fileFilter), fileFilter);
            dialog->SetFileTypeIndex(1);

            FILEOPENDIALOGOPTIONS options = 0;
            if(SUCCEEDED(dialog->GetOptions(&options))){
                dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST);
            }
            
            hr = dialog->Show(nullptr);

            if(SUCCEEDED(hr)){
                IShellItem* item = nullptr;

                hr = dialog->GetResult(&item);

                if(SUCCEEDED(hr)){
                    PWSTR path = nullptr;

                    hr = item->GetDisplayName(SIGDN_FILESYSPATH, &path);

                    item->Release();

                    if(SUCCEEDED(hr)){
                        result = path;

                        CoTaskMemFree(path);
                    }
        
                }
        
            }
            dialog->Release();
        }

        CoUninitialize();
    }

    return result;

}

wstring saveFileDialog(const std::wstring& suggestedPath){

    wstring result;

    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    
    if(SUCCEEDED(hr)){

        IFileSaveDialog* dialog = nullptr;

        hr = CoCreateInstance(CLSID_FileSaveDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog));

        if(SUCCEEDED(hr)){
            dialog->SetTitle(L"Save ASCII image as");

            filesystem::path suggested(suggestedPath);
            wstring folder = suggested.parent_path().wstring();
            wstring fileName = suggested.filename().wstring();
            wstring extension = suggested.extension().wstring();

            wstring pattern = L"*" + extension;
            wstring typeName = L"Same format as input (" + pattern + L")";
            COMDLG_FILTERSPEC spec = { typeName.c_str(), pattern.c_str() };
            dialog->SetFileTypes(1, &spec);

            if(!extension.empty()){
                dialog->SetDefaultExtension(extension.substr(1).c_str());
            }

            dialog->SetFileName(fileName.c_str());

            IShellItem* folderItem = nullptr;

            HRESULT folderHr = SHCreateItemFromParsingName(folder.c_str(), nullptr, IID_PPV_ARGS(&folderItem));

            if(SUCCEEDED(folderHr)){
                dialog->SetFolder(folderItem);
                folderItem->Release();
            }

            FILEOPENDIALOGOPTIONS options = 0;

            if(SUCCEEDED(dialog->GetOptions(&options))){
                dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_OVERWRITEPROMPT | FOS_STRICTFILETYPES);
            }    

            hr = dialog->Show(nullptr);

            if(SUCCEEDED(hr)){
                IShellItem* item = nullptr;

                hr = dialog->GetResult(&item);

                if(SUCCEEDED(hr)){
                    PWSTR path = nullptr;

                    hr = item->GetDisplayName(SIGDN_FILESYSPATH, &path);

                    item->Release();

                    if(SUCCEEDED(hr)){
                        result = path;

                        CoTaskMemFree(path);
                    }
        
                }
        
            }
            dialog->Release();
        }

        CoUninitialize();
    }

    return result;

}

string toUtf8(const wstring& widePath){

    if(widePath.empty()){
        return string();
    }

    int size = WideCharToMultiByte(CP_UTF8, 0, widePath.data(), static_cast<int>(widePath.length()), nullptr, 0, nullptr, nullptr);

    if(size == 0){
        return string();
    }

    string result(size, '\0');

    WideCharToMultiByte(CP_UTF8, 0, widePath.data(), static_cast<int>(widePath.length()), result.data(), size, nullptr, nullptr);

    return result;
}
