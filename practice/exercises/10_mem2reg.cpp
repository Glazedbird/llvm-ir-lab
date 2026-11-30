#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Type.h"
#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/Verifier.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/IR/Dominators.h"
#include "llvm/Transforms/Utils/PromoteMemToReg.h"

#include "llvm/ADT/SmallVector.h"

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

    BasicBlock* entryBB = BasicBlock::Create(context, "entry", func);
    BasicBlock* loopBB  = BasicBlock::Create(context, "loop" , func);
    BasicBlock* bodyBB  = BasicBlock::Create(context, "body" , func);
    BasicBlock* exitBB  = BasicBlock::Create(context, "exit" , func);
    Value* n = func->getArg(0);
    IRBuilder<> builder(context);

    builder.SetInsertPoint(entryBB);

    AllocaInst* s = builder.CreateAlloca(
        int32tp, nullptr, "s"
    );
    builder.CreateStore(ConstantInt::get(int32tp, 0), s);
    AllocaInst* i = builder.CreateAlloca(
        int32tp, nullptr, "i"
    );
    builder.CreateStore(ConstantInt::get(int32tp, 0), i);
    builder.CreateBr(loopBB);

    builder.SetInsertPoint(loopBB);
    Value* i_value = builder.CreateLoad(int32tp, i, "i");

    Value* tmp = builder.CreateICmpSLT(i_value, n, "compare");
    builder.CreateCondBr(tmp, bodyBB, exitBB);
    
    builder.SetInsertPoint(bodyBB);
    Value* s_value1 = builder.CreateLoad(
        int32tp, s, "s"
    );
    Value* i_value1 = builder.CreateLoad(
        int32tp, i, "i"
    );

    s_value1 = builder.CreateAdd(
        s_value1, i_value1, "s_value1"
    );
    builder.CreateStore(s_value1, s)->setVolatile(true);


    i_value1 = builder.CreateAdd(
        i_value1, ConstantInt::get(int32tp, 1), "i_next"
    );


    builder.CreateStore(i_value1, i);
    builder.CreateBr(loopBB);

    builder.SetInsertPoint(exitBB);
    builder.CreateRet(builder.CreateLoad(
        int32tp, s, "s"
    ));

    if (verifyModule(*module, &errs())) {
        errs() << "Invalid module!\n";
        return 1;
    }

    // outs() << "s promotable: "
    //    << isAllocaPromotable(s) << "\n";

    // outs() << "i promotable: "
    //     << isAllocaPromotable(i) << "\n";

    outs() << "========== Before Mem2Reg ==========\n";
    module -> print(outs(), nullptr);

    // LLVM 提供的小型动态数组
    SmallVector<AllocaInst*, 8>  Allocas;
    for(Instruction& I : *entryBB) {
        // 这个是用来判断对象是否属于 AllocaInst 的
        if(auto* AI = dyn_cast<AllocaInst>(&I)) {
            if(isAllocaPromotable(AI)) {
                Allocas.push_back(AI);
            }
        }
    }

    outs() << "Promotable allocas: "
       << Allocas.size() << "\n";

    DominatorTree DT(*func);

    PromoteMemToReg(Allocas, DT);

    if (verifyModule(*module, &errs())) {
        errs() << "Invalid optimized module!\n";
        return 1;
    }

    outs() << "========== After Mem2Reg ==========\n";

    module->print(outs(), nullptr);

    return 0;
}