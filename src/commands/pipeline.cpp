#include "woodmetal/pipeline.h"
#include "woodmetal/shader.h"

namespace WoodMetal {

Pipeline::Pipeline()
    : vertexShader(nullptr),
      fragmentShader(nullptr),
      valid(false) {}

bool Pipeline::create(Shader* vertex, Shader* fragment) {
    destroy();

    if (!vertex || !fragment)
        return false;

    if (!vertex->isCompiled() || !fragment->isCompiled())
        return false;

    vertexShader = vertex;
    fragmentShader = fragment;
    valid = true;

    return true;
}

void Pipeline::destroy() {
    vertexShader = nullptr;
    fragmentShader = nullptr;
    valid = false;
}

bool Pipeline::isValid() const {
    return valid;
}

}
