// =================================
// Copyright (c) 2026 Seppo Laakko
// Distributed under the MIT license
// =================================

module ps.interpreter;

import ps.op;

namespace ps {

Interpreter::Interpreter(Context& context_) : context(context_)
{
    context.SetInterpreter(this);
    localVm.SetContext(&context);
    dictionaryStack.SetContext(&context);
    operandStack.SetContext(&context);
    context.SetOperandStack(&operandStack);
    context.SetDictionaryStack(&dictionaryStack);
    context.SetLocalVm(&localVm);
    context.SetNameTable(&nameTable);
    context.SetGraphicsStateStack(&graphicsStateStack);
    MakeTypes();
    MakeSystemDictionary();
    MakeGlobalDictionary();
    MakeUserDictionary();
}

void Interpreter::SetFileName(const std::string& fileName_)
{
    fileName = fileName_;
    stream.reset(new FileStream(fileName));
    scanner.reset(new Scanner());
    scanner->SetStream(stream.get());
    scanner->SetContext(&context);
}

void Interpreter::Execute(const std::string& fileName_)
{
    SetFileName(fileName_);
    graphicsState.reset(new GraphicsState(context));
    std::unique_ptr<Object> object = scanner->GetObject();
    while (object)
    {
        if (context.InProc())
        {
            if (object->IsEndProc(&context))
            {
                object->Execute(&context);
            }
            else
            {
                operandStack.Push(std::move(object));
            }
        }
        else if (object->IsLiteral())
        {
            operandStack.Push(std::move(object));
        }
        else
        {
            object->Execute(&context);
        }
        object = scanner->GetObject();
    }
}

void Interpreter::MakePage()
{
    if (!graphicsState)
    {
        graphicsState.reset(new GraphicsState(context));
    }
    std::unique_ptr<Object> object = scanner->GetObject();
    while (object)
    {
        if (context.InProc())
        {
            if (object->IsEndProc(&context))
            {
                object->Execute(&context);
            }
            else
            {
                operandStack.Push(std::move(object));
            }
        }
        else if (object->IsLiteral())
        {
            operandStack.Push(std::move(object));
        }
        else
        {
            object->Execute(&context);
        }
        if (context.PageReady())
        {
            context.ResetPageReady();
            return;
        }
        object = scanner->GetObject();
    }
    context.SetEnd();
}

void Interpreter::MakeTypes()
{
    nameTable.GetNameId(MakeStringRep("arraytype"));
    nameTable.GetNameId(MakeStringRep("booleantype"));
    nameTable.GetNameId(MakeStringRep("dicttype"));
    nameTable.GetNameId(MakeStringRep("filetype"));
    nameTable.GetNameId(MakeStringRep("fonttype"));
    nameTable.GetNameId(MakeStringRep("gstatetype"));
    nameTable.GetNameId(MakeStringRep("integertype"));
    nameTable.GetNameId(MakeStringRep("marktype"));
    nameTable.GetNameId(MakeStringRep("nametype"));
    nameTable.GetNameId(MakeStringRep("nulltype"));
    nameTable.GetNameId(MakeStringRep("operatortype"));
    nameTable.GetNameId(MakeStringRep("packedarraytype"));
    nameTable.GetNameId(MakeStringRep("realtype"));
    nameTable.GetNameId(MakeStringRep("savetype"));
    nameTable.GetNameId(MakeStringRep("stringtype"));
}

void Interpreter::MakeSystemDictionary()
{
    DictionaryValue* systemDictValue = localVm.MakeDictionaryValue();
    systemDictValue->SetName("systemdict");
    std::unique_ptr<Dictionary> systemDict(new Dictionary(systemDictValue));
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("pop")), &context)), std::unique_ptr<Object>(new Pop()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("exch")), &context)), std::unique_ptr<Object>(new Exch()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("dup")), &context)), std::unique_ptr<Object>(new Dup()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("copy")), &context)), std::unique_ptr<Object>(new Copy()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("array")), &context)), std::unique_ptr<Object>(new ArrayOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("aload")), &context)), std::unique_ptr<Object>(new ALoad()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("astore")), &context)), std::unique_ptr<Object>(new AStore()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("index")), &context)), std::unique_ptr<Object>(new Index()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("roll")), &context)), std::unique_ptr<Object>(new Roll()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("clear")), &context)), std::unique_ptr<Object>(new Clear()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("count")), &context)), std::unique_ptr<Object>(new Count()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("mark")), &context)), std::unique_ptr<Object>(new MarkOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("cleartomark")), &context)), 
        std::unique_ptr<Object>(new ClearToMark()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("counttomark")), &context)), 
        std::unique_ptr<Object>(new CountToMark()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("[")), &context)), std::unique_ptr<Object>(new LBracket()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("]")), &context)), std::unique_ptr<Object>(new RBracket()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("{")), &context)), std::unique_ptr<Object>(new LBrace()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("}")), &context)), std::unique_ptr<Object>(new RBrace()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("<<")), &context)), std::unique_ptr<Object>(new BeginDictionary()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep(">>")), &context)), std::unique_ptr<Object>(new EndDictionary()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("true")), &context)), std::unique_ptr<Object>(new Bool(true)), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("false")), &context)), std::unique_ptr<Object>(new Bool(false)), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("add")), &context)), std::unique_ptr<Object>(new Add()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("sub")), &context)), std::unique_ptr<Object>(new Sub()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("mul")), &context)), std::unique_ptr<Object>(new Mul()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("div")), &context)), std::unique_ptr<Object>(new Div()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("idiv")), &context)), std::unique_ptr<Object>(new IDiv()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("mod")), &context)), std::unique_ptr<Object>(new Mod()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("abs")), &context)), std::unique_ptr<Object>(new Abs()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("neg")), &context)), std::unique_ptr<Object>(new Neg()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("ceiling")), &context)), std::unique_ptr<Object>(new Ceiling()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("floor")), &context)), std::unique_ptr<Object>(new Floor()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("round")), &context)), std::unique_ptr<Object>(new Round()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("truncate")), &context)), std::unique_ptr<Object>(new Truncate()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("sqrt")), &context)), std::unique_ptr<Object>(new Sqrt()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("atan")), &context)), std::unique_ptr<Object>(new ATan()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("cos")), &context)), std::unique_ptr<Object>(new Cos()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("sin")), &context)), std::unique_ptr<Object>(new Sin()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("exp")), &context)), std::unique_ptr<Object>(new Exp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("ln")), &context)), std::unique_ptr<Object>(new Ln()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("log")), &context)), std::unique_ptr<Object>(new Log()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("rand")), &context)), std::unique_ptr<Object>(new Rand()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("srand")), &context)), std::unique_ptr<Object>(new SRand()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("rrand")), &context)), std::unique_ptr<Object>(new RRand()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("def")), &context)), std::unique_ptr<Object>(new Def()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("undef")), &context)), std::unique_ptr<Object>(new Undef()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("known")), &context)), std::unique_ptr<Object>(new Known()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("where")), &context)), std::unique_ptr<Object>(new Where()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("get")), &context)), std::unique_ptr<Object>(new Get()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("put")), &context)), std::unique_ptr<Object>(new Put()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("length")), &context)), std::unique_ptr<Object>(new Length()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("maxlength")), &context)), std::unique_ptr<Object>(new MaxLength()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("string")), &context)), std::unique_ptr<Object>(new StringOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("eq")), &context)), std::unique_ptr<Object>(new Eq()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("ne")), &context)), std::unique_ptr<Object>(new Ne()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("lt")), &context)), std::unique_ptr<Object>(new Lt()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("gt")), &context)), std::unique_ptr<Object>(new Gt()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("le")), &context)), std::unique_ptr<Object>(new Le()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("ge")), &context)), std::unique_ptr<Object>(new Ge()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("and")), &context)), std::unique_ptr<Object>(new And()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("not")), &context)), std::unique_ptr<Object>(new Not()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("or")), &context)), std::unique_ptr<Object>(new Or()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("xor")), &context)), std::unique_ptr<Object>(new Xor()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("bitshift")), &context)), std::unique_ptr<Object>(new Bitshift()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("begin")), &context)), std::unique_ptr<Object>(new Begin()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("end")), &context)), std::unique_ptr<Object>(new End()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("load")), &context)), std::unique_ptr<Object>(new Load()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("store")), &context)), std::unique_ptr<Object>(new Store()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("dict")), &context)), std::unique_ptr<Object>(new Dict()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("currentdict")), &context)), 
        std::unique_ptr<Object>(new CurrentDict()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("systemdict")), &context)), 
        std::unique_ptr<Object>(new SystemDict()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("globaldict")), &context)), 
        std::unique_ptr<Object>(new GlobalDict()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("userdict")), &context)), 
        std::unique_ptr<Object>(new UserDict()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("countdictstack")), &context)), 
        std::unique_ptr<Object>(new CountDictStack()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("cleardictstack")), &context)), 
        std::unique_ptr<Object>(new ClearDictStack()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("getinterval")), &context)), 
        std::unique_ptr<Object>(new GetInterval()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("putinterval")), &context)), 
        std::unique_ptr<Object>(new PutInterval()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("type")), &context)), std::unique_ptr<Object>(new Type()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("token")), &context)), std::unique_ptr<Object>(new TokenOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("cvi")), &context)), std::unique_ptr<Object>(new Cvi()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("cvr")), &context)), std::unique_ptr<Object>(new Cvr()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("cvs")), &context)), std::unique_ptr<Object>(new Cvs()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("matrix")), &context)), std::unique_ptr<Object>(new Matrix()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("identmatrix")), &context)), 
        std::unique_ptr<Object>(new IdentMatrix()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("defaultmatrix")), &context)),
        std::unique_ptr<Object>(new DefaultMatrix()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("currentmatrix")), &context)),
        std::unique_ptr<Object>(new CurrentMatrix()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("initmatrix")), &context)),
        std::unique_ptr<Object>(new InitMatrix()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("setmatrix")), &context)),
        std::unique_ptr<Object>(new SetMatrixOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("concat")), &context)), std::unique_ptr<Object>(new Concat()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("transform")), &context)), std::unique_ptr<Object>(new TransformOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("translate")), &context)), std::unique_ptr<Object>(new TranslateOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("scale")), &context)), std::unique_ptr<Object>(new ScaleOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("rotate")), &context)), std::unique_ptr<Object>(new RotateOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("null")), &context)), std::unique_ptr<Object>(new NullOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("gsave")), &context)), std::unique_ptr<Object>(new GSave()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("grestore")), &context)), std::unique_ptr<Object>(new GRestore()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("clipsave")), &context)), std::unique_ptr<Object>(new ClipSave()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("cliprestore")), &context)), 
        std::unique_ptr<Object>(new ClipRestore()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("newpath")), &context)), std::unique_ptr<Object>(new NewPath()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("moveto")), &context)), std::unique_ptr<Object>(new MoveTo()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("rmoveto")), &context)), std::unique_ptr<Object>(new RMoveTo()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("lineto")), &context)), std::unique_ptr<Object>(new LineTo()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("rlineto")), &context)), std::unique_ptr<Object>(new RLineTo()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("arc")), &context)), std::unique_ptr<Object>(new ArcOp()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("arcn")), &context)), std::unique_ptr<Object>(new ArcN()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("arct")), &context)), std::unique_ptr<Object>(new ArcT()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("arcto")), &context)), std::unique_ptr<Object>(new ArcTo()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("closepath")), &context)), std::unique_ptr<Object>(new ClosePath()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("stroke")), &context)), std::unique_ptr<Object>(new Stroke()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("fill")), &context)), std::unique_ptr<Object>(new Fill()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("clip")), &context)), std::unique_ptr<Object>(new Clip()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("setlinewidth")), &context)), 
        std::unique_ptr<Object>(new SetLineWidth()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("setrgbcolor")), &context)), 
        std::unique_ptr<Object>(new SetRbgColor()), &context);
    systemDictValue->Def(std::unique_ptr<Object>(new Name(nameTable.GetNameId(MakeStringRep("setgray")), &context)),
        std::unique_ptr<Object>(new SetGray()), &context);
    systemDictValue->SetReadOnly();
    dictionaryStack.PushDictionary(std::move(systemDict));
}

void Interpreter::MakeGlobalDictionary()
{
    DictionaryValue* globalDictValue = localVm.MakeDictionaryValue();
    globalDictValue->SetName("globaldict");
    std::unique_ptr<Dictionary> globalDict(new Dictionary(globalDictValue));
    dictionaryStack.PushDictionary(std::move(globalDict));
}

void Interpreter::MakeUserDictionary()
{
    DictionaryValue* userDictValue = localVm.MakeDictionaryValue();
    userDictValue->SetName("userdict");
    std::unique_ptr<Dictionary> userDict(new Dictionary(userDictValue));
    dictionaryStack.PushDictionary(std::move(userDict));
}

} // ps
