// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.context;

import std;

export namespace ps {

class Interpreter;
class OperandStack;
class DictionaryStack;
class LocalVm;
class NameTable;
class Scanner;
class Device;
class GraphicsState;
class GraphicsStateStack;

class Context
{
public:
    Context();
    inline Interpreter* GetInterpreter() const noexcept { return interpreter; }
    inline void SetInterpreter(Interpreter* interpreter_) { interpreter = interpreter_; }
    inline OperandStack* GetOperandStack() const noexcept { return operandStack; }
    inline void SetOperandStack(OperandStack* operandStack_) { operandStack = operandStack_; }
    inline DictionaryStack* GetDictionaryStack() const noexcept { return dictionaryStack; }
    inline void SetDictionaryStack(DictionaryStack* dictionaryStack_) noexcept { dictionaryStack = dictionaryStack_; }
    inline LocalVm* GetLocalVm() const noexcept { return localVm; }
    inline void SetLocalVm(LocalVm* localVm_) { localVm = localVm_; }
    inline NameTable* GetNameTable() const noexcept { return nameTable; }
    inline void SetNameTable(NameTable* nameTable_) { nameTable = nameTable_; }
    inline Scanner* GetScanner() const noexcept { return scanner; }
    inline void SetScanner(Scanner* scanner_) { scanner = scanner_; }
    inline void IncProc() noexcept { ++proc; }
    inline void DecProc() noexcept { --proc; }
    inline bool InProc() const noexcept { return proc > 0; }
    inline void SetDevice(Device* device_) noexcept { device = device_; }
    inline Device* GetDevice() const noexcept { return device; }
    inline void SetGraphicsState(GraphicsState* graphicsState_) noexcept { graphicsState = graphicsState_; }
    inline GraphicsState* GetGraphicsState() const noexcept { return graphicsState; }
    inline void SetGraphicsStateStack(GraphicsStateStack* graphicsStateStack_) noexcept { graphicsStateStack = graphicsStateStack_; }
    inline GraphicsStateStack* GetGraphicsStateStack() const noexcept { return graphicsStateStack; }
private:
    Interpreter* interpreter;
    OperandStack* operandStack;
    DictionaryStack* dictionaryStack;
    LocalVm* localVm;
    NameTable* nameTable;
    Scanner* scanner;
    Device* device;
    GraphicsState* graphicsState;
    GraphicsStateStack* graphicsStateStack;
    int proc;
};

} // ps
