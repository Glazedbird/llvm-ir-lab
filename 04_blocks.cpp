#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Verifier.h"
#include "llvm/Support/raw_ostream.h"

#include <memory>

using namespace llvm;

int main(void) {

    LLVMContext context;

    auto module = std::make_unique<Module>("my_module", context);

    Type* doublety = llvm::Type::getDoubleTy(context);

    FunctionType* functy = FunctionType::get(
        doublety,
        {doublety, doublety},
        false
    );

    Function* func = Function::Create(
        functy,
        Function::ExternalLinkage,
        "max",
        *module
    );

    BasicBlock* entry   = BasicBlock::Create(context, "entry", func);
    BasicBlock* thenBB  = BasicBlock::Create(context, "then",  func);
    BasicBlock* elseBB  = BasicBlock::Create(context, "else",  func);
    BasicBlock* mergeBB = BasicBlock::Create(context, "merge", func);

    IRBuilder<> builder(context);
    
    auto arg_iter = func -> arg_begin();
    Value* a = &*arg_iter ++;
    Value* b = &*arg_iter ++;

    builder.SetInsertPoint(entry);
    Value* tmp = builder.CreateFCmpULE(a, b, "fcompare");
    
    // 这个时候插入点在哪里？
    // 这个其实是 一条指令 instruction ？
    builder.CreateCondBr(tmp, thenBB, elseBB);
    builder.SetInsertPoint(thenBB);
    // 这里是在交代跳转位置
    builder.CreateBr(mergeBB);

    builder.SetInsertPoint(elseBB);
    // 这里是在交代跳转位置
    builder.CreateBr(mergeBB);
    
    builder.SetInsertPoint(mergeBB);
    // 创建PHI节点
    PHINode* result = builder.CreatePHI(
        doublety, 2, "results"
    );

    // 最后 这里再进行了一次连边 
    // PHI 节点这里又增加incomming
    // 但是这里有个问题？
    // 明明已经再elseBB和thenBB中交代了跳转的位置，为什么这里还要再增加一次Incoming？
    result->addIncoming(a, thenBB);
    result->addIncoming(b, elseBB);

    builder.CreateRet(result);

    if (verifyModule(*module, &errs())) {
        errs() << "Invalid module!\n";
        return 1;
    }

    module->print(outs(), nullptr);

    return 0;

}

// 最终结果是这样的，是不是then 和 else 根本就没必要写进来
// 他们什么事情都没有做

// ; ModuleID = 'my_module'
// source_filename = "my_module"

// define double @max(double %0, double %1) {
// entry:
//   %fcompare = fcmp ule double %0, %1
//   br i1 %fcompare, label %then, label %else

// then:                                             ; preds = %entry
//   br label %merge

// else:                                             ; preds = %entry
//   br label %merge

// merge:                                            ; preds = %else, %then
//   %results = phi double [ %0, %then ], [ %1, %else ]
//   ret double %results
// }