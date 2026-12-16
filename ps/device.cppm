// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.device;

import std;
import ps.graphics;
import ps.object;

export namespace ps {

class Device
{
public:
    Device(Context& context);
    virtual ~Device();
    inline Context* GetContext() noexcept { return &context; }
    inline const Context* GetContext() const noexcept { return &context; }
    void SetDefaultMatrix(std::unique_ptr<Array>&& defaultMatrix_);
    Array* GetDefaultMatrix() const noexcept { return defaultMatrix.get(); }
    inline Graphics* GetGraphics() const noexcept { return graphics; }
    inline void SetGraphics(Graphics* graphics_) noexcept { graphics = graphics_; }
private:
    Context& context;
    std::unique_ptr<Array> defaultMatrix;
    Graphics* graphics;
};

} // ps
