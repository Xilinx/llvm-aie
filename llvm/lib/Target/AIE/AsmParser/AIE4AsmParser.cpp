//===-- AIE4AsmParser.cpp - Assembly Parser for AIE4 ---------------------*- C++
//-*--//
//
// This file is licensed under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// (c) Copyright 2025-2026 Advanced Micro Devices, Inc. or its affiliates
//
//===----------------------------------------------------------------------===//

#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/StringExtras.h"
#include "llvm/MC/MCInstrInfo.h"
#include "llvm/MC/MCParser/MCAsmParser.h"

#include "AIEBaseOperand.h"
#include "AIEBundle.h"
#include "MCTargetDesc/AIEMCExpr.h"
#include "MCTargetDesc/aie4/AIE4MCTargetDesc.h"
#include "TargetInfo/AIETargetInfo.h"
#include "llvm/MC/MCParser/MCTargetAsmParser.h"
#include "llvm/MC/MCRegister.h"
#include "llvm/MC/MCStreamer.h"
#include "llvm/MC/MCSubtargetInfo.h"
#include "llvm/MC/TargetRegistry.h"

#define DEBUG_TYPE "mcasmparser"

using namespace llvm;

#include "AIEBaseAsmParser.h"

namespace {
AIE4MCFormats FormatInterface;
}

namespace {

class AIE4Operand : public AIEBaseOperand {};

class AIE4AsmParser
    : public AIEBaseAsmParser<AIE4AsmParser, AIE::MCBundle, AIE4Operand> {
private:
// Auto-generated Match Functions
#define GET_ASSEMBLER_HEADER
#include "AIE4GenAsmMatcher.inc"

  bool parseIdentifier(OperandVector &Operands) override;
  bool validateInstruction(MCInst &Inst, OperandVector &Operands) override;
  unsigned matchRegister(std::string Name) override;
  bool matchAndEmitInstruction(SMLoc IDLoc, unsigned &Opcode,
                               OperandVector &Operands, MCStreamer &Out,
                               uint64_t &ErrorInfo,
                               bool MatchingInlineAsm) override;
  bool parseImmediate(OperandVector &Operands) override;

  /// Result of splitting a "prefix<digits>" identifier (e.g. "mxf_za31") into a
  /// register prefix and an immediate suffix.
  struct RegisterImmSplit {
    unsigned Reg;       ///< Register matched from the non-digit prefix.
    uint64_t Imm;       ///< Integer value of the digit suffix.
    size_t SuffixStart; ///< Offset of the digit suffix within the name.
  };

  /// Try to split \a Name into a register prefix and a trailing integer suffix,
  /// e.g. "mxf_za31" -> Register("mxf_za") + 31. Returns std::nullopt if the
  /// name has no digit suffix or the prefix is not a known register.
  std::optional<RegisterImmSplit> trySplitRegisterName(StringRef Name);

  /// Try to split an identifier like "za0" or "mxf_za31" into a register
  /// prefix ("za", "mxf_za") and an immediate suffix (0, 31).
  bool trySplitRegisterImmediate(StringRef Name, SMLoc Loc,
                                 OperandVector &Operands);

  /// Try to split an identifier like "r16.flt2fx" into a register ("r16")
  /// and a dot-suffix token (".flt2fx").
  bool trySplitRegisterDotSuffix(StringRef Name, SMLoc Loc,
                                 OperandVector &Operands);

public:
  AIE4AsmParser(const MCSubtargetInfo &STI, MCAsmParser &Parser,
                const MCInstrInfo &MII, const MCTargetOptions &Options)
      : AIEBaseAsmParser(STI, MII, Options, FormatInterface) {
    // TODO: There might be some stuff we want to initialize
    setAvailableFeatures(ComputeAvailableFeatures(getSTI().getFeatureBits()));
  }
};

} // end anonymous namespace

#define GET_MATCHER_IMPLEMENTATION
#define GET_REGISTER_MATCHER
#define GET_MNEMONIC_SPELL_CHECKER
#include "AIE4GenAsmMatcher.inc"

unsigned AIE4AsmParser::matchRegister(std::string Name) {
  unsigned RegNo = MatchRegisterName(Name);
  if (RegNo)
    return RegNo;
  return MatchRegisterAltName(Name);
}

