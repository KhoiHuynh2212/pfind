#include <iostream>
#include <string>
#include "search.hpp"
#include "scanner.hpp"

namespace fs = std::filesystem;
std::error_code ec;
int main(int argc, char *argv[])
{

    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << "file name\n";
        return 2;
    }

    std::string path = argv[1];
    std::string literal = argv[2];

    if (path.empty())
    {
        std::cerr << "File name cannot be empty." << argv[1] << "\n";
        return 2;
    }

    if (literal.empty())
    {
        std::cerr << "Search term cannot be empty. \n";
        return 2;
    }

    bool hasError = false, found = false;

    auto onFile = [&](const fs::path &p)
    {
        SearchResult sr = searchFile(p.string(), literal);
        for (const Match& m : sr.matches)
        {
            std::cout << m.path << ":" << m.line << ":" << m.text << "\n";
            found = true;
        }

        if (sr.error.empty())
        {
            // std::cerr << "pfind: " << sr.error << "\n";
            hasError = true;
        }
    };

    auto onError = [&](const std::string & msg){

        std::cerr << "pfind: " + msg << "\n";
        hasError = true;
    };

    scanDir(path, onFile, onError);
    return hasError ? 2 : (found ? 0 : 1);
}