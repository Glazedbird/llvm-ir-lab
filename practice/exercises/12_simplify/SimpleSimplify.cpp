#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/Constants.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"

using namespace llvm;

struct SimpleSimplifyPass
    : public PassInfoMixin<SimpleSimplifyPass> {

    PreservedAnalyses run(
        Function &F,
        FunctionAnalysisManager &FAM
    ) {
        bool Changed = false;

        for(BasicBlock &BB : F) {
            for(auto It = BB.begin();
                It != BB.end();) {
                    Instruction &I = *It ++;
                    // 这里只对 加法进行了 选择
                    if( I.getOpcode() == Instruction::Add) {

                        // 拿到指令操作数
                        Value* LHS = I.getOperand(0);
                        Value* RHS = I.getOperand(1);

                        // 加法要支持交换律
                        auto* B = dyn_cast<ConstantInt>(LHS);
                        auto* C = dyn_cast<ConstantInt>(RHS);
                        
                        // 先保证 C 不是
                        if(B && B->isZero()) {
                            I.replaceAllUsesWith(B);

                        }
                            

                        if(!C || !C->isZero())
                            continue;

                        // 否则修改
                        
                        I.replaceAllUsesWith(LHS);
                        I.eraseFromParent();
                        errs() << "Simplifying: ";
                        I.print(errs());
                        errs() << "\n";

                        Changed = true;
                    }
                    // 这里明明只是一个指令对象，为什么可以判断他是不是整数？
                    // 这里是判断指令的结果 而不是
                    // if(!I.getType()->isIntegerTy())
                    //     continue;

                    

                    // 如果转换失败有可能是 nullptr
                    // 只对 右操作数 检测


                    

                }

                if (Changed)
                    return PreservedAnalyses::none();

                return PreservedAnalyses::all();
        }

    }

};

extern "C" LLVM_ATTRIBUTE_WEAK
PassPluginLibraryInfo llvmGetPassPluginInfo() {
    return {
        LLVM_PLUGIN_API_VERSION,
        "SimpleSimplify",
        LLVM_VERSION_STRING,

        [](PassBuilder &PB) {
            PB.registerPipelineParsingCallback(
                [](StringRef Name,
                   FunctionPassManager &FPM,
                   ArrayRef<PassBuilder::PipelineElement>) {

                    if (Name == "simple-simplify") {
                        FPM.addPass(SimpleSimplifyPass());
                        return true;
                    }

                    return false;
                }
            );
        }
    };
}