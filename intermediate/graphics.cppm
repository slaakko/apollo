// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module intermediate.graphics;

import std;
import ps;
import wing;

export namespace intermediate {

class Graphics : public ps::Graphics
{
public:
    Graphics(wing::Graphics* gdiplusGraphics_);
    void DrawPath(ps::Path* path) override;
private:
    wing::Graphics* gdiplusGraphics;
};

} // intermediate
