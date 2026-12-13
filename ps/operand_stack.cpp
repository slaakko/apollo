// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.operand_stack;

import ps.context;
import ps.scanner;

namespace ps {

OperandStack::OperandStack()
{
}

void OperandStack::Push(std::unique_ptr<Object>&& object)
{
    objects.push_back(std::move(object));
}

std::unique_ptr<Object> OperandStack::Pop()
{
    if (objects.empty())
    {
        throw std::runtime_error("cannot pop: operand stack empty: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> top = std::move(objects.back());
    objects.pop_back();
    return top;
}

void OperandStack::Dup()
{
    if (objects.empty())
    {
        throw std::runtime_error("cannot dup: operand stack empty: " + context->GetScanner()->PositionStr());
    }
    Object* top = objects.back().get();
    Push(std::unique_ptr<Object>(top->Clone()));
}

void OperandStack::Exch()
{
    if (objects.size() < 2)
    {
        throw std::runtime_error("cannot exch: operand stack underflow: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> right = Pop();
    std::unique_ptr<Object> left = Pop();
    Push(std::move(right));
    Push(std::move(left));
}

void OperandStack::Copy(int n)
{
    if (n >= 0)
    {
        std::vector<std::unique_ptr<Object>> objects;
        objects.resize(n);
        for (int i = 0; i < n; ++i)
        {
            std::unique_ptr<Object> o = Pop();
            objects[n - i - 1] = std::move(o);
        }
        for (int i = 0; i < n; ++i)
        {
            Push(std::unique_ptr<Object>(objects[i]->Clone()));
        }
        for (int i = 0; i < n; ++i)
        {
            Push(std::move(objects[i]));
        }
    }
    else
    {
        throw std::runtime_error("cannot copy: integer argument not nonnegative (" + std::to_string(n) + "): " + context->GetScanner()->PositionStr());
    }
}

void OperandStack::Index()
{
    if (objects.empty())
    {
        throw std::runtime_error("cannot index: operand stack empty: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> no = Pop();
    switch (no->Kind())
    {
        case ObjectKind::integer:
        {
            Int* ni = static_cast<Int*>(no.get());
            int n = ni->GetValue();
            if (n >= 0)
            {
                int count = int(objects.size());
                int i = count - n - 1;
                if (i >= 0)
                {
                    Push(std::unique_ptr<Object>(objects[i]->Clone()));
                }
                else
                {
                    throw std::runtime_error("cannot index: stack underflow would occur (" + std::to_string(n) + ", " + std::to_string(count) + "): " + 
                        context->GetScanner()->PositionStr());
                }
            }
            else
            {
                throw std::runtime_error("cannot index: integer argument not nonnegative (" + std::to_string(n) + "): " + context->GetScanner()->PositionStr());
            }
            break;
        }
        default:
        {
            throw std::runtime_error("index not implemented for " + no->KindStr() + " object: " + context->GetScanner()->PositionStr());
        }
    }
}

void OperandStack::Roll()
{
    if (objects.size() < 2)
    {
        throw std::runtime_error("cannot roll: stack underflow would occur: " + context->GetScanner()->PositionStr());
    }
    std::unique_ptr<Object> jo = Pop();
    if (jo->IsInteger())
    {
        Int* ji = static_cast<Int*>(jo.get());
        int j = ji->GetValue();
        std::unique_ptr<Object> no = Pop();
        if (no->IsInteger())
        {
            Int* ni = static_cast<Int*>(no.get());
            int n = ni->GetValue();
            if (n >= 0)
            {
                if (objects.size() < n)
                {
                    throw std::runtime_error("cannot roll: stack underflow would occur (" + std::to_string(n) + ", " + std::to_string(int(objects.size())) + "): " +
                        context->GetScanner()->PositionStr());
                }
                if (j > 0)
                {
                    std::unique_ptr<Object> element = Pop();
                    objects.insert(objects.end() - (n - 1), std::move(element));
                }
                else if (j < 0)
                {
                    std::unique_ptr<Object> element = std::move(*(objects.end() - n));
                    objects.erase(objects.end() - n);
                    Push(std::move(element));
                }
            }
            else
            {
                throw std::runtime_error("cannot roll: integer argument not nonnegative (" + std::to_string(n) + "): " + context->GetScanner()->PositionStr());
            }
        }
        else
        {
            throw std::runtime_error("roll not implemented for " + no->KindStr() + " object: " + context->GetScanner()->PositionStr());
        }
    }
    else
    {
        throw std::runtime_error("roll not implemented for " + jo->KindStr() + " object: " + context->GetScanner()->PositionStr());
    }
}

void OperandStack::Clear()
{
    objects.clear();
}

void OperandStack::Count()
{
    Push(std::unique_ptr<Object>(new Int(int(objects.size()))));
}

} // ps
