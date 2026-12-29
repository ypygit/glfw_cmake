#include "shader_program.h"

#include <glad/glad.h>

#include <fstream>
#include <iostream>

using namespace ns_gl;

OpenGLShader::OpenGLShader(OpenGLShader::ShaderType type)
{
    create(type);
}

OpenGLShader::~OpenGLShader()
{
    if (_id != 0) {
        glDeleteShader(_id);
    }
}

void OpenGLShader::create(OpenGLShader::ShaderType type)
{
    GLenum glType = (type == ShaderType::Vertex)
                        ? GL_VERTEX_SHADER
                        : GL_FRAGMENT_SHADER;

    _id = glCreateShader(glType);
}

bool OpenGLShader::compile(const std::string &code)
{
    const char* str = code.c_str();
    GLint ok = GL_FALSE, len = 0;

    glShaderSource(_id, 1, &str, nullptr);
    glCompileShader(_id);
    glGetShaderiv(_id, GL_COMPILE_STATUS, &ok);

    if (!ok) {
        glGetShaderiv(_id, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetShaderInfoLog(_id, len, nullptr, log.data());

        std::cout  << "error: "<< log << std::endl;
    }

    return ok == GL_TRUE;
}

OpenGLShaderProgram::OpenGLShaderProgram()
{
    _shaders.reserve(2);
}

OpenGLShaderProgram::~OpenGLShaderProgram()
{
    // 在 _shaders(成员) 析构之前删除 program, 且必须早于 glfwTerminate()
    if (_id != 0) {
        glDeleteProgram(_id);
    }
}

bool OpenGLShaderProgram::addShaderFromSourceCode(
    OpenGLShader::ShaderType type, const std::string &file)
{
    std::ifstream glsh(file);

    if (!glsh) {
        std::cout << "open glsl failed!!!\n";
        return false;
    }

    std::string code{std::istreambuf_iterator<char>(glsh), 
                     std::istreambuf_iterator<char>()};

    auto shader = std::make_unique<OpenGLShader>(type);

    if (shader->compile(code)) {
        _shaders.push_back(std::move(shader));
        return true;
    } 
    
    return false;
}

bool OpenGLShaderProgram::link()
{
    GLint ok = GL_FALSE;

    _id = glCreateProgram();

    for (const auto &shader : _shaders) {
        if (shader) { 
            glAttachShader(_id, shader->_id);
        }
    }

    glLinkProgram(_id);

    glGetProgramiv(_id, GL_LINK_STATUS, &ok);
    if (!ok) {
        std::cout << "link failed!!!\n";
    }

    for (const auto &shader : _shaders) {
        if (shader) { 
            glDetachShader(_id, shader->_id);
        }
    }

    return ok == GL_TRUE;
}

void OpenGLShaderProgram::active()
{
    glUseProgram(_id);
}

void OpenGLShaderProgram::unactive()
{
    glUseProgram(0);
}