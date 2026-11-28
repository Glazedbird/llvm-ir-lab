#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Verifier.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/IR/Dominators.h"

#include <memory>

using namespace llvm;

int main(void) {

    LLVMContext context;

    auto module = std::make_unique<Module>("my_module", context);

    Type* int32tp = llvm::Type::getInt32Ty(context);

    FunctionType* functy = FunctionType::get(
        int32tp,
        int32tp,
        false
    );

    Function* func = Function::Create(
        functy,
        Function::ExternalLinkage,
        "sum",
        *module
    );

    IRBuilder<> builder(context);

    BasicBlock* entry  = BasicBlock::Create(context, "entry", func);
    BasicBlock* loop   = BasicBlock::Create(context, "loop" , func);
    BasicBlock* body   = BasicBlock::Create(context, "body" , func);
    BasicBlock* exitBB = BasicBlock::Create(context, "exit" , func);
    Value* n = func->getArg(0);
    

    builder.SetInsertPoint(entry);
    builder.CreateBr(loop);


    // Loop
    builder.SetInsertPoint(loop);
    PHINode* pi_s = builder.CreatePHI(int32tp, 2, "s");
    PHINode* pi_i = builder.CreatePHI(int32tp, 2, "i");


    pi_s->addIncoming(
        ConstantInt::get(int32tp, 0), entry
    );
    pi_i->addIncoming(
        ConstantInt::get(int32tp, 0), entry
    );

    Value* tmp = builder.CreateICmpSLT(pi_i, n, "compare");
    builder.CreateCondBr( tmp, body, exitBB);

    // Body
    builder.SetInsertPoint(body);

    Value* next_s = builder.CreateAdd(
        pi_s,
        pi_i,
        "next_s"
    );

    Value * next_i = builder.CreateAdd(
        pi_i,
        ConstantInt::get(int32tp, 1),
        "next_i"
    );

    builder.CreateBr(loop);

    pi_s->addIncoming(next_s, body);
    pi_i->addIncoming(next_i, body);

    // Exit
    builder.SetInsertPoint(exitBB);;
    builder.CreateRet(pi_s);

    if (verifyModule(*module, &errs())) {
        errs() << "Invalid module!\n";
        return 1;
    }

    DominatorTree DT(*func);
    outs() << "loop dominates exit: "
        << DT.dominates(loop, exitBB)
        << "\n";

    outs() << "body dominates exit: "
        << DT.dominates(body, exitBB)
        << "\n";

    outs() << "body dominates loop: "
        << DT.dominates(body, loop)
        << "\n";

    outs() << "loop dominates body: "
        << DT.dominates(loop, body)
        << "\n";

    module->print(outs(), nullptr);

    return 0;

}