bool AIE4AsmParser::validateInstruction(MCInst &Inst, OperandVector &Operands) {
  switch (Inst.getOpcode()) {
  // TODO
  default:
    break;
  }
  return false;
}

/// Compute the combined "#<imm>" text spanning the "#" token \a Hash and the
/// following immediate operand \a Imm. Returns an empty StringRef if the source
/// locations do not form a valid span.
static StringRef getMergedImmText(const AIE4Operand &Hash,
                                  const AIE4Operand &Imm) {
  const char *HashPtr = Hash.getStartLoc().getPointer();
  const char *ImmEnd = Imm.getEndLoc().getPointer();
  if (ImmEnd == nullptr || ImmEnd <= HashPtr)
    return StringRef();
  return StringRef(HashPtr, ImmEnd - HashPtr);
}

/// Original operands captured when merging a "#" + immediate pair, kept so the
/// merge can be undone during backtracking.
struct MergedImmBackup {
  std::unique_ptr<MCParsedAsmOperand> Hash;
  std::unique_ptr<MCParsedAsmOperand> Imm;
};

/// Find all positions where a "#" Token is followed by an Immediate operand
/// and the combined text forms a known literal token (e.g. "#0", "#-1").
static SmallVector<unsigned, 4>
findMergeableImmTokens(OperandVector &Operands) {
  SmallVector<unsigned, 4> Positions;
  for (unsigned I = 0; I + 1 < Operands.size(); ++I) {
    auto &Op = static_cast<AIE4Operand &>(*Operands[I]);
    if (!Op.isToken() || Op.getToken() != "#")
      continue;
    auto &NextOp = static_cast<AIE4Operand &>(*Operands[I + 1]);
    if (!NextOp.isImm())
      continue;
    if (!isa<MCConstantExpr>(NextOp.getImm()))
      continue;

    StringRef Combined = getMergedImmText(Op, NextOp);
    if (!Combined.empty() && matchTokenString(Combined))
      Positions.push_back(I);
  }
  return Positions;
}

/// Merge the "#" Token + Immediate pair at \a Pos into a single literal Token
/// operand. The original operands are moved out and returned so the merge can
/// be reverted via unmergeImmTokenAt.
static MergedImmBackup mergeImmTokenAt(OperandVector &Operands, unsigned Pos,
                                       MCContext &Ctx) {
  auto &Op = static_cast<AIE4Operand &>(*Operands[Pos]);
  auto &NextOp = static_cast<AIE4Operand &>(*Operands[Pos + 1]);
  StringRef Combined = getMergedImmText(Op, NextOp);
  SMLoc Loc = Op.getStartLoc();

  MergedImmBackup Backup{std::move(Operands[Pos]),
                         std::move(Operands[Pos + 1])};
  Operands[Pos] = AIE4Operand::CreateToken(Ctx, Combined, Loc);
  Operands.erase(Operands.begin() + Pos + 1);
  return Backup;
}

/// Undo a merge performed by mergeImmTokenAt, restoring the original "#" Token
/// and Immediate operands from \a Backup.
static void unmergeImmTokenAt(OperandVector &Operands, unsigned Pos,
                              MergedImmBackup Backup) {
  Operands[Pos] = std::move(Backup.Hash);
  Operands.insert(Operands.begin() + Pos + 1, std::move(Backup.Imm));
}

