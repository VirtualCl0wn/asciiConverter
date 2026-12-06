#pragma once
#include <string>

std::wstring openFileDialog();

std::wstring saveFileDialog(const std::wstring& suggestedPath);

std::string toUtf8(const std::wstring& widePath);