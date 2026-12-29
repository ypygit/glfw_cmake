#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include <vector>
#include <memory>

namespace ns_gl {

class OpenGLShader 
{
public:

    enum class ShaderType {
        Vertex                 = 0x0001,
        Fragment               = 0x0002,
    };

    explicit OpenGLShader(OpenGLShader::ShaderType type);

    ~OpenGLShader();

    void create(OpenGLShader::ShaderType type);
    bool compile(const std::string &code);

    friend class OpenGLShaderProgram;

private:
    unsigned int _id;
};


class OpenGLShaderProgram 
{
public:
    OpenGLShaderProgram();

    ~OpenGLShaderProgram();

public:
    bool addShaderFromSourceCode(OpenGLShader::ShaderType type, 
                                 const std::string &file);
    bool link();

    void active();
    void unactive();

private:
    std::vector<std::unique_ptr<OpenGLShader>> _shaders;

    unsigned int _id;
};

} // namespace ns_gl

#endif