# include "../../include/Shaders.hpp"

Shader::Shader() : _id(0) {}

Shader::~Shader()
{
    if (_id != 0)
        glDeleteProgram(_id);
}

GLuint  Shader::compileShader(const char* path, GLenum type)
{
    std::ifstream file(path);
    if (!file.is_open())
        throw Shader::openShaderFail();
    
        std::stringstream ss;
        ss << file.rdbuf();
        std::string src = ss.str();
        const char* csrc = src.c_str();

        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &csrc, NULL);
        glCompileShader(shader);

        GLint success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success)
            throw Shader::compileShaderFail();
        return shader;
}

void    Shader::load(const char* vertPath, const char* fragPath)
{
    GLuint vert = compileShader(vertPath, GL_VERTEX_SHADER);
    GLuint frag = compileShader(fragPath, GL_FRAGMENT_SHADER);

    _id = glCreateProgram();
    glAttachShader(_id, vert);
    glAttachShader(_id, frag);
    glLinkProgram(_id);

    GLint success;
    glGetProgramiv(_id, GL_LINK_STATUS, &success);
    if (!success)
        throw Shader::linkProgramFail();

    glDeleteShader(vert);
    glDeleteShader(frag);
}

void    Shader::use()
{
    glUseProgram(_id);
}

void    Shader::cleanup()
{
    if (_id != 0)
    {
        glDeleteProgram(_id);
        _id = 0;
    }
}

void Shader::setUniform(const char* name, int value)
{
    glUniform1i(glGetUniformLocation(_id, name), value);
}

void Shader::setUniform(const char* name, float value)
{
    glUniform1f(glGetUniformLocation(_id, name), value);
}

void Shader::setUniform(const char* name, float v1, float v2)
{
    glUniform2f(glGetUniformLocation(_id, name), v1, v2);
}

void Shader::setUniform(const char* name, float v1, float v2, float v3, float v4)
{
    glUniform4f(glGetUniformLocation(_id, name), v1, v2, v3, v4);
}
