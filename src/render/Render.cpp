# include "../include/Render.hpp"

Render::Render() : _window(NULL), _height(600), _width(800), _title("Connect Four"), _VAO(0), _VBO(0)
{
    std::cout << "Hi ! It's Render n° " << std::endl;
}

Render::~Render()
{
    if (_window != NULL)
    {
        // Clean up OpenGL resources before terminating GLFW
        _tokenShader[0].cleanup();
        _tokenShader[1].cleanup();
        // Destroy the window to free resources
        glfwDestroyWindow(_window);
        // Terminate GLFW to clean up
        glfwTerminate();
    }
}

void    Render::start()
{

    // Initialize GLFW
    if (glfwInit() == GLFW_FALSE)
        throw Render::initGlfwFail();

    // Tell GLFW what version of OpenGL we are using
    // In this case we are using OpenGL 4.5
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    // Tell GLFW we are using the CORE profile
    // So that means we only have the modern functions
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create a GLFWwindow object
    _window = glfwCreateWindow(_width, _height, _title, NULL, NULL);
    if (_window == NULL)
        throw Render::windowCreationFail();
    
    // Introduce the window into the current context
    glfwMakeContextCurrent(_window);
    // Store a pointer to this Render instance for GLFW callbacks
    glfwSetWindowUserPointer(_window, this);

    // Load GLAD to configure OpenGL
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        throw Render::initGladFail();

    // Enable depth testing for correct 3D rendering
    glEnable(GL_DEPTH_TEST);
    // Enable blending for transparent pixels (e.g. token outside circle)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Specify the viewport of OpenGL in the window
    glViewport(0, 0, _width, _height);
    // Manage resizing window
    glfwSetFramebufferSizeCallback(_window, framebuffer_size_callback);
    // Load token shaders and create quad
    _tokenShader[0].load("src/render/Shaders/token.vert", "src/render/Shaders/token.frag");
    _tokenShader[1].load("src/render/Shaders/token.vert", "src/render/Shaders/token.frag");
    initToken();

    // Main while loop
    while (!glfwWindowShouldClose(_window))
    {
        // Manage all inputs
        processInput(_window);

        // Specify the color of the background
        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        // Clean the back buffer and assign the new color to it
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        background();

        // Call events
        glfwPollEvents();
        // Swap the back buffer with the front buffer
        glfwSwapBuffers(_window);
    }
}

void    Render::background()
{
    // Draw red token (left)
    drawToken(0, 320.0f, 300.0f, 80.0f, 1.0f, 0.0f, 0.0f);
    // Draw yellow token (right)
    drawToken(1, 480.0f, 300.0f, 80.0f, 1.0f, 1.0f, 0.0f);
}

void    Render::initToken()
{
    float verticles[] = {
        -1.0f, -1.0f, 0.0f,
         1.0f, -1.0f, 0.0f,
         1.0f,  1.0f, 0.0f,
        -1.0f, -1.0f, 0.0f,
         1.0f,  1.0f, 0.0f,
        -1.0f,  1.0f, 0.0f,
    };

    glGenVertexArrays(1, &_VAO);
    glGenBuffers(1, &_VBO);

    glBindVertexArray(_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, _VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticles), verticles, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void    Render::drawToken(int id, float x, float y, float r, float cr, float cg, float cb)
{
    glDepthFunc(GL_LEQUAL);
    _tokenShader[id].use();
    _tokenShader[id].setUniform("u_resolution", (float)_width, (float)_height);
    _tokenShader[id].setUniform("u_center", x, y);
    _tokenShader[id].setUniform("u_radius", r);
    _tokenShader[id].setUniform("u_color", cr, cg, cb, 1.0f);

    glBindVertexArray(_VAO);
    glDrawArrays(GL_TRIANGLES, 0 ,6);
}