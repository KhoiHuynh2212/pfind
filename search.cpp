#include "search.hpp"

SearchResult searchFile(const std::string &path, const std::string &literal)
{
    SearchResult results;
    std::ifstream infile(path);

    if (!infile)
    {
        results.error = "cannot open " + path + ": " + std::strerror(errno);
        return results;
    }

    if (literal.empty())
    {
        std::cerr << "pfind: empty string " << "\n";
    }

    std::string line;
    int lineNum = 0;
    while (std::getline(infile, line))
    {
        lineNum = lineNum + 1;
        if (line.find(literal) != std::string::npos)
        {
            results.matches.push_back({path, lineNum, line});
        }
    }

    if (infile.bad())
    {
        results.error = "Error reading " + path;
    }
    return results;
}