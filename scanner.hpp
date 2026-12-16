// scanner.hpp
#pragma once
#include <filesystem>
#include <functional>
#include <string>

void scanDir(const std::filesystem::path& dir,
             const std::function<void(const std::filesystem::path&)>& onFile,
             const std::function<void(const std::string&)>& onError);