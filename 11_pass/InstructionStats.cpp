
#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/IR/Dominators.h"
#include <map>
#include <string>

using namespace llvm;

// 在实际使用的过程中需要编译成为一个动态链接库，并且提供注册接口

    // 外部调用的接口
    // 原来是创建函数对象，现在是分析修改已有的函数对象

    // PreservedAnalyses 表示在 分析之后依旧 有效的结果


struct InstructionStatsPass 
    : public PassInfoMixin<InstructionStatsPass> {
        

public:
    PreservedAnalyses run (
        Function &F,
        FunctionAnalysisManager &FAM
    ) {
        unsigned BBCount = 0;
        unsigned InstCount = 0;

        std::map<std::string, unsigned> opcodemp;
        // 这里可能会有没有名字的块
        std::map<llvm::StringRef, unsigned> bbmp;


        for(BasicBlock &BB : F) {
            unsigned bbinstcount = 0;
            BBCount ++;
            for(Instruction &I : BB) {
                bbinstcount ++; 
                InstCount ++;
                opcodemp[I.getOpcodeName()] ++;

                if(I.getOpcode() == Instruction::Add) {
                    I.getOperand(0)->printAsOperand(errs(), false);
                    outs() << " ";
                    I.getOperand(1)->printAsOperand(errs(), false);
                    outs() << "\n";
                }

            }
            bbmp[BB.getName()] = bbinstcount;
        }
        
        for(auto& [a, b] : opcodemp) {
            outs() << "OpcodeName: " << a << "   " << "Counts: " << b << "\n";
        }

        for(auto& [a, b] : bbmp) {
            outs() << "BasicBlockName: " << a << "   " << "InstCounts: " << b << "\n";
        }

        errs() << "Function: " << F.getName() << "\n";
        errs() << "BasicBlocks: " << BBCount << "\n";
        errs() << "Instructions: " << InstCount << "\n";

        DominatorTree &DT = 
            FAM.getResult<DominatorTreeAnalysis>(F);

        DT.print(errs());

        return PreservedAnalyses::all();
    };
};


extern "C" LLVM_ATTRIBUTE_WEAK
PassPluginLibraryInfo llvmGetPassPluginInfo() {
    return {
        LLVM_PLUGIN_API_VERSION,
        "InstructionStats",
        LLVM_VERSION_STRING,

        [](PassBuilder &PB) {
            PB.registerPipelineParsingCallback(
                [](StringRef Name,
                   FunctionPassManager &FPM,
                   ArrayRef<PassBuilder::PipelineElement>) {

                    if (Name == "instruction-stats") {
                        FPM.addPass(InstructionStatsPass());
                        return true;
                    }

                    return false;
                }
            );
        }
    };
}
