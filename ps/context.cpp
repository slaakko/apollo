// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.context;

namespace ps {

Context::Context() : 
    interpreter(nullptr), operandStack(nullptr), dictionaryStack(nullptr), localVm(nullptr), nameTable(nullptr), scanner(nullptr), device(nullptr),
    graphicsState(nullptr), graphicsStateStack(nullptr), clippingPathStack(nullptr), proc(0), pageReady(false), end(false)
{
}

} // ps
