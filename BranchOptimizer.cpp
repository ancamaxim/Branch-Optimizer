#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/MDBuilder.h"
#include "llvm/CodeGen/MachineFunctionPass.h"
#include "llvm/CodeGen/MachineBasicBlock.h"
#include "llvm/CodeGen/TargetRegisterInfo.h"
#include "llvm/Support/Alignment.h"

using namespace llvm;

namespace {
struct WeightBranchPass : public FunctionPass {
    static char ID;
    WeightBranchPass() : FunctionPass(ID) {}

    bool runOnFunction(Function &F) override {
        bool changed = false;

        /* iterates through every basic block in a function
        and searches for terminators */
        for (auto &BB : F) {
            auto *BI = dyn_cast<BranchInst>(BB.getTerminator());

            if (BI && BI->isConditional() && BI->getMetadata("hot")) {
                MDBuilder MDB(F.getContext());
                /* sets profiling metadata to branch weights */
                BI->setMetadata(LLVMContext::MD_prof, MDB.createBranchWeights(2000, 1));
                changed = true;
            }
        }

        return changed;
    }
};

struct AlignPass : MachineFunctionPass {
    static char ID;
    AlignPass() : MachineFunctionPass(ID) {}

    bool runOnMachineFunction(MachineFunction &MF) override {
        bool changed = false;

        for (auto &MBB : MF) {
            if (MBB.getSymbol()->getName().contains("hot")) {
                /* align this BB to a 32 bytes boundary */
                MBB.setAlignment(Align(32));
                changed = true;
            }
        }

        return changed;
    }
};
}

char WeightBranchPass::ID = 0;
static RegisterPass<WeightBranchPass> x("weight", "Branch Weighting Pass");

char AlignPass::ID = 0;
static RegisterPass<AlignPass> y("align", "Instruction Alignment Pass");
