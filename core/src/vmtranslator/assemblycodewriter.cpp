#include "jack/vmtranslator/assemblycodewriter.h"
#include "jack/vmtranslator/translationsymbols.h"

#include <sstream>

namespace jack::vmtranslator {

AssemblyCodeWriter::AssemblyCodeWriter(std::ostream& output) : output_(output) {}

void AssemblyCodeWriter::beginTranslation()
{
    context_ = TranslationContext{};
    bootstrapEmitted_ = false;
}

void AssemblyCodeWriter::beginFile(const std::string& baseName)
{
    context_.currentFileName = baseName;
    context_.currentFunction = "GLOBAL";
}

void AssemblyCodeWriter::beginFunction(const std::string& functionName)
{
    context_.currentFunction = functionName;
}

void AssemblyCodeWriter::setFileName(const std::string& baseName)
{
    beginFile(baseName);
}

std::string AssemblyCodeWriter::qualifyLabel(const std::string& label) const
{
    return qualifyFlowLabel(context_.currentFunction, label);
}

std::string AssemblyCodeWriter::nextReturnAddress()
{
    return makeReturnAddressSymbol(context_.currentFunction, context_.returnAddressCounter++);
}

const AssemblyCodeWriter::TranslationContext& AssemblyCodeWriter::context() const noexcept
{
    return context_;
}

bool AssemblyCodeWriter::write(const std::string& text,
                               const SourceLocation& location,
                               VMTranslationError& error)
{
    output_ << text;
    if (!output_) {
        error = {"Falha ao escrever o Assembly no fluxo de saída.", location};
        return false;
    }
    return true;
}

bool AssemblyCodeWriter::writeArithmetic(ArithmeticOperation operation,
                                         const SourceLocation& location,
                                         VMTranslationError& error)
{
    switch (operation) {
    case ArithmeticOperation::Add:
        // Hack comp aceita D+M; M+D não pertence à gramática oficial.
        return write("@SP\nAM=M-1\nD=M\nA=A-1\nM=D+M\n", location, error);
    case ArithmeticOperation::Sub:
        return write("@SP\nAM=M-1\nD=M\nA=A-1\nM=M-D\n", location, error);
    case ArithmeticOperation::Neg:
        return write("@SP\nA=M-1\nM=-M\n", location, error);
    case ArithmeticOperation::And:
        return write("@SP\nAM=M-1\nD=M\nA=A-1\nM=D&M\n", location, error);
    case ArithmeticOperation::Or:
        return write("@SP\nAM=M-1\nD=M\nA=A-1\nM=D|M\n", location, error);
    case ArithmeticOperation::Not:
        return write("@SP\nA=M-1\nM=!M\n", location, error);
    case ArithmeticOperation::Eq:
    case ArithmeticOperation::Gt:
    case ArithmeticOperation::Lt:
        return writeComparison(operation, location, error);
    }
    error = {"Operação aritmética não reconhecida.", location};
    return false;
}

bool AssemblyCodeWriter::writeComparison(ArithmeticOperation operation,
                                         const SourceLocation& location,
                                         VMTranslationError& error)
{
    const std::string suffix = std::to_string(context_.comparisonCounter++);
    const std::string yes = "__JACKCOMPILER_INTERNAL$CMP_TRUE." + suffix;
    const std::string no = "__JACKCOMPILER_INTERNAL$CMP_FALSE." + suffix;
    const std::string end = "__JACKCOMPILER_INTERNAL$CMP_END." + suffix;
    std::ostringstream code;
    if (operation == ArithmeticOperation::Eq) {
        code << "@SP\nAM=M-1\nD=M\nA=A-1\nD=M-D\n@" << yes << "\nD;JEQ\n";
    } else {
        const std::string xNegative = "__JACKCOMPILER_INTERNAL$CMP_XNEG." + suffix;
        const std::string sameSign = "__JACKCOMPILER_INTERNAL$CMP_SAME." + suffix;
        code << "@SP\nAM=M-1\nD=M\n@R14\nM=D\n"
             << "@SP\nA=M-1\nD=M\n@" << xNegative << "\nD;JLT\n"
             // x >= 0: y < 0 makes x>y true and x<y false.
             << "@R14\nD=M\n@" << (operation == ArithmeticOperation::Gt ? yes : no)
             << "\nD;JLT\n@" << sameSign << "\n0;JMP\n"
             << "(" << xNegative << ")\n"
             // x < 0: y >= 0 makes x>y false and x<y true.
             << "@R14\nD=M\n@" << (operation == ArithmeticOperation::Gt ? no : yes)
             << "\nD;JGE\n(" << sameSign << ")\n"
             << "@SP\nA=M-1\nD=M\n@R14\nD=D-M\n@" << yes
             << "\nD;" << (operation == ArithmeticOperation::Gt ? "JGT" : "JLT") << "\n";
    }
    code << "@" << no << "\n0;JMP\n(" << yes << ")\n@SP\nA=M-1\nM=-1\n@"
         << end << "\n0;JMP\n(" << no << ")\n@SP\nA=M-1\nM=0\n(" << end << ")\n";
    return write(code.str(), location, error);
}

bool AssemblyCodeWriter::writeLabel(const std::string& label,
                                    const SourceLocation& location,
                                    VMTranslationError& error)
{
    return write("(" + qualifyLabel(label) + ")\n", location, error);
}

bool AssemblyCodeWriter::writeGoto(const std::string& label,
                                   const SourceLocation& location,
                                   VMTranslationError& error)
{
    return write("@" + qualifyLabel(label) + "\n0;JMP\n", location, error);
}

bool AssemblyCodeWriter::writeIf(const std::string& label,
                                 const SourceLocation& location,
                                 VMTranslationError& error)
{
    return write("@SP\nAM=M-1\nD=M\n@" + qualifyLabel(label) + "\nD;JNE\n",
                 location, error);
}

bool AssemblyCodeWriter::writeFunction(const std::string& functionName,
                                       std::uint32_t localCount,
                                       const SourceLocation& location,
                                       VMTranslationError& error)
{
    if (localCount > 32767) {
        error = {"Quantidade de variáveis locais deve estar entre 0 e 32767.", location};
        return false;
    }
    // A declaração altera o escopo antes de qualquer comando subsequente.
    beginFunction(functionName);
    if (!write("(" + functionName + ")\n", location, error)) return false;
    if (localCount == 0) return true;

    // Inicialização em laço: quantidade exata de slots, sem expandir milhares
    // de instruções e sem usar símbolos fora do namespace interno reservado.
    const std::string suffix = std::to_string(context_.localInitializationCounter++);
    const std::string loop = "__JACKCOMPILER_INTERNAL$LOCAL_INIT_LOOP." + suffix;
    const std::string end = "__JACKCOMPILER_INTERNAL$LOCAL_INIT_END." + suffix;
    std::ostringstream code;
    code << "@" << localCount << "\n"
         << "D=A\n"
         << "@R13\n"
         << "M=D\n"
         << "(" << loop << ")\n"
         << "@R13\n"
         << "D=M\n"
         << "@" << end << "\n"
         << "D;JEQ\n"
         << "@0\n"
         << "D=A\n"
         << "@SP\n"
         << "A=M\n"
         << "M=D\n"
         << "@SP\n"
         << "M=M+1\n"
         << "@R13\n"
         << "M=M-1\n"
         << "@" << loop << "\n"
         << "0;JMP\n"
         << "(" << end << ")\n";
    return write(code.str(), location, error);
}


bool AssemblyCodeWriter::writeBootstrap(const SourceLocation& location,
                                        VMTranslationError& error)
{
    if (bootstrapEmitted_) {
        error = {"Bootstrap já foi solicitado nesta unidade de tradução.", location};
        return false;
    }

    // Marcar antes da escrita impede uma segunda tentativa de duplicar
    // uma emissão que eventualmente tenha falhado parcialmente no fluxo.
    bootstrapEmitted_ = true;
    if (!write("@256\nD=A\n@SP\nM=D\n", location, error)) return false;
    return writeCall("Sys.init", 0, "GLOBAL$ret.0", location, error);
}

bool AssemblyCodeWriter::writeCall(const std::string& functionName,
                                   std::uint32_t argumentCount,
                                   const std::string& returnAddress,
                                   const SourceLocation& location,
                                   VMTranslationError& error)
{
    std::ostringstream code;
    // Endereço de retorno.
    code << "@" << returnAddress << "\nD=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n";
    // Salva LCL, ARG, THIS e THAT, nesta ordem.
    for (const char* segment : {"LCL", "ARG", "THIS", "THAT"}) {
        code << "@" << segment << "\nD=M\n@SP\nA=M\nM=D\n@SP\nM=M+1\n";
    }
    // ARG = SP - 5 - nArgs.
    code << "@SP\nD=M\n@5\nD=D-A\n@" << argumentCount
         << "\nD=D-A\n@ARG\nM=D\n";
    // LCL = SP; transfere controle; declara o endereço de retorno.
    code << "@SP\nD=M\n@LCL\nM=D\n@"
         << functionName << "\n0;JMP\n("
         << returnAddress << ")\n";
    return write(code.str(), location, error);
}

bool AssemblyCodeWriter::writeReturn(const SourceLocation& location,
                                     VMTranslationError& error)
{
    // R13 mantém endFrame e R14 preserva retAddr até o salto final.
    const std::string code =
        "@LCL\nD=M\n@R13\nM=D\n"
        "@5\nA=D-A\nD=M\n@R14\nM=D\n"
        "@SP\nAM=M-1\nD=M\n@ARG\nA=M\nM=D\n"
        "@ARG\nD=M+1\n@SP\nM=D\n"
        "@R13\nD=M\n@1\nA=D-A\nD=M\n@THAT\nM=D\n"
        "@R13\nD=M\n@2\nA=D-A\nD=M\n@THIS\nM=D\n"
        "@R13\nD=M\n@3\nA=D-A\nD=M\n@ARG\nM=D\n"
        "@R13\nD=M\n@4\nA=D-A\nD=M\n@LCL\nM=D\n"
        "@R14\nA=M\n0;JMP\n";
    return write(code, location, error);
}

bool AssemblyCodeWriter::writePushPop(bool push, MemorySegment segment,
                                      std::uint32_t index,
                                      const SourceLocation& location,
                                      VMTranslationError& error)
{
    if (push && segment == MemorySegment::Constant) {
        return write("@" + std::to_string(index) + "\nD=A\n@SP\nA=M\nM=D\n@SP\nM=M+1\n",
                     location, error);
    }

    if (segment == MemorySegment::Static) {
        if (context_.currentFileName.empty()) {
            error = {"Nome-base do arquivo VM não foi definido para o segmento static.", location};
            return false;
        }
        const std::string symbol = context_.currentFileName + "." + std::to_string(index);
        if (push) {
            return write("@" + symbol + "\nD=M\n@SP\nA=M\nM=D\n@SP\nM=M+1\n",
                         location, error);
        }
        return write("@SP\nAM=M-1\nD=M\n@" + symbol + "\nM=D\n", location, error);
    }

    std::string base;
    switch (segment) {
    case MemorySegment::Local: base = "LCL"; break;
    case MemorySegment::Argument: base = "ARG"; break;
    case MemorySegment::This: base = "THIS"; break;
    case MemorySegment::That: base = "THAT"; break;
    case MemorySegment::Temp: base = "R" + std::to_string(5 + index); break;
    case MemorySegment::Pointer: base = index == 0 ? "THIS" : "THAT"; break;
    case MemorySegment::Constant:
    case MemorySegment::Static: break;
    }

    if (push) {
        const bool direct = segment == MemorySegment::Temp || segment == MemorySegment::Pointer;
        return write("@" + base + "\n" + (direct ? "D=M\n" : "D=M\n@" + std::to_string(index) + "\nA=D+A\nD=M\n") +
                     "@SP\nA=M\nM=D\n@SP\nM=M+1\n", location, error);
    }

    if (segment == MemorySegment::Temp || segment == MemorySegment::Pointer) {
        return write("@SP\nAM=M-1\nD=M\n@" + base + "\nM=D\n", location, error);
    }
    return write("@" + base + "\nD=M\n@" + std::to_string(index) +
                 "\nD=D+A\n@R13\nM=D\n@SP\nAM=M-1\nD=M\n@R13\nA=M\nM=D\n",
                 location, error);
}

} // namespace jack::vmtranslator
