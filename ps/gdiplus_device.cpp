// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.gdiplus_device;

import ps.concrete_value;
import ps.context;
import ps.matrix;
import ps.op;
import ps.operand_stack;
import ps.scanner;

namespace ps {

GdiplusDevice::GdiplusDevice(Context& context_) : Device(context_)
{
    Context* context = GetContext();
    context->SetDevice(this);
    Array* defaultMatrix = context->GetDevice()->GetDefaultMatrix();
    Scale(1, -1, defaultMatrix, context, "defaultmatrix");
    Translate(0, -842, defaultMatrix, context, "defaultmatrix");
}

} // ps
