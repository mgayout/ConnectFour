# include "../include/Render.hpp"

Render::Render() {
    std::cout << "Hi ! It's Render n° " << std::endl;
}

Render::~Render() {

}

void    Render::start() {

    if (glfwInit() == GLFW_FALSE)
        throw Render::initGlfwFail();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 800, "Connect Four", NULL, NULL);
    if (window == NULL)
        throw Render::windowCreationFail();
    
    glfwMakeContextCurrent(window);

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
}