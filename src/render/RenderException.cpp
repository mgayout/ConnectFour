# include "../include/Render.hpp"

const char* Render::initGlfwFail::what() const throw() {
    return ("GLFW failed to initialise");
}


const char* Render::windowCreationFail::what() const throw() {
    return ("Window creation failed");
}

const char* Render::initGladFail::what() const throw() {
    return ("Glad failed to initialise");
}