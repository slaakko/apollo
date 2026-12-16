// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.interpreter;

import std;
import ps.context;
import ps.dictionary_stack;
import ps.graphics_state;
import ps.operand_stack;
import ps.scanner;
import ps.name_table;
import ps.vm;

export namespace ps {

class Interpreter
{
public:
    Interpreter(Context& context_);
    inline Context* GetContext() noexcept { return &context; }
    inline const Context* GetContext() const noexcept { return &context; }
    void Execute(const std::string& fileName);
private:
    Context& context;
    Scanner scanner;
    OperandStack operandStack;
    DictionaryStack dictionaryStack;
    GraphicsStateStack graphicsStateStack;
    LocalVm localVm;
    NameTable nameTable;
    std::unique_ptr<GraphicsState> graphicsState;
    void MakeTypes();
    void MakeSystemDictionary();
    void MakeGlobalDictionary();
    void MakeUserDictionary();
};

} // ps