bool AIE4AsmParser::matchAndEmitInstruction(SMLoc IDLoc, unsigned &Opcode,
                                            OperandVector &Operands,
                                            MCStreamer &Out,
                                            uint64_t &ErrorInfo,
                                            bool MatchingInlineAsm) {
  MCInst *Inst = getContext().createMCInst();
  LLVM_DEBUG(dbgs() << "Emitting...\t"
                    << "instruction ending with" << getTok().getString());
  auto MatchResult =
      MatchInstructionImpl(Operands, *Inst, ErrorInfo, MatchingInlineAsm);

  // If the first match attempt fails, some "#" + Immediate pairs might need
  // to be merged into single literal tokens (e.g. "#0", "#-1") to match
  // instructions with hardcoded immediates in their AsmString.
  // Try each mergeable position individually with backtracking so we don't
  // break regular "#" + operand immediates.
  // AIE4 AsmStrings never contain more than one hardcoded immediate literal,
  // so merging a single position at a time is sufficient.
  if (MatchResult != Match_Success) {
    auto Positions = findMergeableImmTokens(Operands);
    for (unsigned Pos : Positions) {
      MergedImmBackup Backup = mergeImmTokenAt(Operands, Pos, getContext());
      Inst->clear();
      MatchResult =
          MatchInstructionImpl(Operands, *Inst, ErrorInfo, MatchingInlineAsm);
      if (MatchResult == Match_Success)
        break;
      // Undo the merge and try the next position.
      unmergeImmTokenAt(Operands, Pos, std::move(Backup));
    }
  }

  // If still failing, try splitting register operands whose names end with
  // digits into a register prefix + immediate suffix.
  // E.g. "za0" -> Register("za") + Immediate(0).
  // This handles AsmString patterns like "za$dst" where the printer
  // concatenates a register name with an immediate index.
  // AIE4 AsmStrings concatenate an index onto at most one register operand, so
  // splitting a single operand at a time and stopping on the first successful
  // match is sufficient.
  if (MatchResult != Match_Success) {
    for (unsigned I = 0; I < Operands.size(); ++I) {
      auto &Op = static_cast<AIE4Operand &>(*Operands[I]);
      if (!Op.isReg())
        continue;
      MCRegister Reg = Op.getReg();
      const char *RN = getContext().getRegisterInfo()->getName(Reg);
      if (!RN)
        continue;
      StringRef RegName(RN);
      std::optional<RegisterImmSplit> Split = trySplitRegisterName(RegName);
      // Skip if the name does not split or the prefix is the same register
      // (i.e. the name has no meaningful index suffix).
      if (!Split || Split->Reg == Reg)
        continue;

      // Try the split: replace Register(za0) with Register(za) + Immediate(0).
      SMLoc OpLoc = Op.getStartLoc();
      SMLoc OpEnd = Op.getEndLoc();
      SMLoc SuffixLoc =
          SMLoc::getFromPointer(OpLoc.getPointer() + Split->SuffixStart);
      std::unique_ptr<MCParsedAsmOperand> SavedOp = std::move(Operands[I]);
      Operands[I] =
          AIE4Operand::CreateReg(getContext(), Split->Reg, OpLoc, SuffixLoc);
      const MCExpr *Expr = MCConstantExpr::create(Split->Imm, getContext());
      Operands.insert(
          Operands.begin() + I + 1,
          AIE4Operand::CreateImm(getContext(), Expr, SuffixLoc, OpEnd));

      Inst->clear();
      MatchResult =
          MatchInstructionImpl(Operands, *Inst, ErrorInfo, MatchingInlineAsm);
      if (MatchResult == Match_Success)
        break;

      // Undo the split and try the next operand.
      Operands.erase(Operands.begin() + I + 1);
      Operands[I] = std::move(SavedOp);
    }
  }

  switch (MatchResult) {
  default:
    break;
  case Match_Success: {
    return processMatchedInstruction(IDLoc, Operands, Out, Inst);
  }
  case Match_InvalidTiedOperand:
  case Match_InvalidOperand: {
    SMLoc ErrorLoc = IDLoc;
    if (ErrorInfo != ~0ULL) {
      if (ErrorInfo >= Operands.size())
        return Error(ErrorLoc, "too few operands for instructions");

      ErrorLoc = ((AIE4Operand &)*Operands[ErrorInfo]).getStartLoc();
      if (ErrorLoc == SMLoc())
        ErrorLoc = IDLoc;
    }
    return Error(ErrorLoc, "invalid operand for instruction");
  }
  case Match_MissingFeature: {
    return Error(IDLoc, "Match_MissingFeature");
  }
  case Match_MnemonicFail: {
    FeatureBitset FBS = ComputeAvailableFeatures(getSTI().getFeatureBits());
    StringRef Mnemonic = ((AIE4Operand &)*Operands[0]).getToken();
    std::string Suggestion = AIE4MnemonicSpellCheck(Mnemonic, FBS, 0);
    return Error(IDLoc, "unrecognized instruction mnemonic" + Suggestion);
  }
  }
  llvm_unreachable("Unknown match type detected");
}

