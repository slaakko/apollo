// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module intermediate.clip_region;

import intermediate.page;

namespace intermediate {

ClipRegion::ClipRegion(std::unique_ptr<wing::Region>&& region_) : region(std::move(region_))
{
}

ClipRegionShape::ClipRegionShape(ClipRegion&& clipRegion_) : clipRegion(std::move(clipRegion_))
{
}

void ClipRegionShape::Draw(wing::Graphics* graphics, Page* page)
{
    wing::CheckGraphicsStatus(graphics->SetClip(clipRegion.GetRegion(), Gdiplus::CombineMode::CombineModeIntersect));
}

void ClipSave::Draw(wing::Graphics* graphics, Page* page)
{
    std::unique_ptr<wing::Region> region(new wing::Region());
    wing::CheckGraphicsStatus(graphics->GetClip(region.get()));
    page->PushRegion(std::move(region));
}

void ClipRestore::Draw(wing::Graphics* graphics, Page* page)
{
    std::unique_ptr<wing::Region> region = page->PopRegion();
    wing::CheckGraphicsStatus(graphics->SetClip(region.get()));
}

} // intermediate
