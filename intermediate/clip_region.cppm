// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module;
#include <Windows.h>
#include <gdiplus.h>

export module intermediate.clip_region;

import std;
import ps;
import wing;
import intermediate.shape;

export namespace intermediate {

class ClipRegion 
{
public:
    ClipRegion(std::unique_ptr<wing::Region>&& region_);
    wing::Region* GetRegion() const noexcept { return region.get(); }
private:
    std::unique_ptr<wing::Region> region;
};

class ClipRegionShape : public Shape
{
public:
    ClipRegionShape(ClipRegion&& clipRegion_);
    void Draw(wing::Graphics* graphics, Page* page) override;
private:
    ClipRegion clipRegion;
};

class ClipSave : public Shape
{
public:
    void Draw(wing::Graphics* graphics, Page* page) override;
};

class ClipRestore : public Shape
{
public:
    void Draw(wing::Graphics* graphics, Page* page) override;
};

} // intermediate