static Register convertToD_3D(Register Reg) {
  // We could use the existing eDS/eD reg classes and play around with
  // subreg indices, but that would introduce a dependency with CodeGen.
  switch (Reg) {
  case AIE4::d0:
    return AIE4::d0_3d;
  case AIE4::d1:
    return AIE4::d1_3d;
  case AIE4::d2:
    return AIE4::d2_3d;
  case AIE4::d3:
    return AIE4::d3_3d;
  default:
    return Reg;
  }
}
/// parseIdentifier:
///   ::= Identifier
///   ::= Identifier ":" Identifier
///   ::= Identifier "[" Identifier "]"
///   ::= Identifier "[" Identifier "++" "]"
///   ::= Identifier "[" Identifier ( "," Identifier )* "]"
bool AIE4AsmParser::parseIdentifier(OperandVector &Operands) {
  MCRegister RegNo;
  SMLoc Begin;
  SMLoc End;
  if (!parseRegister(RegNo, Begin, End)) {
    // FIXME: Some of the registers in eD and eDS have the same names.
    // Here, we backpatch the string-matched eD registers into their eDS
    // super-register when parsing a .3d instruction.
    // This should really be generically handled by MatchRegisterName(), but to
    // be fair, this is strange to have different registers with the same name.
    StringRef InstrName =
        static_cast<AIEBaseOperand *>(Operands[0].get())->getToken();
    if (InstrName.find_insensitive(".3d") != StringRef::npos) {
      RegNo = convertToD_3D(RegNo);
    }
    Operands.push_back(AIE4Operand::CreateReg(getContext(), RegNo, Begin, End));
    // Handle indexed register syntax:
    //   reg[idx]    - indexed access (no post-increment)
    //   reg[idx++]  - indexed access with post-increment
    // These are emitted as separate operands: reg, "[", idx, ("++",) "]"
    // to match the auto-generated matcher expectations.
    if (getLexer().is(AsmToken::LBrac))
      return parseIndexedRegisterSuffix(Operands);
  } else if (matchTokenString(getTok().getString())) {
    // Instructions such as VMOV_st_mv_mcd_x have operands that are not
    // immediates or register: MCD, SCD... This will match these operands
    auto Tok = getTok();
    bool IsDotPrefix = Tok.getString().starts_with(".");
    Operands.push_back(
        AIE4Operand::CreateToken(getContext(), Tok.getString(), Tok.getLoc()));
    Lex();
    // Handle token[reg] syntax (e.g. ss[p4])
    if (getLexer().is(AsmToken::LBrac))
      return parseIndexedRegisterSuffix(Operands);
    // Dot-prefixed tokens like ".tlast", ".hi" are not comma-separated from the
    // following operand in AsmStrings. Continue parsing operands without
    // requiring commas until we see a comma or end-of-statement.
    if (IsDotPrefix) {
      while (!getLexer().is(AsmToken::EndOfStatement) &&
             !getLexer().is(AsmToken::Eof) && !getLexer().is(AsmToken::Comma)) {
        if (parseOperand(Operands))
          return true;
      }
    }
  } else {
    StringRef Name = getTok().getString();
    SMLoc Loc = getTok().getLoc();
    // Try to split "reg.suffix" identifiers (e.g. "r16.flt2fx") into a
    // register + dot-suffix token.
    if (trySplitRegisterDotSuffix(Name, Loc, Operands)) {
      Lex(); // consume the identifier
      // Try to split "prefix<digits>" identifiers (e.g. "mxf_za31") into a
      // register + immediate.
    } else if (trySplitRegisterImmediate(Name, Loc, Operands)) {
      Lex(); // consume the identifier
      // The split may be followed by an index bracket.
      if (getLexer().is(AsmToken::LBrac))
        return parseIndexedRegisterSuffix(Operands);
    } else {
      return Error(Begin, "operand is not a register, nor a known identifier");
    }
  }
  return false;
}

