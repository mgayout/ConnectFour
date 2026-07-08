# include "Shaders.hpp"

const char* Shader::openShaderFail::what() const throw() {
    return ("Failed to open shader");
}

const char* Shader::compileShaderFail::what() const throw() {
    return ("Failed to compile shader");
}

const char* Shader::linkProgramFail::what() const throw() {
    return ("Failed to link program");
}