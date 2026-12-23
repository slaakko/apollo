// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module intermediate.shape;

import std;
import wing;

export namespace intermediate {

class Page;

class Shape
{
public:
    Shape();
    virtual ~Shape();
    virtual void Draw(wing::Graphics* graphics, Page* page) = 0;
};

} // intermediate