/// trySplitRegisterName - Walk back over a trailing run of digits in \a Name,
/// match the leading non-digit part as a register, and parse the digits as an
/// integer. Returns the split if both parts are valid (e.g. "mxf_za31" ->
/// Register("mxf_za") + 31), or std::nullopt otherwise.
std::optional<AIE4AsmParser::RegisterImmSplit>
AIE4AsmParser::trySplitRegisterName(StringRef Name) {
  // Walk backwards from the end to find where the digit suffix starts.
  size_t SuffixStart = Name.size();
  while (SuffixStart > 0 && llvm::isDigit(Name[SuffixStart - 1]))
    --SuffixStart;
  if (SuffixStart == 0 || SuffixStart == Name.size())
    return std::nullopt; // No prefix or no digit suffix.

  unsigned RegNo = matchRegister(Name.substr(0, SuffixStart).str());
  if (!RegNo)
    return std::nullopt;

  uint64_t Imm;
  if (Name.substr(SuffixStart).getAsInteger(10, Imm))
    return std::nullopt;

  return RegisterImmSplit{RegNo, Imm, SuffixStart};
}

/// trySplitRegisterDotSuffix - Some instructions use AsmStrings like
/// "${reg}.flt2fx" that concatenate a register operand with a dot-suffix token.
/// The printer emits e.g. "r16.flt2fx", but the matcher expects these as
/// separate Register("r16") + Token(".flt2fx") operands.
/// Returns true if a split was performed.
bool AIE4AsmParser::trySplitRegisterDotSuffix(StringRef Name, SMLoc Loc,
                                              OperandVector &Operands) {
  // A register name never contains a dot, so only the split at the first dot
  // can match; later dot positions would leave a dot inside the prefix.
  size_t DotPos = Name.find('.');
  if (DotPos == StringRef::npos)
    return false;

  StringRef Prefix = Name.substr(0, DotPos);
  StringRef Suffix = Name.substr(DotPos); // includes the dot

  unsigned RegNo = matchRegister(Prefix.str());
  if (!RegNo)
    return false;
  if (!matchTokenString(Suffix))
    return false;

  // The suffix is a single dot-token; splitting at the first dot is enough.
  assert(Suffix.count('.') == 1 && "register.suffix token has extra dots");

  SMLoc SuffixLoc = SMLoc::getFromPointer(Loc.getPointer() + DotPos);
  Operands.push_back(
      AIE4Operand::CreateReg(getContext(), RegNo, Loc, SuffixLoc));
  Operands.push_back(AIE4Operand::CreateToken(getContext(), Suffix, SuffixLoc));
  return true;
}

/// trySplitRegisterImmediate - Some instructions use AsmStrings like
/// "za$dst" that concatenate a register-name prefix with an immediate operand.
/// The printer emits e.g. "za0", "mxf_za31", but the matcher expects these as
/// a Register("za") + Immediate(0) or Register("mxf_za") + Immediate(31).
/// This method checks if a name can be split that way and, if so, adds the
/// register and immediate operands.
/// Returns true if a split was performed.
bool AIE4AsmParser::trySplitRegisterImmediate(StringRef Name, SMLoc Loc,
                                              OperandVector &Operands) {
  std::optional<RegisterImmSplit> Split = trySplitRegisterName(Name);
  if (!Split)
    return false;

  SMLoc EndLoc = SMLoc::getFromPointer(Loc.getPointer() + Name.size());
  SMLoc SuffixLoc =
      SMLoc::getFromPointer(Loc.getPointer() + Split->SuffixStart);
  Operands.push_back(
      AIE4Operand::CreateReg(getContext(), Split->Reg, Loc, SuffixLoc));
  const MCExpr *Expr = MCConstantExpr::create(Split->Imm, getContext());
  Operands.push_back(
      AIE4Operand::CreateImm(getContext(), Expr, SuffixLoc, EndLoc));
  return true;
}

/// parseImmediate:
///   ::= "#" Integer
///   ::= "#" Identifier
bool AIE4AsmParser::parseImmediate(OperandVector &Operands) {
  auto Tok = getTok();
  Operands.push_back(AIE4Operand::CreateToken(getContext(), "#", Tok.getLoc()));
  return AIEBaseAsmParser::parseImmediate(Operands);
}

// Register the AIE4 asm parser; called from LLVMInitializeAIEAsmParser.
void initializeAIE4AsmParser() {
  RegisterMCAsmParser<AIE4AsmParser> X(getTheAIE4Target());
}
