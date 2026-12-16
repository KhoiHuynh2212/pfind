#pragma once 

#include<string>
#include<vector>
#include <fstream>
#include <cstring>
#include <cerrno>
#include <iostream>

struct Match {
    std::string path;
    int line;
    std::string text;
}; 

struct SearchResult {
    std::vector<Match> matches;
    std::string error;
}; 

SearchResult searchFile(const std::string& path, const std::string & literal);