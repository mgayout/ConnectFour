#ifndef SHADERS_HPP
# define SHADERS_HPP

# include <glad/glad.h>
# include <GLFW/glfw3.h>

# include <iostream>
# include <fstream>
# include <sstream>
# include <exception>

class Shader {
    private:
        GLuint  _id;
        GLuint  compileShader(const char* path, GLenum type);

    public:
        Shader();
        ~Shader();

        void    load(const char* vertPath, const char* fragPath);
        void    use();
        void    cleanup();

        void    setUniform(const char* name, int value);
        void    setUniform(const char* name, float value);
        void    setUniform(const char* name, float v1, float v2);
        void    setUniform(const char* name, float v1, float v2, float v3, float v4);

        class openShaderFail : public std::exception {
            public:
                virtual const char* what() const throw();
        };
        class compileShaderFail : public std::exception {
            public:
                virtual const char* what() const throw();
        };
        class linkProgramFail : public std::exception {
            public:
                virtual const char* what() const throw();
        };
};

#endif