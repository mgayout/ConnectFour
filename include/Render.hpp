#ifndef RENDER_HPP
# define RENDER_HPP

# include <glad/glad.h>
# include <GLFW/glfw3.h>

# include "Shaders.hpp"

# include <iostream>
# include <exception>

class Render {
    private:
        GLFWwindow  *_window;
        int         _height;
        int         _width;
        const char  *_title;
        GLuint      _VAO, _VBO;
        Shader      _tokenShader[2];

    public:
        Render();
        ~Render();

        void    start();
        void    background();
        void    initToken();
        void    drawToken(int id, float x, float y, float r, float cr, float cg, float cb);


        class initGlfwFail : public std::exception {
            public:
                virtual const char* what() const throw();
        };
        class windowCreationFail : public std::exception {
            public:
                virtual const char* what() const throw();
        };
        class initGladFail : public std::exception {
            public:
                virtual const char* what() const throw();
        };
};

// ===== RenderInputs ===== //
void processInput(GLFWwindow *window);

// ===== RenderUtils ===== //
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

#endif