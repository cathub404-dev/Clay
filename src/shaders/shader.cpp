#include "woodmetal/shader.h"

namespace WoodMetal {

Shader::Shader(ShaderStage s, const std::string& src)
    : stage(s), source(src), compiled(false) {}

bool Shader::compile() {
    compiled = false;

    if (source.empty())
        return false;

    if (source.find("void main") == std::string::npos)
        return false;

    compiled = true;
    return true;
}

bool Shader::isCompiled() const {
    return compiled;
}

const std::string& Shader::getSource() const {
    return source;
}

}
