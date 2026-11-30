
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

    // 这里的 context 居然是没有定义的？
    // 只有一个声明
    llvm::LLVMContext context;

    // Module 的 建立其实是需要一个名称和上下文的，
    // 这里的关系是一个使用的关系 多对一
    auto M = std::make_unique<Module>("my_module", context);

    // 这里创建类型 其实是从上下文中 创建的
    // 而且返回值是指针
    llvm::Type* doublety = llvm::Type::getDoubleTy(context);

    llvm::FunctionType* ft = llvm::FunctionType::get(
        doublety,
        {doublety, doublety},
        false
    );

    // 函数体的定义 —— 函数声明、连接方式、名称、上下文？
    // 是 Module，因为 Fucntion 是在Module中的
    llvm::Function *F = llvm::Function::Create(
        ft,
        llvm::Function::ExternalLinkage,
        "add",
        *M
    );

    // 接下来是 函数的参数部分
    auto argit = F -> arg_begin();
    Value * A = &*argit++;
    Value * B = &*argit++;

    // 给两个变量分别命名
    A->setName("a");
    B->setName("b");

    // 创建基本块函数入口

    // 最后位置是一个指针？

    BasicBlock *Entry = 
        BasicBlock::Create(context, "entry", F);

    IRBuilder<> Builder(context);
    // 用 Builder 在context中进行传递
    // 设置插入点 （这是是在块前还是后）
    Builder.SetInsertPoint(Entry);

    // 这里其实就是生成的内部的instruction
    Value* sum = Builder.CreateFAdd(A, B, "sum");

    Builder.CreateRet(sum);

    if (verifyModule(*M, &errs())) {
        errs() << "Invalid module!\n";
        return 1;
    }

    M->print(outs(), nullptr);

    return 0;
}