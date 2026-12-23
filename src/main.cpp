#include "global.h"
#include "glad.h"
#include <iostream>
#include "winman.h"
#include "renman.h"
#include "Camera.h"
#include "GUI.h"
#include "objloader.h"
#include <string>
#include <vector>
#include "Saveman.h"
#include "abstraction.h"
#include "vkwinman.h"
#include <thread>
#include <chrono>
#include <atomic>
#include "ticksys.h"
#include "animan.h"

uint32_t width = 1920;
uint32_t height = 1080;

bool multithreading = true;

std::vector<Object> Objects; //make thread local eventually or somehow thread safe without slowing it down with mutexes idk

unsigned int threadcount = 1;

int main() {
    GLOBAL_THREADSAFE_ID.store(0, std::memory_order_relaxed);
    threadcount = std::thread::hardware_concurrency(); //check how many threads there are
    std::thread constantthread;
    if (threadcount > 1) {
        std::cout << "Multithreading available\n";
    } else {
        multithreading = false;
    }
    winwidth = width;
    winheight = height;
    //Window CLASS
    winman initwindow(width, height, "Alpha 1.5");
    GUI initgui;
    initwindow.Update();
    if (!gladLoadGL()) {
        std::cout << "GLAD::FAILED::SRY::BRO:: ERROR::3";
    }
    glfwSwapInterval(0);
    initgui.earlyInit(initwindow.GetWindow());
    while (!initwindow.ShouldClose()) {
        glfwPollEvents();
        initgui.earlyStartFrame();
        initwindow.Update();
        initgui.earlyUpdate();
        initgui.earlyrout();
        glfwSwapBuffers(initwindow.GetWindow());
        if (starteditor == true) {
            initgui.earlyShutdown();
            glfwDestroyWindow(initwindow.GetWindow());
            break;
        }
    }
    if (usevulkan == false) {
        width = winwidth;
        height = winheight;
        winman Window(width, height, "Alpha 1.5 ANIM_TEST");
        GUI gui;
        Window.Update();
        InitRenderer(Window.GetWindow(), width, height);
        Camera cam(Window.GetWindow());
        InitializeUniforms();
        gui.Init(Window.GetWindow(), "#version 460");
        if (lodproj == true) {
            std::cout << "Loading: " << outprojectname << "\n" << std::endl;
            LoadProject(outprojectname.c_str(), filenames, cam);
        }
        if (changesettings == true) {
            Applysettings();
        }
        if (multithreading == true) {
            try {
                constantthread = std::thread(ticktime, std::ref(cam), Window.GetWindow());
            } catch (const std::system_error& fail) {
                std::cout << "WARNING::MULTITHREADING::UNAVAILABLE: " << fail.what() << "\n";
            }
        } else { //wow that's a long line of code
            std::cout << "WARNING::MUTITHREADING::UNAVAILABLE\n Here's what this means:\n Animation may not work as intended\n Many features that rely on this will be unavailable\n Many features won't work properly (physics and animation mainly)\n Vulkan renderer unavailable." << std::endl;
            usevulkan = false;
        }

        while (!Window.ShouldClose()) {
            int usedthreads = activethreads.load(memory_order_relaxed);
            glfwPollEvents();
            gui.StartFrame();
            Window.Update();
            ANIM_LOOP();
            cam.Update(Window.GetWindow());
            RenderLoop(Window.GetWindow(), width, height, cam);
            gui.Update(Window.GetWindow(), cam);
            gui.rout();
            glfwSwapBuffers(Window.GetWindow());
            if (GLFW_KEY_ESCAPE == GLFW_PRESS) {
                break;
            }
        }
        gui.Shutdown();
    } else {
        vkwinman vkWindow(800, 600, "Highlander Aries Test1");
        vkWindow.Update();
        while (!vkWindow.ShouldClose()) {
            glfwPollEvents();
        }
        vkWindow.Cleanup();
    }
    constantthread.join();
    std::cout << "Shutting Down";
    glfwTerminate();
    return 0;
}
