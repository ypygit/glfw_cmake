#ifndef SHADERPROGRAM_H
#define SHADERPROGRAM_H

#include <string>

#include <glm/glm.hpp>

namespace ns_gl {
class OpenglShaderProgram 
{
public:
    OpenglShaderProgram();

    void begin();
    void end();

    void setMatrix(std::string &name, glm::mat4 matrix);
    
private:
    unsigned int _spid;
};
} // ns_gl

#endif // SHADERPROGRAM_H