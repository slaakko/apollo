// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.graphics_state;

import ps.context;
import ps.concrete_value;
import ps.device;
import ps.matrix;
import ps.op;
import ps.operand_stack;
import ps.scanner;

namespace ps {

GState::GState() : a(), b(), c(), d(), tx(), ty(), currentPointDefined(false), currentPoint(), lineWidth(), lineCap(), lineJoin(), miterLimit(), currentPath()
{
}

GraphicsState::GraphicsState(Context& context_) : 
    context(context_), currentPointDefined(false), currentPoint(Point()), lineWidth(1.0f), lineCap(LineCap::butt), lineJoin(LineJoin::miter), miterLimit(10.0f),
    color(0.0f, 0.0f, 0.0f)
{
    context.SetGraphicsState(this);
    Device* device = context.GetDevice();
    if (device)
    {
        Matrix matrix;
        matrix.Execute(&context);
        std::unique_ptr<Object> object = context.GetOperandStack()->Pop();
        if (object->IsArray())
        {
            std::unique_ptr<Array> array = std::unique_ptr<Array>(static_cast<Array*>(object.release()));
            device->GetDefaultMatrix()->GetValue()->Copy(array.get(), &context);
            ctm = std::move(array);
            context.GetOperandStack()->Pop();
        }
        else
        {
            throw std::runtime_error("array expected");
        }
    }
    else
    {
        throw std::runtime_error("device not set");
    }
}

void GraphicsState::SetCtm(Array* ctm_)
{
    ctm_->GetValue()->Copy(ctm.get(), &context);
    context.GetOperandStack()->Pop();
}

GState GraphicsState::GetGState() 
{
    GState gstate;
    GetMatrix(ctm.get(), gstate.a, gstate.b, gstate.c, gstate.d, gstate.tx, gstate.ty, &context, "gsave");
    gstate.currentPointDefined = currentPointDefined;
    gstate.currentPoint = currentPoint;
    gstate.lineWidth = lineWidth;
    gstate.lineCap = lineCap;
    gstate.lineJoin = lineJoin;
    gstate.miterLimit = miterLimit;
    gstate.currentPath = std::move(currentPath);
    return gstate;
}

void GraphicsState::SetGState(GState&& gstate)
{
    SetMatrix(ctm.get(), gstate.a, gstate.b, gstate.c, gstate.d, gstate.tx, gstate.ty, &context, "grestore");
    currentPointDefined = gstate.currentPointDefined;
    currentPoint = gstate.currentPoint;
    lineWidth = gstate.lineWidth;
    lineCap = gstate.lineCap;
    lineJoin = gstate.lineJoin;
    miterLimit = gstate.miterLimit;
    currentPath = std::move(gstate.currentPath);
}

void GraphicsState::SetCurrentPath(Path&& currentPath_)
{
    currentPath = std::move(currentPath_);
    currentPointDefined = false;
}

void GraphicsState::SetCurrentPoint(Point pt)
{
    currentPoint = pt;
    currentPointDefined = true;
}

Point GraphicsState::CurrentPoint(Context* context, const std::string& opName)
{
    if (currentPointDefined)
    {
        return currentPoint;
    }
    else
    {
        throw std::runtime_error(opName + ": no current point: " + context->GetScanner()->PositionStr());
    }
}

void GraphicsState::NewPath()
{
    currentPath = Path();
}

GraphicsStateStack::GraphicsStateStack()
{
}

void GraphicsStateStack::Push(GState&& gstate)
{
    stack.push_back(std::move(gstate));
}

GState GraphicsStateStack::Pop(Context* context)
{
    if (stack.empty())
    {
        throw std::runtime_error("grestore: graphics state stack underflow: " + context->GetScanner()->PositionStr());
    }
    GState gstate = std::move(stack.back());
    stack.pop_back();
    return gstate;
}

} // ps
