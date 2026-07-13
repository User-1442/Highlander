#include "winman.h"
#include "glfw3.h"
#include <iostream>
#include "vkwinman.h"

vkwinman::vkwinman(int width, int height, const char* title) {
    if (!glfwInit()) {
        std::cout << "ERROR 1: GLFW::INIT::ERROR";
    }
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    window = glfwCreateWindow(1920, 1080, title, nullptr, nullptr);
    if (window == nullptr) {
        std::cout << "ERROR 2: GLFW::CREATEWINDOW::ERROR";
    }
}

void vkwinman::Update() {
    glfwMakeContextCurrent(window);
    if (ShouldClose()) {
        glfwTerminate();
    }
}

bool vkwinman::ShouldClose() {
    return glfwWindowShouldClose(window);
}

void vkwinman::Cleanup() {
    glfwDestroyWindow(window);
    glfwTerminate();
}
