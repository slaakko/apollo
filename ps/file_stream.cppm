// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.file_stream;

import std;
import ps.stream;

export namespace ps {

class FilePtr
{
public:
    FilePtr(std::FILE* file_) : file(file_) {}
    ~FilePtr() { if (file) std::fclose(file); }
    std::FILE* Get() const noexcept { return file; }
    operator bool() const noexcept { return file != nullptr; }
private:
    std::FILE* file;
};

class FileStream : public Stream
{
public:
    FileStream(const std::string& fileName_);
    std::uint8_t GetByte() override;
    bool Eof() noexcept override;
    std::string Name() const override { return fileName; }
private:
    std::string fileName;
    FilePtr file;
};

} // ps
