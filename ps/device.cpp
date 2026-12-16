// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.device;

import ps.context;
import ps.op;
import ps.operand_stack;
import ps.scanner;

namespace ps {

Device::Device(Context& context_) : context(context_)
{
    Matrix matrix;
    matrix.Execute(&context);
    std::unique_ptr<Object> object = context.GetOperandStack()->Pop();
    if (object->IsArray())
    {
        std::unique_ptr<Array> array = std::unique_ptr<Array>(static_cast<Array*>(object.release()));
        SetDefaultMatrix(std::move(array));
    }
    else
    {
        throw std::runtime_error("array expected: " + context.GetScanner()->PositionStr());
    }
}

void Device::SetDefaultMatrix(std::unique_ptr<Array>&& defaultMatrix_)
{
    defaultMatrix = std::move(defaultMatrix_);
}

Device::~Device()
{
}

} // ps
