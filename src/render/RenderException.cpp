# include "../include/Render.hpp"

const char* Render::initGlfwFail::what() const throw() {
    return ("GLFW failed to initialise");
}


const char* Render::windowCreationFail::what() const throw() {
    return ("Window creation failed");
}