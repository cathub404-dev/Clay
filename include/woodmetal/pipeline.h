#ifndef WOODMETAL_PIPELINE_H
#define WOODMETAL_PIPELINE_H

namespace WoodMetal {

class Shader;

class Pipeline {
public:
    Pipeline();

    bool create(Shader* vertex, Shader* fragment);
    void destroy();
    bool isValid() const;

private:
    Shader* vertexShader;
    Shader* fragmentShader;
    bool valid;
};

}

#endif
