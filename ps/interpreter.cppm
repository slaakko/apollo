// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.interpreter;

import std;
import ps.context;
import ps.dictionary_stack;
import ps.file_stream;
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
    void SetFileName(const std::string& fileName_);
    void Execute(const std::string& fileName);
    void MakePage();
private:
    Context& context;
    OperandStack operandStack;
    DictionaryStack dictionaryStack;
    GraphicsStateStack graphicsStateStack;
    LocalVm localVm;
    NameTable nameTable;
    std::unique_ptr<GraphicsState> graphicsState;
    std::string fileName;
    std::unique_ptr<Scanner> scanner;
    std::unique_ptr<FileStream> stream;
    void MakeTypes();
    void MakeSystemDictionary();
    void MakeGlobalDictionary();
    void MakeUserDictionary();
};

} // ps
