#ifndef WOODMETAL_SHADER_H
#define WOODMETAL_SHADER_H

#include <string>

namespace WoodMetal {

enum class ShaderStage {
    Vertex,
    Fragment,
    Compute
};

class Shader {
public:
    Shader(ShaderStage stage, const std::string& source);

    bool compile();
    bool isCompiled() const;
    const std::string& getSource() const;

private:
    ShaderStage stage;
    std::string source;
    bool compiled;
};

}

#endif
