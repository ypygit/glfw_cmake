#include <string>
#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "shader_program.h"

static void on_input_event(GLFWwindow *window);
static void on_framebuffer_size(GLFWwindow *window, int width, int height);

GLuint vao_triangle = 0;

void draw_triangle(ns_gl::OpenGLShaderProgram &shaderprogram)
{
  glBindVertexArray(vao_triangle);
  shaderprogram.active();
  glDrawArrays(GL_TRIANGLES, 0, 3);
  shaderprogram.unactive();
  glBindVertexArray(0);
}

void make_triangle(void)
{
  float vertex[] {
    -.25f, .0f, .0f,
    .0f, .5f, .0f,
    .25f, .0f, .0f
  };

  GLuint vbo_triangle = 0;

  glGenVertexArrays(1, &vao_triangle);

  glBindVertexArray(vao_triangle);
  glGenBuffers(1, &vbo_triangle);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_triangle);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertex), vertex, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
  glEnableVertexAttribArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glBindVertexArray(0);
}

int main(int argc, char *argv[])
{
  // [1.0] This function initializes the GLFW library.
  glfwInit();

  // [1.1] Sets the specified window hint to the desired value.
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  //[1.2] Creates a window and its associated context.
  auto *window = glfwCreateWindow(640, 480, "using VAO", nullptr, nullptr);
  if (!window) { 
    glfwTerminate(); 
    return -1; 
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, on_framebuffer_size);

  // [2] load opengl function
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    glfwTerminate();
    return -1;
  }

{
  bool ok{false};
  ns_gl::OpenGLShaderProgram shaderprogram;
  shaderprogram.addShaderFromSourceCode(ns_gl::OpenGLShader::ShaderType::Vertex,
    std::string(SHADER_DIR) + "/vertex.glsl");
  shaderprogram.addShaderFromSourceCode(ns_gl::OpenGLShader::ShaderType::Fragment,
    std::string(SHADER_DIR) + "/fragment.glsl");
  ok = shaderprogram.link();
  if (!ok) {
    return -1;
  }

  make_triangle();

  // [3] run event loop
  while (!glfwWindowShouldClose(window)) {
    // [3.1]
    on_input_event(window);

    // [4] render @{
    // [4.1] clear status
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // [4.2] draw
    // @}
    draw_triangle(shaderprogram);

    // [5] swap front back buffer
    glfwSwapBuffers(window);

    // [3.2] poll event queue
    glfwPollEvents();
  }
}

  // [1.0] Terminates the GLFW library.
  glfwTerminate();

  return 0;
}

void on_input_event(GLFWwindow *window)
{
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }
}

void on_framebuffer_size(GLFWwindow *window, int width, int height)
{
  glViewport(0, 0, width, height);
}