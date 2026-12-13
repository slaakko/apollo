// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module;
#include <errno.h>
#include <stdio.h>

module ps.file_stream;

import ps.token;

namespace ps {

FileStream::FileStream(const std::string& fileName_) : fileName(fileName_), file(std::fopen(fileName.c_str(), "r"))
{
    if (!file)
    {
        std::string msg = "could not open file " + fileName + ": " + std::strerror(errno);
        throw std::runtime_error(msg);
    }
}

std::uint8_t FileStream::GetByte() 
{
    int x = std::fgetc(file.Get());
    if (x != EOF)
    {
        return std::uint8_t(x);
    }
    else
    {
        if (std::ferror(file.Get()))
        {
            std::string msg = "could not read file " + fileName + ": " + std::strerror(errno);
            throw std::runtime_error(msg);
        }
        else
        {
            return nul;
        }
    }
}

bool FileStream::Eof() noexcept
{
    return std::feof(file.Get());
}

} // ps
