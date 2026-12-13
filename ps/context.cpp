// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.context;

namespace ps {

Context::Context() : operandStack(nullptr), dictionaryStack(nullptr), localVm(nullptr), nameTable(nullptr), scanner(nullptr), proc(0)
{
}

} // ps
