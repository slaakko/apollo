// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module intermediate.path_maker;

import std;
import ps;
import intermediate.path;

export namespace intermediate {

class PathMaker : public ps::PathMaker
{
public:
    PathMaker();
    std::unique_ptr<Path> GetPath() { return std::move(path); }
    void BeginVisit(ps::Path& psPath) override;
    void Visit(ps::Line& line) override;
    void Visit(ps::Arc& arc) override;
private:
    std::unique_ptr<Path> path;
};

} // intermediate
