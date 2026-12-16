#include "scanner.hpp"

namespace fs = std::filesystem;

void scanDir(const fs::path &dir, const std::function<void(const fs::path &)> &onFile,
             const std::function<void(const std::string &)> &onError)
{
    std::error_code ec;
    fs::directory_iterator it(dir, ec);

    if (ec)
    {
        onError(dir.string() + ":" + ec.message());
        return;
    }

    fs::directory_iterator end;
    while (it != end)
    {
        std::error_code sec;
        fs::file_status st = it->symlink_status(sec);

        if (sec)
        {
            onError(it->path().string() + ":" + sec.message());
        }
        else if (fs::is_regular_file(st))
        {
            onFile(it->path());
        }
        else if (fs::is_directory(st))
        {
            scanDir(it->path(), onFile, onError);
        }

        it.increment(ec);

        if(ec) {
            onError(dir.string() + ":" + ec.message());
            break;
        }
    }
}
