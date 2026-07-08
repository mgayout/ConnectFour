#ifndef RENDER_HPP
# define RENDER_HPP

# include <glad/glad.h>
# include <GLFW/glfw3.h>

# include <iostream>
# include <exception>

class Render {
    private:


    public:
        Render();
        ~Render();

        void    start();


        class initGlfwFail : public std::exception {
            public:
                virtual const char* what() const throw();
        };
        class windowCreationFail : public std::exception {
            public:
                virtual const char* what() const throw();
        };

};

#endif