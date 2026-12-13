// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

export module ps.context;

import std;

export namespace ps {

class OperandStack;
class DictionaryStack;
class LocalVm;
class NameTable;
class Scanner;

class Context
{
public:
    Context();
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
private:
    OperandStack* operandStack;
    DictionaryStack* dictionaryStack;
    LocalVm* localVm;
    NameTable* nameTable;
    Scanner* scanner;
    int proc;
};

} // ps
