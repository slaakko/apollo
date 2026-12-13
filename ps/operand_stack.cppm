// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.operand_stack;

import std;
import ps.object;

export namespace ps {

class Context;

class OperandStack
{
public:
    OperandStack();
    void Push(std::unique_ptr<Object>&& object);
    std::unique_ptr<Object> Pop();
    void Dup();
    void Exch();
    void Copy(int n);
    void Index();
    void Roll();
    void Clear();
    void Count();
    inline bool IsEmpty() const noexcept { return objects.empty(); }
    const std::vector<std::unique_ptr<Object>>& Objects() const { return objects; }
    inline Context* GetContext() const noexcept { return context; }
    inline void SetContext(Context* context_) noexcept { context = context_; }
private:
    std::vector<std::unique_ptr<Object>> objects;
    Context* context;
};

} // ps
