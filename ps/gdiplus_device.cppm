// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.gdiplus_device;

import std;
import ps.device;

export namespace ps {

class GdiplusDevice : public Device
{
public:
    GdiplusDevice(Context& context_);
};

} // ps
