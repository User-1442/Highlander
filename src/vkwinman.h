#ifndef VKWINMAN_H
#define VKWINMAN_H

#include "glfw3.h"


class vkwinman
{
    public:
        vkwinman(int width, int height, const char* title);
        void Update();
        bool ShouldClose();
        void Cleanup();
        GLFWwindow* GetWindow() const { return window; };
    private:
        GLFWwindow* window;
};

#endif // WINMAN_H
